# SM-G990B LIZH2 peer-port comparison (2026-12-13)

## Scope and answer

This read-only review compared public Root My Galaxy (RMG) payload repositories,
community ports, and forks that mention Linux 5.4.289. It focused on whether a
peer changed the exploit route in a way that explains a successful run on this
phone.

The strongest reference is a separate GhostLock project for the **exact**
SM-G990B / G990BXXSLIZH2 / `5.4.289-qgki-32192773-abG990BXXSLIZH2` target. Its
README reports two clean-boot temporary-root runs. Its documented trigger and
the key firmware constants match the current RMG target closely. The public
evidence does not establish that KernelSU loaded or that `/dev/ksu` worked.
This is a success claim in the repository README, not a result independently
reproduced in this review; the README does not include raw run logs.

Among the other RMG device profiles found on 5.4.289, I found no comparable
verified success. The S21 FE B2 fork is marked “Testing in progress,” the A73
port proposal remains unresolved, and the U3 root statement is anecdotal and
does not identify an RMG payload or method. The retained RMG V36 full-route
run is already the closest production-route comparison: it reached temporary
UID 0, while the current COW-only run cannot answer why GhostLock reports
success. CPU placement and launch context remain possible reliability
variables, but GhostLock publishes no logs to compare them. The evidence does
not support replacing the payload from scratch.

## Comparison table

| Reference | Device / build | Kernel | Public outcome | Relevance |
| --- | --- | --- | --- | --- |
| [GhostLock SM-G990B](https://github.com/k-o-n-t-o-r/ghostlock-sm-g990b) | SM-G990B / G990BXXSLIZH2 | `5.4.289-qgki-32192773-abG990BXXSLIZH2` | README claims two clean-boot runs to temporary UID 0; no persistence | Exact target and strongest comparison, but not an RMG feed/port and not independent validation |
| [Newazbenalam RMG payloads fork](https://github.com/newazbenalam/Root-My-Galaxy-Payloads) | SM-G990B2 / G990B2XXSJIZF1 | `5.4.289-qgki-32192773-abG990B2XXSJIZF1` | Status: “Testing in progress” | Same S21 FE family and 5.4.289 base, but a different model and firmware |
| [A73 payload PR #327](https://github.com/BuSung-dev/Root-My-Galaxy-Payloads/pull/327) | SM-A736B / A736BXXSCGZF1 | `5.4.289-qgki-32200428-abA736BXXSCGZF1` | Open/WIP; author says they could not get it to work | Demonstrates repeated image-specific offset corrections; different QGKI build |
| [SM-G990U3 support issue #60](https://github.com/BuSung-dev/Root-My-Galaxy-Payloads/issues/60) | SM-G990U3 / G990U3UESJIZA1 | `5.4.289-qgki-32192773-abG990U3UESJIZA1` | A commenter says they got root, but gives no method or logs | Same family of QGKI build, but not an RMG port result that can be compared |

“5.4.289” alone is not enough to transfer a payload. The full QGKI build
suffix, model, firmware, symbol offsets, allocator layout, and runtime checks
matter.

## Exact-target GhostLock comparison

### Route and launch configuration

The GhostLock README describes a `pselect6` copy-out COW pause while a
`sched_setattr` operation starts the PI walk, followed by fops redirection,
configfs-based kernel read/write, pipe physical read/write, and a UMH root
helper. That is the same general futex/rtmutex and COW-readiness design present
in the current RMG target; it is not evidence of an alternate exploit primitive.

The checked-in GhostLock runner uses a standalone ADB-shell `LD_PRELOAD` launch
and a separate root helper. It forces a reboot, waits for `sys.boot_completed`,
and sets `CONTROLLED_RECLAIM=1`, `READINESS_PAUSE=1`,
`READINESS_PTE_MB=16384`, one attempt, and a 900-second attempt timeout. The
optional `WAITER32` compatibility route exists in source, but the published
runner does not set it. See the [runner at the reviewed source commit](https://github.com/k-o-n-t-o-r/ghostlock-sm-g990b/blob/cf473b701c44d27df71d9485f8086407c5b3df9b/scripts/run.sh),
the [target header](https://github.com/k-o-n-t-o-r/ghostlock-sm-g990b/blob/cf473b701c44d27df71d9485f8086407c5b3df9b/src/targets/r9q-G990BXXSLIZH2/target.h),
and the [README chain description](https://github.com/k-o-n-t-o-r/ghostlock-sm-g990b#chain).

The current local target shares the principal firmware constants with that
GhostLock header:

| Target value | GhostLock | Local RMG LIZH2 | Meaning |
| --- | --- | --- | --- |
| `KIMAGE_TEXT_BASE` | `0xffffffc010080000` | `0xffffffc010080000` | Kernel image base |
| `P0_KERNEL_PHYS_LOAD` | `0x80080000` | `0x80080000` | Physical image load used by the P0 alias |
| `MM_STRUCT_SZ` / `MM_ORDER` | `0x3c0` / `3` | `0x3c0` / `3` | Allocator stride and slab order |
| `SKB_RECLAIM_SENDS` | `256` | `256` | Reclaim send count |
| tracefs event / caller offset | `73` / `0x002a5c80` | `73` / `0x002a5c80` | Firmware-specific slide leak site |
| readiness spray / `CORE` | `1` / `6` | `1` / `6` | Readiness route and configured core |

The local header is [`target.h`](../src/targets/r9q-G990BXXSLIZH2/target.h).
The local RMG implementation contains extensive diagnostics, adaptive role
selection, and guard paths around the shared route. Those additions can change
timing and launch behavior, but the code comparison alone does not establish
that they caused the reliability difference.

The 16,384 MiB PTE setting is **not** a difference in the full RMG Next route.
The production RMG app preloader explicitly sets `CONTROLLED_RECLAIM=1`,
`READINESS_PAUSE=1`, `READINESS_PTE_MB=16384`, one top-level exploit attempt,
and a 900-second timeout. The retained full-route V36 log records
`pte_mb=16384`, one top-level attempt, and the same timeout, matching the
GhostLock runner on those settings. The 2,048 MiB value is only the COW helper's
fallback if no launcher sets the variable; production RMG does set it.

There is a route-count difference in the historical full RMG build:
`RMG_DIAG_READINESS_ROUTE_ATTEMPTS=3` allowed up to three readiness-route tries
inside that one run. GhostLock's public runner sets one top-level exploit
attempt but does not publish a directly comparable per-route retry count.
RMG Next used Shizuku to launch the payload, while GhostLock's script uses an
ADB-shell `LD_PRELOAD` launch. These are comparison variables, but the
available logs do not establish which one affects reliability.

### Comparison with the retained full RMG V36 run

The current device already has a full-route comparison point. On 2026-12-10,
RMG Next ran the exact LIZH2 target through its physical read/write and temporary
root stages. Its validated runtime route settings included
`controlled_reclaim=on`, `readiness_pause=on`, and `pte_mb=16384`; the log
records `EXPLOIT_ATTEMPTS=1`, a 900-second timeout, and
`CMP_REQUEUE_PI ret=-1 errno=35 (EDEADLK=35)`. It reached
`done=1 root=1 read_ok=1 write_ok=1` and changed the worker UID from 2000 to 0.
The KernelSU module initialized, but its legacy `/dev/ksu` registration failed
with `-EEXIST`; the driver control fd could not be opened. See the [V36 run
record](SM-G990B-G990BXXSLIZH2-V36-20261210.md) and [full RMG history](../build/ksu-kmsg-root-repro-20261210/run-history.log).

| Checkpoint | GhostLock published run | Historical RMG Next V36 | Current imported RMG diagnostic |
| --- | --- | --- | --- |
| Target | Exact LIZH2 | Exact LIZH2 | Exact LIZH2 |
| Launcher | ADB-shell `LD_PRELOAD` | RMG Next via Shizuku | RMG Next via Shizuku |
| PTE / top-level attempt | 16,384 MiB / 1 | 16,384 MiB / 1 | COW diagnostic build; not the production route |
| Configured/observed CPU roles | Configured 6/7/5; actual affinity unpublished | Observed 0/5/4 before requeue | Observed 0/4/5; helper mask unavailable |
| Futex result | No per-stage public log | `EDEADLK` | `EDEADLK` in the diagnostic log |
| Furthest stage | README claims temporary UID 0 | Temporary UID 0; KernelSU registration `EEXIST` | Stopped before CFI, physical R/W, root, and KernelSU |
| Evidence quality | README claim; no raw run log | Retained device log and checkpoints | Retained device log and matching artifact hash |

CPU placement is the clearest source-level reliability difference. GhostLock's
target defines `CORE=6`; its waiter uses that core, the consumer is assigned
`CORE+1`, and the COW mmap helper prefers `CORE-1`. The V36 RMG run instead
logged waiter CPU0, consumer CPU5, and helper CPU4 before requeue. In the
current COW-only run, CPUs6–7 were unavailable, the waiter fell back to CPU0,
and the consumer/helper selectors chose CPUs4/5. This makes CPU topology a
reasonable variable to investigate offline, especially because later RMG
runs also observed CPUs6–7 isolated. It does not establish that CPU placement
caused GhostLock's claimed success: its repository has no comparable
per-thread affinity or timing log, and its pinning code may fall back when a
requested CPU is unavailable. See the [GhostLock target header](https://github.com/k-o-n-t-o-r/ghostlock-sm-g990b/blob/cf473b701c44d27df71d9485f8086407c5b3df9b/src/targets/r9q-G990BXXSLIZH2/target.h), [thread placement definitions](https://github.com/k-o-n-t-o-r/ghostlock-sm-g990b/blob/cf473b701c44d27df71d9485f8086407c5b3df9b/src/common.h), and local [V36 run history](../build/ksu-kmsg-root-repro-20261210/run-history.log).

The current phone's RMG Next package is `0.13+local.af081c2 (29302758)`;
Shizuku is running, and the app home reports KernelSU **Not loaded**. Its
currently selected app-private `local-exploit.so` matches the coordinated
COW-only dynamic-role artifact (SHA-256
`cae321a516ec44d7dd7709a4345ac9dc429193a40179e0b0c2471944d6fe393c`). The
latest app log says that run stopped at “Running kernel exploit” with code 255;
the matching build deliberately stops before the later stages. This does not
contradict V36's earlier full-route success and is not an apples-to-apples
comparison with GhostLock's reported full run.

### Root versus KernelSU evidence

GhostLock’s documented verification checks UID 0 and SELinux permissive and
states that root is temporary. Its source contains a KernelSU control check and
a `--late-load` branch in [`su_daemon.c` at the reviewed commit](https://github.com/k-o-n-t-o-r/ghostlock-sm-g990b/blob/cf473b701c44d27df71d9485f8086407c5b3df9b/src/su_daemon.c).
That branch is S25U-specific: it expects `/data/local/tmp/ksud-s25u-kdp`, runs
it with `--kmi android15-6.6`, and then verifies the driver control fd. This
external loader is not tracked in the reviewed repository, and the published
[`run.sh`](https://github.com/k-o-n-t-o-r/ghostlock-sm-g990b/blob/cf473b701c44d27df71d9485f8086407c5b3df9b/scripts/run.sh)
does not call the late-load branch. The separate
[`verify-root.sh`](https://github.com/k-o-n-t-o-r/ghostlock-sm-g990b/blob/cf473b701c44d27df71d9485f8086407c5b3df9b/scripts/verify-root.sh)
checks `id`, `whoami`, and `getenforce`; it does not verify KernelSU Manager or
`/dev/ksu`. So the README’s “5.4 KernelSU work” authorship note is not backed
by a published LIZH2 KSU run log or a 5.4 loader recipe in the reviewed files.
A separate GitHub issue reports a clean UID-0 shell on this build and asks how
the 5.4 KernelSU module was loaded, with no public answer in the reviewed issue
snapshot: [GhostLock issue #2](https://github.com/k-o-n-t-o-r/ghostlock-sm-g990b/issues/2).

This distinction matches the local evidence: the [V36/V63 report](SM-G990B-G990BXXSLIZH2-V36-V63-20261212.md)
records an earlier LIZH2 run reaching temporary UID 0, while the KernelSU
control fd could not be opened and no working control interface was verified.
The newer [dynamic-role COW-only report](SM-G990B-G990BXXSLIZH2-dynamic-consumer-role-20261213.md)
intentionally stopped before CFI, physical read/write, root continuation, and
KernelSU loading. It is not a full-route failure and is not directly comparable
to GhostLock’s README result.

## Other 5.4.289 RMG profiles and forks

### SM-G990B2 fork

The [Newazbenalam fork’s support table](https://github.com/newazbenalam/Root-My-Galaxy-Payloads#supported-payloads)
lists `r9q-G990B2XXSJIZF1` as “Testing in progress.” Its target header has
`SLIDE_TRACEFS_EVENT_ID=84`, caller offset `0x002a5c18`, and
`P0_KERNEL_PHYS_LOAD=0x80000000`. The LIZH2 target uses event 73, caller offset
`0x002a5c80`, and physical load `0x80080000`. Both headers use the same
`0x3c0` allocator stride and order-3 slab, but the other firmware’s differing
offsets and load value must not be copied to this device. The reviewed fork
commit was `16b600849b0efbf2d16f4441dc669a70d6500d16`.

### SM-A736B proposal

The [A73 PR](https://github.com/BuSung-dev/Root-My-Galaxy-Payloads/pull/327)
targets a different `5.4.289-qgki-32200428` build. Its history includes
corrections to `MM_STRUCT_SZ`, KIMAGE base, and tracefs event/caller values;
the author later wrote that they could not get the port to work. It provides
no verified hardware success to borrow. Its history reinforces that a matching
Linux version is not a matching kernel image.

### SM-G990U3 report

The [U3 issue](https://github.com/BuSung-dev/Root-My-Galaxy-Payloads/issues/60)
lists Android 16 and a 5.4.289 QGKI build. A later commenter says they obtained
root without GhostLock, but the issue contains no steps, RMG artifact, or run
logs. It is an unverified lead, not evidence that an RMG port for U3 (or the
international B model) succeeded.

## Assessment

1. Keep the current LIZH2 payload. The exact-target comparison shows matching
   route concepts and key target constants, and local history already records
   a temporary UID-0 result. Starting over would discard validated work without
   a peer port showing a better method.
2. The retained V36 run already matches GhostLock's target, readiness route,
   PTE size, top-level attempt count, and timeout, and it reached temporary
   UID 0. V36 allowed up to three readiness-route tries inside that run;
   GhostLock publishes no comparable internal retry count. The current COW-only
   run cannot answer why the exact-target GhostLock README claims two clean
   runs.
3. CPU placement is the most concrete remaining source-level difference, but
   GhostLock's public materials do not disclose the effective masks or actual
   thread CPUs. Treat it as an unverified reliability variable, not a fix.
4. Do not replay the owner-chain `EDEADLK` route to gather another full-run
   sample. The local kernel-source audit identifies a wrong-task
   `remove_waiter()` cleanup inside the kernel syscall, before a payload-side
   abort can intervene, and records a prior panic. GhostLock source uses the
   same `FUTEX_CMP_REQUEUE_PI` owner/waiter cycle; its later PI sanitizer is
   also present in local RMG and does not undo the kernel rollback that already
   occurred. The README does not contain logs that could explain why its two
   attempts completed. See the [rtmutex audit](SM-G990B-G990BXXSLIZH2-rtmutex-source-audit-20261211.md)
   and [V69/V70 analysis](SM-G990B-G990BXXSLIZH2-V69-V70-20261212.md).
5. Treat KernelSU as a separate result: V36 reached module initialization, but
   the legacy `/dev/ksu` registration returned `EEXIST` and no working control
   interface was verified. The current app's “Not loaded” status is consistent
   with the diagnostic build not entering the loader stage.

No new exploit attempt was made for this comparison. The device was checked
read-only; the current model, firmware, kernel, RMG Next version, Shizuku
state, and imported artifact hash were confirmed. The public GhostLock results
remain repository claims; the V36 and current diagnostic results are supported
by local RMG logs.

## Sources

- [GhostLock exact-target README and source](https://github.com/k-o-n-t-o-r/ghostlock-sm-g990b/tree/cf473b701c44d27df71d9485f8086407c5b3df9b)
- [Newazbenalam RMG fork](https://github.com/newazbenalam/Root-My-Galaxy-Payloads)
- [BuSung-dev A73 PR #327](https://github.com/BuSung-dev/Root-My-Galaxy-Payloads/pull/327)
- [BuSung-dev SM-G990U3 issue #60](https://github.com/BuSung-dev/Root-My-Galaxy-Payloads/issues/60)
