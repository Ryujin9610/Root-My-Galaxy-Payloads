# SM-G990B LIZH2 V27 next-stage source review

## V28 follow-up (2026-12-09)

V28 added descriptor restoration checks and the post-correlation read-only
proof path, but the single hardware run missed the pipe-cache gate and did not
reach marker correlation. A delayed kernel panic followed on the same boot.
Source review found that CFI failure cleanup leaves `ASHMEM_MISC_FOPS`
redirected when no pipe candidate exists, retaining the backing page until a
reboot; that is consistent with the later `misc_open()` panic but is not yet
proven. See the [V28 run report](SM-G990B-G990BXXSLIZH2-V28-20261209.md)
before planning another device attempt.

Date: 2026-12-09

## What V27 established

V27 verified the candidate slab-cache gate and correlated one live pipe buffer with its own marker: pipe index 661 of 672, marker `0x524d475000000296`. The marker was read with the existing `kernel_read_data()` path. The run did not call `pipe_phys_read_data()` or `pipe_phys_write_data()`, and it stopped before the scratch physical read/write proof and root continuation. The result therefore does not validate the forged-pipe data access path.

## Existing proof target and effects

The target-specific stride is `MM_STRUCT_SZ=0x3c0`; the order-3 block is `ORDER3_SIZE=0x8000`. That gives 34 complete strides (`34 * 0x3c0 = 0x7f80`) and a 128-byte tail. `run_pipe_physrw_scratch_proof()` chooses the tail start at `page_base + 0x7f80`, then the 64-bit target at `+0x40`. For the V27 run's `page_base=ffffff802a538000`, those addresses would have been `ffffff802a53ff80` and `ffffff802a53ffc0`.

The payload builder clears its full skb buffer before populating named objects. At runtime, the proof independently requires its 23-byte string region and 8-byte region to read as zero before proceeding. If enabled, it writes a 23-byte marker and a 64-bit marker, verifies those values through the configfs read and pipe read paths, then tries to restore the saved zero values. This is a bounded target but still a real kernel-memory write. Its proof-only path stops before Android root installation; it must not be described as read-only.

## Cleanup gap in pipe descriptor helpers

`pipe_phys_read()` and `pipe_phys_write()` save the selected pipe's `struct pipe_buffer`, replace its page/offset/length/ops/flags fields through `kernel_write_data()`, perform a pipe operation, and write the saved descriptor back. The restoration write's return value is ignored, the restored descriptor is not read back and compared, and an unsuccessful or short descriptor-install write returns without attempting restoration. The scratch proof's target-data restoration has a separate fallback through `kernel_write_data()`, but that does not close this pipe-descriptor cleanup gap.

Relevant source:

- [`pipe.c`: temporary pipe-buffer redirection](../src/targets/r9q-G990BXXSLIZH2/port/pipe.c#L1342)
- [`pipe.c`: pipe read/write dispatch](../src/targets/r9q-G990BXXSLIZH2/port/pipe.c#L1413)
- [`pipe.c`: scratch proof and target-data restoration](../src/targets/r9q-G990BXXSLIZH2/port/pipe.c#L1498)
- [`pipe.c`: proof-only physical-RW entry](../src/targets/r9q-G990BXXSLIZH2/port/pipe.c#L1682)
- [`pipe.c`: marker correlation and proof dispatcher](../src/targets/r9q-G990BXXSLIZH2/port/pipe.c#L1704)
- [`fops.c`: diagnostic stop versus proof-only branch](../src/targets/r9q-G990BXXSLIZH2/port/fops.c#L6725)
- [`util.c`: skb payload zeroing](../src/targets/r9q-G990BXXSLIZH2/port/util.c#L1118)
- [`target.h`: target-specific mm stride](../src/targets/r9q-G990BXXSLIZH2/target.h#L23)

## Recommended sequence

1. Harden pipe-buffer descriptor updates: record whether a descriptor write may have begun, attempt restoration on every exit after that point, require full-length writes, then read the descriptor back and compare every saved field. If restoration cannot be verified, stop immediately and report it distinctly. Keep root continuation disabled.
2. Add a bounded pipe-read-only diagnostic. After V27's marker correlation, read the same zeroed tail via `kernel_read_data()` and through the forged-pipe read path, compare both results, verify the saved pipe descriptor was restored, and stop. This does not write the scratch target bytes, although it still transiently changes the kernel pipe-buffer descriptor through the existing configfs write path.
3. Only after that succeeds should the separately guarded reversible scratch read/write proof be considered. It writes the two small marker regions described above and attempts restoration; root remains disabled for that run.

No change to the phone or payload was made during this source review. No physical read/write proof or root continuation was run.
