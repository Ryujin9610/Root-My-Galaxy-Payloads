# SM-G990B rtmutex fix comparison and trigger viability (2026-12-13)

## Compared source

The supplied `Kernel-baseline.tar.gz` contains the Linux 5.4.289 implementation
used by the SLIZH2 source package. Read-only extraction of
`kernel/locking/rtmutex.c` shows `remove_waiter()` locking
`current->pi_lock`, clearing `current->pi_blocked_on`, and passing `current`
to `rt_mutex_adjust_prio_chain()`. The exact SLIZH2 kernel image audit
previously found the same behavior in the running firmware.

Upstream commit
[`3bfdc63936dd`](https://kernel.googlesource.com/pub/scm/linux/kernel/git/i3c/linux/%2B/3bfdc63936dd4773109b7b8c280c0f3b5ae7d349)
fixes this cleanup. The corresponding [Android common backport](https://android.googlesource.com/kernel/common/%2B/83e706e5090d2609499dbdf3dbd5959c805cb533%5E%21/)
shows the code change: save `waiter->task`, take that task's `pi_lock`, clear
that task's `pi_blocked_on`, and pass that task into the priority-chain walk.
The [Linux CVE record](https://www.cve.org/CVERecord?id=CVE-2026-43499)
describes the dangling waiter pointer and wrong-task cleanup in
`futex_requeue()` proxy-lock rollback.

| Cleanup operation | G990B 5.4.289 source and SLIZH2 image | Corrected implementation |
| --- | --- | --- |
| PI lock held | `current->pi_lock` | `waiter->task->pi_lock` |
| blocked-on pointer cleared | `current->pi_blocked_on` | `waiter->task->pi_blocked_on` |
| priority-chain task | `current` | `waiter->task` |

The earlier audit's phrase “matches upstream commit” meant that the firmware
contains the vulnerable old behavior addressed by that commit. It did not
mean that SLIZH2 already contains the fix. The image is pre-fix.

## Can the current payload avoid the error rollback?

The payload's CVE-specific stale-waiter setup requires the sleeping proxy
waiter to be installed before `rt_mutex_start_proxy_lock()` detects the
owner-chain cycle. In this choreography, the resulting
`FUTEX_CMP_REQUEUE_PI` return is `-EDEADLK`; the kernel then enters
`remove_waiter()` while the CMP caller differs from the proxy waiter. That is
the exact wrong-task case described by the upstream fix.

The other outcomes do not preserve the primitive:

- A positive requeue completes normal proxy-lock handling and later PI
  cleanup; the V59/V61/V62 controls do not produce the stale state.
- Validation and fault errors that happen before the proxy waiter is
  installed do not leave its stack waiter in `pi_blocked_on`.
- The pthread and compat-waiter routes both reach the same PI-futex
  requeue/rollback code.
- `RMG_DIAG_PI_ABORT_ON_EDEADLK` only suppresses the signal and overlay after
  the syscall returns. It cannot change or undo the cleanup inside the
  kernel syscall.

Therefore there is no supported way in the checked R9Q port to keep this
CVE-specific stale-waiter primitive while avoiding the error rollback. CPU
placement and timing can change whether the surrounding route reaches later
stages, but they cannot correct `remove_waiter()`'s task selection. A kernel
with the upstream fix would remove this payload's primitive rather than make
the same CVE route usable.

## Decision

The CPU6-preferred build remains useful as a build-only placement diagnostic,
but it cannot resolve the `EDEADLK` cleanup problem. Do not run that artifact
or the CFI write/readback candidate on this firmware. Further work toward
temporary root needs a different vulnerability/trigger design or a vendor
kernel/source change; an upstream CVE fix is a repair, not an exploit route.

No kernel or system image was changed. The relevant prior evidence is in the
[rtmutex crash audit](SM-G990B-G990BXXSLIZH2-rtmutex-source-audit-20261211.md),
[V69/V70 comparison](SM-G990B-G990BXXSLIZH2-V69-V70-20261212.md), and
[CPU6 affinity follow-up](SM-G990B-G990BXXSLIZH2-cpu6-affinity-followup-20261213.md).
