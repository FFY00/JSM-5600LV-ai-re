#!/usr/bin/env python3
"""Runs the V50-AUTO V2.05 program on different samples, with faults, and with commands in an odd order.

  python3 -B conditions.py [NAME ...]       all tests, or only the named ones

scenarios.py checks each function once. This file asks how the functions behave when something is
not ideal. The program is real. The sample, the optics, the noise and the faults are invented (see
Scene in board.py), so the decisions are proven but the distances in counts are only a guide.
"""
import math, os, random, struct, sys, traceback
from board import Machine, Scene, expected_ol, magnification, z_code
from scenarios import CAL, HT_ON, KV20, STATE, bad, check, gun_host, heads, ol

# RAM addresses in V2.05: level of the last focus, video zero, HT state, kV code, magnification,
# 1C00-1C15 table, stigmator table
LEVEL, ZERO, HT, KV, MAGN, BEI, STIG = 0x6F0, 0x4B08, 0x770, 0x4A9C, 0x5C8, 0x4AB0, 0x572C
RELAYS, BRIGHTNESS, SHADOW = (0xE38E, 0x0406), (0xF043, 0x0058), (0xEBFB, 0x1C68)      # routines called by bei_brightness


def send(m, *words, s=0.3): m.queue += list(words); m.run(until=lambda m: not m.queue, seconds=20); m.run(seconds=s)


def scene(mm, kv=KV20, mag=0x50, seed=None, zerr=0, state=True, **k):
    """A microscope with a sample at MM millimetres. zerr: error of the height sensor in mm."""
    k.setdefault('noise', 0.05)
    m = Machine(zsensor=z_code(mm + zerr)); m.run(seconds=1); m.reg[2].update({0xA4: 0xFF, 0xA8: 0xF7})
    m.sp = Scene(m, kv, mm, **k); m.mag = mag
    if seed is not None: m.sp.r.seed(seed)
    if state:
        m.queue += [[0x8000 | kv]] + STATE[1:] + [[0x8D00 | mag]] + CAL + HT_ON
        m.run(until=lambda m: not m.queue, seconds=5); m.run(seconds=0.2)
    return m


def eos(m, **k):
    """EOS sets an output on the lens board and reports it. ol, sx, sy."""
    for n, v in k.items():
        r, msg = {'ol': (4, 0x8900), 'sx': (0xD, 0x8A00), 'sy': (0xC, 0x8B00)}[n]
        m.reg[0][r] = v & 255; m.reg[0][r | 2] = m.reg[0].get(r | 2, 0) & 0xF0 | v >> 8; send(m, [msg, v], s=0.05)


def command(m, word, later=(), seconds=300):
    """Send one command, and the messages LATER [(seconds, words)] while it runs. Returns seconds, passes, words sent."""
    k, t, p, late, tick = len(m.sent), m.t, m.passes, list(later), m.ticks
    def ticks():
        while late and m.t - t >= late[0][0]: m.queue.append(late.pop(0)[1])
        tick()
    m.ticks = ticks; m.queue.append([word])
    m.run(until=lambda m: any(x[0] == word + 1 for _, x in m.sent[k:]), seconds=seconds); m.ticks = tick
    return m.t - t, m.passes - p, [w for _, w in m.sent[k:]]


def focus(m):
    s, p, _ = command(m, 0x5301); return ol(m) - m.sp.ol, s, m.rb(LEVEL)


def picture(m):
    """Average and swing of the picture now, on the A/D scale, measured as the program does."""
    m.sp.prepare(m); b = m.sp.line([(m.tabh[0x500 + i] / 128 - 1, m.tabv[0x500 + i] / 128 - 1) for i in range(256)], 1)
    w = [max(b[i:i + 32]) - min(b[i:i + 32]) for i in range(0, 512, 32)]; return sum(b) / 512, sum(w) / 16


def gun(m, best=(0x98, 0x70, 0x88, 0x78), sat=0x90):
    gun_host(m)
    def beam(m):
        g = lambda a: m.reg[0].get(a, 0x80); d = [g(a) - b for a, b in zip((0x31, 0x35, 0x30, 0x34), best)]
        return math.exp(-(d[0]**2 + d[1]**2) / 1800 - (d[2]**2 + d[3]**2) / 3200) / (1 + math.exp(-(m.fil - sat) / 4))
    m.beam = beam
def gun_now(m): return [m.reg[0].get(a, 0x80) for a in (0x31, 0x35, 0x30, 0x34)]
def hx(v): return ' '.join('%02X' % x for x in v)


# ---- focus

def focus_distances():
    "Focus at several voltages and distances, first and second time"
    e = []
    for kv, mm in ((0, 10), (KV20, 6), (KV20, 48), (0x19, 20), (0x2C, 10)):
        m = scene(mm, kv=kv); a = focus(m); b = focus(m); e.append(abs(b[0]))
        print('    kV code %02X, %2d mm: error %.1f counts in %.1f s, then %.1f in %.1f s (level %d)' % (kv, mm, a[0], a[1], b[0], b[1], b[2]))
    check('the second focus is always within 3 counts', max(e) < 3)


def focus_levels():
    "Repeat focus without a change, then change the height by one step of the sensor"
    m = scene(22); focus(m); focus(m); r = [focus(m) for _ in range(4)]
    print('    unchanged: ' + ', '.join('level %d %.1f s' % (x[2], x[1]) for x in r))
    m.z += 1; m.run(seconds=1); c = focus(m); print('    sensor one step (0.32 mm) higher: level %d, %.1f s' % (c[2], c[1]))
    check('unchanged: the quick levels 3 and 2 in turn', [x[2] for x in r] in ([3, 2, 3, 2], [2, 3, 2, 3]))
    check('one step of the sensor: full search', c[2] == 0 and c[1] > 1.5 * min(x[1] for x in r))


def sensor_mismatch():
    "The height sensor disagrees with the lens by 8 mm (wrong 1E05 values, or a fault)"
    m = scene(20, zerr=8); focus(m); r = [focus(m) for _ in range(3)]
    print('    ' + ', '.join('level %d, error %.1f, %.1f s' % (x[2], x[0], x[1]) for x in r))
    check('focus is right, but every time by the full search', all(x[2] == 0 and abs(x[0]) < 3 for x in r))


def first_focus():
    "The first focus after power-up, 6 runs with different random noise at each distance"
    n = {}; late = []
    for mm in (6, 20):
        r = []
        for seed in range(56, 62): m = scene(mm, seed=seed); r.append(focus(m)[0]); late.append(focus(m)[0])
        n[mm] = sum(abs(x) > 50 for x in r); print('    %2d mm: %d of 6 stopped too early. Errors %s' % (mm, n[mm], '  '.join('%.0f' % x for x in r)))
    check('some stop hundreds of counts away, and 5302 is still sent', sum(n.values()) > 0)
    check('the second focus is right every time', all(abs(x) < 5 for x in late))


def focus_samples():
    "Focus on lines in one direction, coarse detail, charging, and a flickering beam"
    e = {}
    for n, k in (('all directions', {}), ('lines, x only', {'detail': 'x'}), ('lines, y only', {'detail': 'y'}), ('coarse', {'detail': 'coarse'}), ('charging', {'rise': 20}), ('flicker 10 %', {'flicker': 0.1})):
        m = scene(20, **k); focus(m); a = focus(m); e[n] = a[0]; print('    %-15s error %.1f counts, %.1f s' % (n, a[0], a[1]))
    check('all within 12 counts', all(abs(x) < 12 for x in e.values()))


def focus_before_stigmator():
    "Focus while the stigmators are 40h away from the right setting"
    m = scene(20, stig=(0x840, 0x7C0)); focus(m); a = focus(m); print('    error %.1f counts' % a[0])
    check('settles on one of the two line foci, not in the middle', 8 < abs(a[0]) < 30)


# ---- stigmator

def stig_grid():
    "5401 with the best setting at the stored value, between grid points, and out of reach"
    r = {}
    for best in ((0x800, 0x800), (0x820, 0x7E0), (0x860, 0x7A0), (0x810, 0x7F0), (0x940, 0x6C0)):
        m = scene(20, stig=best); eos(m, sx=best[0], sy=best[1], ol=round(m.sp.ol)); s, p, _ = command(m, 0x5401)
        r[best] = (m.dac(0, 0xD, 0), m.dac(0, 0xC, 0)); print('    best %03X/%03X, set to %03X/%03X  (%.1f s, %d passes)' % (*best, *r[best], s, p))
    check('a perfect setting at the stored value becomes 20h wrong on both axes', all(abs(x - 0x800) == 0x20 for x in r[(0x800, 0x800)]))
    check('grid points are found exactly', r[(0x860, 0x7A0)] == (0x860, 0x7A0) and r[(0x820, 0x7E0)] == (0x820, 0x7E0))
    check('out of reach: stays on the grid, at most A0 from the stored value', all(0x40 <= abs(x - 0x800) <= 0xA0 for x in r[(0x940, 0x6C0)]))


def stig_magnifications():
    "5401 at several magnifications: right setting on a grid point (860/7A0) and between (810/7F0), focus exact and 10 steps off"
    r = {}
    for mag in (0x18, 0x30, 0x38, 0x50, 0x60, 0x72, 0x80, 0x87):
        for best in ((0x860, 0x7A0), (0x810, 0x7F0)):
            for off in (0, 10): m = scene(20, mag=mag, stig=best); eos(m, sx=best[0], sy=best[1], ol=round(m.sp.ol) + off); command(m, 0x5401); r[mag, best[0], off] = max(abs(m.dac(0, 0xD, 0) - best[0]), abs(m.dac(0, 0xC, 0) - best[1]))
        print('    code %02X (x%d): on the grid %d, focus off %d. Between %d, focus off %d' % (mag, magnification(mag), *(r[mag, b, o] for b in (0x860, 0x810) for o in (0, 10))))
    check('focus exact, on a grid point: found at every magnification', all(v == 0 for (g, b, o), v in r.items() if b == 0x860 and o == 0))
    check('codes 30 and 38: at most 16 wrong, also with focus 10 steps off', all(v <= 16 for (g, b, o), v in r.items() if g in (0x30, 0x38)))
    check('codes 80 and 87: more than 100 wrong between grid points, with exact focus', all(r[g, 0x810, 0] > 100 for g in (0x80, 0x87)))


def stig_2002():
    "20 kV and 20 mm: right setting 1809/2160 (Filipe's microscope in 2002), with the 2002 table and with the table of the 5.26 disc"
    r = {}
    for name, v in (('2002 table', (1809, 2160)), ('5.26 disc', (2048, 2048))):
        m = scene(20, stig=(1809, 2160)); send(m, [0x1F06, 0x0023, *v]); eos(m, sx=1809, sy=2160, ol=round(m.sp.ol)); command(m, 0x5401)
        r[name] = (m.dac(0, 0xD, 0), m.dac(0, 0xC, 0)); print('    %-11s set to %d/%d' % (name, *r[name]))
    check('2002 table: 32 away at most', all(abs(a - b) <= 32 for a, b in zip(r['2002 table'], (1809, 2160))))
    check('5.26 table: X cannot be reached', abs(r['5.26 disc'][0] - 1809) > 64)


# ---- contrast and brightness

def acb_samples():
    "5201 twice on samples with little, normal and much contrast, and with a weak and a strong beam"
    ok = []
    for n, k, beam in (('normal', {}, 1), ('little contrast', {'texture': 0.1}, 1), ('much contrast', {'texture': 20}, 1), ('no detail at all', {'texture': 0}, 1), ('beam x0.01', {}, .01), ('beam x30', {}, 30)):
        m = scene(20, **k); m.beam = lambda _, b=beam: b; eos(m, ol=round(m.sp.ol)); a = command(m, 0x5201); b = command(m, 0x5201); v = picture(m)
        print('    %-17s %.1f s, then %.1f s. Average %02X, swing %02X, contrast %03X, brightness %03X' % (n, a[0], b[0], *map(round, v), (~m.reg[2][0xA8] & 15) << 8 | ~m.reg[2][0xA4] & 255, m.dac(2, 0xAD, 0)))
        ok.append(abs(v[0] - 0x80) < 8 and abs(v[1] - 0x30) < 8 and b[0] < a[0])
    check('average 80 and swing 30 on every one, also without detail (then the swing is noise)', all(ok))


def acb_targets():
    "1E0D and 1Bcb: target values of the PC, 2002 values 53 and 133"
    r = []
    for w in ([[0x1E0D, 0x8030, 0x8030, 0x8030]], [[0x1E0D, 0x8535, 0x8234, 0x8234]], [[0x1BCC]], [[0x1B44]]):
        m = scene(20); eos(m, ol=round(m.sp.ol)); send(m, *w); command(m, 0x5201); v = picture(m); r.append(v)
        print('    %-20s average %02X, swing %02X' % (' '.join('%04X' % x for x in w[0]), round(v[0]), round(v[1])))
    check('2002 values: average about 85, swing about 35', abs(r[1][0] - 0x85) < 5 and abs(r[1][1] - 0x35) < 6)


def call(m, routine, *args):
    """Call one routine of the program and return AX."""
    from unicorn.x86_const import UC_X86_REG_SP as SP, UC_X86_REG_SS as SS, UC_X86_REG_CS as CS, UC_X86_REG_IP as IP, UC_X86_REG_AX as AX
    u = m.u; keep = u.context_save(); ss = u.reg_read(SS); sp = u.reg_read(SP) - 0x40 & 0xFFFE
    u.mem_write((ss << 4) + sp, struct.pack('<HH%dH' % len(args), 0x7F00, 0, *args)); u.reg_write(SP, sp)
    u.reg_write(CS, routine[0]); u.reg_write(IP, routine[1]); u.emu_start((routine[0] << 4) + routine[1], 0x7F00, 0, 2000000)
    a = u.reg_read(AX); u.context_restore(keep); return a


def bei_formula(T, v, relays, inverted, shadow):
    """Brightness on the detector board (BD, BF). T: values 1C00-1C15. shadow: None, or level 0-9."""
    clamp = lambda x: max(0, min(0xFFF, x))
    if not relays & 4: v += T[relays & 3]
    else:
        if inverted: v = 0xFFF - v
        v = clamp(v + T[6] - int((0xB00 - v) * (T[6] - T[7]) / 0x600))
        if inverted: v = 0xFFF - v
        v += T[relays & 3]
        if shadow is not None: v += T[12 + shadow]
    v = clamp(v); return 0xFFF - v if inverted else v


def bei_brightness():
    "Offsets 1C00-1C15 for COMPO and SHADOW: the program against bei_formula, with the 2002 values"
    T = [0] * 6 + [-1173, -284, 0, 0, -1177, -284, -7, -7, -7, -10, -14, -15, -15, -17, -16, -14]
    m = scene(20); send(m, *[[0x1C00 + i, v & 0xFFFF] for i, v in enumerate(T)]); got = [m.rw(BEI + 2 * i) for i in range(22)]
    check('the table is stored', got == [v & 0xFFFF for v in T]); n = 0; wrong = []
    for inv in (False, True):
        for sig in (3, 4):
            send(m, [0x5C00] if inv else [0x5C01], [0x5C02] if inv else [0x5C04], [0x4F80 | sig])
            for relays in (1, 3, 5, 7):
                call(m, RELAYS, relays); row = []
                for v in (0, 0x2C0, 0x400, 0x800, 0xB00, 0xC00, 0xFFF):
                    call(m, BRIGHTNESS, v); g = m.dac(2, 0xBD, 0); n += 1; row.append(g)
                    if g != bei_formula(T, v, relays, inv, call(m, SHADOW) & 0xFF if sig == 4 else None): wrong.append((inv, sig, relays, v, g))
                if sig == 3 and relays in (1, 5): print('    %-8s relays %d: 000 2C0 400 800 B00 C00 FFF become %s' % ('inverted' if inv else 'normal', relays, ' '.join('%03X' % x for x in row)))
    print('    %d cases, %d differ from the formula %s' % (n, len(wrong), wrong[:3])); check('the formula is exact', not wrong)


def idle():
    "What runs while no function is active: scan pattern, clock N and time of every pass in 3 s"
    m = scene(20); log = []; s0 = m._sample; m.run(seconds=1)
    m._sample = lambda: (log.append((m.t, m.pattern, m.t2)), s0())[1]
    k = len(m.sent); t = m.t; m.run(seconds=3); n = {}
    for a, p, c in log: n[p, c] = n.get((p, c), 0) + 1
    for (p, c), x in sorted(n.items()): print('    pattern %02X, clock %02X: %d passes in 3 s' % (p, c, x))
    print('    order: ' + ' '.join('%02X' % p for _, p, _ in log[:7]) + '. Messages sent: %d' % (len(m.sent) - k))
    check('all three pages of the pattern chips are used', {p for p, _ in n} == {0x00, 0xBA, 0xFC})


def signals():
    "5201 and 5301 with every signal that the program supports except SEI and LVSE, high and low vacuum"
    e = []; short = []
    for sig in (1, 2, 3, 4, 7, 0x0A, 0x0B, 0x10, 0x11, 0x12, 0x13, 0x15):
        for vac in (2, 4) if sig in (2, 3) else (2,):
            m = scene(20); m.signal = sig; m.reg[2].update({0xBD: 0, 0xBF: 8}); eos(m, ol=round(m.sp.ol)); send(m, [0x5C01], [0x5C04], [0x4400 | vac], [0x4F80 | sig], [0x8800, 0x300])
            a = command(m, 0x5201); b = focus(m); e.append(abs(b[0])); short.append(0x5204 in heads(a[2]))
            print('    signal %02X, 44%02X: 5201 %.1f s, %d passes. Focus error %.1f, %.1f s' % (sig, vac, a[0], a[1], b[0], b[1]))
    check('all start with 5204, and focus is within 5 counts', all(short) and max(e) < 5)


def lvse_clock():
    "Focus with the low vacuum detector: scan pattern and clock N of every pass"
    m = scene(20); m.signal = 0x0C; m.reg[2].update({0xBD: 0, 0xBF: 8, 0xBC: 0}); eos(m, ol=round(m.sp.ol)); send(m, [0x5C00], [0x4404], [0x4F8C], [0x8800, 0x300]); command(m, 0x5201)
    log = []; s0 = m._sample; m._sample = lambda: (log.append((m.pattern, m.t2)), s0())[1]; s, p, _ = command(m, 0x5301)
    print('    %.1f s: ' % s + ', '.join('pattern %02X clock %X, %d passes' % (*k, log.count(k)) for k in sorted(set(log))))
    check('every focus pass uses clock 113', {k[1] for k in log if k[1] not in (0x28, 0x140)} == {0x113})


# ---- gun

def gun_positions():
    "4101 with the best alignment in the middle, far away, and out of reach of the shift search"
    r = {}
    for b in ((0x98, 0x70, 0x88, 0x78), (0x40, 0xC0, 0x80, 0x80), (0x80, 0x80, 0x60, 0xA0)):
        m = scene(20); gun(m, b); s, p, _ = command(m, 0x4101); r[b] = gun_now(m); print('    best %s, found %s, filament %02X, %.0f s, %d passes' % (hx(b), hx(r[b]), m.fil, s, p))
    check('in the middle: within 4', all(abs(x - y) <= 4 for x, y in zip(*list(r.items())[0])))
    check('shift is only searched from 70 to 9F', r[(0x80, 0x80, 0x60, 0xA0)][2] <= 0x72 and 0x9D <= r[(0x80, 0x80, 0x60, 0xA0)][3] <= 0x9F)


def gun_stop():
    "5B01 at different times during 4101. Before: 90 74 84 7C, filament 88"
    r = {}
    for t in (0.2, 1, 5, 14, 40):
        m = scene(20); gun(m); m.fil = 0x88; m.reg[0].update({0x31: 0x90, 0x35: 0x74, 0x30: 0x84, 0x34: 0x7C}); send(m, [0x8490], [0x8674], [0x8584], [0x877C])
        s, p, _ = command(m, 0x4101, [(t, [0x5B01])]); r[t] = gun_now(m), m.fil, s; print('    stop at %4.1f s: ends at %.0f s with %s, filament sent %s' % (t, s, hx(r[t][0]), hx(m.fils[:1] + m.fils[-1:]) or 'never'))
    check('the old alignment never comes back', all(x[0] != [0x90, 0x74, 0x84, 0x7C] for x in r.values()))
    check('stopped during the first search: everything at 80', r[5][0] == [0x80] * 4)
    check('some stops leave the filament at C8, the highest value of the search', r[1][1] == 0xC8)


def gun_no_picture():
    "4101 with a black picture: exactly constant, and with a little noise around the constant value"
    r = []
    for amp in (0, 1, 3):
        m = scene(20); gun(m); rnd = random.Random(5); m.sp.line = lambda p, dc: bytearray(0x8E + rnd.randint(-amp, amp) for _ in range(2 * len(p)))
        s, p, _ = command(m, 0x4101); r.append(m.fil); print('    noise +-%d: ends at %.0f s, tilt and shift %s, filament %02X' % (amp, s, hx(gun_now(m)), m.fil))
    check('constant picture: filament goes to 6A', r[0] == 0x6A)


# ---- orders and missing values

def lost_state():
    "HT off, kV, detector and magnification change while a function runs"
    new = [[0x4002], [0x8019], [0x4F82], [0x8D30]]
    def now(m): return m.rb(HT), m.rb(KV), m.rb(MAGN)
    r = {}
    for w in (0x5201, 0x5301, 0x5401):
        m = scene(20); command(m, w, [(0.5 + i / 10, x) for i, x in enumerate(new)]); m.run(seconds=1); r[w] = now(m)
        print('    during %04X: HT %02X, kV code %02X, magnification %02X' % (w, *r[w]))
    m = scene(20); send(m, *new); r[0] = now(m); print('    while idle:  HT %02X, kV code %02X, magnification %02X' % r[0])
    check('all are lost while a function runs', all(r[w][1:] == (KV20, 0x50) for w in (0x5201, 0x5301, 0x5401)))
    check('all are accepted while idle', r[0][1:] == (0x19, 0x30))


def lost_command():
    "A second command while the first one runs"
    m = scene(20); s, p, o = command(m, 0x5301, [(1, [0x5201])]); k = len(m.sent); m.run(seconds=5); o = heads([w for _, w in m.sent[k:]])
    print('    5201 sent during 5301. After 5302: ' + (' '.join('%04X' % x for x in o) or 'nothing')); check('5201 is never carried out', 0x5202 not in o)


def no_state():
    "5301 after power-up when no board has told its state"
    m = scene(37, state=False); a = command(m, 0x5301); print('    nothing sent: %.1f s, %d passes' % a[:2])
    m = scene(37, state=False); send(m, [0x4004], *CAL); command(m, 0x5301); e = ol(m) - m.sp.ol; print('    only HT and 1E06: error %.0f counts' % e)
    check('nothing sent: skipped, but still 5302', a[1] < 5); check('no kV and magnification: wrong focus, no error', abs(e) > 50)


def wobble():
    "1E15, stigmator X wobble, on and off, and 5301 while it runs"
    m = scene(20); eos(m, sx=0x840); k = len(m.sent); t = m.t; send(m, [0x1E15, 1], s=5); w = [(a - t, x[1]) for a, x in m.sent[k:] if x[0] == 0x0A00]
    print('    first at %.2f s, from %03X to %03X, one value every %.0f ms' % (w[0][0], min(x for _, x in w), max(x for _, x in w), 1000 * (w[-1][0] - w[0][0]) / (len(w) - 1)))
    k = len(m.sent); command(m, 0x5301); n = sum(x[0] == 0x0A00 for _, x in m.sent[k:]); send(m, [0x1E15, 0], s=4); e = [x[1] for _, x in m.sent if x[0] == 0x0A00][-1]
    print('    %d more values during 5301. After 1E15 0000 it stops at %03X' % (n, e)); check('stops at the starting value', e == 0x840)


def scan_lines():
    "7204, second word: high byte = number of lines"
    r = []
    for n in (0x0100, 0x0300):
        m = scene(20); send(m, [0x7204, n]); a = command(m, 0x5901); b = [w for w in a[2] if w[0] >> 8 == 0x6B]; r.append(len(b)); print('    %04X: %d blocks, %.1f s' % (n, len(b), a[0]))
    check('40 blocks for each line', r == [40, 120])


# ---- service

def bias():
    "1E10, gun bias: a kV from the program's list, and one that is not in it"
    r = {}
    for kv in (0x00, 0x0A, 0x14, 0x1E):
        m = scene(20); st = {2: 0, 3: 0}
        def reply(w, m=m, st=st):
            c, v = w[0] >> 8, w[0] & 255
            if c == 0: m.queue += [[0x8000 | v], [0x4702]]
            if c in st and len(w) == 1:
                st[c] = v; m.queue += [[w[0] | 0x8000], [0x6200 | max(0, min(255, round(0x110 - st[2] + (0xC8 - st[3]) / 4)))]]
        m.on_send = reply; k = len(m.sent); m.queue.append([0x1E10, 1, kv << 8 | 60]); m.run(until=lambda m: any(w[:2] == [0x1E10, 2] for _, w in m.sent[k:]), seconds=120)
        v = [w for _, w in m.sent[k:] if w[0] == 0x1F01]; r[kv] = v; print('    kV code %02X: starts with coarse %02X fine %02X, ends with coarse %02X fine %02X' % (kv, *v[0][2:4], *v[-1][2:4]))
    check('30 kV starts at FF/C8, 10 kV at A0/C8', r[0][0][2:4] == [0xFF, 0xC8] and r[0x14][0][2:4] == [0xA0, 0xC8])
    check('a kV that is not in the list does not start at fine C8', r[0x1E][0][3] != 0xC8)


def bias_stop():
    "1E11, stop of the bias search: during the search, and before it while the kV changes"
    def go(step):
        m = scene(20); st = {2: 0, 3: 0}; late = []; n = [0]; due = m.due
        def reply(w):
            c, v = w[0] >> 8, w[0] & 255
            if c == 0: late.append((m.t + 0.2, [0x8000 | v])); late.append((m.t + 0.5, [0x4702])); step == 'kV' and late.append((m.t + 0.3, [0x1E11]))
            if c in st and len(w) == 1:
                st[c] = v; n[0] += 1
                if n[0] == step: late.append((m.t + 0.005, [0x1E11]))
                late.extend([(m.t + 0.01, [w[0] | 0x8000]), (m.t + 0.02, [0x6200 | max(0, min(255, round(0x110 - st[2] + (0xC8 - st[3]) / 4)))])])
            late.sort()
        def tick():
            while late and m.t >= late[0][0]: m.queue.append(late.pop(0)[1])
            return due()
        m.due = tick; m.on_send = reply; k = len(m.sent); m.queue.append([0x1E10, 1, 60]); m.run(until=lambda m: any(w[:2] == [0x1E10, 2] for _, w in m.sent[k:]), seconds=60)
        w = [w for _, w in m.sent[k:]]; s = any(x[:2] == [0x1E11, 4] for x in w); print('    1E11 at %-8s %3d steps, ends at coarse %02X fine %02X, 1E11 0004 %s' % (step, n[0], *[x for x in w if x[0] == 0x1F01][-1][2:4], 'sent' if s else 'not sent')); return n[0], s
    a, b, c = go(None), go(12), go('kV')
    check('1E11 stops the search at once', b == (12, True) and a[0] > 50 and not a[1])
    check('1E11 during the kV change is ignored', c == a)


def acb_after_gun():
    "The wait at the start of ACB when the last gun command was 4101 (written into the variable)"
    r = []
    for w in (0x4102, 0x4101): m = scene(20); m.u.mem_write(0x400 + 0x372, bytes([w & 255, w >> 8])); r.append(command(m, 0x5201)[0])
    print('    after 4102 %.2f s, after 4101 %.2f s' % tuple(r)); check('ACB waits about 0.3 s after 4101', 0.25 < r[1] - r[0] < 0.4)


def working_distance_1F09():
    "1F09, objective for a distance in mm: calculated and kept, nothing is sent"
    r = {}
    for mm in (3, 5, 10, 20, 39, 48, 53, 2, 55):
        m = scene(20); a = ol(m), m.rw(0x400 + 0x1A4), len(m.sent), dict(m.reg[0]); send(m, [0x1F09, mm]); r[mm] = m.rw(0x400 + 0x1A4); print('    %2d mm: %03X -> %03X' % (mm, a[1], r[mm])); r[-mm] = (a[1] == r[mm], len(m.sent) == a[2], m.reg[0] == a[3])
    check('the setting falls from 5 to 48 mm', r[5] > r[10] > r[20] > r[39] > r[48])
    check('outside 3 to 53 mm nothing changes', r[-2][0] and r[-55][0] and not r[-3][0] and not r[-53][0])
    check('nothing is sent and the lens board is not touched', all(r[-mm][1:] == (True, True) for mm in (3, 5, 10, 20, 39, 48, 53)))


def reports_1E07():
    "1E07 00xx starts the 1E87 reports, 01xx stops them"
    m = scene(20); k = len(m.sent); send(m, [0x1E07, 0], s=3); a = [(t, w) for t, w in m.sent[k:] if w[0] == 0x1E87]; send(m, [0x1E07, 0x100]); k = len(m.sent); m.run(seconds=3); b = [w for _, w in m.sent[k:] if w[0] == 0x1E87]
    d = [t for t, w in a if w[1] < 0x100]; print('    %s, every %.2f s. After the stop: %d' % (' '.join('%04X' % w[1] for _, w in a[:2]), d[-1] - d[-2], len(b)))
    check('distance (00dd) and reference (01rr) in turn until 1E07 0100', a[0][1][1] == 0x14 and a[1][1][1] >> 8 == 1 and not b)


def filament_only():
    "4101 after 3E01: only the filament, at the present kV"
    m = scene(20); gun(m); send(m, [0x8800, 0x250], [0x3E01]); s, p, o = command(m, 0x4101); w = heads(o); cl = m.reg[0][5] | (m.reg[0][7] & 15) << 8
    print('    %.0f s, filament %02X, condenser register %03X' % (s, m.fil, cl))
    check('no kV change, no tilt or shift, condenser back', cl == 0x250 and not any(x[0] >> 8 in (0, 0x84, 0x85, 0x86, 0x87) for x in o) and abs(m.fil - 0x92) <= 4)


def false_peak():
    """The picture is brightest at a lower filament setting and darker again at the top of the search. JEOL's patent JPH06223765A describes this for a badly aligned gun. The curve is invented: a plateau plus one peak below it. Where does the filament search end?"""
    r = {}; peak, sat = 0x86, 0x98; ideal = None
    for h in (0, 0.5, 0.9, 1.0, 1.1, 1.2, 1.3, 1.5, 2.0):
        m = scene(20); gun(m); aligned = m.beam
        def beam(m, h=h, aligned=aligned):
            return aligned(m) * (1 + math.exp(-(m.fil - 0x90) / 4)) * (1 / (1 + math.exp(-(m.fil - sat) / 2)) + h * math.exp(-((m.fil - peak) / 5) ** 2))
        m.beam = beam; s, p, _ = command(m, 0x4101); r[h] = m.fil
        print('    lower peak %.1f times as bright as the plateau: filament ends at %02X' % (h, m.fil))
    check('a lower peak that is darker than the plateau does no harm', all(abs(r[h] - r[0]) <= 4 for h in (0.5, 0.9)))
    check('a clearly brighter one ends at C4, near the top of the search', r[1.5] == r[2.0] == 0xC4)


def dead_converter():
    """The A/D converter U58 (MP8775) gives one value for everything, picture and height. Does the program refuse the automatic functions?"""
    r = []
    for v in (0, 0x80, 0xFF):
        m = scene(20); command(m, 0x5201); command(m, 0x5301); m.z = v; m.sp.line = lambda pts, x, v=v: bytes([v]) * (2 * len(pts)); k = len(m.sent); m.run(seconds=1)
        print('    converter stuck at %02X: distance message %s' % (v, ' '.join('%04X' % w[0] for _, w in m.sent[k:] if w[0] >> 8 == 0x3F) or 'none'))
        for name, cmd in (('contrast', 0x5201), ('focus', 0x5301), ('stigmator', 0x5401)):
            eos(m, ol=round(m.sp.ol), sx=0x800, sy=0x800); s, p, o = command(m, cmd); w = heads(o); r.append(w[-1] == cmd + 1)
            print('      %04X %-9s %5.1f s, %3d passes, focus error %+6.1f, stigmators %03X %03X, answers %s' % (cmd, name, s, p, ol(m) - m.sp.ol, m.reg[0][0xD] | (m.reg[0][0xF] & 15) << 8, m.reg[0][0xC] | (m.reg[0][0xE] & 15) << 8, ' '.join('%04X' % x for x in w)))
    check('no refusal and no fault message: every function runs and ends with its xx02', all(r))


def dead_sensor():
    "Four focus runs in a row with the height sensor stuck at 00 or FF, at several magnifications"
    r = {}
    for z in (0, 0xFF):
        for mag in (0x38, 0x41, 0x42, 0x71, 0x72, 0x80):
            m = scene(20, mag=mag); m.z = z; m.run(seconds=1); r[z, mag] = e = [focus(m)[0] for _ in range(4)]; print('    sensor %02X, code %02X (x%d), 20 mm: %s' % (z, mag, magnification(mag), '  '.join('%+.0f' % x for x in e)))
    check('codes 42 to 71: never far beyond the focus, too low at most 4 times in 16 (weak wide search)', all(x < 3 for (z, g), e in r.items() if 0x42 <= g <= 0x71 for x in e) and sum(abs(x) >= 3 for (z, g), e in r.items() if 0x42 <= g <= 0x71 for x in e) <= 4)
    check('below 42 and from 72 up: all but the first end far too high', all(min(e[1:]) > 200 for (z, g), e in r.items() if not 0x42 <= g <= 0x71))


def z_volts(v, offset=130, gain=153):
    "A/D number for a voltage on CD12 pin 3, calculated from sheet 22 (R27, R32, R41, R20 to R26). Offset and gain as in the settings of 2002"
    return max(0, min(255, round(256 * (v - 4.03 * 4.99 / 20 + 4.03 * 5.62 / 9.09 - 4.03 * offset / 256 * 5.62 / 11.3) / (4.03 * gain / 256 * (1 + 499 / 2000)))))


def sensor_wires():
    "Height sensor as a potentiometer on 2 V: voltages for each height, an open wire, and offset 00"
    r = {}
    for mm in (5, 10, 20, 30, 48):
        v = 2 * (1 - mm / 55); m = scene(20); m.z = z_volts(v, 125); m.run(seconds=1); r[mm] = [w[0] & 255 for _, w in m.sent if w[0] >> 8 == 0x3F][-1]
        print('    %2d mm: pin 3 %.2f V, TP3 %+.2f V, code %02X, reported %d mm' % (mm, v, 1.005 - v, m.z, r[mm]))
    check('voltage and program agree within 1 mm', all(abs(r[k] - k) <= 1 for k in r))
    for name, v in (('unplugged, or pin 3 or 5 open: 0 V', 0), ('pin 2 open: 2 V', 2)):
        for mag in (0x38, 0x50, 0x80):
            m = scene(20, mag=mag); m.z = z_volts(v); m.run(seconds=1); d = [w[0] & 255 for _, w in m.sent if w[0] >> 8 == 0x3F][-1]; r[v, mag] = d, [focus(m)[0] for _ in range(3)]
            print('    %s, code %02X, reported %d mm. Focus at magnification %02X: %s' % (name, m.z, d, mag, '  '.join('%+.0f' % x for x in r[v, mag][1])))
    check('0 V counts as no sensor', all(r[0, g][0] == 0 for g in (0x38, 0x50, 0x80)))
    check('2 V is taken for a real distance of 5 mm', all(r[2, g][0] == 5 for g in (0x38, 0x50, 0x80)))
    a = z_volts(1.31) , z_volts(1.31, 0); print('    20 mm with offset 130: %.0f mm. With offset 00: %.0f mm' % tuple(55 - (x - 43) * 0.3235 for x in a))


def sensor_error():
    "Second focus when the height sensor is wrong by a few mm, at three magnifications"
    r = {}
    for mag in (0x50, 0x60, 0x80):
        for mm in (10, 20):
            for x in (-12, -8, -3, 3, 8, 12):
                if mm + x >= 5: m = scene(mm, mag=mag, zerr=x); focus(m); r[mag, mm, x] = focus(m)[0]
            print('    code %02X (x%d), %d mm: %s' % (mag, magnification(mag), mm, '  '.join('%+d mm: %+.0f' % (k[2], v) for k, v in r.items() if k[:2] == (mag, mm))))
    ok = lambda f: all(abs(v) < 3 for k, v in r.items() if f(*k))
    check('3 mm wrong: right at every magnification', ok(lambda g, d, x: abs(x) == 3))
    check('8 mm wrong: right up to code 60', ok(lambda g, d, x: abs(x) == 8 and g <= 0x60))
    check('12 mm wrong: right at code 50, not at 80', ok(lambda g, d, x: g == 0x50) and all(abs(v) > 100 for (g, d, x), v in r.items() if g == 0x80 and abs(x) == 12))


def dead_sensor_backscatter():
    "Focus with COMPO (signal 03) and the height sensor at 00: there is no wide first search"
    r = {}
    for mag in (0x41, 0x50, 0x80):
        m = scene(20, mag=mag); m.signal = 3; m.reg[2].update({0xBD: 0, 0xBF: 8}); eos(m, ol=round(m.sp.ol) + 40); send(m, [0x5C01], [0x5C04], [0x4402], [0x4F83], [0x8800, 0x300]); m.z = 0; m.run(seconds=1); command(m, 0x5201)
        r[mag] = [focus(m)[0] for _ in range(3)]; print('    code %02X (x%d): %s' % (mag, magnification(mag), '  '.join('%+.0f' % x for x in r[mag])))
    check('code 50: not above the focus. 41 and 80: far too high from the first focus on', all(x < 3 for x in r[0x50]) and all(x > 200 for g in (0x41, 0x80) for x in r[g]))


def bias_no_current():
    "1E10 when the load current reading is missing, always 0, or always full"
    r = {}
    for name, f in (('no 62xx', None), ('always 0', 0), ('always FF', 255)):
        m = scene(20)
        def reply(w, m=m, f=f):
            c, x = w[0] >> 8, w[0] & 255
            if c == 0: m.queue += [[0x8000 | x], [0x4702]]
            if c in (2, 3) and len(w) == 1: m.queue += [[w[0] | 0x8000]] + ([[0x6200 | f]] if f is not None else [])
        m.on_send = reply; k = len(m.sent); m.queue.append([0x1E10, 1, 0x0A << 8 | 60]); m.run(until=lambda m: any(w[:2] == [0x1E10, 2] for _, w in m.sent[k:]), seconds=200)
        s = [w for _, w in m.sent[k:]]; b = [w[0] for w in s if len(w) == 1 and w[0] >> 8 in (2, 3)]; r[name] = b, [w for w in s if w[0] == 0x1F01][-1][2:4]; print('    %-9s lowest coarse %02X, lowest fine %s, reported %02X %02X' % (name, min(x & 255 for x in b if x < 0x300), '%02X' % min([x & 255 for x in b if x >= 0x300], default=0xC8), *r[name][1]))
    check('no reading: bias goes down to 00/00 first, then to FF/FF', all(0x200 in r[n][0] and 0x300 in r[n][0] and r[n][1] == [0xFF, 0xFF] for n in ('no 62xx', 'always 0')))
    check('reading always full: the start value is accepted', r['always FF'][1] == [0xFF, 0xC8])


def stigmator_chains():
    "5401 with chain bits 00, 20 (contrast), 10 (focus) and 30 (both), and the zero point 1E04"
    r = {}
    for bits in (0, 0x20, 0x10, 0x30):
        m = scene(20); send(m, *([0x1F06, k << 4 | w, 0x800, 0x800] for k in range(8) for w in range(7))); focus(m); command(m, 0x5201); send(m, [0x5500 | bits]); s, p, o = command(m, 0x5401); w = heads(o); r[bits] = 0x9500 in w, w.count(0x9000), w[-1]; print('    55%02X: %.1f s, contrast sent %s, focus coil sent %d times' % (bits, s, *r[bits][:2]))
    check('contrast only with bit 20, focus only with bit 10, always 5402', [r[b] for b in (0, 0x20, 0x10, 0x30)] == [(False, 0, 0x5402), (True, 0, 0x5402), (False, 2, 0x5402), (True, 2, 0x5402)])
    z = []
    for x in (0x6B7, 0x6B8, 0x734, 0x735): m = scene(48); send(m, [0x8900, x], [0x9000, 0x800], [0x1E04]); z.append(m.rw(0x400 + 0x98E))
    print('    1E04 at objective 6B7, 6B8, 734, 735: zero', *('%+d' % (x - 0x10000 if x > 0x7FFF else x) for x in z))
    check('1E04 is accepted from 6B8 to 734 and stores the distance from 6F3', z == [0, 0x6B8 - 0x6F3 & 0xFFFF, 0x41, 0])


def z_wrong_place():
    "1E14 1401 with the stage at 20 mm, and at 48 mm"
    class M(Machine):
        z = property(lambda s: max(0, min(255, round((43 + (55 - s.mm) / 0.3235 - 128) * s.dacs.get(0x10, 0x99) / 0x99 + 128 + s.dacs.get(0x12, 0x82) - 0x82))), lambda s, v: None); mm = 20
    r = {}
    for mm in (20, 48):
        m = M(); m.mm = mm; m.run(seconds=1); send(m, *STATE, *HT_ON, [0x1E05, 0x82], [0x1E05, 0x199]); k = len(m.sent); m.queue.append([0x1E14, 0x1401])
        m.run(until=lambda m: any(w == [0x1E14, 0x1402] for _, w in m.sent[k:]), seconds=60); r[mm] = [w for _, w in m.sent[k:]]; print('    at %d mm: ' % mm + ' | '.join(' '.join('%04X' % x for x in w) for w in r[mm]))
    check('at 20 mm it finds an offset', any(w[0] == 0x1E85 and 0x60 < w[1] < 0xA0 for w in r[20]))
    check('at 48 mm it stores offset 00 and does not complain', [0x1E85, 0] in r[48] and [0x1E14, 0x1402] in r[48])


def kv_in_a_row():
    "Chain after a kV change (5508): several 80xx, 0.2 s apart, before 4702"
    for n in (1, 2, 3):
        m = scene(20); send(m, [0x5508]); k = len(m.sent)
        for i in range(n): send(m, [0x8000 + (5 if i % 2 else 10)])
        send(m, [0x4702]); m.run(seconds=12); h = [w[0] for _, w in m.sent[k:]]; print('    %d x 80xx: 5F04 sent %d times, 5F02 %d times' % (n, h.count(0x5F04), h.count(0x5F02)))
        check('%d kV changes in a row: the chain runs %d times' % (n, n), h.count(0x5F04) == h.count(0x5F02) == n)


def random_messages():
    "500 random messages of 1 to 5 words, except the commands that start a function. Does the program still answer 6F00, and does focus still run?"
    R = random.Random(5); m = scene(20); lost = 0
    for _ in range(500):
        h = R.choice([x for x in range(256) if x not in (0x1E, 0x41, 0x52, 0x53, 0x54, 0x55, 0x59, 0x5D, 0x5E)]); k = len(m.sent)
        send(m, [h << 8 | R.choice((0, 1, 2, 4, 0x7F, 0x80, 0xFF, R.randrange(256)))] + [R.choice((0, 1, 0x80, 0xFF, 0x8000, 0xFFFF, R.randrange(65536))) for _ in range(R.randrange(5))], [0x6F00], s=0.01)
        m.run(until=lambda m: any(w[0] >> 8 == 0xEF for _, w in m.sent[k:]), seconds=5); lost += not any(w[0] >> 8 == 0xEF for _, w in m.sent[k:])
    send(m, [0x5900], *STATE, *HT_ON); a = command(m, 0x5301, seconds=60); print('    %d of 500 without an answer. 5301 afterwards: %.1f s, %s' % (lost, a[0], ' '.join('%04X' % w[0] for w in a[2])))
    check('every message is survived', lost == 0); check('focus still runs', any(w[0] == 0x5304 for w in a[2]) and any(w[0] == 0x5302 for w in a[2]))


def photo_chain():
    "5E0x runs what bits 01 and 02 of 55xx say. Its own number is not used"
    for pre, want in ((0x5500, 0), (0x5501, 1), (0x5502, 2), (0x5503, 3)):
        r = []
        for cmd in (0x5E01, 0x5E02):
            m = scene(20); focus(m); send(m, [pre]); k = len(m.sent); m.queue.append([cmd]); m.run(until=lambda m: any(w[0] == 0x5E02 for _, w in m.sent[k:]), seconds=60)
            h = [w[0] for _, w in m.sent[k:]]; r.append((0x9000 in h) + 2 * (0x9500 in h)); print('    %04X, then %04X: %s' % (pre, cmd, ' '.join('%04X' % x for x in h)))
        check('%04X: %s, for 5E01 and 5E02' % (pre, ('nothing', 'focus', 'contrast and brightness', 'both')[want]), r == [want, want])


def stig_with_focus():
    "Stigmator with focus (5510) before and after the PC has loaded the stigmator table (1F06). Right: 820/7E0"
    r = []
    for table in (0, 1):
        m = scene(20, stig=(0x820, 0x7E0))
        if table: send(m, *([0x1F06, k << 4 | w, 0x800, 0x800] for k in range(8) for w in range(7)))
        focus(m); command(m, 0x5201); send(m, [0x5510]); command(m, 0x5401); r.append((m.dac(0, 0xD, 0), m.dac(0, 0xC, 0), m.sp.error(m))); print('    table %s: stigmator %03X/%03X, focus error %.0f' % (('empty', 'loaded')[table], *r[-1]))
    check('table empty: stigmator and focus wrong', abs(r[0][2]) > 20 and r[0][:2] != (0x820, 0x7E0)); check('table loaded: both right', r[1][:2] == (0x820, 0x7E0) and abs(r[1][2]) < 3)


def level_messages():
    "Messages that ask for a full focus search by setting the level to 0. Does the next focus do one?"
    def levels(*w):
        m = scene(20); focus(m); focus(m); r = [focus(m)[2]]; send(m, *w); r.append(focus(m)[2]); print('    %-22s level before %d, after %d' % (' '.join('%04X' % x[0] for x in w) or 'nothing', *r)); return r
    r = [levels(*w) for w in ((), [[0x4004]], [[0x4402]], [[0x4801]], [[0x4F80]], [[0x800A], [0x4702]], [[0x8009], [0x4702]])]
    check('without a message: level 3, then 2', r[0] == [3, 2])
    check('HT, vacuum, lens reset, detector, same kV: level 3, not 0', all(x == [3, 3] for x in r[1:6]))
    check('a different kV: level 0, the full search', r[6] == [3, 0])


def magnifications():
    "Focus error of the first (wide), second (full) and third (fine) search, at magnification codes 18 to 87"
    r = {}
    for mag in (0x18, 0x41, 0x60, 0x72, 0x80, 0x87):
        for mm in (10, 20):
            m = scene(mm, mag=mag); e = [focus(m)[0] for _ in range(3)]; r[mag, mm] = e; print('    code %02X (x%d), %d mm: %s' % (mag, magnification(mag), mm, '  '.join('%+.1f' % x for x in e)))
    check('codes 41 to 80: second and third search within 2', all(abs(x) < 2 for (g, d), e in r.items() if 0x41 <= g <= 0x80 for x in e[1:]))
    check('the first search is far off at 10 mm and code 72 or more', all(abs(r[g, 10][0]) > 500 for g in (0x72, 0x80, 0x87)))
    check('x300,000 at 10 mm: never right', all(abs(x) > 100 for x in r[0x87, 10]))


def reports():
    "Exposure marker (66cc bb00 in scan mode 0), its scale 1E0C, and the measurement 1E0F"
    m = scene(20); command(m, 0x5201); r = {}
    def ask(*w, s=1.7): k = len(m.sent); send(m, *w, s=s); o = [x for _, x in m.sent[k:]]; print('    %s: %s' % (' '.join('%04X' % x for x in w[-1]), ' | '.join(' '.join('%04X' % x for x in y) for y in o) or 'nothing')); return o
    a = ask([0x4B80]); b = ask([0x1E0C, 0x02FF]); c = ask([0x4B81]); d = ask([0x1E0F, 0], s=3)
    check('reports only in scan mode 0', any(x[0] >> 8 == 0x66 for x in a) and not any(x[0] >> 8 == 0x66 for x in c[1:]))
    check('1E0C is confirmed with 1E8C', [0x1E8C, 0x02FF] in b)
    check('1E8F: contrast about 30, average about 80', any(x[0] == 0x1E8F and 0x28 < x[1] >> 8 < 0x3C and 0x70 < x[1] & 255 < 0x90 for x in d))


def weak_backscatter():
    "ACB on a backscatter picture that is too weak for the target. The gain relays are not modelled"
    def low(m, n): old = m.sp.line; m.sp.line = lambda p, dc: bytearray(max(0, b - n) for b in old(p, dc))
    r = {}
    for sig, name in ((3, 'COMPO'), (2, 'TOPO')):
        for ref in (0x90, 0x80):
            m = scene(20); m.signal = sig; m.beam = lambda m: 0.1; low(m, 0x90 - ref); send(m, [0x5C01], [0x4F80 | sig], [0x8800, 0x250]); command(m, 0x5201)
            r[sig, ref] = m.dac(2, 0xAC, 0), m.reg[2].get(0xB0, 0) & 7; print('    %s, A/D rests at %02X: gain ends at %03X with relays %d' % (name, ref, *r[sig, ref]))
    check('COMPO ends at gain F40, TOPO at 800, both with relays 3', all(r[3, x] == (0xF40, 3) and r[2, x] == (0x800, 3) for x in (0x90, 0x80)))


def relay_step_back():
    "TOPO and COMPO: enough contrast already at the first gain with relays 1, but never with relays 5"
    r = {}
    for sig, name in ((3, 'COMPO'), (2, 'TOPO')):
        for first in (True, False):
            m = scene(20); m.signal = sig; m.reg[2].update({0xBD: 0, 0xBF: 8}); log = []
            def line(p, dc, m=m, first=first, log=log):
                k, g = m.reg[2].get(0xB0, 0) & 7, m.dac(2, 0xAC, 0); log.append(k); big = k == 1 and (first or g > 0x400) or k == 3
                return bytearray(0x80 + ((i % 32 < 16) * 90 - 45 if big else 0) for i in range(2 * len(p)))
            m.sp.line = line; send(m, [0x5C01], [0x5C04], [0x4402], [0x4F80 | sig], [0x8800, 0x300]); command(m, 0x5201); r[sig, first] = m.reg[2].get(0xB0, 0) & 7, m.dac(2, 0xAC, 0); print('    %s, contrast %s: ends with relays %d, gain %03X' % (name, 'at the first gain with relays 1' if first else 'with relays 1 above 400', *r[sig, first]))
    check('enough at the first gain: back to relays 5, gain DFF', all(r[s, True] == (5, 0xDFF) for s in (2, 3)))
    check('enough later: relays 1 stay', all(r[s, False][0] == 1 and r[s, False][1] >= 0x400 for s in (2, 3)))


def flat_picture():
    "5201 on a picture without any detail, black (A/D FF) or white (A/D 00): time, result, and which searches run"
    import csv
    from unicorn import UC_HOOK_CODE
    a = {r['name']: int(r['address'], 16) for r in csv.DictReader(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'listings', 'routines.tsv')), delimiter='\t')}
    names = [n for n in a if n.startswith('step_') and 'bright' in n]; r = {}
    for sig in (0, 2, 3):
        for val in (0xFF, 0):
            m = scene(20); m.signal = sig; n = []
            if sig: m.reg[2].update({0xBD: 0, 0xBF: 8})
            m.sp.line = lambda p, dc, f=m.sp.line, val=val: bytearray([val]) * len(f(p, dc))
            for x in names: m.u.hook_add(UC_HOOK_CODE, lambda u, ad, s, x, n=n: n.append(x), x, a[x], a[x])
            send(m, [0x5C01], [0x5C04], [0x4402], [0x4F80 | sig], [0x8800, 0x300]); s, p, o = command(m, 0x5201); r[sig, val] = s, n, 0x5204 in heads(o) and heads(o)[-1] == 0x5202
            print('    signal %02X, A/D %02X: %.0f s, %d passes, %s. Step search for brightness: %s' % (sig, val, s, p, ' '.join('%04X %03X' % tuple(w[:2]) for w in o if len(w) > 1 and w[0] >> 8 in (0x95, 0x96, 0x98)), ', '.join(n) or 'none'))
    check('always reported as finished', all(x[2] for x in r.values())); check('SEI: the step search runs only on the white picture', bool(r[0, 0][1]) and not r[0, 0xFF][1])
    check('TOPO: the step search never runs', not r[2, 0][1] and not r[2, 0xFF][1])
    check('COMPO takes more than 50 s', min(r[3, 0][0], r[3, 0xFF][0]) > 50)


def stig_follows():
    "Stigmators during focus, with a table that rises by 20 for each distance column (X up, Y down)"
    table = [[0x1F06, k << 4 | w, 0x800 + 0x20 * w, 0x800 - 0x20 * w] for k in range(8) for w in range(7)]; r = {}
    for off in (0, 0x30):
        for mm in (10, 25, 40):
            m = scene(mm); send(m, *table, [0x800A], [0x8900, 0x9A0], [0x8A00, 0x860 + off], [0x8B00, 0x7A0]); focus(m); focus(m)
            r[off, mm] = m.dac(0, 0xD, 0), m.dac(0, 0xC, 0); print('    user correction %02X, %d mm: stigmators end at %03X/%03X' % (off, mm, *r[off, mm]))
    check('stigmators follow the distance', r[0, 10][0] < r[0, 25][0] < r[0, 40][0] and r[0, 10][1] > r[0, 25][1] > r[0, 40][1])
    # the table part cancels in X + Y, whatever distance the program found
    check('the correction of the user stays', all(abs(sum(r[o, d]) - 0x1000 - o) <= 2 for o, d in r))
    r = []
    for late in (0, 1):
        m = scene(20); new = [[0x8A00, 0x800], [0x8B00, 0x800]]; send(m, *([0x1F06, k << 4 | w, 0x800, 0x800] for k in range(8) for w in range(7)), *([[0x800A]] + new if late else new + [[0x800A]])); focus(m)
        r.append((m.dac(0, 0xD, 0), m.dac(0, 0xC, 0))); print('    first table, then 8A and 8B %s the kV: stigmators %03X/%03X after focus' % (('before', 'after')[late], *r[-1]))
    check('right only if EOS reports 8A and 8B after the kV', r[0] != (0x800, 0x800) and r[1] == (0x800, 0x800))
    table = [[0x1F06, k << 4 | w, 0x800, 0x800] for k in range(8) for w in range(7)]; o, x, y = [0x8900, 0x95F], [0x8A00, 0x800], [0x8B00, 0x800]; r = []
    for name, new in (('8A 8B', [x, y]), ('8A 8B, then lens 89', [x, y, o]), ('lens 89, then 8A 8B', [o, x, y])):
        m = scene(20); focus(m); send(m, *table, *new); e = focus(m)[0], focus(m)[0]; r.append(max(map(abs, e))); print('    table loaded after a good focus, then %-20s focus errors %.1f and %.1f' % (name + ':', *e))
    check('focus is right only with a lens report first, then 8A and 8B', r[0] > 50 and r[1] > 50 and r[2] < 5)


def distances_and_kv():
    "Focus error of the second (full) and third (fine) search at many kV codes, and with a dead height sensor"
    e = []
    for kv in (0, 0xA, 0x19, 0x20, 0x2A, 0x36):
        for mm in (8, 20, 45):
            m = scene(mm, kv=kv); focus(m); e += [focus(m)[0], focus(m)[0]]; print('    kV code %02X, %d mm: %+.1f  %+.1f' % (kv, mm, *e[-2:]))
    check('right at every kV and distance', all(abs(x) < 3 for x in e)); e = []
    for z in (0, 0xFF):
        for mm in (10, 45):
            m = scene(mm); m.z = z; m.run(seconds=1); focus(m); e.append(focus(m)[0]); print('    code 50, sensor stuck at %02X, %d mm: %+.1f' % (z, mm, e[-1]))
    check('sensor stuck at 00 or FF, code 50: focus still right', all(abs(x) < 3 for x in e))
    m = scene(10); m.z = 0x43; m.run(seconds=1); focus(m); x = focus(m)[0]; print('    sensor says 55 mm, real 10 mm: %+.1f' % x); check('sensor plausible but wrong: focus far off', abs(x) > 300)


def service_searches():
    "1E12 (narrow focus sweep), 1E14 3001 (check of the Z sensor) and 1E16 (stigmator Y wobble)"
    def run(m):
        k = len(m.sent); m.queue.append([0x1E12, 1]); m.run(until=lambda m: any(x[0] == 0x5302 for _, x in m.sent[k:]), seconds=90)
        w = [x[0] for _, x in m.sent[k:]]; return m.sp.error(m), w
    e = []
    for mm in (10, 25, 45): x, w = run(scene(mm)); e.append(x); print('    1E12 at %d mm: error %+.1f' % (mm, x))
    print('    words of 1E12: ' + ' '.join('%04X' % x for x in w)); check('1E12 finds the focus', all(abs(x) < 3 for x in e)); check('sends 8900 and 8901, no 1F01', 0x8900 in w and 0x8901 in w and 0x1F01 not in w)
    m = scene(20); m.z = z_code(30); m.run(seconds=1); x, w = run(m); print('    1E12, sensor says 30 mm, real 20 mm: error %+.1f' % x); check('missed when the expected setting is more than C0 off', abs(x) > 3)
    m = scene(20); k = len(m.sent); send(m, [0x1E14, 0x3001], s=15); w = [x for _, x in m.sent[k:]]; check('1E14 3001 only answers 3004 and 3002', w == [[0x1E14, 0x3004], [0x1E14, 0x3002]])
    m = scene(20); eos(m, sy=0x7C0); k = len(m.sent); send(m, [0x1E16, 1], s=5); send(m, [0x1E16, 0], s=4); w = [x[1] for _, x in m.sent[k:] if x[0] == 0x0B00]
    print('    1E16: %03X to %03X, stops at %03X' % (min(w), max(w), w[-1])); check('1E16 swings 2F4 to both sides and stops where it began', (min(w), max(w), w[-1]) == (0x7C0 - 0x2F4, 0x7C0 + 0x2F4, 0x7C0))


def raster():
    "What the V50 writes to the scan drive (group 1) and the scan generator (group 3) during focus, with empty and with loaded tables"
    tables = [[0x1E00 | t, r << 8 | x] for t, x in ((0, 0x11), (1, 0x22), (2, 0x33), (3, 0x44)) for r in range(4)] + [[0x1E00 | t, row << 12 | r << 8 | x >> 8, (x & 255) << 8] for t, x in ((8, 0x155), (9, 0x266), (10, 0x377), (11, 0x488)) for row in range(6) for r in range(4)]
    keys = [(1, k) for k in (0x40, 0x41, 0x50, 0x54, 0x55, 0x58, 0x59, 0x74, 0x75)] + [(3, k) for k in (0x80, 0x8C, 0x8D, 0x90, 0x91, 0x94, 0x95)]; r = []
    for name, t, mag in (('empty', [], 0x50), ('loaded', tables, 0x50), ('loaded, x100', tables, 0x18)):
        m = scene(20, mag=mag); send(m, *t); m.reg[1].clear(); m.reg[3].clear(); command(m, 0x5301); d = {k: m.reg[k[0]].get(k[1]) for k in keys}; r.append(d)
        print('    tables %s, magnification code %02X: ' % (name, mag) + ' '.join('%s%02X=%s' % ('CF ' if g == 1 else 'CH ', k, '--' if x is None else '%02X' % x) for (g, k), x in d.items()))
        s = [k for k in (0x44, 0x45) if k in m.reg[1]] + [k for k in (0x98, 0x99, 0x9C, 0x9D) if k in m.reg[3]]
    check('all of them are written, image shift and rotation are not', all(None not in d.values() for d in r) and not s)
    check('empty tables give 00', all(r[0][1, k] == 0 for k in (0x54, 0x55, 0x58, 0x59, 0x74, 0x75)) and all(r[0][3, k] == 0 for k in (0x8C, 0x8D, 0x90, 0x91)))
    check('the tables of the PC arrive in the registers', {r[1][1, k] for k in (0x54, 0x55, 0x58, 0x59)} == {0x11, 0x22, 0x33, 0x44} and {r[1][3, k] for k in (0x8C, 0x8D, 0x90, 0x91)} == {0x55, 0x66, 0x77, 0x88})
    check('range and size follow the magnification', r[1][1, 0x50] != r[2][1, 0x50] and r[1][1, 0x40] != r[2][1, 0x40])


# ---- faults in the video and scan path

def faults():
    "Faults of the scan pattern chips, the scan and the video input. Right values: focus 0, stigmator 860/7A0"
    def wrap(m, g): old = m.sp.line; m.sp.line = lambda p, dc: bytearray(g(b) for b in old(p, dc))
    def flat(m): m.tabv = m.tabh = b'\x80' * 32768
    F = [('none', lambda m: None), ('U65 reads all FF', lambda m: setattr(m, 'tabv', b'\xff' * 32768)), ('U75 reads all FF', lambda m: setattr(m, 'tabh', b'\xff' * 32768)),
         ('U65 and U75 swapped', lambda m: (setattr(m, 'x', m.tabv), setattr(m, 'tabv', m.tabh), setattr(m, 'tabh', m.x))), ('beam does not follow the pattern', flat),
         ('no video, constant input', lambda m: wrap(m, lambda b: 0x8E)), ('video weak by half', lambda m: wrap(m, lambda b: int(0x8E + (b - 0x8E) / 2))), ('A/D bit 5 always 0', lambda m: wrap(m, lambda b: b & ~0x20))]
    r = {}
    for n, f in F:
        m = scene(20, stig=(0x860, 0x7A0)); eos(m, sx=0x860, sy=0x7A0, ol=round(m.sp.ol)); f(m); send(m, *CAL); a = command(m, 0x5201); v = (~m.reg[2][0xA8] & 15) << 8 | ~m.reg[2][0xA4] & 255, m.dac(2, 0xAD, 0)
        e = [focus(m)[0] for _ in range(2)]; command(m, 0x5401); s = m.dac(0, 0xD, 0), m.dac(0, 0xC, 0); r[n] = e, s, a, v
        print('    %-33s 5201 %.1f s, contrast %03X, brightness %03X. Focus error %.0f, then %.0f. Stigmator %03X/%03X' % (n, a[0], *v, *e, *s))
    check('one bad scan chip: second focus and stigmator still right on this sample', all(abs(r[n][0][1]) < 3 and r[n][1] == (0x860, 0x7A0) for n in ('U65 reads all FF', 'U75 reads all FF', 'U65 and U75 swapped')))
    check('no scan: focus is wrong', abs(r['beam does not follow the pattern'][0][1]) > 50)
    check('no video: contrast and brightness at their ends, stigmator off the grid', r['no video, constant input'][3][0] > 0xFD0 and r['no video, constant input'][3][1] > 0xFD0 and abs(r['no video, constant input'][1][1] - 0x800) > 0xA0)


class Direct:
    """Runs single routines of the program, instruction by instruction, and the bus byte by byte."""
    def __init__(d, m):
        import csv, unicorn.x86_const as x
        from board import TX, TX_READ, TX_WRITE
        L = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'listings'); rows = lambda f: csv.DictReader(open(os.path.join(L, f)), delimiter='\t')
        d.m, d.u, d.x, d.TX, d.RD, d.WR = m, m.u, x, TX, TX_READ, TX_WRITE
        d.at = {r['name']: (int(r['address'], 16), int(r['seg:off'].split(':')[1], 16)) for r in rows('routines.tsv')}
        d.var = {r['name']: 0x400 + int(r['offset'], 16) for r in rows('variables.tsv') if len(r['offset']) == 4}
    def pc(d): return (d.u.reg_read(d.x.UC_X86_REG_CS) << 4) + d.u.reg_read(d.x.UC_X86_REG_IP)
    def go(d, n=0): d.u.emu_start(d.pc(), 0x7F00, 0, n); return d.pc() == 0x7F00
    def call(d, words):
        a, off = d.at['send_%d_word%s' % (len(words), 's' * (len(words) > 1))]; sp = d.u.reg_read(d.x.UC_X86_REG_SP) - 4 - 2 * len(words)
        d.u.mem_write((d.u.reg_read(d.x.UC_X86_REG_SS) << 4) + sp, struct.pack('<%dH' % (2 + len(words)), 0x7F00, 0, *words))
        for r, v in (('SP', sp), ('CS', a - off >> 4), ('IP', off)): d.u.reg_write(getattr(d.x, 'UC_X86_REG_' + r), v)
    def save(d): return d.u.context_save(), bytes(d.u.mem_read(0, 0x10000)), (d.m.sermask, d.m.dirs, d.m.rxbyte, d.m.bus)
    def back(d, s): d.u.context_restore(s[0]); d.u.mem_write(0, s[1]); d.m.sermask, d.m.dirs, d.m.rxbyte, d.m.bus = s[2]
    def due(d):
        for v in ('report_ticks_4B', 'report_ticks_1E07'): d.u.mem_write(d.var[v], bytes(2))
    def log_in(d):
        for b in (None, None, None, 0xFA, 0xFB, 0x21, 0xFD, 0x20, 0x21, 0x24, 0xFE, 0x00): d.m.serial_in(b)
    def turn(d):
        """The board gets its turn, and its message is accepted. Returns the message, or None."""
        a = d.m.serial_in(0x21)
        for i in range(300):
            x = d.m.serial_in(None); a += x
            if not x and i > 2: break
        if a[:1] == [0xF1]: d.m.serial_in(0x00)
        for i in range(12): d.m.serial_in(None)                 # it hands on the turn and waits for the next board
        if a[:1] != [0xF1]: return None
        a = a[1:]; a = a[1:] if a[0] == 0 and len(a) > 1 and a[1] else a; return a[1:1 + a[0]]
    def ring(d):
        p, e, r = d.m.rb(d.RD), d.m.rb(d.WR), []
        while p != e and len(r) < 9: n = d.m.rb(d.TX + p); r.append([d.m.rb(d.TX + (p + 1 + i) % 128) for i in range(n)]); p = (p + 1 + n) % 128
        return r if p == e else None


def send_race():
    "A timed report comes while the main program is putting another message in the send queue"
    m = scene(20); send(m, [0x4B80], s=1); d = Direct(m); d.log_in(); start = d.save(); by = lambda w: [b for x in w for b in (x >> 8, x & 255)]; res = {}
    for words in ([0x5202], [0x9500, 0x0ABC], [0x1F01, 0x0A, 0xFF, 0xC8]):
        n, c, broken = 0, {'both good': 0, 'one lost or mixed': 0, 'QUEUE BROKEN': 0}, []
        while True:
            m.bus = False; d.due(); m.u.mem_write(d.RD, bytes([5])); m.u.mem_write(d.WR, bytes([5])); d.call(words); end = False
            for _ in range(n):
                end = d.go(1)
                if end: break
            m.interrupt(0xFA)
            if not end: d.go(100000)
            r = d.ring(); k = 'both good' if r and len(r) == 2 and by(words) in r and any(x[:1] == [0x66] for x in r) else 'one lost or mixed' if r and all(len(x) in (4, 2 * len(words)) for x in r) else 'QUEUE BROKEN'
            c[k] += 1
            if k == 'QUEUE BROKEN': broken.append(n)
            d.back(start); n += 1
            if end: break
        res[len(words)] = c, broken; print('    message of %d bytes, %d moments: ' % (2 * len(words), n) + ', '.join('%s %d' % x for x in c.items() if x[1]))
    good, stuck, tried = {}, 0, 0
    for name, n in [('control', 0)] + [('broken', b) for b in res[1][1][::20]]:
        for gap in (3, 20):
            m.bus = False; d.due(); d.call([0x5202]); d.go(n) if n else 0; m.interrupt(0xFA); d.go(100000); ok = []
            for t in range(400):
                if t % gap == 2: d.call([0x5D00]); d.go(100000)
                a = d.turn()
                if t % gap == 2: ok.append(a == [0x5D, 0])
            r = m.rb(d.RD); stuck += name == 'broken' and r != m.rb(d.WR) and m.rb(d.TX + r) == 0xFF; tried += name == 'broken'; good.setdefault((name, gap), []).append(sum(ok[-6:])); d.back(start)
    for (name, gap), v in good.items(): print('    %-8s a test message every %d turns, 400 turns: of the last 6, arrived right %s' % (name, gap, ' '.join(map(str, v))))
    print('    standing still at a length byte FF: %d of %d broken queues. How often this happens: auto_stuck.py' % (stuck, tried))
    check('a 4-byte message keeps the queue whole, 2 and 8 bytes can break it', not res[2][1] and res[1][1] and res[4][1])
    check('the control receives all, and these broken queues find their place again', all(min(v) == 6 for v in good.values()))


def report_queue_full():
    "A timed report comes while the send queue is full, because the bus is silent"
    r = {}
    for name, vec, on in (('4B80 report', 0xFA, [0x4B80]), ('1E07 0000 report', 0xF8, [0x1E07, 0]), ('1E15 wobble', 0xF8, [0x1E15, 1]), ('1E16 wobble', 0xF8, [0x1E16, 1])):
        m = scene(20); eos(m, sx=0x840, sy=0x840); send(m, on, s=1); d = Direct(m); m.bus = False; k = -1
        while k != m.rb(d.WR): k = m.rb(d.WR); d.call([0x5202]); d.go(3000)
        d.due(); m.u.mem_write(d.var['timeout_left'], bytes(2)); g = lambda: [m.u.reg_read(getattr(d.x, 'UC_X86_REG_' + x)) for x in ('AX', 'BX', 'CX', 'DX', 'SI', 'DI', 'BP', 'DS', 'ES')]
        d.u.reg_write(d.x.UC_X86_REG_CS, 0); d.u.reg_write(d.x.UC_X86_REG_IP, 0x7F00); a = g(); m._irq(vec); r[name] = d.go(300000); same = a == g()
        print('    %-17s %s' % (name, 'returns, the report is dropped, registers %s' % ('kept' if same else 'CHANGED') if r[name] else 'never returns: waits in the interrupt for room'))
    check('every report is dropped, no hang', all(r.values()))


def chain_signals():
    "Focus and stigmator with extra steps (55xx bits 80, 20, 30) on every kind of signal"
    e = {}; end = []
    for sig in (0, 1, 2, 3, 4, 7, 0x0C, 0x15, 5):
        for bits, cmd in ((0, 0x5301), (0x80, 0x5301), (0, 0x5401), (0x20, 0x5401), (0x30, 0x5401)):
            m = scene(20); m.signal = sig; m.reg[2].update({0xBD: 0, 0xBF: 8, 0xBC: 0}); send(m, *([0x1F06, k << 4 | w, 0x800, 0x800] for k in range(8) for w in range(7))); eos(m, ol=round(m.sp.ol)); eos(m, sx=0x800, sy=0x800)
            if sig: send(m, *([[0x5C00]] if sig == 0x0C else [[0x5C01], [0x5C04]]), [0x4404 if sig == 0x0C else 0x4402], [0x4F80 | sig], [0x8800, 0x300])
            command(m, 0x5201); send(m, [0x5500 | bits]); eos(m, ol=round(m.sp.ol)); s, p, o = command(m, cmd); a = picture(m); w = heads(o); end.append(w[-1] == cmd + 1)
            e[sig, bits, cmd] = ol(m) - m.sp.ol, s, p, m.dac(2, 0xAC, 0)
            print('    signal %02X, 55%02X, %04X: %5.1f s, %3d passes, focus error %5.1f, picture average %3.0f swing %3.0f, relays %d, gain %03X' % (sig, bits, cmd, s, p, ol(m) - m.sp.ol, *a, m.reg[2].get(0xB0, 0) & 7, m.dac(2, 0xAC, 0)))
    check('every chain ends with its xx02', all(end))
    check('focus with contrast is as good as focus alone', all(abs(e[k, 0x80, 0x5301][0]) < 5 for k in (0, 1, 2, 3, 4, 7, 0x0C, 0x15, 5) if k != 5))
    check('signal 05 does nothing, except a fine coil search with bit 10', all((v[2] > 5) == (k[1] == 0x30) for k, v in e.items() if k[0] == 5))


ALL = [focus_distances, focus_levels, sensor_mismatch, first_focus, focus_samples, focus_before_stigmator, stig_grid, stig_magnifications, stig_2002, acb_samples, acb_targets, bei_brightness, weak_backscatter, relay_step_back, flat_picture, signals, idle, lvse_clock,
       gun_positions, gun_stop, gun_no_picture, lost_state, lost_command, no_state, kv_in_a_row, random_messages, photo_chain, stig_with_focus, stig_follows, distances_and_kv, level_messages, magnifications, reports, wobble, service_searches, raster, scan_lines, bias, bias_stop, acb_after_gun, working_distance_1F09, reports_1E07, filament_only, false_peak, dead_sensor, dead_converter, sensor_error, sensor_wires, dead_sensor_backscatter, bias_no_current, stigmator_chains, chain_signals, z_wrong_place, send_race, report_queue_full, faults]

if __name__ == '__main__':
    pick = [f for f in ALL if not sys.argv[1:] or f.__name__ in sys.argv[1:]]
    for f in pick:
        print('%s: %s' % (f.__name__, f.__doc__), flush=True)
        try: f()
        except Exception: traceback.print_exc(file=sys.stdout); bad.append(f.__name__)
    print('\n%d tests, %s' % (len(pick), 'all checks pass' if not bad else 'FAILED: ' + '; '.join(bad)))
    sys.exit(bool(bad))
