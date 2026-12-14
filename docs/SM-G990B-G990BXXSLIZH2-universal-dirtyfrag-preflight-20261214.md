# SM-G990B G990BXXSLIZH2 Universal DirtyFrag preflight

| Field | Value |
| --- | --- |
| Date | 2026-12-14 (CET) |
| Device | Samsung Galaxy S21 FE (`SM-G990B`, `r9q`) |
| Firmware | `G990BXXSLIZH2`, Android 16 / API 36 |
| Kernel | `5.4.289-qgki-32192773-abG990BXXSLIZH2` |
| RMG Next | `0.13+local.7e54c39` (`30054916`) |
| Route selected | Universal DirtyFrag (`CVE-2026-43284`), KernelSU, Generic payload |
| RMG run ID | `70ff456a-c28e-4af3-8c77-345d583bcda4` |

## Result

The phone rebooted cleanly and reached `sys.boot_completed=1` on the expected
firmware and kernel. The single RMG Next run started at 22:38:42.352 CET and
stopped 619 ms later during the payload check:

```text
[x] No generic payload: Ryujin9610/Root-My-Galaxy-Payloads @ r9q-g990b-lizh2: HTTP 404
```

The app records `failureStage=Payload`, `result=Failed`, and no profile or
source commit. Its Generic KernelSU reader expects
`support/kernelsu-generic.json`; that path was not available from the enabled
branch. The DirtyFrag exploit, CFI helper fix, root handoff, and KernelSU load
were not reached. This run gives no evidence about exploit reliability or
whether the driver can register on this kernel.

## Chooser finding

The Universal group offered **Generic payload** and **SUSFS payload** for
KernelSU; it did not offer a Universal **Device** tier. The separate catalog
did list the exact SM-G990B / kernel 5.4.289 profile, but that is the V79
catalog route and is not interchangeable with the built-in DirtyFrag chain.
V79 is root-disabled, so selecting that catalog row would not test KernelSU
loading.

The next review should determine why the Universal Device tier was hidden
when the exact S21 catalog profile was present. If the intended path instead
requires a generic daemon, the source must publish a verified
`support/kernelsu-generic.json` entry that covers this kernel KMI; do not
invent or substitute an unverified daemon artifact.

## Post-run state

Read-only checks showed SELinux `Enforcing`; `/dev/ksu`,
`/sys/module/kernelsu`, `/sys/module/ksu`, `/system/bin/su`, and
`/data/local/tmp/dfroot-ksud-started` were absent. RMG Next remained on its
failure screen. KernelSU Manager was not checked because the exploit never
ran and no driver load was attempted.

The history field `usedShizuku=true` reflects the saved Shizuku-mode
preference in this build's history writer; the run log itself says the
Universal DirtyFrag route uses no Shizuku, helper, or temporary root. It is
not evidence that Shizuku participated in this failed preflight.

## Next step

Fix or explain Universal Device-tier eligibility and validate the selected
KernelSU artifact before another phone attempt. The failed Generic preflight
must not be retried unchanged: it stops at the same HTTP 404 before reaching
DirtyFrag.
