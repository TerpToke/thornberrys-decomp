#!/bin/sh
# Compile each source file and compare it with the original.
# usage: TOOLS=<folder with mwccwrap.exe and cc_mips.dll> EXE=<your SLUS_011.28> sh build.sh
# CodeWarrior for PlayStation Release 5. Avoid one-letter file names: they compile as C++.
mkdir -p build
bad=0
for src in src/*.c; do
    obj=build/$(basename "$src" .c).o
    if "$TOOLS/mwccwrap.exe" -dll "$TOOLS/cc_mips.dll" -lang c -Cpp_exceptions off -RTTI off \
        ${OPT:--O4} -sdata 8 -nostdinc -o "$obj" "$src"; then
        python tools/compare.py "$obj" "$EXE" symbols.txt || bad=1
    else
        echo "$src: did not compile"
        bad=1
    fi
done
exit $bad
