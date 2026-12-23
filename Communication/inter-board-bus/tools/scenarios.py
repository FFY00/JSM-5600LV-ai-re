#!/usr/bin/env python3
"""Situations on the bus, played with several real firmwares on one wire (cobus.py).

  scenarios.py             run all, several at a time (about a minute)
  scenarios.py NAME ...    run these
  scenarios.py --capture FILE NAME    also write what a listening adapter receives, for Tools/busdecode.py
"""
import os, subprocess, sys
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
sys.path[:0] = [os.path.dirname(os.path.abspath(__file__)), os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'Tools')]
P = lambda *a: print(*a, flush=True)
BASE = ('FIS132', 'AUTO124')
OLD = BASE + ('EOS123', 'HT118', 'EVAC201')                 # terminus' versions
NEW = BASE + ('EOS134', 'HT121', 'EVAC201')                 # Filipe's, EVAC V2.01 in place of the bad dump
FFY = ('FIS314', 'AUTO205', 'EOS134', 'HT121', 'EVAC201')    # Filipe's. EVAC V2.01 in place of the bad V2.07 dump
W = None


def wire(*names, until=None, secs=9):
    global W
    import cobus
    W = cobus.Wire(*names)
    W.run(secs)
    return W


def text(w, t0, t1=1e9, marks=True):
    """Bytes as an adapter sees them, a new line after 6 ms of silence. The sender's letter is in front."""
    L = {'FIS': 'f', 'AUT': 'a', 'EOS': 'e', 'HT1': 'h', 'EVA': 'v', 'LV1': 'l', 'ACU': 'o'}
    out, last, line = [], None, ''
    for t, b, who in w.tap.out:
        if not t0 <= t < t1: continue
        if last is None or t - last > .006: out.append(line); line = '%9.4f ' % t
        s = '~' if b is None else '%02X' % b if b >= 0 else '%02X!' % (-b - 1)
        line += ' ' + (''.join(L[x[:3]] for x in who) + ':' if marks else '') + s; last = t
    return '\n'.join(out[1:] + [line])


def decoded(w, t0=0, t1=1e9, every=False):
    import busdecode as bd
    d, items = bd.Decoder(), []
    for t, b, _ in w.tap.out:
        if b is not None: items += d.feed(t, b if b >= 0 else -b - 1)
    items += d.flush()
    return '\n'.join(bd.lines([i for i in items if t0 <= (i.t or 0) < t1], every))


def pc(w, *b):
    """A message from the PC, through SCSI command C0 of FIS."""
    m = w['FIS'].m
    if w['FIS'].name == 'FIS314':       # its SCSI side is not modelled here: put the message in the send queue (FAD3E)
        i = m.r(0x5004)
        for x in (len(b),) + b: m.w(0x4F80 + i, x); i = (i + 1) % 128
        m.w(0x5004, i); return 'queued'
    m.sc = c = {'cdb': [0xC0, 0, 0, 0, len(b) + 1, 0], 'out': bytes(b) + b'\0', 'in': b'', 'took': 0}
    m.ints |= 0x80
    ok = w.run(3, lambda: 'done' in c)
    m.sc = None
    return c.get('status') if ok else 'no answer'
def pc_alive(w): m = w['FIS'].m; m.sc = c = {'cdb': [2, 0, 0, 0, 0, 0], 'out': b'', 'in': b'', 'took': 0}; m.ints |= 0x80; w.run(1, lambda: 'done' in c); m.sc = None


def rounds(w, t0):
    t = [a for a, b, who in w.tap.out if a > t0 and who[:1] in (('FIS132',), ('FIS314',)) and b not in (0, None) and 0x20 <= b < 0x80]
    d = sorted(b - a for a, b in zip(t, t[1:]))
    return 'one round: %.1f ms (median of %d)' % (1000 * d[len(d) // 2], len(d))


def searches(w, t0=0):
    """Times at which FIS begins a full search or a short log-in."""
    b = [(t, v, who) for t, v, who in w.tap.out if v not in (0, None) and who[:1] in (('FIS132',), ('FIS314',)) and t >= t0]
    full = [b[i][0] for i in range(len(b) - 1) if b[i][1] == 0xFB and b[i + 1][1] == 0x22 and (i == 0 or b[i - 1][1] == 0xFA)]
    return full


# ---- normal running
def start_terminus():
    """Power-on, terminus' versions with LV and ACU."""
    w = wire(*OLD, 'LV104', 'ACU108', secs=14)
    P('before FIS is ready (0 to 0.5 s):'); P(text(w, 0, .5))
    t = next(t for t, b, who in w.tap.out if b == 0xFB); f = next(t for t, b, who in w.tap.out if b == 0xFD)
    P('search:'); P(text(w, t - .02, t + .07)); P('  ... up to FB 7F ...'); P(text(w, f - .02, f + .1))
    P('running:'); P(text(w, 13, 13.12)); P(rounds(w, 12))
    P('drivers of two boards on at the same time after the log-in:', sum(o[0] > f for o in w.overlap))
def start_filipe():
    """Power-on, Filipe's versions of EOS, HT and LV."""
    w = wire(*NEW, 'LV107', secs=14)
    f = next(t for t, b, who in w.tap.out if b == 0xFD); P(text(w, f - .02, f + .1)); P(decoded(w, f, 14)); P(rounds(w, 12.5))
def start_ffy00():
    """Power-on with Filipe's FIS V3.14, AUTO V2.05, EOS, HT and LV. EVAC V2.01 in place of V2.07."""
    w = wire(*FFY, 'LV107', secs=14)
    f = next(t for t, b, who in w.tap.out if b == 0xFD); P(text(w, f - .02, f + .1)); P(decoded(w, 0, 14)); P(rounds(w, 12.5))
    P('drivers of two boards on at the same time after the log-in:', sum(o[0] > f for o in w.overlap))
def messages_terminus():
    """All messages of the first seconds, decoded."""
    w = wire(*OLD, 'LV104', 'ACU108', secs=14); f = next(t for t, b, who in w.tap.out if b == 0xFD); P(decoded(w, f))
def round_time():
    """Length of a quiet round for different sets of boards."""
    for s in (OLD, OLD + ('LV104',), OLD + ('LV104', 'ACU108')):
        w = wire(*s, secs=13); P(len(s), 'boards,', rounds(w, 12))
def request():
    """Version requests from the PC: how fast is the answer?"""
    w = wire(*OLD, 'LV104', 'ACU108', secs=13)
    for a in (0x22, 0x24, 0x21, 0x25, 0x31, 0x32):
        t = w.now; P('PC sends 6F%02X, SCSI status %s' % (a if a != 0x21 else 0, pc(w, 0x6F, a if a != 0x21 else 0))); w.run(.4); P(decoded(w, t))


# ---- faults
def missing_board():
    """HT has no power at the start."""
    w = wire(*[n for n in OLD if n != 'HT118'], secs=9); P(text(w, 8.4, 8.8))
def missing_evac():
    w = wire(*[n for n in OLD if n != 'EVAC201'], secs=9); P(text(w, 8.4, 8.8))
def missing_eos():
    w = wire(*[n for n in OLD if n != 'EOS123'], secs=9); P(text(w, 8.4, 8.8))
def missing_auto():
    w = wire(*[n for n in OLD if n != 'AUTO124'], secs=9); P(text(w, 8.4, 8.8))
def ffy00_missing():
    """FIS V3.14, each needed board missing in turn."""
    for n in FFY[1:]:
        w = wire(*[x for x in FFY if x != n], secs=8.6); P(n, 'missing:'); P(text(w, 8.4, 8.5)); P(decoded(w, 5))
def ffy00_optional_dies():
    """FIS V3.14: LV loses power in service, and comes back 4 s later."""
    optional_dies(FFY + ('LV107',))
def ffy00_resets():
    """EVAC restarts, then FIS V3.14 restarts."""
    board_resets(FFY); fis_resets(FFY)
def ffy00_requests():
    """FIS V3.14 sends a request, and a long message."""
    w = wire(*FFY, secs=13)
    for m in ((0x6F, 0x22), (0x63, 0xFF), (0x14, 0, 0, 1, 0, 2, 0, 3, 0, 4)):
        t = w.now; pc(w, *m); w.run(.4); P(text(w, t, t + .06)); P(decoded(w, t))
def optional_dies(boards=None):
    """LV loses power in service, and comes back 4 s later."""
    w = wire(*(boards or OLD + ('LV104',)), secs=12); n = w['LV']; n.on = False; t = w.now; w.run(4)
    P('LV off at %.2f s' % t); P(text(w, t, t + .5)); P('later:'); P(text(w, t + 3.6, t + 4))
    n.on = True; n.reset(); t = w.now; w.run(5); P('LV on again at %.2f s' % t); P(text(w, t, t + .4)); P(rounds(w, t + 4))
def board_resets(boards=None):
    """EVAC restarts in service, for example by its reset button."""
    w = wire(*(boards or OLD), secs=12); t = w.now; w['EVAC'].reset(); w.run(4); P('EVAC reset at %.2f s' % t); P(decoded(w, t))
def fis_resets(boards=None):
    """FIS restarts, the others keep running."""
    w = wire(*(boards or OLD), secs=12); t = w.now; w['FIS'].reset(); w.run(9); P('FIS reset at %.2f s' % t); P(text(w, t - .05, t + .8)); P(decoded(w, t + 5))
def _back(w, t, node, secs=8):
    """Run on and tell how `node` came back after t."""
    w.run(secs); b = [(a, v, who) for a, v, who in w.tap.out if a >= t and v not in (0, None)]
    fis = [(a, v) for a, v, who in b if who[:1] == (w['FIS'].name,)]
    fa = [a for a, v in fis if v == 0xFA]; full = any(v == 0x7F for a, v in fis)
    turns = [a for a, v, who in b if who == (node.name,) and 0x20 <= v < 0x80 and a > (fa[-1] if fa else t) + .15]
    ok = turns and w.now - turns[-1] < .1 and len(turns) > 10
    return ('back after %.1f s, %s' % (turns[0] - t, 'full search' if full else 'short log-in' if fa else 'no log-in') if ok else 'NOT BACK')
def _rejoin(name, boards):
    w = wire(*boards, 'LV107', secs=12); n = w[name]
    for k in range(3):
        for what in ('reset', 'cable out 0.05 s', 'cable out 0.5 s', 'cable out 3 s', 'no power for 3 s', 'FIS reset'):
            w.run(.013 * k + .5)
            if what == 'reset': n.reset()
            elif what == 'FIS reset': w['FIS'].reset()
            elif what[:2] == 'no': n.on = False; w.run(3); n.on = True; n.reset()
            else: w.cut = {n.name}; w.run(float(what.split()[2])); w.cut = set()
            t = w.now; P('%-8s %-17s %s' % (n.name, what, _back(w, t, n, 12 if what[0] == 'F' else 7)))
def rejoin_auto():
    """Does AUTO come back by itself? Three times each, FIS V3.14."""
    _rejoin('AUTO', FFY)
def rejoin_eos():
    """Does EOS come back by itself?"""
    _rejoin('EOS', FFY)
def rejoin_ht():
    """Does HT come back by itself?"""
    _rejoin('HT', FFY)
def rejoin_evac():
    """Does EVAC V2.01 come back by itself?"""
    _rejoin('EVAC', FFY)
def rejoin_lv():
    """Does LV come back by itself?"""
    _rejoin('LV', FFY)
def vv2_reports():
    """Which VV2 reports (7104) does the LV board take? The flag means: EVAC reports VV2 closed."""
    for lv, flag in ('LV104', 0xF84D), ('LV107', 0xF84F):
        w = wire(*OLD, lv, secs=10); n = w['LV']
        for v in (0x84, 0x82, 4, 2):
            r = []
            for start in (0, 1): n.poke(flag, start); pc(w, 0x71, 4, 0, v); w.run(.4); r.append('%d -> %d' % (start, n.peek(flag)))
            P(lv, '7104 %04X' % v, 'flag', ', '.join(r), '' if r[0][-1] == r[1][-1] else 'IGNORED')
def board_names():
    """Under which name does FIS V1.32 store the version of each address? AUTO sends made-up versions, SCSI DE reads them."""
    w = wire('FIS132', 'AUTO205', 'EOS134', 'HT121', 'EVAC201', secs=11); a, m = w['AUTO'].m, w['FIS'].m
    for ad in (0x21, 0x22, 0x23, 0x24, 0x25, 0x30, 0x31, 0x32, 0x33):
        i = a.r(0x54BC)
        for x in [8, 0xEF] + [ad] * 7: a.w(0x5438 + i, x); i = (i + 1) % 128      # send queue of AUTO V2.05
        a.w(0x54BC, i); w.run(.25)
    for n in range(1, 10):
        m.sc = c = {'cdb': [0xDE, n, 0, 0, 24, 0], 'out': b'', 'in': b'', 'took': 0}; m.ints |= 0x80; w.run(1, lambda: 'done' in c); m.sc = None
        P('address %s: %s' % (bytes(c['in'])[-2:].decode(), bytes(c['in'])[:8].decode()))
def version_requests():
    """AUTO answers every 6F."""
    w = wire(*FFY, secs=11.5)
    for x in (0x00, 0x21, 0x24, 0x99, 0xFF):
        t = w.now; pc(w, 0x6F, x); w.run(.3); P('6F%02X:' % x, ', '.join(l.split('sends')[1].split()[0] for l in decoded(w, t).split('\n') if 'sends EF' in l))
def fis_dead():
    """No FIS at all."""
    w = wire(*OLD[1:], secs=6); P(text(w, 4, 5))
    c = Counter(who for t, b, who in w.tap.out if b not in (None, 0) and t > 1); P('who sends, last 5 s:', dict(c))
    P('bytes seen by the adapter:', dict(Counter('%02X' % (b if b >= 0 else -b - 1) for t, b, who in w.tap.out if b is not None and t > 1)))


def hurt_once(w, sender, nth):
    """Invert the 4th data bit of the nth byte after the next F1 of this sender."""
    st = {'n': None, 'done': False, 'prev': 1, 'k0': 0}
    def f(w, line, who):
        if st['done'] or who[:1] != [w[sender].name]: return line
        o = w.tap.out
        if st['n'] is None:
            if o and o[-1][1] == 0xF1 and w.now - o[-1][0] < .0012: st['n'] = len(o)
            else: return line
        if len(o) == st['n'] + nth and w.tap.n is not None:
            if 16 <= w.tap.n < 20: line ^= 1
            if w.tap.n >= 20: st['done'] = True; st['t'] = w.now
        return line
    w.hurt = f; return st
def damaged_h8():
    """A message of EVAC is damaged on the way."""
    w = wire(*OLD, secs=13); st = hurt_once(w, 'EVAC', 2); t = w.now
    pc(w, 0x63, 0xFF); w.run(.8); P(text(w, t, t + .8)); P(decoded(w, t))
    P('drivers of several boards on at once:', [(round(a, 4), who, 'fight' if x else 'same level') for a, b, who, x in w.overlap if a > t])
def damaged_fis():
    """A message of FIS is damaged on the way."""
    w = wire(*OLD, secs=13); st = hurt_once(w, 'FIS', 3); t = w.now
    pc(w, 0x6F, 0x22); w.run(.5); P(text(w, t, t + .5)); P(decoded(w, t))
    P('drivers of several boards on at once:', [(round(a, 4), who, 'fight' if x else 'same level') for a, b, who, x in w.overlap if a > t])
TESTS = {'EVAC': (0x64, 0xFF), 'HT': (0x02, 0x55), 'EOS': (0x47, 0x00), 'FIS': (0x6F, 0x77), 'AUTO': (0x59, 0x00)}
def _repeats(sender, boards, n=12):
    'A two-byte message of this sender is damaged for every board, n times. How often is it repeated?'
    w = wire(*boards, secs=13); q, bad = TESTS[sender], Counter(); seen = []
    import busdecode as bd
    for k in range(n):
        t = w.now; st = hurt_once(w, sender, 3 if w[sender].name in ('FIS132', 'AUTO124') else 2); pc(w, *q); w.run(.3 + k * .0021); w.hurt = None
        if not st['done']: bad['no message'] += 1; continue
        d = bd.Decoder([]); it = []
        for a, b, _ in w.tap.out:
            if a > t and b is not None: it += d.feed(a, b if b >= 0 else -b - 1)
        i = next((i for i, x in enumerate(it) if x.text.startswith('DAMAGED')), None)
        if i is None: bad['?'] += 1; continue
        hit = it[i].data; want = list(hit); want[-2] ^= 8
        again = any(x.kind == 'message' and list(x.data) == want for x in it[i + 1:]); f9 = any(x.kind == 'refused' for x in it[i + 1:])
        bad[('repeated' if again else 'LOST') + (', F9 readable' if f9 else ', F9s garbled')] += 1
    P('%-5s %-8s' % (sender, w[sender].name), dict(bad))
def repeats_evac():
    """EVAC's message is damaged for all boards, 12 times."""
    _repeats('EVAC', OLD)
def repeats_ht():
    """HT's message is damaged for all boards, both versions."""
    _repeats('HT', OLD); _repeats('HT', NEW)
def repeats_eos():
    """EOS's message is damaged for all boards, both versions."""
    _repeats('EOS', OLD); _repeats('EOS', NEW)
def repeats_fis():
    """FIS's message is damaged for all boards, both versions."""
    _repeats('FIS', OLD); _repeats('FIS', FFY)
def repeats_auto():
    """AUTO's message is damaged for all boards, both versions."""
    _repeats('AUTO', OLD); _repeats('AUTO', FFY)
def ffy00_one_deaf():
    """FIS V3.14: only one board hears the message badly."""
    one_deaf_refuses(FFY)
def one_deaf_refuses(boards=None):
    """Only one board hears the message badly. Do the others carry it out twice?"""
    for sender, msg in (('FIS', (0x6F, 0x22)), ('EOS', (0x00, 0x05))):
        w = wire(*(boards or OLD), secs=13); t = w.now; w.ears = ('EVAC',); hurt_once(w, sender, 3)
        pc(w, *msg); w.run(.6); P('%s sends, only EVAC hears it wrong:' % sender); P(decoded(w, t))
def twice():
    """FIS asks each board for its version, but one other board hears it badly and refuses (F9). How many answers come?"""
    import busdecode as bd
    for boards in (OLD + ('LV104', 'ACU108'), FFY):
        w = wire(*boards, secs=16); w.run(3)
        for a, who, deaf in ((0x21, 'AUTO', 'EVAC'), (0x22, 'EOS', 'EVAC'), (0x24, 'HT', 'EVAC'), (0x25, 'EVAC', 'HT'), (0x31, 'LV', 'EVAC'), (0x32, 'ACU', 'EVAC')):
            if not any(n.startswith(who) for n in w.names): continue
            n = Counter()
            for k in range(6):
                t = w.now; w.ears = (deaf,); st = hurt_once(w, 'FIS', 3); pc(w, 0x6F, a); w.run(1 + k * .0021); w.hurt = None; w.ears = ()
                d = bd.Decoder([]); it = []
                for x, b, _ in w.tap.out:
                    if x > t and b is not None: it += d.feed(x, b if b >= 0 else -b - 1)
                m = [''.join('%02X' % c for c in i.data[2:4]) for i in it if i.kind == 'message']
                n['%d x 6F%02X, %d refused, %d answers' % (m.count('6F%02X' % a), a, sum(i.kind == 'refused' for i in it), m.count('EF%02X' % a))] += 1
            P('%-8s %s refuses:' % (w[who].name, deaf), dict(n))
def ffy00_hung_auto():
    """FIS V3.14: the AUTO program hangs."""
    hung_auto(FFY)
def hung_auto(boards=None):
    """The AUTO program hangs, its bus driver still works."""
    w = wire(*(boards or OLD), secs=13); a = w['AUTO']; t = w.now
    # an endless loop in place of the main program: interrupts still work
    a.m.mu.mem_write(0x7F00, b'\xEB\xFE')
    from unicorn.x86_const import UC_X86_REG_CS, UC_X86_REG_IP
    w.run(.5, lambda: a.m.pc() >> 12 not in (0xF,) or not a.u.rx_int)
    a.m.jump(0, 0x7F00)
    n = 0
    while n < 60 and not any(b == 0xF9 for t1, b, _ in w.tap.out if t1 > t): pc(w, 0x6F, 0x99); w.run(.05); n += 1
    P('AUTO hangs at %.2f s. First F9 after %d messages of the PC' % (t, n)); q = next((x for x, b, _ in w.tap.out if x > t and b == 0xF9), w.now)
    w.run(1); P(text(w, q - .05, q + .3)); P(decoded(w, q + .3)[:1500])
def long_message():
    """1400 with 10 bytes: only boards with room for it take part."""
    w = wire(*OLD, secs=13); t = w.now; P('status', pc(w, 0x14, 0, 0, 1, 0, 2, 0, 3, 0, 4)); w.run(.5); P(text(w, t, t + .3)); P(decoded(w, t))
def front_panel():
    """VENT is pressed on the EVAC panel while the PC is off, then EVAC."""
    import cobus, ctypes as C
    w = cobus.Wire(*OLD, 'LV104'); D = C.c_double
    class Plant(C.Structure): _fields_ = [(n, D) for n in 'pir setl seth t_open rough hv tau_rough tau_hv t_heat v4pos vv1pos piston'.split()] + [('dip', C.c_int), ('sw', C.c_int)]
    p = Plant.in_dll(w['EVAC'].L, 'P'); p.t_heat = 0
    w.run(75); t = w.now; p.sw = 2; w.run(1.5); p.sw = 0; w.run(12); P(decoded(w, 12, t)); P('VENT pressed at %.2f s' % t); P(decoded(w, t))
def unplugged():
    """The cable between FIS and the rest is pulled: every board on its own."""
    w = wire(*OLD, secs=12); t = w.now; w['FIS'].on = False; w.run(3); P('FIS off the bus at %.2f s' % t); P(text(w, t - .02, t + .9)); P('later:'); P(text(w, t + 2.5))


ALL = {k: v for k, v in list(globals().items()) if callable(v) and getattr(v, '__module__', '') == __name__ and v.__doc__ or k.startswith(('missing_', 'ffy00_'))}
for k in ('_repeats', '_back', '_rejoin', 'wire', 'text', 'decoded', 'pc', 'pc_alive', 'rounds', 'searches', 'hurt_once', 'taken'): ALL.pop(k, None)
if __name__ == '__main__':
    a = sys.argv[1:]; cap = None
    if a[:1] == ['--capture']: cap = a[1]; a = a[2:]
    if len(a) == 1:
        P('##', a[0], '-', (ALL[a[0]].__doc__ or '').strip()); ALL[a[0]](); P()
        if cap:
            with open(cap, 'w') as f:
                f.write('# Simulated, scenario %s. What a listening adapter receives: time in s, byte\n' % a[0])
                f.writelines('%.4f %02X\n' % (t, b if b >= 0 else -b - 1) for t, b, _ in W.tap.out if b is not None)
    else:
        with ThreadPoolExecutor(max(1, os.cpu_count() // 2)) as ex:
            run = lambda n: subprocess.run([sys.executable, '-B', __file__, n], capture_output=True, text=True)
            for r in ex.map(run, a or ALL): print(r.stdout, r.stderr[-900:], sep='', end='', flush=True)
