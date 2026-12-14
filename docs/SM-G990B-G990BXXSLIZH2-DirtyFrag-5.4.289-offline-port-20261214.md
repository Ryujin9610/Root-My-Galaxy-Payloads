# SM-G990B DirtyFrag 5.4.289 offline port (2026-12-14)

## Target snapshot

- Device: Samsung Galaxy S21 FE `SM-G990B` (`r9q`).
- Firmware: `G990BXXSLIZH2`, Android 16 / API 36.
- Kernel: `5.4.289-qgki-32192773-abG990BXXSLIZH2`.
- Work performed: source/config applicability review and an offline RMG Next
  helper-module build/integration.
- No CVE trigger, module load, rooting step, or flash was performed on the
  phone during this pass.

## Was the CVE-2026-43284 trigger tested on this phone?

No. The prior RMG Next version check rejected this 5.4 kernel before its first
page-cache write, because the release lacks the `android<N>` token and the
module table had no Android 16 / Linux 5.4 entry. The existing settings being
enabled do not show that the DirtyFrag path ran. The earlier
[alternative LPE review](SM-G990B-G990BXXSLIZH2-alternative-LPE-leads-20261214.md)
also found no retained DirtyFrag or CVE-2026-43284 run result.

## Source/config applicability

The target config enables `CONFIG_XFRM_USER`, `CONFIG_INET_ESP`, and
`CONFIG_INET6_ESP`; `CONFIG_AF_RXRPC` is disabled. In the inspected 5.4.289
source, RMG Next's `splice(pipe → UDP socket)` follows
`generic_splice_sendpage()` / `pipe_to_sendpage()` to `udp_sendpage()` and
`ip_append_page()`. The IPv4/IPv6 ESP receive paths have a no-COW fast path
for uncloned skbs without a frag list. The inspected networking files do not
mark these pipe/page-cache frags with `SKBFL_SHARED_FRAG`, and the SLIZH2
source overlay does not replace those files. This is a strong source-level
match for the behavior fixed by CVE-2026-43284, not proof of a page-cache
write on the live phone.

The upstream V4bel PoC is reported to rely on `MSG_SPLICE_PAGES`, which is
not available on pre-6.5 kernels. RMG Next uses the hardened DFRoot-style
chain with a `crash_dump64`/`splicehelper` bridge. A public research report
records a user-observed success for that fork on a different Samsung
5.4.274 build and labels it experimental rather than maintainer verified.
This is a useful nearby result, not evidence that the SM-G990B's 5.4.289
build succeeds. See the [Linux CVE
announcement](https://kernel.googlesource.com/pub/scm/linux/security/vulns/%2B/refs/heads/master/cve/published/2026/CVE-2026-43284.mbox),
[5.4 research report](https://github.com/Jean7z/temporary-root-samsung-5.4-research),
and [issue noting the upstream/hardened-fork distinction](https://github.com/fynks/awesome-temporary-root/issues/42).

The target kernel config has `CONFIG_USER_NS` disabled, so an ordinary app
cannot get `CAP_NET_ADMIN` through an unprivileged user namespace. The RMG
Next `StageHop` source routes the DFR receiver through Android
`network_stack`, which is documented in that source as holding
`CAP_NET_ADMIN` and `netlink_xfrm_socket`. Whether that hop succeeds on this
Android 16 build is still unknown.

## Offline port result

An Android 16 / kernel 5.4 helper module was built against the target
`.config` and `Module.symvers`. The port sets the target SELinux enforcing
field at byte offset 1, uses a direct AArch64 relocation to exported
`sprint_symbol` as its symbol-scan anchor, and disables CFI only in the init
function that calls the dynamically located `kallsyms_lookup_name`.

The resulting `dirtyfrag-android16-5.4.ko` is 9,272 bytes, AArch64
relocatable, has exact SLIZH2 vermagic, and has SHA-256
`64196f0976ae7c8b7f9fe40abdbb6b237b79649ebb6ff1c65bc8a635fbfe01e1`.
Its target symbol CRCs matched the provided `Module.symvers`. The helper
build used Clang 21 while Samsung built the kernel with Clang 11; this is a
toolchain difference and has not been validated by loading the module on the
phone.

RMG Next's offline branch adds exact-release routing for the module and
rejects other 5.4 releases. Its DFR path now performs version and module
selection before the first page-cache write. Both native paths embed the
same module, and `:app:assembleDebug` succeeded with the helper present in
both APKs. Those debug APKs were not installed.

## Next validation

When the phone is available, make one diagnostic run from RMG Next using the
exact **Device** payload tier, with the module-loading step enabled. Then
check the run report, KernelSU Manager status, and `/dev/ksu` state. This
offline build is not yet evidence that the CVE trigger succeeds, that the
module initializes, or that KernelSU registers. No partition flashing is
part of this test path.
