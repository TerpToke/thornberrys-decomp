#!/bin/sh
# Compile each source file and compare it with the original.
# usage: TOOLS=<folder with mwccwrap.exe and cc_mips.dll> EXE=<your SLUS_011.28>
#        [BIN=<your disc's BIN folder>] sh build.sh
# Level overlays are in src/<level>, and are skipped without BIN.
# CodeWarrior for PlayStation Release 5. Avoid very short file paths: they compile as C++.
mkdir -p build
bad=0

# check SOURCE SYMBOLS [OVERLAY]
check() {
    obj=build/$(basename "$1" .c).o
    if "$TOOLS/mwccwrap.exe" -dll "$TOOLS/cc_mips.dll" -lang c -Cpp_exceptions off -RTTI off \
        ${OPT:--O4} -sdata 4 -nostdinc -I src -o "$obj" "$1"; then
        python tools/compare.py "$obj" "$EXE" "$2" ${3:+"$3"} || bad=1
    else
        echo "$1: did not compile"
        bad=1
    fi
}

for src in src/*.c; do
    check "$src" symbols.txt
done
for src in src/*/*.c; do
    level=$(basename "$(dirname "$src")")
    if [ -z "$BIN" ]; then
        echo "$src: skipped, BIN is not set"
        continue
    fi
    check "$src" "src/$level/symbols.txt" "$BIN/$(echo "$level" | tr a-z A-Z).BIK"
done
exit $bad
