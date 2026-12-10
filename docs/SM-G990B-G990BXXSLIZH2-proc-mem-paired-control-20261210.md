# Paired proc-mem retention control attempt

Run date: 2026-12-10. Device: Samsung Galaxy S21 FE `SM-G990B` (`r9q`), Android 16 / SDK 36, firmware `G990BXXSLIZH2`, kernel `5.4.289-qgki-32192773-abG990BXXSLIZH2`.

## Design

The standalone helper [`support/diagnostics/mm_proc_control.c`](../support/diagnostics/mm_proc_control.c) gained an immediate-close condition. Each condition opened 16 ordinary `/proc/<pid>/mem` descriptors while their child processes were alive, then either closed them immediately before child exit or retained them for 120 seconds after all children were reaped. Each condition also ran the same independent cohort of 128 live child processes for 20 seconds. An independent ADB-shell sampler read `/proc/slabinfo` during each observation window. The helper ran as UID 2000 and had bounded process counts, an alarm watchdog, and a parent-death signal.

Separate clean boots were used to avoid carrying the previous run's high-water slab allocation into the next condition. Android startup produced different settled cache sizes on those boots, so the baseline was not successfully matched.

## Immediate-close condition

- Boot ID: `2195288d-c919-444b-9772-f15bed7555b5`.
- After the initial startup change, 24 baseline samples from device uptime 66.87 through 184.75 stayed at 476 active objects / 476 total objects / 14 slabs.
- The helper reported 16 descriptors opened, 16 closed before child exit, zero open failures, and 16 children reaped. It then observed for 120 seconds.
- All 128 burst children were created, held for 20 seconds, and reaped. During the burst, the independent sampler observed 544 / 544 / 16 at uptime 240.20.
- The cache stayed at 544 objects / 16 slabs through the 24-sample observation window ending at uptime 342.92.
- Change from the settled baseline: **+68 objects / +2 slabs**.

## Retained-FD condition

- Boot ID: `05639f91-fa31-4d3f-b1fd-c7f7daab6a3e`.
- The baseline stayed at 408 / 408 / 12 through eight 5-second samples from uptime 47.94 through 83.67 and a later independent read at uptime 109.46.
- The helper reported 16 descriptors opened, zero open failures, and 16 children reaped, then held the descriptors for 120 seconds. It closed all 16 successfully at the end of the hold.
- All 128 burst children were created, held for 20 seconds, and reaped. During the burst, the independent sampler observed 510 / 510 / 15 at uptime 274.42.
- All 115 samples through uptime 387.39 stayed at 510 objects / 15 slabs, including samples after the burst ended and after the held descriptors closed.
- Change from the settled baseline: **+102 objects / +3 slabs**.

## Matching check and interpretation

The settled baselines differed by 68 objects / two slabs (476 / 14 versus 408 / 12). The retained condition's one-slab larger growth therefore cannot be attributed to descriptor lifetime; startup activity and global slab-cache state varied by more than that difference. Both conditions showed that 128 live address spaces can cause new `mm_struct` slabs to be allocated, and both counters stayed at the high-water values after all children and proc-mem descriptors were gone.

A third clean boot had a stable 442 / 13 reading across 70 samples from uptime 62.65 through 140.32, so it did not match the 408 / 12 retained baseline. No further unpaired condition was run. The result remains inconclusive about whether the 16 retained files kept individual `mm_struct`s alive; `/proc/slabinfo` does not report object identity or `mm_count`.

The phone remained on the expected firmware and kernel, with `low_power=0`, SELinux Enforcing, and shell UID 2000. All child processes were reaped, all opened descriptors were closed, and the temporary helper was removed. No exploit, root, KernelSU, or kernel-writing operation ran.

Raw per-boot samples and command summaries are retained locally under `build/mm-proc-control-paired-20261210/`.
