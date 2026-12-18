#!/usr/bin/env bash
set -eu

cd "$(dirname "$0")"
bin="${ANDROID_NDK_HOME:?}/toolchains/llvm/prebuilt/linux-x86_64/bin"
src=../../main/cpp/third_party/xdl
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT

run_test() {
  "$bin/$1-clang" -std=c11 -O2 -Wall -Wextra -Werror -static xdl_dsym_test.c "$src"/xdl_*.c -ldl -o "$out/test"
  shift
  "$@" "$out/test"
}

run_test aarch64-linux-android21 qemu-aarch64
run_test armv7a-linux-androideabi21 unshare --user --map-root-user --pid --fork qemu-arm
