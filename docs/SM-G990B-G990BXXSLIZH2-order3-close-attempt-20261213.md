# SM-G990B order-3 direct-close attempt (2026-12-13)

## Scope

This was one RMG Next run of a diagnostic candidate that changes the release
of the uniquely marked order-3 socket skb: the candidate closes both socket
endpoints directly instead of draining the socket with `recv()` first. The
cache checks and the root-disabled diagnostic boundary were retained. This
run can compare the release behavior only if the payload reaches the pipe
oracle; it did not.

## Device and build

- Device: Samsung Galaxy S21 FE 5G, `SM-G990B` (`r9q`)
- Firmware: `G990BXXSLIZH2`; Android 16 / API 36
- Kernel: `5.4.289-qgki-32192773-abG990BXXSLIZH2`
- Fingerprint: `samsung/r9qxeea/r9q:16/BP2A.250605.031.A3/G990BXXSLIZH2:user/release-keys`
- RMG Next: `0.13+local.af081c2 (29302758)`; Shizuku was running and granted
- Source base: `93d7f971efce67b2b5d11fac2e9719fc5910df36`, with the direct-close
  edit in `src/targets/r9q-G990BXXSLIZH2/port/pipe.c`
- Artifact: `build/order3-close-release-20261213/cve-2026-43499-app.so`
- Size: 195,400 bytes
- SHA-256: `3cdb73edb6a9a3fe84654e937c4d2056a6da3733b8609253b8a48260f86f1fb1`
- Toolchain: Android NDK r27c

The candidate was imported into RMG Next and verified in app-private storage
against the same SHA-256. The app log records `exploit provenance=imported-local`
and the matching digest. RMG Next separately downloaded and verified the
KernelSU service before starting the exploit.

## Diagnostic limits

The build used these relevant flags:

```text
RMG_DIAG_PIPE_AFTER_CFI=1
RMG_DIAG_PIPE_AFTER_CFI_CONTINUE=0
RMG_DIAG_PIPE_PHYSRW_ONLY=1
RMG_DIAG_PIPE_RECLAIM_TRACE=1
RMG_DIAG_PIPE_CACHE_RECHECK=1
RMG_DIAG_PIPE_CACHE_RECHECK_CYCLES=2
PIPE_RECLAIM_SLABS=24
RMG_DIAG_PIPE_PHYSRW_PROOF_AFTER_CORRELATION=0
RMG_DIAG_PIPE_ROOT_CONTINUE_EXPERIMENTAL=0
RMG_DIAG_USE_CUSTOM_ROOT_HELPER=0
```

Scratch physical read/write proof, root continuation, and KernelSU loading
were disabled. The RMG Next setting **Disable KernelSU modules** remained on,
matching the prior comparison setup. This run ended before KernelSU loading,
so it does not test that setting.

## Run result

RMG Next started one run at `12-13 04:13:21` and reported failure at
**Running kernel exploit** at `12-13 04:18:33`, with exit code 255. The app
log shows the exact profile `r9q-G990BXXSLIZH2`, Shizuku transport, the
imported local payload, and the verified KernelSU service.

The durable checkpoint trace records three readiness attempts. The full RMG
run log reports `blocked=0 overlay=1 calls=0 success=0 route_signal=0` for
each attempt. Source defines the signal gate as
`blocked && overlay_ok && calls > 0 && success > 0`; the overlay was present,
but no blocked waiter or consumer call/success was observed. Each attempt
ended with `readiness-route-signal` value 0,
`readiness-cow-only-stop-before-cfi` with `overlay_ok=1`, and
`readiness-attempt-status` 33. The final `readiness-route-status` was also
33. The after-pselect canary peek was incomplete at `501/512` order-3 pages,
so it cannot be treated as a full-stream negative. There is no
`oracle-release-close`, `pipe-cache-read-*`, or `pipe-physrw-only-*`
checkpoint in this run. The changed close behavior and both cache-recheck
cycles were therefore not reached; this is not a cache-gate miss for the new
candidate.

The phone did not reboot: the boot ID remained
`98d8f569-16be-46b2-9c1f-6924c72b7acd`. KernelSU Manager was opened after the
run. It reported **Niet ondersteund** and stated that KernelSU currently
supports only GKI kernels; it showed manager v3.3.0 and the expected
5.4.289 QGKI kernel. `/dev/ksu` was absent. These observations match the
pre-run unloaded state; the run did not reach the KernelSU loader.

## Comparison with the preceding V40 blocked-waiter run

The immediately preceding V40 install record used the same RMG Next version,
device profile, and build flags, with the old `recv()`-then-close release
path. It passed readiness and reached the pipe cache gate. Both runs initially
selected waiter CPU 0, helper CPU 5, and consumer CPU 6 after the available
mask changed from `0x5f` to `0x6f`. Their recorded COW event differed:

| Observation | V40, previous run | Direct-close candidate, attempt 1 |
| --- | --- | --- |
| Pre-requeue role tuple | waiter 0 / helper 5 / consumer 6 | waiter 0 / helper 5 / consumer 6 |
| Mprotect helper actually pinned | CPU 4, allowed mask `0xdf` | CPU 5, allowed mask `0x6f` |
| pselect result and duration | 106 in 18,802 µs | 121 in 28,822 µs |
| Mprotect/lock elapsed | 37,208 µs | 51,551 µs |
| Monitor polls / blocked samples | 553 / 1 | 693 / 0 |
| Pre-guard route tuple | `blocked=1 overlay=1 calls=1 success=1` | `blocked=0 overlay=1 calls=0 success=0` |

Attempts 2 and 3 of the current run used helper CPU 4 under mask `0x5f`, as
the V40 preflight did, but pselect returned `-9` (`EBADF`) after 5 and 6 µs.
That rules out a simple helper-CPU mismatch as the only observed difference.
The current first attempt's durations were longer and the helper ran on CPU
5; the aggregate timestamps do not prove which timing change prevented the
blocked sample. Since the candidate stops before CFI, its direct-close edit
cannot explain this readiness miss. The edit remains untested.

After saving the run, the RMG Next **Disable KernelSU modules** setting was
turned off, per the user's request to allow modules during a future KernelSU
load. The user reported that no modules are installed. This setting change
occurred after this run and did not affect its result.

## Conclusion and next step

The attempt is inconclusive about direct-close versus `recv()`-drain release.
It identifies the earlier readiness route as the immediate blocker: all
three route attempts ended with status 33 because no blocked waiter or
consumer call/success was observed, before CFI or the pipe oracle. Do not
treat this as evidence that the order-3 release change failed. The next step
is an offline review of why the waiter was not observed, why attempts 2 and 3
received `EBADF`, and why the canary peek stopped at 501/512 pages. Another
identical run would not test the release change.

Captured artifacts are in
`build/order3-close-release-20261213/`: `build.sh`, `build-flags.txt`,
`build-manifest.txt`, `compile-app.log`, `run-checkpoints.log`,
`rmgnext-app-log.txt`, `rmg-install-history-run.json`, `ksu-status.png`, and
`rmg-settings-toggle-off.png`.
These are local build/run captures and are not committed with this report.
