#!/usr/bin/env bash
set -euo pipefail

repo="$(cd "$(dirname "$0")/../.." && pwd)"
ndk_root="${ANDROID_NDK_HOME:-/home/mick/tools/android-ndk-r27c}"
cc="$ndk_root/toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android30-clang"
build_dir="${RMG_DIAG_BUILD_DIR:-$repo/build/mm-proc-control-20261210}"
mkdir -p "$build_dir"

"$cc" -O2 -Wall -Wextra -Werror -fPIE -pie \
  "$repo/support/diagnostics/mm_proc_control.c" \
  -o "$build_dir/mm_proc_control"

sha256sum "$repo/support/diagnostics/mm_proc_control.c" \
  "$build_dir/mm_proc_control" > "$build_dir/sha256.txt"
