# SM-G990B / G990BXXSLIZH2 V36 proc-fallback service attempt

- **Date:** 2026-12-12
- **Device:** Samsung Galaxy S21 FE, SM-G990B (`r9q`), Android 16 / API 36
- **Firmware:** `G990BXXSLIZH2`
- **Kernel:** `5.4.289-qgki-32192773-abG990BXXSLIZH2`
- **RMG Next:** `0.13+local.af081c2 (29302758)`
- **Run ID:** `25b859eb-326c-4792-ae52-ced4ba8d96d5`
- **Catalog commit:** `29b3f40987ca9a49e55d6f77555516765ae07fc9`

## What ran

RMG Next used the exact `r9q-G990BXXSLIZH2` profile through Shizuku and ran
one attempt with the imported local exploit `rmg-v36-cve-2026-43499-app.so`.
Its SHA-256 was
`1fc97396e18803cc72610a1f097e9fdbde51098373bceb1b9935e6fafbcaf6ce`. The
matching build manifest identifies source HEAD
`9166326f7e989dda15142763d3fa5cf4ba0d173f`.

The proc-fallback KernelSU service was downloaded and hash-verified before
the run (SHA-256
`1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77`).
The app setting `load_kernel_su=true` was enabled and
`disable_ksu_modules=false` left modules enabled. The user reports that no
KernelSU modules are installed. Boot-root, reroot-at-boot, and restart-after-
root stayed off; partition read-only mode stayed on.

## Run result

The payload reported `CMP_REQUEUE_PI ret=-1 errno=35 (EDEADLK=35)`. The
readiness/COW route then passed its observed trigger gate:
`blocked=1 overlay=1 calls=1 success=1 route_signal=1`. Its canary scan was
incomplete (`501/512` order-3 chunks), so the no-change result does not cover
the full reclaim stream. The CFI configfs write and readback each returned
35 bytes. The controlled-mm scan later reported a full 34-slot group, then
`controlled pipe optional guard fd=-1 buddy=0000000000000000`.

The latest app-private record, `run-history.new.json`, remains marked
`Running` because the phone reboot interrupted finalization. Its last durable
payload line is the optional pipe-guard result. It contains no successful root
result, physical read/write result, or KernelSU-load result. The verified
service was prepared but never reached the loader stage. KernelSU Manager was
therefore not reopened for this run.

## Panic evidence

DropBox entry `SYSTEM_LAST_KMSG_66_20261212_225235_KP` was recorded at
2026-12-12 22:52:35 local time. It reports a fatal kernel panic in PID 20449
(`sh`), with this stack:

`usercopy_abort+0x90/0x94`
`__check_heap_object+0x124/0x140`
`__check_object_size+0x114/0x1f0`
`simple_read_from_buffer+0x60/0xb4`
`configfs_read_file+0xf0/0x160`

The process-ancestry capture identifies PID 20449 as a child of PID 26432,
the payload shell for this run. This ties the faulting task to the run, but
the trace does not identify the configfs attribute or the exact buffer
address that failed hardened usercopy.

The strongest source-level lead is the imported V36 binary’s age. Its source
HEAD (`9166326`) predates the V40 fix in commit `c6877f61ee3f055fbc91b224a93eec26a501ed97`.
That fix removed reads through the static `data_addr(KMALLOC_CACHES)` alias
because, on this firmware, it resolves to an unrelated SLUB object and
hardened usercopy can panic in `configfs_read_file`. The recovered stack and
the run’s pipe-preparation stage are consistent with that known hazard, but
the absent cache-gate checkpoint means the exact triggering read is not
proven. See the [V38–V40 source review](SM-G990B-G990BXXSLIZH2-V38-V39-V40-20261210.md)
and the current [cache-reader implementation](../src/targets/r9q-G990BXXSLIZH2/port/pipe.c#L1154).

## Post-reboot state

Android completed boot on the same fingerprint and kernel. The boot ID is
`80130837-ca2a-4bb8-a6c4-4d9f686dd4ce`, and
`ro.boot.bootreason=kernel_panic,bug`. ADB remained shell UID 2000; no
`/dev/ksu`, `/proc/ksu`, `/sys/class/misc/ksu`, or
`/sys/module/kernelsu` was present, and no KernelSU module appeared in
`/proc/modules`. The fact that module loading was enabled did not affect this
run because the payload never reached the KernelSU loader.

## Next step

Do not rerun this imported V36 binary unchanged. Build the same route from a
source revision containing the V40 cache-alias fix, add durable checkpoints
around the cache-gate reads, and review the result before another phone
attempt. Keep KernelSU loading enabled and leave module disabling off for a
future attempt; that setting can only be evaluated if the exploit first
reaches KernelSU loading.

The local evidence is retained under the ignored
`build/v36-proc-fallback-run-20261212/` directory: both RMG history snapshots,
the DropBox kernel log, process ancestry, and post-reboot device summary.
No boot, recovery, system, or vendor partition was flashed.
