# SM-G990B G990BXXSLIZH2 KernelSU control-path audit

## Scope and result

The read-only audit below was performed earlier on 2026-12-10, before the V36
run. It checked the clean-boot state and what evidence a future KernelSU load
needed to capture. V36's later runtime evidence is recorded in its own section.

At that earlier read-only check, the phone was on the expected build:

```text
Fingerprint: samsung/r9qxeea/r9q:16/BP2A.250605.031.A3/G990BXXSLIZH2:user/release-keys
Kernel:      5.4.289-qgki-32192773-abG990BXXSLIZH2
Boot:        complete
ADB shell:   uid=2000(shell), context=u:r:shell:s0
SELinux:     Enforcing
RMG package: dev.rushiranpise.rmgnext (only matching RMG package found)
```

At that check, the shell could not find `/dev/ksu`, `/dev/ksud`, or `/proc/ksu`, and a search of
`/proc/modules` finds no `kernelsu` module. This is the expected state after a
clean boot. V35 was the latest RMG Next run at the time and intentionally
stopped after its collector diagnostic with root continuation and KernelSU
loading off, so that earlier node absence did not diagnose the module.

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

## V36 runtime registration result

The 2026-12-10 V36 one-attempt run captured fresh `/dev/kmsg` records around
the exact primary `ksud` load. The exploit reached its temporary-root helper;
the helper process was UID 0, the module appeared in `/proc/modules`, and
KernelSU's diagnostic stages reached `14 name=complete stop=0`. KernelSU also
identified the installed manager, `me.weishu.kernelsu` (UID 10152).

The log now identifies the failure precisely:

```text
KernelSU: legacy /dev/ksu registration failed: -17
```

This message is emitted inside the `CONFIG_KSU_LEGACY_SELINUX` branch after
`misc_register(&legacy_ksu_device)` returns an error. It confirms the legacy
registration code was compiled and called. In the supplied Samsung 5.4 source
snapshot, `misc_register()` allocates a dynamic minor, calls
`device_create_with_groups()`, and returns its error; `-17` (`EEXIST`) therefore
points to a duplicate `misc/ksu` class-device name at the time of registration.
That source reading is an inference from the supplied source snapshot, not a
byte-for-byte comparison with the running kernel.

After the run, `/proc/misc`, `/sys/class/misc`, and `/dev` had no `ksu` entry,
while `/proc/modules` still listed the live KernelSU module. The control probe
reported reboot-handoff `EINVAL` and `/dev/ksu` open `ENOENT`. The conflicting
object was not present in the later snapshot, so its owner and lifetime remain
unknown. RMG correctly failed control verification and did not treat the module
list alone as working KernelSU.

The next runtime check should use one clean-boot attempt with a bounded,
read-only watcher in the temporary helper that samples `/sys/class/misc/ksu`,
`/proc/misc`, and `/dev/ksu` immediately before, during, and after `ksud`.
Record timestamps and the sysfs `dev` and `uevent` values if an entry appears.
The module is already resident on the current boot, so repeating the loader now
would not repeat its init-time registration call. The complete result and
artifact hashes are in the [V36 report](SM-G990B-G990BXXSLIZH2-V36-20261210.md).

A separate exact-target `/proc/ksu` fallback pair is also available. Its
module calls `proc_create("ksu", 0666, NULL, &anon_ksu_fops)` if
`misc_register()` fails, and its matching `ksud` tries `/proc/ksu` after
`/dev/ksu`. The standalone candidate module has the target
`5.4.289-qgki-32192773-abG990BXXSLIZH2` vermagic. Its SHA-256
is `e42b03a7403741a586c66efb3a4a25c0e63852ad911ba54afb7778425c158fd3`; the
matching service SHA-256 is
`1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77`.

The 2026-11-23 historical run staged that exact candidate service and observed
`kernelsu` in the module list, but had neither `/dev/ksu` nor `/proc/ksu` and
reported an unavailable driver FD. Its retained logs do not show whether
`misc_register()` failed, whether the proc fallback was attempted, or whether
the embedded module bytes matched the standalone candidate. Therefore the
candidate has been exercised on-device, but its fallback registration and
control path remain unverified. V36 later captured `-17` (`EEXIST`) from the
primary module's `/dev/ksu` registration. That makes the fallback a concrete
candidate for a future controlled check, but does not establish that it fixes
the failure. The next useful evidence would be the candidate pair's kernel
registration messages and a timestamped sample of `/sys/class/misc/ksu`,
`/proc/misc`, `/dev/ksu`, and `/proc/ksu` around late-load on one clean boot.

## 2026-12-12 offline pair and watcher review

The fallback candidate remains an experimental exact-target pair. Its module
has the expected `5.4.289-qgki-32192773-abG990BXXSLIZH2` vermagic and the
`kernelsu` module name. The checked-in patch registers `/proc/ksu` with the
same `anon_ksu_fops` ioctl operations when `misc_register()` fails, and the
matching `ksud` source opens `/proc/ksu` only after `/dev/ksu` fails. These
artifacts are a source/config compatibility match for this firmware, not proof
that the procfs interface registers or works on-device. Their recorded hashes
remain the candidate module `e42b03a7403741a586c66efb3a4a25c0e63852ad911ba54afb7778425c158fd3`
and matching service `1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77`.

The current `r9q-G990BXXSLIZH2` entry in `support/targets-v3.json` now selects
the experimental `ksud-r9q-G990BXXSLIZH2-kdp-proc-fallback-candidate` service
(SHA-256
`1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77`). This
matches the exact-target module that adds `/proc/ksu` on misc-device
registration failure. Earlier V63/V64 app runs downloaded and verified this
service, but the guarded route stopped before KernelSU late-load. Those runs
therefore did not test fallback registration or the ioctl path. Commit
`a235ba5` previously restored the primary service; the current change
reselects the fallback for the next G990B loader attempt. The V63/V64 history
is recorded in
[`SM-G990B-G990BXXSLIZH2-V63-V64-20261211.md`](SM-G990B-G990BXXSLIZH2-V63-V64-20261211.md).
Because RMG can retain downloaded metadata, verify the selected service hash
in the app's run log before any future attempt; the manifest on disk alone
does not prove which cached artifact the app will use.

The source-only diagnostic update in `src/su_daemon.c` extends the existing
read-only watcher snapshot with `/proc/ksu` inode, mode, owner, and presence or
`stat()` errno. The post-load control check now probes the inherited driver FD,
then `/dev/ksu`, then `/proc/ksu`, and reports the path and both node-open
errors. The watcher still samples at 1 ms intervals for at most 30 seconds.
The source change was later built offline on 2026-12-13; it has not been
installed or exercised on the phone.

## 2026-12-13 offline watcher-helper build

The exact-target temporary root helper was built from the current
`src/su_daemon.c` with Android NDK r27c, target
`r9q-G990BXXSLIZH2`, and isolated output directory
`build/ksu-registration-watch-20261213/`.

| Check | Result |
| --- | --- |
| Artifact | `cve-2026-43499-root` |
| SHA-256 | `45c4e2074d1949a0a3d8dc56fecbe27e70a15f60f298939ac0ef527960f4f5f2` |
| ELF | 64-bit little-endian AArch64 PIE |
| Android API target | 35 |
| Static strings | Include the bounded watcher events and `/sys/class/misc/ksu`, `/proc/misc`, `/dev/ksu`, and `/proc/ksu` paths |
| Device status | Not pushed, installed, or run |

This compiles the helper with the registration watcher and control-path
diagnostics. It does not test the candidate `/proc/ksu` module/service pair,
and it does not change the RMG manifest, which still selects the primary pair.
The live check still requires a successful temporary-root route and a
KernelSU late-load. Further full-route attempts remain deferred until the
`EDEADLK` waiter-cleanup risk is addressed or a safer trigger route is found.

## 2026-12-13 current read-only device state

ADB connected to serial `RFCT415LBWR`. Read-only properties still identify the
exact Android 16 LIZH2 fingerprint and kernel
`5.4.289-qgki-32192773-abG990BXXSLIZH2`. ADB runs as `uid=2000(shell)` in
`u:r:shell:s0`. The shell found no `kernelsu` entry in `/proc/modules` and no
`/dev/ksu`, `/proc/ksu`, or `/sys/class/misc/ksu` node. Reading `/proc/misc` was
denied to this shell. No module load or exploit attempt was made for this
check, so this is a clean post-boot baseline and does not reproduce or explain
the earlier `misc_register()` `EEXIST` result.

## 2026-12-13 RMG Next service-cache check

The latest retained app run record before the manifest switch is
`e2390a1b-78f3-4728-8b01-66590b7d2a52`. It records the primary G990B service
hash `bafc40f0166418ec7564578d9f181083b33db6ae9815095a3cf67eba7ba551e9` and
stopped at the COW-only exploit stage before root or KernelSU loading. The
app-private file is named `ksud-s25u-kdp`, but its digest confirms it is the
primary G990B service, not an S25U binary or the proc-fallback candidate.

The catalog was refreshed after that run, but no new install record shows the
fallback service downloaded or prepared. The manifest now points to the
candidate; the next RMG Next run must log service SHA-256
`1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77` before a
later control-path result can be attributed to it. The current read-only ADB
check found no loaded module, so this is still a preparation/cache distinction,
not an on-device fallback test.

No device exploit attempt was made for this review. V36 and V70 both recorded
`FUTEX_CMP_REQUEUE_PI` failing with `EDEADLK`; the V69/V70 source audit maps
that failure to a wrong-task waiter cleanup path on this firmware. A repeat
that continues through CFI, physical read/write, or KernelSU loading is not a
safe way to validate the fallback. First establish a trigger run whose waiter
cleanup is understood and which does not take this `EDEADLK` rollback path.

## Earlier diagnostic checkpoints

The original audit's proposed checkpoints were completed by V36. The results
are summarized above; retain this list as the historical audit plan:

1. RMG Next's payload/helper log, including the selected profile, exact
   `ksud` artifact, `late-load` exit status, and any control-probe result.
2. KernelSU module presence in `/proc/modules` after `late-load`.
3. Whether `/dev/ksu` exists and can be opened, plus any registration errno
   available from the kernel log.
4. The hookless `su -c id` result.

V36 resolved the first two branches: the module is listed, its init reaches
stage 14, and the registration log reports `-17` (`EEXIST`). The remaining
question is which transient `misc/ksu` sysfs object causes that collision; the
updated source watcher also records whether the fallback `/proc/ksu` node
appears.

## 2026-12-13 manifest and service refresh check

The G990B profile was switched in commit `8a659b85b5222fd12dc4e693e855718e0930eb64`
to the experimental proc-fallback `ksud`. A host-side request to the current
branch's `support/targets-v3.json` returned HTTP 200 and contained the fallback
URL and SHA-256
`1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77`. The
artifact URL also returned HTTP 200 with the declared size of 4,849,960 bytes;
the corresponding local artifact has that SHA-256. Thus the current fork
manifest and artifact are reachable, but this does not prove that RMG Next has
refreshed its cached profile.

The phone's install receipt still names source commit
`a3c7be7ca2d3aee469d3d054a8fa9bb53ca69012` and the primary service URL/hash
`bafc40f0166418ec7564578d9f181083b33db6ae9815095a3cf67eba7ba551e9`. The
app-private file `ksud-s25u-kdp` hashes to that same primary-service digest.
Its latest catalog log entry was at 19:51, before the fallback selection
commit at 20:38 CET. The recorded HTTP 404 warnings were earlier still, so they
do not establish a failure to fetch the current manifest. The app must refresh
the catalog after the commit before the fallback service can be selected.

The current local app payload remains the COW-only build, SHA-256
`cae321a516ec44d7dd7709a4345ac9dc429193a40179e0b0c2471944d6fe393c`. A
separate load-only build is available at
`build/rmg-load-only-r9q-20261125/rmg-load-only-app.so`, SHA-256
`e0447e1b94f6b569eef6cc040814c1a73e42ed7c8875057a9a0998a851008e38`. Source
inspection confirms its constructor exits with code 42 before profile setup,
supervisor creation, or `run_exploit()`; its retained device checkpoint shows
that it reached the intentional exit on the earlier diagnostic run. The new
2026-12-13 run using this build is recorded below.

The pre-run read-only ADB baseline identified Android 16 fingerprint
`samsung/r9qxeea/r9q:16/BP2A.250605.031.A3/G990BXXSLIZH2:user/release-keys` and
kernel `5.4.289-qgki-32192773-abG990BXXSLIZH2`. The shell sees no `kernelsu`
entry in `/proc/modules` and no `/dev/ksu`, `/proc/ksu`, or
`/sys/class/misc/ksu`.

## RMG Next online-resolution path and staged load-only diagnostic

Read-only review of RMG Next at commit `af081c2` confirmed that an online run
resolves the target from the enabled source again. `PayloadRepository` resolves
the branch head through GitHub's Atom commit feed (falling back to the commits
API), reads `support/targets-v3.json` at that commit, and pins the artifact URL
to the same commit. `InstallViewModel` resolves the profile before calling
`repository.download()`, which verifies and stages the daemon before the
exploit stage. The app log from the last run shows that ordering as well. A
separate catalog refresh is therefore unnecessary for the load-only check, as
long as Payload Mode remains Online; the latest retained run record had
`offline=false`, but that setting should be checked in the UI before starting.

At the initial host check, the Atom feed returned branch head
`0831d4616e1ceba3c14e19bf8a9fe29068fdc804`; the manifest and pinned
proc-fallback daemon URL at that revision both returned HTTP 200, with the
daemon's declared 4,849,960-byte size. The run below later resolved the newer
branch head after another documentation commit.

The reviewed load-only artifact was copied to
`/sdcard/Download/rmg-load-only-r9q-20261213.so` on the phone. ADB verified its
SHA-256 as
`e0447e1b94f6b569eef6cc040814c1a73e42ed7c8875057a9a0998a851008e38`.

## 2026-12-13 RMG Next load-only run

One Online-mode run used history record
`9455c153-73f9-4a85-bd70-5203898afebd` for profile
`r9q-G990BXXSLIZH2`. It resolved source commit
`445cd724f5986d40a574bf02d090e8d6bbed679a`, used the imported local payload
with SHA-256
`e0447e1b94f6b569eef6cc040814c1a73e42ed7c8875057a9a0998a851008e38`, and
downloaded and verified the proc-fallback service with SHA-256
`1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77`. The
service is now cached at the app-private `ksud-s25u-kdp` path with that digest.
The saved attempt descriptor records the same commit, source, and hashes.

The payload emitted
`RMG_LOAD_ONLY build=r9q-g990b-load-only-20261125-01 ... exit=42`; the app
recorded failure code 42. The app labels that screen as a failure at
`Running kernel exploit`, but the marker and the reviewed constructor show the
intentional `_exit(42)` occurred before `run_exploit()`. No futex trigger, root
continuation, or KernelSU module load ran. This confirms service selection and
verified preparation only; it does not exercise KernelSU registration or the
control path.

After the run, the original COW-only payload was restored from
`/sdcard/Download/cow-only-coordinated-roles-fixed-20261213.so`. Its SHA-256
matches `cae321a516ec44d7dd7709a4345ac9dc429193a40179e0b0c2471944d6fe393c`
both in Downloads and at the app-private `files/local-payload/local-exploit.so`
path. RMG Next remains in Online mode with the COW-only payload selected. The
Home screen still reports KernelSU not loaded, and read-only ADB found no
`kernelsu` entry in `/proc/modules` and no `/dev/ksu`, `/proc/ksu`, or
`/sys/class/misc/ksu` node.

The service-cache mismatch is resolved: the experimental proc-fallback service
is selected and verified by RMG Next. The remaining blocker is reaching
temporary root and loading the module. Further full-route attempts remain
deferred until the `FUTEX_CMP_REQUEUE_PI` `EDEADLK` waiter-cleanup hazard is
addressed or a safer trigger route is established.

## 2026-12-13 proc-fallback offline compatibility check

The exact G990B config has `CONFIG_PROC_FS=y`. Its matching
`G990BXXSLIZH2.Module.symvers.gz` exports `proc_create` (CRC `0x0355f688`)
and `proc_remove` (CRC `0xe797d105`), along with `misc_register` and
`misc_deregister`. The proc-fallback patch calls
`proc_create("ksu", 0666, NULL, &anon_ksu_fops)` only after
`misc_register()` fails, and removes that proc entry at module exit. The
matching `ksud` tries its inherited driver FD first, then `/dev/ksu`, then
`/proc/ksu`; both node paths use the same `GET_INFO` ioctl request and check
the returned KernelSU version and required flags.

The local candidate artifacts still match the profile declaration:

| Artifact | SHA-256 |
| --- | --- |
| `android16-5.4_kernelsu-r9q-G990BXXSLIZH2-kdp-proc-fallback-candidate.ko` | `e42b03a7403741a586c66efb3a4a25c0e63852ad911ba54afb7778425c158fd3` |
| `ksud-r9q-G990BXXSLIZH2-kdp-proc-fallback-candidate` | `1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77` |

This verifies the offline config, symbol, endpoint, and ioctl wiring; no
source-level mismatch was found in the fallback path. It does not show whether
`proc_create()` succeeds on-device, whether SELinux permits the helper to open
the node, or whether the ioctl succeeds after module initialization. The
2026-12-13 load-only run verified the `ksud` service selection but stopped
before module initialization, so it provides no runtime evidence for those
questions. A live result still requires a successful root/module-load route;
the already reviewed alternate-trigger search found no independent safe route,
and the known `EDEADLK` cleanup path remains unsuitable for another attempt.

## 2026-12-13 Candidate Q fallback-service runtime attempt

One RMG Next attempt used the previously root-capable Candidate Q app payload
with the current proc-fallback service. The run started at 22:09:10 and ended
at 22:14:38 CET under history ID
`d041b8ed-c15a-40ed-80c5-776845794a6c`. It used source commit
`a5884a84e1ebae4595813918e420dce6bbc8b236`, local payload SHA-256
`10f6c9b388dd8722b98d470c012029b2555649e0d3bb20d98ee69918c6774d35`, and
the verified proc-fallback service SHA-256
`1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77`.

This run passed the gated reversible physical-RW proof: the trace records
`done=1 root=1`, successful read/write and restoration, a UID transition
`2000->0`, and `Bootstrap root acquired`. The `kernelsu` module appeared in
`/proc/modules` (`kernelsu 131072 ... Live`). RMG then failed at **Verifying
KernelSU connection**, reporting that the module was present but its control
device did not answer. The post-run ADB check listed no `/dev/ksu`, `/proc/ksu`,
or `/sys/class/misc/ksu` entry. The run did not capture a kernel registration
errno, so it does not distinguish a failed misc registration from a failed
`/proc/ksu` fallback registration.

KernelSU Manager v3.3.0 reported **Not supported** and said it currently
supports only GKI kernels. Its screen showed the exact 5.4.289 QGKI build and
SELinux as **Permissive**; the screenshot is
[`SM-G990B-G990BXXSLIZH2-KSU-manager-after-proc-fallback-run.png`](SM-G990B-G990BXXSLIZH2-KSU-manager-after-proc-fallback-run.png).
ADB shell could not restore enforcing (`setenforce 1` returned permission
denied), so the phone was rebooted. After reboot, Android reported boot
complete, SELinux **Enforcing**, the same firmware/kernel, and no loaded
`kernelsu` module. This is a temporary module-load result; it did not establish
a usable KernelSU control channel or user-facing `su` access. No partition was
written.

The one attempt reached the module-load milestone, so another run with the same
already-loaded module on that boot would not rerun its init-time registration.
The next useful runtime diagnostic needs the current root helper's bounded
registration watcher and per-path ioctl errors; the Candidate Q helper only
emitted the generic `KernelSU driver fd unavailable` line. The observed
fallback-service hash proves RMG selected the candidate daemon, but the live
registration result remains unresolved.

## 2026-12-13 instrumented Candidate Q retry

This follow-up resolves the earlier uncertainty about whether the KSU control
paths appeared during module initialization. RMG Next 0.13+local.af081c2
(29302758) ran the exact `r9q-G990BXXSLIZH2` profile from source commit
`33bccb80a1a50dc44637bace7a2cee103d357631`.

The imported app payload was
`ksu-registration-watched-root-candidate-20261213.so`, SHA-256
`5db026b6b6411ed62cfe2009c92b67b3b61d89ba2e14dce89c2e363913a7835c`. It used
the custom root helper at
`/data/local/tmp/ksu-registration-diagnostic-helper`, SHA-256
`45c4e2074d1949a0a3d8dc56fecbe27e70a15f60f298939ac0ef527960f4f5f2`. The
verified proc-fallback `ksud` service remained SHA-256
`1eae042ffbd70848af8ec3cad8b138b70cce14f8176b88dcb435224b4256ec77`.

Two runs occurred on the same boot:

| History ID | CET time | Result |
| --- | --- | --- |
| `93ff0721-1817-4207-889e-508bf03c4890` | 22:39:40–22:42:18 | Failed before root; code 255 |
| `166cc33b-5ffa-4cb7-9974-eb662f411fdb` | 22:46:08–22:51:51 | Temporary root and module load succeeded; control-path verification failed |

The first run's second readiness pass reached `blocked=1` and `route_signal=1`,
but its subsequent CFI write returned `-1/22` (`EINVAL`). The route ended with
`done=0 root=0`, so that run did not load KernelSU. RMG reported that its
backing keeper had started. After the app's one-minute wait, the second run
reached `done=1 root=1`, verified reversible physical read and write with
restoration, changed the worker UID from `2000` to `0`, and reported
`Bootstrap root acquired`.

The second run loaded `kernelsu` into `/proc/modules`, then failed at
**Verifying KernelSU connection**. The registration watcher emitted the same
empty state before loading, at start, at stop, and after the loader returned:

```text
[ksu-watch] event=before-loader elapsed_ms=0 sysfs=0,link=-,dev=-,uevent=-,proc_misc=-,node=absent-errno-2,proc=absent-errno-2
[ksu-watch] event=start elapsed_ms=0 sysfs=0,link=-,dev=-,uevent=-,proc_misc=-,node=absent-errno-2,proc=absent-errno-2
[ksu-watch] event=stop elapsed_ms=306 sysfs=0,link=-,dev=-,uevent=-,proc_misc=-,node=absent-errno-2,proc=absent-errno-2
[ksu-watch] event=after-loader elapsed_ms=0 sysfs=0,link=-,dev=-,uevent=-,proc_misc=-,node=absent-errno-2,proc=absent-errno-2
```

`sysfs=0` means `/sys/class/misc/ksu` did not exist; `proc_misc=-` means the
watcher found no `ksu` entry in `/proc/misc`. Errno 2 is `ENOENT`: neither
`/dev/ksu` nor `/proc/ksu` existed. The watcher stopped after 306 ms because
the loader returned; it did not use its full 30-second limit. The helper also
reported:

```text
handoff_rc=-1 handoff_errno=22 handoff_fd=-1 dev_open_errno=2 proc_open_errno=2
```

Kernel-log capture saw 36 records but matched none of its KSU registration
patterns. This establishes that the module was listed but no control endpoint
was available during or immediately after the load. It does not identify a
specific `misc_register()` or `proc_create()` failure.

RMG's final diagnostic said:

```text
native probe yes; su through Shizuku no; helper printed 7 line(s) without a control report; module list reports kernelsu
```

An ADB `su -c id` check also returned `su: inaccessible or not found`.
KernelSU Manager v3.3.0 (32601-2) displayed **Niet ondersteund** and stated
that it supports only GKI kernels. It showed kernel
`5.4.289-qgki-32192773-abG990BXXSLIZH2`, device Samsung Galaxy S21 FE 5G, and
SELinux **Permissief**. The screenshot is
[`SM-G990B-G990BXXSLIZH2-KSU-manager-instrumented-run-20261213.png`](SM-G990B-G990BXXSLIZH2-KSU-manager-instrumented-run-20261213.png).

RMG also logged `Couldn't set partitions to read-only`. No partition image was
flashed or written during this investigation, but the app did not confirm its
read-only guard. The exploit had made SELinux permissive and retained backing
pages, so the phone was rebooted. It returned with the same Android 16
fingerprint and kernel, a new boot ID
`e85e06ec-f59c-4ead-aac3-2bea87acb314`, SELinux **Enforcing**, no `kernelsu`
module, and none of `/dev/ksu`, `/proc/ksu`, or `/sys/class/misc/ksu`.

### Interpretation

This confirms that the exploit can reach temporary UID 0 and insert the
KernelSU module on this firmware. The remaining failure is the control-path
registration/handshake after insertion. The current evidence narrows the
symptom to no `/sys/class/misc/ksu` directory, no `ksu` entry in `/proc/misc`,
no `/dev/ksu` or `/proc/ksu`, and an `EINVAL` control handoff, but it does not
prove which kernel registration call failed. The manager's GKI-only warning is
consistent with this 5.4 QGKI build being unsupported by that manager version;
it is not evidence that the inserted module successfully registered a usable
driver.

A retry on the same boot would not rerun module initialization because the
module is already loaded. The next useful step is an offline source/config
comparison of the exact proc-fallback `.ko` and `ksud` build against the
module's init and registration code, focusing on why the loader returns
`EINVAL` while leaving no registered endpoint. For another phone run, first
verify that the partition read-only guard is working; do not repeat the same
payload/service pair without a code or configuration change.
