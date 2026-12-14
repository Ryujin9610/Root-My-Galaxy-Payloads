# SM-G990B DirtyFrag 5.4.289 offline port (2026-12-14)

## Target snapshot

- Device: Samsung Galaxy S21 FE `SM-G990B` (`r9q`).
- Firmware: `G990BXXSLIZH2`, Android 16 / API 36.
- Kernel: `5.4.289-qgki-32192773-abG990BXXSLIZH2`.
- Work performed: source/config applicability review, an offline RMG Next
  helper-module build/integration, one live Device-tier diagnostic run, and
  post-run checks.
- No partition flash occurred. The live run did not confirm a persistent
  KernelSU installation or active root.

## Was the CVE-2026-43284 trigger tested on this phone?

Yes. On 2026-12-14, RMG Next accepted the exact SM-G990B / Android 16 /
5.4.289 device profile and started the DirtyFrag path. It reported the live
page-cache patch operations and reached the trigger, but the run did not
produce a success marker or confirm module initialization. This establishes
that the path is reached on this build, not that the vulnerability was
successfully exploited.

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
`sprint_symbol` as its symbol-scan anchor, and disables CFI only in the init
function that calls the dynamically located `kallsyms_lookup_name`.

The resulting `dirtyfrag-android16-5.4.ko` is 9,272 bytes, AArch64
relocatable, has exact SLIZH2 vermagic, and has SHA-256
`64196f0976ae7c8b7f9fe40abdbb6b237b79649ebb6ff1c65bc8a635fbfe01e1`.
Its target symbol CRCs matched the provided `Module.symvers`. The helper
build used Clang 21 while Samsung built the kernel with Clang 11; this is a
toolchain difference and has not been validated by loading the module on the
phone.

RMG Next's offline branch adds exact-release routing for the module and
rejects other 5.4 releases. Its DFR path now performs version and module
selection before the first page-cache write. Both native paths embed the
same module, and `:app:assembleDebug` succeeded with the helper present in
both APKs. The DFR debug APK was not confirmed installed. A later read-only
pull verified that the installed app APK matches the app debug APK
byte-for-byte; see the installed APK audit below.

## On-device diagnostic run

The run used RMG Next `0.13+local.af081c2` (`30038310`), the exact **Device**
payload tier, and KernelSU/module loading enabled; no KernelSU modules were
installed. RMG verified and staged the 4,849,960-byte KernelSU service, then
reported patching `crash_dump64`, `libstagefrighthw.so`, and `libc++.so`. The
trigger reached `libc++: mutex acquired, loading custom module`. The run log
labels this route “no helper, no Shizuku, no temporary root”; the stored
`shizuku_mode=true` preference did not mean Shizuku participated in this
DirtyFrag path.

The native monitor printed `***FAILED***: check logs`, restored its
trampoline and shellcode, and dropped the cache. In the inspected RMG Next
source, that generic message means neither `/dev/dfm0` (success) nor
`/dev/dfm1` (explicit daemon error) was observed within the five-second
monitor window; it does not identify which exploit or module-init step failed.
See the [marker handling in RMG Next](https://github.com/Ryujin9610/Root-My-Galaxy-Next/blob/codex/r9q-dirtyfrag-5.4/app/src/main/cpp/dfroot/exp.c#L596-L619).
RMG waited up to 120 seconds for independent root confirmation and found none.

![RMG Next DirtyFrag result](images/SM-G990B-G990BXXSLIZH2-DirtyFrag-RMG-result-20261214.png)

![KernelSU Manager after the run](images/SM-G990B-G990BXXSLIZH2-DirtyFrag-KSU-manager-20261214.png)

Post-run shell-visible checks found no `/dev/ksu`, no `/system/bin/su`, no
KernelSU entry in `/proc/modules`, and no `/sys/module/kernelsu` or
`/sys/module/ksu` entry. The shell could not read `/data/adb/ksud`. KernelSU
Manager v3.3.0 displayed “Not supported” for this non-GKI 5.4 kernel.

The Manager log adds a control-path clue, but not proof of root. At 17:52,
`libksud.so debug su` ran under app UID `10152` and was killed by Android
seccomp when it issued arm64 syscall 142 (`reboot`). In the inspected
KernelSU source, `ksud` uses `SYS_reboot` with install-magic arguments to
request a driver file descriptor, while the manager-UID hook arranges for
that syscall to pass the app seccomp filter. The denial shows that the
exception was not in effect for this Manager process at that time. This is
consistent with the KSU manager hook being unavailable or not recognizing
this UID, but does not establish why the DirtyFrag chain failed. A separate
Manager process named `me.weishu.kernelsu:root:0` also had app UID `10152` and
crashed when Android rejected a writable `main.jar`, so its process name is
not evidence that it ran as root.

RMG reported patch writes, but this run does not confirm a working exploit,
a loaded helper module, or an active KernelSU driver. The next useful work is
source/log analysis of the transition from the trigger to the module
initializer and the manager handshake; repeating the attempt before that
distinction is clearer would not add much evidence. No partition flashing is
part of this test path.

KernelSU source references: [`ksucalls.rs`](https://github.com/tiann/KernelSU/blob/b0bc817b4e966aa6aa830834eaf6ef765d821d40/userspace/ksud/src/ksucalls.rs#L32-L45)
and [`setuid_hook.c`](https://github.com/tiann/KernelSU/blob/b0bc817b4e966aa6aa830834eaf6ef765d821d40/kernel/hook/setuid_hook.c#L25-L46).

## Installed APK handoff diagnosis

The installed RMG Next `base.apk` was pulled read-only after the run. Its
SHA-256, `de13271fc8024c2ab41034f2b2c8c321f414baff6ae1cd28f50be8b437f5d7f4`,
matches the debug app APK recorded in the offline build section. Its
`lib/arm64-v8a/libdfroot.so` embeds the exact target module built in this
port: 9,272 bytes, SHA-256
`64196f0976ae7c8b7f9fe40abdbb6b237b79649ebb6ff1c65bc8a635fbfe01e1`.

The native loader passes `package_name=<manager>` to `insmod`, then waits for
`/dev/dfm0` or `/dev/dfm1`. The embedded `dirtyfrag-android16-5.4.ko` has no
`package_name` module parameter, no `ksud`/`late-load` code, and no marker
implementation. Its source only attempts to clear SELinux enforcing and
returns `-E2BIG` from its init routine. Thus, although the module was built
for the exact kernel and was embedded correctly, it does not implement the
KernelSU handoff expected by the native loader.

In upstream Linux 5.4, the module loader warns about an unknown parameter
and continues to module initialization. The missing parameter alone is
therefore not evidence that insertion was rejected. If Samsung's kernel
retains that behavior, this helper can reach its init routine but cannot
launch `ksud` or produce the markers, which explains the observed monitor
timeout. This identifies a concrete source-level integration defect; it
does not prove the DirtyFrag trigger itself succeeded because the run did not
capture kernel logs showing that `dirtyfrag_init()` ran.

Sources: [native `insmod` arguments](https://github.com/Ryujin9610/Root-My-Galaxy-Next/blob/codex/r9q-dirtyfrag-5.4/app/src/main/cpp/dfroot/libcxx.S),
[native marker handling](https://github.com/Ryujin9610/Root-My-Galaxy-Next/blob/codex/r9q-dirtyfrag-5.4/app/src/main/cpp/dfroot/exp.c), and
[target helper module](https://github.com/Ryujin9610/Root-My-Galaxy-Next/blob/codex/r9q-dirtyfrag-5.4/dirtyfrag-lkm/dirtyfrag.c).
Upstream behavior is shown in Linux 5.4's
[`unknown_module_param_cb()` and load path](https://github.com/torvalds/linux/blob/v5.4/kernel/module.c#L3528-L3544)
and the subsequent `do_init_module()` path
([source](https://github.com/torvalds/linux/blob/v5.4/kernel/module.c#L3659-L3687)).

Next, the helper's interface must be brought into agreement with the native
loader and the revised APK checked offline for the parameter, daemon call,
and marker contract before another phone attempt. The Manager seccomp issue
is a separate follow-up after the KSU handoff can run.
