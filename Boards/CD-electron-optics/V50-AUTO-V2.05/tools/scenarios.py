#!/usr/bin/env python3
"""Runs the V50-AUTO V2.05 program through normal and failing auto functions and checks the result.

  python3 -B scenarios.py [NAME ...]        all scenarios, or only the named ones

The program is real. The sample, the optics and the detector are invented (see board.py), so
"finds the focus" means that the search logic works, not that it is this good on a microscope.
Times are estimates.
"""
import math, sys, traceback
from board import Machine, Specimen

KV20 = 0x0A                              # kV code: 0-27 = 30-3 kV, 28-54 = 2.9-0.3 kV
STATE = [[0x8000 | KV20], [0x8D50], [0x8A00, 0x800], [0x8B00, 0x800], [0x8900, 0x800], [0x8901, 0x800],
         [0x9000, 0x800], [0x8800, 0x300], [0x9500, 0x800], [0x9600, 0x800], [0x4702], [0x4F00], [0x4B01]]
CAL = [[0x1E06, 0x0099], [0x1E06, 0x018E]]          # video ADC offset and gain. Measures the reference
HT_ON = [[0x4004]]
bad = []


def check(text, ok):
    print('    %s  %s' % ('PASS' if ok else 'FAIL', text))
    if not ok: bad.append(text)


def ready(cal=True, ht=True, **k):
    m = Machine(**k); m.run(seconds=1)
    m.reg[2].update({0xA4: 0xFF, 0xA8: 0xF7})       # EOS has set the PMT for contrast 800
    m.queue += STATE + (CAL if cal else []) + (HT_ON if ht else [])
    m.run(until=lambda m: not m.queue, seconds=5); m.run(seconds=0.2)
    return m


def go(m, words, end, seconds=300, show=24):
    """Send messages, wait for the word END, print the timeline. Returns the words sent."""
    k, t0, p = len(m.sent), m.t, m.passes
    m.queue += words
    r = m.run(until=lambda m: any(x[0] == end for _, x in m.sent[k:]), seconds=seconds)
    out = m.sent[k:]
    print('    in: ' + ', '.join(' '.join('%04X' % w for w in q) for q in words))
    rows = out if len(out) <= show else out[:show // 2] + [None] + out[-show // 2:]
    for o in rows:
        print('    ...' if o is None else '    %7.2f s  %s' % (o[0] - t0, ' '.join('%04X' % w for w in o[1])))
    print('    %s after %.1f s, %d passes' % (r, m.t - t0, m.passes - p))
    return [w for _, w in out]


def ol(m): return m.dac(0, 4, 0) + (m.dac(0, 8, 0x800) - 0x800) / 25
def heads(o): return [w[0] for w in o]


def version():
    "6F00 asks for the version"
    m = ready(); check('EF21 0200 0502 0805', [0xEF21, 0x0200, 0x0502, 0x0805] in go(m, [[0x6F00]], 0xEF21))


def acb():
    "5201, automatic contrast and brightness"
    m = ready(); o = heads(go(m, [[0x5201]], 0x5202))
    check('asks for the bus, starts, returns it, ends', [x for x in o if x >> 8 in (0x5D, 0x52)] == [0x5D01, 0x5204, 0x5D00, 0x5202])
    check('reports contrast and brightness', 0x9500 in o and 0x9600 in o)


def afd():
    "5301 twice: the first focus after power-up, then a normal one"
    m = ready(); o = heads(go(m, [[0x5301]], 0x5302))
    print('    best focus A80, found %03X' % round(ol(m)))
    check('first focus within 4 counts', abs(ol(m) - 0xA80) <= 4)
    check('first focus sends 8900 but not 9000', 0x8900 in o and 0x9000 not in o)
    o = heads(go(m, [[0x5301]], 0x5302))
    print('    found %03X' % round(ol(m)))
    check('second focus within 10 counts', abs(ol(m) - 0xA80) <= 10)
    check('second focus sends 9000 and 8900', 0x8900 in o and 0x9000 in o)


def asd():
    "5401, automatic stigmator"
    m = ready(specimen=Specimen(ol=0x800)); go(m, [[0x5401]], 0x5402)
    x, y = m.dac(0, 0xD, 0), m.dac(0, 0xC, 0)
    print('    best 840/7C0, found %03X/%03X' % (x, y))
    check('within one grid step (40)', abs(x - 0x840) <= 0x40 and abs(y - 0x7C0) <= 0x40)


def asd_own_start():
    "5401 with the stigmators set far away by hand"
    m = ready(specimen=Specimen(ol=0x800, stig=(0x400, 0x400)))
    m.queue += [[0x8A00, 0x400], [0x8B00, 0x400]]; m.run(seconds=0.2); go(m, [[0x5401]], 0x5402)
    x, y = m.dac(0, 0xD, 0), m.dac(0, 0xC, 0); print('    best and starting point 400/400, set to %03X/%03X' % (x, y))
    check('ignores the present setting, stays within A0 of the stored default (800)', abs(x - 0x800) <= 0xA0 and abs(y - 0x800) <= 0xA0)


def asd_no_signal():
    "5401 with a perfectly constant video signal"
    m = ready(specimen=Specimen(texture=0)); o = go(m, [[0x5401]], 0x5402)
    v = [w for w in o if w[0] in (0x8A00, 0x8B00)]
    check('sends stigmator values that are not on the grid, no error', len(v) == 2 and any(abs(w[1] - 0x800) > 0xA0 for w in v))


def acb_around_focus():
    "5580 then 5301: contrast and brightness before and after focus"
    m = ready(); o = heads(go(m, [[0x5580], [0x5301]], 0x5302)); check('contrast sent', 0x9500 in o or 0x9600 in o)


def after_kv():
    "550C: focus and contrast by itself after a kV change"
    m = ready(); go(m, [[0x550C]], 0, seconds=1)
    m.queue += [[0x4704]]
    o = heads(go(m, [[0x8005], [0x4702]], 0x5F02)); check('5F04 then 5F02', o.index(0x5F04) < o.index(0x5F02))


def gun_host(m):
    """HT and EOS answers for the auto gun, and an invented gun: best tilt 98/70, shift 88/78."""
    m.fil = 0xC8; m.kv = KV20; m.kvs = []; m.fils = []
    def reply(w):
        c, v = w[0] >> 8, w[0] & 255
        if c == 0: m.kv = v; m.kvs.append(v); m.queue += [[0x8000 | v], [0x4702]]
        if c == 1: m.fil = v; m.fils.append(v); m.queue.append([0x8100 | v])
        if 0x84 <= c <= 0x87: m.queue.append(w)
    def beam(m):
        g = lambda a: m.reg[0].get(a, 0x80)
        t = ((g(0x31) - 0x98) ** 2 + (g(0x35) - 0x70) ** 2) / 1800
        s = ((g(0x30) - 0x88) ** 2 + (g(0x34) - 0x78) ** 2) / 3200
        return math.exp(-t - s) / (1 + math.exp(-(m.fil - 0x90) / 4))
    m.on_send, m.beam = reply, beam


def gun():
    "4101, automatic gun alignment"
    m = ready(); gun_host(m); go(m, [[0x4101]], 0x4102)
    r = m.reg[0]; got = [r[a] for a in (0x31, 0x35, 0x30, 0x34)]
    print('    kV codes sent: %s, filament %02X down to %02X, left at %02X' % (m.kvs, max(m.fils), min(m.fils), m.fil))
    print('    tilt X/Y, shift X/Y: ' + ' '.join('%02X' % x for x in got))
    check('goes to 30 kV (code 0), then back', m.kvs == [0, KV20])
    check('finds the invented alignment within 8', all(abs(a - b) <= 8 for a, b in zip(got, (0x98, 0x70, 0x88, 0x78))))


def gun_no_beam():
    "4101 with no beam at all"
    m = ready(); gun_host(m); m.beam = lambda m: 0.0; o = heads(go(m, [[0x4101]], 0x4102))
    r = m.reg[0]; print('    tilt X/Y, shift X/Y: ' + ' '.join('%02X' % r[a] for a in (0x31, 0x35, 0x30, 0x34)), 'filament %02X' % m.fil)
    check('ends normally with 4102 and sends an alignment', {0x84, 0x85, 0x86, 0x87} <= {x >> 8 for x in o})


def inverted():
    "5C00, inverted picture with SEI: contrast and brightness, focus, then gun alignment"
    def ready_inverted():
        m = ready(); m.reg[2][0xA0] = 0x80; m.queue += [[0x5C00], [0x5C02]]; m.run(seconds=0.3); return m   # PC, then EOS
    m = ready_inverted(); go(m, [[0x5201]], 0x5202); b = m.dac(2, 0xAD, 0)
    print('    relay bit %02X, brightness %03X' % (m.reg[2][0xA0], b))
    check('brightness runs to its end', b >= 0xFF0)
    m = ready_inverted(); go(m, [[0x5301]], 0x5302); print('    best focus A80, found %03X' % round(ol(m)))
    check('focus is not found, but 5302 is sent', abs(ol(m) - 0xA80) > 0x100)
    m = ready_inverted(); gun_host(m); go(m, [[0x4101]], 0x4102)
    r = m.reg[0]; got = [r[a] for a in (0x31, 0x35, 0x30, 0x34)]
    print('    tilt X/Y, shift X/Y: ' + ' '.join('%02X' % x for x in got) + ', best 98 70 88 78')
    check('gun tilt is wrong, but 4102 is sent', abs(got[0] - 0x98) > 0x40)


def line_scan():
    "5901, line capture for the PC"
    m = ready(); o = go(m, [[0x5901]], 0x5902)
    b = [w for w in o if w[0] >> 8 == 0x6B]
    check('40 blocks of 16 samples, then 5902', len(b) == 40 and all(len(w) >= 9 for w in b))


def video_zero():
    "1E13, the PC asks for a video offset adjustment"
    m = ready(cal=False); a = m.rb(0x4B08); m.queue.append([0x1E13, 0x1301])
    k = len(m.sent); r = m.run(until=lambda m: any(w == [0x1E13, 0x0002] for _, w in m.sent[k:]), seconds=60)
    for t, w in m.sent[k:]: print('    ' + ' '.join('%04X' % x for x in w))
    print('    ' + r)
    print('    reference before %02X, after %02X' % (a, m.rb(0x4B08)))
    check('stores the measured level and reports it as 1E87', m.rb(0x4B08) and [0x1E87, 0x100 | m.rb(0x4B08)] in [w for _, w in m.sent[k:]])


def working_distance():
    "3Fxx, working distance from the Z sensor code"
    r = {}
    for z in (0, 0x20, 0x40, 0x60, 0x80, 0xA0, 0xC0, 0xFF):
        m = Machine(zsensor=z); m.run(seconds=1)
        r[z] = next((w[0] & 255 for _, w in m.sent if w[0] >> 8 == 0x3F), None)
    print('    code: mm  ' + ', '.join('%02X: %s' % i for i in r.items()))
    check('48 to 6 mm, falling; 0 at both ends', [r[z] for z in (0x40, 0x60, 0x80, 0xA0, 0xC0)] == [48, 37, 27, 17, 6] and not r[0xFF])


def ht_off():
    "5201 with HT off"
    m = ready(ht=False); m.queue.append([0x4002]); o = heads(go(m, [[0x5201]], 0x5202))
    check('no 5204, but 5202 is still sent', 0x5204 not in o and 0x5202 in o)


def bus_refused():
    "5301, EOS never answers the bus request"
    m = ready(answer_bus=False); o = heads(go(m, [[0x5301]], 0x5302))
    check('no 5304 and no passes, but 5302 is still sent', 0x5304 not in o and 0x5302 in o)


def signal_05():
    "5301 with signal 05"
    m = ready(); p = m.passes; o = heads(go(m, [[0x4F05], [0x5301]], 0x5302))
    check('5304 and 5302, but no focus search', 0x5304 in o and m.passes - p < 5)


def black():
    "5301 on a sample without detail"
    m = ready(specimen=Specimen(texture=0)); a = m.dac(0, 4, 0); o = heads(go(m, [[0x5301]], 0x5302))
    print('    focus set to %03X. No detail, so there is no right answer' % m.dac(0, 4, 0))
    check('ends normally with 5302, no error word', 0x5302 in o and not any(x & 0xFF == 0xFF for x in o))


def no_calibration():
    "5301 when the PC never sent 1E06 or 1E13"
    m = ready(cal=False); print('    reference %02X' % m.rb(0x4B08)); o = heads(go(m, [[0x5301]], 0x5302))
    print('    best focus A80, found %03X' % round(ol(m)))
    check('reference is 0', m.rb(0x4B08) == 0)
    check('misses the focus, still sends 5302', abs(ol(m) - 0xA80) > 10 and 0x5302 in o)


def no_sampling_end():
    "5301, the end-of-sampling interrupt never comes"
    m = ready(); m.sampling = False; m.queue.append([0x5301]); k = len(m.sent); r = m.run(seconds=100)
    o = [w[0] for _, w in m.sent[k:]]; print('    sent %s, then %s' % (' '.join('%04X' % x for x in o), r))
    check('hangs with the bus taken: no 5D00, no 5302', 0x5D01 in o and 0x5D00 not in o and 0x5302 not in o)


def no_sampling_at_start():
    "Power-up when the end-of-sampling interrupt never comes"
    m = Machine(sampling=False); r = m.run(seconds=60); print('    sent %s, then %s' % (m.sent, r))
    for b in (None, None, None, 0xFA, 0xFB): m.serial_in(b)
    a = m.serial_in(0x21); print('    the bus master sends FB 21, the V50 answers %s' % ' '.join('%02X' % x for x in a))
    check('hangs before it sends anything, but still logs in on the bus', not m.sent and 'waiting' in r and a[:1] == [0x21])


def hung_blocks_bus():
    "While the V50 hangs in 5301, other boards keep talking on RS485 (byte level)"
    m = ready(); hx = lambda b: ' '.join('%02X' % x for x in b) or '-'
    for b in (None, None, None, 0xFA, 0xFB, 0x21, 0xFD, 0x20, 0x21, 0xFE, 0x00): m.serial_in(b)     # log-in
    m.sampling = False; m.queue.append([0x5301]); print('    ' + m.run(seconds=100))
    answers = []
    for i in range(60):                                   # HT reports the load current, 6200 + i
        f = [2, 0x62, i]; f = [0xF1] + f + [-sum(f) & 255]
        a = [x for b in f for x in m.serial_in(b)]; t = m.serial_in(0x21)
        if not answers or (a, t) != answers[-1]: print('    message %2d: %s  V50 answers %s, to its turn %s' % (i + 1, hx(f), hx(a), hx(t)))
        answers.append((a, t))
    n = next((i for i, (a, t) in enumerate(answers) if 0xF9 in a), None)
    print('    first refused message: %s' % (n and n + 1))
    check('accepts about 40 short messages, then refuses every one with F9', n and 35 < n < 45 and all(0xF9 in a for a, _ in answers[n:]))
    check('still answers its turn', bool(answers[0][1]))


def no_bus():
    "5901, but the RS485 bus never takes a message (as when the master stops)"
    m = ready(); m.bus = False; m.queue.append([0x5901]); r = m.run(seconds=60); print('    ' + r)
    check('stops for ever when the queue is full', 'stuck' in (r or ''))


def gun_words(word, kv=KV20, option=None):
    """One gun command, with the HT and EOS answers of gun_host. Returns machine, messages, passes."""
    m = ready(); gun_host(m); m.kv = kv
    m.queue += [[0x8000 | kv]] + ([[0x6A00 | option]] if option is not None else []); m.run(seconds=0.3)
    o = heads(go(m, [[word]], word + 1, show=16))
    print('    kV codes sent: %s, filament settings sent: %d' % (' '.join('%02X' % x for x in m.kvs) or 'none', len(m.fils)))
    return m, o


def gun_filament():
    "41A1, only the filament, at 20 kV and at 2 kV"
    m, o = gun_words(0x41A1)
    check('answers 41A4 and 41A2, keeps the kV, moves the filament, sends no alignment',
          0x41A4 in o and 0x41A2 in o and not m.kvs and m.fils and not {x >> 8 for x in o} & {0x84, 0x85, 0x86, 0x87})
    m, o = gun_words(0x41A1, kv=0x26); check('below 5 kV it goes to 5 kV (code 19) and back', m.kvs == [0x19, 0x26])


def gun_align():
    "41B1, only tilt and shift, then contrast and brightness"
    m, o = gun_words(0x41B1); r = m.reg[0]; got = [r[a] for a in (0x31, 0x35, 0x30, 0x34)]
    print('    tilt X/Y, shift X/Y: ' + ' '.join('%02X' % x for x in got))
    check('answers 41B4 and 41B2, keeps the kV, does not touch the filament', 0x41B4 in o and 0x41B2 in o and not m.kvs and not m.fils)
    check('finds the invented alignment within 8', all(abs(a - b) <= 8 for a, b in zip(got, (0x98, 0x70, 0x88, 0x78))))


def gun_4191():
    "4191 does the same as 4101"
    m, o = gun_words(0x4191); check('answers 4194 and 4192, goes to 30 kV and back, moves the filament', 0x4194 in o and 0x4192 in o and m.kvs == [0, KV20] and m.fils)


def gun_5kv():
    "6A01, then 4101 at 20 kV and at 2 kV"
    m, o = gun_words(0x4101, option=1); check('6A81; at 20 kV the kV is not changed', any(w == [0x6A81] for _, w in m.sent) and not m.kvs)
    m, o = gun_words(0x4101, kv=0x26, option=1); check('at 2 kV it goes to 5 kV (code 19), not 30 kV', m.kvs == [0x19, 0x26])


def gun_model_5610():
    "3E01, which PC software 5.26 sends at start-up for a JSM-5610 or 5510, then the three gun commands"
    for w in (0x4101, 0x41A1, 0x41B1):
        m = ready(); gun_host(m); m.queue.append([0x3E01]); m.run(seconds=0.3)
        o = heads(go(m, [[w]], w + 1, show=4))
        check('%04X: only the filament, no alignment' % w, w + 3 in o and w + 1 in o and m.fils and not {x >> 8 for x in o} & {0x84, 0x85, 0x86, 0x87})


def polarity(m, inverted):
    "5C from the PC and the answer of EOS, which also sets the relay"
    m.reg[2][0xA0] = m.reg[2].get(0xA0, 0) & 0x7F | (0x80 if inverted else 0)
    m.queue += [[0x5C00], [0x5C02]] if inverted else [[0x5C01], [0x5C04]]


def signal_run(sig, vac, words, end, inverted=None):
    """PC software 5.26 sends 5C00 for LVSE and 5C01 for most other signals."""
    m = ready(specimen=Specimen(ol=0x880)); polarity(m, sig in (0x0C, 0x17) if inverted is None else inverted); m.signal = sig; m.reg[2].update({0xBC: 0, 0xBE: 8, 0xBD: 0, 0xBF: 8})
    m.queue += [[0x4400 | vac], [0x4F80 | sig]]; m.run(seconds=0.3)
    p = m.passes; o = heads(go(m, words, end)); return m, o, m.passes - p


def lvse():
    "Contrast and focus with the low vacuum secondary electron detector, signals 0C and 17"
    for sig in (0x0C, 0x17):
        m, o, p = signal_run(sig, 4, [[0x5201]], 0x5202)
        print('    signal %02X: contrast %03X, brightness %03X inverted' % (sig, m.dac(2, 0xBC, 0), m.dac(2, 0xBD, 0)))
        check('sets BC and BD, sends 9500 and 9600', p > 10 and 0x9500 in o and 0x9600 in o)
        o = heads(go(m, [[0x5301]], 0x5302)); print('    best focus 880, found %03X' % round(ol(m)))
        check('focus runs and is within 10 counts', 0x5304 in o and abs(ol(m) - 0x880) <= 10)


def backscatter():
    "Contrast and focus with the backscatter signals 02 and 03, in high and low vacuum"
    for sig in (2, 3):
        for vac in (2, 4):
            m, o, p = signal_run(sig, vac, [[0x5201]], 0x5202); g = m.dac(2, 0xAC, 0), m.dac(2, 0xAD, 0)
            o2 = heads(go(m, [[0x5301]], 0x5302))
            print('    signal %02X, 440%d: gain %03X, brightness %03X, best focus 880, found %03X' % (sig, vac, *g, round(ol(m))))
            check('both functions run and end', p > 10 and 0x5204 in o and 0x5304 in o2)


def inverted_backscatter():
    "5C00 with the backscatter signals 02 and 03: contrast and brightness, focus, then gun alignment"
    for sig in (2, 3):
        m, o, p = signal_run(sig, 2, [[0x5201]], 0x5202, inverted=True)
        m.sp.prepare(m); level = round(0x90 - m.sp.gain - m.sp.level)
        go(m, [[0x5301]], 0x5302)
        print('    signal %02X: average number about %02X (target 80), best focus 880, found %03X' % (sig, level, round(ol(m))))
        check('contrast, brightness and focus still work', 0x60 <= level <= 0xA0 and abs(ol(m) - 0x880) <= 10)
        m = ready(); gun_host(m); m.signal = sig; polarity(m, True); m.queue += [[0x4402], [0x4F80 | sig]]; m.run(seconds=0.3)
        go(m, [[0x4101]], 0x4102); r = m.reg[0]; got = [r[a] for a in (0x31, 0x35, 0x30, 0x34)]
        print('    tilt X/Y, shift X/Y: ' + ' '.join('%02X' % x for x in got) + ', best 98 70 88 78, filament %02X' % m.fil)
        check('gun tilt is wrong, but 4102 is sent', abs(got[0] - 0x98) > 0x40)


def gun_lvse():
    "4101 with LVSE and 5C00, as the PC sets it"
    m = ready(); gun_host(m); m.signal = 0x0C; polarity(m, True); m.queue += [[0x4404], [0x4F8C]]; m.run(seconds=0.3)
    go(m, [[0x4101]], 0x4102); r = m.reg[0]; got = [r[a] for a in (0x31, 0x35, 0x30, 0x34)]
    print('    tilt X/Y, shift X/Y: ' + ' '.join('%02X' % x for x in got))
    check('finds the invented alignment within 8', all(abs(a - b) <= 8 for a, b in zip(got, (0x98, 0x70, 0x88, 0x78))))


def after_kv_blanked():
    "550C, then a kV change after which the beam never comes back (no 4702)"
    for mode in (0x3E00, 0x3E01):
        m = ready(); m.queue.append([mode]); go(m, [[0x550C]], 0, seconds=1); m.queue += [[0x4704]]
        o = heads(go(m, [[0x8005]], 0x5F02)); check('%04X: %s' % (mode, 'nothing is run, only 5F02' if mode == 0x3E00 else 'starts anyway, 5F04 and 5F02'), (0x5F04 in o) == (mode == 0x3E01) and 0x5F02 in o)


def curves():
    "6E08, 6E09 and 6E0A give the last focus, stigmator and contrast curves"
    m = ready()
    go(m, [[0x5201]], 0x5202); go(m, [[0x5301]], 0x5302); go(m, [[0x5401]], 0x5402)
    for w in (0x6E08, 0x6E09, 0x6E0A):
        k = len(m.sent); m.queue.append([w, 1]); m.run(until=lambda m: [w, 2] in [x for _, x in m.sent[k:]], seconds=60)
        o = [x for _, x in m.sent[k:]]
        print('    %04X 0001: %d messages in %.1f s' % (w, len(o), m.sent[-1][0] - m.sent[k][0]))
        for x in o[:7] + [None] + o[-4:]: print('       ' + ('...' if x is None else ' '.join('%04X' % v for v in x)))
        n = [x[1] for x in o if x[0] == 0x6E0C]
        check('starts with 0004, ends with 0002, as many 6E0D as 6E0C says', o[0] == [w, 4] and o[-1] == [w, 2] and sum(n) == sum(x[0] == 0x6E0D for x in o) > 0)


def z_offset():
    "7804: the Z sensor is used, minus 12.5 mm"
    import struct
    from unicorn.x86_const import UC_X86_REG_SP as SP, UC_X86_REG_SS as SS, UC_X86_REG_CS as CS, UC_X86_REG_IP as IP
    r = {}
    for t in (0, 1, 4):
        m = ready(zsensor=0x60); m.queue.append([0x7800 | t]); m.run(seconds=0.3)
        # call working_distance_mm (EA584) with a pointer to a free place
        u = m.u; keep = u.context_save(); sp = u.reg_read(SP) - 40 & 0xFFFE; ss = u.reg_read(SS)
        u.mem_write((ss << 4) + sp, struct.pack('<HHHH', 0x7F00, 0, sp + 20, ss)); u.reg_write(SP, sp)
        u.reg_write(CS, 0xEA44); u.reg_write(IP, 0x144); u.emu_start(0xEA584, 0x7F00, 0, 200000)
        r[t] = struct.unpack('<f', u.mem_read((ss << 4) + sp + 20, 4))[0]; u.context_restore(keep)
    print('    ' + ', '.join('780%d: %.1f mm' % i for i in r.items()))
    check('type 0 the sensor, type 1 fixed 20 mm, type 4 sensor - 12.5 mm', r[1] == 20 and abs(r[0] - r[4] - 12.5) < 0.1)


def lost_turn():
    "The next board never answers when this board hands on the turn (byte level)"
    m = ready(); hx = lambda b: ' '.join('%02X' % x for x in b) or '-'
    log_in(m); a = m.serial_in(0x21); print('    its turn: ' + hx(a)); all = list(a)
    for i in range(400):
        x = m.serial_in(None); all += x
    print('    then with silence on the bus: ' + hx(all))
    n = all.index(0xFA) if 0xFA in all else len(all)
    print('    hands on the turn %d times, then FA (start of a new search)' % all[:n].count(0x20))
    check('10 times', all[:n].count(0x20) == 10)



def log_in(m, others=(0x24,)):
    for b in (None, None, None, 0xFA, 0xFB, 0x21, 0xFD, 0x20, 0x21, *others, 0xFE, 0x00): m.serial_in(b)


def refused():
    "A message that the other boards refuse with F9, or answer with a damaged byte (byte level)"
    hx = lambda b: ' '.join('%02X' % x for x in b) or '-'
    r = {}
    for name in ('F9', 'damaged'):
        m = ready(); log_in(m); m.bus = False; m.queue.append([0x6F00]); m.run(seconds=0.2)
        a = m.serial_in(0x21); b = list(m.serial_in(0xF9, garbled=name == 'damaged'))
        for i in range(6): b += m.serial_in(None)
        d = m.serial_in(0x21); r[name] = (a, b, d)
        print('    %-8s its turn: %s   after the answer: %s   next turn: %s' % (name, hx(a), hx(b), hx(d)))
    check('F1, length, data, no 00 after F1', r['F9'][0][:4] == [0xF1, 8, 0xEF, 0x21])
    check('after F9 it hands on the turn and repeats at its next turn', 0xF1 not in r['F9'][1] and r['F9'][2][:4] == [0xF1, 8, 0xEF, 0x21])
    check('after a damaged answer the message is lost', 0xF1 not in r['damaged'][2])


ALL = [version, acb, afd, asd, asd_own_start, asd_no_signal, acb_around_focus, after_kv, gun, gun_no_beam, inverted, line_scan, video_zero, working_distance,
       ht_off, bus_refused, signal_05, black, no_calibration, no_sampling_end, no_sampling_at_start, hung_blocks_bus, no_bus,
       gun_filament, gun_align, gun_4191, gun_5kv, gun_model_5610, lvse, backscatter, inverted_backscatter, gun_lvse, after_kv_blanked, curves, z_offset, lost_turn, refused]

if __name__ == '__main__':
    pick = [f for f in ALL if not sys.argv[1:] or f.__name__ in sys.argv[1:]]
    for f in pick:
        print('%s: %s' % (f.__name__, f.__doc__))
        try: f()
        except Exception: traceback.print_exc(file=sys.stdout); bad.append(f.__name__)
    print('\n%d scenarios, %s' % (len(pick), 'all checks pass' if not bad else 'FAILED: ' + '; '.join(bad)))
    sys.exit(bool(bad))
