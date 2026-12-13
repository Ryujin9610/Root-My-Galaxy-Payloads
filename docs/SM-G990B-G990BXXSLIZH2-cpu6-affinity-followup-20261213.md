# SM-G990B G990BXXSLIZH2 CPU 6 affinity follow-up (2026-12-13)

## Comparison of the two recent runs

The pointer-readback run remains the strongest positive evidence for this
port. It passed the readiness signal gate and read back the expected
`ashmem_misc.fops` pointer. At the route trigger, waiter CPU 0 and consumer
CPU 6 were selected under mask `0x5f`; the helper later refreshed to CPU 5
under mask `0x6f`. The monitor recorded 754 polls, including a `D` state, and
`pselect` lasted 21,169 microseconds. The payload deliberately stopped after
the matching pointer read, before CFI writes, pipe access, physical
read/write, root continuation, or KernelSU loading.

The coordinated COW-only run used a different live mask, `0x3f`. Its
requested waiter CPU 6 was unavailable and the waiter fell back to CPU 0; the
consumer was verified on CPU 4. The helper selector chose CPU 5 and a blocked
`D` sample was observed, but the helper's effective affinity mask was not
recorded. The overlay preflight passed and `pselect` lasted 3,663
microseconds. The COW-only guard then stopped before CFI and the pointer
readback. `FUTEX_CMP_REQUEUE_PI` returned `EDEADLK` in both runs.

| Evidence | Pointer-readback run | Coordinated COW-only run |
| --- | --- | --- |
| Live mask | `0x5f`, later `0x6f` | `0x3f` |
| Waiter / consumer | CPU 0 / CPU 6 | requested CPU 6 fell back to CPU 0 / CPU 4 |
| Helper | CPU 4 initially, refreshed to CPU 5 | CPU 5 selected; post-pin affinity unverified |
| Waitpoint and `pselect` | `D` observed; 21,169 µs | blocked `D` observed; 3,663 µs |
| Readiness gate | passed | COW-only stop reached; no CFI readback |
| fops pointer | matched | not reached |

These runs differ in the effective mask, route mode, and downstream guard, so
they do not show that CPU placement alone caused the pointer-readback result.
They do support another build of the current port: the positive run used
waiter 0, consumer 6, and helper 5 after refresh, while the coordinated run
proved the consumer can fall back to CPU 4 when CPU 6 is isolated.

## CPU 6 preferred build

A separate one-attempt COW-only artifact was built with waiter CPU 0, helper
CPU 5, and consumer CPU 6 as the preference. The dynamic selector verifies
its chosen CPU and excludes the waiter, configured helper, and observer
preference. When CPU 6 is unavailable under mask `0x3f`, the selector falls
back to CPU 4. Under mask `0x6f`, it prefers CPU 6. The passive helper still
selects from the live allowed mask while avoiding the published consumer.

This build adds a narrowly guarded helper trace. After helper pinning it
records the effective affinity mask, mask population, current CPU, selected
CPU, and verification result to both the kernel log and the durable payload
log. It does not change the pin selection or enable strict placement.

- Local artifact: `build/cow-only-coordinated-cpu6-affinity-20261213/cve-2026-43499-app.so`
- Size: 192,400 bytes
- SHA-256: `61d92431a7301f127761b45df7a05182c700fed3d3bf690e98f85c72b9d0ea31`
- Format: AArch64 Android shared object, NDK r27c
- Attempt limits: one preload-supervisor attempt and one readiness route
- Disabled: CFI, pipe continuation, physical read/write, root continuation,
  and KernelSU loading

`llvm-readelf` confirmed the artifact is an AArch64 shared object and that it
defines `route_consumer_role_cpu`. The build completed with existing unused
code warnings and no errors. The tracked [build script](../support/diagnostics/build-cow-only-coordinated-cpu6-affinity.sh)
recreates it; the flags, compiler output, and manifest are under
`build/cow-only-coordinated-cpu6-affinity-20261213/`.

## Run boundary and next step

This artifact is build-only: it was not imported into RMG Next and was not
run on the phone. The route still invokes the same PI requeue path that
returned `EDEADLK`; earlier firmware analysis links that error path to
malformed PI waiter state and a kernel panic. COW-only mode prevents later
root stages, but does not remove that kernel-side risk. Do not treat this
build as a workaround for `EDEADLK` or as evidence that KernelSU can load.

The checked R9Q port has no separate trigger that avoids the owner-chain
`EDEADLK` path; the pthread and compat waiters enter the same PI futex
operations, and a positive requeue does not establish the stale waiter state.
See the [V69/V70 alternate-path review](SM-G990B-G990BXXSLIZH2-V69-V70-20261212.md#alternate-entry-path-assessment).
The current payload remains the right baseline because the pointer-readback
run is positive evidence. The next safe work is offline review of CFI write
and cleanup behavior, documented in the
[CFI write/restore review](SM-G990B-G990BXXSLIZH2-cfi-write-restore-review-20261213.md);
neither follow-up should run until the trigger risk is resolved. The exact
failure path is in the [rtmutex source audit](SM-G990B-G990BXXSLIZH2-rtmutex-source-audit-20261211.md).
