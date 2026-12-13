# SM-G990B / G990BXXSLIZH2 — refreshed fdset diagnostic (2026-12-13)

## Result

One RMG Next run used the rebuilt local payload. The refreshed descriptor-set
preflight passed exactly, and the post-gate waiter sequence reached the COW
route and CFI test. The later pipe-page child failed to collect a complete
34-object `mm_struct` slab group, so RMG Next ended the run with code 255 at
**Running kernel exploit**. No root or KernelSU load was obtained.

## Device and build

- Device: Samsung Galaxy S21 FE 5G, SM-G990B / `r9q`.
- Firmware: `G990BXXSLIZH2`, Android 16.
- Kernel: `5.4.289-qgki-32192773-abG990BXXSLIZH2`.
- Source branch: `r9q-g990b-lizh2`; source HEAD: `9836bdc`.
- Artifact: AArch64 `cve-2026-43499-app.so`, 195,944 bytes.
- SHA-256: `019ae347588d867920a66873251eba1df79539df3028ccc03da8c186850a0cbc`.
- RMG Next: `0.13+local.af081c2 (29302758)`; exact G990B / kernel 5.4.289 profile selected.
- RMG Next confirmed it used the imported local payload with the matching hash. The KernelSU service downloaded from the selected source and passed its verification.

The run started at 11:48:05 and completed at 12:01:00 local time (12m55s).
Module disabling was off, system-partition protection was on, and the screen
stayed awake. The build had physical read/write proof, root continuation, the
custom root helper, and KernelSU loading disabled.

## Diagnostic findings

### Refreshed fdset and waiter gate

The post-refresh `select()` preflight returned 115 ready descriptors, exactly
matching the 115 expected bits. The mismatch mask was zero and validation
passed (`fdset-preflight-ready-count: 115/115`;
`fdset-preflight-validation: valid=1, mismatch=0`). The route chose and
verified waiter CPU0, helper CPU4, and consumer CPU5.

The trace records a post-gate runnable sample at poll 22, then a D-state
decision at poll 698. The final recheck confirms the trigger gate, runnable
state, and `pselect` active both before and after the recheck; the monitor had
not stopped. The route summary reports `blocked=1`, `overlay=1`,
`calls=1`, `success=1`, and `route_signal=1`. This run therefore passed the
strict post-gate R-then-D waiter gate that blocked earlier attempts.

The COW walk completed once (`calls=1`, `success=1`, 21 µs), and `pselect`
returned 115 after 25,701 µs. The after-pselect canary scan covered 501 of
512 order-3 pages and found no changed chunks, but it was incomplete; it
cannot prove the remaining 11 pages were unchanged.

### Pipe-page collection failure

The configfs CFI test write and read each returned the full 35 bytes with
`errno=0`, and execution proceeded to the pipe-page child. The child then
ran the controlled `mm_struct` collection scan through 192 passes. It ended
with 32 candidate groups and no selected full group
(`mmcollect-scan-end: group_count=32, selected=0`), followed by
`mmcollect-child-failed`. The pipe handoff reported `got=0`, `expected=8`,
and status 65280. The source requires one complete group of 34 descriptors;
the scan did not produce it.

Because the child failed before marker correlation, the cache-table recheck
did not run. This attempt provides no cache-gate result and no physical
read/write proof. Root continuation and the KernelSU loader were not reached.

### Offline comparison with earlier full-group scans

The run-history contains two distinct controlled-mm collections in this same
attempt. The earlier controlled-reclaim collection reached 34/34 slots on
attempt 184, then reported `controlled reclaim optional guard fd=-1`; it did
not have a buddy guard. The later pipe-child collection is the one that failed:
one candidate reached 32/34 at attempt 87, but no candidate reached 34/34
before the 192-pass bound. The durable checkpoints agree: the first scan ended
with `a=22, b=1` (22 candidate slab bases, full group selected), while the
pipe-child scan ended with `a=32, b=0` (32 candidate bases, no full group).
Here `a` is the number of candidate bases and `b` is the selected-group flag;
`a=32` does not mean a group had 32 objects.

The older V36 run-history contains two separate 34/34 completion events, at
attempts 42 and 75. Its run then stopped later in pipe preparation and suffered
a configfs hardened-usercopy panic; those completions show that full groups
were observed, not that the old artifact was safe or that the later pipe path
worked. The current run likewise proves that at least one collection in its
pipeline can fill a group. The failure is specific to the later pipe-child
collection under its allocator state.

The current artifact did not emit the final occupancy histogram or per-group
slot counts. Both existing trace options are disabled by default in
`port/common.h`. The attempt records show a 32/34 milestone for one base, but
not whether its last two slots were missed, duplicated, or displaced before
the scan ended. This evidence does not justify increasing the 192-pass limit
or changing the allocator strategy.

## KernelSU and device status

RMG Next reported KernelSU **Not loaded**. `adb shell id` remained
`uid=2000(shell)`, and `/dev/ksu` was absent. KernelSU Manager v3.3.0 reported
**Not supported** and says it currently supports only GKI kernels; the phone
is running the 5.4.289 QGKI kernel. Since this run failed before the loader
stage, it does not test whether the prepared KernelSU service can load on this
device. The phone stayed connected and did not reboot during the run.

![RMG Next failure at the kernel-exploit stage](images/SM-G990B-readiness-fdset-refresh-failure-2026-12-13.png)

![KernelSU Manager reports the current kernel as unsupported](images/SM-G990B-readiness-fdset-refresh-kernelsu-2026-12-13.png)

## Next step

Keep the per-page fdset rebuild and fail-closed preflight. For the next
diagnostic build, enable `RMG_DIAG_MM_SCAN_OCCUPANCY_TRACE` and
`RMG_DIAG_MM_SCAN_GROUP_OCCUPANCY_TRACE` with durable checkpoints, and label
the caller for each collection. Keep the 192-pass bound and all physical
read/write, root-continuation, and KernelSU-load paths disabled. This will
record the final occupancy of each candidate slab for both collector calls,
so the next change can address the observed miss without guessing. Do not
label this run a cache-gate miss or rerun the same artifact unchanged.

The build manifest, flags, full RMG Next history, and checkpoint log are in
the local workspace under
`work/payload-source/build/readiness-fdset-refresh-20261213/`.
