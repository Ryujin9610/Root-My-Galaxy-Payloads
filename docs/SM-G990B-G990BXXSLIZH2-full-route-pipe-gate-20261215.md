# SM-G990B G990BXXSLIZH2 full-route pipe-gate attempt (2026-12-15)

## Device and run

| Field | Value |
| --- | --- |
| Date | 2026-12-15 (CET) |
| Device | Samsung Galaxy S21 FE, SM-G990B, r9q |
| Firmware | G990BXXSLIZH2, Android 16 / API 36 |
| Kernel | 5.4.289-qgki-32192773-abG990BXXSLIZH2 |
| RMG Next | 0.13+local.04091e3 (30062282) |
| Transport | Shizuku |
| Profile/source | r9q-G990BXXSLIZH2; Ryujin9610/Root-My-Galaxy-Payloads @ r9q-g990b-lizh2 |
| Source commit | e3c0af3eca907f9a10a5bf3e3998eee86cf41db0 |
| Run ID | e0fc8cd7-ca09-4ebb-ad2d-06acb4731612 |
| Run time | 00:00:48.859–00:11:20.736 CET (631.877 seconds) |
| Result | Failed at Running kernel exploit; no temporary root |

The app had Shizuku permission, KernelSU Manager v3.3.0, and a verified
KernelSU service. It started one independent exploit attempt. The downloaded
artifact was artifacts/r9q-G990BXXSLIZH2/cve-2026-43499-app.so, 136,400 bytes,
SHA-256 415DBCA2ABB4E3DF8F4F90B637A9A8B5D4992B1A6D956D9545D424F4D2239FA5.
The RMG Next APK used for the run had SHA-256
CB4FBD13D4F770B6AF0E47DA37816C56710927083FF7ED6CF61151FC3F8BE9C4.

## Result

The payload passed KASLR discovery, the readiness/COW route, and the 35-byte
CFI pointer write/readback. It then failed before physical read/write or root
installation. Each of its three bounded pipe reclaim attempts completed 768
allocations, but none identified a pipe buffer or an order-3 page from the
expected pipe slab cache:

- The runtime direct-map kmalloc_caches table and canonical image table both
  read 224 bytes and matched.
- The expected pipe cache was ffffff8000897600.
- All 24 candidate page records across the three attempts reported a zero
  slab_cache pointer at struct page +0x18.
- Each attempt logged pipe probe found=0, pipebuf=0, and cache
  matched=0/page_index=-1/cache_slot=-1.
- The global slab count changed 52→51 in each attempt; that count did not prove
  that the selected order-3 page belonged to the pipe cache.

The payload summary recorded done=0, root=0, read_ok=0, write_ok=0, and
rw64=0/0. rootedInMillis was null. The generic RMG code 255 corresponds to the
payload's failed exploit exit; the detailed reason in this run was the
unmatched pipe-cache/marker gate. No root handoff, Android root installation,
or KernelSU loading was reached. The 10.5-minute runtime was spent before root
handoff and does not measure the S21's 8–15 second handoff duration.

RMG logged CMP_REQUEUE_PI returning EDEADLK during the route. This run recovered
past that point, but the existing rt-mutex audit documents a kernel panic risk
in the related waiter cleanup. Do not repeat this payload unchanged or launch
another PI EDEADLK cycle until the trigger path has been reviewed.

The exploit retained a dirty fops backing page and explicitly required a
reboot. After saving the run record, ADB rebooted the phone. It returned
boot-complete on the expected firmware and kernel. ADB remained uid 2000
(shell), and /dev/ksu, /proc/ksu, and /sys/class/misc/ksu were absent. No
partition was written and no KernelSU module was installed.

## Flow boundary

This run record is kind Payload and says payload origin=downloaded. It used the
existing GitHub payload flow. RMG Next's separately packaged Universal
DirtyFrag flow was not selected, so this run did not exercise the newly built
dirtyfrag-android16-5.4.ko (SHA-256
f3cb701db4f8dfc66fc934588a4108238ba3ac68b7137a7aa8979515b5cd897a). It also
does not validate the DirtyFrag route or the KernelSU module load through that
route.

## Comparison with the marker-positive diagnostic

Attempt 14 on the same firmware (run 752e1d73-2c4b-4c2c-92ca-55628deeefd0)
used an imported local proof-only artifact,
ksu-registration-cache-recheck-proof-20261214.so, SHA-256
533072d04012502d4a04c3df638cc84eb6626be83f5ac32be1a48adb9f8bee3c. It missed
at 192, 384, and 576 pipe allocations, then matched the expected cache at 768
in cycle 1. Its unique live marker matched at pipe index 654 of 672.

Attempt 14 intentionally stopped before scratch physical read/write, root
installation, and KernelSU loading. It establishes that the cache and marker
gates passed once for that proof-only artifact. The current run used a
different, downloaded full-route binary and got a different pipe oracle
result (probe=0, allocated=2). The runs do not isolate one allocator or
scheduler variable, so the positive proof result does not establish that the
current full route is ready for root continuation.

The Attempt 14 build manifest records source-diff SHA-256
fe8e537fc4f61827b92c5f482b26e4bce8da0278394c3ae418fa569420a6e034,
RMG_DIAG_PIPE_PHYSRW_ONLY=1, RMG_DIAG_PIPE_RECLAIM_TRACE=1,
RMG_DIAG_PIPE_CACHE_RECHECK=1 with two bounded cycles,
RMG_DIAG_PIPE_AFTER_CFI_CONTINUE=0,
RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL=0, and a 512 MiB COW PTE arena. Its
artifact was 196,536 bytes. The downloaded full-route artifact was 136,400
bytes; the RMG run record does not carry a matching build-flags manifest for
that artifact. The build modes and binaries therefore remain uncontrolled
comparison variables.

The public target source and artifact files did not change between commits
bc776f6616f954efcbb5ec27c03d137b996c23af and
e3c0af3eca907f9a10a5bf3e3998eee86cf41db0. The current local source tree has
uncommitted fd-ownership/remapping and root rollback edits; those edits were
not part of the downloaded artifact used in this run. They must be reviewed
and built as an identified candidate before they can be evaluated.

## Next step

Continue offline. Compare the build flags, pipe oracle setup, and reclaim
descriptor lifetime in the marker-positive proof artifact against the
downloaded full-route artifact. Keep the exact cache and live-marker gates
closed until the same route can demonstrate a verified pipe page. Do not use
this run to tune KernelSU registration: the loader never ran.

Before any later root-continuation attempt, finish the SELinux and queued-work
rollback review in root.c. Do not run V79 unchanged; its PI trigger overlaps
the route implicated in the 2026-12-14 waiter panic. See the [V78 cache-gate
report](SM-G990B-G990BXXSLIZH2-V78-20261214.md), the [KSU registration run
history](SM-G990B-G990BXXSLIZH2-ksu-registration-repeat-attempts-20261214.md),
and the [PI/root rollback review](SM-G990B-G990BXXSLIZH2-offline-PI-and-root-rollback-review-20261214.md).

The complete app-exported run record is retained locally at
work/rmg-next-2026-12-15-run.json.
