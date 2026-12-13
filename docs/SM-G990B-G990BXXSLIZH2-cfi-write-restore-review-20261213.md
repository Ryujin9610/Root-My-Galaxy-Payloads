# SM-G990B CFI write and restore source review (2026-12-13)

## Scope

This is a read-only review of the stage after the successful pointer-readback
result. No artifact was built, imported, or run for this review. The previous
[pointer-readback report](SM-G990B-G990BXXSLIZH2-cfi-pointer-readback-20261213.md)
records the one successful eight-byte read of the expected
`ashmem_misc.fops` pointer.

The earlier [alternate-entry-path review](SM-G990B-G990BXXSLIZH2-V69-V70-20261212.md#alternate-entry-path-assessment)
already found no independent trigger in this port. Its normal and compat
waiters use the same PI futex operations. The positive-requeue V59 control
completes normal PI cleanup and does not establish the stale waiter state
used by the current CVE-specific route. Therefore the source review below
does not identify a safe way past the existing `EDEADLK` route.

## CFI diagnostic sequence

`try_cfi_stage()` begins by setting `fops_backing_retention_required`. The
normal CFI write path then:

1. Optionally checks that the global fops pointer and the five fake-table
   slots match before and after opening the ashmem descriptor when
   `RMG_DIAG_CFI_FOPS_PREWRITE_READBACK` is enabled.
2. Writes the benign string `CFI_FRIENDLY_CONFIGFS_BIN_WRITE_OK` through the
   configfs callback to `binwrite_target`. In the R9Q `PAGE_PAYLOAD_FOPS`
   setup, that target is `payload_base + SCRATCH_OFF`, inside the retained
   payload page.
3. Writes `NOOP_LLSEEK_CFI` into the fake table's `llseek` slot with
   `repair_fake_fops_llseek()`, then reads the string back from the scratch
   target and compares all bytes.
4. With `RMG_DIAG_CFI_FOPS_READBACK_STOP`, reads back the fake table's flush
   slot and all five slots, records the result, and jumps to failure cleanup
   before pipe preparation, physical read/write, or root continuation.

This is a meaningful next diagnostic only after the trigger route is safe.
The stop mode executes a kernel-mediated write; its guard disables later
stages but does not make the earlier PI-futex route safe.

## Cleanup and device state

When a CFI write was attempted, the failure path tries to restore the global
`ashmem_misc.fops` pointer only if a pipe-buffer page and index are already
available. Before that pipe state exists, the code intentionally skips the
restore because a configfs write to kernel `.data` can hit
`HARDENED_USERCOPY` and panic on this firmware. It then attempts to clear the
fake table's owner field. Consequently, the post-CFI readback-stop path can
leave `ashmem_misc.fops` pointing at the fake table.

The dispatcher calls `retain_route_backing_if_needed()` before returning from
diagnostic modes. That starts the allocation keeper, and the CFI write/readback
stop then sleeps indefinitely to keep its process state alive. A normal reboot
is required to release the retained mappings and clear the temporary global
pointer. This matches the pointer-readback run's recorded reboot procedure;
it is not a clean return to the ordinary launcher state.

The relevant implementation is in [`fops.c`](../src/targets/r9q-G990BXXSLIZH2/port/fops.c#L6852),
the payload scratch target is set in [`util.c`](../src/targets/r9q-G990BXXSLIZH2/port/util.c#L1348),
and retention and the diagnostic hold are in [`main.c`](../src/targets/r9q-G990BXXSLIZH2/port/main.c#L4279).

## Recommendation

Do not run the CFI write/readback stop on the phone yet. The last confirmed
readback run and the CPU6-preferred COW build still use the owner-chain
`FUTEX_CMP_REQUEUE_PI` route; it returned `EDEADLK`, and the exact firmware
audit links that cleanup path to the observed rtmutex panic. A downstream
stop cannot undo state damaged inside the futex syscall.

The next work should remain offline. The
[fix comparison](SM-G990B-G990BXXSLIZH2-rtmutex-fix-comparison-20261213.md)
confirms that the upstream cleanup fix removes the vulnerable state this
payload needs; the positive-requeue and compat paths do not preserve it. A
different trigger/vulnerability design is required before another phone
attempt. The current payload remains a useful baseline because its
pointer-readback result is positive evidence, while this CFI stop's reboot
requirement is now documented.
