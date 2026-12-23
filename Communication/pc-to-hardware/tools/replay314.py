#!/usr/bin/env python3
"""Let the real PC library (SEM32.DLL 5.26) start up against the real FIS firmware V3.14 (Filipe's NP board), both emulated.

Usage: replay314.py SEM32.DLL INI-FOLDER [normal | no-bus | silent-eos]
normal      EOS, HT, AUTO, EVAC and LV are on the bus and report every value at their next turn
no-bus      EVAC is missing, so the bus never starts
silent-eos  EOS is on the bus but never reports anything
The boards are simple stand-ins: they use the real bus driver, but they only send back the value they were given.
A run is stopped after 130 s of microscope time, because the main window of 5.26 gives up after 120 s.
"""
import sys, os, collections
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, HERE + '/../../../Boards/NP-image-memory/FIS-V3.14/tools']
from sem32emu import Sem32
import fisemu314
from scenarios314 import frames

BOARD = {1: 0x25, 2: 0x24, 3: 0x22, 4: 0x21, 5: 0x31}
how = sys.argv[3] if len(sys.argv) > 3 else 'normal'
m = fisemu314.Machine([a for a in BOARD.values() if not (how == 'no-bus' and a == 0x25)]).boot(); m.run(4_000_000); t0 = m.now
lost, tries = [], [None, 0]; to = [0]; stat = collections.Counter(); slow = 0


class TooLong(Exception): pass


def report(d):
    """The report that FIS V3.14 waits for after the message d."""
    c = d[0]
    if c == 0x1E: return bytes([c, d[1] + 0x80 if d[1] < 0x10 else d[1]]) + d[2:]
    return bytes([c + 0x80 if c < 0x1E else c + 0x60 if 0x20 <= c < 0x40 else c]) + d[1:]


def attach(n):
    step = n.step
    def f():
        step()
        while n.got:
            d = bytes(n.got.pop(0))                                        # sometimes with a 00 in front
            if len(to) > 1 and d == b'\0' + to[1]: d = d[1:]
            if to[0] == n.addr and len(to) > 1 and d == to[1] and not (how == 'silent-eos' and n.addr == 0x22): n.send(report(d)); to[:] = [0]
    n.step = f
for n in m.nodes: attach(n)


def device(tgt, cdb, data, want):
    global slow
    if tgt != 3: return None, b'', b''
    if m.now - t0 > 130_000_000: raise TooLong
    fa = cdb[0] == 0xFA
    if fa and data[1]: to[:] = [BOARD.get(data[0], 0), bytes(data[4:])]
    t = m.now; st, rd, took = m.scsi(list(cdb), data) if data else m.scsi(list(cdb)); slow = max(slow, m.now - t)
    sense = m.scsi([3, 0, 0, 0, 18, 0])[1] if st == 2 else b''
    key = '%02X' % cdb[0] + (' flag %d' % data[1] if fa else ''); code = ' code %02X' % sense[12] if len(sense) > 12 else ''
    stat[key, '%s%s' % (st, code)] += 1
    if fa:
        tries[:] = [bytes(data), tries[1] + 1 if tries[0] == bytes(data) else 1] if st else [None, 0]
        if tries[1] == 8: lost.append(data[4:].hex()); tries[:] = [None, 0]
    if code in (' code 81', ' code 82'): m.run(100_000)                    # the library waits this long before it tries again
    return st, rd, sense
s = Sem32(sys.argv[1], sys.argv[2], device)
try: r = 'returned %s' % s.call('sem_InitSystem')
except TooLong: r = 'NOT FINISHED'
print(how + ': sem_InitSystem', r, 'after %.0f s of microscope time | message boxes: %s' % ((m.now - t0) / 1e6, s.boxes or 'none'))
print('   commands and answers:', ', '.join('%s: %s x%d' % (a, b, n) for (a, b), n in sorted(stat.items())))
m.run(5_000_000)                                                            # let the queue run empty
f = [x for x in frames(m, t0).split('; ') if 'FIS sends' in x]
print('   given up after 8 tries: %d' % len(lost), ' '.join(lost[:12]))
print('   messages from FIS on the bus: %d, slowest command %.2f s' % (len(f), slow / 1e6)); print('   first:', '; '.join(f[:5]))
if r != 'NOT FINISHED': print('   model type', s.call('sem_GetSemType'), '| hardware type', s.call('sem_GetHdwType'))
