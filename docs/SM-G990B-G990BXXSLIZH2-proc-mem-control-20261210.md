# Standalone proc-mem cache-growth control

Run date: 2026-12-10. Device: Samsung Galaxy S21 FE `SM-G990B` (`r9q`), Android 16 / SDK 36, firmware `G990BXXSLIZH2`, kernel `5.4.289-qgki-32192773-abG990BXXSLIZH2`.

## Purpose and safety boundary

This test checked whether the unprivileged `/proc/slabinfo` view registers `mm_struct` slab expansion while ordinary proc-mem file descriptors remain open after their child processes exit. It used a standalone ADB-shell executable, not an RMG payload. It did not use the vulnerability, RMG Next, Shizuku, root, KernelSU, or any kernel-writing operation.

The helper source is [`support/diagnostics/mm_proc_control.c`](../support/diagnostics/mm_proc_control.c). Its bounded modes are `hold` and `close` (up to 32 child processes and 120 seconds) and `burst` (up to 256 child processes and 120 seconds). This initial run used 16 held descriptors for 120 seconds and 128 burst children for 20 seconds. Every child had a parent-death signal and an alarm watchdog. The later immediate-close comparison is documented in the [paired follow-up](SM-G990B-G990BXXSLIZH2-proc-mem-paired-control-20261210.md).

## Procedure

1. ADB shell read a baseline `mm_struct` row of 442 active objects, 442 total objects, 960-byte objects, 34 objects per slab, and 13 slabs.
2. The helper created 16 ordinary child address spaces, waited until each child was ready, and opened each `/proc/<pid>/mem` with `O_RDONLY`.
3. It released and reaped all 16 children while keeping their 16 proc-mem descriptors open for 120 seconds. All 16 opens succeeded; there were no open failures.
4. An independent ADB-shell sampler read `/proc/slabinfo` 115 times at roughly 1.15-second intervals, from uptime 12952.56 to 13082.83.
5. During the hold, a second helper invocation created 128 more ordinary child processes and held them live for 20 seconds. It then released and reaped all 128.
6. The first helper closed all 16 retained descriptors. The sampler continued through the end of its observation window.

## Results

- Before and during the 16-FD hold, samples stayed at 442 active objects / 442 total objects / 13 slabs.
- At device uptime 12970.71, while the hold descriptors were still open and the 128-process burst was live, the sampler observed 544 active objects / 544 total objects / 16 slabs.
- The cache therefore gained three slabs, each with 34 objects. The 128 burst children all exited and were reaped successfully.
- All 115 samples through uptime 13082.83 remained at 544 objects / 16 slabs, including the samples after the burst ended and after all 16 held descriptors had been closed.
- The hold helper reported `children=16 descriptors=16 open_failures=0 reaped=16`, then `descriptors=16 closed=16`. The burst helper reported `children=128 reaped=128`.
- The phone stayed on the same boot ID (`0b2dd223-e0c2-4df2-9dfc-1ecac6eda7b6`), firmware, and kernel. `low_power=0`, SELinux was Enforcing, the helper ran as UID 2000 (`shell`), and final available memory was about 1.97 GB. No crash or reboot occurred.

## Interpretation

The independent shell can observe slab expansion: the reported total object capacity rose by 102 objects when three new slabs were allocated. The burst created 128 fresh address spaces; if background activity was otherwise stable, the difference is consistent with at least 26 of those allocations using free capacity already present in the original slabs. This is an inference from the aggregate counts, not object-level attribution.

The flat 442 / 13 value during the proc-mem hold does not show that the FDs failed to retain their `mm_struct`s. Conversely, the later 544 / 16 value does not show that any of those 16 FDs caused the increase: the burst itself created the additional allocation demand. Counts stayed high after both cohorts exited and after the retained descriptors closed, so `/proc/slabinfo` does not promptly show object releases or slab-page return. These results fit the reviewed SLUB accounting behavior but do not expose `mm_count` or individual object ownership.

The aggregate-counter responsiveness check is complete. A matched retained-FD versus immediate-close comparison from a settled baseline could test for a net difference. Direct proof of the references still requires per-object refcount observation or kernel-side tracing unavailable to the current ADB shell.

The raw sampler output, final device snapshot, host/device hashes, and command results are retained locally under `build/mm-proc-control-20261210/run-20261210/`.
