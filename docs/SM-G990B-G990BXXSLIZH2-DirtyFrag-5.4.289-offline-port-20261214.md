# SM-G990B DirtyFrag 5.4.289 offline port (2026-12-14)

## Target snapshot

- Device: Samsung Galaxy S21 FE `SM-G990B` (`r9q`).
- Firmware: `G990BXXSLIZH2`, Android 16 / API 36.
- Kernel: `5.4.289-qgki-32192773-abG990BXXSLIZH2`.
- Work performed: source/config applicability review, a revised offline RMG
  Next helper-module build/integration, two earlier Device-tier runs, one
  later root-disabled V79 diagnostic run, and post-run checks.
- No partition flash occurred. The live run did not confirm a persistent
  KernelSU installation or active root.

## Was the CVE-2026-43284 trigger tested on this phone?

Yes. The 2026-12-14 history contains an earlier run incorrectly marked
“Succeeded” and a fresh-boot run using the revised diagnostic module. Both
reached the DirtyFrag trigger and reported page-cache patch writes, but neither
produced the positive daemon marker. A bug report later confirmed the fresh
run entered `dirtyfrag_init()` and stopped at its `sprint_symbol` CFI anchor
check before the helper handoff. The earlier 8-second success label was not
supported by the native handoff evidence; the revised app records the same
code-2 timeout as Failed. The reported duration is plausible, especially on
the slower S21, but the label alone does not prove root. This shows the path
reaches the trigger on this build, not that the vulnerability was successfully
exploited.

## Source/config applicability

The target config enables `CONFIG_XFRM_USER`, `CONFIG_INET_ESP`, and
`CONFIG_INET6_ESP`; `CONFIG_AF_RXRPC` is disabled. In the inspected 5.4.289
source, RMG Next's `splice(pipe → UDP socket)` follows
`generic_splice_sendpage()` / `pipe_to_sendpage()` to `udp_sendpage()` and
`ip_append_page()`. The IPv4/IPv6 ESP receive paths have a no-COW fast path
for uncloned skbs without a frag list. The inspected networking files do not
mark these pipe/page-cache frags with `SKBFL_SHARED_FRAG`, and the SLIZH2
source overlay does not replace those files. This is a strong source-level
match for the behavior fixed by CVE-2026-43284. In the live run, RMG reported
its page-cache patch writes, but the lack of a success marker means this is
not proof that the target kernel accepted the exploit or initialized the
helper module.

The upstream V4bel PoC is reported to rely on `MSG_SPLICE_PAGES`, which is
not available on pre-6.5 kernels. RMG Next uses the hardened DFRoot-style
chain with a `crash_dump64`/`splicehelper` bridge. A public research report
records a user-observed success for that fork on a different Samsung
5.4.274 build and labels it experimental rather than maintainer verified.
This is a useful nearby result, not evidence that the SM-G990B's 5.4.289
build succeeds. See the [Linux CVE
announcement](https://kernel.googlesource.com/pub/scm/linux/security/vulns/%2B/refs/heads/master/cve/published/2026/CVE-2026-43284.mbox),
[5.4 research report](https://github.com/Jean7z/temporary-root-samsung-5.4-research),
and [issue noting the upstream/hardened-fork distinction](https://github.com/fynks/awesome-temporary-root/issues/42).

The target kernel config has `CONFIG_USER_NS` disabled, so an ordinary app
cannot get `CAP_NET_ADMIN` through an unprivileged user namespace. The RMG
Next `StageHop` source routes the DFR receiver through Android
`network_stack`, which is documented in that source as holding
`CAP_NET_ADMIN` and `netlink_xfrm_socket`. Whether that hop succeeds on this
Android 16 build is still unknown.

## Offline port result

An Android 16 / kernel 5.4 helper module was built against the target
`.config` and `Module.symvers`. The port sets the target SELinux enforcing
field at byte offset 1, uses a direct AArch64 relocation to exported
`sprint_symbol` as its initial symbol-scan anchor, and disables CFI only in
the init function that calls the dynamically located `kallsyms_lookup_name`.
The fresh-run bug report later showed that the direct relocation resolves to
`sprint_symbol.cfi_jt` on this target, so the initial anchor check stopped
before scanning. The follow-up build documented below unwraps and verifies
that CFI entry.

The initial diagnostic `dirtyfrag-android16-5.4.ko` used for the live run was
13,952 bytes, AArch64
relocatable, has exact SLIZH2 vermagic, and has SHA-256
`CB9B6D472BD89AD120FC4884CBEE41308787B89769DC45B172ADD9378A9D5117`.
Its target symbol CRCs matched the provided `Module.symvers`. The helper
build used Clang 21 while Samsung built the kernel with Clang 11; this is a
toolchain difference and has not been validated by loading the module on the
phone.

RMG Next's offline branch adds exact-release routing for the module and
rejects other 5.4 releases. Its DFR path now performs version and module
selection before the first page-cache write. Both native paths embed the
same module, and `:app:assembleDebug` plus `:dfr:assembleDebug` succeeded
with the helper present in both APKs. The DFR debug APK was not confirmed
installed. A later read-only pull verified that the installed app APK matches
the app debug APK byte-for-byte; see the installed APK and helper handoff
section below.

## On-device diagnostic runs

### Earlier 8-second success label (20:02)

The saved record `9b1d2717-993d-442f-ad83-f324aaa6ac6a` says “Succeeded” and
“Rooted in 8 s.” The user reports 6–10 seconds on an S25 and expects the
slower S21 to take 8–15 seconds or longer, so duration alone is not evidence
against success. The available native log for this S21 record says the chain's
five-second handoff wait expired without `/dev/dfm0` or `/dev/dfm1`, and no
positive root reading was recorded. The old verdict logic treated return code
2 as reaching the daemon, which explains how the success card could appear
without positive handoff evidence. Treat the label as unverified and likely
misclassified, not as evidence that an 8-second root is impossible. The
history record remains for comparison.

### Fresh-boot diagnostic run (20:37–20:39)

After a full reboot, the cached P0 offset was cleared in RMG Next **Settings
→ System → Trash** and the panel was reopened to verify “Nothing cached.” The
historical run records were preserved. RMG Next `0.13+local.7e54c39`
(`30050143`) selected KernelSU and the exact **Device** payload for “Galaxy
S21 FE 5G (SM-G990B) | Kernel 5.4.289.” No KernelSU modules were installed.
The run record is `58b24af5-1b07-4521-be7e-bf2879f42b8c`.

RMG verified and staged the 4,849,960-byte KernelSU service and reported
patching `crash_dump64`, the 13,952-byte helper module in
`libstagefrighthw.so`, and the `libc++.so` shellcode and trampoline. It reached
`libc++: mutex acquired, loading custom module`, then printed
`***FAILED***: check logs`. It restored the trampoline and shellcode, dropped
the cache, and waited its full 120-second root-confirmation window. The
attempt ended Failed because the five-second handoff wait expired without a
daemon marker.

The helper diagnostic files `/data/local/tmp/dfroot-ksud-started` and
`/data/local/tmp/dfroot-ksud.log` were absent after the run. There was also no
`/dev/dfm0` or `/dev/dfm1`. The captured logcat contained no direct helper or
kernel error, and `dmesg` was not readable to the shell. A later Android bug
report did contain a kernel message for this attempt, documented below.
`/data/local/tmp/.ksud-stage` existed, but its
4,849,960-byte timestamp was 2026-12-13 23:36 +01:00, before this attempt;
it is old residue, not evidence that the current run copied the daemon.
The helper source clears the target SELinux enforcing byte immediately before
calling the usermode helper, but `getenforce` still returned `Enforcing` after
the run. The bug report now localizes the failure earlier, before this code
reached the enforcing-state change.

![RMG Next result after the fresh-boot run](images/SM-G990B-G990BXXSLIZH2-DirtyFrag-RMG-result-20261214.png)

![Earlier success card without positive handoff evidence](images/SM-G990B-G990BXXSLIZH2-DirtyFrag-prior-8s-success-card-20261214.png)

![KernelSU Manager after the fresh-boot run](images/SM-G990B-G990BXXSLIZH2-DirtyFrag-KSU-manager-20261214.png)

Post-run checks found no `/dev/ksu`, `/dev/dfm0`, `/dev/dfm1`, or
`/system/bin/su`; `/sys/module/kernelsu` and `/sys/module/ksu` were absent,
`/proc/modules` had no KernelSU entry, and `getenforce` returned `Enforcing`.
RMG Home showed “Not installed” and “KernelSU — Not loaded.” KernelSU Manager
v3.3.0 (32601-2) showed “Not supported” for this kernel. No partition flash
occurred.

## Handoff boundary from source and live properties

The `libc++: mutex acquired, loading custom module` line corresponds to the
native `/dev/df` marker. It shows the trigger reached its custom-module launch
path. The Android bug report captured the kernel line below for the same
attempt:

```text
[   63.556219] [3: insmod:13741] dirtyfrag: sprint_symbol anchor check failed (sprint_symbol.cfi_jt+0x0/0x4)
```

This confirms `insmod` entered `dirtyfrag_init()`. Its initial self-check
resolved the exported `sprint_symbol` address to the four-byte Clang CFI
jump-table entry `sprint_symbol.cfi_jt`, while the code required the function
body's exact symbol name. The module returned `-ENODEV` there, before scanning
for `kallsyms_lookup_name`, registering either kprobe, clearing SELinux
enforcement, or calling the usermode helper. That precisely explains the
absent helper marker/log, unchanged staged daemon, missing KSU paths, and
KernelSU Manager's “Not supported” state in this attempt. This is the first
confirmed fault in the S21 rooting path.

The exact target kernel config has `CONFIG_MODULES=y`,
`CONFIG_MODULE_SIG` unset, `CONFIG_CFI_CLANG=y`,
`CONFIG_CFI_CLANG_SHADOW=y`, `CONFIG_STATIC_USERMODEHELPER=y`, and
`CONFIG_SECURITY_DEFEX=y`. The module-signature check is not the failure here:
the bug report proves module initialization reached our code. The kernel's
static helper path is
`/system/bin/umh/usermode-helper-replica`, which was absent on the phone, but
the port explicitly changes `subprocess_info.path` to `/system/bin/sh` before
calling `call_usermodehelper_exec()`. The missing replica path did not block
this attempt because execution stopped earlier.

Samsung DEFEX remains a later handoff gate. The target DEFEX Makefile sets
`UMH_RESTRICTION_ENABLE=true` and `OEM_UNLOCK_DEPENDENCY=true`. Its
`task_defex_user_exec()` allows the helper immediately when
`boot_state_unlocked` is true; otherwise it checks the DEFEX rules and can
deny the path. A read-only ADB property snapshot from this connected phone
reported `ro.boot.verifiedbootstate=green`,
`ro.boot.flash.locked=1`, `ro.boot.vbmeta.device_state=locked`, and
`ro.boot.warranty_bit=0`. These properties report the S21 bootloader as
locked. The port tries to skip `task_defex_user_exec()` with a kprobe, but
this attempt failed before registering it. After the CFI-anchor fix, probe
registration and the helper launch will be the next gates to inspect.

The target `call_usermodehelper_exec()` calls DEFEX before queueing work. Its
DEFEX-denial branch jumps out while the return value is still zero, so a zero
return by itself would not prove that the shell launched if the kprobe did not
bypass the check. The follow-up helper writes both probe return codes as its
first transcript entry after the shell starts; failed kprobe registrations are
also logged by the module. The next run should correlate those entries with
the CFI-resolution line and the start marker.

The S21's expected 8–15+ second duration is plausible, but timing was not the
cause of this attempt's failure: the module explicitly rejected the CFI
jump-table anchor before it reached the helper.

The RMG run log says “no helper, no Shizuku, no temporary root,” while the
saved metadata has `usedShizuku=true`. That flag conflicts with the flow
text and is not evidence that Shizuku was used. A separate earlier Manager
logcat event at 17:52 showed `libksud.so debug su` killed by Android seccomp
on arm64 syscall 142 (`reboot`); this concerns the Manager control path and
does not explain the CFI-anchor failure in this run.

## CFI anchor fix build and install

The follow-up module now accepts either a direct `sprint_symbol` body address
or the target's four-byte `sprint_symbol.cfi_jt` entry. For the CFI entry it
decodes the AArch64 unconditional-branch immediate and verifies the target
resolves back to the exact `sprint_symbol` body before scanning for
`kallsyms_lookup_name`.

The rebuilt module is 12,696 bytes with SHA-256
`1E0CC36A3FC623CDA90C5BD6F19D816AF1AE792A696A14565EBFF832B68CE1A8` and the
same exact SLIZH2 vermagic. The RMG Next app and DFR APK builds both succeeded.
The app debug APK SHA-256 is
`A9BA915D6EEFAA333530908EE73731EED5022110D743D46057C67E1FD9EEA9C2`; the DFR
debug APK SHA-256 is
`7A5EBCB65EE3FB0F32C58D636519B90ED5638DE532F34E5205BDB1A1B507A0C0`.
Binary checks confirmed that each APK embeds the exact new module bytes in
`lib/arm64-v8a/libdfroot.so` and `lib/arm64-v8a/libexp.so` respectively.

The updated app APK was installed with `adb install -r`; Package Manager
reports `0.13+local.7e54c39` (`versionCode=30054916`), and the installed
`base.apk` SHA-256 matches the app debug APK. The DFR APK was built but not
installed. A later V79 diagnostic did not reach the helper/module handoff, so
this fix has not yet been validated on the phone. Gradle completed with
existing C/C++ and Kotlin warnings. The module build reported
`llvm-nm: not found` but completed LTO, MODPOST, and linking without
unresolved symbols or CRC errors; no tests were run.

## Follow-up V79 diagnostic run (22:00–22:03)

After an ADB reboot, RMG Next `0.13+local.7e54c39` ran the exact SM-G990B /
5.4.289 Device profile once (record
`a7a17fa3-2249-4956-9f88-70d95a614e73`, 214.3 seconds). The log says the
local payload was `rmg-v79-cache-marker-root-disabled.so`. The phone's
`files/local-payload/local-exploit.so` was 197,168 bytes with SHA-256
`0dd8e27f2c195313414b554dea75554c72efe1c73c77c239cfc06f087be2c88f`, matching
the V79 diagnostic artifact. The run used Shizuku transport and KernelSU
manager v3.3.0 was already installed.

This root-disabled diagnostic is not the helper-module handoff route. Its
source explicitly stops before physical read/write, Android root, and
KernelSU loading, so the module `sprint_symbol.cfi_jt` fix was not exercised.
The payload's one outer attempt logged a first readiness route with no calls,
then a second route with one call and one success. The canary reported
`fops_changed=0`, `mutated=0`, and an incomplete negative peek. It then reached
the payload CFI write and failed:

```text
[*] readiness-cow cfi miss attempt=1/3 step=33 errno=0
[*] fops probe: open fd=10 errno=0
[*] cfi write ret=-1 errno=22
[*] readiness-cow route done calls=1 success=1 step=1 errno=22
[+] pipe-physrw-summary ... done=0 root=0 kaslr=1
[-] exploit attempt=1/1 failed status=1
RMG backing keeper started; reboot releases retained pages
```

The run ended Failed at `Running kernel exploit` with code 255. In source,
`step=1` is the first `try_cfi_stage()` write. `configfs_write_once()` can
return `-1/EINVAL` from either ashmem-name setup or its later `pwrite`; this
run did not log which substep failed. No physical read/write, root, module
handoff, or KernelSU driver load followed. Checks found no
`dfroot-ksud-started`, `dfroot-ksud.log`, `/dev/dfm0`, `/dev/dfm1`,
`/dev/ksu`, `/sys/module/kernelsu`, `/sys/module/ksu`, or `/system/bin/su`;
SELinux remained `Enforcing`.

This `cfi write` is separate from the Clang CFI jump-table check in the helper
module. The payload log also reports `CMP_REQUEUE_PI ret=-1 errno=35
(EDEADLK=35)`, so do not repeat V79 unchanged. After the run, an ADB reboot
released retained pages; `sys.boot.reason=reboot,shell`,
`sys.boot_completed=1`, and the expected firmware fingerprint confirmed a
clean recovery. This attempt did not panic. No partition was flashed.

## Installed APK and helper handoff

At the time of the fresh-boot run, the installed app APK was pulled read-only.
Its SHA-256 matches the debug APK recorded in the RMG Next worktree:
`E07DD467A4A5E8487C566E8AD2CF511DFFE521C01394F397AEC118C1A5D632E0`.
Its `lib/arm64-v8a/libdfroot.so` contains the exact 13,952-byte module built
in this port, SHA-256
`CB9B6D472BD89AD120FC4884CBEE41308787B89769DC45B172ADD9378A9D5117`.

The revised helper now declares and validates the `package_name` parameter
passed by the native loader, copies and chmods the staged `ksud`, calls
`late-load --package-name`, records DEFEX probe results, and writes
`/dev/dfm0` or `/dev/dfm1` according to the daemon return code. Its new start
marker and transcript file are asserted by the build script. This fixes the
source/artifact handoff mismatch identified for the earlier 9,272-byte
module artifact, but the latest attempt observed none of the helper's new
files or markers. The contract is present in the artifact; execution is not
confirmed.

The app's verdict now treats only code 0, the positive `/dev/dfm0` marker, as
“chain reached the daemon.” Code 2 is explicitly the five-second handoff
timeout. The new run was recorded as Failed instead of repeating the old
unverified success label. The updated `UniversalVerdictTest.kt` was not run; the debug
APK build and live run were checked.

The first helper-module barrier is identified and its CFI-anchor fix is
installed, but the later V79 run stopped earlier at its own CFI write and did
not exercise the helper. Do not repeat V79 unchanged. Continue offline review
of the ashmem/configfs write path and the PI-futex waiter invariant risk; a
future phone attempt should use a reviewed root-capable candidate that reaches
the helper safely. Then confirm the module's CFI-resolution line, DEFEX kprobe
status, and first helper marker. The native loader and target helper sources are in the
[RMG Next fork](https://github.com/Ryujin9610/Root-My-Galaxy-Next/tree/codex/r9q-dirtyfrag-5.4); the
kernel behavior for unknown module parameters is in Linux 5.4's
[`unknown_module_param_cb()` and `parse_args()`](https://github.com/torvalds/linux/blob/v5.4/kernel/module.c#L3528-L3544)
and the subsequent [`do_init_module()` path](https://github.com/torvalds/linux/blob/v5.4/kernel/module.c#L3659-L3687).
