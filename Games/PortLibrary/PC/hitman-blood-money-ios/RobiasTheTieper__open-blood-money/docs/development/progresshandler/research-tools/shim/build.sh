#!/bin/sh
set -e
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../../../.." && pwd)
out="$root/build/ph/shim"
mkdir -p "$out/lib32" "$out/lib/x86_64-linux-gnu"
clang -m32 -O1 -shared -fPIC -nostdlib -fno-builtin -o "$out/lib32/libph.so" "$here/dump.c"
clang -O1 -shared -fPIC -nostdlib -fno-builtin -o "$out/lib/x86_64-linux-gnu/libph.so" -x c /dev/null
