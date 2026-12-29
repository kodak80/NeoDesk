#!/usr/bin/env python3
"""Turn a linked ELF file into a plain Atari program.

usage: mkprg.py input.elf output.prg

GNU ld for the Atari can write programs itself, but it puts an ELF header in
front of the code. NEODESK1.C calls the first byte of the programs that it
loads, so there the code has to come first. Link with prg.ld and -q.
"""
import struct
import sys

R_68K_32 = 1


def main(src, dst):
    elf = open(src, 'rb').read()
    shoff, = struct.unpack('>L', elf[32:36])
    size, num, strndx = struct.unpack('>HHH', elf[46:52])
    secs = [struct.unpack('>10L', elf[shoff + i * size:shoff + i * size + 40])
            for i in range(num)]
    strtab = secs[strndx][4]

    def name(s):
        return elf[strtab + s[0]:elf.index(b'\0', strtab + s[0])].decode()

    byname = {name(s): s for s in secs}
    text, data = (byname.get(n, (0,) * 10) for n in ('.text', '.data'))
    bss = byname.get('.bss', (0,) * 10)
    end = text[5]
    for s in (data, bss):
        if s[5] and s[3] != end:
            sys.exit('%s: gap at %#x' % (src, end))
        end += s[5]
    image = b''.join(elf[s[4]:s[4] + s[5]] for s in (text, data))

    fix = []
    for s in secs:
        if s[1] != 4 or secs[s[7]] not in (text, data):     # SHT_RELA
            continue
        syms = secs[s[6]][4]
        for o in range(s[4], s[4] + s[5], 12):
            addr, info, add = struct.unpack('>LLl', elf[o:o + 12])
            shndx, = struct.unpack('>H', elf[syms + (info >> 8) * 16 + 14:]
                                   [:2])
            if info & 255 == R_68K_32 and shndx != 0xfff1:  # not SHN_ABS
                if not shndx:
                    sys.exit('%s: undefined symbol at %#x' % (src, addr))
                fix.append(addr)
    fix.sort()
    table = struct.pack('>L', fix[0] if fix else 0)
    last = fix[0] if fix else 0
    for addr in fix[1:]:
        if addr & 1:
            sys.exit('%s: odd address %#x' % (src, addr))
        n = addr - last
        while n > 254:
            table += b'\1'
            n -= 254
        table += bytes([n])
        last = addr
    if fix:
        table += b'\0'
    with open(dst, 'wb') as f:
        f.write(struct.pack('>HLLLLLLH', 0x601a, text[5], data[5], bss[5], 0,
                            0, 0, 0) + image + table)
    print('%-24s text %6d  data %5d  bss %6d' % (dst, text[5], data[5],
                                                bss[5]))


if __name__ == '__main__':
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(*sys.argv[1:])
