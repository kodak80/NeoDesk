#!/usr/bin/env python3
"""Pack programs onto the end of NEODESK1.PRG to make NEODESK.EXE.

usage: ndpack.py NEODESK1.PRG NEODESK.EXE NAME=file ...

Does what UTIL/COMPRESS/COMPRES5.C does on the Atari.
"""
import struct
import sys

N, F, MIN = 4096, 18, 3         # window, longest and shortest match


def pack(data):
    """LZSS: a flag byte, then eight literals or (position, length) pairs"""
    win = bytes(N - F) + data           # the window starts out as zeros
    start = N - F
    chains = {}
    out = bytearray()
    pos, n, done = start, len(win), 0
    while pos < n:
        flags, body = 0, bytearray()
        for bit in range(8):
            if pos >= n:
                break
            while done < pos:           # everything before pos can be used
                chains.setdefault(win[done:done + MIN], []).append(done)
                done += 1
            best, at, top = 0, 0, min(F, n - pos)
            for p in reversed(chains.get(win[pos:pos + MIN], [])[-400:]):
                if pos - p > N - F:
                    break
                k = MIN
                while k < top and win[p + k] == win[pos + k]:
                    k += 1
                if k > best:
                    best, at = k, p
                    if k == top:
                        break
            if best >= MIN and top >= MIN:
                at &= N - 1
                body += bytes([at & 255, at >> 4 & 0xf0 | best - MIN])
                pos += best
            else:
                flags |= 1 << bit
                body.append(win[pos])
                pos += 1
        out.append(flags)
        out += body
    return bytes(out) + bytes(len(out) & 1)     # the padding counts


def unpack(data, size):
    win, r, out, i = bytearray(N), N - F, bytearray(), 0
    while i < len(data):
        flags = data[i]
        i += 1
        for bit in range(8):
            if i >= len(data) or not flags >> bit & 1 and i + 1 >= len(data):
                break
            if flags >> bit & 1:
                run = [data[i]]
                i += 1
            else:
                at = data[i] | (data[i + 1] & 0xf0) << 4
                run = None
                count = (data[i + 1] & 15) + MIN
                i += 2
            for k in range(1 if run else count):
                c = run[0] if run else win[at + k & N - 1]
                out.append(c)
                win[r] = c
                r = r + 1 & N - 1
    return bytes(out)


def main(first, dst, *files):
    base = open(first, 'rb').read()
    text, data = struct.unpack('>LL', base[2:10])
    fixups = base[28 + text + data:]
    arc = b''
    for num, f in enumerate(files):
        name, path = f.split('=')
        prg = open(path, 'rb').read()
        t, d, b = struct.unpack('>LLL', prg[2:14])
        packed = pack(prg[28:])
        if unpack(packed, len(prg)) != prg[28:]:
            sys.exit('%s: does not unpack' % path)
        nxt = 28 + text + data + len(arc) + 36 + len(packed)
        arc += struct.pack('>12s6L', name.encode(),
                           nxt if num < len(files) - 1 else 0,
                           t, d, b, len(prg) - 28 - t - d, len(packed))
        arc += packed
    with open(dst, 'wb') as f:
        f.write(base[:14] + struct.pack('>L', len(arc)) + base[18:28 + text +
                data] + arc + fixups)
    print('%-24s %d bytes' % (dst, 28 + text + data + len(arc) + len(fixups)))


if __name__ == '__main__':
    if len(sys.argv) < 4:
        sys.exit(__doc__)
    main(*sys.argv[1:])
