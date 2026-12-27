"""Compare the functions in a compiled object with the original game.

usage: compare.py OBJECT EXE SYMBOLS [OVERLAY]

The object is linked in memory at the addresses in SYMBOLS, then every
function's bytes are compared with the ones in the player's own SLUS_011.28,
or in OVERLAY (a level's .BIK file) for addresses inside it. VINE.BIK is read
from GAME.BAF in the folder above, since the BIN folder has no copy of it.

String constants and jump tables have no name to look up, so their address is
taken from the original instructions, and the bytes there must be the same.
A name set to "unused" in SYMBOLS is a function the original does not have.
With LINKED set to a file, the code of each function that matches is added to it.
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
    "BAMBOO.BIK": "06f3e7848529e48a7bf6d56922644dfdcb1577b2",
    "CAPYBARA.BIK": "ac87a4a15cede195acfe8366308ca07a66642025",
    "COVER.BIK": "86112e3f42e6ca456e2d3b5607fca9a92c96d588",
    "GEYSER.BIK": "516d7852c98626a32956b2b152b7854f9f1532c4",
    "GULL.BIK": "129eba3b8f7b8c4d4f6a0a73a5ea3e64233f74c9",
    "MENU.BIK": "f2a85d81fa88900799acfedf5d99378f5d32d369",
    "MTAILS.BIK": "d3c384f8f2b5a5544e5b8f5f864cbfe51123ef47",
    "NIGHT.BIK": "9036017b198510f9797477db4931612df3f0e0e1",
    "NILE.BIK": "3ada6923ad0b567a9ff2a3062dd445afebe0b0a9",
    "RAVEN.BIK": "9f6d74896fc18eab8997cccf3d2f2caeacfec32c",
    "SAVANNAH.BIK": "008e1612b058a1fbb2a043acd9cabefa16c658b1",
    "SPHX.BIK": "445953069c06e035b6cebd4d2535208fba3c7b5a",
    "STALAC.BIK": "19755b86bb4724535b36e26906e6cc4ec9e5c2ec",
    "VINE.BIK": "8b407736c08beee2d7c41f43a6aa57b6bc0956b9",
    "WTHINGS.BIK": "2f4b47f929e01e616beed958718a20d7973e94f8",
}
# Not in the disc's BIN folder, only inside GAME.BAF: offset and size.
IN_GAME_BAF = {"VINE.BIK": (0x277E000, 8464)}


def signed(word):
    return (word & 0xFFFF) - ((word & 0x8000) << 1)


def main():
    obj = open(sys.argv[1], "rb").read()
    exe = open(sys.argv[2], "rb").read()
    if hashlib.sha1(exe).hexdigest() != EXE_SHA1:
        sys.exit("The executable is not the USA release this project matches.")
    overlay, module = b"", "EXE"
    if len(sys.argv) > 4:
        folder, name = os.path.split(sys.argv[4])
        name = name.upper()
        if name in IN_GAME_BAF:
            offset, length = IN_GAME_BAF[name]
            with open(os.path.join(folder, "..", "GAME.BAF"), "rb") as baf:
                baf.seek(offset)
                overlay = baf.read(length)
        else:
            overlay = open(sys.argv[4], "rb").read()
        if hashlib.sha1(overlay).hexdigest() != OVERLAY_SHA1.get(name):
            sys.exit(f"{name} is not the USA release's level file.")
        module = name

    def original(address, size):
        if OVERLAY_LOAD <= address < OVERLAY_LOAD + len(overlay):
            return overlay[address - OVERLAY_LOAD:][:size]
        if address < LOAD:
            return b""
        return exe[address - LOAD + HEADER:][:size]

    addresses, unused = {}, set()
    for line in open(sys.argv[3]):
        line = line.split("#")[0]
        if "=" in line:
            name, value = line.split("=")
            if value.strip() == "unused":
                unused.add(name.strip())
            else:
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

    def linked(section, at, length):
        """A constant's bytes, with the addresses in a switch's jump table filled in."""
        out = bytearray(data[section][at:at + length])
        for s, d in zip(sections, data):
            if s[1] not in (4, 9) or s[7] != section:
                continue
            step = 12 if s[1] == 4 else 8
            for off in range(0, len(d), step):
                where, info = struct.unpack_from("<II", d, off)
                if not at <= where < at + length:
                    continue
                target, offset, _, kind, home = symbols[info >> 8]
                add = struct.unpack_from("<i", d, off + 8)[0] \
                    if step == 12 else struct.unpack_from("<i", out, where - at)[0]
                if info & 255 != 2:  # R_MIPS_32
                    sys.exit(f"relocation type {info & 255} in data is not supported yet")
                if target in addresses:
                    address = addresses[target] + add
                else:
                    # A label, or the section: find the function around it.
                    spot = offset + add
                    around = [y for y in symbols if y[3] == 2 and y[4] == home
                              and y[1] <= spot < y[1] + y[2] and y[0] in addresses]
                    if not around:
                        sys.exit("a jump table points outside the known functions")
                    address = addresses[around[0][0]] + spot - around[0][1]
                struct.pack_into("<I", out, where - at, address & 0xFFFFFFFF)
        return bytes(out)

    failed = False
    found = 0
    for name, value, size, kind, shndx in symbols:
        if kind != 2 or shndx == 0:
            continue
        if name in unused:
            print(f"{name}: not in the original, left out of the comparison")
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
                        # This can be a part of the constant, such as one field of a struct.
                        if step == 12:
                            there -= struct.unpack_from("<i", d, off + 8)[0]
                        else:
                            there -= ((word & 0xFFFF) << 16) + signed(struct.unpack_from("<I", code, pair())[0])
                    else:
                        there = local.get(target)
                    if there is None:
                        sys.exit(f"{name}: a low half of {target} comes before its high half")
                    _, at, length, _, section = symbols[info >> 8]
                    text = linked(section, at, length)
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
            if os.environ.get("LINKED"):
                with open(os.environ["LINKED"], "a") as out:
                    out.write(f"{module} {base:08X} {code.hex()}\n")
        else:
            failed = True
            print(f"{name}: {len(wrong)} of {size // 4} instructions differ")
            for i in wrong:
                mine, theirs = (int.from_bytes(b[i:i + 4], "little") for b in (code, want))
                print(f"  {base + i:08X}  mine {mine:08X}  original {theirs:08X}")
    sys.exit(1 if failed or not found else 0)


if __name__ == "__main__":
    main()
