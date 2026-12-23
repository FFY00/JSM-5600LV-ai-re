#!/usr/bin/env python3
"""Run the serial routines of JEOL's MS.EXE (motor stage program, 5.26) and print what they send.

Usage: stage.py MS.EXE INI-FOLDER
Uses the loader of sem32emu.py. The serial port is a Python stand-in; no port is opened.
"""
import sys, struct
import sem32emu as e
from sem32emu import *

e.NARGS.update(SetCommMask=2, SetCommState=2, GetCommState=2, SetCommTimeouts=2, SetTimer=4, KillTimer=2, OpenMutexA=3,
               PostQuitMessage=1, DefWindowProcA=4)


class Stage(Sem32):
    """MS.EXE is a program, not a DLL: load it, do not start it, call its routines directly."""
    def __init__(s, exe, inidir):
        s.tx, s.rx, s.calls, s.ports = [], b'', [], []
        orig = Sem32.call
        s.call = lambda *a, **k: 1                 # skip the DLL start-up of the parent class
        real = pefile.PE
        class NoExp(real):
            def __init__(p, *a, **k):
                real.__init__(p, *a, **k)
                if not hasattr(p, 'DIRECTORY_ENTRY_EXPORT'): p.DIRECTORY_ENTRY_EXPORT = type('x', (), {'symbols': []})
        e.pefile.PE = NoExp
        try: Sem32.__init__(s, exe, inidir, None)
        finally: e.pefile.PE = real
        del s.call
        s.call(0x41210a)                           # C run-time start-up, needed for number formatting
    def stub(s, mu, addr, size, u):
        n = s.names[(addr - STUB) // 4]
        if n.startswith('sem_'):
            sp = mu.reg_read(UC_X86_REG_ESP); a = struct.unpack('<3I', mu.mem_read(sp, 12)); s.calls.append((n, a[1], a[2]))
            mu.reg_write(UC_X86_REG_EAX, 0); mu.reg_write(UC_X86_REG_ESP, sp + 4); mu.reg_write(UC_X86_REG_EIP, a[0]); return
        Sem32.stub(s, mu, addr, size, u)
    def w_CreateFileA(s, name, *a): s.ports.append(s.cstr(name)); return 0x333
    def w_SetCommState(s, h, dcb):
        d = bytes(s.mu.mem_read(dcb, 28)); s.ports.append('baud %d, flags %08x, %d data bits, parity %d, stop %d' %
            (*struct.unpack_from('<II', d, 4), d[18], d[19], d[20])); return 1
    def w_WriteFile(s, h, p, n, w, o): s.tx.append(bytes(s.mu.mem_read(p, n))); return 1
    def w_ReadFile(s, h, p, n, r, o):
        s.mu.mem_write(p, s.rx[:n]); s.mu.mem_write(r, struct.pack('<I', len(s.rx[:n]))); return 1


if __name__ == '__main__':
    S = Stage(*sys.argv[1:3])
    S.call(0x4102d0, 2); print('port open (COM2):', *S.ports, sep='\n    ')
    T = S.alloc(16, b'12.345')
    def f(x): return struct.unpack('<I', struct.pack('<f', x))[0]
    for a, arg, n in [(0x410320, (), 'stop'), (0x410330, (5,), ''), (0x4103a0, (5,), ''), (0x410410, (T,), ''), (0x4104a0, (T,), ''),
        (0x410530, (T,), ''), (0x4105c0, (T,), ''), (0x410660, (T,), ''), (0x410700, (T,), ''), (0x4107a0, (), ''), (0x4107b0, (), ''),
        (0x4107c0, (T,), ''), (0x410840, (T,), ''), (0x4108c0, (T,), ''), (0x410940, (7, 9), ''), (0x4109e0, (5,), ''), (0x410a50, (5,), ''),
        (0x410ac0, (5,), ''), (0x410b30, (), '')]:
        S.tx.clear(); S.rx = b'1'; r = S.call(a, *arg); print('%08x  sent %r' % (a, b''.join(S.tx)))
    for a, n, r in ((0x410b70, 17, b'+12.345 +06.789\r\n'), (0x410c00, 23, b'x' * 23), (0x410c90, 21, b'x' * 21)):
        S.tx.clear(); S.rx = r; b = S.alloc(64); S.call(a, b); print('%08x  sent %r, takes %d bytes, keeps %r' % (a, b''.join(S.tx), n, S.cstr(b)))
    # whole moves: struct = five "move this axis" words (X Y T Z R) then five floats, in mm and degrees
    for ident, use, val in [('1', (1,1,0,0,0), (1.5,-2.25,0,0,0)), ('1', (1,0,0,0,0), (1.5,0,0,0,0)), ('1', (0,1,0,0,0), (0,3,0,0,0)),
        ('2', (1,1,0,1,0), (1.5,-2.25,0,20,0)), ('2', (0,0,0,1,0), (0,0,0,20,0)), ('3', (1,1,0,0,1), (1.5,-2.25,0,0,90)),
        ('3', (0,0,0,0,1), (0,0,0,0,90)), ('1', (0,0,0,1,1), (0,0,0,20,90))]:
        S.mu.mem_write(0x41c06e, struct.pack('<H', ord(ident))); S.mu.mem_write(0x41cc18, b'\0' * 16); S.tx.clear(); S.calls.clear()
        S.call(0x402e10, S.alloc(64, struct.pack('<5h5f', *use, *val)))
        print('move, stage type %s, axes XYTZR %s to %s: sent %r' % (ident, use, val, b''.join(S.tx)))
