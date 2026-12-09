# SM-G990B G990BXXSLIZH2 — Candidate C fops readback (2026-12-05)

## Purpose

Candidate C was built to check the fake file_operations table immediately after the readiness route and before the CFI write or post-CFI scan. It targeted the exact Galaxy S21 FE SM-G990B, Android 16 fingerprint samsung/r9qxeea/r9q:16/BP2A.250605.031.A3/G990BXXSLIZH2:user/release-keys, kernel 5.4.289-qgki-32192773-abG990BXXSLIZH2.

The preceding Candidate B panic reported a CFI target of 0x5353535353535353 from filp_close+0xb8. Matching-kernel disassembly maps that PC to the CFI slowpath for the indirect file_operations.flush callback. This run checked whether the fake table already contained the 0x53 value after the route.

## Build

Candidate C uses one guarded readiness route, durable checkpoints, and fops readback. The target defines FOPS_FLUSH_OFF as 0x78, writes zero to that slot, reads back owner, llseek, read, write, and flush, and runs the readback when route_signal is positive even without prior canary/ring-delta evidence.

The AArch64 payload was 162,744 bytes with SHA-256 d734df8fe87716ef8043c3e26fe0a1e77f0c1fea7bee67468bab15f0dff40870. RMG Next 0.13+local.af081c2 (29058716) imported the local file and reported the matching hash. The phone used Shizuku and the exact SM-G990B / kernel 5.4.289 support profile.

The build did not write the CFI configfs trigger, prepare post-CFI pipes, run physical read/write, continue to root, or build or stage a root helper. The route itself redirected ashmem_misc.fops to the temporary table and retained backing pages until reboot.

## Run result

The initial controlled-mm scan selected a complete 34-object group after 88 attempts across four groups. Occupancy was 22, 5, 27, and 34. The readiness trace recorded one blocked waiter, one overlay call, one successful route, and route_signal=1.

The ashmem fops readback returned eight bytes and matched the expected fake-table pointer. Every checked slot matched: owner was zero; llseek, read, and write had their expected values; and flush at offset 0x78 read as zero. The result was mismatch_mask=00000000.

The payload stopped at readiness-trigger-safety-stop, attempt 1, step 42, with cfi_entered=0, physrw disabled, and root disabled. RMG Next displayed generic code 255 at Running kernel exploit because the diagnostic stopped before the later stages. This was not a successful root or KernelSU run.

## Interpretation

Candidate C shows the freshly installed fake table had a null flush slot immediately after the readiness route. That makes a missing flush initializer in that table an unlikely explanation for Candidate B's 0x53 target at that checkpoint.

Candidate C did not reach Candidate B's CFI write or post-CFI memory churn. It does not rule out a later overwrite of the same table, a different file_operations object being closed, or another callback lifetime/corruption path. The exact origin of 0x5353535353535353 remains unresolved. Candidate B must not be rerun unchanged.

The matching vmlinux is /home/mick/build/r9q-kernel-symbolize-20261129/out/vmlinux, SHA-256 3a6bca79b7ddb6176196ac960bd895f7ffd8364e1a5123ff95567644f9813a2e, Build ID 0f602ea2be34f024. In filp_close, +0x28 loads x21 from [x8,#120], the flush slot; the CFI slowpath call at +0xb4 returns to +0xb8; the checked indirect call through x21 is at +0x48. The local disassembly excerpt is in the ignored build directory.

## Cleanup and device state

Before cleanup, the phone remained on boot ID b7a5c8e9-bb0c-4e71-9a45-fd27e738d76f. An ADB reboot released the retained pages and returned on boot ID 75ff9fd6-0a7b-449e-b2e0-0785a847c395. Android reported boot complete on the same fingerprint and kernel 5.4.289. SELinux was Enforcing, and /dev/ksu, /proc/ksu, /sys/class/misc/ksu, and /sys/module/kernelsu were absent. No partition write or module installation occurred.

The build manifest, flags, RMG Next screenshot, UI hierarchy, and before/after state captures are retained locally under build/fops-flush-readback-20261205c/. The directory is ignored by git; the address-independent findings are recorded here and in the [device investigation](SM-G990B-G990BXXSLIZH2.md) and [crash investigation](SM-G990B-G990BXXSLIZH2-crash-investigation.md).
