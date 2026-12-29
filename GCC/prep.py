#!/usr/bin/env python3
"""Copy the Pure C sources to a folder where GCC can read them.

usage: prep.py outdir

The files in the repository are not changed. The copies have lower case names,
/ in #include lines and no nested comments, which Pure C allows (option -C)
and GCC does not. Line numbers stay the same, so error messages fit.
"""
import os
import re
import sys

TOP = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DIRS = ('INCLUDE', 'LIB', 'SRC')
KINDS = ('.C', '.H', '.S', '.RH', '.RSH', '.HRD')


def strip_comments(text):
    """Drop /* */ comments, also /* one /* in */ another */."""
    out, i, n, depth = [], 0, len(text), 0
    while i < n:
        c = text[i]
        if text.startswith('/*', i):
            depth += 1
            i += 2
        elif depth and text.startswith('*/', i):
            depth -= 1
            i += 2
            if not depth:
                out.append(' ')
        elif depth:
            if c == '\n':
                out.append(c)
            i += 1
        elif c in '"\'':
            j = i + 1
            while j < n and text[j] != c and text[j] != '\n':
                j += 2 if text[j] == '\\' else 1
            out.append(text[i:j + 1])
            i = j + 1
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def include(m):
    return m.group(1) + m.group(2).replace('\\', '/').lower() + '"'


def main(out):
    for d in DIRS:
        for folder, _, files in os.walk(os.path.join(TOP, d)):
            rel = os.path.relpath(folder, TOP).lower()
            for f in files:
                if os.path.splitext(f)[1].upper() not in KINDS:
                    continue
                with open(os.path.join(folder, f), encoding='latin-1',
                          newline='') as h:
                    text = h.read().replace('\r', '').replace('\x1a', '')
                if not f.upper().endswith('.S'):
                    text = strip_comments(text)
                text = re.sub(r'(?m)^([ \t]*[#.]include[ \t]+")([^"]*)"',
                              include, text)
                name = os.path.join(out, rel, f.lower())
                data = text.encode('latin-1')
                os.makedirs(os.path.dirname(name), exist_ok=True)
                if os.path.exists(name) and open(name, 'rb').read() == data:
                    continue            # leave its date alone, for make
                with open(name, 'wb') as h:
                    h.write(data)


if __name__ == '__main__':
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main(sys.argv[1])
