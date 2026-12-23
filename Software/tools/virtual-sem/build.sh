#!/bin/sh
# Builds wnaspi32.dll and fp3d32.dll with clang, lld and the header files and import libraries of Wine (no Windows compiler needed)
# Usage: build.sh [output folder]
cd "$(dirname "$0")" && L=${WINE_LIB:-/usr/lib/wine/i386-windows} && O=${1:-.} || exit 1
for n in wnaspi32 fp3d32; do
  clang -target i686-windows-gnu -O1 -ffreestanding -fno-builtin -nostdinc -isystem "$(clang -print-resource-dir)/include" -isystem /usr/include/wine/windows -isystem /usr/include/wine/msvcrt -fms-extensions -w -c $n.c -o "$O/$n.o" &&
  ld.lld -m i386pe -shared --kill-at -e _DllMain@12 -o "$O/$n.dll" "$O/$n.o" "$L/libws2_32.a" "$L/libkernel32.a" && rm "$O/$n.o" || exit 1
done
