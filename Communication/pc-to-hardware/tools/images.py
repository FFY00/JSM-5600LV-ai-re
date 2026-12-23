#!/usr/bin/env python3
"""Picture transfer between the real PC library and the real FIS firmware, both emulated. Usage: images.py SEM32.DLL INI-FOLDER"""
import sys, os
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.environ.get('FISEMU', HERE + '/../../../Boards/NM-image-processor/FIS-V1.32/tools')]
from sem32emu import Sem32
from fisemu import Machine
from scenarios import FIXED
m = Machine(FIXED).boot(); m.run(4_000_000); log = []
def device(tgt, cdb, data, n):
    if tgt != 3: return None, b'', b''
    st, rd, took = m.scsi(list(cdb), data) if data else m.scsi(list(cdb)); log.append((cdb.hex(' '), n or len(data), st)); return st, rd, b''
s = Sem32(sys.argv[1], sys.argv[2], device); s.call('sem_InitCom')
for mode, w, h in (0, 640, 480), (1, 1280, 960), (2, 2560, 1920):
    m.scsi([0xD2, mode]); log.clear()                                    # FIS draws its own test picture
    r = s.call('sem_CreateDIB', mode)
    dib = s.u32(0x10055cbc); pix = bytes(s.mu.mem_read(dib + 0x428, w * h))
    top = pix[-w:]; raw = b''.join(m.scsi([0xE8, 0, 0, k, 0, 0, 0, 0, 0, 0])[1] for k in range((w * h + 65535) // 65536))[:w * h]
    print('mode %d: returned %d, %d reads, sizes %s, status %s' % (mode, r, len(log), sorted({x[1] for x in log}), sorted({x[2] for x in log})))
    print('   first and last command:', log[0][0], '|', log[-1][0])
    print('   header:', bytes(s.mu.mem_read(dib, 40)).hex(' '))
    print('   first line in FIS memory = last line of the bitmap (bitmaps are stored upside down):', top == raw[:w])
    print('   whole picture the same after turning it over:', b''.join(pix[i * w:(i + 1) * w] for i in reversed(range(h))) == raw)
    print('   first bytes of lines 0, 1, 2:', [raw[i * w:i * w + 8].hex() for i in range(3)], 'grey levels used:', len(set(raw)))
