#!/usr/bin/env python3
"""ACU V1.08 on one simulated wire with the real programs of Filipe's machine: FIS V3.14, AUTO V2.05, EOS V1.34, HT V1.21
and EVAC V2.01 (V2.07 is only half readable). Needs python3 with unicorn, and gcc.
usage: real_bus.py            (about a minute)
Messages "from the PC" are put in the send queue of FIS. HT READY is played by sending 6304 that way, because a real pump-down takes long."""
import ctypes as C, os, sys
H = os.path.dirname(os.path.abspath(__file__)); R = os.path.join(H, '..', '..', '..', '..')
sys.path[:0] = [os.path.join(R, 'Communication/inter-board-bus/tools'), os.path.join(R, 'Tools')]
import cobus, scenarios as S
P = lambda *a: print(*a, flush=True)
SKIP = (0x32, 0x21, 0x20, 0x22, 0x24, 0x25)
def frames(w, t0):
    """data frames on the wire: F1, length, message, checksum"""
    b = [(t, x, who) for t, x, who in w.tap.out if x is not None and x >= 0 and t >= t0 - 1e-9]; i = 0; o = []
    while i < len(b):
        n = b[i + 1][1] if b[i][1] == 0xF1 and i + 1 < len(b) else 99
        if n < 9 and i + n + 2 < len(b) and sum(x for _, x, _ in b[i + 1:i + n + 3]) & 255 == 0:
            o.append((b[i][0], b[i][2][0][:4].rstrip('0123456789'), bytes(x for _, x, _ in b[i + 2:i + 2 + n]).hex().upper())); i += n + 3
        else: i += 1
    return o
def step(w, what, act, secs=1.0):
    t = w.now; act(); w.run(secs); P('%-62s %s' % (what, '   '.join('%s:%s' % (a, m) for _, a, m in frames(w, t)) or 'nothing')); return frames(w, t)
def main():
    names = [n for n in S.FFY] + ['ACU108']; w = cobus.Wire(*names); acu, eos, evac = w['ACU'], w['EOS'], w['EVAC']
    var = lambda n, v: setattr(C.c_int.in_dll(acu.L, n), 'value', v)
    var('dip', 0xF3); var('inputs', 0xFF)            # S1-3 and S1-4 ON as on the photographed board, nothing connected
    w.run(9); P('9 s after power-on: 6000 sent by EOS:', any(m == '6000' for _, a, m in frames(w, 0)), '  ACU started:', bool(acu.peek(0xFFD0) & 0x40))
    step(w, 'HT READY is reported before the PC program has started', lambda: S.pc(w, 0x63, 4))
    f = step(w, 'PC sends the kV (0000 with code 0A), as at its start', lambda: S.pc(w, 0, 0x0A), 4)
    P('Start: options found (BCX, PCD, VSITF, ESITF, DMASW):', [acu.peek(0xF85C + i) for i in range(5)])
    lock = lambda: 'EVAC vent block = %d' % evac.peek(0xF83F)
    P('\nVent lock (EVAC keeps the block in F83F)'); P(lock())
    P('HT READY contacts closed: %d   <- 6304 came before the ACU had started: no block and no HT READY contact until the next 6304' % (acu.L.acu_latch(2) & 3 == 3))
    step(w, 'HT READY, lock inputs open', lambda: S.pc(w, 0x63, 4)); P(lock())
    step(w, 'external unit releases the lock', lambda: var('inputs', 0xF3)); P(lock())
    step(w, 'external unit locks again', lambda: var('inputs', 0xFF)); P(lock())
    step(w, 'RESET pressed on the EVAC board', evac.reset, 4); P(lock())
    step(w, 'HT READY again', lambda: S.pc(w, 0x63, 4), 2); P(lock(), ' <- the lock is still set at AT16')
    P('\nExternal scan'); ch = lambda: 'ACU switch external = %d' % (acu.L.acu_latch(1) >> 3 & 1)
    step(w, 'device on CH1 pulls EXT SCAN ENA low', lambda: var('inputs', 0xEF)); P(ch())
    step(w, 'PC changes the scan mode (4B01)', lambda: S.pc(w, 0x4B, 1)); P(ch(), ' <- EOS has left external scan without a message')
    step(w, 'PC sends 7501', lambda: S.pc(w, 0x75, 1))
    step(w, 'device lets go', lambda: var('inputs', 0xFF)); P(ch())
    P('\nTimes of external scan, 12 requests at different moments')
    on, off = [], []
    for i in range(12):
        w.run(.5 + i * .0137); t = w.now; var('inputs', 0xEF); w.run(.8); on += [x - t for x, a, m in frames(w, t) if m == '5A04'][:1]
        t = w.now; var('inputs', 0xFF); w.run(.8); off += [x - t for x, a, m in frames(w, t) if m == '5A02'][:1]
    P('line low to 5A04 from EOS:  %d answers, %.0f to %.0f ms' % (len(on), min(on) * 1e3, max(on) * 1e3)); P('line high to 5A02 from EOS: %d answers, %.0f to %.0f ms' % (len(off), min(off) * 1e3, max(off) * 1e3))
    P('Line released only shortly, then low again: is the beam given again?')
    for d in (.05, .1, .15, .2, .3, .5):
        n = 0
        for i in range(5):
            var('inputs', 0xEF); w.run(.8 + i * .0171); var('inputs', 0xFF); w.run(d); var('inputs', 0xEF); w.run(1); n += acu.peek(0xF85B) == 1
            var('inputs', 0xFF); w.run(.8)
        P('  released for %3.0f ms: %d of 5' % (d * 1e3, n))
    P('\nFIS restarts alone (the ACU keeps running)')
    k = w.now; w['FIS'].reset(); w.run(12); step(w, 'kV change after it', lambda: S.pc(w, 0, 0x09), 3)
    P('ACU messages since the restart of FIS:', ' '.join(m for _, a, m in frames(w, k) if a == 'ACU') or 'none', '  <- the options are not announced again')
    P('\nACU board fails or is unplugged while running')
    t = w.now; acu.on = False; w.run(3); b = [x for x in w.tap.out if x[0] > t + 1]; P('bytes on the wire from 1 to 3 s after:', len(b), 'senders', sorted({n for x in b for n in x[2]}))
    k = [m for _, a, m in frames(w, t + .5)]; P('data messages in that time:', len(k)); t = w.now; S.pc(w, 0x6F, 0x25); w.run(1); P('version request to EVAC is answered:', any(m.startswith('EF25') for _, a, m in frames(w, t)))
    acu.reset(); var('dip', 0xF3); acu.on = True; t = w.now; w.run(4); S.pc(w, 0x6F, 0x25); w.run(1); P('after the ACU is back:', any(m.startswith('EF25') for _, a, m in frames(w, t)), '  options:', [acu.peek(0xF85C + i) for i in range(5)])
    step(w, 'next kV change', lambda: S.pc(w, 0, 0x0B), 2); P('options:', [acu.peek(0xF85C + i) for i in range(5)])
if __name__ == '__main__': main()
