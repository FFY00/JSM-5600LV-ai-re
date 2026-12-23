#!/usr/bin/env python3
"""Let the real PC library (SEM32.DLL 5.26) talk to the real FIS CPU firmware (V1.32), both emulated.

Usage: replay.py SEM32.DLL INI-FOLDER [--old]
--old rewrites each FA command as the older C0 form on the way, to see what FIS would do with the same messages.
"""
import sys, os, collections
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.environ.get('FISEMU', HERE + '/../../../Boards/NM-image-processor/FIS-V1.32/tools')]
from sem32emu import Sem32
from fisemu import Machine
from scenarios import FIXED, frames

old = '--old' in sys.argv
m = Machine(FIXED + [0x31]).boot(); m.run(4_000_000); t0 = m.now
stat = collections.Counter(); cmds = []
def device(tgt, cdb, data, n):
    if tgt != 3: return None, b'', b''
    c = list(cdb)
    if old and c[0] == 0xFA: data = data[4:] + b'\0'; c = [0xC0, 0, 0, 0, len(data), 0]
    st, rd, took = m.scsi(c, data) if data else m.scsi(c)
    sense = m.scsi([3, 0, 0, 0, 18, 0])[1] if st == 2 else b''
    m.run(40_000 if c[0] == 0xC0 else 2_000)
    cmds.append((cdb.hex(' '), data[:12].hex(' '), st, len(rd), took)); stat[('%02X' % cdb[0], st)] += 1
    return st, rd, sense
s = Sem32(sys.argv[1], sys.argv[2], device)
r = s.call('sem_InitSystem')
print('sem_InitSystem returned', r, '| message boxes:', s.boxes, '| model:', s.call('sem_GetSemType'), '| hardware type:', s.call('sem_GetHdwType'))
print('commands and SCSI status:', ', '.join('%s:%d x%d' % (a, b, n) for (a, b), n in sorted(stat.items())))
m.run(3_000_000)
f = frames(m, t0).split('; ')
print('messages on the board bus:', len(f) if f != ['no messages'] else 'none'); print('   ' + '; '.join(f[:12]))
print('first commands (command | data | status | bytes read | bytes taken):')
for x in cmds[:8]: print('   ' + ' | '.join(map(str, x)))
