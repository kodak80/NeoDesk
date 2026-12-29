#!/usr/bin/env python3
"""Translate NeoDesk's Pure C assembler sources (PASM syntax) for GNU as.

usage: pasm2gas.py [-DNAME=value ...] input.S output.s

The .S files in SRC and LIB stay the only copy of the assembler code: both the
Pure C and the GCC build use them. Only what those files need is translated.
"""
import re
import sys

REGS = re.compile(r'(?<![\w.%])(d[0-7]|a[0-7]|sp|pc|sr|ccr|usp)(?![\w:])', re.I)
# instructions whose size PASM takes as .w when there is none
WORD = set('''move movea add adda addi addq addx sub suba subi subq subx cmp cmpa
cmpi cmpm and andi or ori eor eori not neg negx clr tst ext asl asr lsl lsr rol
ror roxl roxr movem'''.split())

BRANCH = set('''bra bsr bhi bls bcc bcs bne beq bvc bvs bpl bmi bge blt bgt
ble bhs blo'''.split())

COND = [b[1:] for b in BRANCH if b not in ('bra', 'bsr')] + ['t', 'f']


def strip_comments(text):
    """Drop ; and /* */ comments and * at the start of a line or after a
    blank, whichever starts first, but not in quotes."""
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if c == "'" or c == '"':
            j = i + 1
            while j < n and text[j] not in (c, '\n'):
                j += 1
            out.append(text[i:j + 1])
            i = j + 1
        elif c == ';' or c == '*' and (not i or text[i - 1] == '\n' or
                                       text[i - 1] in ' \t' and
                                       text[i + 1:i + 2] in (' ', '\n')):
            while i < n and text[i] != '\n':
                i += 1
        elif text.startswith('/*', i):
            j = text.find('*/', i + 2)
            j = n if j < 0 else j + 2
            out.append('\n' * text.count('\n', i, j))
            i = j
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def char_const(m):
    v = 0
    for c in m.group(1).encode('latin-1'):
        v = v << 8 | c
    return '0x%x' % v


def byte_list(m):                       # as would see escapes in "..."
    return ','.join(str(c) for c in m.group(2).encode('latin-1'))


def convert(text, defines):
    text = strip_comments(text)
    # "name reg d0-d2/a0", sometimes after its first use
    aliases = dict(re.findall(r'(?im)^(\w+)[ \t]+reg[ \t]+(\S+)[ \t]*$', text))
    macro = []                          # parameters of the macro being read
    local = []                          # its .LOCAL labels
    out = ['# Made by pasm2gas.py: do not edit']
    out += ['%s = %s' % d for d in defines]
    for num, line in enumerate(text.split('\n'), 1):
        line = line.rstrip()
        if re.match(r'\w+\s+reg\s+\S+$', line, re.I):
            line = ''
        m = re.match(r'(\w+)\s+equ\s+(.*)$', line, re.I)
        if m:
            line = '%s = %s' % m.groups()
        if re.match(r'\s*\.import\b', line, re.I):
            line = ''                   # as makes unknown names external
        m = re.match(r'\s*\.(?:export|globl)\s+(.*)$', line, re.I)
        if m:
            line = '\t.globl ' + m.group(1)
        m = re.match(r'\s*\.macro\s+(\w+)\s*(.*)$', line, re.I)
        if m:
            macro = re.split(r'[\s,]+', m.group(2))
            line = '\t.macro %s %s' % m.groups()
        m = re.match(r"(\s*(?:\w+:)?\s*\.ascii\s+)'([^']*)'$", line, re.I)
        if m:
            out.append('%s"%s"' % (m.group(1), re.sub(r'(["\\])', r'\\\1',
                                                  m.group(2))))
            continue
        m = re.match(r'(\s*(?:\.?\w+:)?\s*)(\.?[A-Za-z_]\w*(?:\.\w)?)(\s.*)?$',
                     line)
        if m and not re.match(r'\s*\w+\s*=', line) and not line.lstrip().startswith('.macro'):
            lab, op, args = m.group(1), m.group(2).lower(), m.group(3) or ''
            if op[:3] in ('dc.', 'ds.') or op in ('dc', 'ds'):
                op = '.' + op
            if op in ('.dc', '.ds'):
                op += '.w'
            elif op == '.code':
                op = '.text'
            elif op == '.offset':
                op = '.struct'
            elif op == '.align':        # in bytes
                op = '.balign'
            elif op == '.local':        # \@ makes a label new each time
                local += re.split(r'[\s,]+', args.strip())
                op = args = ''
            elif op == '.endm':
                macro, local = [], []
            elif op == 'moveq.l' or op[1:-2] in COND and op[0] == 's':
                op = op[:-2]
            elif op.split('.')[0] in BRANCH:    # as picks the size, like PASM
                op = {'bhs': 'bcc', 'blo': 'bcs'}.get(op.split('.')[0],
                                                      op.split('.')[0])
                op = 'jbsr' if op == 'bsr' else 'j' + op[1:]
            elif op in WORD:
                op += '.w'
            m = re.match(r'\s*(?:cacr\s*,\s*d(\d)|d(\d)\s*,\s*cacr)$', args)
            if op.startswith('movec') and m:    # as wants a 68010 for this
                if m.group(1):
                    op, args = '.dc.w', ' 0x4e7a,0x%s002' % m.group(1)
                else:
                    op, args = '.dc.w', ' 0x4e7b,0x%s002' % m.group(2)
            if not op.startswith('.') or op[:4] in ('.dc.', '.ds.'):
                for a, regs in aliases.items():
                    args = re.sub(r'#?\b%s\b' % a, regs, args)
                if op == '.dc.b':
                    args = re.sub(r'(["\'])(.*?)\1', byte_list, args)
                    args = args.rstrip(', ')
                args = REGS.sub(lambda r: '%' + r.group(1).lower(), args)
            if op == 'jmp':             # always 6 bytes: see NEO_CLIS.S
                args = re.sub(r'^\s*(\w+)$', r' (\1).l', args)
            for p in macro:
                args = re.sub(r'\b%s\b' % p, r'\\' + p, args)
            # an index register is .w unless it says .l; as would take .l
            args = re.sub(r'(,\s*%[ad][0-7])\)', r'\1.w)', args)
            line = lab + op + args.rstrip(', ')
            for p in local:
                line = re.sub(r'\b%s\b' % p, lambda r: p + r'\@', line)
        line = re.sub(r"'([^']{1,4})'", char_const, line)
        line = re.sub(r'\$([0-9A-Fa-f]+)', r'0x\1', line)
        out.append(line)
    return '\n'.join(out) + '\n'


def main(argv):
    defines = [tuple(a[2:].split('=', 1)) for a in argv if a.startswith('-D')]
    files = [a for a in argv if not a.startswith('-D')]
    if len(files) != 2:
        sys.exit(__doc__)
    with open(files[0], encoding='latin-1', newline='') as f:
        text = f.read().replace('\r', '')
    with open(files[1], 'w', encoding='latin-1') as f:
        f.write(convert(text.replace('\x1a', ''), defines))


if __name__ == '__main__':
    main(sys.argv[1:])
