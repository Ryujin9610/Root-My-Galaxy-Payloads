# SM-G990B V79 launch checks and Kernel-Check panic (2026-12-14)

## Summary

V79 was imported into RMG Next as a root-disabled cache/marker diagnostic. An
earlier post-reboot UI action launched the separate built-in **Test this
phone** / CVE-2026-43499 check and was followed by `kernel_panic,bug`; that
historical event was not a V79 run. Later, one explicit Device-tier run did
use V79 and failed at its CFI write stage with `EINVAL`, before physical
read/write or Android root. Because this build has root continuation disabled,
it cannot load KernelSU. The later V79 attempt did not panic; after the
payload's retained-page warning, an ADB reboot completed on the expected
firmware and kernel. Neither event wrote a partition or installed a user
KernelSU module.

## Earlier successful module insertion

The project already has a separate Dec 13 result that reached temporary UID 0
and inserted `kernelsu` into `/proc/modules` (RMG history ID
`166cc33b-5ffa-4cb7-9974-eb662f411fdb`). That run did not create `/dev/ksu` or
`/proc/ksu`; the control handoff returned `EINVAL`, and the manager did not
recognize a working driver. So the unresolved goal is KernelSU initialization
and control registration, not proving that module insertion can happen at
least once. See the [KernelSU control-path audit](SM-G990B-G990BXXSLIZH2-kernelsu-control-path-audit-20261210.md#2026-12-13-rmg-next-service-cache-check).

## V79 artifact and app state

- Target: Galaxy S21 FE SM-G990B, Android 16, firmware
  `G990BXXSLIZH2`, kernel
  `5.4.289-qgki-32192773-abG990BXXSLIZH2`.
- RMG Next: `0.13+local.af081c2 (29302758)`.
- V79 artifact:
  `build/pipe-cache-marker-root-disabled-v79-20261214/cve-2026-43499-app.so`
- Size: 197,168 bytes.
- SHA-256: `0dd8e27f2c195313414b554dea75554c72efe1c73c77c239cfc06f087be2c88f`.
- Source HEAD: `bc776f6616f954efcbb5ec27c03d137b996c23af`.
- Working source diff SHA-256:
  `9045bfa63af514afa45f6842d824be95c042b84842b6f356b6324a74b49b2566`.

V79 has `PIPE_AFTER_CFI=1`, `PIPE_AFTER_CFI_CONTINUE=0`,
`PIPE_PHYSRW_ONLY=1`, and `PIPE_ROOT_CONTINUE_EXPERIMENTAL=0`. It stops before
scratch physical read/write, Android root, and KernelSU loading. It therefore
cannot satisfy the current module-load goal. It still enters the CFI/PI route
that requires a separate source fix before another device run.

At the earlier 07:20 import check, RMG Next Settings showed V79 as the selected
local payload. However, the staged file `/data/local/tmp/rmgnext-shizuku-payload` remained the V78 artifact
(200,016 bytes, SHA-256
`83b50360644496f787979305bacec864db532364f2d5eb1af3e981769f2dba20`, mtime
06:17 on the phone). RMG Next's run-history screen still showed 66 entries,
with the newest at 06:32:40. No run record for V79 was created.

## Kernel panic evidence

For attribution, the installed RMG Next base APK was pulled read-only
(SHA-256 `8efd639c48c5be37e187c726bfc09bee848aa50b17feb4567bbc36eb4fa6c308`).
It contains `lib/arm64-v8a/libpoc64.so` (11,032 bytes; SHA-256
`cc1428a5b30266c39e43e12272a987d9d197bc06e31254f97d2c88f382c60fa1`),
matching the kernel log's `Comm: libpoc64.so` name. This supports the separate
built-in-test attribution alongside the UI and staging evidence; a process
name alone is not proof of the mapped library path.

The saved prior-boot log reports:

```text
kernel BUG at kernel/locking/rtmutex_common.h:60!
Internal error: Oops - BUG: 0 [#1] PREEMPT SMP
CPU: 4 PID: 16807 Comm: libpoc64.so
pc : rt_mutex_adjust_prio_chain+0x878/0x890
Call trace:
  rt_mutex_adjust_prio_chain+0x878/0x890
  task_blocks_on_rt_mutex+0x280/0x330
  __rt_mutex_start_proxy_lock+0x4c/0x70
  futex_lock_pi+0x574/0x7b0
  do_futex+0xb4/0x1ac
  __arm64_sys_futex+0xc8/0x16c
```

The supplied matching 5.4.289 source identifies line 60 as
`BUG_ON(w->lock != lock)` in `rt_mutex_top_waiter()`. This is a software
invariant assertion while inspecting the top waiter of an rt-mutex; it is not
a NULL-pointer data-abort report. The trace places the assertion in PI-futex
proxy-lock setup/cleanup, but does not reveal which userspace operation first
created the inconsistent waiter state.

## State after the earlier built-in-test panic

After the reboot, read-only ADB checks reported boot ID
`0991d7b1-f327-4d4c-8381-b5bb3a9ae8a7`, `sys.boot_completed=1`,
`sys.boot.reason=kernel_panic,bug`, SELinux `Enforcing`, and the expected
Android 16 fingerprint. `/dev/ksu`, `/dev/ksud`, `/proc/ksu`,
`/sys/class/misc/ksu`, and `/sys/module/kernelsu` were absent. `su` was not
available to the shell. Shizuku was stopped after reboot.

The full bug report and its extracted prior-boot log remain local and are not
committed because the report contains unrelated phone data. The relevant
kernel trace is preserved above. RMG Next UI captures remain in the local
build directory.

## Later V79 run after the helper CFI-fix install (22:00–22:03 CET)

RMG Next `0.13+local.7e54c39` (`versionCode=30054916`) was installed with the
new DirtyFrag helper CFI-anchor fix. After an ADB reboot, I selected the exact
SM-G990B / kernel 5.4.289 **Device** profile. The run record is
`a7a17fa3-2249-4956-9f88-70d95a614e73`, source catalog commit
`292992e53b53bca82d939df5e24fd239ca4deb4f`; it used Shizuku transport and
KernelSU v3.3.0 was already installed as the manager.

The run log and read-only app-private file hash identify the selected local
payload as V79: `files/local-payload/local-exploit.so` is 197,168 bytes with
SHA-256
`0dd8e27f2c195313414b554dea75554c72efe1c73c77c239cfc06f087be2c88f`,
matching the V79 artifact above. This was the root-disabled cache/marker
diagnostic, not a root-capable build and not the built-in phone test.

The 214.3-second run ended Failed at `Running kernel exploit` with payload
code 255. Its relevant log excerpt is:

```text
[*] readiness-cow walk attempt=1/3 calls=0 success=0
[*] readiness-cow cfi miss attempt=1/3 step=33 errno=0
[*] readiness-cow walk attempt=2/3 calls=1 success=1
[*] canary[after-pselect] ... changed_chunks=0 ... fops=0 ... mutated=0
[-] canary[after-pselect] peek incomplete: negative result does not cover the full reclaim stream
[*] fops probe: open fd=10 errno=0
[*] cfi write ret=-1 errno=22
[*] readiness-cow route done calls=1 success=1 step=1 errno=22
[+] pipe-physrw-summary ... done=0 root=0 kaslr=1
[+] pipe physrw ... read_ok=0 write_ok=0 rw64=0/0 restore=0/0 uid=4294967295->4294967295
[-] exploit attempt=1/1 failed status=1
RMG backing keeper started; reboot releases retained pages
[*] Failed at: Running kernel exploit
```

The source treats `step=1` as failure of the first write in
`try_cfi_stage()`. In `configfs_write_once()`, that `-1/EINVAL` can come from
either the ashmem-name setup or the subsequent `pwrite`; this run's log does
not distinguish them. The canary shows no observed waiter/FOPS mutation, but
the readback was incomplete, so the negative observation is not a complete
proof. No pipe physical read/write, root installation, helper module, or
KernelSU driver load followed. Post-run checks found no
`dfroot-ksud-started`, `dfroot-ksud.log`, `/dev/dfm0`, `/dev/dfm1`, `/dev/ksu`,
`/sys/module/kernelsu`, `/sys/module/ksu`, or `/system/bin/su`; SELinux remained
`Enforcing`.

This payload's `cfi write` is the exploit's attempted configfs/ashmem write
primitive. It is unrelated to the `sprint_symbol.cfi_jt` CFI jump-table
anchor in the helper module. Since V79 stops before module handoff, this run
does not validate the helper fix. The log also shows
`CMP_REQUEUE_PI ret=-1 errno=35 (EDEADLK=35)`, so the known PI-futex waiter
invariant risk remains relevant; do not repeat V79 unchanged.

After the run, an ADB reboot released the retained pages. Read-only checks
then reported `sys.boot.reason=reboot,shell`, `sys.boot_completed=1`, boot ID
`a404d443-3b1c-4c63-ac1b-6954cd8d3e87`, and the expected
`G990BXXSLIZH2` fingerprint. This later run recovered without a kernel panic.
An ADB bug report was collected for this run, but the host ZIP reader could
not decode one compressed entry; the generated archive was removed and no
additional kernel line is claimed here.

## Next step

Do not repeat the built-in **Test this phone** check or V79 unchanged. V79 is
root-disabled and cannot load KernelSU; this run failed the exploit's first
configfs/ashmem CFI write with `EINVAL`. Offline, instrument
`configfs_write_once()` to distinguish ashmem-name setup from `pwrite`, and
review why the route proceeds from the incomplete, unchanged FOPS canary to
that write. Separately, the [V57 rt-mutex audit](SM-G990B-G990BXXSLIZH2-rtmutex-source-audit-20261211.md)
warns against repeating the EDEADLK owner-chain cycle because this firmware
has a vulnerable wrong-task `remove_waiter()` cleanup. Do not start another
phone run until a reviewed root-capable candidate avoids that unsafe route and
can reach the helper module; only then can the `sprint_symbol` CFI-anchor fix
be checked. Keep the all-path SELinux/workqueue rollback review in
`port/root.c` separate; root continuation is disabled in V79.
