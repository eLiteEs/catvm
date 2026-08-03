#!/usr/bin/env python3
"""
catvm assembler: .cat → .meow
"""

import struct
import sys

OPCODES = {
    "halt": 0x00, "push": 0x01, "add": 0x02, "sub": 0x03,
    "mul": 0x04, "div": 0x05, "mod": 0x06, "neg": 0x07,
    "and": 0x08, "or": 0x09, "xor": 0x0A, "not": 0x0B,
    "shl": 0x0C, "shr": 0x0D, "eq": 0x0E, "ne": 0x0F,
    "lt": 0x10, "gt": 0x11, "le": 0x12, "ge": 0x13,
    "dup": 0x14, "drop": 0x15, "swap": 0x16, "over": 0x17,
    "rot": 0x18, "pick": 0x19, "depth": 0x1A,
    "load": 0x1B, "store": 0x1C, "loadb": 0x1D, "storeb": 0x1E,
    "lload": 0x1F, "lstore": 0x20,
    "jmp": 0x21, "jz": 0x22, "jnz": 0x23, "call": 0x24, "ret": 0x25,
    "syscall": 0x26, "nop": 0x27,
}

def assemble(src):
    lines = src.splitlines()
    output = bytearray()
    labels = {}
    unresolved = []

    # Pass 1: collect labels and sizes
    ip = 0
    parsed = []
    for line in lines:
        s = line.split(";")[0].strip()
        if not s:
            continue
        if s.endswith(":"):
            labels[s[:-1]] = ip
            continue
        parts = s.split()
        op = parts[0].lower()
        if op not in OPCODES:
            raise ValueError(f"Unknown opcode: {op}")
        parsed.append((ip, op, parts[1:]))
        if op == "push":
            ip += 1 + 4
        elif op in ("jmp", "jz", "jnz", "call"):
            ip += 1 + 4
        elif op in ("lload", "lstore", "syscall"):
            ip += 1 + 1
        else:
            ip += 1

    # Pass 2: emit bytecode
    for ip_start, op, args in parsed:
        opcode = OPCODES[op]
        output.append(opcode)
        if op == "push":
            output.extend(struct.pack("<i", int(args[0])))
        elif op in ("jmp", "jz", "jnz", "call"):
            target = args[0]
            if target in labels:
                output.extend(struct.pack("<I", labels[target]))
            else:
                unresolved.append((len(output), target))
                output.extend(b"\x00\x00\x00\x00")
        elif op in ("lload", "lstore", "syscall"):
            output.append(int(args[0]) & 0xFF)

    for pos, label in unresolved:
        if label not in labels:
            raise ValueError(f"Undefined label: {label}")
        struct.pack_into("<I", output, pos, labels[label])

    return bytes(output)

if __name__ == "__main__":
    if len(sys.argv) < 3:
        print(f"Usage: {sys.argv[0]} <input.cat> <output.meow>")
        sys.exit(1)
    with open(sys.argv[1], "r") as f:
        src = f.read()
    bytecode = assemble(src)
    with open(sys.argv[2], "wb") as f:
        f.write(bytecode)
    print(f"Assembled: {len(bytecode)} bytes → {sys.argv[2]}")

