#!/usr/bin/env python3
"""Whole sessions of the virtual microscope (vscope.py), each written as a readable timeline.

usage: sessions.py --sw FOLDER [--out FOLDER] [name ...]      (no name = all, several at a time)
FOLDER holds JEOL's PC software 5.26, unpacked: lib/_SEM32.DLL, windows/*.INI, sem/_SEMMGR32.EXE (Tools/isz_extract.py).
Lines:  PC      function of SEM32.DLL that is called, as the main window would do it
        BOARD   what a board really does (valves, HT, states)
        bus     message on the RS485 bus, sender first
        window  message from SEMMGR32.EXE to the main window
A line with PASS or FAIL is a check. Pump times, gun and sample are invented, see vscope.py."""
import argparse, contextlib, io, os, shutil, sys, tempfile, traceback
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import vscope, busdecode as bd
from concurrent.futures import ProcessPoolExecutor

def items(s, t0=0):
    d, it = bd.Decoder(), []
    for t, b, _ in s.w.tap.out:
        if b is not None: it += d.feed(t, b if b >= 0 else -b - 1)
    return [i for i in it + d.flush() if i.t is not None and i.t >= t0]
def report(s, every=True):
    """The timeline. Repeats of a status answer are counted, not listed."""
    o = [(t, 'BOARD   ' + x if not x.startswith(('PC', 'PASS', 'FAIL', '--')) else x) for t, x in s.ev]; last = {}
    for i in items(s, s.t0):
        if i.kind == 'message': o.append((i.t, 'bus     ' + i.text))
        elif i.kind in ('refused', 'reset') and i.t > 8: o.append((i.t, 'bus     ' + i.text))
        elif i.kind in ('order',) and i.t < 9: o.append((i.t, 'bus     ' + i.text))
    if s.pc526:
        for t, x in s.pc526.boxes and [(s.w.now, 'BOX ' + ': '.join(map(str, b))) for b in s.pc526.boxes] or []: o.append((t, 'window  ' + x))
        o += [(t, 'window  message %X, %X, %X to the main window' % tuple(m)) for t, *m in s.pc526.gui if t >= s.t0]
        o += [(t, 'debug   ' + x) for t, x in s.pc526.text if s.debug and x and 'Time =' not in x and 'UM_BROADCAST' not in x]
    out, prev, n = [], None, 0
    for t, x in sorted(o, key=lambda x: x[0]):
        if t < s.t0: continue
        if x == prev: n += 1; continue
        if n: out.append('%9s  (%d times more)' % ('', n))
        out.append('%9.2f  %s' % (t, x)); prev, n = x, 0
    return '\n'.join(out)

def scope(pc=True, start=True, **k):
    s = vscope.Scope(sw=SW if pc else False, **k); s.debug = False
    if pc:
        s.run(8); s.pc_start()
        s.ok(not s.pc526.boxes, 'PC software started without an error box')
    if start: s.ok(s.until(s.ready, 200), 'HT READY')
    s.run(2); return s
def say(s, x): s.ev_('----- ' + x)
def beam(s, kv=20000, mm=20):
    """HT on at 20 kV with a filament setting that gives a beam in the invented gun. Returns the objective value that is in focus."""
    s.dll('sem_SetAccvAbs', kv); s.run(4); s.dll('sem_SetFilaAbs', 0x50); s.run(1); s.dll('sem_SetHT', 1); s.run(5)
    s.ok(s.last['HT'], 'HT is on')
    g = lambda r: s.a.m.reg[0].get(r, 0x80); s.gunbest = (g(0x31), g(0x35), g(0x30), g(0x34)); s.a.m.beam(s.a.m)
    code = s.regs()[0x11] ; return s.sample_at(mm, code)

# ---- sessions
def start():
    """Power on with a hot diffusion pump, PC on, pump-down to HT READY, all settings of Filipe's floppy."""
    s = scope(); s.debug = True; return s
def day():
    """A normal day: HT on, scan speeds, focus by hand, automatic functions, picture, HT off, vent, pump down again, PC software closed."""
    s = scope(); s.t0 = s.w.now; ol = beam(s); s.a.m.passes = 0
    for v in (0, 1, 2): say(s, 'scan speed %d' % v); s.dll('sem_SetScanSpeed', v); s.run(3)
    say(s, 'magnification and focus'); s.dll('sem_SetMagAbs', 0x18); s.run(1); s.dll('sem_SetOLCrsAbs', ol - 20); s.run(2)
    for f, x in (('sem_StartACB', 'automatic contrast and brightness'), ('sem_StartAFD', 'automatic focus'), ('sem_StartASD', 'automatic stigmator')):
        say(s, x); s.a.m.passes = 0; s.dll(f); s.run(4); s.until(lambda: not s.busy(), 90); s.run(2)
        r = s.regs(); s.ev_('%s: objective %s (in focus at %d), contrast %s, brightness %s, stigmators %s %s, %d sampling passes' % (x, r.get(0x32), ol, r.get(0x80), r.get(0x81), r.get(0x40), r.get(0x41), s.a.m.passes))
    say(s, 'freeze'); s.dll('sem_SetFreeze', 1); s.run(3); s.dll('sem_SetFreeze', 0); s.run(2)
    say(s, 'HT off, then vent'); s.dll('sem_SetHT', 0); s.run(3); s.ok(not s.last['HT'], 'HT is off'); s.dll('sem_StartVent'); s.until(lambda: s.last['V6'], 60); s.run(8)
    say(s, 'pump down'); s.dll('sem_StartEvac'); s.until(lambda: not s.last['READY'], 3); s.ok(s.until(s.ready, 200), 'HT READY again'); s.run(3)
    say(s, 'PC software is closed'); s.pc_stop(); s.run(40); return s
def gun():
    """Automatic gun functions: filament saturation, tilt and shift, with the invented gun."""
    s = scope(); s.t0 = s.w.now; beam(s); s.gunbest = tuple(x + d for x, d in zip(s.gunbest, (8, -6, 5, 7)))
    for f in ('sem_StartAFS', 'sem_StartAGA', 'sem_StartAGC'):
        say(s, f); s.dll(f); s.run(5); s.until(lambda: not s.busy(), 300); s.run(3); r = s.regs()
        s.ev_('filament %s, tilt %s %s, shift %s %s, beam now %.2f' % tuple([r.get(0x12)] + [s.a.m.reg[0].get(x) for x in (0x31, 0x35, 0x30, 0x34)] + [s.a.m.beam(s.a.m)]))
    s.dll('sem_SetHT', 0); s.run(5); return s
def lowvac():
    """Low vacuum: change over, pressures, HT on, back to high vacuum."""
    s = scope(); s.t0 = s.w.now; say(s, 'low vacuum'); s.dll('sem_SetVacuumMode', 1); s.until(lambda: s.last['LV mode'] == 1, 40); s.ok(s.until(s.ready, 200), 'HT READY in low vacuum'); s.run(3)
    for p in (30, 100, 1):
        say(s, '%d Pa' % p); s.dll('sem_SetPressureAdjMode', 1); s.dll('sem_SetPressureAuto', p); s.dll('sem_StartSearch'); s.run(5); s.until(lambda: s.l.peek(0xF849) == 1, 100); s.ev_('chamber %.0f Pa, needle %.0f, VV2 %s' % (s.q.p, s.q.needle, 'open' if s.last['VV2'] else 'closed'))
    s.dll('sem_SetHT', 1); s.run(5); s.ok(s.last['HT'], 'HT is on in low vacuum'); s.dll('sem_SetHT', 0); s.run(3)
    say(s, 'high vacuum'); s.dll('sem_SetVacuumMode', 0); s.until(lambda: s.last['LV mode'] == 0, 40); s.ok(s.until(s.ready, 200), 'HT READY'); return s
def vent_ht_on():
    """VENT with HT still on."""
    s = scope(); s.t0 = s.w.now; beam(s); s.dll('sem_StartVent'); s.until(lambda: s.last['V6'], 60); s.run(5); s.ok(not s.last['HT'] and s.maxlag <= 5, 'HT went off before any valve moved'); return s
def ready_stuck():
    """The same, but the HT READY line to the HT board is stuck closed (invented fault)."""
    s = scope(); s.t0 = s.w.now; beam(s); s.stuck = True; s.ev_('fault: HT READY line stuck closed'); s.dll('sem_StartVent'); s.until(lambda: s.last['V6'], 60); s.run(10)
    s.ev_('HT is %s while air is let in' % ('STILL ON' if s.last['HT'] else 'off')); return s
def fail(what, act, secs=40, ht=True):
    s = scope(); s.t0 = s.w.now
    if ht: beam(s)
    say(s, what); n = len(s.scsi_log); act(s); s.run(secs); err = [x for x in s.scsi_log[n:] if x[4] != (0, 0)]
    s.ev_('SCSI commands since: %d, of them with an error: %d %s' % (len(s.scsi_log) - n, len(err), err[0][4] if err else '')); s.ev_('HT is %s, FIS tells the PC: %s' % ('on' if s.last['HT'] else 'off', 'on' if s.regs().get(0x10) else 'off')); return s
def board(name, secs=4):
    def f(s): s.w[name].on = False; s.run(secs); s.ev_(name + ' gets power again'); s.w[name].reset(); s.w[name].on = True; s.join()
    return f
def eos_restarts(): "EOS restarts with HT on."; return fail('EOS without power for 4 s', board('EOS'))
def ht_restarts():
    """HT board restarts with HT on at 5 kV. Then the operator switches HT on again."""
    s = scope(); s.t0 = s.w.now; beam(s, 5000); say(s, 'HT board without power for 4 s'); board('HT')(s); s.run(20)
    s.ev_('HT is %s, FIS tells the PC: %s, kV code in the HT board %02X' % ('on' if s.last['HT'] else 'off', 'on' if s.regs().get(0x10) else 'off', s.h.peek(0xF8FF)))
    for v in (0, 1): s.dll('sem_SetHT', v); s.run(4); s.ev_('HT is %s, kV code in the HT board %02X, output DAC %02X of FF' % ('on' if s.last['HT'] else 'off', s.h.peek(0xF8FF), s.h.L.get_latch(0)))
    return s
def auto_restarts(): "AUTO restarts with HT on."; return fail('AUTO without power for 4 s', board('AUTO'))
def fis_restarts(): "FIS restarts with HT on."; return fail('FIS without power for 4 s', board('FIS'))
def new_pc(s, crash):
    if crash: say(s, 'the PC crashes, and starts again after 20 s')
    s.pcon = False; s.run(20); s.new_pc(); s.pcon = True; s.pc_start(); s.run(70)
    r = s.regs(); s.ev_('PC runs again. HT is %s, FIS tells the PC: %s. kV code in the HT board %02X, register 11 %02X, filament setting in the HT board %02X, register 12 %02X' % ('on' if s.last['HT'] else 'off', 'on' if r.get(0x10) else 'off', s.h.peek(0xF8FF), r.get(0x11, 0), s.h.L.get_latch(1), r.get(0x12, 0) & 255))
def fis_and_pc():
    """FIS restarts with HT on, then the PC is restarted, as its message "Disconnected" suggests. What does it show?"""
    s = scope(); s.t0 = s.w.now; beam(s); say(s, 'FIS without power for 4 s'); board('FIS')(s); s.run(10); say(s, 'the operator restarts the PC'); new_pc(s, False)
    for v in (1, 0): s.dll('sem_SetHT', v); s.run(4); s.ev_('HT is %s, FIS tells the PC: %s' % ('on' if s.last['HT'] else 'off', 'on' if s.regs().get(0x10) else 'off'))
    s.ok(not s.last['HT'], 'HT is off after ON and OFF'); return s
def pc_crashes():
    """The PC crashes with HT on and is started again."""
    s = scope(); s.t0 = s.w.now; beam(s); k = s.h.peek(0xF8FF); new_pc(s, True)
    s.ok(s.last['HT'] and s.h.peek(0xF8FF) == 0 != k, 'HT stayed on, and the start of the PC changed the kV to that of the last normal exit (here 30 kV)'); return s
def pc_closes():
    """The PC software is closed normally and started again. Which kV does it set?"""
    s = scope(); s.t0 = s.w.now; beam(s); k = s.h.peek(0xF8FF); s.dll('sem_SetHT', 0); s.run(3); s.pc_stop(); new_pc(s, False)
    s.ok(k and s.h.peek(0xF8FF) == k and not s.last['HT'], 'HT is off, and the kV is the one used before the exit'); return s
def long_day():
    """Ten minutes of mixed work at random, to count refusals and interruptions."""
    import random
    r = random.Random(5); s = scope(); s.t0 = s.w.now; beam(s); t = s.w.now
    while s.w.now < t + 600:
        f, a = r.choice([('sem_SetScanSpeed', (r.randrange(4),)), ('sem_SetMagAbs', (r.choice((24, 100, 1000, 5000, 20000)),)), ('sem_SetOLCrsAbs', (r.randrange(1800, 3000),)), ('sem_SetContFineRel', (r.choice((-8, 8)),)), ('sem_SetBrtFineRel', (r.choice((-8, 8)),)), ('sem_SetFreeze', (r.randrange(2),)), ('sem_SetFilaAbs', (r.randrange(0x40, 0x60),)), ('sem_StartACB', ())])
        s.dll(f, *a); s.run(r.choice((.05, .1, .3, 1, 5, 12)))
    n = items(s, t); s.ev_('%d messages, %d refused, %d new log-ins in %.0f s' % (sum(i.kind == 'message' for i in n), sum(i.kind == 'refused' for i in n), sum(i.kind == 'order' for i in n), s.w.now - t)); return s
def lv_dies():
    """The LV board stops for good."""
    def f(s): s.w['LV'].on = False
    return fail('LV board dead', f, 60)
def auto_hangs():
    """AUTO waits for ever: the end-of-sampling signal is missing."""
    def f(s): s.a.m.sampling = False; s.dll('sem_StartAFD')
    return fail('automatic focus without the end-of-sampling signal', f, 60)
def water():
    """Cooling water stops."""
    def f(s): s.p.cw_ok = 0
    return fail('cooling water stops', f, 60)
def burnt():
    """The filament breaks with HT on."""
    def f(s): s.g[1] = 0
    return fail('filament breaks', f)
def overcurrent():
    """The load current rises far above normal (discharge)."""
    def f(s):
        s.g[3] = 255; s.until(lambda: any('HT Message' in x for _, x in s.pc526.text), 10); s.ev_('SEMMGR32.EXE tells the main window: load current too high. The main window then sends HT OFF:'); s.dll('sem_SetHT', 0)
    return fail('load current very high', f, 5)
def scsi_out():
    """SCSI cable out with HT on. Who switches HT off?"""
    def f(s): s.link = False
    return fail('SCSI cable out', f, 60)
def eos_hangs():
    """The image is being moved with the joystick when the focus wobbler goes off, with HT on. EOS can hang, and then nothing from the PC arrives. Which way of switching HT off still works?"""
    s = scope(); s.t0 = s.w.now; beam(s); eos = s.w['EOS'].name
    for k in range(12):                             # whether it hangs depends on the moment
        s.dll('sem_SetOLWobb', 1); s.run(1); s.dll('sem_SetFineShiftPoint', 7, 1); s.run(.3 + .17 * k); s.dll('sem_SetOLWobb', 0); s.run(4); n = len(s.w.tap.out); s.run(1)
        if not any(w == (eos,) and b for _, b, w in s.w.tap.out[n:]): break
        s.dll('sem_SetFineShiftPoint', 0, 0); s.run(3); s.t0 = s.w.now
    else: s.ev_('EOS did not hang in 12 tries'); return s
    off = lambda x: s.ev_('%s: HT is %s, FIS tells the PC: %s' % (x, 'STILL ON' if s.last['HT'] else 'off', 'on' if s.regs().get(0x10) else 'off'))
    say(s, 'EOS has hung'); s.run(60); off('after 60 s more'); s.dll('sem_SetHT', 0); s.run(10); off('HT OFF in the program'); s.dll('sem_StartVent'); s.run(10); off('Vent in the program')
    s.press(1); s.run(5); off('EVAC button'); say(s, 'key switch to START: every board is reset')
    for n in ('FIS', 'AUTO', 'EOS', 'HT', 'EVAC', 'LV'): s.w[n].reset()
    s.join(); s.run(.05); off('START'); s.ok(not s.last['HT'], 'HT is off after START'); s.run(12); return s
ALL = [start, day, gun, lowvac, vent_ht_on, ready_stuck, eos_restarts, ht_restarts, auto_restarts, fis_restarts, fis_and_pc, pc_crashes, pc_closes, long_day, lv_dies, auto_hangs, water, burnt, overcurrent, scsi_out, eos_hangs]


def one(a):
    global SW
    vscope.cobus.TMP = tempfile.mkdtemp(prefix='vscope_')               # own compiled boards, so that sessions do not disturb each other
    name, SW, out = a; f = globals()[name]; e = io.StringIO(); s = None
    try:
        with contextlib.redirect_stdout(e): s = f(); txt = report(s)
        s.save(os.path.join(out, name + '.bus'))
    except BaseException: txt = 'STOPPED\n' + traceback.format_exc()
    with open(os.path.join(out, name + '.txt'), 'w') as g: g.write('# %s: %s\n\n%s\n' % (name, f.__doc__.splitlines()[0], txt))
    shutil.rmtree(vscope.cobus.TMP, True)
    return name, txt.count('PASS'), txt.count('FAIL'), 'STOPPED' in txt


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); p.add_argument('--sw', required=True); p.add_argument('--out', default='.'); p.add_argument('--jobs', type=int, default=8); p.add_argument('name', nargs='*')
    A = p.parse_args(); os.makedirs(A.out, exist_ok=True)
    with ProcessPoolExecutor(A.jobs, max_tasks_per_child=1) as ex:
        for r in ex.map(one, [(n, A.sw, A.out) for n in A.name or [f.__name__ for f in ALL]]): print('%-14s %d passed, %d failed%s' % (r[0], r[1], r[2], ', STOPPED' if r[3] else ''), flush=True)
