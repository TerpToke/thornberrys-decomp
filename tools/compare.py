"""Compare the functions in a compiled object with the original game.

usage: compare.py OBJECT EXE SYMBOLS [OVERLAY]

The object is linked in memory at the addresses in SYMBOLS, then every
function's bytes are compared with the ones in the player's own SLUS_011.28,
or in OVERLAY (a level's .BIK file) for addresses inside it.

String constants have no name to look up, so their address is taken from the
original instructions, and the text there must equal the compiled text.
Exit status is 0 only if every function matches exactly.
"""
import hashlib
import os
import struct
import sys

EXE_SHA1 = "bc6e0a1fad0aa576241e64ed2d9006118782021d"
LOAD, HEADER, GP = 0x80010000, 0x800, 0x80095870
OVERLAY_LOAD = 0x801F6000
OVERLAY_SHA1 = {
    "STALAC.BIK": "19755b86bb4724535b36e26906e6cc4ec9e5c2ec",
}


def signed(word):
    return (word & 0xFFFF) - ((word & 0x8000) << 1)


def main():
    obj = open(sys.argv[1], "rb").read()
    exe = open(sys.argv[2], "rb").read()
    if hashlib.sha1(exe).hexdigest() != EXE_SHA1:
        sys.exit("The executable is not the USA release this project matches.")
    overlay = b""
    if len(sys.argv) > 4:
        overlay = open(sys.argv[4], "rb").read()
        name = os.path.basename(sys.argv[4]).upper()
        if hashlib.sha1(overlay).hexdigest() != OVERLAY_SHA1.get(name):
            sys.exit(f"{name} is not the USA release's level file.")

    def original(address, size):
        if OVERLAY_LOAD <= address < OVERLAY_LOAD + len(overlay):
            return overlay[address - OVERLAY_LOAD:][:size]
        if address < LOAD:
            return b""
        return exe[address - LOAD + HEADER:][:size]

    addresses = {}
    for line in open(sys.argv[3]):
        line = line.split("#")[0]
        if "=" in line:
            name, value = line.split("=")
            addresses[name.strip()] = int(value, 0)

    if obj[:6] != b"\x7fELF\x01\x01":
        sys.exit("Not a little-endian 32-bit ELF object.")
    shoff = struct.unpack_from("<I", obj, 32)[0]
    shnum = struct.unpack_from("<H", obj, 48)[0]
    sections = [struct.unpack_from("<10I", obj, shoff + 40 * i) for i in range(shnum)]
    data = [obj[s[4]:s[4] + s[5]] if s[1] != 8 else b"" for s in sections]

    symtab = next(i for i, s in enumerate(sections) if s[1] == 2)
    strings = data[sections[symtab][6]]
    symbols = []
    for off in range(0, len(data[symtab]), 16):
        name, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", data[symtab], off)
        symbols.append((strings[name:strings.index(b"\0", name)].decode(), value, size, info & 15, shndx))

    failed = False
    found = 0
    for name, value, size, kind, shndx in symbols:
        if kind != 2 or shndx == 0:
            continue
        found += 1
        if name not in addresses:
            print(f"{name}: no address in the symbol file")
            failed = True
            continue
        base = addresses[name]
        code = bytearray(data[shndx][value:value + size])
        want = original(base, size)
        if len(want) != size:
            sys.exit(f"{name}: its address is not in the original files")
        local, bad_constants = {}, set()
        for s, d in zip(sections, data):
            if s[1] not in (4, 9) or s[7] != shndx:
                continue
            step = 12 if s[1] == 4 else 8
            relocs = [struct.unpack_from("<II", d, off) for off in range(0, len(d), step)]
            for off in range(0, len(d), step):
                where, info = struct.unpack_from("<II", d, off)
                if not value <= where < value + size:
                    continue
                target, rtype = symbols[info >> 8][0], info & 255
                word = struct.unpack_from("<I", code, where - value)[0]

                def pair():
                    """Offset of the low half that goes with this high half."""
                    for w, i in relocs[off // step:]:
                        if i == info & ~255 | 6 and value <= w < value + size:
                            return w - value
                    sys.exit(f"{name}: a high half of {target} has no low half")

                if target in addresses:
                    address = addresses[target]
                elif symbols[info >> 8][4] in range(1, shnum) and rtype in (5, 6, 7):
                    if rtype == 7:
                        there = GP + signed(struct.unpack_from("<I", want, where - value)[0])
                    elif rtype == 5:
                        high = struct.unpack_from("<I", want, where - value)[0] & 0xFFFF
                        there = (high << 16) + signed(struct.unpack_from("<I", want, pair())[0])
                    else:
                        there = local.get(target)
                    if there is None:
                        sys.exit(f"{name}: a low half of {target} comes before its high half")
                    _, at, length, _, section = symbols[info >> 8]
                    text = data[section][at:at + length]
                    if not text or original(there, length) != text:
                        bad_constants.add(target)
                    address = local.setdefault(target, there)
                else:
                    sys.exit(f"{name}: no address for {target or 'a section symbol'}")
                add = struct.unpack_from("<i", d, off + 8)[0] if step == 12 else None
                low = signed(word)
                if rtype == 4:  # R_MIPS_26
                    a = add if add is not None else (word & 0x3FFFFFF) << 2
                    word = word & 0xFC000000 | (address + a) >> 2 & 0x3FFFFFF
                elif rtype == 7:  # R_MIPS_GPREL16
                    a = add if add is not None else low
                    rel = address + a - GP
                    if not -0x8000 <= rel < 0x8000:
                        sys.exit(f"{name}: {target} is out of $gp range")
                    word = word & 0xFFFF0000 | rel & 0xFFFF
                elif rtype == 5:  # R_MIPS_HI16
                    a = add if add is not None else \
                        ((word & 0xFFFF) << 16) + signed(struct.unpack_from("<I", code, pair())[0])
                    word = word & 0xFFFF0000 | (address + a + 0x8000) >> 16 & 0xFFFF
                elif rtype == 6:  # R_MIPS_LO16
                    a = add if add is not None else low
                    word = word & 0xFFFF0000 | (address + a) & 0xFFFF
                else:
                    sys.exit(f"{name}: relocation type {rtype} is not supported yet")
                struct.pack_into("<I", code, where - value, word)
        wrong = [i for i in range(0, size, 4) if code[i:i + 4] != want[i:i + 4]]
        for target in sorted(bad_constants):
            failed = True
            print(f"{name}: constant {target} differs from the original")
        if not wrong and bad_constants:
            continue
        if not wrong and size:
            print(f"{name}: MATCH ({size} bytes)")
        else:
            failed = True
            print(f"{name}: {len(wrong)} of {size // 4} instructions differ")
            for i in wrong:
                mine, theirs = (int.from_bytes(b[i:i + 4], "little") for b in (code, want))
                print(f"  {base + i:08X}  mine {mine:08X}  original {theirs:08X}")
    sys.exit(1 if failed or not found else 0)


main()
