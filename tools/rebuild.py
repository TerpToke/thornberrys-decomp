"""Put the whole program and its levels back together, and compare them with the original.

usage: rebuild.py EXE [BIN]

Code comes from the matched C (build/linked.txt, written by compare.py) and from the assembly
in asm/. The Sony and compiler libraries, the data and the file headers are not part of this
project, so they are copied from the player's own disc.
"""
import glob
import hashlib
import os
import re
import sys

from compare import IN_GAME_BAF, LOAD, HEADER, OVERLAY_LOAD, OVERLAY_SHA1, EXE_SHA1

TEXT_END = 0x800606E8  # where the main program's code ends


def main():
    linked = {}
    for line in open("build/linked.txt"):
        module, address, code = line.split()
        linked.setdefault(module, {})[int(address, 16)] = ("C", bytes.fromhex(code))
    for path in glob.glob("asm/*.s"):
        for word, address in re.findall(r"\.word 0x(\w{8})  # (\w{8})", open(path).read()):
            code = int(word, 16).to_bytes(4, "little")
            linked.setdefault("EXE", {})[int(address, 16)] = ("assembly", code)

    modules = [("EXE", sys.argv[1], EXE_SHA1, LOAD - HEADER)]
    if len(sys.argv) > 2:
        modules += [(name, os.path.join(sys.argv[2], name), sha1, OVERLAY_LOAD)
                    for name, sha1 in OVERLAY_SHA1.items()]
    total = {"C": 0, "assembly": 0}
    bad = 0
    for name, path, sha1, base in modules:
        if name in IN_GAME_BAF:
            offset, length = IN_GAME_BAF[name]
            with open(os.path.join(sys.argv[2], "..", "GAME.BAF"), "rb") as baf:
                baf.seek(offset)
                original = baf.read(length)
        else:
            original = open(path, "rb").read()
        image = bytearray(len(original))
        ours = bytearray(len(original))
        for address, (kind, code) in linked.get(name, {}).items():
            at = address - base
            if any(ours[at:at + len(code)]):
                sys.exit(f"{name}: two pieces of code at {address:08X}")
            image[at:at + len(code)] = code
            ours[at:at + len(code)] = b"\1" * len(code)
            total[kind] += len(code)
        for i, mine in enumerate(ours):
            if not mine:
                image[i] = original[i]
        name = "SLUS_011.28" if name == "EXE" else name
        with open(os.path.join("build", name), "wb") as out:
            out.write(image)
        if hashlib.sha1(image).hexdigest() != sha1:
            print(f"build/{name}: differs from the original")
            bad = 1
    code = total["C"] + total["assembly"]
    print(f"{len(modules)} files rebuilt, {'NOT all' if bad else 'all'} identical to the original: "
          f"{total['C']} bytes from C, {total['assembly']} from assembly"
          + (f" ({100 * total['C'] / code:.1f}% C)" if total["assembly"] else ""))
    if not total["assembly"]:
        print("The assembly was copied from the disc too. To make it: python tools/extract_asm.py <your SLUS_011.28>")
    sys.exit(bad)


main()
