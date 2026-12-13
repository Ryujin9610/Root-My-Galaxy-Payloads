# SM-G990B / G990BXXSLIZH2 — CFI pointer readback diagnostic (2026-12-13)

## Result

One bounded RMG Next run passed the readiness/COW route and read back the
expected `ashmem_misc.fops` pointer value. The read returned 8 bytes with
`errno=0`, and the observed value matched the diagnostic's expected
`fake_fops` pointer. The payload then deliberately stopped with internal
status 42 before any CFI write, pipe, physical read/write, root continuation,
or KernelSU loading.

This is a meaningful partial exploit result, not a root result. It confirms
the route reached the pointer-redirection state and could read that one
pointer through the configfs read callback. It does not establish a general
kernel read/write primitive, CFI write success, pipe access, physical memory
access, or a working KernelSU driver.

## Device and build

- Device: Samsung Galaxy S21 FE 5G, SM-G990B (`r9q`).
- Firmware: `G990BXXSLIZH2`; Android 16 / API 36.
- Fingerprint: `samsung/r9qxeea/r9q:16/BP2A.250605.031.A3/G990BXXSLIZH2:user/release-keys`.
- Kernel: `5.4.289-qgki-32192773-abG990BXXSLIZH2`.
- Source branch: `r9q-g990b-lizh2`, base HEAD `6ebd3b2` plus the diagnostic changes in this commit.
- Artifact: AArch64 `cve-2026-43499-app.so`, 193,656 bytes.
- SHA-256: `fc083bfca64cc0700c0484dcc271e712493a12ca5c447d7e23f66eda5ec31292`.
- Toolchain: Android NDK r27c.
- RMG Next: `0.13+local.af081c2 (29302758)`; exact SM-G990B / kernel 5.4.289 profile selected, Shizuku running and granted.
- KernelSU Manager: v3.3.0.

RMG Next confirmed the imported local payload and verified the KernelSU service
download before the run. The app log's generic route preamble still printed
`attempts=24`; the payload-specific supervisor and attempt records both show
one attempt (`attempts=1`, `exploit attempt=1/1`), and the durable trace has
one readiness attempt.

## Diagnostic boundary

The new `RMG_DIAG_CFI_POINTER_READBACK_ONLY` mode is compile-guarded for an
app payload, durable logging, and exactly one readiness route. It rejects
CFI-only and physical-RW proof modes, pipe paths, and custom root helpers. It
forces the readiness route, limits the preload supervisor and legacy pselect
route to one attempt, reads the ashmem fops pointer, records the comparison,
and unconditionally returns before CFI writes or later stages.

Run settings were:

- KernelSU modules allowed (the user reported none are installed).
- System-partition protection enabled.
- Screen-off-during-run disabled.
- Physical read/write, pipe continuation, custom root helper, and root continuation disabled.

The code sets `fops_backing_retention_required` before the readback so the
route's backing remains retained while the global pointer can reference it.
Because that temporary kernel state must not be left live after the diagnostic,
the logs were captured and a normal ADB reboot was performed afterward. No
system image or partition was written.

## Run evidence

The RMG Next log records the imported-local payload hash, the verified
KernelSU service, and a single preload supervisor attempt. Effective CPU
placement was revalidated at payload entry and before the route trigger. The
payload selected waiter CPU 0, helper CPU 4, and consumer CPU 6 under allowed
mask `0x5f`; the runtime helper refresh later selected CPU 5 and retained
consumer CPU 6 under mask `0x6f`.

The route then recorded `CMP_REQUEUE_PI` returning `-1/EDEADLK`, delivered
`SIGUSR1` to the waiter, entered the readiness overlay, and passed the route
signal gate. The COW pagemap record changed from a present file-backed entry
before `pselect` to a present non-file entry afterward. The checkpoint
`readiness-cow-only-stop-before-cfi` recorded `1/1`.

The pointer readback checkpoints record:

```text
fops-readback-result: 8 bytes, errno 0
fops-readback-value: observed value equals expected fake_fops value
cfi-pointer-readback-only-stop: passed, prior step 0
readiness-attempt-status: 42
cfi-pointer-readback-run-stop: 42
```

The source confirms status 42 is the intentional stop after a successful
readback. `try_cfi_stage()` returns false in this mode, and `run_exploit()`
returns before the normal continuation paths. The detailed app UI displayed
failure code 255 at **Running kernel exploit**, with generic Shizuku error
wording. That UI code is not the payload checkpoint status; the durable
payload trace proves the planned status-42 stop occurred after the pointer
match.

![RMG Next reports the deliberate stop at the kernel-exploit stage](images/SM-G990B-fops-readback-failure-2026-12-13.png)

## KernelSU and reboot status

KernelSU loading was not reached. After the run, KernelSU Manager displayed
**Not supported** and identified the device's 5.4.289 kernel; it did not show
an active KernelSU status. Before reboot, `/dev/ksu` was absent and ADB
reported `uid=2000(shell)`. After the normal reboot, `/dev/ksu` remained
absent, `sys.boot_completed` was `1`, and the phone returned on the same
firmware and kernel. The boot reason was `reboot,shell`; there was no panic.

![KernelSU Manager reports the phone's QGKI kernel as unsupported](images/SM-G990B-fops-readback-kernelsu-2026-12-13.png)

## Interpretation and next step

The earlier uncertainty about whether the readiness route could reach the
CFI pointer stage is reduced: this one run reached it and matched the
expected pointer. The remaining gap is downstream. KernelSU's unsupported
manager state and absent `/dev/ksu` are expected because this diagnostic
stopped before the loader; they do not prove that the prepared service would
or would not load after root.

Do not rerun this readback-only artifact unchanged; it has already answered
its question. The offline review of the CFI write, cleanup, and backing
lifetime path is in the [CFI write/restore review](SM-G990B-G990BXXSLIZH2-cfi-write-restore-review-20261213.md).
It found that the guarded write/readback stop can leave the global fops
pointer redirected and requires a reboot. That candidate still depends on
the owner-chain `EDEADLK` route, so it remains offline until that trigger risk
is resolved.

The local build manifest and captured full UI/checkpoint/ancestry logs are in
`work/payload-source/build/readiness-fops-readback-only-20261213/`.
