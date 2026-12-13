# SM-G990B G990BXXSLIZH2 dynamic COW consumer-role diagnostic (2026-12-13)

## Result

The one-attempt RMG Next run verified that the COW consumer could dynamically
select and pin to an allowed CPU distinct from the waiter, helper, and observer.
It did not get past the PI-futex route: `FUTEX_CMP_REQUEUE_PI` returned
`-1/EDEADLK`, the waiter was never observed blocked, and the readiness COW walk
made zero calls. RMG Next reported code 255 at **Running kernel exploit**. The
payload stopped before CFI, pipe work, physical read/write, root continuation,
and KernelSU loading.

## Device and build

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

## Run evidence

The selector widened the consumer's affinity to the effective mask `0x5f`,
then selected CPU4 successfully. The recorded roles were consumer 4, waiter 6,
helper 5, and observer 0; `verified=1` and the consumer was running on CPU4.
This resolves the placement question for the mask observed in this run, but
does not establish that the selector improves exploit success.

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

The route ended at its COW-only pre-CFI guard with status 33. RMG Next wrapped
the failed exploit process as code 255 and displayed **Failed at: Running
kernel exploit**. This is neither a temporary-root result nor a KernelSU load
failure.

![RMG Next reports failure before CFI or KernelSU loading](images/SM-G990B-dynamic-consumer-role-failure-2026-12-13.png)

## Kernel checker crash is a separate event

Earlier in the same session, the separate RMG Next **Test this phone** action
ran the app's bundled `libpoc64.so` vulnerability probe, not the imported local
payload. Android's DropBox record
`SYSTEM_LAST_KMSG_71_20261213_163041_KP` shows a kernel panic in
`rt_mutex_adjust_prio_chain()` reached through `futex_lock_pi()` from the
`libpoc64.so` process. That reboot belongs to the bundled checker. It is not a
crash from the COW-only payload run documented here, and the checker's reboot
result is not evidence that RMG or KernelSU succeeded.

## Device state after the payload run

Read-only ADB checks still identify the expected firmware and kernel. The
device reports `boot_completed=1`, shell UID 2000, and SELinux Enforcing.
`/proc/modules` contains no `kernelsu` entry, and `/dev/ksu`, `/dev/ksud`, and
`/proc/ksu` are absent. Since the run stopped before KernelSU loading, these
checks do not test whether the KernelSU service can load after a successful
temporary-root stage. The RMG Next module-install setting likewise had no
effect on this run; there was no KernelSU loader or module-install stage.

## Assessment and next step

The dynamic CPU selector did its job for the observed affinity mask. The
remaining failure is earlier: the constructed PI-futex route returns
`EDEADLK`, after which this build's readiness monitor did not observe a blocked
waiter and rejected the COW signal gate. The incomplete canary read cannot be
used to claim that all candidate pages were unchanged.

Do not repeat this artifact unchanged. Compare the owner-chain choreography
with the guarded V70 trace and the existing rtmutex source audit before another
device run. In particular, keep the `EDEADLK` abort guard enabled for any
diagnostic that is not explicitly investigating the post-error signal path.
A positive-requeue control is not by itself evidence that it creates the stale
PI-waiter state required by this route. The next decision should come from
read-only source analysis; this run provides no basis for enabling CFI, root,
or KernelSU continuation.

The build flags, manifest, compile log, RMG screen/XML, and durable checkpoint
logs are retained locally under
`build/cow-only-dynamic-roles-20261213/`; the runtime capture files are not
included in this report's commit.
