#!/usr/bin/env python3
"""Make a CodeWarrior object readable by GNU ld 2.10.

    tools/mwfix.py file.o

mwccps2 writes a `.mwcats` section (code-analysis data for its own linker)
of type SHT_LOUSER + 0x4A2A82C2. BFD 2.10 refuses any object holding a
section type it does not know ("file format not recognized"), so the
section's type becomes SHT_PROGBITS; it is not allocated, and the linker
script discards it. No code or data byte changes.

Literals: retail's linker script has ALIGNALL(0x8) before .rodata (docs/ROADMAP.md,
"the linker script aligns every object to 8"), so an object CodeWarrior aligned
to 4 lies at 8. ld 2.10 has no such directive: a .rodata section that holds only
a compiler-local object (@123) becomes 8-aligned here.

Small data: the same script has ALIGNALL(0x4) before .sdata and .sbss, so a
1- or 2-byte object there takes 4 bytes; each such section becomes 4-aligned.
"""
import struct
import sys

SHT_PROGBITS = 1
SHT_SYMTAB = 2
SHT_LOUSER = 0x80000000


def fix(path: str) -> int:
    data = bytearray(open(path, "rb").read())
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
        sys.exit(f"{path}: not a little-endian ELF32 object")
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    str_off, = struct.unpack_from("<I", data, shoff + shstrndx * shentsize + 0x10)
    changed = 0
    symtab = None
    for i in range(shnum):
        hdr = shoff + i * shentsize
        name, typ = struct.unpack_from("<II", data, hdr)
        sname = data[str_off + name:data.index(0, str_off + name)].decode()
        if typ >= SHT_LOUSER:
            if not sname.startswith(".mwcats"):
                sys.exit(f"{path}: unexpected user section type {typ:#x} on {sname}")
            struct.pack_into("<I", data, hdr + 4, SHT_PROGBITS)
            changed += 1
        if typ == SHT_SYMTAB:
            symtab = hdr
        if sname in (".sdata", ".sbss") and struct.unpack_from("<I", data, hdr + 0x20)[0] < 4:
            struct.pack_into("<I", data, hdr + 0x20, 4)
            changed += 1
    # .rodata sections with named symbols in them are not literals
    if symtab is not None:
        off, size, link = struct.unpack_from("<III", data, symtab + 0x10)
        strs, = struct.unpack_from("<I", data, shoff + link * shentsize + 0x10)
        local, named = set(), set()
        for o in range(off, off + size, 16):
            nm, _, _, info, _, ndx = struct.unpack_from("<IIIBBH", data, o)
            if info & 0xF == 3 or not 0 < ndx < shnum:
                continue
            (local if data[strs + nm:strs + nm + 1] == b"@" else named).add(ndx)
        for ndx in local - named:
            hdr = shoff + ndx * shentsize
            name, = struct.unpack_from("<I", data, hdr)
            if data[str_off + name:str_off + name + 8] == b".rodata\0" \
                    and struct.unpack_from("<I", data, hdr + 0x20)[0] < 8:
                struct.pack_into("<I", data, hdr + 0x20, 8)
                changed += 1
    if changed:
        open(path, "wb").write(data)
    return changed


if __name__ == "__main__":
    for p in sys.argv[1:]:
        fix(p)
