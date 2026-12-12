# SM-G990B G990BXXSLIZH2 follow-up crash investigation

## Latest status (2026-12-12; V36 proc-fallback attempt)

The one-attempt V36 run passed the observed COW readiness gate, completed the
35-byte CFI write/read, and found a full controlled-mm group. It then panicked
before root or KernelSU loading. DropBox records
`usercopy_abort -> __check_heap_object -> simple_read_from_buffer ->
configfs_read_file` in PID 20449, a shell child of the RMG payload. The
imported binary was built from source HEAD `9166326`, before V40 commit
`c6877f6` removed a known bad static `KMALLOC_CACHES` alias read that can
trigger hardened-usercopy panic in this configfs path. This makes the
pre-V40 cache reader the leading explanation, but the exact read is not
proven because the RMG log ends before a cache-gate result. KernelSU loading
was enabled and module disabling was off; neither loader nor module setting
was reached. The device recovered on the same firmware/kernel, with shell
UID 2000 and no KSU nodes/module. Do not rerun the imported binary unchanged.
See the [V36 proc-fallback report](SM-G990B-G990BXXSLIZH2-V36-proc-fallback-20261212.md).

## Latest status (2026-12-12; V36/V63 reclaim comparison and KernelSU check)

Neither RMG Next run obtained root. V63 reached its COW readiness trigger but
failed at the CFI write (`EINVAL`) and hit the app's 900-second timeout. V36
passed CFI write/read, then correctly rejected its reclaim candidate because
the candidate page had a null slab-cache pointer rather than the expected
1 KiB pipe cache. The prior successful V36 route had the expected cache
pointer, passed the gate, and reached temporary UID 0, so root has been
demonstrated on this exact firmware. Today's route did not reach the custom
helper or KernelSU load stage. After reboot, KernelSU Manager displayed “Not
supported” for the non-GKI 5.4.289 kernel; ADB confirmed no loaded `kernelsu`
module and no `/dev/ksu` or `/proc/ksu`. Repeated Android system-process fatal
exceptions were seen live after V36, but the saved log did not retain their
stack. Do not repeat this route unchanged. See the [V36/V63 report](SM-G990B-G990BXXSLIZH2-V36-V63-20261212.md).

## Latest status (2026-12-11; V63/V64 proc-fallback service trial)

V63 was safely rejected before KASLR because configured waiter CPU5 was not
allowed by the launch mask. V64 passed the CPU6/helper4/consumer3 placement
gate and KASLR, but the COW readiness route observed no blocked waiter and
stopped at step 33. Its canary scan was incomplete; no CFI, physical
read/write, root continuation, or KernelSU loading followed. RMG Next's
900-second watchdog killed a CPU-bound shell child after the route stopped.
The phone remained on the same boot ID with SELinux Enforcing and no KSU node
or module. The candidate service was downloaded and verified but never loaded,
so this run says nothing about its driver registration behavior. The manifest
has been restored to the established service. Offline source review found
that V64's normal route completion did not stop or join `consumer_thread()`,
which spins on `punch_consume_stop` after its work flag clears. V65 adds that
cleanup and builds, but was not installed or run. Its full-route flags still
need a fail-closed diagnostic profile before any phone run. See the [V63/V64
report](SM-G990B-G990BXXSLIZH2-V63-V64-20261211.md).

## V57 panic and V58/V59 controls

V57 fixed the route-role reset ordering and reached the PI trigger on the
phone. Its single `FUTEX_CMP_REQUEUE_PI` call returned `-1/EDEADLK`; because
`RMG_DIAG_PI_ABORT_ON_EDEADLK=0`, the payload continued into the SIGUSR1 and
readiness path. After readiness setup, the phone kernel panicked in TID 26322
while executing the `sched_setattr` → `rt_mutex_adjust_pi()` path. The fault
was a NULL-pointer read in `rt_mutex_adjust_prio_chain+0x154/0x890`. The
checkpoint-to-source correlation and its limits are in the [V57 run report](SM-G990B-G990BXXSLIZH2-V57-20261211.md).

Post-reboot read-only checks confirm the phone returned to the expected
Android 16 firmware and kernel, but remains shell UID 2000 with SELinux
Enforcing and no KernelSU device/proc/module entries. CFI, physical read/write,
root continuation, and KernelSU loading were not reached. Do not repeat the
same EDEADLK-to-readiness route on the phone. The offline source review and
V58/V59 control builds below document the remaining PI paths and their limits.

That review found the V57 abort check was too late to suppress its configured
post-CMP owner `setpriority()` call. V58 disables both owner nice changes and
enables the EDEADLK abort. For the observed EDEADLK result, the kernel leaves
the waiter on the source futex, so its later timeout bypasses
`rt_mutex_wait_proxy_lock()` and `rt_mutex_cleanup_proxy_lock()`. The CMP
syscall still runs `rt_mutex_start_proxy_lock()` and its PI chain walk; a
successful requeue would also leave the later timeout-cleanup path possible.
V58 remains build-only after the V57 panic.
See the [V58 source review and build note](SM-G990B-G990BXXSLIZH2-V58-20261211.md).

The later source audit compared the exact firmware image as well as the
baseline source. In the image's `remove_waiter()` function, disassembly shows
`current->pi_lock` being acquired, `current->pi_blocked_on` being cleared, and
current passed to `rt_mutex_adjust_prio_chain()`. The proxy waiter is a
different task. This is the unfixed behavior addressed by upstream commit
3bfdc63936dd; Android common carries the correction in
[backport 74b647b4](https://android.googlesource.com/kernel/common/+/74b647b4ebe32249d96e79609aa152b85a07039b). The issue is tracked as
[CVE-2026-43499](https://www.cve.org/CVERecord?id=CVE-2026-43499).
The exact bad task selection is now confirmed in the firmware binary; the
available panic dump still cannot prove that it directly produced the invalid
waiter-tree pointer. Do not run another owner-chain EDEADLK cycle. See the
[firmware disassembly and source audit](SM-G990B-G990BXXSLIZH2-rtmutex-source-audit-20261211.md).

V59 arms the readiness abort before CMP, then has the owner release
`f_pi_target` before waiting on `f_pi_chain` if CMP reports a positive count.
With a successful target unlock before the timeout, the requeued waiter can
acquire normally instead of timing out into proxy-lock cleanup. The CMP chain
walk and the unlock/wake PI path still run, and unlock failure can leave
timeout cleanup possible. V59 is build-only and has not been run on the phone.
See the [V59 control report](SM-G990B-G990BXXSLIZH2-V59-20261211.md).

### Earlier status: V33 collector control (2026-12-10)

V28 run 1 reached the CFI/configfs write and read, then missed the pipe-cache gate; it did not reach the read-only pipe proof or root. A delayed `kernel_panic,fatal_exception` reboot followed on the same boot. A separate generic VulnerabilityProbe PI-futex panic occurred before V28. The later truncated trace ends in `try_module_get()` via `misc_open()`; V28's failure cleanup could explain it, but causation is unproven.

A one-attempt V28 repeat stopped at scan attempt 55 immediately after `mmcollect-memfd-ready`, before any child-reaped checkpoint. Its timing-only trace used blocking `waitpid()` with no child timeout. The watcher then issued a deliberate cleanup reboot.

The V29 collector-only follow-up used the bounded active trace and completed 82 scan attempts. It reaped 85 children without the configured 10-second timeout, found a complete 34-object `mm_struct` slab group, and returned its diagnostic success checkpoint. It did not enter CFI, physical read/write, root, or KernelSU stages. The phone stayed on the same boot and remained shell UID 2000, SELinux Enforcing, with KernelSU nodes absent. The post-close slab count rose by 34 objects and remained at 476 objects (14 slabs) in all 11 samples of a five-minute read-only watch on the same boot. This persistence does not establish a collector leak. V30 adds the process and `/proc/self/fd` counters requested by that result; its findings follow.

V30 completed 121 scan passes and reaped 121 children without timeout. It retained 34 target descriptors, closed all 34 with zero close failures, and returned the payload FD count to 3. The active `mm_struct` count rose from 476 to 510 during the run and remained 510 after close and during a five-minute watch. A rebooted idle control rose from 340 to 408 during Android startup, then remained at 408 / 12 slabs in all 11 samples over the next five minutes. V29 and V30 both showed a +34-object change after collection; the idle control did not repeat that increase after startup, but the available samples cannot identify the objects or prove collector causality.

Source review of the target delta shows `proc_mem_open()` uses `mmgrab()` and `mmput()`, and `mem_release()` uses `mmdrop()`. In the supplied 5.4.289 baseline, ordinary last-reference `mmdrop()` invokes `__mmdrop()` synchronously and that function frees via `free_mm()`. The target delta omits these baseline files, so this is an inference from the package's documented baseline-plus-delta layout rather than a full assembled-tree comparison. The persistent sample is consistent with another live reference or unrelated allocated tasks; it is not explained by a generic deferred ordinary final `mmdrop()` in the supplied source model.

V31 completed 69 collector passes and reaped 69 children with no timeout. It recorded 66 occupied slots across four groups, including a complete 34-object selected group. All 34 selected descriptors closed successfully and the payload FD count returned to 3. Per-close snapshots showed 442 active `mm_struct` objects / 13 slabs after every close; the count remained 442 in all six samples of a five-minute watch. This is a third +34-object association across V29–V31, not proof that the collector caused it. The phone stayed on the same boot with the expected fingerprint and kernel, shell UID 2000, SELinux Enforcing, and no KernelSU nodes. CFI, physical read/write, root continuation, and KernelSU loading remained disabled.

The next useful distinction was whether the retained-FD phase is required for the +34 change. V32 ran an unhinted immediate-close control; V33 then repeated it with V31's hint and slot progression. See the [V28 run report](SM-G990B-G990BXXSLIZH2-V28-20261209.md), [V29 collector report](SM-G990B-G990BXXSLIZH2-V29-20261209.md), [V30 resource-count report](SM-G990B-G990BXXSLIZH2-V30-20261209.md), [V31 per-close report](SM-G990B-G990BXXSLIZH2-V31-20261210.md), and [V33 matched-hint report](SM-G990B-G990BXXSLIZH2-V33-20261210.md).

V32 executed the unhinted immediate-close control on the same boot. It completed 69 attempts, reaped 69 children, and closed all 69 returned proc-mem descriptors successfully. The `mm_struct` count remained 442 / 13 slabs through the run and its five-minute watch.

V33 preserved V31's hint/base/slot progression while closing each returned descriptor immediately. It completed 128 attempts, reaped 128 children, accepted 32 unique slots in one group, and saw 96 duplicate slots; all 128 closes succeeded. It did not complete a 34-slot group. The global count stayed 442 / 13 throughout the run and all six samples of a five-minute watch on the same boot. Because the run began at the already-elevated 442 baseline, it does not test whether immediate-close collection would have changed the earlier 408 count. The outcome supports an association between descriptor retention and scan results, not proof that retention caused V31's +34 or identification of the counted objects.

Source audit shows the supplied update does not replace `file_table.c` or `kernel/fork.c`; per Samsung's README those paths remain from the G990BXXUGIYJ1 5.4.289 base. The final `fput` callback is queued as task work for a normal userspace close, and ARM64 runs that work before returning to userspace, so a delayed callback is not the leading explanation for V31's unchanged post-close slab count. The base has Samsung's 180-second FPUT watchdog and a FIVE file-integrity hook before `.release`, but neither changes `mm_count` or `mmdrop()` semantics. The source audit and limits are documented in the [mm lifetime audit](SM-G990B-G990BXXSLIZH2-mm-lifetime-source-audit-20261210.md). KernelSU remained unloaded; no CFI, physical read/write, root continuation, or KernelSU stage ran. See the [V32 report](SM-G990B-G990BXXSLIZH2-V32-20261210.md) and [V33 report](SM-G990B-G990BXXSLIZH2-V33-20261210.md).

This note records two runs of the locally instrumented RMG payload on the
Galaxy S21 FE 5G (`r9q`, `SM-G990B`). It supplements
[`SM-G990B-G990BXXSLIZH2.md`](SM-G990B-G990BXXSLIZH2.md), which documents a
separate payload build and earlier validation results. The first diagnostic
run below panicked; a later one-attempt rerun loaded the KernelSU module without
rebooting, but the `su` control command still failed. Do not treat this payload
as a fully validated root path until the missing control device is explained.

## Device and run

| Field | Value |
| --- | --- |
| Model | `SM-G990B` |
| Firmware fingerprint | `samsung/r9qxeea/r9q:16/BP2A.250605.031.A3/G990BXXSLIZH2:user/release-keys` |
| Android | 16 / SDK 36 |
| Kernel | `5.4.289-qgki-32192773-abG990BXXSLIZH2` |
| RMG run ID | `f25a8b44-6404-4a99-b564-e49a627edad6` |
| Run start | 2026-11-22 16:39 local time |
| Saved panic record | DropBox `SYSTEM_LAST_KMSG`, 2026-11-22 16:47:17 local time |
| Diagnostic artifact | `cve-2026-43499-app-pte2g-mmstats-v3.so` |
| Artifact SHA-256 | `E274FD6D27B420A9C18F80EE69F167F0BD5C95EED6D5F1760D13CA58221513DE` |
| Rerun start | Approximately 2026-11-22 18:00 local time |
| Rerun completion | 2026-11-22 18:08 local time; RMG run ID not captured |

## Outcome

The first attempt ended in a kernel panic and the phone rebooted. On reconnect,
the device reported `sys.boot_completed=1` and `sys.boot.reason=kernel_panic,null`.
The kernel version and firmware fingerprint were unchanged. The first run's
`su -c id` returned `/system/bin/sh: su: inaccessible or not found`.

The later rerun used the same candidate, with the RMG local-payload override
confirmed in Settings and the exact `r9q-G990BXXSLIZH2` profile selected. The
RMG Install screen reported **KernelSU active** and marked support check,
download, kernel exploit, and KernelSU load complete. The phone did not reboot;
`/proc/uptime` continued increasing during the run, and `sys.boot_completed`
remained `1`. Battery Saver was off (`settings get global low_power` returned
`0`; PowerManager reported `mSettingBatterySaverEnabled=false`). The on-screen
completion capture is [`images/SM-G990B-mmstats-v3-KernelSU-active-2026-11-22.png`](images/SM-G990B-mmstats-v3-KernelSU-active-2026-11-22.png).

The module is present in `/proc/modules` as `kernelsu 163840 ... Live`, and
`/data/adb/ksu/bin/su` exists as a symlink to `/data/adb/ksud`. However,
`/dev/ksu` is absent and invoking the staged `su` returned:

```text
Error: grant root through KernelSU control device
Caused by:
    Bad file descriptor (os error 9)
```

The app can report the module loaded from the module-list proof alone; this
does not establish that the KernelSU control channel or an interactive root
shell works. Therefore the rerun is a successful module-load result, but not
yet a verified usable-root result. No reboot or firmware partition write was
performed after completion.

### KernelSU Manager status after the rerun

KernelSU Manager was opened on the same boot. Its status card says “Not
supported” and explains that KernelSU currently supports only GKI kernels,
with image patching offered for GKI devices. It reports manager v3.3.0
(`32601-2`), kernel `5.4.289-qgki-32192773-abG990BXXSLIZH2`, the expected
G990B Android 16 fingerprint, SELinux permissive, and seccomp filter. The
screen also offers manager version `32680`; no manager update was started.
Screenshot: [`images/SM-G990B-KernelSU-manager-status-2026-11-22.png`](images/SM-G990B-KernelSU-manager-status-2026-11-22.png).

This Manager warning is separate from the RMG app's module-load reading:
`kernelsu` remains present in `/proc/modules`, while `/dev/ksu` is absent and
the staged `su` cannot obtain a root grant. The Manager's “Not supported” card
does not by itself prove the module is unloaded; the missing control device
and failed root grant remain the unresolved usability issue.

The user supplied a comparison screenshot from their Galaxy S25. Its Manager
reports **“Working [Jailbreak model]”** and **“LKM”**, with version v3.3.1
(`32680-5`, marked “Aangepast” / customized). The G990B's installed Manager is
v3.3.0 (`32601-2`) and reports “Not supported.” This confirms the expected
working/LKM presentation on the user's other device, but the S25 screenshot
comes from a different, customized Manager build and does not establish what
the G990B Manager should display. The version/build difference alone is not
enough to explain the status mismatch. Keep the findings distinct: RMG and
`/proc/modules` indicate that the G990B LKM loaded, whereas the missing
`/dev/ksu` and failed `su` grant show that its root control path is not usable.
The reason the S21 Manager does not show a working LKM state remains open.
Comparison image: [`images/S25-KernelSU-LKM-working-2026-11-22.jpg`](images/S25-KernelSU-LKM-working-2026-11-22.jpg).

### Driver-fd failure traced from the RMG run log

The completed RMG run log contains the direct late-load result:

```text
[+] Bootstrap root acquired
[+] KernelSU staged for the next boot
late-load: KernelSU driver fd unavailable
```

The final status also says root was obtained but the requested userspace
restart was rejected because Shizuku did not have root. This explains the
split result: the exploit obtained temporary bootstrap root, and RMG accepted
the loaded module-list entry as proof that `kernelsu` was present, but the
KernelSU helper never acquired a usable driver fd. The earlier “KernelSU
active” screen therefore did not establish a working `su` path.

On the live phone, `/proc/modules` lists `kernelsu`, but all of
`/sys/class/misc/ksu`, `/sys/devices/virtual/misc/ksu`, `/sys/module/kernelsu`,
and `/dev/ksu` are absent. The exact installed `/data/adb/ksud` SHA-256 matches
the repository helper (`bafc40f0166418ec7564578d9f181083b33db6ae9815095a3cf67eba7ba551e9`).
The corresponding module object imports both `misc_register` and
`misc_deregister`, so its binary contains the legacy misc-device registration
path. `CONFIG_DEVTMPFS` is disabled in the target kernel config, but the missing
sysfs misc entry shows this is not merely ueventd failing to create the
`/dev/ksu` node or set its permissions: the misc device was not registered (or
was removed) in this boot.

The current accessible kernel ring buffer did not retain a matching
`legacy /dev/ksu registration failed` or `control device registered` message.
The remaining unresolved point is why the module's registration call did not
leave a misc entry: an init-time registration error, a module init path that
did not reach `ksu_supercalls_init()`, or a different runtime module than the
one represented by the local helper are still possible. Do not rerun the
exploit just to collect that message. Prefer to capture the registration log
from a controlled future load or inspect the embedded module offline before
another device run.

### Follow-up diagnosis and local fixes

A later read-only check on the connected phone reconfirmed `kernelsu` in
`/proc/modules`, an existing but empty `/sys/class/misc`, no `ksu` line in
`/proc/misc`, and no `/sys/class/misc/ksu`, `/sys/devices/virtual/misc/ksu`,
or `/dev/ksu`. Filtering the accessible kernel log and Android logcat for the
registration messages returned no result. This confirms the current failure
is at or before misc-device registration, rather than only ueventd failing to
create the `/dev` node.

Source inspection found why RMG could display a misleading success: the
Samsung patch logs the return from `misc_register()` but does not propagate a
failure from `ksu_supercalls_init()` to `kernelsu_init()`. The module can
therefore remain listed as loaded when its control device was not registered.
The app's previous verdict treated that module-list entry alone as proof of a
working KernelSU control channel. In the local `work/rmg-next-source` checkout,
the verdict now treats the module list as load evidence only and reports
“module present, control unavailable” unless a live control probe succeeds.
The target helper source also now includes the `open()` errno in its
“driver fd unavailable” diagnostic so a future controlled load can distinguish
`ENOENT`, `EACCES`, and other failures. These are source changes only; neither
was built, pushed to GitHub, or installed on the phone.

The registration errno itself remains unknown because the current kernel log
does not retain it. A candidate fallback patch is now recorded as
`kernelsu/patches/KernelSU-v3.2.5-r9q-5.4-proc-fallback.patch`. If
`misc_register()` fails, it registers the same ioctl file operations at
`/proc/ksu`; KernelSU userspace and the RMG verification helper then try that
path after `/dev/ksu`. This avoids the reboot kprobe route that the Samsung
5.4 port intentionally disables because of reset protection. The exact target
`Module.symvers` exports `proc_create` and `proc_remove`, so those calls are
available in the recovered target symbol list.

Before the Samsung source archive became available, no candidate had been
compiled or loaded. The public
`Ryujin9610/android_kernel_samsung_sm8350` `ksu` branch currently points to
`99873ef94c646d591b73446be9d2ad61a859694b`; its top-level Makefile sets Linux
`5.4.302`, while this phone runs
`5.4.289-qgki-32192773-abG990BXXSLIZH2`. The repository also has
`permissive` (`698aba15903f89c68337bfca53ee2fca5521c53c`) and `twrp-12.1`
(`fc8a3a77dcbb8b72873aaf0f51d6f40173ae51f3`) branches whose Makefiles say
`5.4.289`, but their latest commits are from November 2025 and do not establish
that they are the source for this 2026 firmware. The permissive branch's R9Q
defconfig is a custom permissive build and differs from the recovered live
config in security and vendor options. Neither branch is the exact source for
this firmware; the matching Samsung OSRC release archive was later obtained
and used for the candidate build below.

### Exact-target offline build

The downloaded `SM-G990B.zip` contains both the generic source archive
`SM-G990B_16_Opensource.zip` and the release update
`SM-G990B_16_Opensource_G990BXXSLIZH2_G990B2XXSKIZH2.zip`. The generic archive
provides `Kernel.tar.gz`; the release archive provides
`G990BXXSLIZH2_kernel.tar.gz`. Samsung's release note says to unpack the
`G990BXXUGIYJ1` base kernel source first, then overlay the `G990BXXSLIZH2`
update. This was done in WSL at `/home/mick/src/sm-g990b-lizh2-osrc`; its
Makefile reports Linux `5.4.289`.

The candidate used the saved target `.config` and exact
`G990BXXSLIZH2.Module.symvers.gz`, plus the official Android Clang
`r383902b1` release whose reported compiler string matches the config's
`clang version 11.0.2` and compiler commit. The prepared tree computes
`5.4.289-qgki-32192773-abG990BXXSLIZH2`, exactly matching the phone's reported
kernel release.

The first compile exposed Samsung SELinux policy structures that differ from
the newer KernelSU policy mutation code. Building with
`CONFIG_KSU_LEGACY_SELINUX=y` selects the port's legacy SELinux stub and lets
the module compile. That stub explicitly disables KernelSU SELinux policy
mutation and says permissive mode is required; this is a material runtime
limitation and was not tested on the phone. Samsung KDP support was enabled.

The kernel object built after setting `KBUILD_MODPOST_WARN=1`. It has 23
undefined imports absent from the target `Module.symvers`, versus 21 in the
older local module. This matches the custom loading path in `ksuinit`: it reads
`/proc/kallsyms`, relocates undefined symbols in the ELF, and then calls
`init_module`. The loader temporarily writes `1` to
`/proc/sys/kernel/kptr_restrict` while reading symbols, then attempts to
restore its prior value. All 23 of the candidate's otherwise-unexported
symbols appear in the recovered exact-firmware kernel ELF, and the target
config has `CONFIG_KALLSYMS_ALL=y`. This is static evidence that the custom
resolver has names to look up; live `/proc/kallsyms` visibility and successful
runtime relocation remain unverified. A normal `insmod` load is not
established. The candidate's module `vermagic` matches the exact firmware
release.

The paired `ksud` was built for `aarch64-linux-android` with Android NDK r27c,
API 21. Its `android16-5.4_kernelsu.ko` asset is the candidate module above,
and its userspace includes the `/proc/ksu` fallback path. The first userspace
build did not yet embed the module; the recorded artifact is from the clean
rebuild after adding the correctly named KMI asset.

The patched `ksud` checks whether any KernelSU module is already loaded and
skips loading its embedded candidate if so. The last recorded phone state had
the previous `kernelsu` module present, so a future candidate attempt would
need a fresh boot or a separately validated unload. The phone state has not
been rechecked, and neither action was taken here.

Artifacts are saved as candidates in `kernelsu/`:

- `android16-5.4_kernelsu-r9q-G990BXXSLIZH2-kdp-proc-fallback-candidate.ko`
  SHA-256: `e42b03a7403741a586c66efb3b4a25c0e63852ad911ba54afb7778425c158fd3`
- `ksud-r9q-G990BXXSLIZH2-kdp-proc-fallback-candidate`
  SHA-256: `1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77`

These are compile outputs only. They have not been installed, loaded, or run
on the phone, and no exploit, reboot, or firmware write was performed during
this follow-up.

No firmware partitions were flashed. The panic was investigated from the
saved Android DropBox kernel log. Access to `/sys/fs/pstore` and
`/proc/last_kmsg` from the unprivileged shell had been denied, but the saved
DropBox `SYSTEM_LAST_KMSG` entry was readable through `dumpsys dropbox`.

## Panic evidence

The saved kernel log reported:

```text
Unable to handle kernel NULL pointer dereference at virtual address 0000000000000001
Internal error: Oops: 96000005 [#1] PREEMPT SMP
CPU: 1 PID: 4063 Comm: sh
pc : _raw_spin_trylock+0x1c/0xac
lr : rt_mutex_adjust_prio_chain+0x108/0x890
```

The relevant call trace was:

```text
_raw_spin_trylock+0x1c/0xac
rt_mutex_adjust_prio_chain+0x108/0x890
remove_waiter+0x234/0x270
rt_mutex_cleanup_proxy_lock+0x50/0x9c
futex_lock_pi+0x5d0/0x7b0
do_futex+0xb4/0x1ac
__arm64_sys_futex+0xc8/0x16c
```

The fault address was `0x1`; the register dump also showed `x0=0x1` at the
spinlock attempt. This establishes that the failure occurred in the kernel's
priority-inheritance futex cleanup path while it tried to use an invalid
spinlock address. The instruction-level analysis below identifies the
corrupted waiter field; the saved log alone does not identify which userspace
`FUTEX_LOCK_PI` call led there.

### Exact kernel instruction analysis

The Desktop AP archive was found at
`C:\Users\admin\Desktop\SAMFW.COM_SM-G990B_EUX_G990BXXSLIZH2_fac` (the
directory name has no separator between `SAMFW` and `COM`). Its
`boot.img.lz4` was extracted and decompressed locally. The resulting kernel
Image SHA-256 is
`65345CD2969F22A10749F4B5B31ED631954A749C3CAD53292C5ED7D116484C40`, matching
the existing `work/firmware-analysis/kernel.Image`. The recovered ELF in
`work/firmware-analysis/kernel-recovered.elf` contains the relevant symbols
and can be disassembled at the exact fault addresses.

The ELF confirms the bad value came from the PI-blocked waiter of the task
being walked by `rt_mutex_adjust_prio_chain()`:

```text
rt_mutex_adjust_prio_chain:
  ldr x25, [x19, #0x900]     // task argument's pi_blocked_on
  ldr x8,  [x25, #0x38]     // pi_blocked_on->lock
  cmp x23, x8
  ...
  mov x0, x23
  bl  _raw_spin_trylock

_raw_spin_trylock+0x1c:
  ldr w8, [x0]
```

The task offset `0x900` and waiter lock offset `0x38` match this target's
profile. The crash's `x0=1` and fault address `1` therefore identify the
specific invalid value: at the time of the fault,
`task_argument->pi_blocked_on->lock == 1`. The kernel tried to read the
spinlock word at address `0x1`. The `task` argument is not necessarily
`current`: in the `remove_waiter()` path, the first argument to
`rt_mutex_adjust_prio_chain()` is the PI lock's owner task. The `Comm: sh`
line names the thread that faulted, not necessarily the owner whose PI chain
contained the invalid waiter. The panic register dump gives the chain-walk
task argument as `x19=0xffffff8082dfaf40`; without a vmcore or memory snapshot,
that address cannot be mapped back to a task name or TID.

The panic registers place `SP` at `0xffffffc03f96bb40` and the loaded
`pi_blocked_on` waiter at `0xffffffc03f963cd8`, a difference of `0x7e68`.
The exact firmware config has `CONFIG_VMAP_STACK=y`, 4 KiB pages, and no
KASAN. The repo's [arm64 `memory.h`](https://github.com/Ryujin9610/android_kernel_samsung_sm8350/blob/vanilla/arch/arm64/include/asm/memory.h)
defines 16 KiB task stacks and 32 KiB VMAP stack alignment for that config.
The two addresses fall in separate aligned stack regions.
Because the chain walker follows the lock owner's waiter, that separation is
consistent with the owner being a different task from the faulting thread; it
does not by itself prove the pointer was stale or outside a valid stack.

The backtrace's `futex_lock_pi+0x5d0` return address also matches the
disassembly: `futex_lock_pi` calls `rt_mutex_cleanup_proxy_lock` at `+0x5cc`,
then resumes at `+0x5d0`. This is the cleanup path taken after a failed or
timed-out PI lock. It is consistent with the sanitizer hypothesis below.

## Payload progress before the panic

The run log showed that the corrected static physical image base was used:
`kernel_phys_load=0xa0080000`, a `0x20080000` delta from the earlier
`0x80080000` value. KASLR setup completed and the log reached the controlled
order-3 allocation/reclaim phase:

```text
controlled order-3 UNMOVABLE seed sends=128/128
controlled mm group attempt=32 base=ffffff852b518000 slot=20 count=1/34
```

The device reset before the collection returned, so the added scan/leak/group
counters were not printed. The RMG run record remained marked `Running` because
the device reset interrupted the app-side run record.

## Source correlation

The target profile defines `rt_mutex_waiter` fields including
`FAKE_WAITER_LOCK_OFF=0x38`, and documents assumptions about the reclaimed
waiter location and readiness-bitmap spray in
[`target.h`](../src/targets/r9q-G990BXXSLIZH2/target.h). The route implementation
and register/stack overlay are in
[`fops.c`](../src/targets/r9q-G990BXXSLIZH2/port/fops.c). The observed fault is
therefore confirmed to reach PI-chain cleanup with a waiter lock value of 1.
The payload source's precise runtime state at the crash remains unconfirmed.

`route_pi_sanitize()` remains a possible call site because it uses a timed
`FUTEX_LOCK_PI`, and the trace is in the timeout cleanup path. However, the
owner-walk semantics weaken the earlier hypothesis that it directly exposed
the faulting thread's own waiter:

1. `run_main_route_threads()` starts `sanitize_holder_thread()`, which acquires
   `f_pi_sanitize` and holds it until the route is marked done.
2. Saved same-profile RMG logs show `readiness_pause=on`; in that mode the
   `SIGUSR1` handler runs `do_readiness_pause_route()`.
3. After the handler returns, `waiter_thread()` sets `route_done` and then
   calls `route_pi_sanitize()`. The controller releases the helper when it
   observes `route_done`; other run logs show the sanitizer lock timing out
   with a 50 ms deadline.
4. A timed-out PI-futex waiter is consistent with the saved
   `futex_lock_pi -> rt_mutex_cleanup_proxy_lock -> remove_waiter` stack.
   `remove_waiter()` clears the faulting thread's own `pi_blocked_on`, then
   adjusts the PI lock owner. The faulting chain therefore requires the owner
   task's `pi_blocked_on->lock` to be `1` (or an equivalent chain-walk state
   that reads `1`).

This explains why the last visible `controlled mm group` line is not
necessarily the crashing operation: the controller thread handles the pipe
preparation request and can log the reclaim scan concurrently with the signal
handler and other PI-futex activity. The kernel evidence confirms an owner
task's `pi_blocked_on->lock` value was `1`. It does not establish that
`route_pi_sanitize()` was the userspace caller, or identify which route wrote
`1` into the owner waiter's lock field. The sanitizer helper normally holds
its own PI futex without blocking on another lock, so its owner would ordinarily
have no PI chain; reproducing this exact chain through the sanitizer would
require additional state corruption that has not been demonstrated.

Other saved same-profile RMG runs show the sanitizer call returning
`lock=-1 errno=110` (timeout), followed by `unlock=-1 errno=1` (not owner).
That establishes the timed-out path is expected in this route; timeout by
itself is not enough to explain the panic. The distinguishing condition in
this run is the invalid owner waiter lock observed by the kernel.

There is also a source/config discrepancy to resolve: the readiness overlay
comments in `fops.c` describe the relevant 5.4 path as having no `VMAP_STACK`,
while the exact firmware config enables it. VMAP stack alignment does not by
itself change a function's frame size, but it changes stack allocation and
interrupt-stack assumptions. Revalidate the overlay/IRQ rationale against the
exact kernel before relying on those comments.

## Current limits and next offline checks

- The exact `FUTEX_LOCK_PI` caller is not recoverable from the saved kernel
  trace alone. The complete RMG stdout/stderr for run
  `f25a8b44-6404-4a99-b564-e49a627edad6` would help establish which stage was
  active immediately before the reset.
- The owner task is identified only by a register-held `task_struct` address;
  the saved log has no memory snapshot of that task or its waiter. It therefore
  cannot show which overlay, spray phase, or other PI operation wrote `1`.
- Next analysis should identify which task owns the futex being cleaned up,
  correlate the exact run's final messages with that owner's PI chain, and
  revalidate stack/IRQ geometry with `CONFIG_VMAP_STACK=y`. Do not treat the
  current diagnostic artifact as safe to repeat based on this diagnosis.

## 2026-11-22: RMG Extended attempts

### 18:00 successful exploit, KernelSU control check incomplete

Install-history record `21b12d29-f41e-4cf7-a1f4-d3d3fd7f7b72` is marked
`Succeeded` and ran from 18:00:12 to 18:08:10 local time. It used the imported
`cve-2026-43499-app-pte2g-mmstats-v3.so` override with source commit
`c7121f9cd66ee70550eda247e8feecfff8ccad38`. The exploit completed its pipe
physical read/write route (`done=1 root=1 read_ok=1 write_ok=1`) and changed
the execution uid from 2000 to 0. RMG recorded `Bootstrap root acquired` and
`Rooted in 7 min 56 s`.

The subsequent KernelSU stage did not validate cleanly. The log says
`late-load: KernelSU driver fd unavailable`; its control-channel check found a
native probe but no Shizuku `su`, and the helper printed no control report.
The app also says `KernelSU is loaded, but the payload's own check failed`,
then marks KernelSU active and the overall install successful. It staged the
older `ksud-s25u-kdp` service from the `c7121f9` profile for the next boot.
This supports the distinction between successful temporary root and an
unavailable or unrecognized KernelSU driver/control endpoint. The saved record
does not itself include a direct `/dev/ksu` directory listing, so the exact
node's absence is not independently proven by that history file. This success
predates manifest commit `2976ceb`, which points to the proc-fallback helper;
that newer helper was not tested in this successful run.

### 21:37 failed attempt after the manifest update

After the phone's swipe-only keyguard was dismissed through Android's normal
`wm dismiss-keyguard` path, the separate RMG Extended app was used (package
`dev.rushiranpise.rmgnext`, version `0.13+local.af081c2`, code `28063401`).
Its payload-source editor already had
`Ryujin9610/Root-My-Galaxy-Payloads @ r9q-g990b-lizh2` enabled. The app verified
that source at commit `2976ceb3e5a1e351c448b6948522d2e7f7440685` and reported
`Matches this device: r9q-G990BXXSLIZH2`. The selected catalog entry was
`CVE-2026-43499`, shown as `Galaxy S21 FE 5G (SM-G990B) | Kernel 5.4.289`,
`Exact kernel match`, with the source label above. This resolves the earlier
confusion with the other installed RMG package (`dev.busung.s25uroot`), whose
settings screen did not expose the payload-source manager.

RMG Extended honored its imported-exploit override and staged the phone's local
`cve-2026-43499-app-pte2g-mmstats-v3.so`. The staged file and
`files/local-payload/local-exploit.so` had the same SHA-256:
`e274fd6d27b420a9c18f80ee69f167f0bd5c95eed6d5f1760d13ca58221513de` (140,592
bytes). The exploit listed in the manifest at source commit `2976ceb` was not
the file run: it was 134,072 bytes with SHA-256
`f0a2b39c3d3a0e05beccd839f3e2af2417ca7f60e849b4e5e6bee898688b437b`. The
modified artifact in the local repository worktree was also different: 135,312
bytes with SHA-256
`daf8a8380b31f9d4ebc81f7a713d8e3a6efea9c4cad99b879f7acd7099a6dc87`.
Therefore this run tested the phone's imported v3 build, not the branch's
manifest artifact or the current worktree artifact. The history records
`KernelSU service verified` and `Payload download complete`; the KernelSU
service was downloaded and verified. RMG then executed one independent
exploit attempt (`attempts=1/1`) using Shizuku. The startup context was
ordinary shell (`uid=euid=2000`, SELinux `u:r:shell:s0`, enforcing), and the
build label was `r9q-G990BXXSLIZH2-diag-pte2g-once`. KASLR discovery succeeded
through tracefs with slide `0x1e8000` and the corrected physical image delta
`0x20080000`.

The controlled reclaim scan completed with
`scans=192 leak_miss=0 accepted=43 invalid=0 overflow=0 duplicate=0`,
`groups=2`, and `best=34/34`. Spectrum setup succeeded at 512 and 4096
entries but failed at 1024, 2048, 8192, 16384, and 32768 with `errno=12`
(`ENOMEM`); the exploit continued with two spectrum entries. The first
readiness-cow path reported a CFI miss at step 33, then its overlay attempt
reported `ret=118`, `mprotect=0/0`, `blocked=0`, and `overlay=1`. The PI
readiness canary had `gate=1`, but the subsequent live snapshot had
`live_root=0` and no detected root transition.

The fallback pipe physical-read/write path did not find a matching reclaimed
pipe page. It logged `pipe physrw attempt=1/1 failed`, followed by
`pipe-physrw-summary ... done=0 root=0 kaslr=1`, `read_ok=0`, `write_ok=0`,
and `uid=4294967295->4294967295`. The install-history record
`c5ca4609-22c3-4d5c-b407-4daa1682a3ea.json` ends with:

```text
[-] stability keeper pid=27025 retaining dirty fops page; reboot required
[-] exploit attempt=1/1 failed status=1
[!] exploit failed after 1 independent attempts
[-] The payload failed with code 255 — the command could not be run:
    a refused or unavailable privilege, or nothing to execute
[*] Failed at: Running kernel exploit
failureStage: Exploit
```

The phone remained ADB-accessible and completed a reboot after this result.
After reboot it reported the same Android 16 firmware and
`5.4.289-qgki-32192773-abG990BXXSLIZH2`; the shell still had uid 2000 and
`/dev/ksu` was absent. No KernelSU load was attempted after the failed exploit.
Do not retry this candidate without first resolving the pipe physical-read/
write discovery failure and reviewing the new readiness/overlay trace. The
`errno=12` spectrum allocation failures are additional evidence to account for
in any next diagnostic build.


### 22:06 failed attempt with candidate helper staged

Install-history record `b0cf09fb-9336-41b0-bffa-3cc3832aa26b` is the next
single-attempt run. It used the same imported exploit override
`cve-2026-43499-app-pte2g-mmstats-v3.so` (SHA-256
`e274fd6d27b420a9c18f80ee69f167f0bd5c95eed6d5f1760d13ca58221513de`), not
the modified local worktree artifact (SHA-256
`daf8a8380b31f9d4ebc81f7a713d8e3a6efea9c4cad99b879f7acd7099a6dc87`). The
run reached KASLR discovery and controlled reclaim, then failed before root at
pipe page-cache identification: `reclaimed-page cache match=0`,
`first_page=0000000000000000`, and `pipe physrw attempt=1/1 failed`. The summary
reported `done=0 root=0`, `read_ok=0`, and `write_ok=0`; it left the dirty fops
page retained and required a reboot. The phone was subsequently rebooted and
returned online on the same Android 16 / LIZH2 build. After reboot the shell
remained uid 2000 and `/dev/ksu` and `/proc/ksu` were absent.

The proc-fallback KernelSU service candidate was available in RMG's cache under
`ksud-s25u-kdp`, with the expected SHA-256
`1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77`. It was
verified/staged before the run, but the exploit never acquired root, so this
attempt provides no evidence about whether the helper can expose a working
KernelSU control interface.

#### Live cache-alias candidate

The current local `port/pipe.c` modification reads the live
`physvirt_offset` and `kimage_voffset`, derives the linear-map alias for
`kmalloc_caches`, and accepts its cache table only when a full table read
matches the canonical kernel-image mapping byte-for-byte. This is a useful
fail-closed mapping diagnostic for the repeated cache-match failure. It was
not the source used by the 22:06 phone run. The later single-run test below
confirmed that the table mapping matches, but also showed that the candidate
order-3 page was not recognized as the expected pipe-buffer slab. The live
table match alone therefore did not establish physical read/write access.

The proc-fallback helper remains untested because root was not acquired and its
helper stage never ran.

The cache-table experiment was built with NDK r27b (12297006) on 2026-11-22.
The output is a valid AArch64 Android 30 shared object, 135,784 bytes,
SHA-256 `c845e10ba1385c73e7e6483381bee7746ce393c17afa1cc8564f7788c6dd6a66`.
Compilation completed with only existing unused-function warnings. This is a
new candidate build, not a reproduction of the earlier hardware-tested binary.
It was subsequently exercised in the single-run test below; it has not passed
the pipe physical read/write stage, so its effectiveness and KernelSU helper
behavior remain unverified.

### 22:33 single-run test of the live cache-alias candidate

After commit `5dfd5c71acd57d0011f88a3ffa69eca9cd896ef6` was pushed, the rebuilt
payload was imported into RMG Extended as `r9q-live-cache-candidate.so`. The app
reported the exact `r9q-G990BXXSLIZH2` profile, selected the user fork and
`r9q-g990b-lizh2` branch, verified the KernelSU service, and logged one
independent exploit attempt. The app used the imported local exploit (not a
second download); its repository branch still supplied the KernelSU helper
candidate. The complete UI log was saved locally as
`work/rmg-run-2026-11-22-2232.txt`.

The attempt found KASLR at slide `0x1e8000` and completed the readiness-COW
step (`success=1`, `step=8`, `errno=0`), but failed in each of the three
internal pipe-reclaim rounds before physical read/write or root. Each round
reported `phys step pipe probe found=0`, zero candidate `pipe_buffer` scans,
`first_page=0000000000000000`, and a cache-gate diagnostic with
`matched=0`, `page_index=-1`, and `cache_slot=-1`. The final summary was
`done=0 root=0 kaslr=1`, `read_ok=0`, `write_ok=0`, and the app said one
independent attempt failed. The stability keeper retained the dirty fops page;
ADB disconnected during recovery, then the phone returned after reboot with
`5.4.289-qgki-32192773-abG990BXXSLIZH2`, shell uid 2000, and no `/dev/ksu` or
`/proc/ksu`. Since temporary root was never obtained, the proc-fallback
KernelSU helper was not loaded or tested.

#### What the new mapping trace establishes

All three rounds read the runtime globals successfully:
`physvirt_offset=0x0000008080000000` and
`kimage_voffset=0xffffffbf70000000`. For the KASLR-adjusted canonical
`kmalloc_caches` address `0xffffffc0127e8910`, the payload derived the linear
alias `0xffffff80227e8910`; the full 224-byte read succeeded and matched the
canonical image mapping (`match=1`). It resolved both normal and cgroup 1 KiB
cache slots to `0xffffff8000897600`. The older static `data_addr()` alias was
`0xffffff80827e8910`, so the live-derived route supplied a valid cache table
without relying on that stale alias.

The target-specific Samsung source archive in
`C:\Users\admin\Desktop\kernel source\SM-G990B.zip` contains the 5.4 kernel
`struct page` definition. Its slab-cache pointer is at offset `0x18`, and its
`page_type`/`active` union is at offset `0x30`, matching the target constants.
The scans read zero at the slab-cache field for every subpage; several also
showed `0xdead000000000122` in the list field, consistent with a freed-list
poison value. These observations are consistent with pages that were not then
owned by the expected kmalloc-1 KiB SLUB cache; this run does not identify
which allocator or object last owned them. The cache-table alias correction
worked; the remaining demonstrated failure is that the pipe reclaim did not turn the
candidate order-3 page into the target slab or a recognizable pipe-buffer
array.

Do not make another blind retry. The next useful investigation is to trace
why the controlled release/reclaim sequence leaves the order-3 candidates out
of the kmalloc-1 KiB cache and determine whether this app's allocations use a
memcg child cache. Preserve the one-attempt-per-run limit and do not infer
helper behavior from this failed run.

### Samsung memcg allocator path

The exact source also exposes a separate cache-classification issue. In
`fs/pipe.c`, the pipe buffer array is allocated by `kcalloc(...,
GFP_KERNEL_ACCOUNT)`. The exact kernel's `mm/slab.h` routes accounted SLUB
allocations through `memcg_kmem_get_cache()` when the memcg-kmem static key is
enabled; `mm/memcontrol.c` documents that this may select a dynamically created
per-memcg cache. Those child caches are created asynchronously and are stored
in the parent cache's memcg cache array, not as extra entries in the global
`kmalloc_caches` table. The downloaded firmware config enables both
`CONFIG_MEMCG` and `CONFIG_MEMCG_KMEM`.

The target currently sets `KMALLOC_CGROUP_TYPE=0`, and the live trace showed
the normal and cgroup-labelled 1 KiB table slots resolving to the same base
cache pointer. That check cannot identify a child cache pointer. Therefore,
even after a page is genuinely reclaimed by a pipe buffer array, comparing its
`struct page.slab_cache` only against the global base cache table can reject a
valid accounted pipe cache. The current run still did not reach that case:
every inspected candidate page had a zero cache pointer, so the cache-clone
issue is a confirmed source-level blind spot, not the demonstrated cause of
this run's reclaim miss.

The controlled reclaim path first allocates drain pipe arrays, releases an
order-3 page held by a uniquely marked AF_UNIX skb, drains the capturing skb,
then allocates the reclaim population. Although intended to reuse that page
for kmalloc-1 KiB pipe arrays, the run's page metadata and marker scan did not
show that reuse. The next offline step is to trace the app's memory-cgroup
context and the allocator's reuse constraints, then design diagnostics that
recognize both the exact accounted-cache owner and the actual pipe-buffer
contents. Do not weaken the cache gate or run another attempt until that
diagnostic is concrete.

### AF_UNIX backing and pipe-array lifetime check

The firmware's `net/unix/af_unix.c` confirms that ordinary stream `sendmsg`
uses paged skbs. For the controlled probe, the requested fragment order is
`get_order(UNIX_SKB_FRAGS_SZ)`; `net/core/skbuff.c` then tries an order-3
`alloc_pages()` allocation for the 32 KiB data area, falling back to order-0
pages only if that high-order allocation fails. Consuming and freeing the skb
releases its fragment references through `put_page()`. This path does not use
the per-task `task_frag` cache used by other socket send paths, so a persistent
task-fragment reference is not supported as the explanation for the observed
miss.

The exact `fs/pipe.c` also shows that resizing a pipe allocates its new buffer
array with `kcalloc(..., GFP_KERNEL_ACCOUNT)` and immediately calls `kfree()`
on the old array after swapping it. The requested 16-slot array is 640 bytes
(`16 * sizeof(struct pipe_buffer)` at 40 bytes each), which maps to the 1 KiB
kmalloc bucket as expected. These source paths validate the intended allocation
sizes and lifetime, but they do not prove that SLUB subsequently takes the
specific released order-3 page. All eight candidate subpages still had zero
slab-cache metadata in the live trace.

After reboot, the unprivileged ADB shell could read `/proc/slabinfo`. The live
`kmalloc-1k` row reported object size 1,024, 32 objects per slab, and 8 pages
per slab; `mm_struct` reported 960-byte objects, 34 objects per slab, and 8
pages per slab. This confirms that both the controlled `mm_struct` page group
and the base `kmalloc-1k` slab geometry are order 3 on the running firmware.
It validates `PIPE_OBJS_PER_SLAB=32`; a wrong 1 KiB slab order is not the
explanation for the miss. The row reflects the global base cache after the
attempt, not the app's then-current per-memcg cache.

At the time of this follow-up, the phone exposed a cgroup v2 `memory`
controller, but RMG Extended was not running, so its app-specific cgroup path
and memcg cache ID could not be read. The kernel's page-fragment and pipe-array
lifetime checks did not establish a different root cause. The remaining
diagnostic should snapshot the released page's metadata after the AF_UNIX skb
is freed and during each 32-object reclaim batch. That will show whether the
block stays free, is split/merged, or becomes a slab, and report the actual
owning cache pointer without relaxing the cache gate. The app's memcg ID
remains unknown until its process is running and its cgroup path can be read.

### Staged reclaim snapshot candidate

On 2026-11-22, the diagnostic candidate added read-only snapshots of the
candidate order-3 page after the AF_UNIX skb is drained/freed, after 192 pipe
arrays, after the next array, and after the full reclaim population. At each
checkpoint it resolves distinct compound-page heads and records the
`slab_cache` pointer, `page_type`, read results, and errno. It does not change
the cache acceptance gate or write to kernel memory. The 192/193 boundary
checks whether reclaim first consumes the six drain slabs before requesting a
new slab page.

The candidate compiled successfully with NDK r27b as an AArch64 Android 30
shared object, 136,400 bytes, SHA-256
`415dbca2abb4e3df8f4f90b637a9a8b5d4992b1a6d956d9545d424f4d2239fa5`. The
artifact and target manifest are synchronized. The on-device result is recorded
below; only one independent attempt was run.

### Staged reclaim diagnostic run (2026-11-22)

The staged diagnostic candidate (`cve-2026-43499-app.so`, SHA-256
`415dbca2abb4e3df8f4f90b637a9a8b5d4992b1a6d956d9545d424f4d2239fa5`) was
run once through RMG Extended on the connected SM-G990B. The RMG supervisor
reported `attempts=1` and `exploit attempt=1/1`; the payload then performed its
three built-in pipe-physrw reclaim rounds. The phone was on the expected Android
16 build and kernel at start.

The setup reached the forced KASLR profile, controlled `mm_struct` reclaim,
readiness COW (`success=1`), and both CFI read and write probes. All three pipe
physrw rounds failed. The first and third round diagnostics showed the released
order-3 candidate page's eight subpages still lacked the selected kmalloc-1k
slab-cache match; the cache gate remained closed (`matched=0`, `page_index=-1`,
`cache_slot=-1`, `gate=0`). The pipe-marker scan also found no candidate pipe
buffer (`found=0`). The payload summary was `done=0 root=0`, with
`read_ok=0 write_ok=0 rw64=0/0`; no KernelSU node appeared.

RMG reported that its stability keeper was retaining a dirty fops page and
required a reboot. The device was rebooted after the failed run. ADB reconnected,
`sys.boot_completed` returned `1`, the original kernel
`5.4.289-qgki-32192773-abG990BXXSLIZH2` was present, the ADB shell remained
unprivileged (`uid=2000(shell)`), and neither `/dev/ksu` nor `/proc/ksu` existed.
No additional exploit run or flash was performed.

This run confirms the candidate's earlier checkpoint finding: the intended
order-3 block was not recognized as the selected base kmalloc-1k slab during
these observations. It does not prove whether the block remained free, was
reallocated to a different cache, or became a memcg child cache that the current
gate cannot recognize. The run does not establish temporary root or KernelSU
loading. Keep the acceptance gate unchanged; the next step is offline source
work to identify actual memcg cache ownership and trace allocator reuse before
considering another device attempt.

### Follow-up: source package and exact-target reference review (2026-11-22)

The downloaded `C:\Users\admin\Desktop\kernel source\SM-G990B.zip` is not a
complete kernel tree. It contains `SM-G990B_16_Opensource.zip`, whose inner
`G990BXXSLIZH2_kernel.tar.gz` is only about 240 KB and contains a small set of
35 vendor update files. The accompanying `G990BXXSLIZH2_kernel.txt` explicitly
says to first download and unpack the `G990BXXUGIYJ1` kernel source, then overlay
this update. It does not contain core files such as `fs/pipe.c`,
`mm/slub.c`, or `mm/memcontrol.c`. Obtain the matching base source before using
this local package to make claims about those core paths.

A public exact-target standalone reference is available at
https://github.com/k-o-n-t-o-r/ghostlock-sm-g990b. Its README and technical
notes claim two independent clean-boot successes on this exact model, firmware,
and kernel. These are repository-owner claims, not independently verified
results. Its described root chain is a temporary uid-0 daemon and does not by
itself demonstrate KernelSU loading or `/dev/ksu` support.

A source comparison found one concrete reclaim-order difference worth testing
offline. In the reference `src/pipe.c`, drain pipe arrays remain allocated while
the marked skb that captures the target order-3 page is freed; reclaim pipe
arrays are grown afterward. In this branch's staged diagnostic,
`pipe_stage_exact_order3()` frees the drain arrays while the marked skb still
pins the target, then frees the skb and grows the reclaim population. This may
change which order-3 page the next slab allocation uses. It is a plausible
allocator-order explanation, not yet a demonstrated cause. The last device run
showed the target page had no recognized slab-cache owner after the skb free and
never passed the pipe cache gate.

That comparison motivated the separate drain-array lifetime candidate documented
below. The standalone binary was not used.

### Drain-array lifetime candidate (2026-11-22)

Based on the reference comparison, the target port now has a separate
experimental build that keeps the 192 drain pipe arrays allocated while the
marked skb is released and while the reclaim population is grown. This removes
the local version's pre-release drain-array shrink and follows the allocation
lifetime used by the standalone reference. It does not change the cache gate,
KASLR profile, or privilege-escalation path.

The candidate compiled with Android NDK r27b as an AArch64 Android 30 shared
object. Size: 136,368 bytes. SHA-256:
`4d97a75d1201ed085c60a9fe78aa33b99837532ebe6a383b94d4c87e4850af73`. It is
stored separately as `artifacts/r9q-G990BXXSLIZH2/cve-2026-43499-app-drain-order.so`;
the current supported payload artifact and manifest remain unchanged. The device
run and its KernelSU result are recorded below. The standalone reference's
temporary-root claim remains separate from the RMG result.

### Drain-array lifetime candidate run (2026-11-23)

After a clean reboot, the candidate was imported into RMG Extended and run once
for the exact `r9q-G990BXXSLIZH2` profile. The on-device SHA-256 matched the
published candidate:
`4d97a75d1201ed085c60a9fe78aa33b99837532ebe6a383b94d4c87e4850af73`.
The supervisor reported `attempts=1` and `exploit attempt=1/1`. The pipe
order-3 oracle captured probe 0. The payload summary reported `done=1 root=1`,
and the RMG install screen showed `KernelSU active`, with all four run stages
checked and the text “KernelSU was loaded and checked successfully.” A screenshot
was saved locally as `rmg-success.png` in the investigation workspace.

Afterward, the RMG screen also reported that its Shizuku-based soft-restart
action was rejected because Shizuku did not have root permission. No soft restart
was triggered. The phone remained booted on
`5.4.289-qgki-32192773-abG990BXXSLIZH2`; `sys.boot_completed=1` and the ADB
shell was still `uid=2000(shell)`. The shell could not find `/dev/ksu` or
`/proc/ksu`, but could see `/sys/module/kernelsu` and `/data/adb/ksu`; the
`rmgnext-helper` process was running as `root`.

### Follow-up: KernelSU control channel (2026-11-23)

Read-only inspection of RMG's retained install history corrected the earlier
interpretation above: the run proves that a module named `kernelsu` was loaded,
but it did **not** prove that KernelSU's control interface was usable. The saved
payload output says `late-load: KernelSU driver fd unavailable`, then reports
that the helper printed no control report and that module-list inspection found
`kernelsu`. RMG's own summary says its payload check failed and that the module
load alone was counted. The control readings also report no KernelSU `su` through
Shizuku. The separately printed `native probe yes` needs interpretation against
the exact app build, because it did not turn this run into a verified control
channel. Treat the app's “KernelSU active” screen as a module-presence indication
for this run, not confirmation that `su` or `/dev/ksu` works.

Source review now explains that reading: `NativeProbe.isKernelSuActive()` only
checks whether `/sys/module/kernelsu` exists, then searches `/proc/modules` for
`kernelsu`. It does not open the driver device or test an ioctl. Thus
`native probe yes` is another module-presence signal, not independent evidence
of a working control channel. The current uncommitted RMG Next changes remove
the explicit `ModuleLoaded` proof, but still treat `ControlProof.NativeProbe`
as sufficient; with this observed `native probe yes`, their new
`LoadedWithoutControl` branch may still not be selected. This is a source-review
finding only; those pre-existing changes were left untouched. Before relying on
that fix, its control verdict must stop treating the native module-presence
probe as a control proof.

The app-private payload cache contains
`files/payloads/Ryujin9610_Root-My-Galaxy-Payloads_r9q-g990b-lizh2--r9q-G990BXXSLIZH2/ksud-s25u-kdp`.
Its SHA-256 is
`1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77`, exactly
the digest declared by the target's `kernelsu` entry in `support/targets-v3.json`
and of the published `ksud-r9q-G990BXXSLIZH2-kdp-proc-fallback-candidate`
artifact. Therefore the generic `ksud-s25u-kdp` staging filename does not
indicate that the S25U daemon bytes were selected. RMG could not read back the
installed `/data/adb/ksud` copy to compare its version, so equality of the
installed copy with the staged candidate remains unverified.

The selected artifact is an experimental variant, not the repository's
primary exact-target pair. At the time of this entry, `kernelsu/README.md`
described `ksud-r9q-G990BXXSLIZH2-kdp` and
`android16-5.4_kernelsu-r9q-G990BXXSLIZH2-kdp.ko` as hardware-proven. Later
retained history superseded that claim: Candidate Q used the exact primary
`ksud` and still reported `KernelSU driver fd unavailable`. That daemon is
4,844,920 bytes with SHA-256
`bafc40f0166418ec7564578d9f181083b33db6ae9815095a3cf67eba7ba551e9`; the
profile instead selected the 4,849,960-byte proc-fallback candidate. This is
the clearest actionable discrepancy found so far. It does not prove why the
candidate's driver fd was unavailable, and the repo's earlier hardware-test
claim has not been independently repeated in this investigation. Do not swap
artifacts into the already-loaded module on this boot; compare and validate the
known-good pair offline, then consider a clean-boot controlled run only with
separate approval.

The local RMG Next source tree already contains uncommitted changes that add a
`LoadedWithoutControl` result and prevent a module-list entry alone from being
treated as a usable KernelSU control channel. These files were not changed as
part of this investigation. The next useful step is to compare the experimental
candidate against the primary exact-target G990B pair, especially module
registration and daemon control-fd behavior, and to resolve what the native-probe
result represents in the installed app build. Do not try another exploit or
restart this still-successful boot until a concrete fix is ready and separately
approved.

No second exploit attempt or flash was performed. The drain-order exploit
candidate remains separate from the supported exploit artifact. After verifying
the local artifacts against the repo's exact-build records, the target manifest
was changed back to the primary exact-target G990B `ksud` artifact
(SHA-256 `bafc40f0166418ec7564578d9f181083b33db6ae9815095a3cf67eba7ba551e9`).
This affects a future payload download only; it does not replace or unload the
experimental module already present in the current boot. A fresh controlled
device run is still needed to confirm the baseline pair on this phone and should
not be started without explicit approval.

### Follow-up: approved reboot and retained app cache (2026-11-23)

After the user authorized a reboot, the phone completed boot on the same
Android 16 fingerprint and `5.4.289-qgki-32192773-abG990BXXSLIZH2` kernel.
`/proc/modules` no longer lists `kernelsu`; `/dev/ksu` and `/proc/ksu` are
absent, and ADB is the ordinary `uid=2000(shell)` context. No exploit or new
KernelSU load was run after this reboot.

RMG's app-private payload cache still contains the previous
`ksud-s25u-kdp` bytes, SHA-256
`1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77`, even
though the repository manifest now points to the baseline daemon. A future
attempt must refresh the RMG source/catalog and re-fetch this service payload;
verify the cached daemon digest is the baseline
`bafc40f0166418ec7564578d9f181083b33db6ae9815095a3cf67eba7ba551e9` before
launching it. The remote manifest change alone did not replace the app's cached
payload.

### Follow-up: single baseline-service attempt (2026-11-23)

After the user authorized one controlled run, RMG's source check reported the
branch at `fa19259be4fbf5bf3b112049bc00b6c891ce3cba` and matched the phone to
`r9q-G990BXXSLIZH2`. The run used the already-imported drain-order exploit,
whose on-device SHA-256 remained
`4d97a75d1201ed085c60a9fe78aa33b99837532ebe6a383b94d4c87e4850af73`. RMG
downloaded and verified the KernelSU daemon before starting the exploit; the
updated app cache SHA-256 was the documented baseline
`bafc40f0166418ec7564578d9f181083b33db6ae9815095a3cf67eba7ba551e9`.

The supervisor recorded exactly one attempt (`attempts=1`,
`exploit attempt=1/1`). KASLR discovery and readiness COW succeeded, but all
three pipe-physrw rounds failed to identify the candidate order-3 page as the
selected kmalloc-1k slab (`cache gate=0`); the pipe scan found no candidate
buffer. The final payload summary was `done=0 root=0`, `read_ok=0`, and
`write_ok=0`. RMG reported failure at the exploit stage with exit code 255. It
did not load KernelSU or obtain root.

The exploit's stability keeper reported that it was retaining a dirty fops page
and that a reboot was required. The user had authorized rebooting, so the phone
was rebooted once after the failed attempt. It returned to the same expected
Android 16 fingerprint and 5.4.289 kernel; `/proc/modules` no longer lists
`kernelsu`, `/dev/ksu` and `/proc/ksu` are absent, and ADB is `uid=2000(shell)`.
No second exploit attempt was made.

Comparison with the previous successful drain-order run (same exploit SHA-256)
shows a nondeterministic allocator result rather than a KernelSU-daemon result.
Both runs captured the order-3 oracle at probe 0. The successful run's first
physrw round found a pipe buffer (`found=1`) and completed read/write; this run
found no pipe buffer in any of its three rounds and reported
`matched=0 page_index=-1 cache_slot=-1 gate=0` each time. KASLR discovery and
readiness COW still succeeded. The baseline `ksud` was verified on disk, but
the exploit failed before loading it, so this attempt says nothing about
whether the baseline service restores `/dev/ksu` control. The next work should
focus offline on why the target order-3 pages are not reclaimed into the
selected kmalloc-1k cache. Do not infer a KernelSU ABI regression from this
run.

### Offline allocator-source review (2026-11-23)

The combined Samsung source tree at
`/home/mick/src/sm-g990b-lizh2-osrc` contains the matching `fs/pipe.c`,
`include/linux/mm_types.h`, `mm/slub.c`, and `mm/memcontrol.c`. It confirms the
target's `STRUCT_SLAB_CACHE_OFF=0x18`: `struct page` places `slab_cache` at that
offset. The target's `KMALLOC_PIPE_INDEX=10` is also consistent with the
allocator input: `PIPE_DEF_BUFFERS` is 16, `sizeof(struct pipe_buffer)` is 40
bytes on this 64-bit build, and `alloc_pipe_info()` allocates the 640-byte
array with `kcalloc(..., GFP_KERNEL_ACCOUNT)`, which maps to the kmalloc-1k
size class.

There is a limitation in interpreting the cache diagnostic. The recovered
config enables both `CONFIG_MEMCG_KMEM` and SLUB. In this kernel,
`GFP_KERNEL_ACCOUNT` passes through `slab_pre_alloc_hook()`, which can switch a
base kmalloc cache to a dynamically created per-memcg cache via
`memcg_kmem_get_cache()`. Those clones are not entries in the static
`kmalloc_caches` table. Therefore comparing `page->slab_cache` only with the
static normal/reclaim cache pointers can label a valid accounted child cache
as an unrecognized cache. This is a weakness in the diagnostic's wording and
classification; it does not establish that this happened in the failed run.

For the failed run specifically, the raw `page->slab_cache` value at offset
`0x18` was zero on all eight 4 KiB subpages of each candidate order-3 block.
The separate pipe-buffer scan also returned `found=0` in all three rounds.
`pipe_reclaim_cache_gate()` is called only after that scan fails, to add
diagnostic detail; it does not reject a pipe buffer that the scan found. The
direct failure was therefore that none of the reclaim pipe arrays landed in
the target block during those rounds. A dynamic child-cache pointer mismatch
does not explain these zero-valued samples, though it could confuse future
nonzero cache-owner reports. Retain the raw pointer and distinguish “no slab
owner” from “slab owner not in the base cache table” in future analysis.

This narrows offline work to the nondeterministic allocator/reclaim path. The
cache-table alias and canonical snapshots agreed (`match=1`), the cache-class
index and `struct page` offset match the source, and the exploit's oracle and
KASLR probes succeeded. The earlier run using the identical exploit file found
a pipe buffer on its first physrw round; the latest run did not find one in
three rounds. Do not change the cache index or struct-page offset based on this
failure. A useful next experiment would be a diagnostic-only change that
records the actual cache-owner pointer/class for accounted pipe allocations
and the point at which the released order-3 pages are reused, followed by a
separately approved phone run.

### Follow-up: page-identity success and KernelSU control path (2026-11-23)

The one-attempt page-identity payload completed successfully under record
`21a453d1-a9f1-43f1-8524-d57844bda449`. The history records `done=1 root=1`,
KASLR and physical read/write success, followed by a `kernelsu` module-list
entry. The record also has `usedShizuku=true`, confirming this successful
exploit run used Shizuku; Shizuku transport was not the failing stage. The RMG
screen reported “KernelSU active,” but the helper printed
`late-load: KernelSU driver fd unavailable`; the control readings explicitly
said the native probe saw a module, Shizuku `su` did not work, and the helper
printed no control report. The native probe checks only
`/sys/module/kernelsu` or `/proc/modules`, so this run proves module presence,
not a working `/dev/ksu`/`su` channel.

The run history says the service was staged from the app-private path ending in
`/ksud-s25u-kdp`. A read-only check of that exact cached file after the run
found 4,844,920 bytes and SHA-256
`bafc40f0166418ec7564578d9f181083b33db6ae9815095a3cf67eba7ba551e9`, matching
the G990B profile's documented baseline daemon, not the 4,849,960-byte
proc-fallback candidate (`1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77`).
This rules out the earlier stale-candidate cache as the service used by this
successful run. The baseline module source registers the legacy misc device
`/dev/ksu` when `CONFIG_KSU_LEGACY_SELINUX` is enabled and logs either
`legacy /dev/ksu control device registered` or its registration error. Static
strings in the baseline module contain both messages. The proc-fallback
candidate adds `/proc/ksu` only after `misc_register()` fails; that candidate
was not the cached service for this run.

The remaining live question is why the baseline module's driver FD could not be
opened on the run's boot: module registration failure, device-node creation or
visibility, or an access denial remain possibilities. The app-side log does
not include the kernel's `misc_register()` result. Capturing the kernel log
while the next controlled load is still on the same boot would distinguish
these cases; no further exploit attempt was made here.

After this investigation, the user authorized a full `adb reboot`. They
clarified that this LKM root method survives a userspace soft reboot but not a
full reboot, which starts a new kernel. The absent `kernelsu` module and device
nodes after that full reboot are expected; they do not indicate that the
same-boot load failed. RMG's separate boot-time reroot setting and outcome were
not verified. At that checkpoint RMG's saved local payload was the one-off
`rmg-page-identity-diagnostic.so`; subsequent payload changes are recorded in
the later follow-up entries below.

### Follow-up: pipe reclaim/finder source cross-check (2026-11-23)

Review of the current physrw-only source against the Samsung `vanilla` branch's
`fs/pipe.c` found no sizing mismatch. The target requests 16 pages of pipe
capacity, giving 16 `pipe_buffer` slots; its 64-bit buffer layout is 40 bytes,
so the resized ring array is 640 bytes. Samsung's `pipe_set_size()` rounds the
requested capacity to pages, allocates the new ring with `kcalloc(...,
GFP_KERNEL_ACCOUNT)`, then frees the old ring. This is the expected accounted
kmalloc-1k allocation. The target geometry also matches the live base-cache
observation: 32 objects per order-3 slab, six drain slabs (192 pipes), and 24
reclaim slabs (768 pipes). See the [Samsung `fs/pipe.c` implementation](https://github.com/Ryujin9610/android_kernel_samsung_sm8350/blob/vanilla/fs/pipe.c#L994-L1075).

`find_pipe_buffer()` first requires the first word of a candidate structure to
be a pointer in the target VMEMMAP range; only then does it inspect the ops,
offset, flags, private field, and length. The last physrw-only checkpoint
again reached `oracle-hit` and then `pipe-physrw-only-done` with `done=0`.
Earlier full output for this same diagnostic reported zero VMEMMAP, ops, and
length candidates, with the oracle marker still at the start of the captured
page. Therefore the current failure is upstream of the struct-layout and ops
checks: none of the reclaim pipe arrays was observed in the captured order-3
block. The successful parent/child handoff also makes a lost pipe-array pointer
less likely: the ring allocations are on inherited pipe objects and the parent
scans that same candidate base.

The broad `pipe_reclaim_snapshot()` schedule samples only selected allocation
counts, not each 32-object cache-slab batch, and the final finder scan occurs
after all pipe rings have been expanded. It cannot yet distinguish a block
that stayed free from one split or assigned to another cache before the final
scan. The next diagnostic should remain offline until designed: record the
candidate pages' raw compound-head, `slab_cache`, and `page_type` fields
immediately after the marked skb is freed and after each 32-ring allocation
batch; preserve raw pointers so a dynamic memcg cache is not misclassified.
Then inspect actual `pipe_buffer` contents after the parent writes one marker
to each reclaim pipe. No cache gate should be relaxed based on the current
evidence, and no further device attempt is justified by this source review
alone.

For the latest 19:50 run, RMG selected the imported
`rmg-pipe-physrw-only.so` payload. It intentionally stops before root loading.
Do not leave it selected for a normal install attempt; choose the intended
published or separately validated payload before any future run.

### Follow-up: exact G990B service and runtime root (2026-12-04)

Candidate Q passed the gated reversible physical-RW proof and obtained
temporary uid 0. Its RMG history records the exact target service SHA-256
`bafc40f0166418ec7564578d9f181083b33db6ae9815095a3cf67eba7ba551e9`, which
matches `kernelsu/ksud-r9q-G990BXXSLIZH2-kdp`, not the S25U artifact. The
matching standalone module is
`android16-5.4_kernelsu-r9q-G990BXXSLIZH2-kdp.ko`, SHA-256
`927753d65ff813087ee84271c56f1e2b720a276cadebcb435c737b0767194823`.

Despite using the correct target service, the loader reported
`KernelSU driver fd unavailable`. RMG saw a `kernelsu` module-list entry but
did not establish a working control channel. After a full reboot, the phone
returned on the same firmware and kernel with SELinux enforcing and no
`/dev/ksu`, `/proc/ksu`, misc sysfs entry, or loaded `kernelsu` module. The
post-reboot absence is expected for a temporary module and is separate from
the same-boot registration failure.

The target KernelSU patch registers the legacy misc device inside
`ksu_supercalls_init()`. That function is `void`; it logs `misc_register()`'s
result but does not propagate failure, and `kernelsu_init()` continues. This
allows module-load evidence to exist without a control device, but does not
explain why registration was absent on the phone. The normal ADB shell cannot
read the live kernel ring buffer (`dmesg: klogctl: Permission denied`).
Candidate [`physrw-root-kmsg-diagnostic-20261204r`](../build/physrw-root-kmsg-diagnostic-20261204r/)
adds a read-only `/dev/kmsg` cursor to the temporary root helper immediately
before `ksud` runs and prints only new KernelSU-related records after it
returns. This should distinguish a registration error from an init path that
never reached registration without changing the KernelSU module itself.

### Follow-up: Candidate R readiness failure and reboot (2026-12-04)

Candidate R was imported and run once through RMG Next (package
`dev.rushiranpise.rmgnext`) on the exact G990B LIZH2 profile. History
`54355e0e-72c4-4335-93e5-0a02ff855520` records the local payload hash and
Shizuku transport. The payload reached KASLR and started the readiness COW
route. Its durable checkpoint records `readiness-monitor-ready` with error 0,
then `readiness-thread-setup-failed` with error 19 (`ENODEV`) and monitor exit.

Given Candidate R's compile flags and the assignments between these
checkpoints in `port/fops.c`, the failure was initially attributed to
`pthread_create()` for the mmap-locker thread. That source-based inference was
superseded by Candidate S, which directly recorded a successful return from
that call.

The phone rebooted during the attempt. The app log contains a post-boot event
at 11:03:19; the in-flight history's boot token differs from the current boot
ID, and `ro.boot.bootreason` reports `kernel_panic,null`. The association with
the exploit is strong by timing, but available evidence cannot identify the
faulting kernel path. After reboot, Android 16 and kernel 5.4.289 were
unchanged, SELinux was enforcing, and the KSU device/sysfs/module nodes were
absent. No partition write occurred. RMG Next was later reopened and finalized
the incomplete history as failed; the regular RMG package was not used.

### Follow-up: Candidate S captures the locker affinity failure (2026-12-04)

Candidate S (`physrw-root-kmsg-diagnostic-20261204s`) was run once through
RMG Next over Shizuku. The local payload SHA-256 is
`07f1ec7860f7ded3f87c3f56fce71d35a6a36f0652f9b4f2c712cb6d53dd0e1e`; the
history run ID is `b47833d1-687a-4fcf-b1a3-09e6de9e188e`. The durable trace
records dynamic roles waiter 0, helper 5, consumer 6, allowed mask `0x6f`,
and a passing placement preflight.

The readiness monitor became ready. The new checkpoint then recorded
`readiness-mmap-locker-create-return a=1 b=0`, so `pthread_create()` succeeded.
Immediately afterward `readiness-thread-setup-failed a=1 b=19` was recorded.
With `RMG_PI_DYNAMIC_ROLE_PLACEMENT=1`, `RMG_DIAG_STRICT_ROLE_PLACEMENT` is
active; in `port/fops.c` the parent copies `cow_ctx.affinity_errno` into
`thread_err` after the locker thread reports its affinity result. The source
therefore localizes `ENODEV` to helper placement/verification, rather than
thread creation. The trace does not include the child's target CPU, live
mask, individual affinity syscall results, or effective CPU, so the exact
failed check remains unresolved.

Every added cleanup checkpoint passed: the monitor and locker joined, both
mappings were unmapped, and the COW fd closed. No locker-ready, mprotect,
pselect, CFI, physical-RW, temporary-root, or `/dev/kmsg` helper stage was
reached. RMG history finalized the attempt as Failed. The phone rebooted with
boot reason `kernel_panic,null`; boot ID changed from
`a76cc2c5-8fe1-462c-8dc2-d251f1d4d040` to
`b753d3fd-632a-4b38-bc1a-75e716e601f4`. The same Android 16 firmware and
kernel returned, SELinux remained Enforcing, and the KSU device/sysfs/module
nodes were absent. ADB could not read `/sys/fs/pstore`, leaving the panic's
faulting path unknown. No partition write or KSU module installation
occurred. See the [Candidate S run summary](../build/physrw-root-kmsg-diagnostic-20261204s/run-20261204s/run-summary.md).

Before another attempt, add durable checkpoints inside
`readiness_mmap_lock_thread()` around its live-mask selection, affinity set,
and verification, and in the parent after it consumes the result. Log the
target CPU, inherited/restored/effective masks, syscall return/errno pairs,
current CPU, and final verification bit without changing the route. Do not
retry R or S unchanged. The `/dev/kmsg` helper remains untested because neither
run reached temporary root.

Candidate T implements those three checkpoints behind the existing
readiness setup-trace flag. It compiles to a 187,088-byte AArch64 app payload,
SHA-256 `0c148c0a5b4b3ad6253cea929b771753149d8e307de7cc36be0002a2d827b52e`.

### Follow-up: Candidate T reaches the pipe cache gate (2026-12-04)

Candidate T was run once through RMG Next over Shizuku. Its affinity trace
records a successful mmap-locker placement on CPU 6 (requested and effective
mask `0x40`, current CPU 6, verified, errno 0), followed by successful
readiness and pselect checkpoints. This attempt therefore did not reproduce
Candidate S's `ENODEV` and progressed into the CFI/pipe path. That observation
does not prove the instrumentation itself fixed affinity behavior.

The controlled-mm scan completed 20 passes, the global slab count changed
from 54 to 53, and the order-3 oracle was captured. After 768 reclaim pipes,
the identity gate reported no expected pipe-cache page (`cache_match=0`,
`page_index=-1`); the child handed back a null page base. The payload's
`pr_error()` macro exits with status -1 on this path, explaining why no later
parent drain-close checkpoint was written. RMG Next reported generic code
255 at “Running kernel exploit,” but the payload log shows it launched and
reached this gate; this was not a Shizuku launch failure. The run did not
reach physical read/write proof, temporary root, or KernelSU.

The boot ID remained `b753d3fd-632a-4b38-bc1a-75e716e601f4` before and after;
the `kernel_panic,null` boot reason reflects the prior boot and did not change
during this run. Firmware and kernel stayed on Android 16 / 5.4.289, the ADB
shell remained UID 2000, and all four KSU device/sysfs/module paths were
absent. No partition was written. See the [Candidate T run summary and raw
evidence](../build/physrw-root-kmsg-diagnostic-20261204t/run-20261204t/run-summary.md).

### 2026-12-04 Candidate U: cache identity and reversible physical-RW proof pass

Candidate U used a single bounded pipe-cache cycle of up to 768 pipe objects, with checks every 192 objects, then stopped after a reversible physical-RW proof. RMG Next ran the exact local payload over Shizuku. The app displayed generic code 255 at “Running kernel exploit,” but the durable trace shows the payload ran through the route: it selected a controlled mm after 21 groups, captured the order-3 oracle, observed the mm-slab count fall from 54 to 53, and found the expected pipe-cache page at allocation 768 (page index 0). Parent drain-close completed for all 192 pre-created pipes.

The physical-RW proof passed its preimage check and restored and verified the original bytes (physrw-proof-restored a=1 b=1). The following cfi-stage-fail a=38 b=0 is the diagnostic’s intentional stop, not a failed proof: source in port/fops.c sets step 38 and jumps to cleanup in the RMG_DIAG_PIPE_PHYSRW_ONLY branch, before install_android_root() can run. This result therefore proves neither temporary Android root nor KernelSU registration. The app’s code-255 text is the generic payload wrapper and does not indicate that Shizuku refused to launch the payload.

The boot ID and uptime continued without a reboot; Android 16, the LIZH2 fingerprint, and kernel 5.4.289 were unchanged. ADB remained shell UID 2000, SELinux was Enforcing, and the four KSU device/sysfs/module paths were absent. The prior kernel_panic,null boot reason did not change during U. There was no partition write or module installation. See the [Candidate U run summary and raw evidence](../build/physrw-pipe-cache-recheck-proof-20261204u/run-20261204u/run-summary.md).

This is one successful allocator identity and reversible proof observation; it does not establish a reliable cache-reclaim rate. Repeat the same proof-only candidate before advancing to root continuation.

### Candidate U repeat: post-CFI candidate selection failed at the scan bound

The cooldown retry reused Candidate U with the exact staged payload hash. RMG Next logged 13:11:45.452–13:22:05.890 CET (about 620.4 seconds). The pre-route controlled-mm scan selected a candidate after 16 groups. Readiness signaled successfully and the CFI configfs write and read each returned 35 bytes with errno 0.

The separate post-CFI scan ran all 192 passes and filled the 32 tracked-group table without selecting a complete mm_struct slab: the final checkpoint was mmcollect-scan-end a=32 b=0, followed by mmcollect-child-failed. The source defines the scan and group bounds as 192 and 32, and records the second checkpoint value as whether selection succeeded. No pipe reclaim or cache recheck began, so this run gives no second observation of the cache gate or physical-RW proof. RMG Next's code 255 remains its generic wrapper message; the payload clearly launched and reached the scan.

The first U run passed the collector, cache identity, and reversible physical-RW proof; the repeat failed at the earlier candidate-selection gate. The current trace does not record each group's unique occupied slots, so the exact reason for the miss remains unknown. Preserve the existing bounds and add a compact address-free occupancy summary before considering any change to the collector or root continuation. The phone stayed on boot ID b753d3fd-632a-4b38-bc1a-75e716e601f4, with the same firmware/kernel, enforcing SELinux, and no KSU nodes. No partition or module was written. See the [repeat run summary and raw evidence](../build/physrw-pipe-cache-recheck-proof-20261204u/run-20261204u-repeat/run-summary.md).

### Windows host freeze and driver-power bugcheck review (2026-12-04)

The host System log contains two `DRIVER_POWER_STATE_FAILURE` bugchecks (`0x9F`, parameter 1 `0x3`): the first followed an unexpected shutdown recorded for 2026-12-03 10:50:12, with the bugcheck event at 12:39:51; the second followed an unexpected shutdown recorded for 2026-12-04 18:14:55, with the bugcheck event at 19:38:48. Microsoft defines parameter 1 `0x3` as a device object blocking a power IRP for too long. Both events saved minidumps under `C:\Windows\Minidump`.

The current NVIDIA GeForce RTX 5050 Laptop GPU driver reports version `32.0.16.2147`. Windows SetupAPI records the `oem46.inf` install finishing successfully at 2026-12-04 20:32:12, after the second bugcheck. NVIDIA's official 621.47 release notes include a fix for some notebooks whose display panel fails to wake from sleep in NVIDIA GPU-only mode ([release notes](https://www.nvidia.com/en-us/geforce/drivers/details/288951/)). This matches the user's recollection, but the Dec 4 crash predates that installation, so it does not show whether 621.47 helps. The laptop has both an NVIDIA RTX 5050 and AMD Radeon 780M; the active GPU-only mode at the time of either crash is unknown.

No `nvlddmkm`, Display, or WHEA warning/error was found in the queried System-log windows before either restart. The WUDFRd/USB warnings were logged after reboot and do not identify the prior crash's cause. The earlier 376.523-second phone diagnostic ended without a host freeze, but its exact timing relative to the Dec 4 driver install is not established, so it is not a post-update stability result.

The Microsoft console debugger (`cdb.exe`) is installed, but opening the Dec 4 minidump returned Win32 error 5, `Access is denied`. No dump ACL was changed. The driver/device stack therefore remains unattributed; elevated access to the dump or a user-provided readable copy is needed to run `!analyze -v` and inspect the blocked IRP. No later `0x9F` event appeared in the System-log results retrieved after the 20:32 driver install, which is not yet enough uptime to assess the update.

### 2026-12-04 Candidate V: post-CFI occupancy remains incomplete

Candidate V added an address-free occupancy summary to the Candidate U proof-only payload without changing the collector bounds. RMG Next ran the local artifact over Shizuku on the exact SM-G990B LIZH2 / kernel 5.4.289 profile; the staged payload SHA-256 was 3b46e870fcda857f7916df1823cc6510d04d1c49205ece3e18c7eea243c5191d.

The initial controlled-mm scan selected a complete 34-slot group on its first group. The readiness signal passed, and the CFI configfs write and read both returned 35 bytes with errno 0. The subsequent post-CFI scan reached all 192 passes with 32 tracked groups but did not select a complete group. The summary contained 149 occupied group slots summed across the 32 groups, a maximum group occupancy of 33, zero opaque entries, and bins 0, 25, 4, 1, 2, 0 across 0, 1–7, 8–15, 16–23, 24–33, and 34 slots. No group was full. The pipe-page child returned 0 of 8 expected entries, ending with mmcollect-scan-end a=32 b=0 and mmcollect-child-failed.

This localizes the failure to the post-CFI controlled-mm collection, after readiness and CFI checks but before pipe-cache rechecks and physical-RW proof. RMG Next's code 255 is its generic wrapper message; its log confirms Shizuku permission and imported-local payload execution. The run did not obtain temporary Android root or load KernelSU. It lasted 442.723 seconds from the payload run-start checkpoint.

The phone remained on boot ID b753d3fd-632a-4b38-bc1a-75e716e601f4, Android 16 / firmware LIZH2 / kernel 5.4.289, with SELinux Enforcing and ADB shell UID 2000. All four KSU paths were absent. No partition or module was written. See the [Candidate V run summary and raw evidence](../build/physrw-pipe-scan-occupancy-proof-20261204v/run-20261204v/run-summary.md).

Candidate V confirms that the post-CFI scan can have 32 tracked groups but no 34-slot group, even when the initial scan succeeds immediately. Keep the bounds unchanged. If another diagnostic is warranted, log address-free slot counts by anonymized group index to identify the near-complete groups; do not relax the complete-group gate based on this aggregate histogram.

### Candidate W first launch: RMG Next stopped before payload staging (2026-12-04)

Candidate W is the 194,504-byte AArch64 artifact with SHA-256 `40c88b3b9d83714c3296dac29de25593402d1901a0d4b7349248a71dee9457bd`. It adds a bounded, ordered `group_index:slot_count` summary after the controlled-mm scan. It logs no kernel addresses, keeps the 192-pass / 32-group collector bounds, and retains the reversible physical-RW proof-only stop. The build manifest records source HEAD `57ce4a8196a9ed6c66383ec1f03f8f0b5ae0a5c7` and target-source diff SHA-256 `f67c42dbb365fa045dd048e1a6457feba9832bd9a8639a271a52f135e5b4fa17`.

RMG Next 0.13+local.af081c2 (29058716), package `dev.rushiranpise.rmgnext`, had W imported and selected as the local payload. The ready screen was confirmed before the launch. Its history then records a failed Shizuku run starting at 14:55:27 and completing at 14:58:54 CET. The only persisted progress line is `[*] Checking GitHub support list`; there is no support-profile, payload-origin, payload-hash, or exploit-start line. The selected-local-payload setting still showed W after the restart, while the actual handoff path `/data/local/tmp/rmgnext-shizuku-payload` still held Candidate V's hash `3b46e870fcda857f7916df1823cc6510d04d1c49205ece3e18c7eea243c5191d`. These observations establish that W was not staged at the payload handoff and produced no diagnostic trace.

Source review of the matching local RMG Next checkout explains the distinction. The install flow writes the “Checking GitHub support list” phase immediately before resolving the selected target profile. With payload mode set to Online, target resolution reads the configured catalog before `PayloadRepository.download()` runs. The local import is applied only during that later download step, replacing the profile's exploit file; the app still obtains the profile's KernelSU daemon from the source. Thus importing W does not bypass the support-catalog lookup. After reboot, Settings showed payload mode Online, local payload W, and no saved offline profile. Switching to offline mode alone would therefore not supply the missing cached target profile/daemon.

The phone rebooted in the launch window. The boot ID changed from `b753d3fd-632a-4b38-bc1a-75e716e601f4` to `20c20372-cac1-4722-8577-f23e0c92b2f6`. On the new boot, `sys.boot.reason` and `ro.boot.bootreason` both returned `reboot,rescuehardy_by_coldcharger`; firmware, kernel, API level, and fingerprint were unchanged. This property value alone does not identify a faulting path. The available framework log begins with the new boot, the previous-boot kernel `logcat -L` query returned no content, `dumpsys bootstat` reported no such service, and the ADB shell was denied access to `/sys/fs/pstore` and `/proc/last_kmsg`. The cause of the reboot is therefore unknown. There is no evidence that Candidate W's exploit code ran, much less caused it.

Post-boot checks found ADB shell UID 2000, SELinux Enforcing, no `/dev/ksu`, `/proc/ksu`, `/sys/class/misc/ksu`, or `/sys/module/kernelsu`. No partition write, root installation, or module installation occurred. See the [Candidate W launch-incident summary and evidence](../build/physrw-pipe-group-occupancy-proof-20261204w/run-20261204w/run-summary.md).

The history places the interruption at support-catalog resolution, but does not establish whether the GitHub request failed or was still pending when the phone rebooted. A later preflight confirmed that the configured source Atom and target manifest returned HTTP 200, and the matching target profile/daemon were available. The next launch therefore verified W's handoff hash before executing it.

### Candidate W follow-up execution: both collectors pass; pipe-cache gate misses

The follow-up RMG Next run used the exact local Candidate W payload and the SM-G990B LIZH2 / kernel 5.4.289 profile. Its durable checkpoint trace records run-start at uptime 1389.806 and the final pipe-cache gate miss at 1700.013, for 310.207 seconds total. The boot ID stayed `20c20372-cac1-4722-8577-f23e0c92b2f6`; there was no reboot during the run.

The initial controlled-mm scan selected group 1 with all 34 slots after tracking two groups (`0:13,1:34`). The separate post-CFI scan selected group 19 with all 34 slots after 20 groups; its ordered counts were `0:11,1:1,2:1,3:1,4:1,5:1,6:1,7:1,8:1,9:1,10:1,11:1,12:1,13:30,14:1,15:1,16:1,17:22,18:1,19:34`. The readiness signal passed, both CFI configfs operations returned 35 bytes with errno 0, the order-3 oracle was captured, and the mm-slab gate changed from 54 to 53. This resolves the prior scan-completion uncertainty for this run: neither controlled-mm scan failed.

The cache identity gate missed at 192, 384, 576, and 768 pipe allocations in each of two bounded cycles. The final durable stages were two cycles of `pipe-cache-recheck-miss`, then `pipe-cache-gate-miss`; no `pipe-cache-recheck-match` occurred. The child therefore stopped before the reversible physical-RW proof. No Android root or KernelSU continuation ran. RMG Next's code 255 at “Running kernel exploit” is its generic wrapper result, not a Shizuku launch failure.

Candidate W's `pipe_reclaim_snapshot()` emitted per-page metadata through `pr_info`, but no matching records were retained in Android logcat for this run. The durable checkpoint file contains the scan and gate outcomes but no per-page cache ownership changes. It consequently cannot tell whether the candidate order-3 pages stayed free, were split/merged, or were assigned to a different cache. Candidate X adds one bounded durable checkpoint for the eight pages after skb release and each 32-pipe allocation batch. It records the compound-head relation within the candidate block, an in-run anonymized cache identity, an expected-cache match bit, page type, and read-success flags; no kernel pointers are stored by this new checkpoint. The strict cache gate, pipe bound, and proof-only stop are unchanged. See the [Candidate W run summary and evidence](../build/physrw-pipe-group-occupancy-proof-20261204w/run-20261204w/run-summary.md), including the [final RMG Next screen](../build/physrw-pipe-group-occupancy-proof-20261204w/run-20261204w/phone-final-W-run2.png).

### Candidate X: ownership transition and reversible proof verified

Candidate X's first execution failed before page metadata at the readiness/fops-readback gate (route statuses 43, 43, then step 41). Its second execution selected a complete controlled-mm group in both scans, reached the pipe cache gate, and passed the reversible physical-RW proof. The cache checks missed at 192 and 384 pipes, then matched at 576 and 768. Page snapshots place the ownership change between the 512- and 544-pipe batches: at 512, all eight candidate-page reads succeeded but none matched the expected cache; at 544, all eight shared one anonymized cache ID and matched the expected cache. The preimage restoration was verified, and the payload stopped at its configured proof-only step before root or KernelSU.

Reviewing the trace exposed a metadata-only bug: Candidate X compared the `struct page` compound-head pointer against a direct-map address, making its head-relation field invalid (`h=x`). Candidate Y converts the direct-map block base into the page-metadata address domain before calculating the relation. See the [Candidate X run summary and evidence](../build/physrw-pipe-page-meta-proof-20261204x/run-20261204x/run-summary.md).

### Candidate Y: route-2 page-refresh scan reached its bound

Candidate Y was built with the corrected address-domain conversion and imported into RMG Next. The run started on the same boot, verified the Y payload at the Shizuku handoff, and reached the payload checkpoint trace. Its initial scan selected a 34-object group after four groups; readiness attempt 1 signaled false. The second route's page refresh then completed 192 collection passes across 32 groups but selected no complete group. Two groups had 25 and 30 slots, with all remaining groups smaller. Page refresh returned status 34, so the trace ended before pipe-page snapshots, cache checks, or physical-RW proof. This is allocator/collector variability and does not validate or falsify the corrected head-index metadata. The 192-pass and 32-group bounds remain unchanged. See the [Candidate Y run summary and raw evidence](../build/physrw-pipe-page-meta-proof-20261204y/run-20261204y/run-summary.md).

### Candidate Y repeat 2: fops readback returned zero bytes

The second Y execution selected complete controlled-mm groups in both its initial scan and route-2 page refresh. Readiness attempt 1 again signaled false (status 43). After the refresh scan selected group 22, the fops readback returned 0 bytes with errno 0, the fops gate failed at step 40, and the readiness route ended without pipe reclaim. Candidate X's successful run returned 8 bytes, passed the fops-slot readback with mismatch mask 0, and passed the CFI-only gate. The `configfs_read_once()` helper returns `-1` for setup errors and otherwise forwards `read()`'s count. The downloaded Samsung source package identifies kernel 5.4.289, though its generic README does not map the snapshot to SLIZH2; its `configfs_read_file()` calls `simple_read_from_buffer()` with the file position and `buffer->count`. The Y result is therefore an EOF result, but it does not identify whether the expected callback ran or whether offset/count state caused EOF. Candidate Y's corrected head-index field was not reached. See the [Candidate Y repeat-2 summary and evidence](../build/physrw-pipe-page-meta-proof-20261204y/run-20261204y-repeat2/run-summary.md).

### Candidate Z: fops readback passed; pipe drain stopped (2026-12-04)

Candidate Z used the imported-local 195,600-byte proof-only payload, SHA-256 `72dcfaf117bbb1652a298d138b48286c5cf824cec67bf16439ed6c120beffada`, on the exact SM-G990B LIZH2 / kernel 5.4.289 profile. Its temporary `ASHMEM_SET_SIZE` ioctl returned 0, and the fops read returned eight bytes with errno 0; the observed value matched the expected fake fops pointer. Both controlled-mm scans selected complete groups, the CFI write/read each returned 35 bytes, and the order-3 probe completed.

The last durable checkpoint was `pipe-drain-precreate-start` for 192 pipes. RMG Next then reported that the kernel blocked the exploit because there was not enough memory and requested a reboot. There is no drain-precreate completion, mm release, cache reclaim, or physical-RW proof checkpoint. The phone did not reboot during this attempt.

This localizes the interruption to the 192-pipe precreate window but does not identify a syscall or errno. Source shows the loop grows each pipe using `F_SETPIPE_SZ`, whose `SYSCHK` failure path exits immediately. A resize/allocation failure is plausible, but remains unconfirmed because the trace lacked per-pipe results. Post-run global `MemAvailable` was about 1.76 GB and memory-pressure averages were zero; these do not rule out a pipe-user quota or transient allocation failure. Candidate X completed the same 192-pipe stage, so the behavior is intermittent. See the [Candidate Z run summary and evidence](../build/physrw-pipe-page-meta-proof-20261204z/run-20261204z/run-summary.md).

### Candidate Z1: fops readback returned EBADF before pipe tracing

Candidate Z1 adds durable `F_SETPIPE_SZ` results every 16 completed drain-pipe resizes and an immediate failure-index/errno record. Its one Shizuku run verified the imported-local artifact hash `7b901f397cd6c75a550fa155e9531511560d0c433e964053a1febe167dd4b91f`, passed both controlled-mm scans (four groups initially, 20 in refresh), and then stopped at fops readback. The temporary ashmem size ioctl succeeded, but `read()` returned `-1` with errno 9 (`EBADF`); the readback buffer remained zero and was not a valid fops value. Readiness status was 40/9. The trace ended before CFI write/read or the pipe-drain stage, so the new resize instrumentation was not exercised.

`configfs_read_once()` opens a fresh ashmem descriptor, sets its size to eight bytes, then performs a plain `read()`. The source comment predicts `EBADF` if the original ashmem `read_iter` is still active and no backing file exists, while the intended configfs callback should return eight bytes. Z1's result is consistent with the original ashmem read path remaining active on this attempt; this is an inference, not a direct fops-pointer observation. Candidate Z, with the same size probe, returned eight bytes and matched the expected fops value, demonstrating run-to-run variability at this gate. RMG Next's code 255 is its generic wrapper; the durable trace gives the specific fops failure. The boot ID did not change, the four KSU paths were absent, and no root/module/partition step occurred. See the [Candidate Z1 run summary and evidence](../build/physrw-pipe-page-meta-proof-20261204z1/run-20261204z1/run-summary.md).

Do not rerun Z1 unchanged: it cannot reach the pipe-resize trace until fops readback passes. The next useful comparison is the readiness/COW route and timing immediately before Candidate Z's eight-byte result versus Z1's `EBADF`, so a later run can target that earlier gate instead of repeating an uninformative pipe-stage attempt.

### 2026-12-05: Candidate B flush-callback mapping and Candidate C readback

The panic offset is now mapped against the matching local vmlinux at /home/mick/build/r9q-kernel-symbolize-20261129/out/vmlinux. Its SHA-256 is 3a6bca79b7ddb6176196ac960bd895f7ffd8364e1a5123ff95567644f9813a2e and its Build ID is 0f602ea2be34f024. The embedded kernel version is 5.4.289-qgki, built Tue Aug 25 15:47:32 KST 2026, matching the phone's kernel build timestamp.

In filp_close, the instruction at +0x28 loads x21 from [x8,#120]. That is the file_operations.flush pointer at offset 0x78. The CFI slowpath call is at +0xb4 and returns to +0xb8; the checked indirect call through x21 is at +0x48. Candidate B's panic at filp_close+0xb8 therefore occurred in the CFI slowpath for f_op->flush, before the callback branch executed. The [Candidate C investigation note](SM-G990B-G990BXXSLIZH2-Candidate-C-20261205.md) records the exact mapping and image identity.

Candidate C explicitly set the fake-table flush slot to zero and read it back after a positive readiness route. The ashmem fops pointer matched the expected fake table, the flush slot returned zero, and all checked slots passed with mismatch_mask=00000000. Candidate C deliberately stopped at step 42 before the CFI write, post-CFI scan, pipe preparation, physical read/write, or root continuation. Its result shows the just-installed table did not contain 0x53 in flush at that checkpoint; it cannot identify whether Candidate B later overwrote that slot or whether a different file_operations object supplied the target. The origin of 0x5353535353535353 remains unresolved, and Candidate B must not be rerun unchanged.

Candidate C's route left the backing keeper retaining pages until reboot. The phone was rebooted over ADB; its boot ID changed from b7a5c8e9-bb0c-4e71-9a45-fd27e738d76f to 75ff9fd6-0a7b-449e-b2e0-0785a847c395. The same Android 16 fingerprint and kernel 5.4.289 returned, with SELinux Enforcing and no KSU nodes. See the [Candidate C investigation note](SM-G990B-G990BXXSLIZH2-Candidate-C-20261205.md).

### Candidate H: pre-cleanup fops readback still returned EOF (2026-12-05)

Candidate H moved the pointer and full-slot readbacks into the readiness route, before descriptor cleanup. It preserved the route descriptors through the pre-open/post-open checks and gated the CFI write on each check. The 175,368-byte payload SHA-256 was `6751c67bdf567e984c6852267c705be5217eda6d2045dd5dd57706658b94df20`.

The first route selected a complete 34-object group and signaled positive: one blocked waiter, one overlay call, and one successful route. The ashmem fops readback nevertheless returned 0 bytes with errno 0 before cleanup, and the CFI-only gate failed. Because the pointer check failed, no table slots were read and no CFI write ran. Pipe preparation, physical read/write, root continuation, and KernelSU load were not reached. RMG Next's code 255 is its generic wrapper message. See the [Candidate H run summary and evidence](../build/fops-precleanup-route-fops-gate-20261205h/run-summary.md).

Candidate H shows that route cleanup is not required for the zero-byte result: the readback failed before cleanup. It does not by itself prove the global pointer remained original, because the default ashmem read path can also return EOF for a zero-sized region. Candidate C read eight bytes and passed all slot checks, so the readback result varies between these runs. Their route-side affinity also differs: C recorded waiter CPU 6 and effective mask `0x7f`, while H recorded waiter CPU 0 and mask `0x3f`. The builds differ in several flags as well, so neither the affinity nor diagnostic mode is established as the cause. After reboot, CPUs 0–7 were online, no CPUs were listed as isolated, and the ADB shell mask was 0–7; this does not explain the earlier payload-thread mask.

RMG reported retained backing pages, so the phone was rebooted. Boot ID changed from `f34e67ab-07ae-4654-b44c-ca6e5d316569` to `a2ee88c5-be92-4209-9b58-07d17454bade`. Android 16, the LIZH2 fingerprint, and kernel 5.4.289 returned; SELinux remained Enforcing and all five checked KSU paths were absent. No partition write or module installation occurred.

The next diagnostic should distinguish a zero-size ashmem EOF from the intended configfs callback by applying the existing bounded `ASHMEM_SET_SIZE` discriminator to this pre-cleanup pointer readback. Keep the CFI write gated on a full pointer-and-slot match, and preserve the existing no-pipe/no-root restrictions. The current discriminator guard only permits proof-only mode; add a separate, stricter CFI-only guard requiring prewrite readback, durable logs, and disabled pipe/root continuation rather than broadening the existing proof-only guard.

### Candidate I: size-probe ioctl succeeded; readback returned EBADF (2026-12-05)

Candidate I kept the pointer and slot checks in the readiness route, before route cleanup, and enabled the bounded eight-byte `ASHMEM_SET_SIZE` discriminator. Its local payload was 175,624 bytes with SHA-256 `e400617f1e3a782f0c8a691a2ea743c84b214b233231aeee553af989440d832b`. It was imported into RMG Next for the exact SM-G990B LIZH2 / kernel 5.4.289 target and run through Shizuku.

Readiness routes 1 and 2 did not signal. Route 3 produced `blocked=1 overlay=1 calls=1 success=1` and `route_signal=1`. The durable checkpoint, recovered after the run, records `fops-readback-size-probe a=0 b=0`; `util.c` passes the ioctl return and saved errno as those fields, so `ASHMEM_SET_SIZE` succeeded with errno 0. The next checkpoint records a read result of -1 and errno 9 (`EBADF`). RMG Next shows the same read result and an all-zero observed value. The size ioctl itself was therefore not the failure.

This result is consistent with the original ashmem read path returning `EBADF` when the ashmem area has no backing file, as described in the source comment. It supports a failure to reach the intended fops read callback on this route, but it does not reveal the global fops pointer value because no pointer bytes were returned. The full-slot check was skipped (`slots=0`), and the CFI write, pipe preparation, physical read/write, root continuation, and KernelSU load were not reached. RMG Next code 255 is its generic wrapper message; the durable checkpoints identify the actual gate failure.

Candidate I also recorded variable CPU placement. The initial CPU 6 pin request returned `EINVAL` and fell back to CPU 5. The readiness-locker snapshots show allowed masks `0x3f`, `0x5f`, and `0x6f` on routes 1–3, with selected locker cores 5, 4, and 5; each line labels `waiter_core=6`. Route 1 lacked CPU 6 in the allowed mask and missed, route 2 included CPU 6 but missed, and route 3 included CPU 6 and signaled. The route-2 result shows CPU 6 eligibility alone is not sufficient. The build flags list `RMG_DIAG_COW_WAITER_CPU=0`, while the runtime field says `waiter_core=6`; the trace does not record `sched_getcpu()` for each actual waiter/helper thread, so the field mapping and effective placement remain unresolved.

RMG reported that its backing keeper retained pages, so the phone was rebooted. Boot ID changed from `a2ee88c5-be92-4209-9b58-07d17454bade` to `ba94577e-fed5-459e-aa71-866dbebea34a`. Android 16, firmware `G990BXXSLIZH2`, and kernel 5.4.289 returned; SELinux is Enforcing. `/dev/ksu`, `/sys/kernel/ksu`, and `/proc/kernelsu` are absent. ADB shell cannot inspect `/data/adb/ksu` because access is denied. No root or module step occurred.

The next useful diagnostic is to record each route waiter and helper thread’s effective affinity mask and `sched_getcpu()` immediately before the COW trigger and at the route signal. Resolve why the build setting says waiter CPU 0 while the runtime locker trace labels it 6, then vary only placement while retaining the readback gate and no-pipe/no-root stop. Do not treat a positive readiness route as proof that the fops redirection succeeded. See the [Candidate I run summary and raw evidence](../build/fops-cfi-size-discriminator-20261205i/run-summary.md).

### Candidate J: positive readiness route, but ashmem readback returned EBADF

Candidate J recorded per-thread affinity and applied the bounded eight-byte `ASHMEM_SET_SIZE` discriminator. Its 177,080-byte local payload had SHA-256 `9671dc098b0e2fae216ff0064b2d1f0d7281874fb3c87a750365427817af0666`. RMG Next used the imported local payload and the exact SM-G990B LIZH2 / kernel 5.4.289 profile through Shizuku.

Route 1 missed. Route 2 met the readiness predicate (`blocked=1`, `overlay=1`, `calls=1`, `success=1`). At the route workers, the parent and route coordinator were restricted to CPU 0 (`0x1`); the waiter request for CPU 6 fell back to CPU 0 with `EINVAL`, while the mmap helper ran on CPU 5 (`0x20`).

The size probe succeeded with errno 0, but the subsequent read returned `-1/EBADF`; no pointer bytes or slots were read. The CFI gate failed before any CFI write, pipe preparation, physical read/write, root continuation, or KernelSU load. RMG started the backing-page keeper, so the phone was rebooted. Boot ID changed from `ba94577e-fed5-459e-aa71-866dbebea34a` to `c2cc23d9-1042-4b53-b5c9-1efd41be3c3d`. No root, module, or partition write occurred. See the [Candidate J run summary and raw evidence](../build/fops-affinity-cfi-trace-20261205j/run-summary.md).

### Candidate K: affinity widened once; route 4 still failed fops readback

Candidate K added an affinity reset before creating route workers. Its 177,272-byte payload had SHA-256 `98a886e90861cfe689c05bd6600cf36253992c86721af961a2913ad99ec3dd77`. The exact local payload was verified in RMG Next. One bounded invocation completed four readiness routes. Routes 1–3 missed; route 4 met the readiness predicate.

The reset widened the route parent from `0x1` to `0x5f`; the waiter then pinned to CPU 6 (`0x40`). CPU 7 was outside the payload process mask, and the consumer ran on CPU 4 (`0x10`). After each page refresh, the route coordinator returned to mask `0x1`; the one-time pre-worker reset did not carry across retries. Route 1 also missed with the widened mask, so CPU affinity alone did not determine the readiness result.

On route 4, the size ioctl succeeded and the read again returned `-1/EBADF`, with an all-zero observed value and no slot readback. The CFI gate remained closed. RMG reported its backing-page keeper, so the phone was rebooted; boot ID changed from `c2cc23d9-1042-4b53-b5c9-1efd41be3c3d` to `4dda2a5d-4bda-47e1-9010-d1aee06fbd40`. Android 16, firmware, and kernel returned; Verified Boot was green, SELinux Enforcing, and all checked KSU paths were absent.

The supplied Samsung source package explains the discriminator result. The vendor instructions identify G990BXXUGIYJ1 as the base source and G990BXXSLIZH2 as a delta. That delta contains 15 regular files (35 archive entries including directories) and omits the ashmem, configfs, and VFS read sources. In the included base source, `ashmem_read_iter()` returns `-EBADF` when the ashmem size is nonzero but the area has no backing file. The intended configfs `.read` callback returns data from the forged buffer when `needs_read_fill` is zero, and the kernel's `__vfs_read()` dispatches `.read` before `.read_iter`. Candidate K therefore strongly indicates that the intended configfs read callback was not reached, consistent with the global ashmem fops redirect not taking effect. The pointer itself was not read, so the trace cannot identify whether it remained original or was partially redirected.

The live `/proc/config.gz` reports `CONFIG_CC_IS_CLANG=y` and contains no RANDSTRUCT symbol; the supplied vendor defconfig likewise does not select `CONFIG_GCC_PLUGIN_RANDSTRUCT`. The `__randomize_layout` annotation on `struct file_operations` therefore does not imply a randomized table in this build. The target.h field positions used by the payload—read 0x10, read_iter 0x20, ioctl 0x50, mmap 0x60, open 0x70, flush 0x78, release 0x80, splice_read 0xc8, and show_fdinfo 0xe0—match the supplied source layout. At the time Candidate K was run, the matching firmware image was not available, so its firmware-specific CFI and ashmem fops addresses remained unverified; the later exact-image check is recorded below.

`/dev/ksu` remains absent because this payload is intentionally readback-only and did not pass the pointer-and-slot gate; it never performed the CFI write or reached temporary root / KernelSU loading. Candidate K's readback result still needs dynamic follow-up, but the firmware offset comparison requested there is complete. See the [Candidate K run summary and raw evidence](../build/fops-affinity-reset-route-mask-20261205k/run-summary.md).

### Matching firmware AP image cross-check (2026-12-05)

The downloaded `G990BXXSLIZH2_G990BOXMLIZH2_EUX.zip` contains the matching AP member, `AP_G990BXXSLIZH2_G990BXXSLIZH2_MQB113896120_REV00_user_low_ship_MULTI_CERT_meta_OS16.tar.md5`. The extracted `boot.img.lz4` was 29,227,208 bytes. Decompression produced an Android boot v3 image of 100,663,296 bytes, with a 52,490,752-byte ARM64 kernel starting at offset 0x1000. The embedded version string is exactly `5.4.289-qgki-32192773-abG990BXXSLIZH2`, matching the phone's live `uname -r`. SHA-256: `boot.img.lz4` 6ad0ee88955d71e1c56ea66653b851cfecd3057253122db0bfce034b3555b77d; extracted `kernel.bin` 65345cd2969f22a10749f4b5b31ed631954a749c3cad53292c5ed7d116484c40.

The kernel's embedded kallsyms table was recovered from the exact image. Its `_text` address is `0xffffffc010080000`, exactly the target profile's `KIMAGE_TEXT_BASE`. Key data/function checks:

- `ashmem_fops` resolves to image offset `0x023f37a0`, exactly matching `ASHMEM_FOPS_OFF`.
- `ashmem_misc` resolves to `0x02c729c8`; the profile's `ASHMEM_MISC_FOPS_OFF` is `0x02c729d8`, the expected +0x10 fops-field address.
- `configfs_read_file` and `configfs_write_bin_file` resolve to `0x0058c8fc` and `0x0058cdf4`, matching their direct offsets.
- The fake fops table uses CFI jump-table addresses. Decoding those AArch64 branch slots from the image lands on the expected `ashmem_ioctl`, compat ioctl, mmap, open, release, show_fdinfo, llseek, read_iter, configfs read/write, `generic_file_splice_read`, and `noop_llseek` implementations. The CFI callback offsets used by `put_fake_fops_table()` are therefore valid for this firmware.
- Separate non-CFI ashmem callback offsets in `target.h` are +0xC into the corresponding function symbols. They are not used by `put_fake_fops_table()`, which uses the verified `*_CFI` addresses.

This rules out a wrong kernel base, wrong global ashmem fops address, or wrong fake-table CFI callback target as the cause of Candidate K's `EBADF`. The successful size ioctl followed by `-1/EBADF` remains consistent with the fresh ashmem fd taking the original ashmem read path instead of the fake configfs `.read` callback. This is an inference: Candidate K did not read back the global fops pointer, so it does not prove whether that pointer stayed original or was partially changed.

Candidate K's trace reports runtime KASLR base `0xffffffc0100c8000` (slide `0x48000`). Adding `ASHMEM_MISC_FOPS_OFF` to that base gives `0xffffffc012d3a9d8`, exactly the address recorded by its `fops-readback-start` checkpoint. The address calculation is therefore consistent with the live slide. Its after-pselect canary read chunk 0, which contains `fake_fops` at payload offset `0x2000`, and recorded `fops_changed=0` / `changed=0`. The canary compares the fake fops owner and llseek field; the expected first `rb_erase` child-change store would change the llseek slot, so that store was not observed. The peek was incomplete overall (501 of 512 order-3 chunks), but chunk 0 was fully present. The route's readiness success bit is not evidence that the rb_erase write changed the global pointer.

The prewrite fops readback failed before `try_cfi_stage()` opened the descriptor for the later CFI write, so that later stage was not attempted. The global fops pointer itself was not read back, so this run does not prove its exact value. The next investigation should trace why the expected rb_erase child-change store is skipped despite the positive readiness signal, then verify whether the global pointer store follows.

The LIZH2 source delta contains no replacement for `rtmutex.c` or `rbtree.c`, so the supplied base source applies. It confirms the relevant trigger condition: `rt_mutex_dequeue_pi()` skips an `RB_EMPTY_NODE`, then uses `rb_erase_cached()`; in the `rt_mutex_adjust_prio_chain()` requeue path, it is called only when the waiter becomes the new top waiter or was the previous top waiter. Candidate K's readiness bits do not prove either condition. The unchanged fake-fops llseek canary is consistent with the PI-waiter dequeue branch not being reached.

### Independent image and canary verification (2026-12-05)

An independent LZ4-frame decompression accepted the complete `boot.img.lz4` and produced bytes identical to the earlier manual decode. The output is 100,663,296 bytes, has Android boot magic `ANDROID!`, and SHA-256 `e233f580b42458a12fc99d19aab199eeca390236d707b5140bdd3eb39176c0e0`. This validates the extracted boot image used for the kernel-symbol and callback-offset checks above.

The full RMG Next log for Candidate K route 4 also records the field-level canary at order-3 chunk 0. The fake lock roots, waiter A/B tree and PI-tree nodes, task PI tree, waiter identities/priorities, fake-fops owner, and llseek slot all remained at their seeded values; every mutation counter was zero (`changed_chunks=0`, `fops=0`, and all lock/task/waiter counters zero). The chunk containing the payload's fake structures was fully read, although the complete canary stream remained partial at 501/512 chunks. This strengthens the conclusion that the intended in-payload `rb_erase` effects were absent on that route; it still does not reveal the global fops pointer value or identify which trigger condition failed. See the [Candidate K RMG Next log](../build/fops-affinity-reset-route-mask-20261205k/rmg-next-visible-log-final.txt).

### Candidate K scheduler-trigger review (2026-12-05)

Candidate K was built with `RMG_DIAG_CFI_ONLY=1` and `RMG_DIAG_UCLAMP_TRIGGER_ONLY=0`, so the route used `sched_setattr_tid_nochange()`. The visible log reports scheduler return `0/0`; the durable log confirms the preliminary `sched_getattr` and `sched_setattr` both returned 0. That only proves the request was accepted.

The supplied base source's `kernel/sched/core.c` explains why: in `__sched_setscheduler()`, when the policy is unchanged and the fair-task nice value is unchanged, absence of `SCHED_FLAG_UTIL_CLAMP` sets success and jumps to `unlock`. The call to `rt_mutex_adjust_pi(p)` is later, after the scheduler state-change path. The LIZH2 source delta has no `kernel/sched/core.c` replacement. Candidate K's unchanged fields and positive readiness signal are therefore explained by a no-op scheduler request that can return successfully without reaching PI adjustment. This is a source-backed explanation for the missing trigger, though it does not alone prove every later stage of a corrected route.

The compile guards reject simply combining `RMG_DIAG_CFI_ONLY=1` with `RMG_DIAG_UCLAMP_TRIGGER_ONLY=1`; that CFI-only combination requires a separate dynamic ring-readback route. Candidate L instead uses `RMG_DIAG_PI_PROBE_ONLY=1`, `RMG_DIAG_UCLAMP_TRIGGER_ONLY=1`, `RMG_DIAG_FOPS_READBACK_ONLY=1`, and durable logs, with `RMG_DIAG_CFI_ONLY=0`, CFI size-probe/prewrite flags off, and all pipe/root continuation flags off. It reuses the task's current uclamp min/max values but sets both uclamp flags, bypassing the unchanged-policy early return without changing policy or nice. The canary is the primary pass/fail signal; without the CFI-only size-probe mode, a zero-byte fops readback can remain ambiguous. The PI-probe-only guard stops before the later CFI stage, pipe/physical-RW, or root.

Candidate L was built offline from the same target-source diff as Candidate K. The 163,288-byte artifact is `build/fops-uclamp-trigger-readback-only-20261205l/cve-2026-43499-app.so`, SHA-256 `31378b1b99fbefcbc7d79bd94ba9f32d55c8530016da05c9bed5304d619f0cdb`; `file` identifies it as an Android 30 AArch64 shared object. Compilation completed with only unused-code warnings. It was imported into RMG Next and run once on the phone on 2026-12-05. The PI-triggered `rb_erase` itself may still redirect the live `ashmem_misc.fops` pointer if it succeeds, so this was a real exploit attempt and could have required reboot recovery; the artifact disabled the later configfs CFI write, pipe/physical-RW, and root stages.

### Candidate L phone run result (2026-12-05)

RMG Next `0.13+local.af081c2` selected the imported Candidate L digest above and the exact `r9q-G990BXXSLIZH2` support profile. The run made one independent exploit invocation containing four readiness-route attempts. KASLR was recovered through tracefs (`base=ffffffc010140000`, slide `0xC0000`) and the controlled memory setup completed. RMG then failed at `Running kernel exploit` with payload exit code 255; temporary root and KernelSU loading were not reached.

This run does **not** show that the uclamp `sched_setattr` request was rejected. All four routes ended with `readiness-sched-summary=0/0`, and their `uclamp-trigger-canary`, readback gate, and fops gate were zero. The only `sched_setattr` return recorded before the monitor was the startup baseline (`sched-nochange-setattr-return=0/0`). Thus the monitor never called the Candidate L uclamp trigger. Each pre-CFI guard reported `blocked=0`, `calls=0`, `success=0`, and `cfi_entered=0`, so the diagnostic correctly stopped before CFI or later stages.

The sampled task ended in state 82 (`R`) on routes 1–2 and state 68 (`D`) on routes 3–4. None produced a qualifying blocked sample or scheduler call. The route's `pselect` returned 118, 118, 130, and 121 in 677, 673, 4,144, and 2,347 microseconds, respectively. These observations point to a wait-state/gate timing issue before the uclamp call; the current trace does not capture per-sample gate and active-window timing, so the exact mismatch remains unresolved. The reported waiter/fops canary fields showed no changes (`fops_changed=0`, `changed_chunks=0`, `mutated=0`), but the memory peek covered only 501/512 order-3 chunks, and the live global ashmem fops pointer was not read back.

After the run, ADB was connected, `sys.boot_completed=1`, the expected kernel was running, the shell UID remained 2000, and `/dev/ksu` and `/dev/ksud` were absent. The captured post-run boot ID was `4dda2a5d-4bda-47e1-9010-d1aee06fbd40`; a pre-run boot ID was not recorded, so boot-ID equality cannot be asserted. See the [Candidate L run summary and evidence](../build/fops-uclamp-trigger-readback-only-20261205l/run-20261205/run-summary.md).

Do not rerun Candidate L unchanged: its uclamp request was never reached. The next useful diagnostic is an instrumentation-only follow-up that records, per route, the target state, trigger-gate value, `pselect_active` before and after the sample, gate/pselect timestamps, and whether `readiness-monitor-sched-enter` ran. Keep the existing stop-before-CFI and no-root guards so the wait-window mismatch can be isolated before another exploit attempt.

### Candidate M per-sample timing and fops readback (2026-12-05)

Candidate M added per-sample target-state, gate, `pselect_active`, CPU, and scheduler-call tracing to the guarded Candidate L route. It ran once on the phone with the exact local payload digest `dbc77b633938fcbe23b3c2a67894b6a8402028e443bb91e3baa918d63a2605ad`. The payload was configured for up to four readiness routes and stopped after the first route passed its trigger/readback gate. Configfs CFI write, pipe/physical-RW continuation, and root remained disabled.

The new trace captures the previously missing window. Poll 1 observed state 82 (`R`), gate `0/0`, and `pselect_active=0/0`. Poll 3 remained runnable `0/0`, while the gate and active-window values were transitioning `0/1`. Poll 4 observed state 82 with runnable `1/1`, gate `1/1`, and active `1/1`. Poll 5 observed state 68 (`D`) while runnable, gate, and active values were all `1/1`. The monitor then entered the uclamp trigger: its `sched_getattr` recheck returned `0/0`, `sched_setattr` was attempted with flags `0 -> 96` and util values `0/1024`, and returned `0/0` after 21 microseconds. The separately sampled stat priority remained `20 -> 20`; the syscall return alone does not establish a priority change.

The durable fops readback returned 8 bytes with errno 0. It read `0xffffff8107731180`, exactly matching the expected `fake_fops` pointer. Both checked slot gates passed with mismatch mask 0. This is direct evidence of the intended ashmem fops redirection at the readback moment. The route then stopped at the explicit step-42 guard with `cfi_entered=0`, `physrw=disabled`, and `root=disabled`. RMG Next displayed generic code 255 at “Running kernel exploit,” but the detailed logs show the imported payload ran to its intentional safety stop; no temporary root or KernelSU load occurred.

RMG's log said its backing keeper had retained pages and that reboot would release them. The phone was rebooted; boot ID changed from `4dda2a5d-4bda-47e1-9010-d1aee06fbd40` to `b633300d-827f-4ee4-b9e2-77fb25e1570f`. It returned on the same Android 16 LIZH2 fingerprint and kernel 5.4.289. ADB shell remained UID 2000, and `/dev/ksu` and `/dev/ksud` were absent, consistent with root continuation being disabled. No partition or persistent system image was written. See the [Candidate M run summary and evidence](../build/fops-uclamp-gate-timing-20261205m/run-20261205/run-summary.md).

Candidate M resolves the immediate timing question: it observed the waiter in `D` while the gate and `pselect_active` were set, invoked the uclamp trigger, and read back the expected fake fops table. It does not establish temporary root or KernelSU functionality. The unchanged `stat_priority=20->20` is expected for this request and should not be treated as a trigger failure.

### Candidate M source review: priority field and post-redirection stop (2026-12-05)

The `UCLAMPPRIO` trace rereads `/proc/<tid>/stat` field 18 through `readiness_task_state_cpu()`. In the supplied Samsung kernel base, `fs/proc/array.c` fills that field from `task_prio(task)`; field 19 is the nice value. Candidate M used policy 0, nice `0 -> 0`, and reapplied the existing uclamp bounds `0/1024` with flags `0 -> 96`. Uclamp bounds do not change the proc-stat task-priority field, so `20 -> 20` is the expected result and is not evidence of a rejected or skipped syscall.

The source archive on the desktop contains the base `SM-G990B_16_Opensource.zip` plus the `G990BXXSLIZH2` delta. The delta contains 15 source files and does not replace `kernel/sched/core.c`, `kernel/locking/rtmutex.c`, or `fs/proc/array.c`. In the matching base `kernel/sched/core.c`, the UTIL_CLAMP flags make an unchanged-policy `sched_setattr` take the change path, apply the uclamp request, and call `rt_mutex_adjust_pi()`. In the base `rtmutex.c`, `rt_mutex_adjust_pi()` can return early when the task has no `pi_blocked_on` waiter or when its waiter has the same priority; the chain walk also has an equal-priority early exit when deadlock detection is off. Candidate M did not trace those internal branch predicates. The successful pointer and slot readbacks nevertheless show that the expected `fake_fops` table was active at the readback moment, so the unchanged `/proc` priority is not a blocker to explain for this run.

The source review also confirms the post-redirection safety behavior. After the trigger/readback route, Candidate M sets step 42 and clears `route_signal`; the PI-probe-only guard clears it again. `try_cfi_stage()` independently refuses entry when `RMG_DIAG_UCLAMP_TRIGGER_ONLY=1`, while `install_child_root()` refuses pipe physical-RW and root under the same guard. Thus the Candidate M artifact could not continue into a CFI write or root stage.

The unguarded continuation in `try_cfi_stage()` opens the ashmem device, performs the configfs bin write, repairs the fake table's `llseek` slot, and checks a readback. A later pipe-preparation gate controls entry to `install_child_root()`, which calls `install_pipe_physrw()` before `install_android_root()`. After the pipe/root path, the code restores the global ashmem fops pointer and clears the fake table owner. Failure cleanup has a material limitation: if a CFI write was attempted before a pipe candidate exists, it deliberately skips restoring the global fops pointer because `HARDENED_USERCOPY` rejects the configfs write into kernel `.data`. The code leaves the pointer backed until reboot. With a pipe candidate, cleanup attempts restoration through the configfs path. The separate post-CFI readback-stop mode also explicitly retains the pointer until reboot.

When a trigger may have redirected the global fops pointer, `fops_backing_retention_required` causes the dispatcher to fork a `cve43499-hold` process that sleeps while keeping backing mappings alive. If the fork fails, the payload process itself holds them. The run log confirmed the keeper started; reboot releases those retained pages, which was done after Candidate M. This makes the failure cleanup and reboot requirement a key constraint for any separately scoped CFI follow-up.

Candidate M should not be rerun unchanged or treated as proof that CFI, physical-RW, temporary root, or KernelSU works. Its stop-before-CFI behavior is necessary because a failure after the CFI write but before pipe-page availability may leave the global pointer redirected until reboot. See the [Candidate M run summary and evidence](../build/fops-uclamp-gate-timing-20261205m/run-20261205/run-summary.md).

### Candidate N: uclamp trigger passed; fops readback returned EOF (2026-12-05)

Candidate N combined the timing/readback route with the guarded CFI and pipe physical-RW proof-only build profile. Its 198,296-byte local payload has SHA-256 `2e84c04c488711e556212a469f0010ac207047050e24460703b555fdfd9c7b63`. It allowed one invocation and up to four readiness routes. Android-root continuation and KernelSU loading were disabled.

Route 1 ended with the waiter runnable and did not call the uclamp trigger; fops readback was skipped. Route 2 sampled the waiter in state 68 (`D`) at poll 65 with the trigger gate, runnable-after-gate, and pselect-active flags set. The recorded final pselect recheck passed. `sched_getattr` succeeded; `sched_setattr` was attempted with flags changing from 0 to 96 and bounds 0/1024 and returned `0/0` after 24 microseconds. Here `readiness-sched-summary=0/0` is the syscall return and errno, not evidence that the call was skipped.

The next ashmem fops readback returned 0 bytes with errno 0, so its observed-value buffer remained zero and the gate failed at step 40. No slots were checked. The payload stopped before the configfs CFI write, pipe reclaim, physical-RW proof, root continuation, or KernelSU load. RMG Next displayed generic code 255. Candidate M's corresponding trigger also succeeded, but its readback returned eight bytes matching the fake fops pointer and all checked slots matched. Candidate N used dynamic role placement, strict affinity, active wchan tracing, and the combined proof-only flags; those differences make the reason for the different readback unresolved.

Candidate N did not enable the existing temporary ashmem size discriminator. A zero-byte return is consistent with the untouched ashmem read path when its size is zero, but it does not prove that the live global fops pointer remained unchanged. The source's `RMG_DIAG_FOPS_READBACK_SIZE_PROBE` changes only the temporary ashmem descriptor's size before the read and closes that descriptor afterward. Its compile guard now also permits the strict PI-probe/uclamp-trigger/readback-only configuration, provided CFI, pipe, and root continuation are all disabled. The next bounded investigation is to use this discriminator with durable readback checkpoints and the stop-before-CFI/no-root guards.

After preserving the logs, the phone was rebooted over ADB because transient fops state could not be ruled out from the zero-byte readback. Boot ID changed; Android 16, the LIZH2 fingerprint, and kernel 5.4.289 returned. ADB shell remained UID 2000, SELinux remained Enforcing, and the five checked KernelSU paths were absent. No partition write or module installation occurred. See the [Candidate N run summary and evidence](../build/fops-uclamp-gate-pipe-proof-20261205n/run-summary.md).

### Candidate O: size discriminator returned EBADF after a successful uclamp trigger (2026-12-05)

Candidate O returned to Candidate M's guarded PI/uclamp route and enabled `RMG_DIAG_FOPS_READBACK_SIZE_PROBE=1`. The 173,744-byte local payload has SHA-256 `36ce229b41f98cfbfc997399875e4585b0c62aefabdebd439fc01e11fd91ad30`. Its strict readback-only flags disabled CFI writes, pipe operations, physical-RW, root continuation, and KernelSU loading. A narrow `common.h` compile-guard extension permits this discriminator only with durable readback and either the existing proof-only mode or the PI-probe/uclamp-trigger mode with CFI and pipe/root continuation disabled. Candidate O used the latter.

Routes 1 and 2 ended with a runnable waiter and made no scheduler call. Route 3 sampled the waiter in state 68 (`D`) at poll 29; the gate, runnable-after-gate, pselect-active flag, and final pselect recheck all passed. `sched_getattr` succeeded, then `sched_setattr` was attempted with flags 0 to 96 and bounds 0/1024 and returned `0/0` after 19 microseconds.

The temporary eight-byte `ASHMEM_SET_SIZE` ioctl succeeded with errno 0. The subsequent read returned `-1/EBADF` (errno 9), so no pointer bytes or table slots were read. The supplied Samsung ashmem source returns `EBADF` on its ordinary read path for a nonzero-size area without backing storage; the intended configfs callback should return the requested bytes. This strongly supports that the read dispatched through ordinary ashmem rather than the intended fake configfs callback, while it does not reveal the exact global fops pointer. The size probe thus resolves Candidate N's zero-byte ambiguity but does not explain why Candidate M's earlier readback returned the expected fake table and Candidate O's did not.

Candidate O stopped before any CFI write, pipe preparation/reclaim, physical read/write, root continuation, or KernelSU load. RMG Next showed generic code 255 at “Running kernel exploit”; the detailed checkpoint identifies the readback result. No partition write occurred. The phone was rebooted after preserving evidence. Boot ID changed from `39b84090-1682-47b2-9e91-8cd0e3775f88` to `ac428d59-b538-4dea-b581-b7ad73d7c7f2`; Android 16, the LIZH2 fingerprint, and kernel 5.4.289 returned. ADB shell remained UID 2000, SELinux remained Enforcing, and the five checked KernelSU paths were absent. See the [Candidate O run summary and evidence](../build/fops-uclamp-size-discriminator-20261205o/run-summary.md).

Next compare Candidate M's successful poll-5 route against Candidate O's successful-trigger poll-29 route at the PI waiter/requeue and effective CPU-placement checkpoints. Do not rerun Candidate O unchanged; its readback discriminator has answered the immediate EOF question, while the intermittent kernel-side redirection remains unresolved.

### Candidate P–Q: affinity preflights and Candidate R: route-boundary re-pin (2026-12-06)

Candidate P used strict role placement and stopped before KASLR because its fixed consumer CPU 5 was outside that run's allowed mask, even though CPU 6 was available. Candidate Q narrowed the check to an exact CPU 6 pin; it stopped before KASLR when CPU 6 was absent from its `0x3f` mask. These results confirm that the payload process's allowed CPU set varies between runs.

Candidate R kept the stop-before-CFI / no-root restrictions and selected the first eligible big core from CPU 6, 5, then 4. At payload entry the allowed mask was `0x5f`, CPU 6 was selected, and the exact pin passed. KASLR succeeded. A later exact pin before controlled page preparation also passed. Page preparation took 94.445 seconds and returned after observing two candidate groups with occupancies 26 and 34. At the final route-boundary pin, before `CMP_REQUEUE_PI`, `sched_setaffinity` for CPU 6 returned `EINVAL` and the effective mask was CPU 0 only (`0x1`). Candidate R therefore stopped with status 42 before the PI requeue/trigger; no fops readback, CFI, pipe, physical-RW, root, or KernelSU stage ran.

Candidate R shows why a one-time core choice at payload entry is insufficient: affinity changed during preparation, so the selected core was no longer usable at the actual route boundary. The log does not yet distinguish a temporarily narrowed per-thread affinity from a later cpuset restriction. The next diagnostic is to widen/re-read the effective mask and select an eligible core immediately after page preparation and route-craft setup, then exact-pin the route parent and waiter there. If no big core is available at that point, it must stop before `CMP_REQUEUE_PI`.

The boot ID was unchanged after Candidate R; the same Android 16 LIZH2 fingerprint and kernel 5.4.289 remained active, shell UID was 2000, SELinux was Enforcing, and `/dev/ksu`, `/dev/ksud`, `/proc/ksu`, and `/sys/module/kernelsu` were absent. No reboot was needed because the trigger was never reached. See the [Candidate R run summary and local evidence](../build/fops-uclamp-size-discriminator-dynamic-core-20261205r/run-summary.md). Raw runtime-address logs are kept local and are not included here.

### Candidate S: route-boundary CPU reselect passed; all four readiness windows missed (2026-12-06)

Candidate S added an exact affinity refresh after page preparation and route-craft setup, immediately before the PI route workers were launched. Its 177,272-byte local artifact had SHA-256 `0110b8a6f9d3f5a649235bcf724ed17248cbe2ab308b79f7f51132b2691a0a09`; the app-private RMG Next payload hash matched. CFI, pipe, physical-RW, root continuation, and KernelSU loading remained disabled.

At payload entry the allowed mask was `0x3f`, so CPU 6 was unavailable and the selector chose CPU 5. After page preparation, the route-boundary refresh saw `0x6f`, selected CPU 6, and verified the exact pin. `FUTEX_CMP_REQUEUE_PI` returned `EDEADLK` (`errno 35`) and the signal reached the waiter route. This resolves Candidate R's stop before `CMP_REQUEUE_PI`: re-reading and widening at the route boundary could restore an eligible big core.

The subsequent readiness attempts did not match Candidate M's successful poll-5 window. On attempt 1, pselect returned 121 in 644 microseconds; the waiter stayed in state 82 (`R`) through the monitor samples. Gate and pselect-active became set, but the waiter never entered `D`, the consumer made no scheduler call, and `route_signal` stayed zero. Attempts 2–4 returned 127, 109, and 118 in 990, 779, and 1,640 microseconds. Each began with the waiter observed in state 82 on CPU 0 and gate/pselect-active clear, after a new page refresh. No attempt reached the trigger predicate, so the ashmem-size discriminator and fops readback were skipped; no CFI or later stage ran.

Candidate S left the waiter on CPU 0 after retry page refreshes. Candidate T addressed that by re-reading and exact-pinning the waiter after every refresh, then publishing the selected core for the passive observer. See the Candidate T comparison below. Candidate S did not require a reboot; the boot ID was unchanged, SELinux remained Enforcing, and all four checked KernelSU paths were absent. See the [Candidate S run summary and local evidence](../build/fops-uclamp-size-discriminator-route-boundary-20261206s/run-20261206/run-summary.md). Raw runtime-address logs remain local.

### Candidate T: per-retry waiter pinning passed; readiness window remained short (2026-12-06)

Candidate T rebuilt the guarded PI/uclamp and bounded ashmem-size discriminator profile with exact waiter affinity refreshed after each retry page preparation. The 177,728-byte local artifact had SHA-256 `f1a7fd8c6af4638d8014e135f2569b4dce099a603afcfd3a0e1a126d3ee29bfe`. RMG Next's app-private import and the Shizuku-staged payload were both verified against this digest. One outer run exercised four readiness routes. CFI writes, pipe operations, physical read/write, root continuation, KernelSU loading, and partition writes were disabled.

The dynamic placement worked. The waiter/helper/observer cores were 5/4/0 on route 1, 6/5/0 on routes 2 and 3, and 5/7/0 on route 4. In particular, routes 2 and 3 matched Candidate M's waiter/helper placement of CPU 6/5, and the observer remained on CPU 0. Each retry's selected waiter pin was verified against its current allowed mask.

All four routes still missed the blocked-waiter predicate. The waiter samples remained state 82 (`R`); no scheduler call was made, so the uclamp trigger, size discriminator, and fops readback were skipped. The overlay/canary readback was positive, but it does not prove a global ashmem fops redirection. Route timings were:

| Route | Waiter/helper/observer CPU | `pselect` return | `pselect` duration | mprotect helper duration | Blocked / scheduler calls |
| --- | --- | ---: | ---: | ---: | --- |
| 1 | 5 / 4 / 0 | 124 | 629 µs | 1,232 µs | 0 / 0 |
| 2 | 6 / 5 / 0 | 109 | 640 µs | 1,268 µs | 0 / 0 |
| 3 | 6 / 5 / 0 | 109 | 632 µs | 1,277 µs | 0 / 0 |
| 4 | 5 / 7 / 0 | 103 | 506 µs | 1,022 µs | 0 / 0 |

Compared with Candidate M, CPU placement by itself does not explain the result: both runs placed the waiter on CPU 6, the mprotect helper on CPU 5, and the observer on CPU 0, but only M saw the waiter in state 68 (`D`). M's pselect lasted 4,293 µs and the mprotect helper ran for 5,179 µs; its successful state sample occurred 167 µs after the preceding sample with the gate and active window set. T's pselects lasted 506–640 µs, and its helper windows lasted 1,022–1,277 µs. This is consistent with a narrower and more variable COW/mmap-lock timing window, although these two runs do not establish which timing difference caused it.

RMG Next displayed generic payload code 255 at “Running kernel exploit”; the payload reached its intentional step-42 safety stop after the four missed routes. The correct Candidate T run did not panic or reboot. The boot ID stayed `718bd16e-c700-4fbf-a562-4b9568866b97`; Android 16, fingerprint `samsung/r9qxeea/r9q:16/BP2A.250605.031.A3/G990BXXSLIZH2:user/release-keys`, kernel `5.4.289-qgki-32192773-abG990BXXSLIZH2`, shell UID 2000, and enforcing SELinux remained. `/dev/ksu`, `/dev/ksud`, `/proc/ksu`, and `/sys/module/kernelsu` were absent. No reboot was needed after this run. See the [Candidate T run summary and evidence](../build/fops-uclamp-size-discriminator-per-retry-core-20261206t/run-20261206/run-summary.md).

#### Separate earlier crash from the wrong RMG Next action

Before Candidate T was staged, the app's separate “Test this phone” card was tapped instead of the Root My Galaxy install flow. The correct Candidate T payload did not run in that action; the staged Shizuku file still had the earlier Candidate S digest. The previous-boot log shows the app-bundled `libpoc64.so` received a seccomp `SIGSYS` at `keyctl`, and pstore records a kernel BUG in `rt_mutex_cleanup_proxy_lock` at `kernel/locking/rtmutex_common.h:60`. The supplied matching 5.4.289 base source identifies that line as the `rt_mutex_top_waiter()` lock-consistency assertion. This panic belongs to the bundled phone-test path, not Candidate T. The phone rebooted and recovered before the correct Candidate T run. Raw pstore and logcat evidence, including runtime details, remains in the local Candidate T evidence directory.

Candidate U tested the bounded mprotect start-delay sweep; its result and timing are in the [Candidate U run summary](../build/fops-uclamp-size-discriminator-mprotect-delay-sweep-20261206u/run-20261206/run-summary.md). None of the four variants produced a blocked waiter. The 150/300/450-µs offsets let pselect return before the helper's first mprotect call began, so those variants missed the overlap. Even the no-delay baseline overlapped but did not block the waiter. The next controlled variable is the populated PTE-region size: use one 1,024-MB route with no helper delay, preserving route affinity and the no-CFI/no-root stop. This tests whether a longer mprotect operation recreates Candidate M's several-millisecond overlap without also changing the start offset.

### Candidate U: mprotect start-delay sweep did not recover the blocked waiter (2026-12-06)

Candidate U kept Candidate T's guarded PI/uclamp route, local payload, dynamic exact waiter re-pin, 512-MB PTE region, and four-route limit. It swept the helper delay after release: 0 µs, then 150, 300, and 450 µs. The 178,008-byte artifact has SHA-256 `df2085a89fedcba43543a4f205072321887e3ee92e28a2d5a1c8b46780f0d07a`; both the app-private import and staged Shizuku payload matched. CFI writes, pipe operations, physical read/write, root continuation, KernelSU loading, and partition writes were disabled.

All four routes sampled the waiter only in state 82 (`R`). The trigger gate was observed, but there was no blocked sample and no scheduler call. The fops size discriminator and fops readback were therefore skipped. The overlay/canary check stayed positive, but no global fops redirection was established. Route timings were:

| Route | Helper-start delay | Waiter/helper/observer CPU | `pselect` return | `pselect` duration | mprotect helper duration | Blocked / scheduler calls |
| --- | ---: | --- | ---: | ---: | ---: | --- |
| 1 | 0 µs | 6 / 4 / 0 | 103 | 648 µs | 1,250 µs | 0 / 0 |
| 2 | 150 µs | 5 / 7 / 0 | 109 | 59 µs | 1,101 µs | 0 / 0 |
| 3 | 300 µs | 6 / 4 / 0 | 115 | 71 µs | 1,982 µs | 0 / 0 |
| 4 | 450 µs | 6 / 7 / 0 | 118 | 45 µs | 12,409 µs | 0 / 0 |

On routes 2–4, pselect returned before the helper reached its first mprotect call. The helper began about 42, 180, and 356 µs after pselect had already returned. Route 1 retained the baseline overlap: its first mprotect started 49 µs before pselect and ended 11 µs before pselect returned, but the waiter still remained runnable. Candidate M's positive route also began with the helper just before pselect, but its first mprotect call took about 3.54 ms; M's waiter entered `D` during that interval. Candidate U's corresponding first call took about 0.69 ms. The route-start offset alone is insufficient; a longer mprotect interval is the next variable to isolate.

Candidate U completed without a panic or reboot. The boot ID remained `718bd16e-c700-4fbf-a562-4b9568866b97`; Android 16, the LIZH2 fingerprint, kernel 5.4.289, shell UID 2000, and enforcing SELinux remained. `/dev/ksu`, `/dev/ksud`, `/proc/ksu`, and `/sys/module/kernelsu` were absent. RMG Next showed generic code 255 at “Running kernel exploit,” while the detailed logs show the bounded route returned at the step-42 safety guard. See the [Candidate U run summary and local evidence](../build/fops-uclamp-size-discriminator-mprotect-delay-sweep-20261206u/run-20261206/run-summary.md). No reboot was needed.

### Candidate V: 1,024-MB PTE region gave one guarded readback hit in two runs (2026-12-06)

Candidate V kept the no-delay route, exact affinity selection, and step-42 stop while increasing the populated PTE region from Candidate U's 512 MB to 1,024 MB. Its 176,976-byte AArch64 artifact has SHA-256 857f5cb02b23f1b4f9b35a95ad69b206eb134f211eb93624cb790efa3f2ddde0. RMG Next's imported app-private copy and both Shizuku handoffs matched that digest. The payload ran one readiness route per invocation. CFI, pipe continuation, physical read/write, root continuation, KernelSU loading, and partition writes were disabled.

The first run produced the expected transient fops-readback signal. The waiter/helper/observer ran on CPUs 5/6/0. The pselect duration was 1,542 microseconds; its gate and active-window flags were set, and poll 5 observed the waiter in state 68 (D) while runnable. The live wchan sample reported do_page_fault. The first helper mprotect call lasted 1,567 microseconds and overlapped the pselect window; the waiter entered D about 166 microseconds after pselect began. The uclamp call returned 0 in 44 microseconds. The ashmem fops read returned eight bytes matching the expected fake table, and all five checked slots had mismatch mask 0. This verifies the table at that readback moment only. The payload then stopped at step 42 before CFI. RMG Next's code 255 therefore reflects the intentional stop, not successful root.

RMG reported that a backing keeper had retained pages, so the phone was rebooted. On the clean boot, the same V artifact ran once more with the same 1,024-MB region. This time the waiter/helper/observer ran on CPUs 6/5/0. The pselect duration was 1,284 microseconds; the first mprotect call lasted 1,322 microseconds and overlapped nearly all of the pselect interval, but all 32 waiter samples remained state 82 (R). No scheduler trigger or fops readback ran, and the route stopped before CFI. The phone did not reboot during this second run.

| Trial | Waiter/helper/observer CPU | pselect duration | First mprotect call | Waiter result | Fops readback |
| --- | --- | ---: | ---: | --- | --- |
| First V run | 5 / 6 / 0 | 1,542 µs | 1,567 µs | State 68 at poll 5; gate and active window set | 8-byte pointer and all five checked slots matched |
| Clean-boot repeat | 6 / 5 / 0 | 1,284 µs | 1,322 µs | State 82 at all 32 polls | Skipped |

This is a one-in-two route-level hit at 1,024 MB, not evidence that the region size alone caused it. The first mprotect call was 245 microseconds longer on the successful run, while the route CPU roles also differed. CPU placement alone does not explain the wider history: Candidate M succeeded with CPUs 6/5/0, Candidate T missed with the same placement, and V's clean-boot repeat missed with CPUs 6/5/0. The two V calls both overlapped pselect, yet only one observed state 68. The larger region appears to lengthen the helper's mprotect work compared with Candidate U's 512-MB baseline, but the present sample is too small to establish that it improves the hit rate.

The first run's backing keeper was released by reboot. After the repeat, the boot ID remained 8d33d3d0-155b-43de-b981-583233df44d8, Android 16 / firmware LIZH2 / kernel 5.4.289 remained active, shell UID was 2000, SELinux was Enforcing, and /dev/ksu, /dev/ksud, /proc/ksu, and /sys/module/kernelsu were absent. Neither run wrote a partition or installed a module. See the [Candidate V summary and raw evidence](../build/fops-uclamp-size-discriminator-pte-1024-one-route-20261206v/run-summary.md).

### Candidate V4: blocked-waiter trigger reached, but ashmem readback returned EBADF (2026-12-06)

Candidate V4 kept Candidate V's 1,024-MB populated PTE region, no helper-start delay, exact-affinity refresh, temporary ashmem size discriminator, and step-42 stop. It allowed up to four readiness routes in one invocation. The 177,728-byte AArch64 artifact has SHA-256 `28db99777a927010847bef76c0794b297fd5f7b7ce6df999cbeed2f277972f07`; its source HEAD and target-source diff match Candidate V. The imported app-private payload and Shizuku-staged file matched the build digest. CFI, pipe operations, physical read/write, root continuation, KernelSU loading, and partition writes were disabled.

The first route did not enter the blocked state: the waiter remained in state 82 (`R`) at all 31 monitor samples. Its pselect returned 112 after 1,233 microseconds; the route's mprotect work totaled 2,419 microseconds. The route ended at the step-42 guard without calling the uclamp trigger, and fops readback was skipped.

The second route reached the readiness gate. The waiter was on CPU 6, with the helper on CPU 7 and observer on CPU 0. At poll 9 the waiter was state 68 (`D`) while runnable, with gate and pselect-active both set. A live sample 97 microseconds later still showed `D` and reported `do_page_fault`. The pselect returned 103 after 1,259 microseconds; total mprotect work was 2,304 microseconds. The uclamp request used flags 0 to 96 and bounds 0/1024, returned `0/0` in 22 microseconds, and left the sampled stat priority at 20.

The temporary eight-byte `ASHMEM_SET_SIZE` probe succeeded (`0/0`), but the following ashmem read returned `-1/EBADF` (errno 9). It returned no pointer bytes, so no fops slots were checked. The readback gate failed and the payload stopped at step 42 before CFI. The canary scan saw no changes in the 501 of 512 order-3 chunks it read, but that stream was explicitly incomplete and cannot establish that no mutation occurred outside the scanned portion. Routes 3 and 4 did not execute after route 2 reached the trigger path.

The downloaded Samsung source bundle at `C:\Users\admin\Desktop\kernel source\SM-G990B.zip` contains the Android 16 base source and the LIZH2-specific delta. The base `Kernel.tar.gz` has `drivers/staging/android/ashmem.c`; the LIZH2 delta does not replace that file. In the exact supplied source, `ashmem_read_iter()` returns EOF only when the ashmem area size is zero; for a nonzero-size area without `asma->file`, it returns `-EBADF`. This is the expected result when the ordinary ashmem read callback remains active. It strongly supports that the intended fake configfs callback was not reached on this read, but because the read produced no pointer bytes it does not reveal the live global fops pointer value.

The detailed payload log shows `RMG backing keeper started; reboot releases retained pages`. This is a real retention warning: the local dispatcher forks a `cve43499-hold` process to keep backing mappings alive when the trigger may have redirected the global fops pointer. After saving the run evidence, the phone was rebooted. Boot ID changed from `8d33d3d0-155b-43de-b981-583233df44d8` to `cd23f3d7-22eb-4d32-a8f6-bda0cbc00260`. Android completed boot on the same LIZH2 fingerprint and kernel 5.4.289; ADB shell remained UID 2000, SELinux remained Enforcing, and `/dev/ksu`, `/dev/ksud`, `/proc/ksu`, and `/sys/module/kernelsu` were absent. RMG Next's code 255 is the generic wrapper result for this guarded step-42 stop, not evidence that KernelSU loaded. No partition write or module installation occurred. See the [Candidate V4 run summary and local evidence](../build/fops-uclamp-size-discriminator-pte-1024-four-route-20261206v4/run-summary.md).

Candidate V4 makes the intermittent stages clearer: a blocked waiter and successful uclamp syscall are not sufficient to establish fops redirection. Candidate V had a one-route readback hit, while V4 reached the trigger but got the source-expected ordinary ashmem `EBADF`. Do not rerun V4 unchanged. The next step is an offline comparison of Candidate V's positive route with V4's blocked/readback-failed route and Candidate M's earlier positive route, aligning the PI waiter/requeue trace, COW proof and pagemap checkpoints, CPU placement, mprotect timing, and readback checkpoints. Use that comparison to choose one specific instrumentation change before another on-device attempt; keep the stop-before-CFI and no-root guards.

### Candidates V5–V6: affinity boundary handled; refresh scan found no full mm group (2026-12-06)

Candidate V5 selected waiter CPU 6 at payload entry, but the effective affinity mask later narrowed to CPUs 0–5. Pinning the route parent to CPU 6 failed with `EINVAL`, so the payload stopped at status 42 before the reclaim path. V6 added a fail-closed reselect when that entry-selected CPU becomes unavailable. In the V6 run, CPU 6 remained allowed and the route-parent pin succeeded; the new fallback branch was therefore not exercised.

V6 used one outer attempt with up to four readiness routes, a 1,024-MB populated PTE region, and the `nice_step=+1` diagnostic. Its 178,032-byte payload has SHA-256 `e89a4fc6a66aeaa4158d09e510fcf7b1f8f0e8fe8e1b7db6d9fbefc88574f603`; source HEAD was `57ce4a8196a9ed6c66383ec1f03f8f0b5ae0a5c7`. The local override and staged payload matched this build. CFI, physical read/write, root continuation, KernelSU loading, and partition writes remained disabled.

The first controlled-mm scan succeeded: three groups were observed, with 60 occupied slots total and one complete 34-object group. The route prepared the COW region, but its readiness walk recorded `calls=0 success=0`, then stopped at step 42 with `cfi_entered=0`. The uclamp/nice-step trigger and fops readback did not run.

The route-2 page refresh then completed its full 192-attempt controlled-mm search without a complete group. It reported eight groups, 46 occupied slots total, a maximum group occupancy of 23, and `bfull=0`. `prepare_kernel_page` returned zero after 685,819 ms; the route recorded `readiness-page-refresh-failed` at step 34, errno 0, and the payload ended with status 1. RMG Next's code 255 was the wrapper's generic report for that payload failure. This was an eleven-minute allocator/collection failure after an earlier successful collection in the same run; it did not reach the scheduler trigger.

The downloaded `SM-G990B.zip` is the correct source bundle. Its Android 16 base source README instructs applying the `G990BXXSLIZH2` overlay to the G990BXXUGIYJ1 base. The overlay archive contains 35 entries and does not replace `include/linux/mm_types.h`, `kernel/fork.c`, or `mm/slub.c`. Independently, the live `/proc/slabinfo` reported `mm_struct` object size 960 and 34 objects per slab, matching target `MM_STRUCT_SZ=0x3c0` and the order-3 scan geometry. The missing group is therefore not evidence of a wrong size constant; the immediate failure is that the bounded second scan did not gather 34 objects from one group.

The phone remained on boot ID `cd23f3d7-22eb-4d32-a8f6-bda0cbc00260`, with the same Android 16 fingerprint and kernel 5.4.289. SELinux remained Enforcing, the shell stayed UID 2000, and `/dev/ksu`, `/dev/ksud`, `/proc/ksu`, and `/sys/module/kernelsu` were absent. There was no reboot, CFI entry, root continuation, KernelSU load, or partition write. See the [Candidate V6 run summary and local evidence](../build/fops-uclamp-size-discriminator-pte-1024-four-route-nice-step-affinity-refresh-20261206v6/run-summary.md).

Do not repeat V6 unchanged: the route-2 refresh consumed about 11 minutes and still failed. The next step is an offline source audit of `controlled_leak_mm()`'s hinted/full-scan behavior and the retained-mm descriptor lifecycle, followed by one bounded diagnostic change. Preserve the stop-before-CFI and no-root guards.

### Candidate V7: prior-page descriptor change not reached; PI cleanup panic recovered (2026-12-06)

Candidate V7 added a retained-FD registry for the controlled `mm_struct` reclaim and closes the previous page's retained `/proc/<pid>/mem` descriptors before a page refresh. It capped the controlled scan at 64 attempts and allowed one outer attempt with up to two readiness routes. Its 178,928-byte AArch64 payload has SHA-256 `f31c802fb560e6f8d2fffbe2e60f15351d05fc876941b5e5ceedb53bb481dc6f`; source HEAD was `57ce4a8196a9ed6c66383ec1f03f8f0b5ae0a5c7`, and the target-source diff SHA-256 was `806115d5ed8bc901ea42dee742f779089f265cfd34f41f2de6fc046781f82319`. CFI writes, pipe continuation, physical read/write, root continuation, KernelSU loading, and partition writes were disabled.

RMG Next recorded run `5884da78-5549-46b6-a01a-0f1c8ac9214c`, started at 04:08:30 CET, using Shizuku and the imported V7 payload. The saved run record lists payload PID 9058 and remains `Running` because the phone reset before RMG could finalize it. The durable payload trace recorded the initial `controlled reclaim released prior-page mm descriptors=0`, the order-3 seed (128/128 sends), and 43 scan-pass starts. Forty-two passes reached their timing summary; the trace ends during pass 43 after `mmcollect-memfd-ready`. It contains no completed scan occupancy/end summary. Since this was the initial page, the new previous-page descriptor close was not exercised; V7 does not answer whether clearing those descriptors helps the refresh scan.

The phone rebooted during this run. `ro.boot.bootreason` and `sys.boot.reason` reported `kernel_panic,null`; the boot ID changed from `cd23f3d7-22eb-4d32-a8f6-bda0cbc00260` to `ae677968-edfb-4a9e-a91c-da1b0001297f`. Shell access to `/sys/fs/pstore` and `/proc/last_kmsg` was denied, but the read-only ADB bug report contained the prior-boot log inside the nested `FS/log/dumpstate_latest_lastkmsg.log.gz` archive. It reports a read from virtual address `0x1` in `_raw_spin_trylock+0x1c/0xac`, with LR `rt_mutex_adjust_prio_chain+0x108/0x890`, on CPU 0 in task `sh` PID 15095. The call trace is:

```text
_raw_spin_trylock+0x1c/0xac
rt_mutex_adjust_prio_chain+0x108/0x890
remove_waiter+0x234/0x270
rt_mutex_cleanup_proxy_lock+0x50/0x9c
futex_lock_pi+0x5d0/0x7b0
do_futex+0xb4/0x1ac
__arm64_sys_futex+0xc8/0x16c
```

This is the same PI cleanup fault signature documented in the earlier Candidate V investigations: the kernel tried to follow an invalid PI waiter lock while cleaning up `FUTEX_LOCK_PI`. It is not evidence that the payload completed its route or gained root. The recovered kernel-log time is 5865.207 seconds since boot, 58.536 seconds after the final V7 durable checkpoint at 5806.671. That close timing links the panic to the active run window, but does not prove which userspace call or process caused the invalid PI-chain state.

The process-ancestry file does not close that gap. Although the V7 app record says the ancestry trace was ready, `/data/local/tmp/rmgnext-process-ancestry.log` still has header run ID `9301daa5-67a4-47f8-baa0-3cee9e627962` and a 03:31 modification time. V7's run ID is `5884da78-5549-46b6-a01a-0f1c8ac9214c`, so the available ancestry snapshots predate this attempt and cannot map panic PID 15095 to payload PID 9058.

After boot, Android 16 / firmware `G990BXXSLIZH2` / kernel `5.4.289-qgki-32192773-abG990BXXSLIZH2` returned normally. SELinux remained Enforcing, ADB remained shell UID 2000, and `/dev/ksu`, `/dev/ksud`, `/proc/ksu`, and `/sys/module/kernelsu` were absent. No CFI, physical read/write, root, KernelSU load, or partition-write stage was reached. Do not repeat V7 unchanged. The local RMG Next source now writes the current run ID into the ancestry ready marker and verifies both that marker and the trace header before reporting readiness; this prevents a stale zero-byte marker from passing the check. `:app:assembleDebug` succeeded, but the APK has not been installed, so the phone still has the previous RMG Next build. The next attempt should use the updated app and retain the stop-before-CFI/no-root gates while comparing the PI cleanup trace with earlier same-signature runs. See the [Candidate V7 run summary and local evidence](../build/fops-uclamp-size-discriminator-pte-1024-two-route-release-mm-fds-20261206v7/run-summary.md).

### Candidate V8: PI call sites traced; no panic reproduced (2026-12-06)

V8 installed RMG Next `0.13+local.af081c2` (`versionCode=29302758`, APK SHA-256 `8efd639c48c5be37e187c726bfc09bee848aa50b17feb4567bbc36eb4fa6c308`) and imported the bounded diagnostic payload. The payload SHA-256 was `be2cc3c580ad549d8b4b490159e5b865f05548fce442909f13721644f07b9940`; target-source diff SHA-256 was `10496c3bb698652d47b9bb0b1ee9ba581ec00b50c9ad0a6d87edf13d987c8c46`. Its per-call trace records TID, caller PC, operation, futex addresses, arguments, return value, and errno for the four PI futex operations. The exact run ID is `490bf806-f610-4002-a579-61cfa6b64b9c`; the matching run-ID header in the 31-snapshot ancestry capture fixes the stale-trace weakness seen in V7.

The captured V7 crash is inside kernel `futex_lock_pi()` cleanup (`rt_mutex_cleanup_proxy_lock()` → `remove_waiter()` → `rt_mutex_adjust_prio_chain()`), but V7 had no current-call ancestry or userspace callsite. V8's symbolized caller PCs identify the sanitizer's `FUTEX_LOCK_PI` and following `FUTEX_UNLOCK_PI` in `route_pi_sanitize()`. The lock uses an absolute `CLOCK_REALTIME` deadline 50 ms ahead. It timed out with `ETIMEDOUT`; the unconditional unlock returned `EPERM` because that caller did not own the mutex. The original sanitizer holder later performed a successful unlock. Kernel source confirms a timed `futex_lock_pi()` failure can take the same `rt_mutex_cleanup_proxy_lock()` → `remove_waiter()` path. The payload source also places `run_main_route_threads()` after `prepare_good_kernel_page()`; its sanitizer holder is created only after page preparation, and `route_pi_sanitize()` runs after the readiness wait. V7's trace ends during the initial mm scan, so the sanitizer had not been created or called by that route when the panic happened. The sanitizer is therefore not a temporal match for the V7 panic. V8 proves only that this separate route timeout completed normally; it does not identify V7's caller.

V8 also captures `FUTEX_CMP_REQUEUE_PI` failing with `EDEADLK`, `FUTEX_WAIT_REQUEUE_PI` timing out, and normal PI lock/unlock completion for the owner chain. No panic or reboot occurred during V8. The first readiness route had 28 waiter samples, all state `R`, and zero blocked samples; the second had four such samples and returned `EBADF` from `pselect`. Both readiness walks missed (`calls=0 success=0`) and both stopped at step 42 with CFI entry, physical read/write, and root disabled. V8 adds syscall-level route evidence but no explanation for the earlier panic and no exploit progress.

The downloaded Samsung source bundle has Linux `5.4.289`; its LIZH2 overlay README says it patches the G990BXXUGIYJ1 base, and the overlay contains no replacement for `kernel/futex.c` or `kernel/locking/rtmutex.c`. In that source, `futex_lock_pi()` calls `rt_mutex_cleanup_proxy_lock()` after a failed proxy wait; that function calls `remove_waiter()`, which clears `current->pi_blocked_on` and calls `rt_mutex_adjust_prio_chain()` only when the lock owner is itself blocked on another PI lock. The V7 stack therefore shows that the cleanup followed a nested PI-owner chain, but source inspection cannot tell which process entered it or why the chain pointer became invalid. V8's sanitizer holder sleeps while owning its futex and is not itself PI-blocked, so its normal timeout does not explain that chain-walk frame. The payload's V8 per-call trace wraps its explicit `futex_op()` helper; it does not trace raw futex syscalls from other processes or libc internals. The payload's `route_pi_sanitize()` unconditionally attempts `FUTEX_UNLOCK_PI` after the timed lock; V8's `EPERM` is explained by its separate holder still owning the futex. The next useful investigation is to identify the V7 `sh` PID 15095 from a fresh process-ancestry capture and determine which process or code path issued `FUTEX_LOCK_PI` during the initial scan. V7's ancestry trace is stale, so that attribution cannot be recovered from the saved evidence. Preserve the stop-before-CFI and no-root bounds. See the [V8 run summary and raw evidence](../build/pi-futex-entry-exit-20261206v8/run-summary.md).

### Candidate V9: sparse active-WCHAN trace and CPU-mask comparison (2026-12-06)

V9 added `RMG_DIAG_COW_ACTIVE_WCHAN_TRACE=1` and `RMG_DIAG_COW_ACTIVE_WCHAN_SPARSE=1` to the bounded V8 profile. It made one outer attempt with two readiness routes and stopped before CFI. The payload was 181,776 bytes (`84d4f929f40180b81f9677fc80a3ea97b54c17d868e70878d083679fd5dd2b88`); the app-private imported file matched. KernelSU loading remained off, and no physical read/write, root continuation, module load, or partition write was enabled.

Run `7f334d1d-8aa1-4f4f-ba49-4fb095e49755` lasted 120.513 seconds. Its process trace header matches the run ID and contains 23 snapshots. Both routes collected a complete 34-object mm group; the route-2 refresh first closed 793 retained mm descriptors from the previous page. On route 1, the effective CPU mask was `0x5f` available and `0xa0` isolated, so the role selector chose waiter CPU 6; the passive observer ran on CPU 0. The `/proc/<tid>/wchan` descriptor opened without error. The only active sample was poll 5, where the waiter remained `R`, gate/runnable/`pselect` were active, and `wchan=0`; the read took 15 microseconds. The complete per-poll state trace had 29 `R` entries, with 32 monitor polls total and no blocked sample.

This route still showed a page-level COW transition: pagemap changed from file-backed `a100000000000000` to anonymous `8100000000000000`, and private-dirty rose from 0 to 4 KiB. Yet the readiness walk had `calls=0 success=0`, then the safety guard stopped at step 42. Thus the page copy alone does not satisfy this route's blocked-waiter gate. Route 2 also found a full mm group but logged no WCHAN event, made four `R` waiter samples, and returned `EBADF` from `pselect` after 2 microseconds; its readiness walk also missed. Both PI sanitizers timed out with `ETIMEDOUT`, followed by `EPERM` from the non-owner unlock. The run did not panic or reboot.

Compared with V8r1, the CPU-isolation mask changed. V8r1 ran its waiter on CPU 5 (`available=0x3f`, `isolated=0xc0`) and sampled state `D` at poll 31 while gate/runnable/`pselect` were active. The `pselect` return followed about 77 microseconds later. V9 ran on CPU 6 (`available=0x5f`, `isolated=0xa0`) and returned 121 after 1,319 microseconds, with only `R` states; V8r1 returned 109 after 1,297 microseconds. This is a confounded comparison, not evidence that CPU choice caused the state difference. Because V9's per-poll state trace itself never recorded `D`, increasing only WCHAN sampling frequency would not explain this run's miss. The most useful next comparison is one run under the earlier CPU-availability mask, if CPU 5 becomes available, while keeping the other payload flags fixed.

The phone remained on boot ID `e92e0101-eb41-4e0b-a697-a385dbd623c2`, Android 16 / `G990BXXSLIZH2`, and kernel `5.4.289-qgki-32192773-abG990BXXSLIZH2`. ADB remained shell UID 2000, SELinux remained Enforcing, and `/dev/ksu`, `/dev/ksud`, `/proc/ksu`, and `/sys/module/kernelsu` were absent. RMG Next's generic code 255 reflects the guarded diagnostic failure, not root acquisition. A later matched V9r2 run selected CPU 5 at payload entry and the pre-CMP route boundary under allowed mask `0x3f`, but the 64-attempt mm scan topped out at 33 objects in its largest group and left the page/lock/fops pointers zero. The route exited before starting the readiness waiter monitor; it emitted no COW or WCHAN sample. One run per CPU placement does not establish that affinity caused the allocator difference. The subsequent CPU-mask watch and matched-run evidence are in the [V9 run summary](../build/pi-futex-active-wchan-sparse-20261206v9r1/run-summary.md) and [V9r2 run summary](../build/pi-futex-active-wchan-sparse-20261206v9r2/run-summary.md).

### Candidate V9b: eight-pass scan extension and readiness trace (2026-12-06)

V9b changed only the controlled-mm scan maximum, from 64 to 72 attempts. Its payload hash is `f17b7a6b33fd9839e2c68e501bca652991b8e30e8c8243c4285b089a7ec0818b`. The single Shizuku run (`1e5f9a5e-c785-46d7-814f-7ce4b7eb929c`) completed in 65.051 seconds. It entered with allowed mask `0x5f` and selected CPU 6 for the route parent, then selected waiter CPU 5 at the pre-CMP route boundary under mask `0x3f`. Thus the readiness waiter used CPU 5, but the run did not match V9r2's CPU 5 placement for the entire collection path.

Unlike V9r2, this run found a full 34-object mm group at attempt 34 and prepared the page. Because that is below the original cap of 64, the run does not demonstrate a benefit from the extra eight attempts; allocator/placement variation remains the better-supported explanation for the different collection result.

The readiness route recorded one blocked waiter sample: state `D`, WCHAN `do_page_fault`, with `pselect` active; earlier samples were `R`. The pagemap entry changed from file-backed to anonymous, private-dirty increased by 4 KiB, the readiness COW walk succeeded, and the fops slot readback passed. The safety guard stopped at step 42 before CFI. No physical read/write, root continuation, KernelSU load, or partition write occurred, and the phone did not reboot. The app's code 255 is its generic result for the payload's guarded nonzero stop. See the [V9b run summary and raw evidence](../build/pi-futex-active-wchan-sparse-20261206v9b/run-20261206v9b/run-summary.md) and [build summary](../build/pi-futex-active-wchan-sparse-20261206v9b/build-summary.md).
### V19 panic: owner-chain thread hit the rt-mutex waiter invariant (2026-12-07)

A read-only ADB bugreport captured the prior-boot kernel log in both DropBox copies: /sys/fs/pstore/console-ramoops-0 and /proc/last_kmsg. The phone reported kernel_panic,bug and recovered on boot ID 234f182c-3da3-482b-b97b-edb1cd732d45.

The V19 log makes this panic more attributable than the earlier stale-ancestry crash. pi-owner-thread identifies TID 21977 as the payload's owner-chain thread. That TID entered FUTEX_LOCK_PI on f_pi_chain at user address 0x70221f687c at 7114.207 seconds since boot; the durable trace has no return for that call. The main thread's FUTEX_CMP_REQUEUE_PI returned -1/EDEADLK at 7114.313. At 7114.459708, the kernel panicked on CPU5 in TID 21977 with:

    kernel BUG at kernel/locking/rtmutex_common.h:60!
    pc : rt_mutex_adjust_prio_chain+0x878/0x890
    rt_mutex_adjust_prio_chain
    remove_waiter
    rt_mutex_cleanup_proxy_lock
    futex_lock_pi
    do_futex
    __arm64_sys_futex

The matching supplied Linux 5.4.289 source has BUG_ON(w->lock != lock) at rtmutex_common.h:60. This means the top waiter reported a lock pointer inconsistent with the lock being walked during PI chain cleanup. The post-CMP cycle snapshot logged f_pi_target=0x800055d9 and f_pi_chain=0x800055d8, with owner_started=1 and owner_chain_done=0. The lower bits are TIDs 21977 and 21976, and both words have the 0x80000000 FUTEX_WAITERS flag: TID 21977 held the target and was queued on the chain held by waiter TID 21976. This matches the intended PI cycle. Kernel source routes a negative proxy-lock result through rt_mutex_cleanup_proxy_lock and remove_waiter, consistent with the stack; the exact return from TID 21977 FUTEX_LOCK_PI was not recorded. The cycle strongly associates the panic with owner-chain deadlock cleanup, but the transition that first broke the waiter invariant remains unknown.

Readiness setup had separately completed its COW preparation, but the passive observer stopped with ENODEV for waiter CPU5 and allowed affinity 0x6f. V19 did not durably log the selected helper CPU. CPU4 is a plausible stale choice because the monitor mask excludes CPU4, but this cannot be confirmed from the saved trace and is not the panic cause established by the stack.

The phone recovered normally on the same firmware/kernel, remained ADB shell UID 2000, and had no /dev/ksu or /dev/ksud. V19 had CFI, physical read/write, root continuation, and partition writes disabled. The filtered excerpt is [kernel-panic-excerpt.txt](../build/pi-futex-cmp-timing-trace-v19-dynamic-waiter-helper-delay75-20261207/run-20261207-v19/kernel-panic-excerpt.txt); the original [bugreport ZIP](../build/pi-futex-cmp-timing-trace-v19-dynamic-waiter-helper-delay75-20261207/run-20261207-v19/bugreport-after-reboot.zip) and [durable payload log](../build/pi-futex-cmp-timing-trace-v19-dynamic-waiter-helper-delay75-20261207/run-20261207-v19/rmg-pipe-oracle-checkpoint.log) remain in the local run directory.

The offline source audit narrows the route into the failing cleanup path. The Samsung 5.4.289 base source (unchanged for these files by the LIZH2 overlay) sets the target FUTEX_WAITERS bit during futex_requeue() preflight, before rt_mutex_start_proxy_lock() can reject the cycle. On EDEADLK, futex_requeue() clears this->pi_state and breaks before requeue_futex(), so the post-CMP target word does not prove that the waiter moved. In the owner's unbounded FUTEX_LOCK_PI path, either a negative __rt_mutex_start_proxy_lock() result or a later failed rt_mutex_wait_proxy_lock() can enter cleanup_proxy_lock() and `remove_waiter()`, which can walk the PI chain. That is the closest fit to the kernel stack; the owner syscall return is missing, so its exact cleanup trigger and the first inconsistent metadata transition remain unconfirmed.

After CMP_REQUEUE_PI returned EDEADLK, the payload also sent SIGUSR1 to the waiter and ran the readiness route in its signal handler. This overlapped with the unresolved PI cycle, but the panic occurred in the separate owner TID and the evidence does not establish the signal as its cause. Do not repeat this route on the phone. No device retry was made; the later logging-only change and build are described below. The updated [V19 run summary](../build/pi-futex-cmp-timing-trace-v19-dynamic-waiter-helper-delay75-20261207/run-20261207-v19/run-summary.md) contains the detailed source-path reasoning.

The failed requeue leaves the waiter on the source futex. Samsung's futex_wait_requeue_pi() handles a signal before requeue by removing that source wait entry and returning -ERESTARTNOINTR; the arm64 signal return restarts this error unconditionally after the handler. Thus the handler does not itself resume waiter_thread at FUTEX_UNLOCK_PI. V19 has no waiter syscall-exit record before the panic, while V8 later records the timeout, chain unlock, and owner lock success. This makes the SIGUSR1 handler an unsuitable immediate cleanup mechanism and does not explain the separate owner-thread panic.

The saved V19 cycle-state checkpoint is truncated by the durable logger's 255-character text limit before its owner syscall and WCHAN fields. Although the source collects them, the surviving record cannot establish whether the owner had entered its blocking wait before the CMP operation. A local instrumentation-only edit shortens the combined cycle record and bounds both tasks' syscall/WCHAN prefixes to fit under that limit. It compiled as a 194,168-byte AArch64 Android 30 shared object, but was not installed or run; its emitted output remains unverified. The [build manifest](../build/pi-futex-cmp-cycle-state-compact-20261207/build-manifest.txt) records the artifact hash. No device retry was made.

The V8 non-panic run had the same high-level PI cycle, `CMP_REQUEUE_PI` result, and signal-handler route. Its waiter ran on CPU6, helper CPU4 was available, and the futex waiter timed out before unlocking the chain; the owner's lock then returned successfully about 67.6 seconds after it began. V19 used waiter CPU5, failed helper placement, and panicked 146 ms after `CMP_REQUEUE_PI`. These runs differ in CPU placement and event timing together, so V8 shows that `EDEADLK` and signaling alone are not sufficient to explain the panic, but it does not identify the V19 trigger. A user-space abort after `EDEADLK` would not guarantee safety once the kernel PI operations have already run.

### Samsung vs upstream Linux v5.4.289 PI path comparison

I compared the supplied Samsung base source and its LIZH2 overlay with upstream stable tag v5.4.289 from [kernel/locking/rtmutex.c](https://git.kernel.org/pub/scm/linux/kernel/git/stable/linux.git/tree/kernel/locking/rtmutex.c?h=v5.4.289), [kernel/locking/rtmutex_common.h](https://git.kernel.org/pub/scm/linux/kernel/git/stable/linux.git/tree/kernel/locking/rtmutex_common.h?h=v5.4.289), and [kernel/futex.c](https://git.kernel.org/pub/scm/linux/kernel/git/stable/linux.git/tree/kernel/futex.c?h=v5.4.289). The LIZH2 overlay contains no replacement for these files.

The complete Samsung `rtmutex.c` and `rtmutex_common.h` files are byte-for-byte identical to upstream. The audited functions in `futex.c`—`futex_lock_pi_atomic()`, `futex_proxy_trylock_atomic()`, `futex_requeue()`, `futex_lock_pi()`, `handle_early_requeue_pi_wakeup()`, and `futex_wait_requeue_pi()`—also match upstream exactly. This means the cleanup sequence in the panic stack is not a Samsung-specific edit in those functions.

The full `futex.c` file has two Samsung-only hunks. It includes `trace/hooks/futex.h`; in `__queue_me()`, it calls `trace_android_vh_alter_futex_plist_add()` and skips the standard `plist_add()` if a vendor callback sets `already_on_hb`. The Samsung README specifies `vendor/r9q_eur_openx_defconfig`; that defconfig enables `CONFIG_TRACEPOINTS` and `CONFIG_ANDROID_VENDOR_HOOKS`. The hook declaration and call are present in `Kernel.tar.gz`, but scans of both `Kernel.tar.gz` and `Platform.tar.gz` found no callback implementation or registration. The open-source bundle alone does not include the shipped kernel config or proprietary firmware modules; those were checked separately below.

This hook is the concrete Samsung-specific difference found near the PI route. It controls futex hash-bucket queue insertion; the failing assertion checks the separate rt-mutex waiter tree. The hook could affect which futex queue operations occur, but current evidence does not establish that it caused the `w->lock != lock` invariant failure. The `r9q` defconfig also leaves `CONFIG_DEBUG_RT_MUTEXES` unset, but the `BUG_ON(w->lock != lock)` is unconditional inside the `CONFIG_RT_MUTEXES` helper, so that setting does not explain the panic.

### Shipped LIZH2 firmware hook-registration scan

I also inspected the supplied full LIZH2 firmware package offline. Its AP tar contains `super.img.lz4`; the LP metadata identifies a single linear `vendor` extent of 2,050,383,872 bytes. I streamed that extent from the Android sparse image into a local image, verified its ext4 superblock magic, and used `debugfs` in read-only mode to inspect `/lib/modules/5.4-gki`.

The vendor partition contains 225 `.ko` files (54,996,144 bytes total), with 225 entries in `modules.load`. A byte-string scan of every module found no `android_vh_alter_futex_plist_add`, `trace_android_vh_alter_futex_plist_add`, `register_trace_android_vh_alter_futex_plist_add`, `__tracepoint_android_vh_alter_futex_plist_add`, or `android_vh_futex` string. The vendor-ramdisk CPIO contains 46 `.ko` files (3,552,864 bytes total), and none of its entries contains those strings. The boot-ramdisk CPIO contains no `.ko` files. Earlier source-archive scans likewise found only the hook declaration and call, with no callback implementation or registration.

The recovered firmware `kernel.config` confirms `CONFIG_ANDROID_VENDOR_HOOKS=y`, `CONFIG_TRACEPOINTS=y`, and `CONFIG_KALLSYMS_ALL=y`; `CONFIG_DEBUG_RT_MUTEXES` is unset. The recovered kernel symbol list contains the futex hook's tracepoint object and string-table symbols, as expected from the declaration, but no symbol named for registering a subscriber to this hook. These results make a proprietary vendor-module callback a weaker explanation for the panic. They do not prove that no callback is registered in the running kernel: a built-in or otherwise unnamed registration path is not ruled out by string scans. The tracepoint's presence alone does not mean a subscriber is registered.

This scan was offline and read-only with respect to the phone; no payload attempt was made. The `w->lock != lock` panic remains unexplained. The Samsung-only hook is no longer the strongest lead; the payload-side owner-chain PI setup audit is recorded in the following subsection.

### Payload-side owner-chain PI setup audit

The source audit found weak failure handling in the diagnostic harness. In [`waiter_thread()`](../src/targets/r9q-G990BXXSLIZH2/port/main.c#L1342), failure to acquire `f_pi_chain` is logged but does not stop the thread; the return from `FUTEX_WAIT_REQUEUE_PI` is discarded, and the thread attempts to unlock `f_pi_chain` after the wait returns. In [`owner_thread()`](../src/targets/r9q-G990BXXSLIZH2/port/main.c#L1532), failure to acquire `f_pi_target` is logged but execution still sets `owner_started`; the subsequent `FUTEX_LOCK_PI` on `f_pi_chain` has no timeout. In the V19 run, the recorded TIDs and futex words show the intended ownership state, so these missing error stops do not explain that particular panic. They can make future runs ambiguous or unsafe if lock setup changes.

After `FUTEX_CMP_REQUEUE_PI` returns `EDEADLK`, [`run_main_route_threads()`](../src/targets/r9q-G990BXXSLIZH2/port/main.c#L2622) arms the handler, waits 10 ms, and sends `SIGUSR1`; the handler runs the readiness route inline. As described above, the failed requeue leaves the waiter in `FUTEX_WAIT_REQUEUE_PI`, and the signal path restarts that syscall rather than reaching the chain unlock. This is not a cleanup path for the PI cycle. The test deliberately runs the overlay route while the owner/waiter cycle remains unresolved, and the kernel panic occurs before the waiter timeout can release it. Do not retry this route on the phone; no source or device change was made during this audit.

I built an opt-in control with `RMG_DIAG_PI_ABORT_ON_EDEADLK=1`. On `EDEADLK`, this variant disarms the signal handler route; after the futex wait returns, the waiter skips the readiness overlay and takes the existing chain-unlock path. The default build has no extra route-state read because the new branch is compiled out unless the flag is set. Static validation confirmed the manifest hash, AArch64 Android API 30 ELF format, control-path strings, and absence of the old waiter-signal log string. At the time of static validation, the only installed AVD was Android 37 x86_64, which did not match the Android 16 ARM64 Samsung 5.4.289 target; no emulator or phone run had been made. This control still enters the PI-cycle path that panicked on the phone, so it is not safe to treat as a repeatable phone candidate. See its [build manifest](../build/pi-futex-ededlk-no-handler-control-20261207/build-manifest.txt).

### Generic ARM64 emulator attempt (2026-12-08)

To try an ARM64 runtime without touching the phone, I installed the generic Android 16/API 36 Google APIs ARM64 system image and created `RMG_API36_ARM64_GENERIC` using a Pixel 6 profile. The AVD did not boot: Android Emulator 37.2.13.0 on this x86_64 host exited with `Avd's CPU Architecture 'arm64' is not supported by the QEMU2 emulator on x86_64 host. System image must match the host architecture.` This failure occurred before Android startup, so the control payload was not loaded or run. The existing Android 37 x86_64 image is also ABI-incompatible with the AArch64 payload. No phone command was issued. The emulator output is in [stdout](../build/pi-futex-ededlk-no-handler-control-20261207/avd-run-20261208/emulator.stdout.log) and [stderr](../build/pi-futex-ededlk-no-handler-control-20261207/avd-run-20261208/emulator.stderr.log); the build manifest records the test-loader hash and details. A generic ARM64 image would not reproduce Samsung's 5.4.289 kernel even on a host capable of booting it.

### S21 EDEADLK no-handler control attempt (2026-12-08)

After the AVD failed to boot, I ran the opt-in control once on the phone. RMG Next 0.13+local.af081c2 and Shizuku Plus were present, but this attempt loaded the payload directly with the project's AArch64 `su_daemon --run-payload` helper through ADB shell as UID 2000; I did not tap Run in the RMG Next UI. Preflight still matched the target firmware and kernel; power saving was off, the battery was full, CPUs 0–7 were online, and the device remained on its existing boot ID. The payload announced `uclamp-trigger-only` with a 1,024-MiB PTE setting; CFI, physical read/write, root continuation, KernelSU loading, and partition writes were disabled.

The route gate passed with online mask `0xff`, isolated mask `0xa0`, and available mask `0x5f`. CPU5 was isolated, so the dynamic selector chose waiter CPU4 and helper CPU6. The owner was blocked in `FUTEX_LOCK_PI` on the chain when `FUTEX_CMP_REQUEUE_PI` returned `-1/EDEADLK` (errno 35). The control logged that it disarmed `SIGUSR1`; no signal-handler/readiness overlay ran. The waiter’s `FUTEX_WAIT_REQUEUE_PI` timed out with `-1/ETIMEDOUT` about 7.896 seconds after the requeue, then the waiter unlocked the chain successfully. The owner’s `FUTEX_LOCK_PI` returned 0 about 8.006 seconds after entry. The attempt ended with payload status 1; `adb` exit 255 reflects that failed attempt, not a device crash.

The phone did not panic or reboot: boot ID remained `234f182c-3da3-482b-b97b-ed1bcd732d45` and `sys.boot_completed` remained 1. The process stayed UID 2000. `done=0`, `root=0`, and no physical read/write occurred; `/dev/ksu` and `/dev/ksud` were absent. The temporary payload and loader were removed from the phone, while the run and durable checkpoint logs were saved locally and the checkpoint remains on the phone.

This is a non-panicking control-path completion, not a root success. It does not show that suppressing the signal caused the difference from V19: this run selected waiter CPU4/helper CPU6 and passed the placement gate, while V19 used waiter CPU5 and had failed helper placement. The previous V8 run also completed without panic despite the signal path. So the result narrows the behavior but does not explain the earlier panic or make this route safe to repeat. See the detailed [run summary](../build/pi-futex-ededlk-no-handler-control-20261207/run-20261208-control/run-summary.md), [full device log](../build/pi-futex-ededlk-no-handler-control-20261207/run-20261208-control/rmg-pi-ededlk-no-handler-control-device.clean.log), and [durable checkpoint log](../build/pi-futex-ededlk-no-handler-control-20261207/run-20261208-control/rmg-pipe-oracle-checkpoint.log).

### V8, V19, and no-handler control comparison

| Run | Waiter / owner CPU | Readiness helper | After `EDEADLK` | Outcome |
|---|---|---|---|---|
| V8 | Waiter CPU6; owner likely inherited the route parent's CPU6 affinity | CPU4 on route 1, CPU7 on route 2; both verified | Signal handler ran both readiness routes | Waiter timed out; owner lock returned about 67.6 seconds after entry; no panic |
| V19 | Waiter CPU5; kernel panic occurred on CPU5 in the owner TID | Observer helper setup failed under allowed mask `0x6f`; selected helper was not recorded | Signal handler entered readiness route | Panic about 146 ms after `CMP_REQUEUE_PI`; no waiter timeout or owner lock return was recorded |
| Dec 8 control | Waiter CPU4; owner likely inherited the route parent's CPU4 affinity | CPU6 selected and route gate passed | `SIGUSR1` and readiness overlay suppressed | Waiter timed out after 7.896 seconds, unlocked the chain, and owner lock returned; no panic |

The source explains the owner-CPU correlation: the route parent is pinned to the selected waiter CPU before `run_main_route_threads()` creates its waiter and owner threads. `owner_thread()` does not set a separate affinity before its chain lock, so the owner inherits the parent's single-CPU affinity mask. The route logs show parent/waiter CPU6 in V8 and CPU4 in the control run; V19's panic stack directly places the owner on CPU5. The exact owner CPU is inferred from source for the two non-panic runs rather than sampled inside `owner_thread()`.

This comparison rules out a simple claim that `EDEADLK` or the signal handler alone guarantees a panic: V8 entered the signal route and survived, while the no-handler control also survived with a different owner CPU/helper pair. The strongest observed correlation is the owner running on CPU5 in the only panic run, together with V19's unavailable observer helper. Neither factor is isolated by these three runs.

### Owner-affinity trace build (2026-12-08)

The diagnostic build extends the existing durable `pi-futex-owner-enter` record immediately before the owner-chain `FUTEX_LOCK_PI`. It captures the owner's `sched_getcpu()` result, `sched_getaffinity()` return/errno and effective mask, plus the selected waiter CPU. The added queries create overhead immediately before the lock, so a run will not be timing-identical to V19.

V19 already had durable selected/unavailable helper checkpoint strings. Its trace records `readiness-observer-helper-unavailable a=111 b=5` (allowed mask `0x6f`, waiter CPU5), but the helper candidate is absent. The source's invalid-candidate warning was not durable, and the saved bugreport did not retain that logcat line. The selector loads the previously chosen helper and rejects it if it is absent from the later live mask. This build adds a durable `readiness-observer-helper-invalid` checkpoint with that candidate ID and the live mask before returning unavailable; the existing checkpoint then records the waiter CPU.

The artifact was compiled from the current local source worktree with the V19 dynamic-waiter/helper flags, Android NDK r27c, and Android API 30. Eight of V19's ten target source inputs match; `main.c` contains earlier local changes, and `fops.c` differs only by the durable invalid-helper record. The build succeeded with 13 unused-code warnings and no errors; static inspection confirmed an AArch64 Android shared object and the owner/invalid-helper log formats. CFI, physical read/write, root continuation, KernelSU loading, and partition writes remain disabled. The `EDEADLK` signal route is still enabled in this profile, so a phone run retains the kernel-panic risk seen in V19.

The worktree has pre-existing uncommitted changes beyond this logging edit. This artifact is therefore not a byte-for-byte V19 rebuild with a single logging delta. It has not been installed or run; review the source diff and use the emitted owner/helper records to choose a matched configuration before any further PI-cycle attempt. See the [build manifest](../build/pi-futex-owner-affinity-trace-20261208/build-manifest.txt), [compiler log](../build/pi-futex-owner-affinity-trace-20261208/compile.log), and [payload](../build/pi-futex-owner-affinity-trace-20261208/rmg-pi-owner-affinity-trace-20261208.so).

### Forced pre-CMP owner-role probe (2026-12-08)

The saved V10 RMG Next history contains a no-CMP invocation: waiter/helper CPUs were 5/6, but the live available mask was `0x3f`, excluding CPU6. The gate skipped `FUTEX_CMP_REQUEUE_PI`; its `FUTEX_WAKE` cleanup returned `EINVAL` for 100 attempts, then the waiter returned, the owner-chain lock returned 0, and RMG Next joined the workers without a reboot. This demonstrates that the existing pre-CMP stop path completed once on the phone, though the waiter relied on its timeout.

A separate candidate forces that stop after recording the role snapshot, even when the pre-CMP gate passes. It records waiter/helper selection and live masks, captures owner CPU/affinity at the chain-lock boundary, then skips both `FUTEX_CMP_REQUEUE_PI` and the readiness signal route. It still performs the owner-chain `FUTEX_LOCK_PI` before reaching that stop. The build is AArch64 Android API 30, compiled with NDK r27c, with 13 unused-code warnings and no errors. It was imported into RMG Next's local-payload store on 2026-12-08; the app-private file size and SHA-256 match the build. Its execution through the normal RMG Install flow has not been confirmed. See its [build manifest](../build/pi-futex-owner-pre-cmp-stop-20261208/build-manifest.txt), [payload](../build/pi-futex-owner-pre-cmp-stop-20261208/rmg-pi-owner-pre-cmp-stop-20261208.so), and [compiler log](../build/pi-futex-owner-pre-cmp-stop-20261208/compile.log).

### Built-in CVE kernel-check panic (2026-12-08)

The button used was Home → CVE-2026-43499 Test → “Test this phone.” This is RMG Next's separate kernel-check flow, not the normal Install/Run flow. Its private `kernel_check.xml` records a start time of 15:41:42 CET on boot ID `234f182c-3da3-482b-b97b-ed1bcd732d45` and `attempts=5`; the kernel panic was recorded at 15:42:50 CET. The `attempts` field's meaning (configured attempts or completed attempts) is not established.

The device's boot reason is `kernel_panic,bug`, and the boot ID changed to `46351ffd-cfdb-4f46-9d72-ed4a60c512d4`. The retained `SYSTEM_LAST_KMSG_55_20261208_154250_KP` record reports CPU 4, PID 30348, process `libpoc64.so`, and `kernel BUG at kernel/locking/rtmutex_common.h:60`. The stack is:

```text
rt_mutex_adjust_prio_chain+0x878/0x890
task_blocks_on_rt_mutex+0x280/0x330
__rt_mutex_start_proxy_lock+0x4c/0x70
futex_lock_pi+0x574/0x7b0
do_futex+0xb4/0x1ac
__arm64_sys_futex+0xc8/0x16c
```

The supplied Linux 5.4.289 source identifies line 60 as the `BUG_ON(w->lock != lock)` invariant. This matches the earlier V19 owner-chain panic signature and places the failure in PI-futex chain adjustment; it does not show progress to CFI or root.

The new candidate is present at `/data/user/0/dev.rushiranpise.rmgnext/files/local-payload/local-exploit.so`, size 191920 bytes, SHA-256 `9868577b4d9d6faccf4daebf8f330a7c77f0ab85835ae9b0fd24aee15ccf9ed8`, matching the pre-CMP build. However, the app's `attempted_payload.xml` still names the previous V19 descriptor with SHA-256 `2e0888618883943dbe957fc7480f3baefcea5aa674d0930d3c340a5e680166c3`; `/data/local/tmp/rmgnext-shizuku-payload` also still hashes to that V19 value. The normal Run history and `run_in_flight.xml` were unchanged. Consequently, the kernel-check crash cannot be assigned conclusively to the newly imported file or to V19. A new RMG install run with the imported payload was not recorded.

After reboot, ADB returned as shell UID 2000 on the same Android 16 firmware and kernel; SELinux remained Enforcing, and `/dev/ksu`, `/dev/ksud`, `/proc/ksu`, and `/sys/module/kernelsu` were absent. Direct shell reads of `/sys/fs/pstore` and `/proc/last_kmsg` were denied, but the full retained record is saved locally at [system-last-kmsg-dropbox.txt](../build/pi-futex-owner-pre-cmp-stop-20261208/run-20261208-kernel-panic/system-last-kmsg-dropbox.txt).

This result also shows that “stop before CMP” is not a sufficient safety boundary: the owner thread attempts `FUTEX_LOCK_PI` before the pre-CMP gate and can hit the same invariant. Do not reuse this artifact for another phone attempt. The next diagnostic should skip the owner-chain lock itself, use RMG Next's normal Install flow, and verify that the app log names the imported payload and matching SHA-256 before interpreting the result.

### Owner-chain-skipped CMP-only RMG Next attempt (2026-12-08)

This followed the preceding recommendation. The 194,264-byte AArch64 candidate `rmg-pi-owner-chain-skip-cmp-only-20261208.so` has SHA-256 `C88F02863476FBFFC1663564BF8FFC3E3A8EFF1379AB34310140348C8FA7FC39`. Its guarded profile skips the owner's `FUTEX_LOCK_PI` on `f_pi_chain`, passes a fresh role/mask gate, issues at most one `FUTEX_CMP_REQUEUE_PI`, and stops before `SIGUSR1`, the readiness route, CFI, physical read/write, or root continuation. The root-install function is disabled by the uclamp-trigger-only guard.

RMG Next used the normal Install flow over Shizuku and recorded run `028dc25b-028d-455b-b062-10a9b7a52406`, 16:48:18.991–16:50:20.566 CET. The run record and imported-local provenance identify the exact candidate SHA; the app-private local-payload file matched it. The final gate passed with waiter CPU5, helper CPU4, current CPU5, effective affinity match, and fresh online/isolated/available masks `0xff/0x00/0xff`. Earlier during setup CPU5 became unavailable and the selector refreshed; the final route-boundary check selected CPU5 again.

The pre-call snapshot showed waiter TID 14520 in `FUTEX_WAIT_REQUEUE_PI`, owner TID 14521, `owner_chain_done=1`, and the owner sleeping in `nanosleep`; the owner-chain lock was explicitly skipped. `FUTEX_CMP_REQUEUE_PI` returned `1`, `errno=0`. The post-call target word was `0x800038b9`, the chain word `0x000038b8`, and the waiter still reported `futex_wait_queue_me`. Linux v5.4.289 defines the nonnegative return as the number of tasks requeued or woken ([`futex_requeue()` return contract](https://raw.githubusercontent.com/gregkh/linux/v5.4.289/kernel/futex.c#L1908-L1914)); the value `1` is a one-task success count, but does not by itself prove the waiter's precise proxy-lock state at the snapshot.

The payload skipped `SIGUSR1` and the readiness route as configured. The waiter returned; the route abort joined the waiter and consumer with status `0` and recorded `cmp_called=1`. It then ended with `done=0`, `root=0`, `read_ok=0`, and `write_ok=0`. RMG Next marked the run failed at “Running kernel exploit” with generic code 255 because this diagnostic exits nonzero; the later root and KernelSU stages were not entered.

The phone did not reboot: boot ID stayed `46351ffd-cfdb-4f46-9d72-ed4a60c512d4`, ADB remained UID 2000, and SELinux remained Enforcing. `/dev/ksu`, `/dev/ksud`, `/proc/ksu`, and `/sys/module/kernelsu` were absent. `ro.boot.bootreason` still reads `kernel_panic,bug` from the earlier boot; the unchanged boot ID rules out a new panic during this run.

This establishes that the isolated CMP call returned a non-error one-task count when the owner-chain lock was skipped; it does not demonstrate a working exploit or explain V19. V19 entered the owner-chain PI lock, received `EDEADLK`, and panicked during PI cleanup, so the two runs exercised different kernel PI states. The next useful work is an offline source/state comparison of `futex_requeue()`, `futex_lock_pi()`, and rt-mutex cleanup using the exact V19 and current snapshots. Do not enable the known owner-chain/readiness route on the phone again until that review identifies a better-bounded diagnostic. Full details are in the [run summary](../build/pi-futex-owner-chain-skip-cmp-only-20261208/run-20261208-normal-rmg-cmp-only/run-summary.md), [RMG UI log](../build/pi-futex-owner-chain-skip-cmp-only-20261208/run-20261208-normal-rmg-cmp-only/rmg-ui-log.txt), [result screenshot](../build/pi-futex-owner-chain-skip-cmp-only-20261208/run-20261208-normal-rmg-cmp-only/rmg-result.png), and [build manifest](../build/pi-futex-owner-chain-skip-cmp-only-20261208/build-manifest.txt).

The user's firmware-source archive was also inspected read-only. Its LIZH2 update README directs the kernel update to be applied on the `G990BXXUGIYJ1` base; the base `Makefile` reports 5.4.289. The LIZH2 delta has no `futex.c`, `rtmutex.c`, or `rtmutex_common.h`, and the selected base-file hashes are recorded in the [source audit](../build/source-audit-20261208/source-audit-summary.md). This confirms that the updated phone result is consistent with the previously audited 5.4.289 PI implementation; it does not identify the first invalid `rt_mutex_waiter` transition.

The three relevant runtime states are compared in [pi-state-comparison.md](../build/source-audit-20261208/pi-state-comparison.md). Both the V19 panic and the no-handler control had an active owner-chain lock and returned `EDEADLK`; only V19 panicked. The owner-chain-skipped run returned a one-task count without the chain waiters bit. These observations narrow the difference to runtime PI state/timing, but the existing runs do not isolate CPU placement, observer-helper availability, or the cleanup interleaving as the cause.

### Same no-handler control through normal RMG Next (2026-12-08)

To check whether the prior direct `su_daemon --run-payload` invocation behaved differently from the normal app path, I imported the exact same no-handler control into RMG Next and ran it once through Home → Tap to install KernelSU → the exact G990B / kernel 5.4.289 profile → Next → Confirm. Run `4ae8eb19-abf0-4fff-92d3-2d0b9fc2f5c8` used Shizuku and RMG Next `0.13+local.af081c2 (29302758)`. The host, Downloads, and app-private payload hashes matched: `4f3af9666c5db222b3656994efb1c6c0324dbcb00e1338c83bfa47544809e404`. This was the normal Install flow, not the separate CVE kernel-check flow.

The final role gate passed with waiter CPU5, helper CPU4, current CPU5, online mask `0xff`, isolated mask `0x00`, and available mask `0xff`. Before `FUTEX_CMP_REQUEUE_PI`, waiter TID 5749 was in `futex_wait_queue_me`; owner TID 5751 was blocked in `rt_mutex_wait_proxy_lock`. The call returned `-1/EDEADLK`, with `f_pi_target` changing from `0x00001677` to `0x80001677` and `f_pi_chain` remaining `0x80001675`. As configured, the control suppressed `SIGUSR1` and the readiness overlay. The log reached its after-futex-wait abort, then the owner-chain `FUTEX_LOCK_PI` returned 0. No kernel panic or reboot occurred during the run.

RMG Next marked the run failed at “Running kernel exploit” with generic code 255 because the diagnostic exits nonzero. The payload ended with `done=0`, `root=0`, `read_ok=0`, and `write_ok=0`; the prepared KernelSU service was never loaded. ADB remained shell UID 2000, SELinux remained Enforcing, and `/dev/ksu`, `/dev/ksud`, `/proc/ksu`, and `/sys/module/kernelsu` were absent. Boot ID remained `46351ffd-cfdb-4f46-9d72-ed4a60c512d4`, so the unchanged `kernel_panic,bug` boot-reason property refers to the earlier reboot.

This verifies the normal RMG loader used the imported local control and reproduced the broad outcome of the earlier direct-helper run: `EDEADLK`, no readiness signal, and eventual owner-chain lock return without a panic. It does not establish a root path or explain V19. The direct-helper control used waiter CPU4/helper CPU6 with masks `0xff/0xa0/0x5f`; this RMG run used CPU5/CPU4 with masks `0xff/0x00/0xff`. Since placement and interleaving differ, this is not a matched comparison and does not isolate a cause. No further live PI-cycle run is justified by this result; compare the detailed logs and source cleanup paths offline first. See the [run summary](../build/pi-futex-ededlk-no-handler-control-20261207/run-20261208-normal-rmg-control/run-summary.md), [RMG UI log](../build/pi-futex-ededlk-no-handler-control-20261207/run-20261208-normal-rmg-control/rmg-ui-log.txt), [install history](../build/pi-futex-ededlk-no-handler-control-20261207/run-20261208-normal-rmg-control/install-history.json), and [result screenshot](../build/pi-futex-ededlk-no-handler-control-20261207/run-20261208-normal-rmg-control/rmg-result.png).

### Offline comparison of the V19 panic cleanup path

The supplied 5.4.289 source separates the requeue-side error from the owner's lock cleanup. `futex_requeue()` calls `rt_mutex_start_proxy_lock()` for the waiter being requeued; on error, that wrapper removes the requeue waiter and `futex_requeue()` clears its `pi_state` reference. The owner's `futex_lock_pi()` instead calls `__rt_mutex_start_proxy_lock()` and, if queued, `rt_mutex_wait_proxy_lock()`. A negative result from either owner operation enters `rt_mutex_cleanup_proxy_lock()`; if the owner did not acquire the lock, that cleanup calls `remove_waiter()`, which can walk the PI chain. `rt_mutex_top_waiter()` checks `w->lock == lock`, the exact assertion at the top of the V19 panic stack.

Across V19 and both no-handler controls, the target futex word contains the owner TID and gains the waiters bit at CMP; the chain word contains the waiter's TID plus the waiters bit and stays unchanged. Because the target owner TID differs from the requeued waiter TID, this does not fit the direct self-owner `EDEADLK` check in `futex_lock_pi_atomic()`. The recovered kernel config also disables fault injection, so the injected futex error branch is not a credible explanation. The observed CMP result therefore strongly fits the per-waiter `rt_mutex_start_proxy_lock()` chain walk in `futex_requeue()`, although the userspace log cannot expose the exact internal return site.

Both no-handler controls sampled their owner in `rt_mutex_wait_proxy_lock` before and after `CMP_REQUEUE_PI`, then recorded the owner-chain lock returning 0 after the waiter timeout/unlock path. This fits normal wait completion and provides no evidence that owner cleanup ran. V19's owner entered `FUTEX_LOCK_PI` 106 ms before CMP, but its retained checkpoint was truncated before the owner WCHAN, and there is no owner-lock return before panic. V19 may have still been in the owner's start-proxy chain walk when the requeue-side chain walk began, while the controls show the owner already sleeping in the wait-proxy call; that is a plausible timing distinction, not a proven cause. The available record cannot distinguish an error from the owner’s start-proxy call from an error returned by its wait-proxy call. `CMP_REQUEUE_PI` returning `EDEADLK` alone does not establish either owner-side result.

The V19 panic came 147 ms after the CMP error, following readiness-handler entry and observer-helper placement failure. V8 entered the readiness signal route without panicking, and V19 also differed in CPU/helper placement. These timings narrow where to look but do not prove which event caused the invariant failure. User-space logs cannot report the kernel's waiter lock pointer or internal proxy-lock return values. See the [source-level comparison](../build/source-audit-20261208/source-audit-summary.md#v19-panic-path-versus-the-no-handler-controls) and [four-run comparison](../build/source-audit-20261208/pi-state-comparison.md#source-path-comparison-owner-side-cleanup). This source review adds no reason to repeat the same live owner-chain route.

### Build-only owner-state trace candidate (2026-12-08)

The earlier compact durable checkpoint allocated only 20 characters to the owner WCHAN, truncating `rt_mutex_wait_proxy_lock`. The new [owner-state trace build](../build/pi-futex-owner-state-trace-20261208/build-manifest.txt) keeps the cycle words and owner start/completion markers, plus a 64-character owner syscall prefix and 48-character owner WCHAN prefix. A representative maximum-width target record is 246 characters under the existing 255-character checkpoint limit. The full waiter and owner strings remain in the verbose log; the durable line now prioritizes the owner fields.

`owner_started` is set after the target lock and waiter-ready gate, before the owner-chain lock call; `owner_chain_done` is set after that call returns. A WCHAN of `rt_mutex_wait_proxy_lock` shows the owner blocked in that wait function. Another WCHAN or `0` cannot establish the exact internal start-proxy result or prove that the owner is still in that function's start phase. The trace therefore improves the missing userspace observation but cannot expose `rt_mutex_waiter->lock` or the internal proxy-lock return value. Procfs sampling and the synchronous checkpoint write can also perturb timing.

This artifact uses the EDEADLK no-handler profile, which suppresses the signal/readiness path after EDEADLK, but it still attempts the owner-chain `FUTEX_LOCK_PI` after the waiter timeout/unlock sequence. Since V19 panicked during owner PI cleanup, this was a build-only change: it was not installed or run on the phone. The artifact is `rmg-pi-owner-state-trace-20261208.so`, SHA-256 `d10ad4129c74aa78a5201b7f562610b9f6269881dbe1b72dc67145385f4a5475`.

### Offline lead: observer-affinity failure may have forced owner PI cleanup

The V19 durable log records `readiness-observer-helper-unavailable` at 7114.458 with allowed mask `111` (`0x6f`) and waiter CPU5, then `readiness-monitor-affinity-failed` with errno 19 (`ENODEV`). The panic starts at 7114.459708 on owner TID 21977, about 1.7 ms later. This failure has a direct process-exit path in the payload source: [`readiness_block_monitor_thread()`](../src/targets/r9q-G990BXXSLIZH2/port/fops.c#L3747) calls `pr_error()` after the observer pin fails, and [`pr_error()`](../src/targets/r9q-G990BXXSLIZH2/port/kernelsnitch/utils.h#L68) calls `exit(-1)` in every macro variant. The V19 artifact contains the monitor failure string and imports `exit`.

The owner, waiter, and consumer are pthreads created together by `run_main_route_threads()`; the readiness route creates its monitor thread with `pthread_create()`. Thus the monitor's `exit()` terminates the payload process that contains the owner. The supplied 5.4.289 [`rt_mutex_wait_proxy_lock()`](../build/source-audit-20261208/base-files/kernel/locking/rtmutex.c#L1849) sleeps in `TASK_INTERRUPTIBLE`; `__rt_mutex_slowlock()` checks pending signals and returns `-EINTR`. Process termination can therefore wake the owner's `FUTEX_LOCK_PI`, send it into `futex_lock_pi()` cleanup, and reach the exact `rt_mutex_cleanup_proxy_lock()` → `remove_waiter()` stack captured in V19. This gives a source-backed explanation for why owner cleanup ran immediately after the observer error.

It remains a trigger hypothesis, not proof that process exit first corrupted `rt_mutex_waiter->lock`. Concurrent PI teardown may have exposed an existing inconsistent waiter, and the saved log has no exit marker or owner WCHAN. The bugreport ZIP was searched for the verbose app trace but does not contain a recoverable full `PI_CMP_CYCLE` line. The no-handler controls skip the readiness monitor and let the waiter time out/unlock before the owner returns; V8's observer setup succeeded and it also completed without panic. These outcomes fit the hypothesis, though the runs differ in placement and timing. The [source audit](../build/source-audit-20261208/source-audit-summary.md#v19-observer-failure-may-have-terminated-the-active-pi-process) records the exact source path and limits.

The readiness code also has a second `pr_error()` after thread-setup cleanup, so changing only the monitor's local error log would still exit the process. The source-only follow-up below changes both error sites to nonfatal warnings and lets the readiness route unwind.

### Nonfatal readiness observer failure handling (source-only, 2026-12-08)

The two `pr_error()` calls on the observer-affinity failure path in `fops.c` now use `pr_warning()`. The monitor stores `observer_affinity_errno`, publishes `ready`, and returns; the route thread sees that error, performs its existing monitor/locker cleanup, unmaps the temporary regions, closes the file, records `cfi_last_step=36` and the errno, then stops the readiness attempts. The caller now reports the failure and returns through the existing signal handler instead of terminating the process. That leaves the interrupted futex waiter on its existing signal-restart/timeout path, allowing the waiter and owner threads to finish their normal cleanup.

This is a fail-closed control-flow change: it skips further readiness work after observer placement fails. It avoids the identified process-wide `exit()` trigger, but does not repair or disprove the underlying PI waiter invariant issue.

A build-only candidate was compiled with the V19 diagnostic profile and the readiness route left enabled. The artifact is 193,848 bytes, SHA-256 `c6480a80ae5c5ba2187603e0d64fc1e6a00071074dc727843fa2fdffd46f1c87`; the Android NDK r27c/API 30 build completed with 13 unused-code warnings and no errors. Binary inspection found the new warning strings and confirmed the monitor failure branch publishes readiness then returns. `exit` remains an imported symbol for unrelated fatal paths elsewhere in the payload. This was built from the current worktree, which includes other local changes, so it is not a one-change V19 rebuild. It was not imported, installed, or run on the phone. See the [build manifest](../build/pi-futex-v19-nonfatal-observer-20261208/build-manifest.txt), [compiler log](../build/pi-futex-v19-nonfatal-observer-20261208/compile.log), and [artifact](../build/pi-futex-v19-nonfatal-observer-20261208/rmg-pi-futex-nonfatal-observer-v19-20261208.so).

Among inputs whose hashes were recorded for V19, `main.c` and `fops.c` differ while the other eight entries match. V19 did not record hashes for `port/offset.h` or `port/kernelsnitch/*.h`, so changes to those headers cannot be ruled out. The exact V19 versions of `main.c` and `fops.c` were not found in Git history or among the six target-specific source copies in the available `work/` trees; hashes alone cannot reconstruct their textual differences. The current artifact therefore cannot isolate the observer-exit change as a one-variable phone test. Details are in the [V19 source comparison](../build/pi-futex-v19-nonfatal-observer-20261208/v19-source-comparison.txt).

### V19 nonfatal observer candidate: one RMG Next diagnostic attempt (2026-12-08)

The candidate was subsequently imported into RMG Next and verified in app-private storage at SHA-256 `c6480a80ae5c5ba2187603e0d64fc1e6a00071074dc727843fa2fdffd46f1c87`. It was run once through the exact `r9q-G990BXXSLIZH2` / kernel 5.4.289 profile using Shizuku. The `load_kernel_su` preference was already false before the run. RMG Next still downloaded and verified the source KernelSU service and reported it prepared before the exploit; the exploit failed before the app's KernelSU loader stage. The prepared service currently exists at `/data/local/tmp/ksud-s25u-kdp`, but its hash is not evidence that the driver loaded.

The payload made one internal attempt. `FUTEX_CMP_REQUEUE_PI` returned `-1/EDEADLK` (errno 35). At the pre-CMP route gate, core_ctl and task affinity both reported `0x5f`; waiter CPU4 and helper CPU6 were selected. In the monitor thread, the widened allowed mask was `0x3f`, which excludes CPU6. [`readiness_select_passive_helper_core()`](../src/targets/r9q-G990BXXSLIZH2/port/fops.c#L1740) only validates the preselected helper in this build and returns -1 when it is no longer allowed; it does not refresh the helper from the monitor thread's current mask. [`readiness_pin_passive_observer()`](../src/targets/r9q-G990BXXSLIZH2/port/fops.c#L1822) then assigns errno 19 (`ENODEV`) because no helper was selected, before attempting to pin the observer. Thus `waiter_core=4` in the failure log does not mean CPU4's affinity syscall failed. The readiness route unwound with `calls=0`, `success=0`, `step=36`, then the overlay handler ran. The owner-chain PI call returned 0. The final physical-read/write summary had `root=0`, `read_ok=0`, and `write_ok=0`; RMG Next surfaced generic code 255 at “Running kernel exploit.”

This run did not reproduce the prior kernel panic, and the boot ID remained `46351ffd-cfdb-4f46-9d72-ed4a60c512d4`. ADB remained shell UID 2000, SELinux Enforcing, and `/dev/ksu`, `/dev/ksud`, and KernelSU module entries were absent. This is consistent with the nonfatal observer-error path allowing the PI owner to return, but it does not prove that the two warning changes alone prevented the earlier panic: the artifact contains other current-worktree changes and the CPU placement/timing were not matched. The precise follow-up is to explain why the pre-CMP route saw `0x5f` while the monitor thread saw `0x3f`, and to review safe role validation/reselection at that live mask before any further phone run. See the [run summary](../build/pi-futex-v19-nonfatal-observer-20261208/run-summary.md), [RMG UI log](../build/pi-futex-v19-nonfatal-observer-20261208/rmg-run-result-ui.txt), [process ancestry trace](../build/pi-futex-v19-nonfatal-observer-20261208/rmgnext-process-ancestry.log), and [result screenshot](../build/pi-futex-v19-nonfatal-observer-20261208/rmgnext-run-result.png).


### V19 follow-up: live CPU mask and core_ctl changes (2026-12-08)

A second offline pass over the saved boundary snapshots found that the CPU placement state changed several times during this single attempt:

| Observation | Per-CPU core_ctl isolate state | Online minus isolated | Effective-affinity evidence |
| --- | --- | --- | --- |
| Before kernel-page preparation | CPUs 6 and 7 isolated | `0x3f` | Boundary thread was pinned to CPU5; no widened-mask read was logged here. |
| After page preparation and after route craft | CPUs 5 and 7 isolated | `0x5f` | The pre-CMP route selector independently read `online=0xff`, `isolated=0xa0`, `available=0x5f`; widening the route thread's affinity returned `0x5f`. |
| Pre-CMP affinity gate | No CPUs reported isolated | `0xff` | The gate widened affinity and read `0xff`; its fresh core_ctl read also reported `isolated=0`. |
| Passive monitor setup | No contemporaneous core_ctl snapshot | Unknown | The monitor's widened allowed affinity was `0x3f`, excluding its previously selected helper CPU6. |

The saved boundary snapshots report the same process cgroup path and cpuset values across these phases: root and top-app were `0-7`, while foreground was `0-2,4-7`. That foreground cpuset includes CPU6, so those recorded values alone do not account for the monitor's `0x3f` mask. The logs do not capture the monitor thread's own cgroup path or `Cpus_allowed_list` at the failure instant.

The mask change is therefore consistent with dynamic CPU placement/core_ctl state: `0x3f` matches the earlier snapshot where CPUs6 and7 were isolated, while `0x5f` matches the later snapshot where CPUs5 and7 were isolated. The intermediate pre-CMP gate saw all eight CPUs available. This is strong temporal correlation, not proof of what produced the monitor's mask, because core_ctl was not sampled alongside that monitor read; a thread-specific affinity/cgroup constraint is still possible.

The failure is role validation, not a failed CPU4 pin. The build assigned waiter CPU4, consumer CPU5, helper CPU6, and observer CPU0. With the monitor mask `0x3f`, CPU6 was unavailable, CPU4 was the waiter, and CPU5 was reserved as the consumer. There was no distinct CPU among the configured big-core helper candidates `{4,5,6}`. Under `RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER=1`, `readiness_select_passive_helper_core()` validates the preselected CPU6 and fails closed; the route then returns `ENODEV` before attempting the observer pin. This behavior matches the saved log.

The next useful diagnostic identified at this stage was to capture, in the monitor thread at the same instant, its affinity before and after widening, its `/proc/thread-self/cgroup` (or `/proc/self/task/<tid>/cgroup`), its `Cpus_allowed_list`, and the core_ctl global state. V20 later captured those values; the result and source comparison are documented below. Evidence from the earlier V19 run is in the [V19 UI log](../build/pi-futex-v19-nonfatal-observer-20261208/rmg-run-result-ui.txt), the [build flags](../build/pi-futex-v19-nonfatal-observer-20261208/build-flags.txt), and the [monitor affinity source](../src/targets/r9q-G990BXXSLIZH2/port/fops.c#L1740).

### Monitor-time placement snapshot added (source-only, 2026-12-08)

[fops.c](../src/targets/r9q-G990BXXSLIZH2/port/fops.c) now takes a monitor-thread placement snapshot immediately before and after the affinity-widening call. Each snapshot logs a monotonic timestamp, TID, current CPU, the thread's current sched_getaffinity() mask, its /proc/self/task/<tid>/cgroup entries, the Cpus_allowed and Cpus_allowed_list fields from that thread's status file, and parsed online/isolated/available masks from core_ctl global_state. File-read and parse errors are logged as diagnostic fields. The helper restores the caller's errno and does not change affinity, cgroups, or CPU policy.

This is a source-only edit. The V19 artifact and its recorded hash remain unchanged; this edit has not been compiled, imported into RMG Next, or run on the phone.

### Monitor-placement candidate compiled (2026-12-08)

The new logging code compiled successfully into an isolated AArch64 Android 30 artifact, 196,912 bytes, SHA-256 23024ad4321f257f90d31634074908db0438b3d27821cab91413e960a49cbc8e. The compiler reported 13 unused-code warnings and no errors; static inspection confirmed the monitor, cgroup, status, and core_ctl log tags are present. The captured V19 artifact remained unchanged. This candidate was subsequently imported and run once through RMG Next; see the result below. Its extra reads/logs may affect timing, and the build includes other pre-existing worktree changes. See the [build summary](../build/pi-futex-v20-monitor-placement-snapshot-20261208/build-summary.md) and [manifest](../build/pi-futex-v20-monitor-placement-snapshot-20261208/build-manifest.txt).

### V20 monitor-placement diagnostic run and source comparison (2026-12-08)

The exact-profile Shizuku run reached `FUTEX_CMP_REQUEUE_PI`, which returned `EDEADLK`. The pre-CMP gate passed with waiter CPU5/helper CPU6 under mask `0x7f`; by the monitor snapshot, CPUs6 and7 were isolated and the available mask was `0x3f`. The monitor's cgroup path did not change. Before widening, `sched_getaffinity()` reported `0x20`; after widening it reported `0x3f`, even though the thread's `/proc` status listed `Cpus_allowed=0xff` / `Cpus_allowed_list=0-7`. Adjacent core_ctl snapshots consistently showed online `0xff`, isolated `0xc0`, available `0x3f`.

The supplied Samsung scheduler source accounts for this: `sched_getaffinity()` subtracts `cpu_isolated_mask` from a userspace task's active CPU mask when `CONFIG_SCHED_WALT` is enabled. The observed `0xff - 0xc0 = 0x3f` exactly matches the monitor's effective affinity. `sched_isolate_cpu()` likewise computes available CPUs as online minus isolated; core_ctl uses it for CPU isolation. Thus the monitor-time exclusion is explained by dynamic core_ctl isolation rather than a different thread cgroup. The attempt's earlier snapshots show that the isolated set changed during the run, from CPU7 at the pre-CMP gate to CPUs6–7 at the monitor snapshot.

The monitor correctly rejected helper CPU6 and stopped the readiness route with `ENODEV` before any readiness call (`calls=0 success=0`, step 36). The overlay fallback ran, and the owner-chain lock returned 0. RMG Next displayed Failed/code 255 at “Running kernel exploit”; `root=0`, `read_ok=0`, `write_ok=0`, and KernelSU was not loaded. The boot ID did not change and there was no reboot. This explains the affinity discrepancy but does not explain `EDEADLK` or the historical V19 panic.

Comparison with V19 shows the same broad failure path: both runs selected helper CPU6, both observed the waiter in `futex_wait_queue_me` and owner in `rt_mutex_wait_proxy_lock` at CMP, both got `EDEADLK`, then stopped with `calls=0 success=0` and returned the owner lock normally. V19 used waiter CPU4 and V20 CPU5. The logged CMP-to-route-exit intervals were 151.755 ms and 148.763 ms, respectively; the individual trigger, handler, and route intervals were close. These different artifacts and placements are not a controlled timing comparison. V20's monitor-time core_ctl sample (isolated `0xc0`) directly explains its `0x3f` affinity; it supports, but cannot directly prove, that V19's matching monitor mask also came from CPUs6–7 being isolated at that instant. See the [side-by-side run analysis](../build/pi-futex-v20-monitor-placement-snapshot-20261208/run-summary.md#comparison-with-the-v19-nonfatal-observer-run), [V20 RMG UI log](../build/pi-futex-v20-monitor-placement-snapshot-20261208/rmg-run-result-ui.txt), and [result screenshot](../build/pi-futex-v20-monitor-placement-snapshot-20261208/rmgnext-run-result.png).

Source inspection also confirms that the current passive-observer selector does not reselect a helper when the preselected CPU is missing from the monitor's live mask. Under `RMG_DIAG_PI_DYNAMIC_ROUTE_HELPER`, [`readiness_select_passive_helper_core()`](../src/targets/r9q-G990BXXSLIZH2/port/fops.c#L1983) returns `-1`, and its caller reports `ENODEV`; the separate [`readiness_select_route_helper_core()`](../src/targets/r9q-G990BXXSLIZH2/port/fops.c#L1938) has an alternate-candidate scan, but this passive path does not use it. Build flags also disable the generic dynamic-big-role branch.

Read-only ADB validation on 2026-12-09 confirmed CPUs4–6 share `core_siblings_list=4-6`, cpufreq policy `4 5 6`, and capacity 828; CPU7 is separate with capacity 1024. The live core_ctl state had CPU4 isolated and CPU6 available, while V20's monitor snapshot had CPUs6–7 isolated and CPU4 available. So CPU4 is in the same helper tier as CPU6 and is eligible for the V20 mask/roles only when the fresh mask includes it. With waiter5/consumer5/observer0, CPU4 is a conditional V20 fallback; V19's waiter4/consumer5 under mask `0x3f` leaves no distinct candidate and should still stop. A correct fallback must exclude waiter, consumer, and observer, update the selected helper for later setup, and leave the same-sample core_ctl gate active. This validates candidate eligibility, not a successful exploit route. No code change was made during the V20 comparison; the later V21 source candidate is documented below. Detailed ADB values and the role-mask table are in the [V20 run summary](../build/pi-futex-v20-monitor-placement-snapshot-20261208/run-summary.md#cpu4-fallback-validation-read-only-2026-12-09). The earlier run evidence remains in the [RMG UI log](../build/pi-futex-v20-monitor-placement-snapshot-20261208/rmg-run-result-ui.txt) and [result screenshot](../build/pi-futex-v20-monitor-placement-snapshot-20261208/rmgnext-run-result.png).

### V21 guarded passive-helper refresh and one runtime attempt (2026-12-09)

The current source worktree now has a guarded fallback in [`readiness_select_passive_helper_core()`](../src/targets/r9q-G990BXXSLIZH2/port/fops.c#L1983). It retains a valid selected helper; otherwise it checks `{configured helper 6, 5, 4}` against the fresh effective affinity mask, rejecting the waiter, configured consumer, and observer CPUs. It atomically updates the selected helper for later setup, records the old/new roles and mask, and returns failure if no role fits. Review found that worker setup may refresh the choice after the monitor stores its predicted helper. The same-sample core_ctl gate now atomically reads the current selected helper and logs it alongside that prediction, so the gate checks the worker's selected CPU. Thus V20's mask `0x3f` with waiter/consumer5 can select CPU4; V19's waiter4/consumer5 still fails closed. If CPU4 is isolated at selection time, it is skipped.

The rebuilt Android 30 AArch64 artifact is 197,384 bytes, SHA-256 `aaa51e3d178d3fe7402e423a7ed5d4e59554f83cd9a1ed7449b857b7d1278b82`. The compiler emitted 13 unused-code warnings and no errors. ELF metadata and static string inspection confirmed the target architecture plus the live-mask refresh, current-helper gate, and fail-closed logs; source-level role-mask checks matched the V20, V19, and latest snapshot cases. The V20 artifact was not overwritten. RMG Next 0.13+local.af081c2 imported V21 by hash and ran it once over Shizuku. The monitor refreshed helper6 to CPU4 under allowed mask `0x3f`; the mmap helper then selected and pinned CPU4. The pre-CMP log did see the waiter in `futex_wait_queue_me` and the owner in `rt_mutex_wait_proxy_lock`; `FUTEX_CMP_REQUEUE_PI` returned `EDEADLK`. After SIGUSR1 and handler entry, the readiness monitor sampled the waiter runnable (`state=82`, `runnable=1`, `pselect_active=1`, WCHAN `0`), so the COW pre-guard reported `blocked=0` and the walk ended with `calls=0`. The app reported code 255; no root, CFI entry, or physical read/write occurred. The app prepared the KernelSU service but did not load it; `/dev/ksu` and `/dev/ksud` remained absent. The per-sample role gate correction was not exercised because the route stopped before that gate. The phone remained ADB-responsive with `sys.boot_completed=1`. See the [V21 run summary](../build/pi-futex-v21-passive-helper-live-refresh-20261209/v21-run-summary.md), [build summary](../build/pi-futex-v21-passive-helper-live-refresh-20261209/build-summary.md), [manifest](../build/pi-futex-v21-passive-helper-live-refresh-20261209/build-manifest.txt), and [source-input hashes](../build/pi-futex-v21-passive-helper-live-refresh-20261209/source-input-hashes.txt).

### V22 before-signal snapshot candidate and single runtime attempt (2026-12-09)

Source tracing found a blind interval in V21: `run_main_route_threads()` takes the post-CMP snapshot, waits 10 ms, then signals the waiter. The readiness monitor is created later inside the SIGUSR1 handler's readiness route, after route preparation. V21's recorded intervals were 10.903 ms from CMP return to `tgkill`, 118 µs to handler entry, 702 µs to route entry, and 235.741 ms for the full route; pselect itself lasted 1.369 ms. The post-CMP snapshot still showed the waiter in `futex_wait_queue_me` and owner in `rt_mutex_wait_proxy_lock`. The later readiness monitor sampled the waiter as runnable (`state=82`, ASCII `R`, WCHAN `0`), but the V21 log could not locate the transition within the unsampled interval.

V22 adds the existing PI-cycle snapshot helper after the 10 ms pause and immediately before SIGUSR1, capturing both waiter and owner syscall/WCHAN plus futex words at that boundary. It leaves the 10 ms delay, route, guards, and safety stop unchanged. The 197,400-byte Android 30 AArch64 artifact was built with NDK r27c, has SHA-256 `22fa7d7af12a424af6d3d0c05eeeb52f73cf67b294280a540befd9e8444e4df0`, and retains the no-CFI/no-physical-RW/no-root diagnostic flags. It was copied to the phone with a matching hash.

RMG Next 0.13+local.af081c2 ran V22 once over Shizuku at approximately 12:59:49–13:01:49 CET. Immediately before `tgkill(SIGUSR1)`, the new snapshot still showed waiter TID 15549 in syscall 98 / `FUTEX_WAIT_REQUEUE_PI` with WCHAN `futex_wait_queue_me`; owner TID 15550 remained in `FUTEX_LOCK_PI` with WCHAN `rt_mutex_wait_proxy_lock`. `FUTEX_CMP_REQUEUE_PI` returned `EDEADLK` (errno 35), and the post-CMP and pre-signal futex words matched. This rules out a transition during the existing 10 ms delay.

The signal handler began 115 µs after `tgkill` started and 103 µs after it returned; readiness-route entry followed 1.038 ms later. At handler entry, `handler_waiter_returned=0`, meaning the waiter thread had not yet set its post-futex-return flag; `handler_ghost_armed=1`. The first readiness sample was 121.401 ms after route entry. All 28 samples reported task state `82` / `R`, the active WCHAN sample was `0`, and the summary reported `blocked_samples=0`. `pselect` returned 100 in 1.297 ms, but the readiness pre-guard had `calls=0`, `success=0`, and `route_signal=0`; the COW walk made zero calls. The canary showed no mutation or fops change.

The route intentionally stopped with diagnostic `step=42` before CFI; physical read/write and root continuation were disabled. RMG Next reported a generic code 255 after one failed independent attempt. The KernelSU service was downloaded and verified but not loaded. ADB remained connected, `sys.boot_completed=1`, the boot ID was unchanged, and `/dev/ksu`, `/dev/ksud`, and `/proc/ksu` were absent. The waiter syscall later returned `ETIMEDOUT` (errno 110); the route-sanitize PI lock also timed out and its unlock returned `EPERM` (errno 1), which is recorded as an observation rather than a proven cause.

The source trace now gives a likely explanation for these observations. RMG's waiter holds `f_pi_chain` while awaiting requeue; the owner holds `f_pi_target` and blocks trying to take `f_pi_chain`. The supplied baseline `futex_requeue()` attempts a proxy lock for the waiter and, when that detects a deadlock, clears the temporary PI-state reference and exits before moving the waiter to the target futex. That matches V22's `EDEADLK` result and the unchanged waiter/owner states at the pre-signal sample.

In that baseline, a signal before requeue is handled by removing the waiter from the original futex queue and returning `-ERESTARTNOINTR`. The included futex signal-restart selftest describes the pre-requeue signal as restarting the syscall; a post-requeue signal follows a different `EWOULDBLOCK` path. RMG runs its SIGUSR1 readiness route inside the waiter's handler, while the `waiter_futex_returned` flag is set only after the wrapper returns to user space. Thus `handler_waiter_returned=0` and task state `R` during the handler are expected in the signal-before-requeue path and do not prove queue membership. The eventual timeout fits a restarted wait, but the log alone does not establish that restart sequence.

The source provenance matches the earlier archive audit: the baseline and SLIZH2 delta tar hashes match [`source-file-hashes.txt`](../build/source-audit-20261208/source-file-hashes.txt). That audit records Samsung's instruction to use the `G990BXXUGIYJ1` base, the base Makefile's 5.4.289 version, and that the delta contains no futex or rt-mutex replacements. The Samsung-vs-upstream comparison above found the audited PI functions byte-for-byte identical to Linux v5.4.289. This is strong evidence for the supplied Samsung base-plus-delta source; the running kernel image itself was not compared byte-for-byte.

V22's observed readiness pre-guard failed because all 28 samples were `R`, so the waiter-target monitor did not count a blocked sample or make a scheduler call. V23 later showed this was schedule-sensitive: removing only the 75 µs helper delay restored a `D`-state sample during pselect and passed the pre-guard. Keep the final readiness gate at [`fops.c`](../src/targets/r9q-G990BXXSLIZH2/port/fops.c#L6045) intact; it requires a valid overlay and consumer calls/success. See the [V22 run summary](../build/pi-futex-v22-pre-signal-owner-snapshot-20261209/run-v22-pre-signal-20261209/run-summary.md), [V23 run summary](../build/pi-futex-v23-cow-lockheadstart-20261209/run-20261209/run-summary.md), and the controlled comparison below.

### Earlier PI-owner-target diagnostic (2026-11-28)

This monitor mode has already been tried once on the phone in [`pi-owner-target-sleepstate`](../build/pi-owner-target-sleepstate-20261128/build-flags.txt), using artifact SHA-256 `FA1C5B6C2C18D669A2BB7062253245069C440F723E937D2FC0EE7E4AB7B515CC`. It set `RMG_DIAG_PI_OWNER_TARGET=1`, which changes the monitor target from the waiter to `pi_owner_tid` and allows owner states `S` or `D` during the pselect window. Its durable record shows owner TID 32130 / waiter TID 32129, five monitor polls ending in state `83` (`S`), one owner-target scheduler call with `set_ret=0`, successful `mprotect`, and `overlay_ok=1`. The route still ended with `readiness-route-signal=0` and the stop-before-CFI status 42. The owner-chain lock later returned, but the checkpoint does not record the final `blocked/calls/success` tuple, so it cannot identify which readiness term failed.

The same source shows that the separate consumer thread continues to use `waiter_tid` ([`consumer_thread()`](../src/targets/r9q-G990BXXSLIZH2/port/main.c#L1793)); owner-target mode changes the monitor/scheduler target, not that consumer target. Thus there are two different task roles in this route, and the old checkpoint is insufficient to say whether the failure came from the owner sleep gate or the consumer's waiter calls. Do not repeat owner-target mode unchanged. The [checkpoint log](../build/pi-owner-target-sleepstate-20261128/rmg-pi-owner-target-checkpoint-attempt1.log) and [build flags](../build/pi-owner-target-sleepstate-20261128/build-flags.txt) preserve the prior evidence.

## COW fault and monitor-state mismatch

V22's logs identify the `readiness-cow` / `readiness-pselect` path. It prepares a private `memfd` mapping for the fdset, prefaults the file-backed page, then calls `readiness_pselect_asm()` with `PSELECT_ROUTE_NFDS=320` and a write-readiness bitmap. The ready descriptors carry the fake task, lock, and priority words; this is a ready-fd spray, not the separate legacy empty-pipe route. Therefore V22's pselect return of `100` in `1.297 ms` is in-range and consistent with 100 ready descriptors. The earlier owner-target build's return of `97` is similarly plausible.

The readiness route's source comment expects pselect's copyout to the private fdset to take a blocked COW fault while the deep pselect stack remains live. The V22 evidence confirms that COW occurred: pagemap changed from file-backed before pselect to anonymous afterward, and smaps showed a 4-KiB private-dirty increase. However, the monitor sampled the waiter in state `R` on all 28 polls while `pselect_active=1`; there were no blocked samples. The default waiter-target profile only accepts `D`, so it made no scheduler call and `calls=0 success=0`; the pre-guard stopped at `blocked=0`. The unresolved problem is that the COW page fault completed without the expected uninterruptible wait.

The earlier `RMG_DIAG_PI_OWNER_TARGET=1` run does not settle the waiter-gate question. It sampled the owner in state `S` and recorded an owner-target scheduler call returning 0 with `overlay_ok=1`. Its `readiness-route-signal=0` checkpoint was written after the stop-before-CFI safety guard cleared that signal; the saved checkpoint has no pre-guard tuple, so it cannot establish whether the readiness gate passed. V23 provides a controlled follow-up: compared with V22, only `RMG_DIAG_COW_MPROTECT_DELAY_USEC` changed (75 to 0). The no-delay run started mprotect 49 µs before pselect, sampled the waiter in `D` with `pselect_active=1`, read WCHAN `do_page_fault` 23 µs later, and recorded one blocked poll among nine. Its pre-guard tuple was `blocked=1 overlay=1 calls=1 success=1 route_signal=1`; the ashmem fops pointer and all five checked slots then matched. V22 instead began mprotect 26 µs after pselect and completed that first call 10 µs before pselect returned, with zero blocked polls among 28. This timing contrast strongly supports a helper/pselect phase mismatch as the cause of V22's missing waitpoint. It does not show whether V22's individual fault used the speculative path, despite runtime `CONFIG_SPECULATIVE_PAGE_FAULT=y`. V23 still stopped at step 42 before CFI, physical read/write, or root continuation; KernelSU was not loaded. Preserve that boundary. The next useful work is read-only post-reboot health verification and source review of the fault/retained-page cleanup before any broader route is considered. See the [V23 run summary](../build/pi-futex-v23-cow-lockheadstart-20261209/run-20261209/run-summary.md).

### V23 no-delay COW lock-headstart follow-up (2026-12-09)

V23 is the controlled follow-up to the unresolved V22 monitor-state observation above. The only build-flag change was `RMG_DIAG_COW_MPROTECT_DELAY_USEC=75` to `=0`; source/header inputs were identical. In V22, pselect began at 76755971322 µs, the first mprotect began 26 µs later and ended at 76755972609 µs, and pselect returned at 76755972619 µs. No waiter sample entered `D` during 28 polls. In V23, mprotect began at 81720469229 µs and pselect at 81720469278 µs, placing the helper 49 µs ahead. Poll 9 sampled waiter state `D` at 81720469714 µs; WCHAN was `do_page_fault` 23 µs later. Pagemap changed from file-backed to anonymous, smaps private-dirty rose by 4 KiB, and the pre-guard tuple was `blocked=1 overlay=1 calls=1 success=1 route_signal=1`. The fops pointer readback matched and all five slot checks passed.

This timing contrast strongly supports a helper/pselect phase mismatch as the reason V22 missed the blocked waitpoint. It does not establish whether V22's specific COW was completed by the speculative page-fault path; the running kernel reports `CONFIG_SPECULATIVE_PAGE_FAULT=y`, while V23's WCHAN confirms the slow page-fault path was reached under the no-delay schedule. V23 deliberately stopped at step 42 before CFI, physical read/write, or root continuation, so it did not load KernelSU or create `/dev/ksu`. See the [V23 run summary](../build/pi-futex-v23-cow-lockheadstart-20261209/run-20261209/run-summary.md), [captured result screen](../build/pi-futex-v23-cow-lockheadstart-20261209/run-20261209/result-screen.png), and [build summary](../build/pi-futex-v23-cow-lockheadstart-20261209/build-summary.md).

The first post-reboot ADB checks did not rediscover the phone, but it later reappeared as `RFCT415LBWR`. Read-only verification found `sys.boot_completed=1`, a changed boot ID (`46351ffd-cfdb-4f46-9d72-ed4a60c512d4` to `51649462-d60d-4012-a8b3-e3f7f876e0b8`), the expected Android 16 fingerprint and API 36, kernel `5.4.289-qgki-32192773-abG990BXXSLIZH2`, shell UID 2000, low-power mode 0, and absent `/dev/ksu`, `/dev/ksud`, and `/proc/ksu`. The retained-page reboot recovery is therefore verified. Do not treat RMG's generic code 255 as an exploit crash; this run reached the explicit guarded stop. Keep physical read/write and root disabled in any next stage.
### Read-only next-stage boundary review (2026-12-09)

Source review confirms V23's step-42 branch is the actual stop before `try_cfi_stage()`. With the diagnostic-only flags, a successful trigger/readback is evidence only and does not authorize CFI. The `RMG_DIAG_CFI_ONLY` path is not a read-only test by itself: it can pass the CFI gate and `try_cfi_stage()` issues `configfs_write_once()` with `CFI_FRIENDLY_CONFIGFS_BIN_WRITE_OK`, then verifies the readback. The `RMG_DIAG_CFI_FOPS_READBACK_STOP` branch is a later stop: it checks post-write fops slots and exits before pipe preparation and root installation. Thus even that bounded next phase performs a kernel-facing configfs write and may fail or crash; it must not be described as a read-only validation. Relevant source: [`fops.c` CFI gate and step-42 stop](../src/targets/r9q-G990BXXSLIZH2/port/fops.c#L6097), [`try_cfi_stage()` and configfs write](../src/targets/r9q-G990BXXSLIZH2/port/fops.c#L6546), [post-write stop](../src/targets/r9q-G990BXXSLIZH2/port/fops.c#L6673), and [backing keeper](../src/targets/r9q-G990BXXSLIZH2/port/main.c#L2928).

The V23 run reached the backing-retention path; its detached keeper holds pages until reboot. The phone later reappeared as `RFCT415LBWR` and passed a read-only clean-boot check: `sys.boot_completed=1`, changed boot ID `46351ffd-cfdb-4f46-9d72-ed4a60c512d4` → `51649462-d60d-4012-a8b3-e3f7f876e0b8`, expected Android 16 fingerprint/API 36 and kernel `5.4.289-qgki-32192773-abG990BXXSLIZH2`, shell UID 2000, `low_power=0`, and absent `/dev/ksu`, `/dev/ksud`, `/proc/ksu`. See the [post-reboot health record](../build/pi-futex-v23-cow-lockheadstart-20261209/run-20261209/device-health-post-reboot.txt). No CFI follow-on was built or run in this review. A bounded CFI-write/readback-stop would still perform a kernel-facing configfs write; keep pipe physical read/write and root continuation disabled unless separately authorized.
### V24 readiness-gate miss after COW (2026-12-09)

V24 reached the same zero-delay mprotect-to-pselect phase used by V23, but it was not a controlled CFI-only change. The hashed source/header inputs match; the build scripts and compile flags differ. Comparing the V23 and V24 flag files finds 32 differing compile definitions, including CFI gate settings, CPU roles, placement policy, observer choice, and trace instrumentation.

| Observation | V23 | V24 |
| --- | --- | --- |
| COW fdset transition | File-backed to anonymous; private-dirty +4 KiB | File-backed to anonymous; private-dirty +4 KiB |
| mprotect lead over pselect | 49 µs | About 50 µs |
| pselect duration | 2.925 ms | 1.197 ms |
| Compile-time waiter/helper/consumer CPUs | 0/4/5 | 5/6/4 |
| Readiness monitor | One blocked sample in nine polls; waiter reached D / do_page_fault | 95 polls, zero blocked samples; passive observer saw S (82) in all 22 active-window samples |
| Pre-guard route tuple | blocked=1 overlay=1 calls=1 success=1 route_signal=1 | blocked=0 overlay=1 calls=0 success=0 route_signal=0 |
| Canary/fops evidence | fops pointer matched; all five expected slots passed | Canary scan complete and unchanged; fops=0 slots=0 |
| Stop | Intentional step-42 stop before CFI | Step-43 CFI gate failure before try_cfi_stage() |

The phase lead is nearly identical, but V24’s pselect window is about 1.7 ms shorter. Its CPU-role assignments and strict/dynamic placement settings also differ, as do monitor and trace flags. These differences are plausible contributors to the missing blocked sample, but this pair of runs cannot isolate which one mattered. In particular, it does not support attributing the V24 miss to the CFI enablement alone.

The V24 trace includes readiness-trigger-cfi-only-gate pass=0 followed by readiness-cow cfi miss step=43. No configfs CFI write or post-write readback occurred, so this run gives no evidence about whether that write works. It also did not reach pipe preparation, physical read/write, root continuation, or KernelSU loading.

A better controlled follow-up is to keep V23’s placement, role, and observation settings while enabling only the compile-time settings required for the guarded CFI write/readback stop. That should answer whether the route can again pass its readiness gate before the CFI stage is attempted. The next comparison must still treat a successful gate as a kernel-facing CFI write attempt, not a read-only check.

The generic “Test this phone” check was started separately before V24 and was interrupted by a reboot from boot ID 51649462-d60d-4012-a8b3-e3f7f876e0b8 to 00ba8663-9fcc-4da4-84e3-b375a7321ffd; the latter boot reported kernel_panic,bug. The V24 payload started and completed on boot 00ba8663-9fcc-4da4-84e3-b375a7321ffd, so the generic-check reboot is not attributable to V24. A later cleanup reboot moved to a9fbf183-8ca7-4f24-ae19-3a175c03fb51 with reason reboot,shell; Android completed boot with the expected firmware/kernel, shell UID 2000, and no /dev/ksu, /dev/ksud, or /proc/ksu.

See the [full run summary](../build/pi-futex-v24-cfi-write-readback-stop-20261209/run-summary.md), [native payload output](../build/pi-futex-v24-cfi-write-readback-stop-20261209/v24-payload-output.log), and [post-reboot health evidence](../build/pi-futex-v24-cfi-write-readback-stop-20261209/v24-post-reboot-health.txt).

### V25 reaches the CFI readback stop; post-write llseek comparison is stale (2026-12-09)

V25 kept V23's zero mprotect delay and configured waiter/helper/consumer CPUs 0/4/5 while satisfying the source guards for the CFI-only stage. Its effective placement/observation differed in places from those configured roles, so treat this as a successful readiness repetition rather than proof that CPU placement is fully deterministic. The decisive gate evidence was `blocked=1 overlay=1 calls=1 success=1 route_signal=1`; the CFI-only gate then passed with the canary complete and unchanged and all pre-write fops checks passing.

The completed attempt returned 35 bytes from the configfs write and 35 bytes from its data readback. The zero-valued `flush` readback matched. The final slot check reported mask `0x02`, identifying the `llseek` slot at index 1. In `try_cfi_stage()`, however, `repair_fake_fops_llseek()` writes `NOOP_LLSEEK_CFI` into that slot before the post-write check. The shared `try_fake_fops_slots_readback()` still uses `canon_addr(ASHMEM_MISC_FOPS)` as its expected `llseek` value for every phase. The run observed `ffffffc01184b648`, equal to `KIMAGE_TEXT_BASE ffffffc010120000 + NOOP_LLSEEK_CFI_OFF 0x0172b648`; the stale pre-write expectation was `ffffffc012d929d8`. The other four slots passed. The payload's step-47/status-1 exit and RMG's code 255 therefore reflect the checker rejecting the intentional callback replacement, not a crash or a failed configfs readback.

The source correction parameterizes the expected `llseek` value by phase: pre-write checks retain the `ASHMEM_MISC_FOPS` expectation and the post-write check expects `NOOP_LLSEEK_CFI`. The post-write stop remains before pipe preparation, physical read/write, and root. V25 did not reach those later stages and did not load KernelSU. The post-run cleanup reboot was verified healthy on boot ID `2ec17631-a709-4778-9765-8b14637089f3`; the expected Android 16 fingerprint/kernel remained, shell UID was 2000, and KernelSU device/proc nodes were absent. See the [V25 run summary](../build/pi-futex-v25-v23-role-match-cfi-readback-stop-20261209/run-summary.md), [native output](../build/pi-futex-v25-v23-role-match-cfi-readback-stop-20261209/v25-rerun-payload-output.log), and [health record](../build/pi-futex-v25-v23-role-match-cfi-readback-stop-20261209/v25-post-reboot-health.txt).

That source-only correction was built and run once as V26. `try_fake_fops_slots_readback()` receives the expected `llseek` callback; pre-write callers pass `ASHMEM_MISC_FOPS`, while the post-write verifier passes `NOOP_LLSEEK_CFI`. The AArch64 build completed with 13 warnings and no errors (206,376 bytes; SHA-256 `5c1c8b2c85c1026b0d95cdd33bea9b020f4d540a3466b518594e65ae1aea580c`). The readiness gate passed; the configfs write/read returned 35 bytes each, the flush readback matched, and all five post-write slots passed (`mismatch_mask=0`). The run stopped at step 46 before pipe preparation, physical read/write, and root. RMG Next's code 255 reflects that intentional stop; the phone did not crash. After a cleanup reboot the expected firmware/kernel returned, shell UID remained 2000, and KernelSU nodes were absent. See the [V26 run summary](../build/pi-futex-v26-v25-postwrite-llseek-aware-cfi-readback-stop-20261209/run-summary.md), [payload log](../build/pi-futex-v26-v25-postwrite-llseek-aware-cfi-readback-stop-20261209/v26-rmg-run-log.txt), and [post-reboot health](../build/pi-futex-v26-v25-postwrite-llseek-aware-cfi-readback-stop-20261209/v26-post-reboot-health.txt).

The next bounded candidate, V27, adds the post-CFI pipe marker-correlation diagnostic while keeping the scratch physical read/write proof and root disabled. Source review shows the generic `PIPE_AFTER_CFI_CONTINUE` path proceeds into `install_pipe_physrw()` and can reach the scratch write proof; V27 does not set that flag. Its dedicated `PIPE_RECLAIM_AFTER_CFI_ONLY` path fills ordinary pipe buffers with markers and uses the established kernel-read path to verify that a candidate pipe page contains its marker, then stops. This adds memory-allocation and kernel-memory-read risk. A compile guard initially prevented retaining pre-write fops checks with this stop; the guard now accepts the explicit pipe-correlation-only mode under the existing no-physical-RW/no-root requirements. V27 built successfully with 14 warnings and no errors, size 206,248 bytes, SHA-256 `5071823269049673544e7e3f8609db27f5213ca66faeaf43afb5a53a263fca16`.

One RMG Next attempt passed the readiness CFI gate, completed the 35-byte configfs write/readback, and passed all five post-write fops checks. The pipe candidate-cache gate passed. At 672 pipes, the correlation routine matched marker `524d475000000296` at index 661 (`read=8/0`), then stopped at step 44. The native summary reports `done=0 root=0`, `read_ok=0 write_ok=0`, and `rw64=0/0`; the scratch proof and root continuation were disabled, so the positive marker match does not establish physical read/write or rooting. RMG Next's code 255 is its wrapper result for the payload's intentional diagnostic stop, not evidence of a crash. A cleanup reboot changed boot ID from `ccc1d890-9e90-4cf3-a00b-fcd52487db0f` to `7bd89620-de9d-4e03-bcff-08fdeef7f8a4`; Android completed boot on the expected firmware/kernel, shell UID remained 2000, and the KernelSU paths were absent. See the [V27 run summary](../build/pi-futex-v27-v26-pipe-correlation-only-20261209/run-summary.md), [build summary](../build/pi-futex-v27-v26-pipe-correlation-only-20261209/build-summary.md), [pipe checkpoint](../build/pi-futex-v27-v26-pipe-correlation-only-20261209/v27-rmg-pipe-oracle-checkpoint.log), and [post-reboot health record](../build/pi-futex-v27-v26-pipe-correlation-only-20261209/v27-post-reboot-health.txt).

A source audit of the next stage found that the existing pipe physrw proof writes into the candidate mm-slab tail, then attempts to restore it. The helper temporarily rewrites the selected kernel `pipe_buffer` descriptor for a read or write, but ignores the return from restoring that descriptor and does not verify its saved fields afterward. Therefore the next step is not to enable the data-write proof directly: first harden descriptor installation/restoration, then add a bounded pipe-read-only probe that reads and compares the scratch preimage and stops before any scratch-data write or root continuation. See the [V27 next-stage review](SM-G990B-G990BXXSLIZH2-V27-Next-Stage-Review.md).
### 2026-12-09: V28 pass-55 stop and V29 bounded collector

V28 run 2 ended at `mmcollect-memfd-ready` for scan attempt 55 and recorded no child-reaped result. The V28 build used `RMG_DIAG_CONTROLLED_MM_TIMING_TRACE=1`; `common.h` rejects combining this with the active trace because the latter changes child-wait behavior. The active branch polls `waitpid(..., WNOHANG)` and applies `RMG_DIAG_MM_CHILD_TIMEOUT_MS`; the timing-only branch blocks in `waitpid(..., 0)`. The checkpoint cannot distinguish a child stuck in collision scanning from a child that was simply slow when the RMG helper ended.

V29 isolated the collector in `RMG_DIAG_CONTROLLED_MM=1`, enabled durable checkpoints, and set a 10-second child bound. It completed 82 scan attempts, recorded 85 child reaps, reached `mmcollect-scan-end a=4 b=1`, and recorded `mmcollect-done a=1`. One tracked group reached 34/34 objects. The 10-second timeout did not trigger. RMG Next's code 255 screen is not evidence that the collector failed: this mode deliberately stops after the collector and returns 42 from `main.c` before FOPS/CFI/root. No KernelSU node appeared, and the boot ID did not change.

The mm-slab sample changed from 442 to 476 active objects after closing the selected target descriptors. The difference equals one slab's 34 objects, but current evidence cannot separate delayed slab reclamation from unrelated tasks. Inspect this read-only before building another route. Keep CFI disabled while doing so.

See [V29's source/configuration and result](SM-G990B-G990BXXSLIZH2-V29-20261209.md), its [durable checkpoint](../build/pi-futex-v29-mmcollect-timeout-20261209/v29-device-checkpoint.log), and its [RMG result screenshot](../build/pi-futex-v29-mmcollect-timeout-20261209/v29-result.png).

### V30 controlled-mm resource counters and rebooted idle control (2026-12-09)

The V30 artifact was built from the same collector-only route with resource snapshots enabled at `mmcollect-resource-before`, `mmcollect-resource-after-scan`, and `mmcollect-resource-after-close`. It recorded 121 child reaps, no timeout, five candidate groups, 117 occupancy slots, and one complete 34-object group. `mmcollect-scan-end a=5 b=1` and `mmcollect-done a=1 b=0` recorded collector success. The payload returned 42 by design before FOPS/CFI, pipe physical read/write, root, or KernelSU.

Before collection, the process snapshot was 819 numeric `/proc` entries, the payload had 3 open FDs, and `mm_struct` had 476 active objects in 14 slabs. After scanning, these were 814, 37, and 510 / 15 slabs. The collector retained 34 selected descriptors, closed all 34 with zero errors, and the payload FD count returned to 3. The `mm_struct` count remained 510 after close. Thus the counter excludes an unclosed payload FD as the explanation; it cannot identify another reference or unrelated task allocation.

All 11 samples in the five-minute post-run watch stayed at 510 / 15 slabs on boot `893839d2-e033-4320-8c84-fffc1b6792f3`. The rebooted idle control changed to boot `2af6b85c-ab8f-4a51-a138-b46b919b8637`: an early reading was 340 / 10 slabs, startup raised it to 408 / 12 slabs, then all 11 samples from 23:53:25 to 23:58:28 stayed at 408. This is useful negative-control evidence after startup, not proof that the two runs had identical background activity.

The source model matters to interpreting this. The target delta's `proc_mem_open()` holds an `mm_count` reference with `mmgrab()` and `mem_release()` drops it with `mmdrop()`. In the supplied 5.4.289 baseline, ordinary final `mmdrop()` calls `__mmdrop()` synchronously; that function calls `free_mm()`. The target delta does not include the baseline release files, so treat this as an inference from the package's documented baseline-plus-delta layout. The five-minute persistence therefore points to another outstanding reference or unrelated live allocations; it is not evidence of a delayed ordinary final `mmdrop()` by itself.

The new diagnostic answers whether the payload left its own selected proc-mem descriptors open: it did not. Source review found that `clone_leak_child()` uses `clone(SIGCHLD)` without `CLONE_FILES`, and the parent reaps each child before the next scan pass; inherited child copies of the descriptors therefore close before the parent's final close loop. In the supplied 5.4.289 baseline, ordinary user-process `fput()` queues `__fput()` on the current task's work list, with delayed-work fallback if queuing fails. `__fput()` invokes the file release callback; the target delta's `mem_release()` then calls `mmdrop()`, whose final-reference path is synchronous in the supplied baseline. The target delta omits the baseline `file_table.c`, `fork.c`, and scheduler/mm header, so this is a source-layout inference. The review found no obvious userspace FD leak or generic multi-minute final-release delay, but another reference or unrelated allocated tasks remain possible.

V31 implements that next collector-only measurement and is built with per-close slab snapshots, descriptor index, close result, and `errno`. Its verified artifact is copied to the phone's Download folder; the run is pending because the VNC viewer presented an unencrypted-session warning. No later exploit stage is enabled. See the [V30 report](SM-G990B-G990BXXSLIZH2-V30-20261209.md), [full local checkpoint](../build/pi-futex-v30-mm-resource-counts-20261209/run-20261209/v30-rmg-pipe-oracle-checkpoint.log), [post-run watch](../build/pi-futex-v30-mm-resource-counts-20261209/run-20261209/v30-mm-slab-watch-5min.txt), [idle-control watch](../build/pi-futex-v30-mm-resource-counts-20261209/run-20261209/v30-idle-control-after-reboot-5min.txt), and [RMG result screenshot](../build/pi-futex-v30-mm-resource-counts-20261209/run-20261209/v30-result.png).
