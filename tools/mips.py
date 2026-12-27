"""A small disassembler for the original's code: MIPS I and the console's GTE."""
R = ("zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 "
     "s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra").split()
SPECIAL = {0: "sll", 2: "srl", 3: "sra", 4: "sllv", 6: "srlv", 7: "srav", 8: "jr", 9: "jalr",
           12: "syscall", 13: "break", 16: "mfhi", 17: "mthi", 18: "mflo", 19: "mtlo",
           24: "mult", 25: "multu", 26: "div", 27: "divu", 32: "add", 33: "addu", 34: "sub",
           35: "subu", 36: "and", 37: "or", 38: "xor", 39: "nor", 42: "slt", 43: "sltu"}
IMMEDIATE = {8: "addi", 9: "addiu", 10: "slti", 11: "sltiu", 12: "andi", 13: "ori", 14: "xori"}
MEMORY = {32: "lb", 33: "lh", 34: "lwl", 35: "lw", 36: "lbu", 37: "lhu", 38: "lwr", 40: "sb",
          41: "sh", 42: "swl", 43: "sw", 46: "swr", 50: "lwc2", 58: "swc2"}
MOVES = {0: "mfc", 2: "cfc", 4: "mtc", 6: "ctc"}
REGIMM = {0: "bltz", 1: "bgez", 16: "bltzal", 17: "bgezal"}


def disassemble(word, address):
    """The instruction as text, or None if it is not one."""
    if word == 0:
        return "nop"
    op, rs, rt, rd = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31
    low = (word & 0xFFFF) - ((word & 0x8000) << 1)
    to = f"0x{address + 4 + low * 4 & 0xFFFFFFFF:08X}"
    s, t, d = (f"${R[r]}" for r in (rs, rt, rd))
    if op == 0:
        kind, name = word & 63, SPECIAL.get(word & 63)
        if name is None:
            return None
        if kind < 4:
            return f"{name} {d}, {t}, {word >> 6 & 31}"
        if kind < 8:
            return f"{name} {d}, {t}, {s}"
        if kind in (8, 17, 19):
            return f"{name} {s}"
        if kind == 9:
            return f"{name} {d}, {s}"
        if kind in (12, 13):
            return f"{name} {word >> 6 & 0xFFFFF}"
        if kind in (16, 18):
            return f"{name} {d}"
        if kind in range(24, 28):
            return f"{name} {s}, {t}"
        return f"{name} {d}, {s}, {t}"
    if op == 1 and rt in REGIMM:
        return f"{REGIMM[rt]} {s}, {to}"
    if op in (2, 3):
        return f"{'j' if op == 2 else 'jal'} 0x{address & 0xF0000000 | (word & 0x3FFFFFF) << 2:08X}"
    if op in (4, 5):
        return f"{'beq' if op == 4 else 'bne'} {s}, {t}, {to}"
    if op in (6, 7):
        return f"{'blez' if op == 6 else 'bgtz'} {s}, {to}"
    if op in IMMEDIATE:
        return f"{IMMEDIATE[op]} {t}, {s}, {low if op < 12 else hex(word & 0xFFFF)}"
    if op == 15:
        return f"lui {t}, {word & 0xFFFF:#x}"
    if op in (16, 18):
        if rs & 16:
            return f"{'cop0' if op == 16 else 'cop2'} {word & 0x1FFFFFF:#x}"
        if rs in MOVES:
            return f"{MOVES[rs]}{op - 16} {t}, ${rd}"
    if op in MEMORY:
        return f"{MEMORY[op]} {t if op < 48 else '$' + str(rt)}, {low}({s})"
    return None
