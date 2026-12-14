# SM-G990B alternative local-escalation lead review (2026-12-14)

## Target snapshot

- Device: Samsung Galaxy S21 FE `SM-G990B` (`r9q`).
- Firmware: `G990BXXSLIZH2`, Android 16.
- Kernel: `5.4.289-qgki-32192773-abG990BXXSLIZH2`.
- Live Android security patch: `2026-08-05`.
- Review: source/config inspection plus a reversible RFCOMM permission/API
  smoke test; no CVE-2026-43284 or RFCOMM peer/close exploit was run.

## Current RMG trigger and repository inventory

The exact firmware audit confirms that the current CVE-2026-43499 PI-futex
route encounters the pre-fix wrong-task `remove_waiter()` cleanup on the
`EDEADLK` path. The current R9Q source has no user-space way to correct that
kernel cleanup. The local payload-source inventory shows its R9Q route and
the checked-in A536E GhostLock route use PI-futex requeue/owner-chain
operations; I found no separate local-escalation implementation in this
repository to substitute. The exact-target GhostLock comparison also found
the same general PI-futex/COW route, so changing runners does not avoid the
firmware's rt-mutex behavior. See the [rt-mutex comparison](SM-G990B-G990BXXSLIZH2-rtmutex-fix-comparison-20261213.md)
and [peer-port comparison](SM-G990B-G990BXXSLIZH2-peer-port-comparison-20261213.md).

## DirtyFrag / CVE-2026-43284 compatibility audit

I found no record that the CVE-2026-43284 page-cache write was triggered on
this phone. The RMG Next app log and retained install-history records contain
no `DirtyFrag` or `CVE-2026-43284` run entry. The Dec. 10 V35 run stopped in a
bounded collector before the exploit stage; the V36 run used the RMG
PI-futex payload and explicitly logged `CMP_REQUEUE_PI ... EDEADLK`. The
`Auto Root via DirtyFrag` setting being enabled in those settings snapshots
does not establish that its separate chain ran.

The installed RMG Next build is `0.13+local.af081c2`. Its source has a
DirtyFrag/DFRoot path, but the current path refuses this kernel before the
page-cache trigger:

- `DeviceSnapshot.kmi()` maps GKI families beginning at 5.10 and returns null
  for `5.4.289-qgki-32192773-abG990BXXSLIZH2`, which has no `android<N>` token.
  `GenericDaemon.covers()` returns false for a null KMI, so
  `UniversalRootRun.plan()` cannot stage a matching KernelSU daemon.
- The native DirtyFrag image table has no Android 16 / Linux 5.4 module. Its
  `read_device_versions()` also requires an `android<N>` token in the release;
  it would return before `patch_ko()` reaches `patch_file_cbc()`, the first
  operation that uses the CVE page-cache write.

This agrees with the remembered “not compatible” result: the DirtyFrag chain
in the installed RMG Next build cannot complete on this kernel, and its
preflight prevents the trigger from running. This is distinct from whether the
kernel source itself contains the bug.

For source applicability, the supplied 5.4.289 config enables
`CONFIG_XFRM_USER=y`, `CONFIG_INET_ESP=y`, and `CONFIG_INET6_ESP=y`; it has
`CONFIG_AF_RXRPC` disabled. In the baseline source, `udp_sendpage()` feeds
`ip_append_page()`, while IPv4 and IPv6 ESP input skip `skb_cow_data()` for
uncloned nonlinear skbs without a frag list and do not check for shared page
fragments. The SLIZH2 firmware delta contains no replacement for the relevant
UDP, ESP, or skb source files. This is a strong source-level match for the ESP
bug described by CVE-2026-43284, not evidence that an exploit ran on the live
kernel. The CVE fix marks shared UDP splice fragments and makes ESP copy them
before in-place decryption; see the [Linux CVE
announcement](https://kernel.googlesource.com/pub/scm/linux/security/vulns/%2B/refs/heads/master/cve/published/2026/CVE-2026-43284.mbox).

## Copy Fail / CVE-2026-31431 check

Copy Fail is a separate Linux local-escalation candidate in the `algif_aead`
AF_ALG interface. The vulnerability requires `CONFIG_CRYPTO_USER_API_AEAD`;
the Linux CVE record describes that prerequisite and the vulnerable
`algif_aead` code path ([CVE record](https://kernel.googlesource.com/pub/scm/linux/security/vulns/%2B/a981c8ea6a81204e4b5af022b4956719a5515424/cve/published/2026/CVE-2026-31431.json),
[CERT-EU advisory](https://www.cert.europa.eu/publications/security-advisories/2026-005/)).

On 2026-12-14, the running phone's `/proc/config.gz` was pulled read-only and
checked. It reports:

```text
# CONFIG_CRYPTO_USER_API_AEAD is not set
```

The supplied Samsung 5.4.289 source's `r9q_eur_openx_defconfig` and the
generated target `.config` contain the same setting. This rules out the
AF_ALG AEAD entry point on the observed kernel configuration. The matching
`uname -r` alone would not have established applicability; the configuration
check is decisive for this candidate.

The live `2026-08-05` patch level is useful for comparing future Android and
Samsung advisories, but does not by itself prove which vendor kernel commits
were applied. Android's August bulletin defines the 2026-08-05 level as
covering its listed issues ([Android Security Bulletin—August 2026](https://source.android.com/docs/security/bulletin/2026/2026-08-01));
Samsung's SMR lists separate Google and Samsung patch sets
([Samsung Security Updates](https://security.samsungmobile.com/securityUpdate.smsb)).

## F2FS CVE-2025-38627 comparison

The live `/data` mount uses F2FS with user-mode LZ4 compression, and the live
kernel config enables F2FS compression. That makes F2FS a reasonable subsystem
to screen, but it does not make every F2FS bug applicable.

The Linux CVE record describes CVE-2025-38627 as an inode use-after-free in
the deferred `post_read_wq` cleanup path (`f2fs_late_free_dic()` /
`f2fs_release_decomp_mem()`). It records the issue as introduced in Linux
6.0. The supplied Samsung tree is 5.4.289; its F2FS source has neither of
those cleanup functions. Its `decompress_io_ctx` still stores `inode`, and
the synchronous `f2fs_decompress_pages()` path dereferences it, but the
specific asynchronous cleanup sequence described by the CVE is absent. This
rules out this CVE's identified path on the inspected source; it is not a
claim that all F2FS code is free of similar bugs. See the [Linux CVE
announcement](https://kernel.googlesource.com/pub/scm/linux/security/vulns/%2B/d0806ccc20dbf7f56d6937048a3f4dbf55f09bdb/cve/published/2025/CVE-2025-38627.mbox).

## Bluetooth RFCOMM CVE-2026-53256 comparison

This is the strongest alternative source match found in this pass. The live
config enables `CONFIG_BT_RFCOMM=y`. In the supplied Samsung 5.4.289
`net/bluetooth/rfcomm/sock.c`, `rfcomm_get_sock_by_channel()` returns the
listener after releasing `rfcomm_sk_list.lock` without taking a socket
reference. `rfcomm_connect_ind()` then uses that pointer to lock the listener,
enqueue a child, and inspect its flags. The source does not contain the
reference pin and post-lock state check described in the Linux fix. The
firmware delta archive also has no replacement for
`Kernel/net/bluetooth/rfcomm/sock.c`.

The Linux CVE team describes the close-versus-incoming-RFCOMM race, assigns
CVSS 8.0 with `AV:A/AC:L/PR:L`, and lists fixes for maintained stable series;
the 5.4 Samsung source needs to be judged from its actual code, not by
comparing the release string with a newer stable fix. See the [Linux CVE
announcement](https://kernel.googlesource.com/pub/scm/linux/security/vulns/%2B/56b9526616e328caac4d560e2700b4d8771517c6/cve/published/2026/CVE-2026-53256.mbox).

The source-level comparison was repeated against the downloaded audit
archives: `Kernel-baseline.tar.gz` contains the vulnerable lookup and callback
sequence, while `G990BXXSLIZH2_kernel.tar.gz` has no RFCOMM socket override.
In the Samsung 5.4 source, the lookup drops `rfcomm_sk_list.lock` and returns
the raw pointer; `rfcomm_connect_ind()` calls `bh_lock_sock(parent)`, queues
the child, unlocks, then reads `BT_SK_DEFER_SETUP`, with no held reference or
post-lock `BT_LISTEN` check. The [upstream patch](https://lkml.rescloud.iu.edu/hypermail/linux/kernel/2605.3/07152.html)
pins the listener while it is under the list lock, rechecks its state after
taking the socket lock, caches
the deferred-setup flag while locked, and releases the pin after its final
use. The locking helper differs by kernel generation, but the missing lifetime
protection is the same.

Reachability is the blocker for using this from RMG Next. On the connected
phone, SELinux is Enforcing. The live platform CIL puts `untrusted_app` in
`bluetoothdomain`, but that attribute only has a Unix-socket rule to the
Bluetooth service in the inspected policy. The kernel's SELinux socket-class
mapping assigns `PF_BLUETOOTH` to `bluetooth_socket`; neither the app domain
nor `shell` has a matching `bluetooth_socket:create` allow rule. The vendor
policy grants that permission to `hal_bluetooth_btlinux`, not to RMG's
process. RMG Next's installed package (`dev.rushiranpise.rmgnext`) also has no
Bluetooth permission entries in its package dump. These checks make a direct
RFCOMM socket trigger from the current app/helper unlikely. A
framework-mediated RFCOMM listener may be a separate route, but it would
require Bluetooth permissions and an incoming nearby Bluetooth connection;
its ability to reproduce this race from this app is unverified. So this is a
source-present kernel bug candidate, not a ready RMG trigger.

### Framework API follow-up

The public Android RFCOMM server API requires `BLUETOOTH_CONNECT`; on Android
12 and later, an app must declare that permission and obtain the user's runtime
grant. The installed RMG Next package has no Bluetooth permission declaration,
so its current build cannot call this API successfully.

The AOSP `BluetoothSocket.bindListen()` implementation requests a socket file
descriptor from `IBluetoothSocketManager.createSocketChannel()`. This means a
framework-mediated call may use the Bluetooth service's socket path even when
the calling app cannot create `PF_BLUETOOTH` sockets directly under SELinux.
That AOSP call path is a feasibility lead; the exact Samsung framework path
has not been verified from the installed build.

A benign permission check can use a separate helper app that declares and
requests `BLUETOOTH_CONNECT`, creates an RFCOMM server socket, then closes it
without an incoming peer. That verifies only permission and API access; it does
not test the close-versus-incoming-connection race.

A minimal helper has been built offline at
`work/rfcomm-permission-probe/`. Its APK is
`work/rfcomm-permission-probe/app/build/outputs/apk/debug/app-debug.apk`,
SHA-256
`45ef4889dbec3267022d38b9717d1435f00a6e1ed97c7a71b5c265e6d720edac`.
Static manifest inspection confirms its only requested permission is
`BLUETOOTH_CONNECT`. The Activity asks for that runtime permission, then opens
and closes one secure RFCOMM listener without accepting a peer. On 2026-12-14,
ADB enabled Bluetooth temporarily, the helper received the
`BLUETOOTH_CONNECT` grant, and the Activity reported:
`PASS: Android Bluetooth service created and closed the RFCOMM listener. No
peer was accepted.` This confirms that the Android framework-mediated listener
path is available on this phone with the permission; it does not validate
incoming-peer reachability or reproduce the race. Bluetooth was then disabled
again (`settings get global bluetooth_on` returned `0`), the helper package was
uninstalled, and the two temporary UI-dump paths were confirmed absent.

The probe used Android's secure RFCOMM API. Android documents that connections
to this listener are authenticated and encrypted. The platform also offers an
insecure RFCOMM listener API that does not require an authenticated link key;
whether a remote connection is possible without pairing is therefore an
important reachability question. No peer connected during this probe.

### RMG Next integration assessment

The local RMG Next source is available at `work/rmg-next-source/`. Its
`app/src/main/AndroidManifest.xml` does not declare `BLUETOOTH_CONNECT`, so the
installed build is not permission-ready. The app already uses AndroidX
`ActivityResultContracts.RequestPermission` in `MainActivity.kt` for
notifications, and its Gradle target is API 36; adding an explicit,
user-triggered permission step is structurally compatible with its existing
UI. This source review establishes an integration route, not a working exploit
trigger. The listener would need a separate lifecycle and incoming-connection
design, and the required peer/pairing conditions remain unknown. The temporary
probe demonstrated that API access can be granted without the phone screen via
ADB for diagnosis; an ordinary app build still needs the user to accept the
Android runtime prompt (or a deliberate ADB grant for a locally built,
declared permission).

Any peer/close race attempt remains a separate decision because the target
kernel has already panicked in PI-futex experiments and this RFCOMM candidate's
device reachability is still unproven.

The published RFCOMM bug sequence requires `rfcomm_connect_ind()` to find the
listener while another path closes and frees it. The advisory does not state
whether the incoming peer must already be paired or authenticated, so do not
assume an unpaired peer can reach the callback. A benign open/close check is a
reasonable permission gate; a concurrent peer/close attempt would test the
vulnerable race and carries kernel-crash risk. See the [Linux CVE
announcement](https://kernel.googlesource.com/pub/scm/linux/security/vulns/%2B/a981c8ea6a81204e4b5af022b4956719a5515424/cve/published/2026/CVE-2026-53256.mbox).

References: [Android RFCOMM API](https://developer.android.com/reference/android/bluetooth/BluetoothAdapter),
[Android Bluetooth permission guide](https://developer.android.com/develop/connectivity/bluetooth/bt-permissions),
[AOSP BluetoothSocket implementation](https://android.googlesource.com/platform/packages/modules/Bluetooth/+/5300046f5c/framework/java/android/bluetooth/BluetoothSocket.java).

## Current assessment and next research step

The checked RMG/GhostLock sources still offer no PI-free replacement, Copy
Fail is disabled by the phone's actual kernel configuration, and the specific
F2FS CVE path is absent from the 5.4 source. RFCOMM is present and appears
unfixed in the supplied tree. The benign Android listener API check passed on
the phone, but the incoming-peer-to-vulnerable-kernel path has not been tested,
so no alternative trigger has been validated or run.

For RMG itself, the next concrete work remains offline: replace the unsafe
stage-7 partial KernelSU init probe with normal init instrumentation that
records whether `ksu_supercalls_init()` runs and the `misc_register()` /
`proc_create()` results, while allowing normal initialization and teardown to
complete. The stage-7 checkpoint currently returns early after hooks are
installed and can leave dangling hooks on registration failure; the existing
[KernelSU control-path audit](SM-G990B-G990BXXSLIZH2-kernelsu-control-path-audit-20261210.md#2026-12-14-review-of-the-stage-7-registration-probe)
documents that hazard. For RFCOMM, the next safe validation is one ordinary
connection from a controlled peer to a test listener, with no close race, to
confirm inbound reachability and whether pairing is required. The current
secure-listener test proves only local API access. A race attempt would be a
separate kernel-crash-risk experiment and should not be inferred from that
result. Do not treat another CPU/timing variant of the current PI route as a
fix for `remove_waiter()`.
