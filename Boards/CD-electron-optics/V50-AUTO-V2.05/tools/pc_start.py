#!/usr/bin/env python3
"""Plays a recorded start of the PC software into the EOS emulator, gives the V50 everything that was on the bus, and then runs focus.

  python3 -B pc_start.py EOS_VERSION eos_board.so V50_VERSION START_UP_LIST [SECONDS_PER_COMMAND]
  python3 -B pc_start.py V1.34 eos_board.so V2.05 ../../../../Communication/pc-to-hardware/listings/start-up-5.26.txt

Build eos_board.so from tools/eos_board.c of the same EOS version (its first lines say how). It answers one question: does a
real start give the V50 the lens setting first and the stigmators after it, as focus needs? (see stig_follows in conditions.py)
Give each command at least 0.15 s. A real bus is not faster, and EOS V1.23 stops answering at 0.06 s in this emulator."""
import glob, os, re, sys
ev, so, vv, lst = sys.argv[1:5]; pace = float(sys.argv[5]) if len(sys.argv) > 5 else 0.15
HERE = os.path.dirname(os.path.abspath(__file__)); B = os.path.join(HERE, '..', '..')
sys.path[:0] = [os.path.join(B, 'V50-AUTO-' + vv, 'tools'), os.path.join(B, 'EOS-' + ev, 'tools')]
import eos_sim
from conditions import HT_ON, KV, Direct, Scene, focus, scene, send

rom = glob.glob(os.path.join(B, '..', '..', 'Firmware', '*', 'CD', 'EOS-CD-U17-%s-*.bin' % ev))[0]
cmds = [bytes.fromhex(m[1]) for m in (re.search(r'\[\d\] ((?:[0-9A-F]{2} )*[0-9A-F]{2})(?:\s|$)', l) for l in open(lst)) if m]
cmds = [c for c in cmds if len(c) % 2 == 0]
s = eos_sim.Sim(open(rom, 'rb').read(), so); eos = lambda ev: [('EOS', bytes.fromhex(x)) for x in eos_sim.tx(ev)]
bus = eos(s.boot)
for c in cmds: bus.append(('PC', c)); bus += eos(s.cmd(c.hex(), pace, 0))
bus += eos(s.cmd('6F22', 3, 0))
last = max(i for i, (w, b) in enumerate(bus) if b[:2] == b'\x1f\x06' and w == 'PC')
print('%d commands of the PC, %d messages of EOS. Lens, stigmators and kV after the last table entry:' % (len(cmds), sum(w == 'EOS' for w, _ in bus)))
print('  ' + ' | '.join('%s %s' % (w, b.hex(' ', 2)) for w, b in bus[last + 1:] if b[0] in (0x80, 0x89, 0x8A, 0x8B, 0x0A, 0x0B, 0)))
m = scene(20, state=False)
for w, b in bus:
    if len(b) <= 40 and b[0] != 0x6F: send(m, [b[i] << 8 | b[i + 1] for i in range(0, len(b) - 1, 2)], s=0.002)
m.run(seconds=3); v = Direct(m).var; send(m, *HT_ON); m.sp = Scene(m, m.rb(KV), 20, noise=.05); m.mag = 0x50; send(m, [0x8D50])
for i in (1, 2): e, t, _ = focus(m); print('  focus %d: stigmators %03X/%03X, %.1f s, error %.1f counts (the sample is best at 800/800)' % (i, m.dac(0, 0xD, 0x800), m.dac(0, 0xC, 0x800), t, e))
