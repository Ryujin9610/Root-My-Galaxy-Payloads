# SM-G990B G990BXXSLIZH2 dynamic COW consumer-role diagnostic (2026-12-13)

## Summary

The first one-attempt run exposed a real consumer/helper selection collision:
both selected CPU4 under mask `0x5f`. The coordinated follow-up publishes the
consumer's verified CPU and excludes it from the helper selector. On the
follow-up mask `0x3f`, the consumer pin was verified on CPU4 and the helper
selector chose CPU5; the passive observer sampled on CPU1. The helper's
post-pin effective mask was not logged, so its actual execution CPU remains
unverified. The monitor observed a blocked state, the overlay check passed,
and the pagemap changed from file-backed to non-file-backed. This confirms the
selector collision was removed for that live mask and the COW diagnostic
reached its expected stop.

The follow-up remained COW-only. Its generic consumer and all CFI, pipe,
physical read/write, root, and KernelSU continuation stages were disabled.
Therefore its zero consumer calls and `route_signal=0` do not mean the
coordinated selector collided; they also do not demonstrate a full exploit
success. No temporary root or KernelSU load was obtained.

## First run: collision build

### Device and build

- Device: Samsung Galaxy S21 FE 5G (`SM-G990B`, `r9q`)
- Firmware: `G990BXXSLIZH2`; Android 16 / API 36
- Fingerprint: `samsung/r9qxeea/r9q:16/BP2A.250605.031.A3/G990BXXSLIZH2:user/release-keys`
- Kernel: `5.4.289-qgki-32192773-abG990BXXSLIZH2`
- RMG Next: `0.13+local.af081c2 (29302758)`; Shizuku was running and granted
- Profile: `r9q-G990BXXSLIZH2`
- Source base: `2a242bedfcf1c76e705434ede117e43b1a3aaa9f`, plus guarded CFI
  diagnostic logging, single-attempt protections, and the role-aware COW
  consumer selector
- Artifact: `build/cow-only-dynamic-roles-20261213/cve-2026-43499-app.so`
- Size: 191,400 bytes
- SHA-256: `7155fe0c01773ab0e4006c64f38b83f8984f6a99fc53a964c5c5464af0a0eacd`
- Toolchain: Android NDK r27c

RMG Next's run screen and console identify the imported local payload by name
and matching digest. The app separately prepared and verified its KernelSU
service, but did not reach the loader stage.

The build was a guarded, one-route COW-only diagnostic. CFI writes, pipe
reclaim, physical read/write, root continuation, and KernelSU loading were
disabled. The dynamic selector was compiled only for this passive COW-only
profile. The `RMG_DIAG_PI_ABORT_ON_EDEADLK` guard was not enabled, so this
build continued into the signal/readiness path after the futex syscall returned
`EDEADLK`; it did not enable any later root stage.

### Run evidence

The consumer selector widened its affinity to the effective mask `0x5f` and
successfully pinned it to CPU4. Its checkpoint listed the configured roles as
consumer 4, waiter 6, helper 5, and observer 0. However, the passive-observer
path later chose CPU4 as the live readiness/mprotect helper because CPU5 was
not in the effective mask. The helper's own log confirms `core=4`; therefore
the actual consumer and helper roles collided. The previous report's statement
that the roles were distinct was incorrect.

The descriptor preflight returned 118 ready descriptors and passed validation.
The controller's `FUTEX_CMP_REQUEUE_PI` call returned `-1` with errno 35
(`EDEADLK`). The signal handler then entered the readiness route. The passive
monitor collected 44 polls and zero blocked samples; its first and last state
were `R` (ASCII 82). The pselect call returned 118 after the recorded 600 µs.

The readiness gate recorded `blocked=0`, `overlay=1`, `calls=0`,
`success=0`, and `route_signal=0`. The COW walk therefore never ran. The
pagemap sample changed from file-backed to anonymous, but the accompanying
proof recorded no dirty/write evidence. The canary scan found zero changed
chunks among the 501 of 512 order-3 pages it could read; the remaining 11
pages make this an incomplete negative result. Neither observation proves a
usable overwrite.

### Comparison with the earlier successful pointer-readback route

The 2026-12-13 pointer-readback run also saw `EDEADLK`, but it used a different
role setup and reached the CFI pointer readback. Its waiter was on CPU0, its
consumer was verified on CPU6, and the mprotect helper later pinned to CPU5
under mask `0x6f`. The route recorded 754 monitor polls, a `D` state (ASCII
68), and a 21,169 µs pselect. Its readiness signal passed and the fops pointer
readback matched. The details are in the [pointer-readback report](SM-G990B-G990BXXSLIZH2-cfi-pointer-readback-20261213.md).

| Observation | Pointer-readback run | Dynamic consumer-role run |
| --- | --- | --- |
| Waiter / consumer / live helper | 0 / 6 / 5 | 6 / 4 / 4 |
| Effective mask at helper placement | `0x6f` | `0x5f` |
| Monitor polls / final sampled state | 754 / `D` (68) | 44 / `R` (82) |
| pselect duration | 21,169 µs | 600 µs |
| Readiness route signal | 1 | 0 |
| CFI pointer readback | matched | not reached |

The coordinated follow-up below fixes that selector mismatch by publishing
the verified consumer CPU before the passive helper chooses its live CPU. Its
mask and diagnostic mode differ from both earlier runs, and the helper's
post-pin affinity was not captured, so the results do not prove that effective
CPU placement alone caused the earlier pointer-readback success.

The route log recorded step 33 at its COW-only pre-CFI guard. RMG Next wrapped
the stopped exploit process as code 255 and displayed **Failed at: Running
kernel exploit**. This first run is neither a temporary-root result nor a
KernelSU load failure.

![RMG Next reports failure before CFI or KernelSU loading](images/SM-G990B-dynamic-consumer-role-failure-2026-12-13.png)

## Coordinated COW-only follow-up (2026-12-13)

### Linker correction

The first import of the coordinated build failed before the payload ran. The
linker reported `cannot locate symbol route_consumer_role_cpu`: the shared
atomic was defined only when `RMG_DIAG_PI_DYNAMIC_ROUTE_ROLES` was enabled,
while this build enabled `RMG_DIAG_COW_DYNAMIC_CONSUMER_ROLE`. The definition
guard now covers either feature. The failed import's hash was
`5039cd8427efa847df313e5009e7bca21e233b40bc259bce32a98f2ad70d6f98`; it did
not enter the exploit route.

### Build and run

- Artifact: `build/cow-only-coordinated-roles-20261213/cve-2026-43499-app.so`
- Size: 191,632 bytes
- SHA-256: `cae321a516ec44d7dd7709a4345ac9dc429193a40179e0b0c2471944d6fe393c`
- Base: `a3c7be7` plus coordinated role publication, helper collision
  exclusion, and the linker-definition fix
- Mode: one-attempt COW-only readiness diagnostic; CFI, pipe continuation,
  physical read/write, root continuation, and KernelSU loading disabled
- RMG Next: `0.13+local.af081c2 (29302758)`; the local payload hash was
  confirmed in the run log, and the source KernelSU service was prepared
- Settings: “Disable KernelSU modules” was off; system-partition protection
  was on

The live CPU mask was `0x3f` (CPUs 0–5); the kernel's core-control snapshot
reported CPUs 6–7 isolated. The requested waiter CPU6 was unavailable and the
runtime fell back to CPU0. The consumer requested and verified CPU4. The
passive helper selector chose CPU5 and the mmap-locker log reported `core=5`;
the passive observer sampled on CPU1. These selector choices were distinct,
but this build did not emit the helper's post-pin effective mask, so actual
helper execution on CPU5 was not independently verified.

The controlled reclaim scan selected one group after 84 slots across four
groups; kernel-page preparation took 146,526 ms. `FUTEX_CMP_REQUEUE_PI` again
returned `-1/EDEADLK`. The monitor recorded a blocked sample, the mmap helper
was observed in state `D` (68), and the overlay preflight returned 112 with
`overlay=1`. The pselect duration was 3,663 µs. The COW pagemap entry changed
from `a100000000000000` (present, file-backed) to `8100000000000000` (present,
non-file-backed); `mprotect` returned 0.

The COW-only guard stops the generic spinning consumer, so this diagnostic
reported `calls=0`, `success=0`, and `route_signal=0`, then stopped before CFI.
Its COW proof also recorded no dirty/write evidence, and the canary scan read
501 of 512 order-3 pages, so the negative canary result is incomplete. RMG
Next displayed code 255 at **Running kernel exploit**. This was the planned
pre-CFI diagnostic stop, not root acquisition; the KernelSU stage was not
reached.

After the run, ADB remained available. The phone reported shell UID 2000,
SELinux Enforcing, no `kernelsu` entry in `/proc/modules`, and no
`/dev/ksu` or `/dev/ksud` nodes. RMG Next's home screen still showed KernelSU
as **Not loaded**. At 17:42 local time, `/proc/uptime` was 4,308 seconds; the
device had not rebooted during this run. `ro.boot.bootreason` remained
`kernel_panic,bug`, consistent with the earlier bundled-checker panic
documented above. No partition operation was performed.

![RMG Next shows the COW-only run stopped before KernelSU loading](images/SM-G990B-coordinated-cow-roles-2026-12-13.png)

## Kernel checker crash is a separate event

Earlier in the same session, the separate RMG Next **Test this phone** action
ran the app's bundled `libpoc64.so` vulnerability probe, not the imported local
payload. Android's DropBox record
`SYSTEM_LAST_KMSG_71_20261213_163041_KP` shows a kernel panic in
`rt_mutex_adjust_prio_chain()` reached through `futex_lock_pi()` from the
`libpoc64.so` process. That reboot belongs to the bundled checker. It is not a
crash from the COW-only payload run documented here, and the checker's reboot
result is not evidence that RMG or KernelSU succeeded.

## Device state after the first payload run

Read-only ADB checks still identify the expected firmware and kernel. The
device reports `boot_completed=1`, shell UID 2000, and SELinux Enforcing.
`/proc/modules` contains no `kernelsu` entry, and `/dev/ksu`, `/dev/ksud`, and
`/proc/ksu` are absent. Since the run stopped before KernelSU loading, these
checks do not test whether the KernelSU service can load after a successful
temporary-root stage. The RMG Next module-install setting likewise had no
effect on this run; there was no KernelSU loader or module-install stage.

## Assessment and next step

The coordinated selector fixes the observed CPU4/CPU4 collision for the
`0x3f` live mask, and the follow-up reached the blocked monitor and valid COW
overlay checks. It did not establish the generic consumer's scheduler call,
the CFI pointer readback, a kernel read/write primitive, temporary root, or
KernelSU loading. The earlier pointer-readback result remains the strongest
positive evidence for this port and argues for continuing with the existing
payload rather than replacing it from scratch.

The next work should stay offline: compare the successful pointer-readback
trace with the new role and COW evidence, and prepare a role preference that
uses CPU6 when it is live while falling back to an allowed CPU distinct from
the helper. Do not launch another owner-chain `EDEADLK` route yet. The
[V69/V70 source comparison](SM-G990B-G990BXXSLIZH2-V69-V70-20261212.md) and
[rtmutex binary audit](SM-G990B-G990BXXSLIZH2-rtmutex-source-audit-20261211.md)
document the panic risk in this error path; the current run's survival does
not remove that risk. The positive-requeue V59 control also does not prove it
creates the stale PI-waiter state this route requires. There is still no
evidence to enable CFI writes, root continuation, or KernelSU continuation.

The first run's build files and captures remain under
`build/cow-only-dynamic-roles-20261213/`. The follow-up build, full UI log,
XML hierarchy, and screenshot remain under
`build/cow-only-coordinated-roles-20261213/`; the follow-up screenshot is also
included at `docs/images/SM-G990B-coordinated-cow-roles-2026-12-13.png`.
