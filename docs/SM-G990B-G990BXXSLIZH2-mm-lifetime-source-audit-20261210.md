# SM-G990B mm_struct and proc-mem lifetime source audit

Offline source review performed 2026-12-10 for the S21 FE 5G `SM-G990B` running `G990BXXSLIZH2`, Android 16, kernel `5.4.289-qgki-32192773-abG990BXXSLIZH2`.

## Source provenance and limits

The Samsung source README says to start from kernel source `G990BXXUGIYJ1`, then apply the `G990BXXSLIZH2` kernel update. The base `Makefile` reports Linux 5.4.289. The local source archive and its components were recorded with these SHA-256 values:

- Outer source archive `SM-G990B.zip`: `FDDDAD4657D0947106CF6CC6BBFB99C0C495ED48259F7FFB9290E92E7FBFFABE`.
- Firmware delta ZIP: `99A10D6E5A385292B84E21AEFAC5996FA287BAF4F4E63744F20D6ABF65FC86F7`.
- Firmware delta kernel tar: `74CF6369F004F18F24379EF600FA08DD2470F8506CAB53647412FD9358E3E9CD`.
- Base `Kernel.tar.gz`: `B6888B1458A3895B6F261ECC930E95B7B8353AC808269A2534247DCAF582224C`.

The firmware delta file list contains `Kernel/fs/proc/base.c`; it does not contain `Kernel/fs/file_table.c` or `Kernel/kernel/fork.c`. The task-work and ARM64 user-return code also have no update entries. Per Samsung's supplied recipe, those paths therefore come from the base archive. This is a package-level reconstruction, not a byte-for-byte comparison against the kernel image running on the phone.

The target delta and base copies of `proc_mem_open()` and `mem_release()` are identical in the reviewed snippets. Relevant local source locations are under the ignored `build/source-audit/firmware-update/Kernel/` and `build/source-audit-20261208/base-ref/` directories.

Key function locations in those extracted files:

- Proc-mem open/release: `fs/proc/base.c:878` and `:1026` in both base and delta.
- `get_task_mm()`, `mm_access()`, `__mmput()`, `mmput()`, and `__mmdrop()`: base `kernel/fork.c:1271`, `:1288`, `:1140`, `:1164`, and `:736`.
- `mmgrab()` and `mmdrop()`: base `include/linux/sched/mm.h:34` and `:41`.
- `close()`/`fput()` path: base `fs/file.c:617`, `fs/open.c:1200`, and `fs/file_table.c:335,420`.
- Task-work enqueue/run and ARM64 return-to-user path: base `kernel/task_work.c:28,90`, `include/linux/tracehook.h:158,179`, and `arch/arm64/kernel/signal.c:893,923`.
- Samsung hooks: base `fs/file_table.c:46,104,359`, GKI `security/samsung/five/gki/five_main.c:450`; recovered config `kernel.config:6771-6772,6869-6871`.

## Reference lifetime

In the base source, `get_task_mm()` obtains a `mm_users` reference with `mmget()`, and `mm_access()` returns that reference. `proc_mem_open()` then calls `mmgrab()` to add an independent `mm_count` pin for the proc file and calls `mmput()` to release the temporary `mm_users` reference. The file stores the `mm_struct` in `private_data`; the proc-mem `mem_release()` callback calls `mmdrop()`.

When a process releases its address space, `mmput()` reaching zero `mm_users` invokes `__mmput()`, which in turn calls `mmdrop()` for the address-space reference. `mmdrop()` decrements `mm_count`; only its final reference invokes `__mmdrop()`, which calls `free_mm()`. The proc-mem FD can therefore keep the `mm_struct` allocated after its process exits, but closing the last file reference releases that pin. Other outstanding `mm_count` references can still keep the object alive.

## Close and `fput` ordering

The ordinary close path is `close()` → `__close_fd()` → `filp_close()` → `fput()`. When `fput_many()` drops the final `struct file` reference in a userspace task, it queues `____fput()` with `task_work_add(..., true)`. That marks the task for resume work. On ARM64, `do_notify_resume()` calls `tracehook_notify_resume()`, which calls `task_work_run()` before returning to userspace. `__fput()` invokes the file's `.release` callback, so the ordinary successful task-work path should run proc-mem `mem_release()` before the payload continues after `close()`.

The base implementation has a delayed-work fallback if `task_work_add()` cannot queue the callback, including when a task is already exiting; it also uses that route outside ordinary userspace task context. Those cases are not the normal close path for the live RMG collector process. Thus generic `fput` deferral is not a strong explanation for an unchanged slab snapshot taken after a successful userspace close. This conclusion depends on the supplied base-plus-delta recipe matching the running kernel and on `fput_many()` reaching its ordinary task-work branch.

## Samsung-specific hooks

The recovered matching kernel configuration has `CONFIG_SEC_DEBUG_FPUT_WATCHDOG=y` with a 180-second timeout. The watchdog wraps `__fput()` to report an unusually long file cleanup; it does not replace the ordinary `fput` dispatch or `mm_count` operations.

The configuration also enables `CONFIG_FIVE=y` and `CONFIG_FIVE_GKI_10=y`. Samsung's `__fput()` calls `five_file_free()` before the file's `.release` callback. The GKI implementation returns immediately for non-regular files; for regular files it handles file-integrity signature and last-writer state. It does not modify `mm_count` or call `mmdrop()`. This hook may add work to file cleanup, but the reviewed implementation does not explain a retained `mm_struct` reference.

The firmware delta does not replace `fput_many()`, `mem_release()`, `mmput()`, or `mmdrop()`. The base `mmdrop()` calls `__mmdrop()` synchronously on the final reference. No Samsung-specific change to that reference-count rule was found in the supplied update set.

## Interpretation

V31's selected FDs were closed successfully, yet the global `mm_struct` count stayed at 442 / 13 slabs after every close and throughout the watch. V32 and V33 began at that same elevated count; V33 added no further increase. Given the normal task-work ordering above, a not-yet-run final `fput` is less likely to explain the stable post-close result. The observations remain compatible with another reference keeping some objects alive, ordinary allocations offsetting frees in the global slab counters, or differences between the supplied source recipe and the running kernel. `/proc/slabinfo` cannot identify which objects changed or which reference remains.

## V34 collector-to-kernel lifetime mapping

The V34 code path does create a separate child address space for each candidate. [`clone_leak_child()`](../src/targets/r9q-G990BXXSLIZH2/port/util.c#L1073) calls `clone(SIGCHLD, ...)` without `CLONE_VM`. In the supplied 5.4.289 base source, `copy_mm()` therefore calls `dup_mm()`, which allocates a new `mm_struct` from `mm_cachep`; that cache is named `mm_struct`. The relevant kernel code is `kernel/fork.c:1411-1483` and `:2858-2864` in the extracted base tree.

The parent then [`open_memfd()`](../src/targets/r9q-G990BXXSLIZH2/port/util.c#L1099) opens `/proc/<child>/mem` before waiting for the child. In the reviewed firmware `proc_mem_open()`, `mm_access()` obtains the child mm, `mmgrab()` adds a separate `mm_count` reference, and `mmput()` drops the temporary `mm_users` reference. The file stores that mm pointer in `private_data`; `mem_release()` later drops the pin with `mmdrop()`.

[`controlled_leak_mm()`](../src/targets/r9q-G990BXXSLIZH2/port/util.c#L1523) waits for and reaps the child before returning a successfully matched FD. The V34 caller [`run_mm_retention_dose_control()`](../src/targets/r9q-G990BXXSLIZH2/port/util.c#L2445) stores 16 distinct matched slot addresses and leaves those FDs open until the release phase. The V34 checkpoint records 16 child-reaped events, 16 retained slots in one group, 19 total payload FDs while held, and 16 successful closes. The matcher applies four futex-collision constraints (`KSNITCH_COLLISIONS=4`); this supports the address identification but does not independently inspect the kernel object's reference count.

Taken together, the source and run log support that the 16 open proc-mem files held references to 16 distinct child `mm_struct`s after their children exited. They do not prove each pointer's identity at the kernel level, and the unchanged 442 / 13 global slab reading does not negate the source-defined pin. Slabinfo reports a net cache-object count; it cannot attribute allocations or frees to these children, and the V34 checkpoints did not capture a slab sample after each individual retention. Background mm allocation/free activity can mask a small transient cohort in the aggregate.

## V35 per-retention samples and SLUB accounting

V35 added `mmcollect-retain-step-01` through `mmcollect-retain-step-15`, sampling `/proc/slabinfo` after each successfully matched descriptor had been retained and its child reaped. The exact profile and local V35 artifact were used. The bounded scan hit 128 candidate attempts, logged 129 child-reaped events because one hinted attempt used its fallback pass, and retained 15 unique slots in target group 0; its 16-slot dose was not reached. It then closed all 15 retained descriptors successfully. Payload FDs moved from 3 to 18 while held and returned to 3. There were 105 duplicate and 8 off-target candidates, with no child or scan timeout.

All 15 per-retention checkpoints and the before, held, and after-close resource checkpoints reported `mm_active=442`, `mm_objects=442`, and `mm_slabs=13`. Six read-only post-run samples through 11:14:15 local time matched those values on the same boot. V34 had reached its 16-slot dose in 16 attempts, so the change from 16/16 to 15/128 shows that candidate collection varied between runs. Neither result identifies the ownership or lifetime of an individual object.

The recovered device config has `CONFIG_SLUB_DEBUG=y`, `CONFIG_SLUB=y`, and `CONFIG_SLUB_CPU_PARTIAL=y` (`build/source-audit/device-slab-config.txt`). In the supplied base `mm/slub.c`, `node_nr_objs()` returns `n->total_objects`; `count_partial()` walks only `n->partial` and sums free objects in that list; `get_slabinfo()` sets `active_objs` to total objects minus those partial-list frees. Free objects in CPU-local slabs and CPU-partial lists are not part of that subtraction. Therefore allocation or release through those per-CPU freelists can leave `/proc/slabinfo` `active_objs` unchanged, and `num_objs` / `num_slabs` remain unchanged when the allocator reuses existing slab pages. The V35 checkpoints improve timing resolution but are still not a per-object `mm_count` measurement. This SLUB accounting is a concrete reason the unchanged values do not contradict the `mmgrab()`/`mmdrop()` lifetime in the reviewed source.

V35 does not explain a missing `/dev/ksu`: the collector-only main branch returns status 42 before FOPS, root continuation, and KernelSU loading. RMG Next's code 255 was the wrapper result for that deliberate stop, and the app's KernelSU and root-continuation options were disabled. No CFI, physical read/write, root continuation, or KernelSU attempt was made.

## Standalone proc-mem cache-growth control

On 2026-12-10, `support/diagnostics/mm_proc_control.c` was built as a small AArch64 Android executable and run directly through ADB as UID 2000 (`shell`), outside RMG Next. It opened 16 ordinary `/proc/<pid>/mem` files while their child processes were alive, released and reaped every child, then held the 16 descriptors for 120 seconds. All 16 opens and reaps succeeded, and the helper closed all 16 descriptors at the end of the hold.

A separate ADB shell sampled `/proc/slabinfo` 115 times at roughly 1.15-second intervals, from device uptime 12952.56 through 13082.83. Before the allocation burst, including while the 16 reaped-child descriptors were held, every sample reported 442 active objects, 442 total objects, and 13 slabs. A second independent helper invocation created 128 fresh child processes and kept them alive for 20 seconds. At uptime 12970.71, the independent sampler observed the cache grow to 544 active objects, 544 total objects, and 16 slabs. This is three new slabs of 34 objects each. All 128 burst children exited and were reaped; all samples through the end of the watch, including those after the 16 held descriptors closed, remained at 544 objects / 16 slabs.

The result shows that this unprivileged ADB view of `/proc/slabinfo` does register slab expansion under demand. Its flat value during the 16-FD hold does not show whether any particular `mm_struct` is pinned. The burst's 128 live processes correspond to 128 new address spaces, while the reported object capacity rose by 102; if background activity was otherwise stable, the difference is consistent with at least 26 allocations using already-existing slab capacity. The unchanged value after all burst children and held descriptors were gone also confirms that global slabinfo does not promptly count object releases or slab-page return. This is compatible with the reviewed SLUB accounting, including CPU-local and CPU-partial free objects, but it does not measure `mm_count` or identify ownership.

The phone kept the same boot ID, firmware fingerprint, and kernel; `low_power=0`, SELinux remained Enforcing, shell UID remained 2000, and available memory was about 1.97 GB at the final check. No RMG payload, exploit stage, root continuation, or KernelSU load ran. The temporary helper was removed from the device after the run. The local raw sampler output and run summary are under `build/mm-proc-control-20261210/run-20261210/`.

The standalone check confirms that slabinfo can show new slab allocation, but the counters cannot prove whether the retained 16 FDs kept individual objects alive. The paired follow-up attempted a retained-FD versus immediate-close comparison; its boot baselines varied, so the one-slab growth difference is inconclusive. Direct proof still requires per-object refcount observation or kernel-side tracing unavailable to the current shell.

## Immediate-close comparison attempt

The helper gained an `immediate-close` mode for a matched follow-up. It opens each `/proc/<pid>/mem` while the child is alive, closes the file before releasing the child, then reaps the child and observes the cache for the same 120-second window as the retained-FD case. Both conditions used 16 children and the same independent 128-process, 20-second burst.

On the immediate-close boot, a 24-sample settled baseline was 476 objects / 14 slabs. The burst raised the cache to 544 / 16, a change of +68 objects / two slabs, and all samples remained there through the 120-second watch after the burst children exited. On the separate retained-FD boot, the stable baseline was 408 / 12; 16 proc-mem descriptors stayed open for 120 seconds after their children were reaped. The same burst raised the cache to 510 / 15, a change of +102 objects / three slabs. It stayed there after the burst exited and after all 16 retained descriptors closed.

The settled baselines differed by 68 objects / two slabs, and a third clean boot remained at 442 / 13 rather than matching 408 / 12. The one-slab difference in observed growth is therefore inconclusive: background allocation and cache state varied more than the effect being tested. No additional unpaired condition was run. The counters still demonstrate slab growth and continued to show the high-water allocation after cleanup, but they do not prove that the held descriptors account for particular live `mm_struct` objects. Direct `mm_count` attribution remains unavailable to the unprivileged shell.

The phone stayed on the expected firmware and kernel, `low_power=0`, SELinux Enforcing, and shell UID 2000. All child processes were reaped, both sets of 16 proc-mem descriptors closed, and the temporary helper was removed. No RMG payload or root stage ran.

See the [paired proc-mem control report](SM-G990B-G990BXXSLIZH2-proc-mem-paired-control-20261210.md), [standalone proc-mem control report](SM-G990B-G990BXXSLIZH2-proc-mem-control-20261210.md), [V33 matched-hint control report](SM-G990B-G990BXXSLIZH2-V33-20261210.md), [V34 retention-dose report](SM-G990B-G990BXXSLIZH2-V34-20261210.md), [V35 per-retention report](SM-G990B-G990BXXSLIZH2-V35-20261210.md), [main device report](SM-G990B-G990BXXSLIZH2.md), and [crash investigation](SM-G990B-G990BXXSLIZH2-crash-investigation.md).
