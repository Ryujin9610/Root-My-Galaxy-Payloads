# V57 rtmutex source and crash-site audit (2026-12-11)

This is a read-only analysis of the V57 panic. It does not repeat the
EDEADLK-to-readiness route on the phone.

Device: Samsung Galaxy S21 FE 5G (`SM-G990B`), Android 16 / API 36, firmware
`G990BXXSLIZH2`, kernel
`5.4.289-qgki-32192773-abG990BXXSLIZH2`.

## Kernel-image provenance

The extracted LIZH2 firmware contains the same kernel bytes in
`kernel.bin` and `kernel.Image` (SHA-256
`65345cd2969f22a10749f4b5b31ed631954a749c3cad53292c5edd7d116484c40`). The
image's version string and build stamp match V57's last-kmsg. Its embedded
kallsyms were used to reconstruct a symbolized ELF; this ELF has no DWARF line
tables, but it provides the exact function symbols and machine code. Its
SHA-256 is `ac26e724175922f9c893685927d5d866c42da2fb0f4a8c9f601e84ff76c642db`.
The `rt_mutex_adjust_prio_chain` symbol is at `0xffffffc0103821b8`.

The supplied source baseline's top-level Makefile declares Linux 5.4.289. Its
README says to apply the LIZH2 delta to the G990BXXUGIYJ1 source baseline. The
delta archive contains no replacement for `kernel/locking/rtmutex.c`,
`kernel/locking/rtmutex_common.h`, `include/linux/rtmutex.h`, or
`kernel/futex.c`, so these PI and futex paths come from the supplied baseline.

## Exact firmware binary confirms the old cleanup

The symbolized ELF reconstructed from the exact LIZH2 kernel image contains
`remove_waiter()` at 0xffffffc01038335c. Its disassembly confirms that the
running firmware uses the same wrong-task cleanup as the supplied source:

- `mrs x20, sp_el0` obtains current.
- The function derives the PI lock address from x20, then locks it.
- `str xzr, [x20, #2304]` clears `current->pi_blocked_on`.
- Its later call to `rt_mutex_adjust_prio_chain()` passes x20 as the task
  argument.

The proxy waiter is passed separately in x23; no `waiter->task` is loaded for
the dequeue, blocked-on clear, or chain-walk task. This establishes that the
exact firmware image, not just the source archive, contains the pre-fix
implementation.

This is the vulnerable pre-fix behavior addressed by upstream commit
3bfdc63936dd. Android common carries the same fix in its
[backport 74b647b4](https://android.googlesource.com/kernel/common/+/74b647b4ebe32249d96e79609aa152b85a07039b), which changes `remove_waiter()` to hold
`waiter->task->pi_lock`, clear `waiter->task->pi_blocked_on`, and pass `waiter->task`
to the priority-chain walk. The Linux CVE record assigns this defect
[CVE-2026-43499](https://www.cve.org/CVERecord?id=CVE-2026-43499) and describes
the dangling pi_blocked_on state in proxy-lock rollback.

This upgrades the stale-PI explanation from a source-only possibility to a
confirmed vulnerable cleanup implementation in the target firmware. V57's
caller TID and proxy-waiter TID differ, which is the context in which the old
code operates on the wrong task. The V57 dump still does not expose the
affected mutex's memory, so it cannot prove that this mismatch directly wrote
the invalid cached leftmost value 0x2b3; it is a strong source and binary
match for the failure path, not a byte-for-byte reconstruction of the
corruption.

## Exact faulting access

V57's last-kmsg records:

| Crash evidence | Value |
| --- | --- |
| Faulting PC | `rt_mutex_adjust_prio_chain+0x154/0x890` |
| Fault address (FAR) | `0x2eb` |
| `x0` | `0x2b3` |
| `x23` | `0xffffff802b2d9390` |
| Faulting instruction | `f9401c08`: `ldr x8, [x0, #0x38]` |

The exact firmware image disassembles the sequence from `+0x14c` through
`+0x164` as follows (intervening instructions omitted):

```text
+0x14c  ldr x0, [x23, #0x10]
+0x150  cbz x0, ...
+0x154  ldr x8, [x0, #0x38]
+0x164  cmp x8, x23
```

The five words surrounding the PC match the V57 `Code:` line byte for byte.
In `struct rt_mutex`, the cached leftmost waiter node is loaded from the
waiters field at `lock + 0x10`. In `struct rt_mutex_waiter`, `tree_entry`
starts at offset zero and `lock` is at offset `0x38`. This is the inlined
`rt_mutex_top_waiter(lock)` path: it obtains the cached leftmost node, then
checks that the node's `lock` points back to the same mutex.

At the crash, that cached leftmost value was `0x2b3`. The failed read is
therefore exactly `0x2b3 + 0x38 = 0x2eb`: the kernel tried to read the
`lock` field through an invalid low waiter-node pointer. The immediate fault
is a malformed `rt_mutex` waiter-tree pointer during PI-chain traversal. It is
not the initial load of the scheduler target's `task->pi_blocked_on` field.

## EDEADLK cleanup path worth investigating

The source exposes a plausible way the preceding V57 error path could leave
stale PI state:

1. `futex_wait_requeue_pi()` creates its `rt_mutex_waiter` on the blocked
   task's kernel stack and stores its address in `q.rt_waiter`.
2. `task_blocks_on_rt_mutex()` records that proxy waiter in the proxy task's
   `pi_blocked_on` before doing the full PI-chain walk. V57's proxy waiter
   (TID 26314) and target-lock owner (TID 26315) differ, so this is not the
   early `owner == task` return. The pre-CMP snapshot also shows TID 26315 in
   `rt_mutex_wait_proxy_lock`, consistent with the chain-walk path.
3. If proxy lock startup returns an error, `rt_mutex_start_proxy_lock()` calls
   `remove_waiter()`. That helper removes the lock waiter but clears
   `current->pi_blocked_on` rather than `waiter->task->pi_blocked_on`.
4. V57's `FUTEX_CMP_REQUEUE_PI` caller was TID 6628, while the proxy waiter was
   TID 26314. The helper therefore runs in a different task context from the
   task whose stack waiter was installed. If the EDEADLK came from the full
   chain walk, the proxy task's `pi_blocked_on` can remain pointed at the
   stack waiter after its futex call returns.

V57 later called `sched_setattr()` on TID 26314, which enters
`rt_mutex_adjust_pi()` and walks PI state. This makes the cleanup mismatch a
concrete suspect for stale state feeding that later traversal.

The mismatch does not, by itself, prove how the cached leftmost pointer became
`0x2b3`. The V57 dump contains no kernel-memory snapshot of the affected mutex,
and the invalid cached node may reflect another corruption or an additional
race during the PI-chain walk. The audit identifies the exact faulting field
and a plausible upstream state-lifetime problem; it does not identify a single
proven write that produced the bad tree value.

## What the V61/V62 controls establish

V61's same-value scheduler call and V62's +1 nice step both succeeded only
after a positive requeue, waiter return, and full PI cleanup. They show that
`sched_setattr()` and a nice increment are not sufficient to reproduce the
panic in that cleaned-up route. They do not test the stale/error state from
V57. The positive-route results are recorded in the [V61 report](SM-G990B-G990BXXSLIZH2-V61-20261211.md)
and [V62 report](SM-G990B-G990BXXSLIZH2-V62-20261211.md).

Do not rerun V57's EDEADLK-to-readiness sequence or another owner-chain
EDEADLK cycle. The exact firmware binary confirms the defective cleanup, and a
user-space diagnostic cannot repair it. The V58 abort build remains offline;
the positive-requeue V61/V62 controls do not exercise this error cleanup.
Further work should stay on read-only payload/source analysis unless a patched
vendor kernel becomes available. Do not flash a kernel or system partition on
this device.

## Local evidence

The saved panic evidence is in the ignored local directory
`build/pi-trigger-dynamic-three-role-cpu-selector-v57-20261211/`, especially
`postreboot-last-kmsg.txt` and `rmg-pipe-oracle-checkpoint-v57.log`. The exact
kernel image, recovered ELF, kallsyms, and recovery log are in the workspace-
only directory `work/firmware-G990BXXSLIZH2/` beside the payload repo; the
supplied source archives are in
`C:\Users\admin\Desktop\kernel source\rmg-v22-kernel-source-audit\`.
