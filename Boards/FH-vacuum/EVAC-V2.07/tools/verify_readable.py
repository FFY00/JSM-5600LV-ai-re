#!/usr/bin/env python3
"""Confirm two dumps agree on every block Filipe's chip could already read.
usage: verify_readable.py FULL.bin OLD.bin
FULL is the new complete image; OLD is the earlier A10-stuck read. Only the blocks that
were readable before (address bit A10 = 0, below C000) are compared, so a match proves the
join or the new chip did not alter the program. Both files are only read."""
import sys,os
sys.dont_write_bytecode=True
ROM=0xC000
def load(n):
    d=open(n,'rb').read()
    return d[:ROM].ljust(ROM,b'\xff')
if __name__=='__main__':
    if len(sys.argv)!=3: sys.exit(__doc__)
    full,old=load(sys.argv[1]),load(sys.argv[2])
    diffs=[a for a in range(ROM) if not (a>>10)&1 and full[a]!=old[a]]
    if diffs:
        print('MISMATCH in %d readable byte(s); first at %04X (full %02X, old %02X)'
              %(len(diffs),diffs[0],full[diffs[0]],old[diffs[0]])); sys.exit(1)
    print('OK: all readable blocks (A10=0, below C000) match')
