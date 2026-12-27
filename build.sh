#!/bin/sh
# Compile each source file and compare it with the original.
# usage: TOOLS=<folder with mwccwrap.exe and cc_mips.dll> EXE=<your SLUS_011.28>
#        [BIN=<your disc's BIN folder>] sh build.sh
# Level overlays are in src/<level>, and are only compared with BIN.
# CodeWarrior for PlayStation Release 5. Avoid very short file paths: they compile as C++.
#
# All files go through one run of the compiler, and their order matters: it carries some
# state from one file to the next, which can change the order of instructions. staDarwinAI,
# bananaAI, bushesAI, wravenAI and wthudAI do not match when their file is compiled alone,
# but do after pebbles.c. monkeyAI does after Mdonnie.c. The developers' own order is not
# known, so this is only one that works. RTA_memAlloc2 only matches when MemHeap.c goes first,
# and nAct3dCalcAnimVertex when n_Act3d.c is near the start. Add new levels after wthings.
levels="wthings stalac mtails capybara gull vine geyser bamboo nile menu raven sphx night cover savannah"
files="src/MemHeap.c src/n_Act3d.c src/Buffer.c src/Math.c src/Random.c $(for level in $levels; do ls src/$level/*.c; done)"
# The rest of the main program. A new file goes last.
for name in thorndemo demo menuGlob memCard password menu room Level pauseState globfile \
    aiOverlay power_activator thornAI power_effect STAbat bfly charactor \
    menuHelpBox menuTextBox Text fontData loadscreen fontTask \
    n_XA audio psx_audio \
    sprite2d part_fx n_part particle n_Tim n_Color n_Video layers n_VRam PSX_weather Color \
    lighting n_Math JacUnpack n_Camera volumes polyfloor \
    memlist n_Mem n_Async Shock Main n_Input Input n_File \
    Mdec BGLoad n_Fmv; do
    files="$files src/$name.c"
done

mkdir -p build
rm -f build/*.o build/linked.txt
export LINKED=build/linked.txt
bad=0

"$TOOLS/mwccwrap.exe" -dll "$TOOLS/cc_mips.dll" -lang=c -Cpp_exceptions off -RTTI off \
    ${OPT:--O4} -sdata 4 -nostdinc -I src -nofail -o build $files || bad=1

# check SOURCE SYMBOLS [OVERLAY]
check() {
    obj=build/$(basename "$1" .c).o
    if [ -f "$obj" ]; then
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
# Put the whole program back together. The assembly comes from asm/, see tools/extract_asm.py.
if [ $bad = 0 ]; then
    python tools/rebuild.py "$EXE" ${BIN:+"$BIN"} || bad=1
fi
exit $bad
