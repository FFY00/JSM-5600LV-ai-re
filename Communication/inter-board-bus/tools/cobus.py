"""Several boards of the microscope on one simulated RS485 wire, each running its own real firmware.

FIS (V1.32 or V3.14) and AUTO (NEC V50) run in Unicorn, the H8/338 boards in Tools/h8338.h. The wire has a level that is
worked out four times per bit from what every driver does. Every board has its own serial port, bit by bit.
What is real:  the firmware, and the wiring of each driver chip (sheets 15, 19, 21, 44, 59, 62).
What is not:   V50 speed (one instruction = 1 us), the rest of each board (see each board's own tools),
               two drivers fighting (the 0 wins here), cable effects. NM has no schematic of the version
               described, so its driver switching is taken from CD, which has the same bus driver program.
Needs: python3 with unicorn, gcc.
"""
import ctypes as C, importlib.util, os, subprocess, sys, tempfile
from unicorn.x86_const import *

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, '..', '..', '..')
B = os.path.join(OUT, 'Boards')
FW = os.path.join(OUT, 'Firmware')
Q = 1 / 38400                                  # one slice, a quarter of a bit
TMP = tempfile.mkdtemp(prefix='cobus_')


def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m


fis = load('fisemu', os.path.join(B, 'NM-image-processor/FIS-V1.32/tools/fisemu.py'))
auto = load('auto_board', os.path.join(B, 'CD-electron-optics/V50-AUTO-V1.24/tools/board.py'))

def auto205():
    a, b = (open(os.path.join(FW, 'FFY00/CD/V50-AUTO-CD-%s-V2.05-TR0105-002.bin' % u), 'rb').read() for u in ('U22', 'U23'))
    r = bytearray(len(a) * 2); r[0::2] = a; r[1::2] = b
    return bytes(r)


S1_PORT = 0x302
def fis314():
    """Filipe's FIS V3.14: 128 KB at E0000, program from F0000. U20 holds the even bytes."""
    a, b = (open(os.path.join(FW, 'FFY00/NP/V50-FIS-NP-%s-V3.14-TR0101-001.bin' % u), 'rb').read() for u in ('U20', 'U21'))
    r = bytearray(len(a) * 2); r[0::2] = a; r[1::2] = b
    return bytes(r)


P2 = '-DPORT=0xFFB3 -DDE=0x40 -DNRE=0x80'
H8 = {   # name: (address, board file, options, ROM: folder, part of the file name)
    'EOS123': (0x22, 'CD-electron-optics/EOS-V1.23/tools/eos_board.c', P2, 'terminus/CD', 'EOS'),
    'EOS134': (0x22, 'CD-electron-optics/EOS-V1.34/tools/eos_board.c', P2, 'FFY00/CD', 'EOS'),
    'HT118': (0x24, 'BJ-high-voltage/HT-V1.18/tools/ht_board.c', P2 + ' -DHAS_ECHO', 'terminus/BJ', 'HT'),
    'HT121': (0x24, 'BJ-high-voltage/HT-V1.18/tools/ht_board.c', P2 + ' -DHAS_ECHO', 'FFY00/BJ', 'HT'),
    'EVAC201': (0x25, 'FH-vacuum/EVAC-V2.01/tools/evac_board.c', P2, 'terminus/FH', 'EVAC'),
    'LV104': (0x31, 'FP-low-vacuum/LV-V1.04/tools/lv_board.c', '-DPORT=0xFFC1 -DDE=0x20 -DNRE=0x10', 'terminus/FP', 'LV'),
    'LV107': (0x31, 'FP-low-vacuum/LV-V1.07/tools/lv_board.c', '-DPORT=0xFFC1 -DDE=0x20 -DNRE=0x10', 'FFY00/FP', 'LV'),
    'ACU108': (0x32, 'AT-accessories/ACU-V1.08/tools/acu_board.c', '-DPORT=0xFFBB -DDE=0x01 -DNRE=0x02', 'terminus/AT', 'ACU'),
}


def h8rom(name):
    d, part = os.path.join(FW, H8[name][3]), H8[name][4]
    f = [n for n in sorted(os.listdir(d)) if part in n and n.lower().endswith('.bin')]
    assert len(f) == 1, (d, f)
    return open(os.path.join(d, f[0]), 'rb').read()


class H8Node:
    count = 0
    def __init__(s, name):
        s.name, s.addr = name, H8[name][0]
        H8Node.count += 1
        so = os.path.join(TMP, '%s-%d.so' % (name, H8Node.count))
        src = os.path.join(B, H8[name][1])
        subprocess.run(['gcc', '-w', '-O2', '-shared', '-fPIC', '-DBOARD="%s"' % src, *H8[name][2].split(),
                        '-I', os.path.dirname(src), '-o', so, os.path.join(HERE, 'node.c'), '-lm'], check=True)
        s.L = C.CDLL(so); s.L.emu_now.restype = C.c_double; s.L.emu_run.argtypes = [C.c_double]
        s.rom = h8rom(name); s.on = True; s.reset()
    def reset(s):
        s.L.node_reset(s.rom, len(s.rom)); s.drive = 2
        if s.name.startswith('LV'): pass
    def tick(s, line): s.drive = s.L.node_slice(256, line) if s.on else 2
    def peek(s, a): return s.L.emu_peek(a)
    def poke(s, a, v): s.L.emu_poke(a, v)


class BitUart:
    """Serial unit of the V50 at bit level, with the driver chip's enable logic of sheet 21:
    port D0 is copied to DE by U5 when TXD falls, D1 switches the receiver off at once."""
    def __init__(s):
        s.name = ''; s.mask, s.cmd = 3, 0
        s.rx = s.hold = s.shift = None; s.want = s.de = s.nre = 0; s.txd = 1
        s.n = 0; s.rn = None; s.rv = 0; s.err = 0; s.wait = False
    def write(s, v):
        if s.shift is None: s.shift, s.n = v, 0
        else: s.hold = v
    def drive(s, v): s.want, s.nre = v & 1, v >> 1 & 1
    tx_int = property(lambda s: s.hold is None and not s.mask & 2 and s.cmd & 1)
    rx_int = property(lambda s: s.rx is not None)
    def tick(s, line):
        t = 1
        if s.shift is not None:
            b = s.n >> 2
            t = 0 if b == 0 else s.shift >> (b - 1) & 1 if b < 9 else 1
            s.n += 1
            if s.n == 40: s.shift, s.hold, s.n = s.hold, None, 0
        if s.txd and not t: s.de = s.want
        s.txd = t
        if s.nre: line = 1
        if not s.cmd & 4: s.rn = None; return
        if s.wait:
            if line: s.wait = False
            return
        if s.rn is None:
            if not line: s.rn, s.rv = 0, 0
            return
        s.rn += 1
        if s.rn & 3 != 2: return
        b = s.rn >> 2
        if b == 0:
            if line: s.rn = None
        elif b < 9: s.rv |= line << (b - 1)
        else:
            s.rn = None
            if s.rx is not None: s.err |= 0x10
            if not line: s.err |= 0x20; s.wait = True
            s.rx = s.rv
    @property
    def level(s): return s.txd if s.de else 2


class V50:
    """FIS (V1.32 or V3.14) with the full machine of fisemu.py, or AUTO with its ports."""
    def __init__(s, name):
        s.name, s.addr, s.on = name, 0x20 if name.startswith('FIS') else 0x21, True
        s.reset()
    def reset(s):
        keep = fis.rom
        fis.rom = {'FIS132': keep, 'FIS314': fis314, 'AUTO205': auto205}.get(s.name, auto.image)
        try: s.m = fis.Machine() if s.name.startswith('FIS') else AutoCore()
        finally: fis.rom = keep
        if s.name == 'FIS314': s.m.ports[S1_PORT] = 2          # switch S1 as on Filipe's board: model 5600
        s.u = s.m.uart = BitUart(); s.now = 0.0; s.next = 5000; s.debt = 0
        inp, u = s.m.inp, s.u
        s.m.inp = lambda p, n: u.err if p == 0xF812 else inp(p, n)      # error flags, cleared by command bit 4
        s.drive = 2
    def tick(s, line):
        if not s.on: s.drive = 2; return
        if s.u.cmd & 0x10: s.u.err = 0; s.u.cmd &= ~0x10
        s.u.tick(line); s.drive = s.u.level
        m = s.m; mu = m.mu
        s.now += Q * 1e6
        if s.now >= s.next: s.next += m.tick; m.pend.add(0)
        n = int(s.now - s.debt)
        if n < 26: return
        s.debt += n
        if (s.u.rx_int or s.u.tx_int or m.pend or m.ints) and mu.reg_read(UC_X86_REG_EFLAGS) & 0x200:
            for bit, on in ((0, 0 in m.pend), (1, s.u.tx_int), (5, m.ints & 0x81 or 5 in m.pend), (6, s.u.rx_int), (7, 7 in m.pend)):
                if on and not m.imr >> bit & 1:
                    m.pend.discard(bit); m.interrupt(0xF8 + bit); break
        mu.emu_start(m.pc(), 0, count=n)


class AutoCore(fis.Core):
    interrupt = fis.Machine.interrupt
    def __init__(s):
        super().__init__(fis.Bus(), 'AUTO')
        s.ints, s.pend, s.tick, s.p = 0, set(), 10173, {}
        s.jump(0xFFFF, 0)
    def out2(s, p, n, v):
        if p == 0x06: s.uart.drive(v)
        elif p == 0x0C: s.pend.add(5)
        s.p[p] = v
    def in2(s, p, n): return 0


class Tap:
    """A listening adapter: an ordinary serial receiver on the wire."""
    def __init__(s): s.n = None; s.v = 0; s.out = []; s.wait = False
    def tick(s, t, line, who):
        if s.wait:
            if line: s.wait = False
            return
        if s.n is None:
            if not line: s.n, s.v, s.t0, s.who = 0, 0, t, who
            return
        s.n += 1
        if s.n & 3 != 2: return
        b = s.n >> 2
        if b == 0:
            if line: s.out.append((s.t0, None, s.who)); s.n = None          # glitch, shorter than half a bit
        elif b < 9: s.v |= line << (b - 1)
        else: s.out.append((s.t0, s.v if line else -s.v - 1, s.who)); s.n = None; s.wait = not line


class Wire:
    def __init__(s, *names):
        s.nodes = {n: V50(n) if n in ('FIS132', 'FIS314', 'AUTO124', 'AUTO205') else H8Node(n) for n in names}
        s.k = 0; s.line = 1; s.tap = Tap(); s.fights = []; s.hurt = None; s.hits = 0; s.down = {}; s.cut = set()
        s.overlap = []
    now = property(lambda s: s.k * Q)
    def __getitem__(s, n): return next(v for k, v in s.nodes.items() if k.startswith(n))
    def run(s, secs, until=None):
        end = s.k + round(secs / Q); nodes = list(s.nodes.values()); tap = s.tap
        while s.k < end:
            line, who = 1, []
            lv = 0
            for n in nodes:
                if n.name in s.cut:                       # its bus cable is out: the program runs on and hears only itself
                    n.tick(0 if n.drive == 0 else 1); continue
                n.tick(s.line)
                d = n.drive
                if d != 2:
                    who.append(n.name); lv |= 1 << d
            if lv & 1: line = 0
            if len(who) > 1 and (not s.overlap or s.now - s.overlap[-1][1] > .0005): s.overlap.append([s.now, s.now, tuple(who), lv == 3])
            elif len(who) > 1: s.overlap[-1][1] = s.now; s.overlap[-1][3] |= lv == 3
            if s.hurt: line = s.hurt(s, line, who)
            s.line = line; tap.tick(s.now, line, tuple(who)); s.k += 1
            if until and not s.k & 63 and until(): return True
        return False
    def bytes(s, t0=0): return [(t, b, w) for t, b, w in s.tap.out if t >= t0]
