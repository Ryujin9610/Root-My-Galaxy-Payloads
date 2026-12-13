# SM-G990B G990BXXSLIZH2 V40 cache-gate recheck and cleanup (2026-12-13)

| Field | Value |
| --- | --- |
| Date | 2026-12-13 |
| Device | Samsung Galaxy S21 FE 5G (SM-G990B, r9q) |
| Firmware | G990BXXSLIZH2, Android 16 / API 36 |
| Kernel | 5.4.289-qgki-32192773-abG990BXXSLIZH2 |
| RMG Next | 0.13+local.af081c2 (29302758) |
| Transport | Shizuku |
| Source profile | r9q-G990BXXSLIZH2 |
| Payload source | Ryujin9610/Root-My-Galaxy-Payloads @ r9q-g990b-lizh2 |
| RMG run ID | 69132a87-1c05-410b-bc4f-9320ee8b8ae2 |

## Result

One RMG Next outer attempt ran the imported V40 cleanup candidate. The run
failed at “Running kernel exploit” with code 255. This was a non-root
diagnostic stop: the controlled reclaim did not identify the target page in
the expected pipe slab cache, so marker correlation and all later root steps
were skipped.

The important cleanup result is that the null candidate returned through the
guarded failure path. The durable checkpoint ends with
pipe-physrw-only-done and cfi-stage-fail (step 38, errno 61 / ENODATA). The
earlier V40 candidate exited at the null-candidate branch and had no
pipe-physrw-only-done checkpoint. This change fixes that early-exit path; it
does not make the cache gate pass.

No physical read/write proof, root continuation, or KernelSU driver load was
enabled in this build. RMG Next's manager step found the KernelSU Manager
application installed and downloaded and verified the KernelSU service, but
the service was only staged for a possible post-root load. The exploit never
reached that point.

The phone did not reboot during the actual V40 run. ADB remained connected,
boot_completed stayed 1, and uptime advanced through the 5 minute 22 second
run. The boot-reason property still displayed kernel_panic,fatal_exception
from a separate crash before the run; it is stale and is not evidence that
the V40 attempt panicked.

## Build and import

The source HEAD was 2ad404bf29de12093d54cf1ee2368016595abe57, with the
working-tree changes to target.h, port/common.h, and port/pipe.c. The build
manifest is build/v40-cachegate-cleanup-20261213/build-manifest.txt.

The AArch64 artifact was 195,480 bytes:

~~~text
SHA-256 3a51dc01d30a587f2fbea4cb49201b133fbaf5287dfcb31d1ccc7cbf62c67cb7
~~~

RMG Next's app-private local-exploit.so had the same hash immediately before
the run and in the recorded run details. The RMG install record also records
the local payload filename and provenance hash. KernelSU service SHA-256 was
bafc40f0166418ec7564578d9f181083b33db6ae9815095a3cf67eba7ba551e9.

The build was restricted to the diagnostic route: cache-table reads and
bounded live pipe-cache rechecks only. Physical read/write proof after
correlation, root continuation, and KernelSU loading were disabled. The run
used one outer attempt with Shizuku. RMG Next's “Disable KernelSU modules”
and “Protect system partitions” settings were on; “Turn the screen off during
a run” was off. No modules were installed. This run cannot evaluate the
module toggle because it did not reach KernelSU loading.

## Cache-gate evidence

The runtime-alias and canonical kmalloc_caches reads each returned all 224
bytes with errno 0, and the two tables matched. The normal and cgroup 1 KiB
cache pointers resolved to the same cache address in this run. This rules out
a failed cache-table read as the reason for the gate miss.

The target page was released and reclaimed with the configured two-cycle
bound. Each cycle used 768 pipe allocations and checked after 192, 384, 576,
and 768 allocations. Every check reported no matching page (page_index = -1,
candidate cache = 0). The global mm-slab count fell from 53 to 47, so that
weaker count-only gate passed, but it did not prove that the exact target page
had returned to the expected pipe cache.

The final app log reported:

~~~text
controlled pipe reclaim ... reclaim=768/768 cycles=2/2 ... slabs=53->47
controlled pipe reclaim rejected: target page is not in the expected pipe cache
pipe reclaim trace has no candidate order-3 page; skipping marker correlation
pipe reclaim trace diagnostic complete found=0 idx=-1
pipe-physrw-summary ... done=0 root=0
~~~

The source now treats a missing candidate as ENODATA and returns failure to
the CFI owner, allowing its normal cleanup to run. The observed gate miss is
consistent with the candidate order-3 page not being reclaimed into the
selected kmalloc-1k cache. It does not show that the cache-table addresses or
the runtime/canonical alias calculation are wrong. It also does not establish
why the allocator did not reuse that page.

## Separate pre-run panic

While replacing the local payload in RMG Next, the ADB connection dropped and
the phone rebooted before the diagnostic was started. Android reported
kernel_panic,fatal_exception and DropBox recorded
SYSTEM_LAST_KMSG_68_20261213_004342_KP. Direct shell reads of /sys/fs/pstore
and /proc/last_kmsg were denied, but the DropBox entry was retrievable. Its
kernel dump is truncated; the surviving fault path is:

~~~text
task: binder:4301_8, TID 13800
try_module_get+0x34
misc_open+0xd0
chrdev_open
do_dentry_open
path_openat
__arm64_sys_openat
Kernel panic - not syncing: Fatal exception
~~~

The saved x0 value at try_module_get was 0x000c631feff7e10e, which is not a
valid kernel module pointer. The dump does not identify the userspace process
or file path, so the timing during the import interaction does not prove that
the file picker caused the panic. No RMG exploit was running then. The later
V40 attempt completed without a reboot.

## KernelSU state after the run

RMG Next's Home status showed KernelSU “Not loaded.” The KernelSU Manager
application was opened after the run and displayed “Niet ondersteund” (“Not
supported”), with the explanation that KernelSU currently supports GKI
kernels. It reported Manager v3.3.0 (32601-2) and the device's
5.4.289-qgki-32192773-abG990BXXSLIZH2 kernel. Read-only ADB checks confirmed
shell UID 2000, SELinux Enforcing, no /dev/ksu node, and no KernelSU module
entry in /proc/modules.

## Follow-up

The null-candidate cleanup fix is verified on-device. The cache-reclaim
problem remains: the exact target page did not enter the expected pipe cache
despite two bounded 768-allocation cycles, while the global slab count
decreased. The next offline review should focus on the lifetime and release
ordering of the selected order-3 page and the pipe allocations, then compare
that sequence with the successful reference ordering. Do not increase the
spray or reclaim limit without a source-based reason. Keep physical
read/write, root continuation, and KernelSU loading disabled until the exact
cache-identity gate passes.

The “Disable KernelSU modules” setting was enabled for this attempt as
requested, but module behavior remains untested. KernelSU was not loaded.

## Local evidence

Captured files are under build/cache-recheck-run-20261213/: the build
manifest, imported-artifact hash, install-history JSON, app log, result
screen and XML, final durable checkpoint, live logcat, KernelSU Manager
screenshot, and the separate pre-run DropBox dump.
