"""Several boards of the microscope on one simulated RS485 wire, each running its own real firmware.

FIS (V1.32 or V3.14) and AUTO (NEC V50) run in Unicorn, the H8/338 boards in Tools/h8338.h. The wire has a level that is
worked out four times per bit from what every driver does. Every board has its own serial port, bit by bit.
What is real:  the firmware, and the wiring of each driver chip (sheets 15, 19, 21, 44, 59, 62).
What is not:   V50 speed (one instruction = 1 us, or V50_SPEED=2 for twice as fast), the rest of each board (see each board's own tools),
               two drivers fighting (the 0 wins here), cable effects. NM has no schematic of the version
               described, so its driver switching is taken from CD, which has the same bus driver program.
Needs: python3 with unicorn, gcc.
"""
import ctypes as C, importlib.util, os, subprocess, sys, tempfile
from unicorn.x86_const import *
from unicorn.unicorn_py3.unicorn import uclib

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
MAKE = {}                                      # other models of FIS and AUTO by name, see ../../virtual-microscope/tools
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
        s.rom = h8rom(name); s.on = True; s.c = None; s.reset()
    v50 = False
    def reset(s):
        s.L.node_reset(s.rom, len(s.rom))
        if s.c: s.c.drive = 2
    def peek(s, a): return s.L.emu_peek(a)
    def poke(s, a, v): s.L.emu_poke(a, v)


class CUart(C.Structure): _fields_ = [(n, C.c_int) for n in 'mask cmd rx hold shift want de nre txd n rn rv err wait'.split()]
class CNode(C.Structure): _fields_ = [('v50', C.c_int), ('on', C.c_int), ('cut', C.c_int), ('drive', C.c_int), ('slice', C.c_void_p), ('u', CUart), ('uc', C.c_void_p),
    ('now', C.c_double), ('next', C.c_double), ('debt', C.c_int64), ('flag', C.c_int), ('pad', C.c_int)]
class CByte(C.Structure): _fields_ = [('k', C.c_int64), ('v', C.c_int), ('who', C.c_int)]
class COver(C.Structure): _fields_ = [('a', C.c_int64), ('b', C.c_int64), ('who', C.c_int), ('fight', C.c_int)]
HURT = C.CFUNCTYPE(C.c_int, C.c_int, C.c_int); IRQ = C.CFUNCTYPE(C.c_int, C.c_int)
class CWire(C.Structure): _fields_ = [('k', C.c_int64), ('tk', C.c_int64)] + [(n, C.c_int) for n in 'line nn tn tv twho twait nb no'.split()] + [
    (n, C.c_void_p) for n in 'hurt irq start rd'.split()] + [(n, C.c_int) for n in 'rcs rip rfl bad ears heard'.split()] + [('n', CNode * 16), ('b', CByte * 512), ('o', COver * 64)]


def wirelib():
    if not wirelib.L:
        so = os.path.join(TMP, 'wire.so'); subprocess.run(['gcc', '-O2', '-shared', '-fPIC', '-DV50=%g' % float(os.environ.get('V50_SPEED', 1)), '-o', so, os.path.join(HERE, 'wire.c')], check=True)
        L = wirelib.L = C.CDLL(so); L.wire_run.argtypes = [C.c_void_p, C.c_int64, C.c_int]; assert L.wire_size() == C.sizeof(CWire)
    return wirelib.L
wirelib.L = None


class BitUart:
    """What the V50 program sees of its serial unit. The unit itself is in wire.c, `c` is its memory."""
    def __init__(s, c=None): s.name = ''; s.c = c if c is not None else CUart(); s.clear()
    def clear(s):
        for n, _ in CUart._fields_: setattr(s.c, n, 0)
        s.c.mask = 3; s.c.txd = 1; s.c.rx = s.c.hold = s.c.shift = s.c.rn = -1
    def write(s, v):
        if s.c.shift < 0: s.c.shift, s.c.n = v & 255, 0
        else: s.c.hold = v & 255
    def drive(s, v): s.c.want, s.c.nre = v & 1, v >> 1 & 1
    def getrx(s): v = s.c.rx; return None if v < 0 else v
    def setrx(s, v): s.c.rx = -1 if v is None else v
    rx = property(getrx, setrx)
    mask = property(lambda s: s.c.mask, lambda s, v: setattr(s.c, 'mask', v))
    cmd = property(lambda s: s.c.cmd, lambda s, v: setattr(s.c, 'cmd', v))
    err = property(lambda s: s.c.err)
    tx_int = property(lambda s: s.c.hold < 0 and not s.c.mask & 2 and s.c.cmd & 1)
    rx_int = property(lambda s: s.c.rx >= 0)


class V50:
    """FIS (V1.32 or V3.14) with the full machine of fisemu.py, or AUTO with its ports."""
    def __init__(s, name):
        s.name, s.addr, s.on = name, 0x20 if name.startswith('FIS') else 0x21, True; s.c = None
        s.reset()
    def reset(s):
        if s.name in MAKE: s.m = MAKE[s.name](); s.plug(); return
        keep = fis.rom
        fis.rom = {'FIS132': keep, 'FIS314': fis314, 'AUTO205': auto205}.get(s.name, auto.image)
        try: s.m = fis.Machine() if s.name.startswith('FIS') else AutoCore()
        finally: fis.rom = keep
        if s.name == 'FIS314': s.m.ports[S1_PORT] = 2          # switch S1 as on Filipe's board: model 5600
        s.plug()
    def plug(s):
        s.u = s.m.uart = BitUart(s.c.u if s.c else None); s.m.due = None
        inp, outp, u = s.m.inp, s.m.out, s.u
        s.m.inp = lambda p, n: u.err if p == 0xF812 else inp(p, n)      # error flags, cleared by command bit 4
        def out(p, n, v):
            outp(p, n, v)
            if s.c: s.c.flag = 1
        s.m.out = out
        if s.c: s.link(s.c)
    def link(s, c):
        s.c = c; s.u.c = c.u; c.uc = s.m.mu._uch; c.now, c.next, c.debt, c.flag, c.drive = 0, 5000, 0, 1, 2
    now = property(lambda s: s.c.now)              # us since its reset
    v50 = True
    def irq(s):
        """Called by wire.c when an interrupt may be due."""
        m = s.m; c = s.c
        if c.now >= c.next: c.next += m.tick; m.pend.add(0)
        if m.due is not None and c.now >= m.due * 1e6: m.due = None; m.pend.add(5)
        if m.mu.reg_read(UC_X86_REG_EFLAGS) & 0x200:
            for bit, on in ((0, 0 in m.pend), (1, s.u.tx_int), (5, m.ints & 0x81 or 5 in m.pend), (6, s.u.rx_int), (7, 7 in m.pend)):
                if on and not m.imr >> bit & 1:
                    m.pend.discard(bit); m.interrupt(0xF8 + bit); break
        c.flag = int(m.due is not None or any(not m.imr >> b & 1 for b in m.pend) or bool(m.ints & 0x81 and not m.imr & 32))      # a new mask sets it too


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
    """A listening adapter: an ordinary serial receiver on the wire. out = (time, byte, senders). Byte None = glitch shorter than
    half a bit, negative (-1 - byte) = wrong stop bit."""
    def __init__(s, c): s.c, s.out = c, []
    n = property(lambda s: None if s.c.tn < 0 else s.c.tn)        # position in the byte that is coming in, four per bit


class Wire:
    def __init__(s, *names):
        s.c = c = CWire(); s.L = wirelib(); s.names = names
        s.nodes = {n: V50(n) if n in ('FIS132', 'FIS314', 'AUTO124', 'AUTO205') else H8Node(n) for n in names}
        c.line, c.nn, c.tn = 1, len(names), -1
        for i, n in enumerate(s.nodes.values()):
            n.c = c.n[i]; n.c.drive = 2; n.c.v50 = n.v50
            if n.v50: C.memmove(C.addressof(n.c.u), C.addressof(n.u.c), C.sizeof(CUart)); n.link(n.c)
            else: n.c.slice = C.cast(n.L.node_slice, C.c_void_p).value
        s.tap = Tap(c); s.hurt = None; s.ears = (); s.cut = set(); s.overlap = []; s.who = {}
        s.cb = HURT(lambda line, who: (s.drain(), s.hurt(s, line, list(s.senders(who))))[1])
        s.v = list(s.nodes.values()); s.ib = IRQ(lambda i: s.v[i].irq() or 0); c.irq = C.cast(s.ib, C.c_void_p).value
        c.start, c.rd = (C.cast(getattr(uclib, f), C.c_void_p).value for f in ('uc_emu_start', 'uc_reg_read'))
        c.rcs, c.rip, c.rfl = UC_X86_REG_CS, UC_X86_REG_IP, UC_X86_REG_EFLAGS
    now = property(lambda s: s.c.k * Q)
    line = property(lambda s: s.c.line)
    def __getitem__(s, n): return next(v for k, v in s.nodes.items() if k.startswith(n))
    def senders(s, bits):
        if bits not in s.who: s.who[bits] = tuple(n for i, n in enumerate(s.names) if bits >> i & 1)
        return s.who[bits]
    def drain(s):
        c = s.c
        for i in range(c.nb): b = c.b[i]; s.tap.out.append((b.k * Q, None if b.v == 256 else b.v, s.senders(b.who)))
        c.nb = 0
        for i in range(c.no):
            o = c.o[i]
            if s.overlap and i == 0 and s.overlap[-1][0] == o.a * Q: s.overlap.pop()
            s.overlap.append([o.a * Q, o.b * Q, s.senders(o.who), bool(o.fight)])
        if c.no > 1: C.memmove(C.addressof(c.o), C.addressof(c.o[c.no - 1]), C.sizeof(COver)); c.no = 1      # it may still go on
    def run(s, secs, until=None):
        c = s.c; end = c.k + round(secs / Q); run, p, part = s.L.wire_run, C.addressof(c), 16 if until else 0
        for n in s.v:
            n.c.on = n.on; n.c.cut = n.name in s.cut
            if n.v50: n.c.flag = 1; n.m.mu._hook_exception = None
        c.ears = sum(1 << i for i, n in enumerate(s.names) if any(n.startswith(e) for e in s.ears))
        c.hurt = C.cast(s.cb, C.c_void_p).value if s.hurt else None
        while c.k < end:
            if run(p, end, part) or c.nb or c.no > 1: s.drain()
            for n in s.v:
                if n.v50 and n.m.mu._hook_exception: raise n.m.mu._hook_exception
            if c.bad: raise RuntimeError('Unicorn error %d in FIS or AUTO at %.4f s' % (c.bad, s.now))
            if until and until(): return True
        s.drain(); return False
    def bytes(s, t0=0): return [(t, b, w) for t, b, w in s.tap.out if t >= t0]
