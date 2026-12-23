#!/usr/bin/env python3
"""A microscope made of software, for JEOL's PC software. It behaves like FIS V3.14 (Filipe's NP board) with simple models of the other boards.
JEOL's PC software talks to it through wnaspi32.dll from this folder. Nothing real is connected. See README.md.

virtual_sem.py [--firmware] [--log FILE] [--no EOS,LV,...] [--highvac] [--vacuum STATE] [--id N] [--lvsettle SECONDS]
Commands on standard input while it runs:  send BOARD HEX   (a message from a board, for example: send EVAC 6404)
                                           regs [HEX ...]   quit
--firmware runs the real FIS program in an emulator instead of the model. It needs a fast computer: the start must end within 120 s.
The board models only return what the bus description says a healthy board returns. They do not model physics.
"""
import sys, os, time, socket, select, argparse
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__)); OUT = os.environ.get('OUTPUT_DIR') or os.path.join(HERE, '..', '..', '..')

p = argparse.ArgumentParser(); p.add_argument('--firmware', action='store_true'); p.add_argument('--log'); p.add_argument('--no', default=''); p.add_argument('--highvac', action='store_true')
p.add_argument('--vacuum', type=int, default=4); p.add_argument('--id', type=int, default=3); p.add_argument('--port', type=int, default=5600); p.add_argument('--lvsettle', type=float, default=2)
A = p.parse_args(); LOG = open(A.log, 'w') if A.log else None
ADDR = {'AUTO': 0x21, 'EOS': 0x22, 'PANEL': 0x23, 'HT': 0x24, 'EVAC': 0x25, 'LV': 0x31}
ADDR = {k: v for k, v in ADDR.items() if k not in A.no.upper().split(',')}
VER = {0x21: (2, 5, 2, 8, 5), 0x22: (1, 0x34, 1, 0x10, 0x26), 0x23: (1, 2, 0, 0, 0), 0x24: (1, 0x21, 1, 2, 0x20), 0x25: (2, 7, 1, 4, 0x10), 0x31: (1, 7, 1, 2, 9)}

# What FIS V3.14 stores for each message, found by sending all of them to the real program in the emulator
ORDER = bytes.fromhex('''00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0F 10 11 12 13 14 15 20 21 22 23 24 30 32 33 34 35 36 37 38 40 41 50 51 52 53 60 61 62 63 64
 65 70 71 80 81 82 83 84 85 86 87 90 91 92 A0 A2 A3 A4 A6 A7 A8 AA AB B0 B1 B2 B3 B4 B5 B6 B7 B8 93 B9 BA C0 C1 D0 94 D1 BB BC F0 F1 C2 C3 C4 C5 C6 F3 F2 F4
 D3 D4 D5 D6 D7 D8 D2 D9 DC DD DA DB BD 95 16 19 E9 EA EB EC ED EE EF AC AE AF F6 F7 F8 F9 FA FB FC C7 C8 C9 CA CB CC 48 49 4A 4B 25 1A 5E E5 E6 E7 8C 96 97 98
 0E 1B BE''')
ONOFF = {0x40: 0x10, 0x41: 0x93, 0x44: 0, 0x47: 0x24, 0x48: 0x34, 0x49: 0x37, 0x4A: 0x36, 0x4D: 0x71, 0x50: 0x83, 0x52: 0x90, 0x53: 0x92, 0x54: 0x91, 0x59: 0xD2,
         0x5C: 0x85, 0x5E: 0x94, 0x5F: 0x95, 0x70: 0xC0, 0x79: 0xBE, 0x73: 0xF2, 0x75: 0xC3, 0x69: 0x1B}
SPECIAL = {0x4194: (0x93, 1), 0x4192: (0x93, 0), 0x41A4: (0x97, 1), 0x41A2: (0x97, 0), 0x41B4: (0x98, 1), 0x41B2: (0x98, 0), 0x4324: (0x0E, 1), 0x4322: (0x0E, 0),
           0x4814: (0x34, 1), 0x4812: (0x34, 0), 0x77D4: (0x25, 1), 0x77D2: (0x25, 0), 0x7702: (0x19, 0), 0x7704: (0x19, 1), 0x73FF: (0xF3, 1), 0x74FF: (0xF0, 1),
           0x72FF: (0xD3, 1), 0x75FF: (0xC2, 1)}
BYTE = {0x80: 0x11, 0x81: 0x12, 0x82: 0x13, 0x83: 0x14, 0x84: 0x20, 0x85: 0x22, 0x86: 0x21, 0x87: 0x23, 0x8C: 0x35, 0x8D: 0x50, 0x91: 0x62, 0x92: 0x63, 0x94: 0x52,
        0x61: 0x16, 0x62: 0x15, 0x63: 1, 0x64: 2, 0x65: 3, 0x67: 0x0F, 0x3F: 0xBD}
WORD = {0x88: 0x30, 0x8A: 0x40, 0x8B: 0x41, 0x8E: 0x60, 0x8F: 0x61, 0x90: 0x70, 0x95: 0x80, 0x96: 0x81, 0x97: 0x84, 0x98: 0x86}
LVREG = {7: 7, 8: 6, 9: 8, 0x0A: 0x0C, 0x0B: 0x48, 0x85: 0x0B, 0x86: 9, 0xCF: 0x4B}; LVON = {0: 4, 1: 0x0A, 2: 5, 0x42: 0x49, 0x43: 0x4A}


def stores(d):
    """(register, value) for a bus message, or None"""
    c, v = d[0], d[1] if len(d) > 1 else 0; w = int.from_bytes(d[2:4], 'big'); k = c << 8 | v
    if k in SPECIAL: return SPECIAL[k]
    if c in ONOFF and v in (2, 4): return ONOFF[c], int(v == 4)
    if 0x42 <= c <= 0x46 and v in (0xF2, 0xF4): return 0xF4 + (c - 0x40), int(v == 0xF4)
    if c in (0x4B, 0x4F, 0x51, 0x6A) and v & 0x80: return {0x4B: 0x51, 0x4F: 0x82, 0x51: 0x87, 0x6A: 0x96}[c], v & 0x7F
    if c in BYTE: return BYTE[c], v
    if c in WORD: return WORD[c], w
    if c == 0x89: return 0x33 if v else 0x32, w
    if c == 0x1F and v == 0: return 0x38, w
    if c == 0x68: return 0x5E, int.from_bytes(d[1:3], 'big')
    if c == 0x71 and v in LVON and w in (2, 4): return LVON[v], int(w == 4)
    if c == 0x71 and v == 0xCF: return 0x4B, 1
    if c == 0x71 and v in LVREG: return LVREG[v], w
    if c == 0x1E and v in (0x80, 0x81, 0x82, 0x83, 0x84): return 0xB0 + v - 0x80, w
    if c == 0x1E and v in (0x85, 0x86): return 0xB5 + 2 * (v - 0x85), d[2]
    if c == 0x78 and v & 0x80: return 0xFC, v & 15

CE = {0: 0xF0, 1: 0xF1, 2: 0xC2, 3: 0xC3, 4: 0xC4, 5: 0xC5, 8: 0xF3, 9: 0xF2, 0x0A: 0xF4, 0x0B: 0xD3, 0x0C: 0xBE}
SINGLE = {0xC4: lambda r: r < 4 or r == 0x0E, 0xC5: lambda r: 4 <= r < 0x0C or r == 0x4B, 0xC6: lambda r: 0x10 <= r < 0x20, 0xC8: lambda r: 0x20 <= r < 0x8D,
          0xCA: lambda r: 0x90 <= r < 0x95, 0xCE: None}


class Node:
    def __init__(s, sem, addr): s.sem, s.addr, s.got = sem, addr, []
    def send(s, d): s.sem.bus(bytes(d), s); return 0
    def step(s): pass


class Model:
    """FIS as a table of values. wait: messages the PC waits for, see FIS V3.14, command FA"""
    def __init__(s, addrs):
        s.now, s.nodes = 0, [Node(s, a) for a in addrs]; s.val, s.new = dict.fromkeys(ORDER, 0), set(); s.ver = {0: b'FIS     Ver3.14 01/11/28'}
        s.last = {}; s.lvtab = bytearray(100); s.sense, s.seen, s.mode, s.frame, s.image = None, [], 0, 0, bytearray(0x500000); s.draw(640, 480)
    def boot(s): return s
    def draw(s, w, h):
        """A test picture: a grey ramp with bright round particles of known size (10, 20, 30 and 40 pixels wide at 640 x 480)"""
        k = w // 640; s.size = w, h
        for y in range(h): s.image[y * w:y * w + w] = bytes(40 + 60 * x // w for x in range(w))
        for i in range(12):
            r = k * 5 * (i % 4 + 1); cx, cy = k * (80 + 160 * (i % 4)), k * (80 + 160 * (i // 4))
            for y in range(-r, r + 1):
                q = int((r * r - y * y) ** .5); a = (cy + y) * w + cx - q; s.image[a:a + 2 * q + 1] = bytes([200]) * (2 * q + 1)
    def put(s, r, v):
        if s.val.get(r) != v: s.val[r] = v
        s.new.add(r)
    def bus(s, d, frm=None):
        s.seen.append(d)
        if d[:2] == b'\x71\xC1' and len(d) >= 5 and d[2] < 50: s.lvtab[2 * d[2]:2 * d[2] + 2] = d[3:5]
        if d[0] == 0xEF:
            i = {0x21: 1, 0x22: 2, 0x23: 3, 0x24: 4, 0x25: 5, 0x30: 6, 0x31: 7}[d[1]]; n = [None, 'AUTO', 'EOS', 'PANEL', 'HT', 'EVAC', 'PRD', 'LV'][i]
            s.ver[i] = ('%-8sVer%X.%02X %02X/%02X/%02X' % ((n,) + tuple(d[2:7]))).encode()
        r = stores(d)
        if r: s.put(*r)
        for n in s.nodes:
            if n is not frm: n.got.append(d)
    def run(s, us):
        end = s.now + us
        while s.now < end:
            s.now += 5000
            for n in s.nodes: n.step()
            s.frame += 5000
            if s.frame > {0: 33e3, 1: 5e5}.get(s.mode, 2e6): s.frame = 0; s.put(0xD0, 1)
    def regs(s, all=False): return dict(s.val)
    def scsi(s, cdb, data=b''):
        c, k = cdb[0], cdb[1]
        if c == 3: x, s.sense = s.sense or bytes(18), None; return 0, x, 0
        if c == 2 and s.sense is None and not s.ver.get('told'): s.ver['told'] = 1; s.sense = bytes.fromhex('70000600000000 0a00000000 290000000000'); return 2, b'', 0
        if c == 0xD0:
            o = b''.join(bytes((r in s.new, r)) + (s.val[r] & 0xFFFF).to_bytes(2, 'little') for r in ORDER); s.new.clear(); return 0, o, 0
        if c == 0x12: return 0, IDENT, 0
        if c == 0xCC and k == 0x80: return 0, bytes.fromhex('02600098'), 0
        if c == 0xCC and k == 0x81: return 0, bytes.fromhex('000015e0'), 0
        if c == 0xC5 and k == 0x10: return 0, bytes(s.lvtab), 0         # the needle valve table, after 7141
        if c == 0xC5 and k == 0x11: k = 0x4B
        if c in SINGLE:                                          # one register, value with the high byte first. An unknown number repeats the last one
            r = CE.get(k) if c == 0xCE else k if k in s.val and SINGLE[c](k) else None
            if r is not None: s.last[c] = r
            r = s.last.get(c)
            return 0, bytes(4) if r is None else bytes((r in s.new, r)) + (s.val[r] & 0xFFFF).to_bytes(2, 'big'), 0
        if c == 0xC7: return 0, bytes(18), 0
        if c == 0xDE: return 0, s.ver.get(k, b'').ljust(24, b'\0'), 0
        if c == 0xDC: return 0, bytes(2), 0
        if c == 0xC2 and k == 0:
            s.mode = cdb[4]
            if s.mode < 6: s.draw(*{3: (1280, 960), 4: (1280, 960), 5: (2560, 1920)}.get(s.mode, (640, 480)))
        if c == 0xE8:
            a = cdb[3] << 16; n = (cdb[7] << 8 | cdb[8]) or 65536; return 0, bytes(s.image[a:a + n]), 0
        if c == 0xEA: a = cdb[3] << 16; s.image[a:a + len(data)] = data
        if c == 0xFA:
            d = bytes(data[4:]); f = d[0]; s.seen = []; s.bus(d)
            if data[1]:                                          # flag 1: wait for the report, up to 1 s
                e = f + 0x80 if f < 0x1E else f + 0x60 if 0x20 <= f < 0x40 else f
                for _ in range(200):
                    s.run(5000)
                    if any(x[0] == e for x in s.seen[1:]): return 0, b'', 0
                s.sense = bytes.fromhex('700009000000000a00000000820000000000'); return 2, b'', 0
        return 0, b'', 0


def log(*a):
    if LOG: print('%9.3f' % (m.now / 1e6), *a, file=LOG, flush=True)


class Board:
    """val = last value of each message with a value, so that steps can be added"""
    def __init__(s, node, name): s.n, s.name, s.val, s.later = node, name, {}, []; s.table = {}
    def say(s, hexa, after=0.0): s.later.append((m.now + after * 1e6, bytes.fromhex(hexa)))
    def tick(s):
        for t, d in [x for x in s.later if x[0] <= m.now]:
            if s.n.send(d): log(s.name, 'could not send', d.hex())
            else: log(s.name, '->', d.hex())
            s.later.remove((t, d)); break
        while s.n.got:
            d = bytes(s.n.got.pop(0))
            if d[:1] == b'\0' and d[1:] in SENT: d = d[1:]              # FIS sometimes puts a 00 in front
            s.got(d)
    def got(s, d):
        c = d[0]
        if c == 0x6F:
            if d[1] == s.n.addr or (s.name == 'AUTO' and d[1] == 0): s.say(bytes((0xEF, s.n.addr) + VER[s.n.addr]).hex())
            return
        r = getattr(s, s.name.lower())(d)
        for x in ([r] if isinstance(r, str) else r or []): s.say(*(x if isinstance(x, tuple) else (x,)))
    def panel(s, d): return None
    def onoff(s, d): return '%02X%02X' % (d[0], 4 if d[1] else 2)

    def eos(s, d):
        c, v = d[0], d[1] if len(d) > 1 else 0; h = d.hex().upper()
        if c == 0: return ['4704', ('6000', .5), ('4804', .6), ('4802', 1.5), ('4702', 1.6)]
        if 4 <= c <= 0x18:
            if c == 9: s.val[h[:4]] = int.from_bytes(d[2:4], 'big'); return '89' + h[2:]
            s.val[c] = int.from_bytes(d[1:], 'big'); return '%02X' % (c + 0x80) + h[2:]
        if 0x24 <= c <= 0x38:
            k = c - 0x20; wide = k in (8, 9, 10, 11, 14, 15) or k >= 0x15; k = k if k < 0x10 else k
            step = d[-1] - 256 if d[-1] > 127 else d[-1]
            if k == 9: q = '09%02X' % (v if len(d) > 2 else 1); s.val[q] = max(0, min(4095, s.val.get(q, 2048) + step)); return '89%s%04X' % (q[2:], s.val[q])
            s.val[k] = max(0, min(4095 if wide else 255, s.val.get(k, 128) + step)); return ('%02X%04X' if wide else '%02X%02X') % (k + 0x80, s.val[k])
        if c == 0x1E and v < 0x10 and v not in (5, 6, 7, 12, 13, 14, 15): return '1E%02X' % (v + 0x80) + h[4:]
        if c == 0x1F and v in (3, 4, 5, 6, 7, 8): return h
        if c == 0x1F and v == 9: return ['1F0901', '1F00%04X' % (int(h[4:8], 16) * 10)]
        if h == '4801': return ['4804', ('4802', 1), ('4702', 1.1)]
        if h == '4811': return ['4814', ('4812', 1)]
        if c in (0x47, 0x49, 0x4A, 0x4D, 0x50, 0x5C, 0x79, 0x57): return s.onoff(d)
        if c in (0x4B, 0x51): return '%02X%02X' % (c, 0x80 | v)
        if c == 0x4F: return '4F%02X' % (0x80 | v)
        if c == 0x4C: return ['8E000800', '8F000800', '4CFF']
        if c == 0x3D: return ['8E000800', '8F000800', '3DFF']
        if c == 0x3E: return '3E%02X' % (0x80 | v)
        if h[:2] == '77' and v in (0xD0, 0xD1): return '77%02X' % (0xD4 if v & 1 else 0xD2)
        if c == 0x1C: return h

    def ht(s, d):
        c, v, h = d[0], d[1] if len(d) > 1 else 0, d.hex().upper()
        if c == 0: s.val[0] = v
        elif c == 0x60: return '80%02X' % s.val.get(0, 0)
        elif c in (1, 2, 3): s.val[c] = v; return ['%02X%02X' % (c + 0x80, v)] + s.cur()
        elif c in (0x21, 0x22, 0x23):
            step = (v - 256 if v > 127 else v) if c == 0x21 else 1 if v else -1
            s.val[c - 0x20] = max(0, min(255, s.val.get(c - 0x20, 0) + step)); return ['%02X%02X' % (c + 0x60, s.val[c - 0x20])] + s.cur()
        elif c == 0x40 and v < 2: s.val['on'] = v; return ['4004' if v else '4002'] + s.cur()
        elif c == 0x61 and v >= 0x80: return ('4101' if v == 0x80 else '41%02X' % (v + 1)) if s.val.get('on') else '61FF'
        elif c == 0x69: return s.onoff(d)
        elif c == 0x1F and v in (1, 10): return h
        elif c == 0x1F and v == 0x82: return ['8200', '8300']
    def cur(s):
        i = min(255, int(s.val.get(1, 0) * .55)) if s.val.get('on') else 0           # a made-up load current, 100 uA at full heating
        return ['62%02X' % i, '61%02X' % (1 if i else 0)]

    def auto(s, d):
        c, v, h = d[0], d[1] if len(d) > 1 else 0, d.hex().upper()
        if c in (0x52, 0x53, 0x54) and v == 1: return ['%02X04' % c, ('%02X02' % c, 3)]
        if c == 0x5E and v: return ['5E04', ('5E02', 3)]
        if c == 0x41 and v in (1, 0xA1, 0xB1, 0x91): b = v & 0xF0; return ['41%02X' % (b | 4), ('41%02X' % (b | 2), 6)]
        if c == 0x5B: return '5B02'
        if c == 0x1E and v in (5, 6, 7, 12, 13, 14, 15): return '1E%02X' % (v + 0x80) + h[4:]
        if c == 0x1E and 0x10 <= v < 0x20: return h
        if c == 0x6A: return '6A%02X' % (0x80 | v)
        if c in (0x1B, 0x55): return '%02X' % (c + 0x80 if c == 0x1B else c) + h[2:]
        if c in (0x62,): return None

    def evac(s, d):
        h = d.hex().upper()
        if h == '4201': return ['4204', '6302', ('6303', 4), ('6304', 10)]
        if h == '4301': return ['4304', '6305']
        if h == '63FF': return ['4404' if s.val.get('lv') else '4402', s.val.get('st', '6304')]
        if h == '64FF': return '6400'
        if h == '65FF': return '65%02X' % (0 if A.highvac else 0x01)
        if h in ('4400', '4401'): s.val['lv'] = h == '4401'; return ['4404' if s.val['lv'] else '4402', '6303', ('6304', 3)]
        if h in ('4320', '4321'): return s.onoff(d).replace('4302', '4322').replace('4304', '4324')
        if h == '773F': return '7731'
    def lv(s, d):
        h = d.hex().upper()
        if d[0] != 0x71: return None
        k = d[1]; w = int.from_bytes(d[2:4], 'big')
        if k == 1 and w == 1:                                     # start: like the real board, tell the direction, settle later
            p = s.val.get('p', 1); up = p > s.val.get('now', 1); s.val['now'] = p
            return ['71080001' if up else '7108FFFF', '71010004', ('7107%04X' % p, A.lvsettle), ('71080000', A.lvsettle + .1)]
        if k == 0 and w == 0:                                     # manual ends the search
            s.later = [x for x in s.later if x[1][:2] not in (b'\x71\x07', b'\x71\x08')]; return ['71080000', '71000002']
        if k in (0, 1, 2, 0x42, 0x43): return '71%02X00%02X' % (k, 4 if w else 2)
        if k == 3: return ['71830000', '71090000']
        if k == 5: s.val['p'] = w; return '7185%04X' % w
        if k == 6: s.val['n'] = w; return '7186%04X' % w
        if k == 0x16: s.val['n'] = max(0, min(255, s.val.get('n', 50) + (1 if w == 1 else -1 if w == 255 else 0))); return '7186%04X' % s.val['n']
        if k == 0x40 and len(d) >= 5: s.table[d[2]] = d[3:]
        if k == 0x41: return ['71C1%02X' % i + t.hex() for i, t in sorted(s.table.items())] + ['71CF0000']


if A.firmware:
    sys.path.insert(0, os.path.join(OUT, 'Boards', 'NP-image-memory', 'FIS-V3.14', 'tools')); import fisemu314
    m = fisemu314.Machine(list(ADDR.values()))
else: m = Model(list(ADDR.values()))
IDENT = b'\x03\0\0\0\x1f\0\0\0JEOL    PCSEM           0.00'
names = {v: k for k, v in ADDR.items()}
B = {names[n.addr]: Board(n, names[n.addr]) for n in m.nodes}
for b in B.values():
    def attach(b, step):
        def f(): step(); b.tick()
        b.n.step = f
    attach(b, b.n.step)
if 'EVAC' in B: B['EVAC'].val['st'] = '63%02X' % A.vacuum
m.boot(); m.run(3_000_000)
if 'EVAC' in B: [B['EVAC'].say(x) for x in ('4402', B['EVAC'].val['st'], '6400')]
m.run(1_000_000)
SENT = []


def scsi(tgt, cdb, data, n):
    if tgt != A.id: return 0xFF, b'', b''
    c = cdb[0]
    if c == 0xFA: SENT.append(bytes(data[4:])); del SENT[:-60]
    st, rd, _ = m.scsi(list(cdb), data) if data else m.scsi(list(cdb))
    st = 8 if st is None else st; x = b''
    if st == 2: x = m.scsi([3, 0, 0, 0, 18, 0])[1]
    if c not in (0xD0,) or st: log('PC', cdb.hex(' '), '|', data[:40].hex(' '), '| status', st, x.hex() if x else '', rd[:24].hex() if c != 0xD0 else '')
    return st, x, rd


def serve():
    L = socket.socket(); L.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1); L.bind(('127.0.0.1', A.port)); L.listen(16)
    print('ready', flush=True); conns = []; t0, w0 = m.now, time.time(); stdin = [sys.stdin]
    def need(c, k):
        b = b''
        while len(b) < k:
            q = c.recv(k - len(b))
            if not q: raise ConnectionError
            b += q
        return b
    while True:
        r, _, _ = select.select([L] + conns + stdin, [], [], .004)
        for c in r:
            if c is L: q = L.accept()[0]; q.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1); conns.append(q); continue
            if c is sys.stdin:
                w = sys.stdin.readline().split()
                if not w: stdin = []; continue
                if w[0] == 'quit': return
                if w[0] == 'send': B[w[1].upper()].say(w[2])
                if w[0] == 'regs': g = m.regs(True); print(' '.join('%02X=%X' % (k, v) for k, v in g.items() if v or w[1:]), flush=True)
                continue
            try:
                h = need(c, 8); n = int.from_bytes(h[4:], 'little'); cdb = need(c, h[2]); data = need(c, n) if h[3] == 2 else b''
                st, x, rd = scsi(h[1], cdb, data, n); c.sendall(bytes([st, len(x)]) + len(rd).to_bytes(4, 'little') + x + rd)
            except (ConnectionError, OSError): conns.remove(c); c.close()
        behind = (time.time() - w0) * 1e6 - (m.now - t0)
        if behind > 0: m.run(int(min(behind, 20_000)))
        if behind > 2e6: w0, t0 = time.time(), m.now                    # too slow: do not try to catch up


serve()
