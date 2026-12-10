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

The device report and KernelSU README record an earlier successful G990B
late-load through `/dev/ksu`, followed by a hookless `su -c id`. The report
also records the on-device embedded module hash matching the current `.ko`.
That is useful historical evidence that the primary pair can work on this
firmware, but it does not describe the current boot or the recent V35
collector-only build.

A separate `/proc/ksu` fallback candidate is documented in the crash
investigation. Its purpose is narrow: try `/proc/ksu` if `misc_register()`
fails. It cannot help if the exploit never reaches KernelSU, the module fails
earlier in initialization, or the wrong `ksud` is staged. It has not been
loaded on the phone and should not replace the primary pair before the next
run captures evidence from the original path.

## Next diagnostic checkpoints

The next useful run must reach the root-helper stage and invoke the exact
primary `ksud` pair. Capture these results together:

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
