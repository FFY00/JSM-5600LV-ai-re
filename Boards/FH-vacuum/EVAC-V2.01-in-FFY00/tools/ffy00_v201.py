#!/usr/bin/env python3
"""EVAC V2.01 in Filipe's microscope (FFY00), all six real programs on one simulated bus wire.

  ffy00_v201.py              run all situations in parallel (about 4 minutes)
  ffy00_v201.py NAME ...     run these

FIS V3.14, AUTO V2.05, EOS V1.34, HT V1.21 and LV V1.07 are Filipe's dumps, EVAC V2.01 is the terminus dump.
Settings as on Filipe's FH board: S2-1 and S2-7 ON, two-wire V4 and VV1 switches, nothing on FH11.
Real:      the six programs, their bus, and the HT READY logic of sheet 45 (relay, SET-H, gauge below 3.75 V).
Invented:  the vacuum plant, the chamber and the gun. Pump and piston times are not evidence.
"PC" messages go into the send queue of FIS, because its SCSI side is not modelled here.
Needs what Communication/inter-board-bus/tools needs: python3 with unicorn, gcc.
"""
import ctypes as C, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__)); OUT = os.path.join(HERE, '..', '..', '..', '..')
sys.path[:0] = [os.path.join(OUT, 'Communication/inter-board-bus/tools'), os.path.join(OUT, 'Tools'),
                os.path.join(OUT, 'Boards/FH-vacuum/EVAC-V2.01/tools'), os.path.join(OUT, 'Boards/FP-low-vacuum/LV-V1.07/tools')]
P = lambda *a: print(*a, flush=True)
FFY = ('FIS314', 'AUTO205', 'EOS134', 'HT121', 'EVAC201', 'LV107')
V1 = ('V1', 'V2', 'V3', 'V6', 'V7', 'SL1'); V2 = ('FT1', 'VV2', 'VV3', 'VV4', 'VS1', 'VS2')
ST = {1: 'DP BACK', 2: 'DP BACK LOCK', 3: 'PRE EVAC', 4: 'PRE EVAC LOCK', 5: 'EVAC', 6: 'EVAC LOCK', 7: 'VENT', 8: 'VENT LOCK'}


class Sem:
    def __init__(s, s2=(1, 7), hot=True, boards=FFY):
        import cobus, evac_sim, lv_sim
        # FH11 empty: the airlock inputs of group 4 all read 1. The board model of V2.01 has a closed contact there.
        base = os.path.join(cobus.B, cobus.H8['EVAC201'][1]); src = open(base).read()
        assert '&~8;' in src; tmp = os.path.join(cobus.TMP, 'evac_board_fh11.c'); open(tmp, 'w').write(src.replace('&~8;', ';').replace(
            '"../../../../Tools/h8338.h"', '"%s"' % os.path.join(OUT, 'Tools/h8338.h')))
        a = list(cobus.H8['EVAC201']); a[1] = tmp; cobus.H8['EVAC201'] = tuple(a)
        s.w = w = cobus.Wire(*boards); s.e, s.h, s.l = w['EVAC'], w['HT'], w.nodes.get('LV107')
        s.p = evac_sim.Plant.in_dll(s.e.L, 'P'); s.q = lv_sim_struct(lv_sim).in_dll(s.l.L, 'P') if s.l else None
        s.g = (C.c_int * 4).in_dll(s.h.L, 'G'); s.g[0] = 0
        s.p.dip = 0xff & ~sum(0x80 >> (n - 1) for n in s2); s.p.nc_only = 3; s.p.lvfit = 1
        if hot: s.p.t_heat = 0
        s.p.tau_rough = s.p.tau_hv = 5                  # faster than the plant of evac_board.c, only to save time
        s.last = None; s.ev = []; s.bad = 0; s.t0 = 0
    def ev_(s, x): s.ev.append((s.w.now, x))
    def sample(s):
        """Valves, states and the HT chain as they are now. READY = the contact at FH2 that the HT board sees."""
        k = s.e.peek; p1, p2, p8 = k(0xFFB2), k(0xFFB3), k(0xFFBF); on = s.p.ctrl24
        d = {n: on and not p1 >> i & 1 for i, n in enumerate(V1[:5])}; d.update({n: on and not p2 >> i & 1 for i, n in enumerate(V2)})
        d['+24V-CTRL'] = on; d['state'] = k(0xF81A); d['fault'] = k(0xF833); d['LV mode'] = k(0xF824)
        d['V4 open'] = s.p.v4pos > .05; d['VV1 open'] = s.p.vv1pos > .05
        d['READY'] = bool(on and not p8 & 0x0C and s.p.pir > s.p.seth and s.p.pir < 3.75)
        d['HT'] = not s.h.peek(0xFFC1) & 0x80
        if s.l: d['LV board in LV'] = s.l.peek(0xF847) == 1; d['LV board suspended'] = s.l.peek(0xF848) == 1
        return d
    def step(s):
        s.w.run(.01); d = s.sample(); s.g[0] = d['READY']
        if s.l:
            s.q.vv2 = int(d['VV2']); s.q.evac = int(d['LV mode'] == 1 and d['state'] & 7 == 5); s.q.vented = int(s.p.pir < .6 and d['V6'])
        if s.last:
            for n in d:
                if d[n] != s.last[n]:
                    v = d[n]; s.ev_('%s = %s' % (n, '%02X' % v if n == 'fault' else ('LV ' if v > 8 else '') + ST.get((v - 1) % 8 + 1, '?') if n == 'state' else v) if n in ('state', 'fault', 'LV mode') else n + (' on' if v else ' off'))
        s.last = d
        # what must never happen
        if d['V4 open'] and d['V6'] and d['V2']: s.bad |= 1
        if d['HT'] and not d['READY']: s.htlag = getattr(s, 'htlag', 0) + 1; s.maxlag = max(getattr(s, 'maxlag', 0), s.htlag)
        else: s.htlag = 0
    def run(s, t): 
        for _ in range(round(t * 100)): s.step()
    def until(s, f, mx):
        for _ in range(round(mx * 100)):
            if f(): return True
            s.step()
        return False
    def ready(s): return s.last and s.last['READY']
    def pc(s, *b):
        m = s.w['FIS'].m; i = m.r(0x5004); s.ev_('PC: ' + ' '.join('%02X' % x for x in b))
        for x in (len(b),) + b: m.w(0x4F80 + i, x); i = (i + 1) % 128
        m.w(0x5004, i)
    def press(s, bit, t=1.5): s.ev_({1: 'EVAC', 2: 'VENT', 8: 'LV', 3: 'EVAC+VENT'}[bit] + ' pressed'); s.p.sw |= bit; s.run(t); s.p.sw &= ~bit
    def ok(s, c, what): s.ev_(('PASS  ' if c else 'FAIL  ') + what); return c
    def start(s):
        s.ok(s.until(s.ready, 150), 'HT READY reached, contact at the HT board closed'); s.run(1); return s
    def ht_on(s):
        s.pc(0x00, 0x14); s.run(3); s.pc(0x01, 0x40); s.run(2); s.pc(0x40, 0x01); s.run(2); s.ok(s.last['HT'], 'HT is on'); return s
    def target(s, pa):
        for m in ((0x71, 0, 0, 1), (0x71, 5, 0, pa), (0x71, 1, 0, 1)): s.pc(*m); s.run(.3)
    def show(s, every=False):
        import busdecode as bd
        if os.environ.get('CAPTURE'):                   # raw bytes with the name of the board that sent them
            with open(os.environ['CAPTURE'], 'w') as f: f.writelines('%.4f %s %s\n' % (t, 'glitch' if b is None else '%02X' % (b if b >= 0 else -b - 1), '+'.join(w)) for t, b, w in s.w.tap.out)
        d, it = bd.Decoder(), []
        for t, b, _ in s.w.tap.out:
            if b is not None: it += d.feed(t, b if b >= 0 else -b - 1)
        it += d.flush(); fa = []
        def wanted(i):                                  # leaves out the lens, gun and needle values
            if i.kind != 'message': return i.kind in ('refused', 'reset') and i.t > 8
            x = i.data[2]; return not (0x80 <= x < 0xA0 or x in (0x1F, 0x48, 0x68, 0x4F, 0x49) or x == 0x71 and i.data[3] in (0x07, 0x08, 0x86))
        o = []
        for i in it:
            if i.t is None or i.t < s.t0 or not wanted(i): continue
            if i.kind == 'reset' and o and o[-1][2] and i.t - o[-1][3] < 1: o[-1][3] = i.t; o[-1][2] += 1; continue
            o.append([i.t, '      ' + i.text, i.kind == 'reset', i.t])
        o = [(t, x if n is False or n == 1 else x + ', %d times until %.2f' % (n, e)) for t, x, n, e in o]
        for t, x in sorted(o + [x for x in s.ev if x[0] >= s.t0], key=lambda x: x[0]): P('%8.2f  %s' % (t, x))
        P('air could enter under an open V4: %s | longest time HT stayed on after READY fell: %.2f s | unknown instructions: %s' % (
            'YES' if s.bad else 'never', getattr(s, 'maxlag', 0) / 100, any(n.L.emu_bad() for n in s.w.nodes.values() if hasattr(n, 'L')) or 'none'))


def lv_sim_struct(m):
    return next(v for v in vars(m).values() if isinstance(v, type) and issubclass(v, C.Structure) and any(f[0] == 'needle' for f in v._fields_))


def start_hot():
    """Power-on with a hot DP: log-in, self-test, pump-down to HT READY. Then the vacuum questions of software 5.26."""
    s = Sem().start()
    for m in ((0x63, 0xFF), (0x65, 0xFF), (0x64, 0xFF), (0x78, 0), (0x6F, 0x25), (0x77, 0xE1), (0x77, 0x3F)): s.pc(*m); s.run(.3)
    return s
def start_cold():
    """Cold DP. The 15 minutes are shortened: after 20 s the warm-up counter F804 is set to 14 min 50 s."""
    s = Sem(hot=False); s.p.t_heat = 35; s.run(25); s.ok(s.last['V1'] and not s.last['V7'], 'waits in DP BACK, V1 open, V4 closed')
    n = 8900; s.e.poke(0xF804, n >> 8); s.e.poke(0xF805, n & 255); return s.start()
def ht_and_vent():
    """HT on, then VENT from the PC, then pump down again."""
    s = Sem().start().ht_on(); s.t0 = s.w.now - 7; s.pc(0x43, 0x01); s.until(lambda: s.last['state'] == 7, 30); s.run(12)
    s.ok(not s.last['HT'] and s.last['V6'], 'HT off, chamber vented'); s.pc(0x42, 0x01); s.start(); s.run(3); s.ok(not s.last['HT'], 'HT stays off by itself'); return s
def panel():
    """VENT and EVAC on the front panel, HT on."""
    s = Sem().start().ht_on(); s.t0 = s.w.now; s.press(2); s.until(lambda: s.last['state'] == 7, 30); s.run(8); s.press(1); s.start(); return s
def lv_mode():
    """LV mode with automatic pressure, HT on in LV, the 1 Pa setting that closes VV2, then back to HV."""
    s = Sem().start(); s.t0 = s.w.now; s.pc(0x44, 0x01); s.until(lambda: s.last['LV mode'] == 1, 30); s.start()
    s.ok(s.last['LV board in LV'], 'LV board is in LV mode')
    s.target(30); s.until(lambda: s.l.peek(0xF849) == 1, 90); s.ok(abs(s.q.p - 30) < 4, 'LV board has settled at 30 Pa: chamber %.0f Pa' % s.q.p)
    s.ht_on(); s.pc(0x40, 0); s.run(1)
    s.target(1); s.run(4); s.ok(not s.last['VV2'], 'VV2 closed for 1 Pa'); s.target(30); s.run(4); s.ok(s.last['VV2'], 'VV2 open again')
    s.pc(0x44, 0x00); s.until(lambda: s.last['LV mode'] == 0, 30); s.start(); s.ok(not s.last['LV board in LV'], 'LV board has left LV mode'); return s
def lv_button():
    """LV button on the front panel, then VENT out of LV mode."""
    s = Sem().start(); s.t0 = s.w.now; s.press(8); s.until(lambda: s.last['LV mode'] == 1, 30); s.start(); s.press(2)
    s.until(lambda: s.last['V6'], 60); s.run(5); s.ok(s.last['V6'] and s.last['LV board suspended'], 'vented, LV board suspended'); s.press(1); s.start(); return s
def lv_repeated():
    """The PC library repeats a request: LV asked twice."""
    s = Sem().start(); s.t0 = s.w.now; s.pc(0x44, 1); s.until(lambda: s.last['LV mode'] == 1, 30); s.start(); s.pc(0x44, 1); s.run(1)
    s.ok(s.last['LV mode'] == 1 and not s.last['LV board in LV'], 'known fault: EVAC in LV, LV board has left it'); s.pc(0x63, 0xFF); s.run(1); s.ok(s.last['LV board in LV'], 'the status question repairs it'); return s
def vent_option():
    """The vent option of software 5.26: 4321, repeated 8 times as the library does, then a vent."""
    s = Sem().start(); s.t0 = s.w.now
    for _ in range(8): s.pc(0x43, 0x21); s.run(1.1)
    s.pc(0x43, 0x01); s.until(lambda: s.last['V6'], 40); s.run(6); s.pc(0x42, 0x01); s.start(); return s
def _fault(f, t=6, lv=False):
    s = Sem().start()
    if lv: s.pc(0x44, 1); s.until(lambda: s.last['LV mode'] == 1, 30); s.start()
    s.ht_on(); s.t0 = s.w.now; f(s); s.run(t); s.ok(not s.last['HT'], 'HT is off'); s.ok(not s.last['V4 open'], 'V4 is closed'); return s
def _set(**k):
    def f(s):
        s.ev_('FAULT PUT IN: %s' % k)
        for a, b in k.items(): setattr(s.p, a, b)
    return f
def fault_water():
    """Cooling water stops with HT on."""
    return _fault(_set(cw_ok=0))
def fault_rp1():
    """RP1 stops with HT on."""
    return _fault(_set(rp1=0))
def fault_rp2():
    """RP2 stops with HT on."""
    return _fault(_set(rp2=0))
def fault_dp_cold():
    """DP thermostat falls back with HT on."""
    return _fault(_set(dp_force=0), 10)
def fault_gauge():
    """Pirani unplugged with HT on."""
    return _fault(_set(pir=5.0, hv=5.0, pir_force=255))
def fault_leak():
    """Vacuum falls slowly with HT on, about 1.5 s from SET-H to SET-L."""
    def f(s): _set(hv=.4, rough=.4, tau_hv=5, tau_rough=5)(s)
    return _fault(f, 15)
def fault_leak_lv():
    """The same in LV mode."""
    def f(s): _set(hv=.4, rough=.4, tau_hv=5, tau_rough=5)(s)
    return _fault(f, 15, True)
def fault_sudden():
    """Vacuum lost in one step with HT on. V2.01 is known to miss this."""
    s = Sem().start().ht_on(); s.t0 = s.w.now; _set(pir=.4, hv=.4, rough=.4)(s); s.run(10); s.ok(not s.last['HT'], 'HT is off')
    s.ok(s.last['V4 open'], 'known weakness: V4 stays open'); s.pc(0x43, 1); s.run(8); s.ok(not s.last['V4 open'], 'VENT closes V4'); return s
def fault_v2_coil():
    """V2 coil without current: a class 1 fault during the pump-down, then EVAC and VENT held to restart."""
    s = Sem(); _set(mon_stuck=1 << 1, pir=.4)(s); s.until(lambda: s.e.peek(0xF833), 60); s.run(3); s.ok(not s.last['+24V-CTRL'], 'everything switched off')
    s.p.mon_stuck = 0; s.ev_('coil works again'); s.press(3, 4); s.start(); return s
def evac_reset():
    """RESET (S3) on FH with HT on."""
    s = Sem().start().ht_on(); s.t0 = s.w.now; s.ev_('EVAC reset'); d = s.p.dip; s.e.reset(); s.p.dip, s.p.nc_only, s.p.lvfit, s.p.t_heat, s.p.pir, s.p.v4pos = d, 3, 1, 0, 3.4, 0; s.run(3); s.ok(not s.last['HT'], 'HT is off'); s.start(); return s
def bus_lost():
    """FIS loses power with HT on: the bus stops. Does EVAC still protect? Then the water stops."""
    s = Sem().start().ht_on(); s.t0 = s.w.now; s.w['FIS'].on = False; s.ev_('FIS off'); s.run(5); s.ok(s.last['HT'] and s.last['V4 open'], 'pumping and HT go on without the bus'); _set(cw_ok=0)(s); s.run(3); s.ok(not s.last['HT'], 'HT is off'); return s
def _s2(on, t=20):
    s = Sem(s2=on); s.run(t); s.ok(1, 'fault code %02X' % s.last['fault']); return s
def s2_157():
    """S2-1, 5, 7 ON as in the 2022 video, FH11 empty."""
    return _s2((1, 5, 7))
def s2_1567():
    """S2-1, 5, 6, 7 ON as in the first photo of 2026."""
    return _s2((1, 5, 6, 7))
def vv3_dead():
    """The VV3 output (pin 67) does not switch: pump-down with S2-1 and S2-7 ON."""
    s = Sem(); _set(mon_stuck=1 << 7, pir=.4)(s); s.until(lambda: s.e.peek(0xF833), 60); s.run(2); return s


ALL = {k: v for k, v in list(globals().items()) if callable(v) and getattr(v, '__module__', '') == __name__ and v.__doc__ and k[0].islower() and k not in ('lv_sim_struct',)}
if __name__ == '__main__':
    a = sys.argv[1:]
    if len(a) == 1: P('##', a[0], '-', ALL[a[0]].__doc__.strip()); ALL[a[0]]().show(); P()
    else:
        with ThreadPoolExecutor(max(1, os.cpu_count() * 3 // 4)) as ex:
            for r in ex.map(lambda n: subprocess.run([sys.executable, '-B', __file__, n], capture_output=True, text=True), a or ALL): print(r.stdout, r.stderr[-1200:], sep='', end='', flush=True)
