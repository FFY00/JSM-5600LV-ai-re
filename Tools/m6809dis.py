#!/usr/bin/env python3
"""Disassembler for Motorola 6809 program dumps. Needs the Python package capstone.

Usage: m6809dis.py DUMP OUT.asm --code 3000-A666 --end AF57 [--table AEE8-AF4F] [--names names.txt]

DUMP is a full 64 KB image, or a shorter one that ends at FFFF. All numbers are hex.
--code   where program code may be. Code is followed from the reset, FIRQ, IRQ, NMI and SWI vectors,
         then every gap that decodes cleanly as a routine is added
--end    last address to print
--table  list of routine addresses, used as extra starting points. They are shown as routines only if they start like one
--names  one 'hexaddress name' per line
--data   constants inside the code area, for example 3772-377D. May be repeated
--dp     direct page, for example 10. Short addresses then get their name as a comment
"""
import argparse, re, sys
from capstone import Cs, CS_ARCH_M680X, CS_MODE_M680X_6809


def rng(t): a, b = t.split('-'); return int(a, 16), int(b, 16)


def load_names(path):
    out = {}
    for l in open(path) if path else ():
        l = l.split('#')[0].split()
        if len(l) == 2: out[int(l[0], 16)] = l[1]
    return out


class Dis:
    def __init__(s, rom, lo, hi, tables=(), data=(), dp=None):
        s.d = b'\xff' * (65536 - len(rom)) + rom; s.lo, s.hi = lo, hi + 1; s.data, s.dp = data, dp
        s.md = Cs(CS_ARCH_M680X, CS_MODE_M680X_6809)
        s.seen, s.calls, s.jumps = {}, set(), set()
        vec = [s.w(a) for a in range(0xfff2, 0x10000, 2)]
        s.follow([v for v in vec if s.lo <= v < s.hi])
        s.follow([v for a, b in tables for v in (s.w(x) for x in range(a, b, 2)) if s.lo <= v < s.hi], False)
        s.fill()

    def w(s, a): return s.d[a] << 8 | s.d[a + 1]

    def ins(s, a):
        if any(x <= a <= y for x, y in s.data): return None
        i = next(s.md.disasm(s.d[a:a + 6], a, 1), None)
        if not i: return None
        o, k = i.op_str, i.size
        if o.endswith(', pcr') and s.d[a + k - 2] in (0x8c, 0x9c): o = '$%04x, pcr' % ((a + k + (s.d[a + k - 1] ^ 128) - 128) & 0xffff)   # capstone prints these wrong
        return k, i.mnemonic, o

    def flow(s, starts):
        new, work, c, j = {}, list(starts), set(), set()
        while work:
            a = work.pop()
            while a not in s.seen and a not in new:
                i = s.ins(a) if s.lo <= a < s.hi else None
                if not i: return None
                new[a] = i; n, m, o = i
                if re.match(r'l?b(?!it)', m) or m in ('jsr', 'jmp'):
                    t = re.match(r'\$([0-9a-f]+)$', o)
                    if t: t = int(t[1], 16); work.append(t); (c if m in ('jsr', 'bsr', 'lbsr') else j).add(t)
                a += n
                if m in ('bra', 'lbra', 'jmp', 'rts', 'rti') or m in ('puls', 'pulu') and 'pc' in o or m == 'tfr' and o.endswith('pc'): break
        return new, c, j

    def follow(s, starts, routine=True):
        for a in starts:
            r = s.flow([a])
            if r is None: print('warning: code from %04X runs into something that is not code' % a, file=sys.stderr); continue
            s.seen.update(r[0]); s.calls |= r[1]; s.jumps |= r[2]; (s.calls if routine or s.seen[a][1] in ('leas', 'pshs', 'pshu') else s.jumps).add(a)

    def gaps(s):
        cov = bytearray(65536)
        for a, (n, _, _) in s.seen.items(): cov[a:a + n] = b'\1' * n
        a, g = s.lo, []
        while a < s.hi:
            b = a
            while a < s.hi and not cov[a]: a += 1
            if a > b: g.append((b, a))
            a += 1
        return g

    def fill(s):
        again = True
        while again:
            again = False
            inside = {x for a, (n, _, _) in s.seen.items() for x in range(a + 1, a + n)}
            for a, e in s.gaps():
                r = s.flow([a])
                if r is None or any(x in inside for x in r[0]): continue
                s.seen.update(r[0]); s.calls |= r[1]; s.jumps |= r[2]; again = True
                (s.calls if s.seen[a][1] in ('leas', 'pshs', 'pshu') else s.jumps).add(a); break

    def text(s, last, names):
        refs = {}
        for a, (n, m, o) in s.seen.items():
            t = re.match(r'\$([0-9a-f]+)$', o)
            if t: refs.setdefault(int(t[1], 16), []).append(a)
        def op(o): return re.sub(r'\$([0-9a-f]{4})\b', lambda m: names.get(int(m[1], 16), m[0]), o)
        def note(m, o):
            if re.match(r'#-?\d+$', o) and re.match(r'(ld|add|sub|cmp)[dxyus]', m): v = int(o[1:]) & 0xffff
            elif s.dp is not None and re.match(r'\$[0-9a-f]{2}$', o): v = s.dp << 8 | int(o[1:], 16)
            else: return ''
            if v in names and (v > 0xfff or o[0] != '#'): return '; ' + names[v]
            if v in cut and v >= s.hi:
                e = s.d.find(0, v); x = s.d[v:e]
                return '; "%s"' % x.decode('latin1') if x and e - v < 80 and all(32 <= c < 127 for c in x) else '; constant'
            return ''
        cut = {v for v in names if s.lo <= v <= last}
        for n, m, o in s.seen.values():
            if re.match(r'#-?\d+$', o) and re.match(r'ld[dxyu]', m) and s.hi <= int(o[1:]) & 0xffff <= last and int(o[1:]) & 0xffff > 255: cut.add(int(o[1:]) & 0xffff)
        out, a = [], s.lo
        while a <= last:
            if a in s.seen:
                n, m, o = s.seen[a]
                if a in s.calls: out.append('\n; ---- %s (%04X)  from %s' % (names.get(a, 'sub_%04X' % a), a, ' '.join('%04X' % x for x in sorted(refs.get(a, []))[:12]) or 'nowhere'))
                elif a in s.jumps: out.append('L%04X:' % a)
                out.append(('%04X %-11s %-6s %-18s %s' % (a, s.d[a:a + n].hex(), m, op(o), note(m, o))).rstrip()); a += n
            else:
                b = a; a += 1
                if b in names: out.append('%s:' % names[b])
                while a <= last and a not in s.seen and a - b < 16 and a not in cut: a += 1
                out.append('%04X .data %-32s %s' % (b, s.d[b:a].hex(), ''.join(chr(c) if 32 <= c < 127 else '.' for c in s.d[b:a])))
        return '\n'.join(out) + '\n'


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('dump'); p.add_argument('out'); p.add_argument('--code', type=rng, required=True)
    p.add_argument('--end', type=lambda t: int(t, 16)); p.add_argument('--table', type=rng, action='append', default=[]); p.add_argument('--names')
    p.add_argument('--data', type=rng, action='append', default=[]); p.add_argument('--dp', type=lambda t: int(t, 16))
    A = p.parse_args(); D = Dis(open(A.dump, 'rb').read(), *A.code, A.table, A.data, A.dp)
    open(A.out, 'w').write(D.text(A.end or A.code[1], load_names(A.names)))
    left = sum(b - a for a, b in D.gaps())
    print('%d instructions, %d routines, %d bytes of the code area not decoded' % (len(D.seen), len(D.calls), left))
