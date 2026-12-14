# SM-G990B G990BXXSLIZH2 Universal DirtyFrag preflight

| Field | Value |
| --- | --- |
| Date | 2026-12-14 (CET) |
| Device | Samsung Galaxy S21 FE (`SM-G990B`, `r9q`) |
| Firmware | `G990BXXSLIZH2`, Android 16 / API 36 |
| Kernel | `5.4.289-qgki-32192773-abG990BXXSLIZH2` |
| RMG Next | `0.13+local.7e54c39` (`30054916`) |
| Route | Universal DirtyFrag (`CVE-2026-43284`), KernelSU |

## Attempts

| Run | Time (CET) | RMG run ID | Tier | Outcome |
| --- | --- | --- | --- | --- |
| 1 | 22:38:42.352 | `70ff456a-c28e-4af3-8c77-345d583bcda4` | Generic | Stopped at payload check; exploit not run |
| 2 | 22:49:54.062 | `6c123f34-6e20-4eeb-a054-d8ac3c245fd6` | Device | Reached DirtyFrag trigger, then phone disconnected and rebooted; record incomplete |

### Generic preflight

The first run stopped 619 ms after starting, during the payload check:

```text
[x] No generic payload: Ryujin9610/Root-My-Galaxy-Payloads @ r9q-g990b-lizh2: HTTP 404
```

The app records `failureStage=Payload`, `result=Failed`, and no profile or
source commit. Its generic KernelSU reader expects
`support/kernelsu-generic.json`; that path was not available from the enabled
branch. This run did not execute DirtyFrag.

### Device-tier attempt

After correcting the chooser scroll position, the Universal Device row showed
that it stages the Galaxy S21 FE (`SM-G990B`) / kernel 5.4.289 payload. This
was the intended route. RMG downloaded and verified the device KernelSU
service (4,849,960 bytes), then entered the exploit:

```text
[*] device payload: Galaxy S21 FE 5G (SM-G990B) | Kernel 5.4.289 (KernelSU)
KernelSU service verified
[*] Kernel exploit
chain: starting (encap port 33183, spi 615950129)
ko target: /vendor/lib64/libstagefrighthw.so
* triggering...
libc++: mutex acquired, loading custom module
```

ADB disconnected immediately after this point. It reconnected after the phone
rebooted; `sys.boot.reason` was the generic value `reboot`, and Android came
back boot-complete on the expected firmware and kernel. The run's `.json.new`
history remains incomplete with `result=Running`, `phase=Exploiting`, and no
completion or rooted timestamp. There is no evidence here that the exploit
completed, that root handoff ran, or that KernelSU loaded. The reboot source
could not be identified from the available unprivileged crash records.

## Chooser finding

The Universal **Device** row was present below the earlier scroll position;
the initial Generic selection was a navigation mistake. The Generic-tier
HTTP 404 does not prevent the exact-device tier from resolving. The separate
Device catalog route is still distinct: its V79 payload is root-disabled and
must not be substituted for the Universal DirtyFrag route.

## Post-run state

Read-only checks showed SELinux `Enforcing`; `/dev/ksu`,
`/sys/module/kernelsu`, `/sys/module/ksu`, `/system/bin/su`, and
`/data/local/tmp/dfroot-ksud-started` were absent after reboot. KernelSU
Manager v3.3.0 (`32601-2`) reported **Not supported** and said KernelSU
currently supports only GKI kernels. This is consistent with the driver not
being available after reboot; it is not proof of what happened during the
trigger. `/sys/fs/pstore` was permission-denied to the ADB shell, and
DropBox listed only older system-server crashes from 2026-12-12.

The history field `usedShizuku=true` reflects the saved Shizuku-mode
preference in this build's history writer; the run log itself says the
Universal DirtyFrag route uses no Shizuku, helper, or temporary root. It is
not evidence that Shizuku participated in either attempt.

## Next step

Review the handoff immediately after `mutex acquired, loading custom module`
and obtain whatever unprivileged crash evidence is available before another
exploit attempt. The Generic preflight must not be retried unchanged; it stops
before DirtyFrag because the generic feed returns HTTP 404.
