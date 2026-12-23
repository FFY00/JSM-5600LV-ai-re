"""Run the V50-AUTO V2.05 program in the Unicorn emulator with a simple model of the
EOS I/O board, the lens/scan/video boards, the sample and the host.

What is real:  the program itself, the port and register decoding (sheets 21-23,
               28-32, 35, 40), the scan tables in U65/U75.
What is made up: the picture, the optics and the detector gain (class Specimen).
               Use the results to see what the program DOES, not how well it works.

It is used by scenarios.py. Needs the Python package unicorn.
Delays (E0462) are skipped and only added to the clock, so times are estimates.
"""
import math, os, struct
from unicorn import *
from unicorn.x86_const import *

HERE = os.path.dirname(os.path.abspath(__file__))
FW = os.path.join(HERE, '..', '..', '..', '..', 'Firmware', 'FFY00', 'CD')
CPU_HZ, TIMER_HZ = 9.8304e6, 4.9152e6
DELAY_S = 296 * 3 / CPU_HZ + 45 / CPU_HZ          # one E0462 unit


# Addresses in V2.05. Code first, then variables (0040:xxxx is xxxx + 400 here)
DELAY, SAMPLED, WAITING, QUEUE = 0xE0462, 0xE0762, 0xF99A6, 0xF9070
TX, TX_READ, TX_WRITE = 0x5838, 0x58B9, 0x58BC
RX, RX_READ, RX_WRITE, RX_FRAME = 0x58E2, 0x5969, 0x596A, 0x5962


def find(part):
    for root, _, files in os.walk(FW):
        for f in sorted(files):
            if part in f and f.lower().endswith('.bin'):
                return open(os.path.join(root, f), 'rb').read()
    raise SystemExit('dump not found: ' + part)


def image():
    lo, hi = find('CD-U22'), find('CD-U23')
    return bytes(b for p in zip(lo, hi) for b in p)


class Specimen:
    """A fixed random texture. Every number here is invented."""
    def __init__(s, ol=0xA80, stig=(0x840, 0x7C0), texture=1.0):
        s.ol, s.stig, s.amp = ol, stig, texture
        import random
        r = random.Random(5600)
        s.waves = []
        for i in range(48):                              # coarse and fine detail
            k, a = 1.5 * 40 ** (i / 47), r.uniform(0, 2 * math.pi)
            s.waves.append((k * math.cos(a), k * math.sin(a), r.uniform(0, 6.28)))

    def error(s, m):
        """Focus error in objective lens counts. 25 AFC counts = 1 OL count (F: E2040)."""
        return (m.dac(0, 0x08, 0x800) - 0x800) / 25 + m.dac(0, 0x04, 0x800) - s.ol

    def prepare(s, m):
        d = s.error(m)
        ax = (m.dac(0, 0x0D, 0x800) - s.stig[0]) / 4
        ay = (m.dac(0, 0x0C, 0x800) - s.stig[1]) / 4
        s.w = []
        for kx, ky, p in s.waves:
            t = 2 * math.atan2(ky, kx)
            blur = 0.01 + 0.0006 * abs(d + ax * math.cos(t) + ay * math.sin(t))
            s.w.append((kx, ky, p, math.exp(-(kx * kx + ky * ky) * blur * blur / 2)))
        s.beam = m.beam(m)
        # photomultiplier: 12-bit code to V-CTRL, gain roughly the 6th power
        code = (~m.reg[2].get(0xA8, 0xFF) & 15) << 8 | (~m.reg[2].get(0xA4, 0xFF) & 255)
        s.gain = (code / 0x800) ** 6 * 40 * s.beam
        s.level = (m.dac(2, 0xAD, 0x800) - 0x800) / 4
        if m.signal in (2, 3, 4):                       # backscatter: the video gain is the contrast
            s.gain = (m.dac(2, 0xAC, 0x800) / 0x800) ** 2 * 40 * s.beam
        if m.signal in (0x0C, 0x17):                    # low vacuum detector: BC contrast, BD brightness inverted
            s.gain = (m.dac(2, 0xBC, 0x800) / 0x800) ** 4 * 40 * s.beam
            s.level = ((~m.dac(2, 0xBD, 0x7FF) & 0xFFF) - 0x800) / 4
        turned = bool(m.reg[2].get(0xA0, 0) & 0x80)     # inverted picture: relay RY1 on DH (sheet 41)
        if m.signal in (0x0C, 0x17): turned = not turned    # the PC sends 5C00 for it, so its signal must be opposite
        if turned: s.gain = -s.gain
        if m.signal in (3, 4):                          # COMPO: BD acts on the detector board, before the relay
            v = (m.dac(2, 0xBD, 0x800) - 0x800) / 4
            s.level += -v if turned else v
        elif m.signal != 2 and turned: s.level = -s.level   # TOPO: AD is added after the relay

    def line(s, points, dc):
        """ADC bytes for one pass. Without DC-ON the average is removed."""
        v = [sum(a * math.sin(kx * x + ky * y + p) for kx, ky, p, a in s.w) * s.amp / 6 for x, y in points]
        mean = sum(v) / len(v)
        out = bytearray()
        for i in v:
            bright = s.gain * (1 + i) + s.level if dc else s.gain * (i - mean)
            b = max(0, min(255, int(0x90 - bright)))     # ADC falls as the picture gets brighter
            out += bytes((b, b))                         # two samples per point
        return out


MAG = {0: 18, 0x18: 100, 0x22: 200, 0x38: 1000, 0x42: 2000, 0x4E: 5000, 0x67: 30000, 0x72: 70000, 0x87: 300000}   # _MAG.DAT


def magnification(code):
    k = sorted(MAG); i = max(j for j, c in enumerate(k[:-1]) if c <= code)
    a, b = k[i], k[i + 1]; return MAG[a] * (MAG[b] / MAG[a]) ** ((code - a) / (b - a))


class Scene(Specimen):
    """A specimen at a distance in mm, with the blur from geometry and the program's own lens table.

    Invented: the sample, the beam half-angle (aperture radius / distance, 30 um aperture), the noise,
    and the stigmators (right at 800 unless stig is given).
    From the program: objective setting for each kV and distance (table OL_TABLE), so the slope in
    mm per count. detail: 'all', 'x' or 'y' (lines in one direction only), 'coarse' (no fine detail).
    noise: random part of each sample, as a fraction of the detector gain. rise: brightness change
    per second (charging). flicker: beam change per pass, as a fraction.
    offset: focus of the sample away from the table, in counts."""
    def __init__(s, m, kv, mm, detail='all', noise=0.0, rise=0.0, flicker=0.0, offset=0, aperture=0.03, stig=(0x800, 0x800), **k):
        s.m, s.kv, s.mm, s.detail, s.noise, s.rise, s.flicker, s.ap = m, kv, mm, detail, noise, rise, flicker, aperture
        super().__init__(ol=expected_ol(m.rom, kv, mm) + offset, stig=stig, **k)
        lo, hi = max(1, int(mm) - 2), min(50, int(mm) + 2)
        s.slope = (hi - lo) / abs(expected_ol(m.rom, kv, hi) - expected_ol(m.rom, kv, lo))     # mm per count
        if detail == 'x': s.waves = [(math.hypot(a, b), 0, p) for a, b, p in s.waves]
        if detail == 'y': s.waves = [(0, math.hypot(a, b), p) for a, b, p in s.waves]
        if detail == 'coarse': s.waves = [w for w in s.waves if math.hypot(w[0], w[1]) < 6]
        s.t0 = m.t
        import random
        s.r = random.Random(56)
    def prepare(s, m):
        half = 60 / magnification(m.mag)         # half the picture width, mm
        per_count = s.ap / s.mm * s.slope / half                        # blur per count, picture units
        d = s.error(m)
        ax, ay = (m.dac(0, 0x0D, 0x800) - s.stig[0]) / 4, (m.dac(0, 0x0C, 0x800) - s.stig[1]) / 4
        super().prepare(m)
        s.w = []
        for kx, ky, p in s.waves:
            t = 2 * math.atan2(ky, kx)
            blur = 0.01 + per_count * abs(d + ax * math.cos(t) + ay * math.sin(t))
            s.w.append((kx, ky, p, math.exp(-min(700, (kx * kx + ky * ky) * blur * blur / 2))))
        if s.flicker: s.gain *= 1 + s.r.uniform(-s.flicker, s.flicker)
        s.level += s.rise * (m.t - s.t0)
    def line(s, points, dc):
        out = super().line(points, dc)
        if s.noise:
            n = abs(s.gain) * s.noise
            out = bytearray(max(0, min(255, int(b + s.r.gauss(0, n)))) for b in out)
        return out


OL_TABLE = 0xE0C5C                               # 30 rows of kV x 51 distances, 0 to 50 mm


def expected_ol(rom, kv, mm):
    """The program's own table: objective setting for a kV code and a distance in mm."""
    row = kv if kv <= 0x1A else 0x1B if kv < 0x25 else 0x1C if kv < 0x2F else 0x1D if kv <= 0x34 else 0
    g = lambda d: struct.unpack_from('<H', rom, OL_TABLE - 0xE0000 + 2 * (row * 51 + d))[0]
    i = min(49, int(mm)); return g(i) + (g(i + 1) - g(i)) * (mm - i)


def z_code(mm):
    """The A/D number of the Z sensor for a distance (F: EA48A)."""
    return round(43 + (55 - mm) / 0.3235)


class Machine:
    def __init__(m, specimen=None, answer_bus=True, sampling=True, zsensor=0x60, bus=True):
        m.bus, m.stuck, m.signal = bus, 0, 0; m.garbled = False
        m.rom = image()
        m.tabv, m.tabh = find('CD-U65'), find('CD-U75')
        m.sp = specimen or Specimen()
        m.beam = lambda _: 1.0
        m.answer_bus, m.sampling, m.z = answer_bus, sampling, zsensor
        m.reg = {b: {} for b in range(8)}
        m.addr = {}
        m.t = 0.0; m.tick = [None, None]; m.sent = []; m.queue = []; m.log = []
        m.data = 0xFF; m.ctl = 0xFF; m.pattern = m.mode = 0; m.count = 0; m.t2 = 30; m.t2w = 0
        m.imr = 0xFF; m.icw = 0; m.pend = False; m.passes = 0; m.dacs = {}
        m.dirs = m.rxbyte = 0; m.sermask = 3; m.wire = []
        m.on_send = lambda words: None; m.mag = 0x50
        m.stop = None; m.limit = None
        u = m.u = Uc(UC_ARCH_X86, UC_MODE_16)
        u.mem_map(0, 0x10000); u.mem_map(0xE0000, 0x20000); u.mem_write(0xE0000, m.rom)
        u.hook_add(UC_HOOK_INSN, m._out, None, 1, 0, UC_X86_INS_OUT)
        u.hook_add(UC_HOOK_INSN, m._in, None, 1, 0, UC_X86_INS_IN)
        for a, f in ((DELAY, m._delay), (SAMPLED, m._poll), (WAITING, m._rx), (QUEUE, m._tx)):
            u.hook_add(UC_HOOK_CODE, f, None, a, a)
        u.hook_add(UC_HOOK_MEM_UNMAPPED, m._bad)
        u.reg_write(UC_X86_REG_CS, 0xFFFF); u.reg_write(UC_X86_REG_IP, 0)
        m.action = None

    # ---- small helpers
    def dac(m, board, r, default):
        d = m.reg[board]
        return default if r not in d else (d.get(r | 2, 0) & 15) << 8 | d[r]
    def rb(m, a): return m.u.mem_read(a, 1)[0]
    def rw(m, a): return struct.unpack('<H', m.u.mem_read(a, 2))[0]
    def stackw(m, n):
        b = (m.u.reg_read(UC_X86_REG_SS) << 4) + m.u.reg_read(UC_X86_REG_SP)
        return m.rw(b + n)
    def _bad(m, u, acc, a, s, v, d):
        raise RuntimeError('unmapped %05X' % a)

    # ---- ports (U53, sheets 21-23) and V50 peripherals
    def _out(m, u, port, size, v, d):
        v &= 0xFF
        if port == 0x08: m.data = v
        elif port == 0x0A:
            strobe, b = v & 0x38, v & 7
            if strobe == 0x10: m.addr[b] = m.data            # AL low
            elif strobe == 0x20: m.reg[b][m.addr.get(b, 0)] = m.data   # WR low
            m.ctl = v
        elif port == 0x00: m.pattern = v
        elif port == 0x04: m.mode = v
        elif port in (0x10, 0x12): m.dacs[port] = v
        elif port == 0x0C: m._sample()
        elif port == 0x06: m.dirs = v
        elif port == 0xF810: m.wire.append((m.dirs, v))
        elif port == 0xF816: m.sermask = v
        elif port == 0xF802:
            if m.icw: m.icw -= 1
            else: m.imr = v
        elif port == 0xF800 and v & 0x10: m.icw = 2
        elif port == 0xF80C:
            m.t2 = (m.t2 & 0xFF00 | v) if not m.t2w else (m.t2 & 0xFF | v << 8)
            m.t2w ^= 1
        elif port == 0xF80E and v >> 6 == 2: m.t2w = 0
    def _in(m, u, port, size, d):
        if port == 0xF802: return m.imr
        if port == 0x02: return m.count
        if port == 0xF810: return m.rxbyte
        if port == 0xF816: return m.sermask
        if port == 0xF812: return 0x38 if m.garbled else 0       # receive errors
        return 0

    def _sample(m):
        a, e = m.pattern & 15, m.pattern >> 4
        n = (e - a + 1) * 128 if e >= a else 128
        m.passes += 1
        if not m.sampling: return
        buf = bytearray()
        if m.mode & 2: buf = bytearray([m.z] * (2 * n))
        else:
            m.sp.prepare(m)
            pts = [(m.tabh[a * 128 + i] / 128 - 1, m.tabv[a * 128 + i] / 128 - 1) for i in range(n)]
            buf = m.sp.line(pts, m.mode & 8)
        m.u.mem_write(0x8000, bytes(buf))
        m.count = n; m.t += 4 * n * m.t2 / TIMER_HZ; m.pend = True

    # ---- program hooks
    def _go(m, f):
        m.action = f; m.u.emu_stop()
    def _ret(m, ax=None):
        sp, ss = m.u.reg_read(UC_X86_REG_SP), m.u.reg_read(UC_X86_REG_SS)
        ip, cs = m.rw((ss << 4) + sp), m.rw((ss << 4) + sp + 2)
        m.u.reg_write(UC_X86_REG_SP, sp + 4 & 0xFFFF)
        m.u.reg_write(UC_X86_REG_CS, cs); m.u.reg_write(UC_X86_REG_IP, ip)
        if ax is not None: m.u.reg_write(UC_X86_REG_AX, ax)
    def _irq(m, vec):
        u = m.u
        ip, cs = m.rw(vec * 4), m.rw(vec * 4 + 2)
        sp = u.reg_read(UC_X86_REG_SP) - 6 & 0xFFFF
        u.mem_write((u.reg_read(UC_X86_REG_SS) << 4) + sp, struct.pack('<HHH',
            u.reg_read(UC_X86_REG_IP), u.reg_read(UC_X86_REG_CS), u.reg_read(UC_X86_REG_EFLAGS) & 0xFFFF))
        u.reg_write(UC_X86_REG_SP, sp)
        u.reg_write(UC_X86_REG_EFLAGS, u.reg_read(UC_X86_REG_EFLAGS) & ~0x200)
        u.reg_write(UC_X86_REG_CS, cs); u.reg_write(UC_X86_REG_IP, ip)
    def interrupt(m, vec):
        """Run one interrupt routine to its end, outside the normal program flow."""
        u = m.u; keep = u.context_save()
        u.reg_write(UC_X86_REG_CS, 0); u.reg_write(UC_X86_REG_IP, 0x7F00)      # return address
        m._irq(vec)
        pc = (u.reg_read(UC_X86_REG_CS) << 4) + u.reg_read(UC_X86_REG_IP)
        u.emu_start(pc, 0x7F00, 0, 200000)
        u.context_restore(keep)
    def serial_in(m, byte=None, times=3, garbled=False):
        """One byte arrives on RS485 (None = silence), then TIMES byte times pass (1 ms each).
        The program counts time with bytes that it sends while the RS485 driver is off.
        Returns the bytes that really go out."""
        m.wire = []; m.garbled = garbled
        if byte is not None: m.rxbyte = byte; m.interrupt(0xFE)
        n = 0
        while not m.sermask & 2 and n < times:
            m.interrupt(0xF9)
            if m.dirs & 1: times = n + 3 if n < 100 else 0
            n += 1
        return [v for d, v in m.wire if d & 1]
    def _delay(m, u, a, s, d):
        m.drain()
        m.t += (m.stackw(4) or 65536) * DELAY_S
        m._go(lambda: (m._ret(), m.ticks()))
    def _poll(m, u, a, s, d):
        m.drain()
        m.t += 40 / CPU_HZ
        if m.pend and not m.imr & 0x20:
            m.pend = False; m._go(lambda: m._irq(0xFD))
        elif not m.sampling:
            m.idle = getattr(m, 'idle', 0) + 1
            if m.idle > 20000: m.stop = 'still waiting for the end of sampling'; u.emu_stop()
    def _rx(m, u, a, s, d):
        m.t += 400 / CPU_HZ
        if m.limit and m.t > m.limit: m.stop = 'time limit'; u.emu_stop(); return
        if m.stop: u.emu_stop(); return
        m.drain()
        if m.rb(RX_READ) == m.rb(RX_WRITE) and m.queue:
            words = m.queue.pop(0); p = m.rb(RX_WRITE)
            for b in [len(words) * 2] + [x for w in words for x in (w >> 8, w & 255)]:
                u.mem_write(RX + p, bytes([b])); p = (p + 1) % 128
            u.mem_write(RX_WRITE, bytes([p])); u.mem_write(RX_FRAME, bytes([p]))
        if m.due(): m._go(m.ticks)
    def due(m):
        "Timers 0 (vector F8) and 1 (FA) every 10.17 ms, once the program has installed and unmasked them"
        r = []
        for n, (vec, bit) in enumerate(((0xF8, 1), (0xFA, 4))):
            if m.imr & bit or m.rw(vec * 4 + 2) < 0xE000: m.tick[n] = None
            elif m.tick[n] is None: m.tick[n] = m.t + 50000 / TIMER_HZ
            elif m.t >= m.tick[n]: r.append((n, vec))
        return r
    def ticks(m):
        for i in range(1000):
            d = m.due()
            if not d: break
            for n, vec in d: m.tick[n] += 50000 / TIMER_HZ; m.interrupt(vec)
    def _tx(m, u, a, s, d):
        m.drain()
        m.stuck = 0 if m.bus else m.stuck + 1
        if m.stuck > 20000: m.stop = 'stuck: transmit queue full'; u.emu_stop()
    def drain(m):
        """Take messages out of the transmit ring, as if they had gone out on the bus."""
        if not m.bus: return
        p, end = m.rb(TX_READ), m.rb(TX_WRITE)
        while p != end:
            n = m.rb(TX + p); b = [m.rb(TX + (p + 1 + i) % 128) for i in range(n)]
            p = (p + 1 + n) % 128
            words = [b[i] << 8 | b[i + 1] for i in range(0, n - 1, 2)]
            m.sent.append((m.t, words)); m.host(words)
        m.u.mem_write(TX_READ, bytes([p]))

    # ---- the rest of the microscope, as far as the program needs it
    def host(m, w):
        if m.answer_bus and w[0] == 0x5D01: m.queue.append([0x5D04])
        if m.answer_bus and w[0] == 0x5D00: m.queue.append([0x5D02])
        m.on_send(w)

    def run(m, until=None, seconds=600):
        m.stop = None; m.limit = m.t + seconds; m.until = until
        while True:
            m.action = None
            pc = (m.u.reg_read(UC_X86_REG_CS) << 4) + m.u.reg_read(UC_X86_REG_IP)
            try: m.u.emu_start(pc, 0, 0, 0)
            except UcError as e:
                raise RuntimeError('%s at %05X' % (e, (m.u.reg_read(UC_X86_REG_CS) << 4) + m.u.reg_read(UC_X86_REG_IP)))
            if m.action: m.action()
            if m.stop: return m.stop
            if until and until(m): return 'done'
