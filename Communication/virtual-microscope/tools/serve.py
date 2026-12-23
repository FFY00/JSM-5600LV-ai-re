#!/usr/bin/env python3
"""JEOL's complete PC software against the real board programs.

    JEOL's programs in Wine -> wnaspi32.dll of Software/tools/virtual-sem -> TCP port 5600 -> this program (vscope.py)

It takes the place of virtual_sem.py there and speaks the same protocol. Install the Wine side as described in Software/tools/virtual-sem.
usage: serve.py [--port 5600] [--log FILE] [--cold] [--hours N]
Lines typed while it runs:
    show                 what the boards did and said since the last time
    regs                 all FIS values that are not 0
    bus FILE             save the bus traffic, for busdecode.py
    off LV, on LV        unplug a board, or bring it back (it restarts)
    press VENT           a button of the vacuum panel (EVAC, VENT, LV, or STOP = EVAC and VENT together)
    plant cw_ok 0        a value of the invented vacuum plant (names in evac_sim.py)
    msg 6304             put a message on the bus as if the PC had sent it
    quit
Needs python3 with unicorn and pefile, and gcc. JEOL's PC files are not needed here."""
import argparse, os, select, socket, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import vscope


def need(c, k):
    b = b''
    while len(b) < k:
        q = c.recv(k - len(b))
        if not q: raise ConnectionError
        b += q
    return b


def main():
    a = argparse.ArgumentParser(); a.add_argument('--port', type=int, default=5600); a.add_argument('--log'); a.add_argument('--cold', action='store_true'); a.add_argument('--hours', type=float, default=1)
    A = a.parse_args(); log = open(A.log, 'w', buffering=1) if A.log else None
    s = vscope.Scope(sw=False, hot=not A.cold); s.run(9)                      # the bus is up after about 7 s
    L = socket.socket(); L.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1); L.bind(('127.0.0.1', A.port)); L.listen(16)
    print('ready', flush=True); conns, inp = [], [sys.stdin]; end = time.time() + 3600 * A.hours; w0 = time.time() - s.w.now; seen = s.w.now
    while time.time() < end:
        r, _, _ = select.select([L] + conns + inp, [], [], 0)
        for c in r:
            if c is L: q = L.accept()[0]; q.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1); conns.append(q); continue
            if c is sys.stdin:
                w = sys.stdin.readline().split()
                if not w: inp = []; continue
                try:
                    if w[0] == 'quit': return
                    if w[0] == 'show': s.t0 = seen; s.show(); seen = s.w.now
                    if w[0] == 'regs': print(' '.join('%02X=%X' % x for x in s.regs().items() if x[1]))
                    if w[0] == 'bus': s.save(w[1])
                    if w[0] == 'off': s.w[w[1]].on = False
                    if w[0] == 'on': s.w[w[1]].reset(); s.w[w[1]].on = True; s.join()
                    if w[0] == 'press': s.press({'EVAC': 1, 'VENT': 2, 'LV': 8, 'STOP': 3}[w[1]])
                    if w[0] == 'plant': setattr(s.p, w[1], type(getattr(s.p, w[1]))(float(w[2])))
                    if w[0] == 'msg': s.pc(*bytes.fromhex(w[1]))
                except Exception as e: print('?', repr(e))
                sys.stdout.flush(); continue
            try:
                h = need(c, 8); n = int.from_bytes(h[4:], 'little'); cdb = need(c, h[2]); data = need(c, n) if h[3] == 2 else b''
                t = s.w.now
                try: st, rd, x = s.device(h[1], cdb, data, n)
                except vscope.pcmod.Late: st, rd, x = 8, b'', b''             # busy
                st = 0xFF if st is None else st; rd = bytes(rd)
                if log and (cdb[0] != 0xD0 or st): print('%.3f %.3f' % (t, s.w.now), cdb.hex(' '), '|', data[:40].hex(' '), '|', st, x.hex(), '|', len(rd), rd[:24].hex(), file=log)
                c.sendall(bytes([st, len(x)]) + len(rd).to_bytes(4, 'little') + x + rd)
            except (ConnectionError, OSError): conns.remove(c); c.close()
        d = time.time() - w0 - s.w.now
        if d > .01: s.step()
        elif not r: time.sleep(.002)
        if d > 2: w0 = time.time() - s.w.now                                  # too slow: do not try to catch up


if __name__ == '__main__': main()
