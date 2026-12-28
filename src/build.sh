#!/bin/sh
set -eu
cd "$(dirname "$0")"
python3 makenames.py
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
for lib in kernel32 advapi32 user32; do
 { echo "LIBRARY $lib.dll"; echo EXPORTS
   sed -n 's/^K([^,]*,\([^,]*\),.*/\1/p' api.h | awk -v lib="$lib" '{l= /^Crypt/?"advapi32":/^Get(Async|Foreground|Window|Client)/?"user32":"kernel32";if(l==lib)print}'
 } > "$d/$lib.def"
 # Build import libraries from stdcall stubs, never shipped or executed.
 sed '1,2d;s/.*/void _& (void){}/' "$d/$lib.def" | sed 's/_ /_/' | gcc -x c -m32 -fno-pie -fno-ident -fno-asynchronous-unwind-tables -c -o "$d/api.o" -
 ld -mi386pe -shared -e 0 "$d/api.o" "$d/$lib.def" --out-implib "$d/$lib.a" -o "$d/$lib.dll"
done
gcc -m32 -Os -fno-pie -fno-strict-aliasing -fleading-underscore -ffreestanding -fshort-wchar -fno-ident -fno-asynchronous-unwind-tables -fno-stack-protector -Wall -Werror -c mod.c -o "$d/mod.o"
mkdir -p ../DLLMods
ld -mi386pe -shared -e 0 --no-insert-timestamp --dynamicbase --nxcompat -s -o ../DLLMods/SummonersGrimoire.dll "$d/mod.o" mod.def "$d"/*.a
