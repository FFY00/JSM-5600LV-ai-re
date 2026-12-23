#!/usr/bin/env python3
"""Turn GAL16V8 JEDEC fuse maps into logic equations.

  galdis.py FILE.jed [...]                 equations with pin numbers
  galdis.py --pins pins.json FILE.jed ...  equations with signal names
  galdis.py --check FILE.jed ...           one line of health checks per file
  galdis.py --verilog FILE.jed             Verilog model, for simulation
  galdis.py --table FILE.jed OUTPIN        truth table over the inputs that matter

pins.json: {"CD-U19": {"1": "NAME", ...}, ...}. The key must start the file name.

Notation: NAME = the pin is high, !NAME = the pin is low, & = and, # = or.
":=" is a register, clocked by the rising edge of pin 1.
A name starting with n is a signal that is active when low.
"""
import sys, re, json, os, itertools

ROWS, COLS = 64, 32
PAIRS = {  # pin behind each pair of columns
    'registered': [2, 19, 3, 18, 4, 17, 5, 16, 6, 15, 7, 14, 8, 13, 9, 12],
    'complex':    [2, 1, 3, 18, 4, 17, 5, 16, 6, 15, 7, 14, 8, 13, 9, 11],
    'simple':     [2, 1, 3, 19, 4, 18, 5, 17, 6, 14, 7, 13, 8, 12, 9, 11],
}


class Gal:
    def __init__(self, path):
        self.path = path
        self.stem = os.path.basename(path).rsplit('.', 1)[0]
        raw = open(path, 'rb').read()
        a, b = raw.find(b'\x02'), raw.find(b'\x03')
        self.sum_ok = None
        if 0 <= a < b:
            m = re.match(rb'[0-9A-Fa-f]{4}', raw[b + 1:b + 5])
            if m:
                want = int(m.group(), 16)
                std = sum(raw[a:b + 1]) & 0xffff
                # XGecu programmers double every CR but do not count the extra ones, STX, ETX
                # and three more CRs. Found by experiment: it fits all 60 dumps in this project.
                xgecu = sum(raw[a + 1:b].replace(b'\r\r\n', b'\r\n')) - 39 & 0xffff
                self.sum_ok = want in (0, std, xgecu)
                self.sum_calc, self.sum_file = std, want
        text = raw.decode('latin1')
        n = int(re.search(r'\*?QF(\d+)', text).group(1))
        if n != 2194:
            raise SystemExit(f'{path}: {n} fuses, only GAL16V8 (2194) is supported')
        d = re.search(r'\*\s*F([01])', text)
        self.fuse = [int(d.group(1)) if d else 0] * n
        for m in re.finditer(r'\*\s*L(\d+)\s+([01\s]+)', text):
            bits = re.sub(r'\s', '', m.group(2))
            p = int(m.group(1))
            self.fuse[p:p + len(bits)] = map(int, bits)
        assert len(self.fuse) == n
        f = self.fuse
        c = re.search(r'\*\s*C([0-9A-Fa-f]{4})', text)
        calc = sum(b << (i % 8) for i, b in enumerate(f)) & 0xffff
        self.fuse_ok = c is not None and int(c.group(1), 16) == calc
        g = re.search(r'\*\s*G([01])', text)
        self.secured = g and g.group(1) == '1'
        self.xor, self.ac1 = f[2048:2056], f[2120:2128]
        self.ues = bytes(int(''.join(map(str, f[2056 + 8 * i:2064 + 8 * i])), 2) for i in range(8))
        self.ptd = f[2128:2192]
        self.syn, self.ac0 = f[2192:2194]
        self.mode = {(1, 0): 'simple', (1, 1): 'complex', (0, 1): 'registered'}.get((self.syn, self.ac0))
        self.cells = {}
        if self.mode:
            for i in range(8):
                self.cells[19 - i] = self._cell(i)

    def term(self, row):
        """dict pin->level, or None when the term can never be true."""
        if not self.ptd[row]:
            return None
        t = {}
        bits = self.fuse[row * COLS:row * COLS + COLS]
        for i, pin in enumerate(PAIRS[self.mode]):
            hi, lo = bits[2 * i] == 0, bits[2 * i + 1] == 0
            if hi and lo:
                return None
            if hi or lo:
                t[pin] = int(hi)
        return t

    def _cell(self, i):
        rows = list(range(8 * i, 8 * i + 8))
        reg, oe, kind = False, {}, 'output'
        if self.mode == 'simple':
            if self.ac1[i]:
                kind, oe = 'input', None
        elif self.mode == 'complex' or self.ac1[i]:
            oe = self.term(rows.pop(0))
        else:
            reg, oe = True, {11: 0}
        terms = [t for t in map(self.term, rows) if t is not None]
        if oe is None:
            kind = 'input'
        return dict(kind=kind, reg=reg, oe=oe, terms=terms, high=self.xor[i])

    def outputs(self):
        return [p for p in sorted(self.cells) if self.cells[p]['kind'] == 'output']

    def used_inputs(self):
        s = set()
        for p in self.outputs():
            c = self.cells[p]
            for t in c['terms'] + [c['oe']]:
                s |= set(t)
            if c['reg']:
                s |= {1, 11}
        return sorted(s)

    def value(self, pin, lv):
        """Level the sum of products puts on an output for pin levels lv."""
        c = self.cells[pin]
        s = any(all(lv[p] == v for p, v in t.items()) for t in c['terms'])
        return int(s) if c['high'] else int(not s)

    def health(self):
        """Reasons to distrust the dump, and oddities that are worth knowing."""
        w = []
        if not self.fuse_ok: w.append('FUSE CHECKSUM WRONG')
        if self.sum_ok is False: w.append(f'file checksum differs (file {self.sum_file:04X}, calculated {self.sum_calc:04X})')
        if self.secured: w.append('security flag set')
        a = self.fuse[:2048]
        if all(a): w.append('BLANK (all fuses 1)')
        elif not any(a): w.append('EMPTY (all fuses 0)')
        if not self.mode: w.append(f'INVALID MODE SYN={self.syn} AC0={self.ac0}')
        if not all(self.ptd): w.append('product terms disabled')
        for p in (self.outputs() if self.mode else []):
            c = self.cells[p]
            if not c['terms']: w.append(f'pin {p} constant')
            if {} in c['terms']: w.append(f'pin {p} has an always-true term')
        # a used row that needs an input both high and low: a sign of a bad read
        for r in range(ROWS):
            b = self.fuse[r * 32:r * 32 + 32]
            both = sum(b[i] == 0 and b[i + 1] == 0 for i in range(0, 32, 2))
            if 0 < both < 16: w.append(f'row {r} has impossible inputs')
        return w


def names_for(g, table):
    for k, v in table.items():
        s = g.stem
        if s == k or s.startswith(k + '-') or ('-' + k + '-') in s:
            return {int(p): n for p, n in v.items() if p.isdigit()}
    return {}


def equations(g, nm):
    N = lambda p: nm.get(p) or f'p{p}'
    lit = lambda p, v: ('' if v else '!') + N(p)
    prod = lambda t: ' & '.join(lit(p, t[p]) for p in sorted(t)) or '1'
    out = []
    for p in g.outputs():
        c = g.cells[p]
        lhs = ('' if c['high'] else '!') + N(p)
        op = ':=' if c['reg'] else '='
        terms = [prod(t) for t in c['terms']] or ['0']
        out.append(f'{lhs:<12} {op} ' + ('\n' + ' ' * 13 + '# ').join(terms))
        if c['oe']:
            if not c['reg']:
                out.append(f'{N(p)}.oe'.ljust(12) + ' = ' + prod(c['oe']))
    if any(g.cells[p]['reg'] for p in g.outputs()):
        out.append(f'registers: clock {N(1)} rising, outputs driven while {N(11)} is low')
    return '\n'.join(out)


def verilog(g, nm):
    N = lambda p: f'p{p}'
    lit = lambda p, v: ('' if v else '~') + N(p)
    prod = lambda t: '(' + (' & '.join(lit(p, t[p]) for p in sorted(t)) or "1'b1") + ')'
    v = [f'// {g.stem}, {g.mode} mode']
    v += [f'//   p{p} = {n}' for p, n in sorted(nm.items())]
    outs = g.outputs()
    v.append(f'module {re.sub(chr(92)+"W", "_", g.stem)}(' + ', '.join(
        ('inout ' if p in outs else 'input ') + N(p) for p in range(1, 20) if p != 10) + ');')
    for p in outs:
        c = g.cells[p]
        e = ' | '.join(map(prod, c['terms'])) or "1'b0"
        e = f'({e})' if c['high'] else f'~({e})'
        if c['reg']:
            v += [f'  reg r{p} = 1\'b1; always @(posedge p1) r{p} <= {e};', f"  assign p{p} = ~p11 ? r{p} : 1'bz;"]
        elif c['oe']:
            v.append(f"  assign p{p} = {prod(c['oe'])} ? {e} : 1'bz;")
        else:
            v.append(f'  assign p{p} = {e};')
    return '\n'.join(v + ['endmodule'])


def table(g, pin, nm):
    c = g.cells[pin]
    ins = sorted({p for t in c['terms'] for p in t})
    print(' '.join(nm.get(p, f'p{p}') for p in ins), '|', nm.get(pin, f'p{pin}'))
    for lv in itertools.product((0, 1), repeat=len(ins)):
        print(' '.join(str(v).rjust(len(nm.get(p, f'p{p}'))) for p, v in zip(ins, lv)), '|', g.value(pin, dict(zip(ins, lv))))


def main():
    a = sys.argv[1:]
    if not a or a[0] in ('-h', '--help'):
        return print(__doc__)
    tab, what = {}, 'eq'
    while a and a[0].startswith('--'):
        o = a.pop(0)
        if o == '--pins': tab = json.load(open(a.pop(0)))
        elif o in ('--check', '--verilog', '--table'): what = o[2:]
        else: raise SystemExit(f'unknown option {o}')
    pin = int(a.pop()) if what == 'table' else None
    for f in a:
        g = Gal(f)
        nm = names_for(g, tab)
        if what == 'check':
            h = g.health()
            if nm:
                h += [f'pin {p} has no name' for p in sorted({*g.used_inputs(), *g.outputs()}) if p not in nm]
            print(f"{g.stem:<24} {g.mode or '?':<10} {len(g.outputs())} outputs  " + ('; '.join(h) or 'ok'))
        elif what == 'verilog': print(verilog(g, nm))
        elif what == 'table': table(g, pin, nm)
        else: print(f'== {g.stem}  ({g.mode} mode)\n{equations(g, nm)}\n')


if __name__ == '__main__':
    main()
