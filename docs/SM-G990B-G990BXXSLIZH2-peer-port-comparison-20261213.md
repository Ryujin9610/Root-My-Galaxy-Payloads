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
does not identify an RMG payload or method. The evidence supports continuing
with the current LIZH2 payload and comparing a full, production-route run with
the exact-target reference. It does not support replacing the payload from
scratch.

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

The public runner’s 16,384 MiB PTE setting is a concrete configuration
difference worth recording. The local source defaults `READINESS_PTE_MB` to
2,048 MiB when unset and allows values up to 16,384 MiB. The public GhostLock
README does not publish per-stage traces or prove that this setting caused its
reported success. Treat it as a comparison variable, not a fix already shown
to work on RMG Next.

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

## Assessment and next comparison

1. Keep the current LIZH2 payload. The exact-target comparison shows matching
   route concepts and key target constants, and local history already records
   a temporary UID-0 result. Starting over would discard validated work without
   a peer port showing a better method.
2. When another full attempt is appropriate, compare it with the GhostLock
   runner’s recorded conditions: clean boot, one attempt, the readiness-pause
   route, and the exact `READINESS_PTE_MB` value. Record the actual launch path,
   inherited environment, CPU masks/placements, and last completed stage.
   Do not treat the 16,384 MiB setting as proven causal.
3. If RMG Next reaches temporary root, test KernelSU as a separate outcome:
   capture the Manager status and check the expected control node/channel.
   Root success alone does not establish a working KernelSU driver.

No phone operation or exploit run was performed for this comparison. The public
results above are repository and issue claims; only the local RMG logs linked
above are device evidence from this project.

## Sources

- [GhostLock exact-target README and source](https://github.com/k-o-n-t-o-r/ghostlock-sm-g990b/tree/cf473b701c44d27df71d9485f8086407c5b3df9b)
- [Newazbenalam RMG fork](https://github.com/newazbenalam/Root-My-Galaxy-Payloads)
- [BuSung-dev A73 PR #327](https://github.com/BuSung-dev/Root-My-Galaxy-Payloads/pull/327)
- [BuSung-dev SM-G990U3 issue #60](https://github.com/BuSung-dev/Root-My-Galaxy-Payloads/issues/60)
