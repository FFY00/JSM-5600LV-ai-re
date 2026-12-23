#!/usr/bin/env python3
"""Disassembler for NEC V50 (x86, 16-bit real mode) program dumps.

  v50dis.py [options] EVEN.bin ODD.bin OUT.asm     two EPROMs, joined byte by byte
  v50dis.py [options] JOINED.bin OUT.asm           already joined

Options:
  --base HEX      address of the first byte. Default: the image ends at FFFFF
  --ds HEX        data segment used by the program, to show strings and names
  --ram FILE      dump of memory from address 0, taken after start-up (v50boot.py)
  --names FILE    names, one "SEG:OFF name" (code) or "D:OFF name" (data) or
                  "P:PORT name" (I/O port) per line. Text after # is a
                  comment. For code it is printed above the routine, without
                  the linear address at its start
  --bin FILE      also write the joined image
  --ports         print every I/O port with the places that use it
  --no-scan       follow references only, do not look for unreferenced routines

Code is found from the reset vector, calls, far pointers in calls, Microsoft C
switch tables and the usual start of a routine (55 8B EC). What is not reached is
printed as data. Addresses are SEG:OFF as the program uses them.

Needs the Python package capstone.
"""
import sys, re, argparse, bisect
from collections import defaultdict
from capstone import Cs, CS_ARCH_X86, CS_MODE_16
from capstone.x86 import *

JCC = {X86_INS_JO, X86_INS_JNO, X86_INS_JB, X86_INS_JAE, X86_INS_JE, X86_INS_JNE, X86_INS_JBE, X86_INS_JA,
       X86_INS_JS, X86_INS_JNS, X86_INS_JP, X86_INS_JNP, X86_INS_JL, X86_INS_JGE, X86_INS_JLE, X86_INS_JG,
       X86_INS_JCXZ, X86_INS_LOOP, X86_INS_LOOPE, X86_INS_LOOPNE}


class Dis:
    def __init__(self, img, base, ds=None, ram=None):
        self.img, self.base, self.ds, self.ram = img, base, ds, ram
        self.md = Cs(CS_ARCH_X86, CS_MODE_16); self.md.detail = True
        self.ins = {}            # linear address -> (insn, cs)
        self.owner = {}          # every byte of code -> start of its instruction
        self.xref = defaultdict(set)   # code address -> {(from, kind)}
        self.dref = defaultdict(set)   # data offset -> {(from, r/w/a)}
        self.ports = defaultdict(set)
        self.funcs = {}          # linear -> cs
        self.ptr = {}            # data offset -> routine it points to
        self.tables = {}         # linear -> (cs, [targets])
        self.keys, self.case = {}, {}   # searched values, and the values that belong to a table
        self.hidden = {}         # instruction -> address inside it that is also jumped to
        self.odd = []            # places where decoding went wrong

    def b(self, a, n=1): return self.img[a - self.base:a - self.base + n]
    def w(self, a): return int.from_bytes(self.b(a, 2), 'little')
    def inside(self, a): return self.base <= a < self.base + len(self.img)

    def insn(self, a, cs):
        off = (a - (cs << 4)) & 0xffff
        return next(self.md.disasm(self.b(a, 12), off, 1), None)

    def follow(self, start, cs, func=False):
        if func: self.funcs.setdefault(start, cs)
        todo = [(start, cs)]
        while todo:
            a, cs = todo.pop()
            dx = None; prev = []
            while self.inside(a) and a not in self.ins:
                if a in self.owner:           # Microsoft C jumps over "sub ax,ax" by hiding it in a "test ax,"
                    if self.b(self.owner[a]) == b'\xa9' and a == self.owner[a] + 1: self.hidden[self.owner[a]] = a
                    else: self.odd.append((a, 'middle of an instruction'))
                    break
                i = self.insn(a, cs)
                if i is None: self.odd.append((a, 'not an instruction')); break
                self.ins[a] = (i, cs)
                for k in range(i.size): self.owner[a + k] = a
                seg = cs << 4
                ops = i.operands; nxt = a + i.size; stop = False
                if i.id in JCC:
                    t = seg + (ops[0].imm & 0xffff); self.xref[t].add((a, 'j')); todo.append((t, cs))
                elif i.id == X86_INS_JMP and ops[0].type == X86_OP_IMM:
                    t = seg + (ops[0].imm & 0xffff); self.xref[t].add((a, 'j')); todo.append((t, cs)); stop = True
                elif i.id == X86_INS_CALL and ops[0].type == X86_OP_IMM:
                    t = seg + (ops[0].imm & 0xffff); self.xref[t].add((a, 'c'))
                    if self.inside(t): self.funcs.setdefault(t, cs); todo.append((t, cs))
                elif i.id in (X86_INS_LCALL, X86_INS_LJMP) and ops[0].type == X86_OP_IMM and len(ops) == 2:
                    s, o = ops[0].imm & 0xffff, ops[1].imm & 0xffff
                    t = (s << 4) + o & 0xfffff; self.xref[t].add((a, 'C'))
                    if self.inside(t): self.funcs.setdefault(t, s); todo.append((t, s))
                    stop = i.id == X86_INS_LJMP
                elif i.id in (X86_INS_JMP, X86_INS_LJMP):
                    stop = True
                    m = ops[0].mem if ops[0].type == X86_OP_MEM else None
                    if m and m.segment == X86_REG_CS and m.base in (X86_REG_BX, X86_REG_DI, X86_REG_SI):
                        prev = [(x, self.ins[x][0]) for x in range(a - 40, a + 1) if x in self.ins]
                        for t in self.sparse(m.disp, cs, prev) or self.table(seg + (m.disp & 0xffff), cs, prev):
                            self.xref[t].add((a, 't')); todo.append((t, cs))
                elif i.id in (X86_INS_RET, X86_INS_RETF, X86_INS_IRET, X86_INS_HLT): stop = True
                if i.id in (X86_INS_IN, X86_INS_OUT):
                    o = ops[1] if i.id == X86_INS_IN else ops[0]
                    p = o.imm & 0xff if o.type == X86_OP_IMM else self.dxval(a, prev)
                    self.ports[p].add((a, 'r' if i.id == X86_INS_IN else 'w', self.alval(prev) if i.id == X86_INS_OUT else None))
                self.data(a, i)
                prev.append((a, i)); prev = prev[-12:]
                if stop: break
                a = nxt

    @staticmethod
    def back(prev, reg8, reg16):
        """Constant last moved into a register in straight-line code."""
        for a, i in reversed(prev):
            if i.id in (X86_INS_CALL, X86_INS_LCALL): return None
            if i.operands and i.operands[0].type == X86_OP_REG and i.operands[0].reg in (reg8, reg16):
                if i.id == X86_INS_MOV and i.operands[1].type == X86_OP_IMM: return i.operands[1].imm & 0xffff
                if i.id in (X86_INS_SUB, X86_INS_XOR) and i.operands[1].type == X86_OP_REG and i.operands[1].reg == i.operands[0].reg: return 0
                return None
        return None
    def dxval(self, a, prev): return self.back(prev, X86_REG_DL, X86_REG_DX)
    def alval(self, prev): return self.back(prev, X86_REG_AL, X86_REG_AX)

    def sparse(self, disp, cs, prev):
        """Switch on scattered values: a list searched with repne scasb or scasw, then a list of targets."""
        k = n = None; size = 0; back = False
        for _, i in prev:
            r = i.operands[0].reg if i.operands and i.operands[0].type == X86_OP_REG else 0
            if i.id == X86_INS_MOV and r in (X86_REG_DI, X86_REG_CX) and i.operands[1].type == X86_OP_IMM:
                if r == X86_REG_DI: k = i.operands[1].imm & 0xffff
                else: n = i.operands[1].imm & 0xffff
            if i.id in (X86_INS_SCASB, X86_INS_SCASW): size = 1 if i.id == X86_INS_SCASB else 2
            if i.id == X86_INS_SUB and r == X86_REG_DI: back = True
        if not size or k is None or n is None or back != (size == 1): return None
        seg = cs << 4; first = (k - n + 2 if size == 1 else k + 2) + disp & 0xffff
        out = [seg + self.w(seg + first + 2 * j) for j in range(n)]
        self.keys[seg + k] = (cs, size, [int.from_bytes(self.b(seg + k + size * j, size), 'little') for j in range(n)])
        self.tables[seg + first] = (cs, out); self.case[seg + first] = self.keys[seg + k][2]
        return out

    def table(self, t, cs, prev):
        """Entries of a jump table. It ends at the nearest target or at known code."""
        seg = cs << 4; out = []; low = 1 << 30; n = None
        for a, i in reversed(prev):             # number of entries from the range check
            if i.id == X86_INS_CMP and i.operands[0].type == X86_OP_REG and i.operands[1].type == X86_OP_IMM: n = (i.operands[1].imm & 0xffff) + 1; break
            if i.id == X86_INS_MOV and i.operands[0].type == X86_OP_REG and i.operands[0].reg == X86_REG_CX \
               and i.operands[1].type == X86_OP_IMM: n = (i.operands[1].imm & 0xffff) + 1; break
        a = t
        while self.inside(a) and a not in self.owner and (a < low or low < t) and (n is None or len(out) < n):
            v = seg + self.w(a)
            if not self.inside(v) or abs(v - t) > 0x3000: break
            out.append(v); low = min(low, v) if v > t else low; a += 2
        self.tables[t] = (cs, out)
        return out

    def data(self, a, i):
        for k, o in enumerate(i.operands):
            if o.type == X86_OP_MEM and o.mem.segment in (0, X86_REG_DS) and o.mem.base not in (X86_REG_BP,) and i.id != X86_INS_LEA:
                d = o.mem.disp & 0xffff
                if o.mem.base == 0 and o.mem.index == 0 or 0x100 <= d < 0xf000:
                    w = k == 0 and i.id not in (X86_INS_CMP, X86_INS_TEST, X86_INS_PUSH, X86_INS_CALL, X86_INS_LCALL)
                    self.dref[d].add((a, 'w' if w else 'r'))
        if i.id == X86_INS_MOV and i.operands[0].type == X86_OP_REG and i.operands[1].type == X86_OP_IMM:
            nx = self.b(a + i.size, 3)
            if nx[:1] == b'\x1e' or nx[:2] in (b'\x8c\xda',) or nx[1:2] == b'\x1e':   # push ds / mov dx,ds
                self.dref[i.operands[1].imm & 0xffff].add((a, 'a'))

    def scan(self):
        """Routines that nothing calls directly (tables of pointers, interrupts)."""
        pat = re.compile(rb'\x55\x8b\xec|\xc8..\x00\x1e'); new = 0
        starts = sorted(self.funcs)
        for m in pat.finditer(self.img):
            a = self.base + m.start()
            if a in self.owner or any(t <= a < t + 2 * len(v[1]) for t, v in self.tables.items()): continue
            k = bisect.bisect(starts, a) - 1
            cs = self.funcs[starts[max(k, 0)]]
            if not 0 <= a - (cs << 4) < 0x10000: cs = a >> 4
            self.follow(a, cs, True); self.xref[a].add((0, 's')); new += 1
        return new


PURPOSE = {}                           # routine -> comment from the names file


def load_names(path):
    code, data, port = {}, {}, {}
    if path:
        for l in open(path):
            l, _, c = l.partition('#'); l = l.split(); c = c.split()
            if len(l) < 2: continue
            k, v = l[0], l[1]
            if k.startswith('D:'): data[int(k[2:], 16)] = v
            elif k.startswith('P:'): port[int(k[2:], 16)] = v
            else: s, o = k.split(':'); a = (int(s, 16) << 4) + int(o, 16); code[a] = v
            if c and c[0].upper() == f'{a:05X}': c = c[1:]
            if c and ':' not in k[:2]: PURPOSE[a] = ' '.join(c)
    return code, data, port


def track(i, const):
    "Follows constants through straight-line code: mov ax, 40 / mov es, ax. Anything not understood is forgotten"
    o = i.operands
    if i.mnemonic == 'mov' and len(o) == 2 and o[0].type == X86_OP_REG:
        r = i.reg_name(o[0].reg); v = o[1].imm & 0xffff if o[1].type == X86_OP_IMM and o[1].size == 2 else const.get(i.reg_name(o[1].reg)) if o[1].type == X86_OP_REG else None
        if r[-1] in 'lh': r = r[0] + 'x'; v = None
        const.pop(r, None)
        if v is not None: const[r] = v
        return
    if i.id in (X86_INS_CALL, X86_INS_LCALL, X86_INS_INT) or i.id in (X86_INS_JMP, X86_INS_LJMP, X86_INS_RET, X86_INS_RETF, X86_INS_IRET): const.clear(); return
    if i.mnemonic in ('les', 'lds') or i.mnemonic == 'pop' and i.op_str in ('es', 'ds'): const.pop('es', None)
    for r in i.regs_access()[1]:
        n = i.reg_name(r); const.pop(n[0] + 'x' if n[-1] in 'lh' and len(n) == 2 else n, None)


def emit(d, path, names):
    code, data, port = names
    def sa(a, cs): return f'{cs:04X}:{(a - (cs << 4)) & 0xffff:04X}'
    def label(a):
        cs = d.funcs.get(a) or (d.ins[a][1] if a in d.ins else d.ins[d.owner[a]][1] if a in d.owner else a >> 4)
        return code.get(a) or ('sub_' if a in d.funcs else 'loc_') + sa(a, cs).replace(':', '_')
    def text(off):
        if d.ram is None or d.ds is None: return None
        p = (d.ds << 4) + off; s = d.ram[p:p + 60].split(b'\0')[0]
        if len(s) >= 3 and all(32 <= c < 127 or c in (9, 10, 13) for c in s): return repr(s.decode())
    const = {}      # registers with a known value, to name es: accesses to the data segment
    out = open(path, 'w'); a = d.base; end = d.base + len(d.img)
    while a < end:
        if a in d.ins:
            i, cs = d.ins[a]; refs = sorted(x for x in d.xref.get(a, ()))
            if a in d.funcs:
                who = [sa(f, d.ins[f][1]) for f, k in refs if k in 'cC' and f in d.ins]
                out.write(f'\n; ---------------- {label(a)}   linear {a:05X}\n')
                if a in PURPOSE: out.write(f'; {PURPOSE[a]}\n')
                pt = [f'{o:04X}' for o, t in d.ptr.items() if t == a]
                if pt: out.write(f'; pointer to it in data at {", ".join(pt)}\n')
                out.write('; called from ' + (', '.join(who[:12]) + (f' and {len(who)-12} more' if len(who) > 12 else '') if who else 'nowhere directly') + '\n')
                out.write(f'{label(a)}:\n')
            elif refs: out.write(f'{label(a)}:\n')
            if a in d.funcs or refs: const.clear()
            note = []; op = i.op_str
            if i.id in JCC or i.id in (X86_INS_JMP, X86_INS_CALL) and i.operands[0].type == X86_OP_IMM:
                op = label((cs << 4) + (i.operands[0].imm & 0xffff))
            elif i.id in (X86_INS_LCALL, X86_INS_LJMP) and len(i.operands) == 2:
                t = ((i.operands[0].imm & 0xffff) << 4) + (i.operands[1].imm & 0xffff) & 0xfffff
                op = label(t) if t in d.ins else f'{i.operands[0].imm&0xffff:04X}:{i.operands[1].imm&0xffff:04X}'
            for off, users in ((o, d.dref[o]) for o in cand(d, a, i)):
                if any(f == a for f, _ in users):
                    if off in data: note.append(data[off])
                    k = [t for f, t in users if f == a]
                    s = text(off) if 'a' in k else None
                    if s: note.append(s)
            if d.ds is not None and const.get('es') == d.ds:
                note += [data[o.mem.disp & 0xffff] for o in i.operands if o.type == X86_OP_MEM and o.mem.segment == X86_REG_ES and o.mem.disp & 0xffff in data and data[o.mem.disp & 0xffff] not in note]
            track(i, const)
            if i.id in (X86_INS_IN, X86_INS_OUT):
                for p, us in d.ports.items():
                    for f, k, v in us:
                        if f == a: note.append(('port ?' if p is None else f'port {p:04X} {port.get(p,"")}'.rstrip()) + (f' = {v&0xff:02X}' if v is not None else ''))
            if a in d.hidden: note.append(f'{label(d.hidden[a])} is inside: {d.insn(d.hidden[a], cs).mnemonic} {d.insn(d.hidden[a], cs).op_str}')
            line = f'  {sa(a, cs)}  {i.bytes.hex():<14} {i.mnemonic} {op}'
            out.write((f'{line:<66} ; ' + ', '.join(note) if note else line) + '\n'); a += i.size
        elif a in d.tables and d.tables[a][1]:
            cs, ts = d.tables[a]; out.write(f'  ; jump table, {len(ts)} entries\n')
            for k, t in enumerate(ts):
                out.write(f'  {sa(a + 2*k, cs)}  .dw {label(t)}   ; {k}' + (f', value {d.case[a][k]:X}' if a in d.case else '') + '\n')
            a += 2 * len(ts)
        elif a in d.keys:
            cs, size, ks = d.keys[a]
            out.write(f'  {sa(a, cs)}  {".db" if size == 1 else ".dw"} ' + ' '.join(f'{k:0{2*size}X}' for k in ks) + '   ; searched values\n'); a += size * len(ks)
        else:
            e = a
            while e < end and e not in d.ins and not (e in d.keys and e != a) and not (e in d.tables and d.tables[e][1] and e != a) and e - a < 1 << 20: e += 1
            blk = d.b(a, e - a)
            if len(set(blk)) == 1 and len(blk) > 1: out.write(f'  {a:05X}  .fill {len(blk)} x {blk[0]:02X}\n')
            else:
                k = 0
                while k < len(blk):
                    r = blk[k:k + 16]; n = 0
                    while blk[k:k + 16] == b'\xff' * 16: k += 16; n += 16
                    if n: out.write(f'  {a+k-n:05X}  .fill {n} x FF\n'); continue
                    out.write(f'  {a+k:05X}  .data {r.hex(" "):<48} {"".join(chr(c) if 32<=c<127 else "." for c in r)}\n'); k += 16
            a = e
    out.close()


def cand(d, a, i):
    r = set()
    for o in i.operands:
        if o.type == X86_OP_MEM: r.add(o.mem.disp & 0xffff)
        elif o.type == X86_OP_IMM: r.add(o.imm & 0xffff)
    return [x for x in sorted(r) if x in d.dref]


def build(a):
    if len(a.files) == 3:
        e, o = (open(f, 'rb').read() for f in a.files[:2]); img = bytearray(len(e) * 2); img[::2] = e; img[1::2] = o; img = bytes(img)
    else: img = open(a.files[0], 'rb').read()
    if a.bin: open(a.bin, 'wb').write(img)
    base = int(a.base, 16) if a.base else 0x100000 - len(img)
    d = Dis(img, base, int(a.ds, 16) if a.ds else None, open(a.ram, 'rb').read() if a.ram else None)
    d.names = load_names(a.names)
    d.follow(0xFFFF0, 0xFFFF)
    if d.ram and d.ds is not None:           # far pointers to routines in the initialised data
        for p in range(d.ds << 4, min(len(d.ram), (d.ds << 4) + 0x10000) - 3, 1):
            o, s = int.from_bytes(d.ram[p:p+2], 'little'), int.from_bytes(d.ram[p+2:p+4], 'little'); t = (s << 4) + o
            if d.inside(t) and d.b(t, 3) == b'\x55\x8b\xec':
                d.ptr[p - (d.ds << 4)] = t; d.follow(t, s, True)
    if not a.no_scan:
        while d.scan(): pass
    return d


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('files', nargs='+'); p.add_argument('--base'); p.add_argument('--ds'); p.add_argument('--ram')
    p.add_argument('--names'); p.add_argument('--bin'); p.add_argument('--ports', action='store_true'); p.add_argument('--no-scan', action='store_true')
    a = p.parse_args()
    if len(a.files) not in (2, 3): p.error('give two EPROM files or one joined file, then the output file')
    d = build(a); emit(d, a.files[-1], d.names)
    n = sum(i.size for i, _ in d.ins.values())
    print(f'{len(d.ins)} instructions, {n} bytes, {len(d.funcs)} routines, {len(d.tables)} jump tables, {len(d.odd)} places to check')
    for x, why in d.odd: print(f'  {x:05X}: {why}')
    if a.ports:
        for q in sorted(d.ports, key=lambda x: -1 if x is None else x):
            print(('  ?  ' if q is None else f'{q:04X} ') + d.names[2].get(q, ''), ' '.join(f'{f:05X}{k}' + (f'={v&255:02X}' if v is not None else '') for f, k, v in sorted(d.ports[q], key=lambda z: z[:2])))


if __name__ == '__main__': main()
