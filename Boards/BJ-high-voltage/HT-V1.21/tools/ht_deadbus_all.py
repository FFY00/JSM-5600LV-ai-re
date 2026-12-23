#!/usr/bin/env python3
"""EOS hangs with HT on, all boards on one simulated wire. Then HT READY is lost for 5 ms, or every board is reset as by the key at START.
usage: ht_deadbus_all.py filipe|terminus ready|start steady|moving [tries]
  moving: the load current changes every 0.2 s while the bus is dead, so HT's send queue fills up
Based on EOS-V1.34/tools/eos_bus_hang.py, needs the same things. Not real: the key and HT READY are set by hand, EVAC V2.01 stands in for V2.07."""
import ctypes as C, os, sys
O = os.path.join(os.path.dirname(os.path.abspath(__file__)), *['..'] * 4); sys.path[:0] = [os.path.join(O, 'Communication/inter-board-bus/tools'), os.path.join(O, 'Tools')]
import scenarios as S
class Gun(C.Structure): _fields_ = [(n, C.c_int) for n in ('evac_ok', 'fil_ok', 'fil_min', 'load')]
fam, what, load = sys.argv[1:4]; N = int(sys.argv[4]) if len(sys.argv) > 4 else 6; mine = fam == 'filipe'
NAMES = ('FIS314', 'AUTO205', 'EOS134', 'HT121', 'EVAC201', 'LV107') if mine else ('FIS132', 'AUTO124', 'EOS123', 'HT118', 'EVAC201', 'LV104')
def send(x):
    b = bytes.fromhex(x)
    if mine: return S.pc(w, *b)
    m = w['FIS'].m; m.sc = c = {'cdb': [0xC0, 0, 0, 0, len(b) + 1, 0], 'out': b + b'\0', 'in': b'', 'took': 0}; m.ints |= 0x80; w.run(.5, lambda: 'done' in c); m.sc = None
on = lambda: not h.peek(0xFFC1) & 0x80
def wait_off(t): t0 = w.now; w.run(t, lambda: not on()); return None if on() else 1000 * (w.now - t0)
def heard(t0):                                      # reports about HT that went over the wire after t0
    b = bytes((x if x is not None and x >= 0 else 0) for t, x, who in w.tap.out if t >= t0 and who == (h.name,))
    return [m for m in ('4002', '4004', '6100') if bytes.fromhex(m) in b]
def dead(t):
    e = w.now + t; k = 0
    while w.now < e: G.load = 60 + 40 * (k % 2) if load == 'moving' else 60; k += 1; w.run(.2)
hung = 0
for k in range(N * 4):
    if hung == N: break
    w = S.wire(*NAMES, secs=14); n, h = w['EOS'], w['HT']; G = Gun.in_dll(h.L, 'G'); G.load = 60
    send('000A'); send('6000'); w.run(3); send('01C8'); w.run(.5); send('4001'); w.run(3)
    send('4901'); w.run(1); send('4900'); w.run(.5 + .013 * k); send('3D20005A'); w.run(3)
    L = len(w.tap.out); w.run(3)
    if sum(who == (n.name,) and b not in (None, 0) and 0x20 <= b < 0x80 for a, b, who in w.tap.out[L:]) > 12: continue
    hung += 1; dead(20); r = 'dead bus, HT on after 20 s: %s. ' % on(); t0 = w.now
    if what == 'ready':
        G.evac_ok = 0; t = wait_off(.005); w.run(max(0, t0 + .005 - w.now)); G.evac_ok = 1
        if t is None: t = wait_off(3)
        dead(10); r += 'HT off after %s ms, still off 10 s later with HT READY back: %s. ' % ('%.1f' % t if t is not None else 'NEVER', not on())
        t0 = w.now; n.reset(); w.run(8)
        r += 'After a reset of EOS: HT %s, HT reports %s. ' % ('ON' if on() else 'off', heard(t0) or 'nothing about it')
    else:
        for b in w.nodes.values(): b.reset()
        G.evac_ok = 0; G.fil_ok = 1; t = wait_off(3); w.run(8); G.evac_ok = 1; w.run(6)
        r += 'HT off %s ms after the release, off 14 s later with HT READY back: %s, HT reports %s. ' % ('%.1f' % t if t is not None else 'NEVER', not on(), heard(t0) or 'nothing about it')
    t0 = w.now; send('4001'); w.run(3); r += 'HT ON: %s, %s, kV latch %02X' % ('on' if on() else 'NO', heard(t0), h.L.get_latch(0) & 255)
    print('%s %s %s %d: %s' % (fam, what, load, hung, r), flush=True)
