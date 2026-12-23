#!/usr/bin/env python3
"""The two serial links of the PC, with the real programs at both ends.

usage: panel_stage.py --sw FOLDER --okb OKB-ROM.bin | --stage STAGE-ROM.bin        FOLDER as for sessions.py
  --okb    keys and knobs: panel firmware V1.02 -> OKB.EXE 5.26 -> SEM32.DLL -> FIS V3.14 -> bus. Prints what reaches the boards
  --stage  whole moves: MS.EXE 5.26 -> stage firmware JV4.01 with a model of the motors. Prints bytes, end position and the way there
Keys that OKB.EXE passes to the main window (messages 4CB to 4CD) are carried out here as the main window does. No port is opened."""
import argparse, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); BD = os.path.join(HERE, '../../../Boards'); sys.path[:0] = [HERE, os.path.join(HERE, '../../pc-to-hardware/tools')]


def okb(sw, rom):
    import subprocess, tempfile, vscope
    T = os.path.join(BD, 'HJ-operation-panel/OKB-V1.02/tools'); so = tempfile.mktemp(suffix='.so')
    subprocess.run(['cc', '-O2', '-shared', '-fPIC', '-I', os.path.join(HERE, '../../../Tools'), '-o', so, T + '/okb_board.c'], check=True)
    keep, sys.argv = sys.argv, ['okb_pc.py', sw + '/sem/_OKB.EXE', rom, so]; sys.path.insert(0, T)
    import okb_pc as P
    vscope.cobus.TMP = tempfile.mkdtemp(prefix='vscope_')
    s = vscope.Scope(sw=sw); s.run(8); s.pc_start(); s.until(s.ready, 200); s.run(3); s.dll('sem_SetHT', 1); s.run(3)
    main = {'4CB 4D 1': ('sem_SetScanSpeed', 0), '4CD 6 10001': ('sem_SetFreeze', 1), '4CC 2 0': ('sem_StartACB',), '4CC 1 0': ('sem_StartASD',), '4CC 0 0': ('sem_StartAFD',), '4CB 31 0': ('sem_StartPhoto',)}
    main.update({'4CB 15 %d' % i: ('sem_SetScanSpeed', i + 1) for i in range(4)})
    def do(what, act):
        o = P.fresh(ini=P.AXES); o.state['PrdStatus'] = 1; o.out(); act(o); calls = o.out(); t0 = s.w.now; done = []
        for c in calls:
            if c.startswith('message'): f = main.get(c[8:])
            else: n, a = c.rstrip(')').split('('); f = ('sem_' + n,) + tuple(int(x) for x in a.split(',') if x)
            if f and 'Stage' not in f[0]:
                try: s.dll(*f); done.append('%s%s' % (f[0], f[1:]))
                except (KeyError, StopIteration): done.append(f[0] + ' (not in the library)')
        s.run(1.5); s.until(lambda: not s.busy(), 60); s.run(1); d = vscope.busdecode.Decoder(); it = []
        for t, b, _ in s.w.tap.out:
            if b is not None and t >= t0: it += d.feed(t, b if b >= 0 else -b - 1)
        print('%-26s OKB.EXE: %s\n%26s bus: %s' % (what, ', '.join(calls) or 'nothing', '', '; '.join(' '.join(i.text.replace('sends ', '').split()) for i in it if i.kind == 'message') or 'nothing'), flush=True)
    for k in P.KEY: do(k, lambda o: P.key(o, k))
    for k, (i, b) in P.KNOB.items(): do(k + ' knob, one step', lambda o: (P.E.okb_edge(i, b, 1), o.run(.05), P.E.okb_edge(i, b, 0), o.run(.05)))
    do('joystick, image shift', lambda o: (P.E.okb_joy(180, 128), o.run(.4), P.E.okb_joy(128, 128), o.run(.3)))


def stage(sw, rom):
    import pathlib; sys.path.insert(0, os.path.join(BD, 'EF-motor-stage/STAGE-JV4.01/tools'))
    import stage_sim, stage as ms
    for axes, r, name in ((2, 0, 'XY'), (3, 0, 'XYZ'), (3, 1, 'XYR')):
        B = stage_sim.Stage(stage_sim.build(), open(rom, 'rb').read(), []); B.fresh(axes, r)
        P = ms.Stage(sw + '/sem/_MS.EXE', sw + '/windows'); got, log = b'', []
        def write(h, p, n, w, o):
            b = bytes(P.mu.mem_read(p, n)); log.append(b); B.send(b); P.mu.mem_write(w, struct.pack('<I', n)) if w else None; B.run(n * 10 / 19200); return 1
        def read(h, p, n, r, o):
            nonlocal got
            t = B.L.now()
            while len(got) < n and B.L.now() - t < 1 + .05 * n: B.run(.002); got += B.tx()
            b, got = got[:n], got[n:]; P.mu.mem_write(p, b); P.mu.mem_write(r, struct.pack('<I', len(b))); return 1
        P.w_WriteFile, P.w_ReadFile, P.w_Sleep = write, read, lambda n: B.run(n / 1e3)
        P.call(0x4102d0, 2); buf = P.alloc(64); kind = B.ask(b'C'); print('\n%s stage fitted. C -> %r' % (name, kind))
        pos = {b'1': (0x410b70, 'XY'), b'2': (0x410c00, 'XYZ'), b'3': (0x410c90, 'XYR')}[kind]; P.mu.mem_write(0x41c06e, struct.pack('<H', kind[0]))
        def where(): P.call(pos[0], buf); return P.cstr(buf).split() if isinstance(P.cstr(buf), str) else P.cstr(buf)
        for use, val in (((1, 1, 0, 0, 0), (1.5, -2.25, 0, 0, 0)), ((1, 0, 0, 0, 0), (-3, 0, 0, 0, 0)), ((0, 0, 0, 1, 0), (0, 0, 0, 20, 0)), ((1, 1, 0, 1, 0), (0, 0, 0, 10, 0)), ((0, 0, 0, 0, 1), (0, 0, 0, 0, 90)), ((1, 1, 0, 0, 1), (4, 4, 0, 0, 10))):
            if use[3] and kind != b'2' or use[4] and kind != b'3': continue
            P.mu.mem_write(0x41cc18, b'\0' * 16); log.clear(); a = B.where(); P.call(0x402e10, P.alloc(64, struct.pack('<5h5f', *use, *val))); sent = b''.join(log); t = B.L.now(); lo, hi, rest = B.where(), B.where(), 0
            while rest < 20 and B.L.now() - t < 200: B.run(.05); p = B.where(); lo, hi = list(map(min, lo, p)), list(map(max, hi, p)); rest = 0 if any(B.dac()) else rest + 1
            print('  asked %s %s: sent %r, from %s to %s in %.1f s, lowest %s, highest %s, MS.EXE reads %r' % (''.join(n for n, u in zip('XYTZR', use) if u), [v for v, u in zip(val, use) if u], sent, a, B.where(), B.L.now() - t - 1, lo, hi, where()), flush=True)


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); p.add_argument('--sw', required=True); p.add_argument('--okb'); p.add_argument('--stage'); A = p.parse_args()
    if A.stage: stage(A.sw, A.stage)
    if A.okb: okb(A.sw, A.okb)
