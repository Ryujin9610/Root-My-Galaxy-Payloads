# SM-G990B G990BXXSLIZH2 KernelSU control-path audit

## Scope and result

This read-only follow-up checked why `/dev/ksu` is absent and what evidence a
future KernelSU load needs to capture. No exploit, module load, root command,
reboot, or partition write was performed for this audit.

The phone is currently on the expected build:

```text
Fingerprint: samsung/r9qxeea/r9q:16/BP2A.250605.031.A3/G990BXXSLIZH2:user/release-keys
Kernel:      5.4.289-qgki-32192773-abG990BXXSLIZH2
Boot:        complete
ADB shell:   uid=2000(shell), context=u:r:shell:s0
SELinux:     Enforcing
RMG package: dev.rushiranpise.rmgnext (only matching RMG package found)
```

The shell cannot find `/dev/ksu`, `/dev/ksud`, or `/proc/ksu`, and a search of
`/proc/modules` finds no `kernelsu` module. This is the expected state after a
clean boot. The latest V35 RMG Next run intentionally stopped after its
collector diagnostic and left root continuation and KernelSU loading off, so
the node's absence does not diagnose the module.

At the audit, RMG Next was version `0.13+local.af081c2` and Shizuku was
running. The selected online source was the user's
`Ryujin9610/Root-My-Galaxy-Payloads` fork on `r9q-g990b-lizh2`, but the active
local override was `rmg-pi-futex-v35-retain16-snapshots-20261210.so`. Its
collector-only dispatch exits before root continuation and KernelSU loading.
Install KernelSU and Auto Root via Payload were off; DirtyFrag auto-root was
on. Therefore this app state cannot reproduce the earlier KernelSU control
failure.

## What creates `/dev/ksu`

The checked-in target patch
[`KernelSU-v3.2.5-r9q-5.4.patch`](../kernelsu/patches/KernelSU-v3.2.5-r9q-5.4.patch)
defines a `miscdevice` named `ksu` with the KernelSU ioctl file operations and
mode `0666`. `ksu_supercalls_init()` calls `misc_register()` when
`CONFIG_KSU_LEGACY_SELINUX` is enabled and logs either:

```text
legacy /dev/ksu control device registered
legacy /dev/ksu registration failed: <errno>
```

Without that config flag, the patch takes its reboot-kprobe branch and does not
register `/dev/ksu`. The exact checked-in G990B module contains both log
messages. That confirms the registration code was compiled into this artifact;
it does not prove the module initialized successfully or reached this call on
the phone.

The registration call occurs late in `kernelsu_init()`, after symbol
resolution, Samsung KDP and DEFEX setup, credentials, syscall hooks, and
feature initialization. An earlier error can prevent registration. The call
site logs a `misc_register()` failure but does not propagate that result back
through module initialization. As the existing
[crash investigation](SM-G990B-G990BXXSLIZH2-crash-investigation.md) notes,
`/proc/modules` alone is therefore insufficient proof that the control
interface works.

KernelSU userspace first tries its inherited anonymous driver FD, then opens
`/dev/ksu`. The `late_load` code changes permissions to `0666` only if that
path already exists; it does not create the device. The primary checked-in
`ksud` contains `/dev/ksu` but not `/proc/ksu`.

## Exact artifacts and historical evidence

The current primary artifacts in `kernelsu/` have these SHA-256 hashes:

| Artifact | SHA-256 |
| --- | --- |
| `android16-5.4_kernelsu-r9q-G990BXXSLIZH2-kdp.ko` | `927753d65ff813087ee84271c56f1e2b720a276cadebcb435c737b0767194823` |
| `ksud-r9q-G990BXXSLIZH2-kdp` | `bafc40f0166418ec7564578d9f181083b33db6ae9815095a3cf67eba7ba551e9` |

Older summary text in the device report and `kernelsu/README.md` claimed that
this pair had completed `/dev/ksu` control verification and hookless
`su -c id`. The retained detailed run records contradict that claim. The
2026-11-23 root-capable run logged `late-load: KernelSU driver fd unavailable`
and only established module presence. On 2026-12-04, Candidate Q obtained
temporary uid 0 with the exact primary `ksud` hash and saw `kernelsu` in the
module list, but again logged that the KernelSU driver FD was unavailable.
These records establish prior exploit/root acquisition and module insertion,
not a working `/dev/ksu` or `su` control path. No retained run verifies
hookless `su -c id` on this device. The repository summary wording needs to be
corrected; see the [detailed run history](SM-G990B-G990BXXSLIZH2-crash-investigation.md#follow-up-exact-g990b-service-and-runtime-root-2026-12-04).

A separate `/proc/ksu` fallback candidate is documented in the crash
investigation. Its purpose is narrow: try `/proc/ksu` if `misc_register()`
fails. It cannot help if the exploit never reaches KernelSU, the module fails
earlier in initialization, or the wrong `ksud` is staged. It has not been
loaded on the phone and should not replace the primary pair before the next
run captures evidence from the original path.

## Next diagnostic checkpoints

The next useful run must use a root-capable payload, reach the root-helper
stage, invoke the exact primary `ksud` pair, and capture the kernel log around
that invocation. The V35 collector currently imported in RMG Next cannot do
this. Capture these results together:

1. RMG Next's payload/helper log, including the selected profile, exact
   `ksud` artifact, `late-load` exit status, and any control-probe result.
2. KernelSU module presence in `/proc/modules` after `late-load`.
3. Whether `/dev/ksu` exists and can be opened, plus any registration errno
   available from the kernel log.
4. The hookless `su -c id` result.

If the module is absent, investigate the loader/relocation or an earlier
module-init failure. If it is listed but the node is absent, inspect the
registration log and the artifact/config before considering the fallback. If
the node exists but the app cannot see it, inspect permissions and the live
control probe. The current clean-boot absence alone does not distinguish these
failure modes.
