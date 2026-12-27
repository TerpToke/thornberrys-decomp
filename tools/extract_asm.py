"""Write the game's handwritten assembly to asm/, from the player's own SLUS_011.28.

usage: extract_asm.py EXE

These parts were never C, so there is nothing to match. The files made here hold code from the
game: git ignores asm/, and they must stay on the player's computer. build.sh uses them when
they are there.
"""
import hashlib
import os
import struct
import sys

from mips import disassemble

EXE_SHA1 = "bc6e0a1fad0aa576241e64ed2d9006118782021d"
LOAD, HEADER = 0x80010000, 0x800
PARTS = [
    ("Psx_Math", 0x80015594, 0x800158DC, "20.12 arithmetic"),
    ("n_Act3d", 0x80017EA8, 0x80018D28, "draws the faces of a model's part"),
    ("_psstart", 0x80028AFC, 0x80028C1C, "the compiler's startup code"),
]


def main():
    exe = open(sys.argv[1], "rb").read()
    if hashlib.sha1(exe).hexdigest() != EXE_SHA1:
        sys.exit("The executable is not the USA release this project matches.")
    os.makedirs("asm", exist_ok=True)
    for name, start, end, what in PARTS:
        words = struct.unpack_from(f"<{(end - start) // 4}I", exe, start - LOAD + HEADER)
        lines = [f"# {name}: {what}. Made from the disc: do not share or commit.", ".set noreorder", ""]
        for address, word in zip(range(start, end, 4), words):
            lines.append(f"    .word 0x{word:08X}  # {address:08X}  {disassemble(word, address) or 'data'}")
        with open(f"asm/{name}.s", "w", newline="\n") as out:
            out.write("\n".join(lines) + "\n")
        print(f"asm/{name}.s: {end - start} bytes")


if __name__ == "__main__":
    main()
