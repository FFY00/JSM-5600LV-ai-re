#!/usr/bin/env python3
"""Check an H8/338 dump for a stuck address or data line, before trusting it.
usage: check_dump.py DUMP.bin [ANOTHER_READ.bin]
Looks only at 0000-BFFF, the ROM of the H8/338. The rest of a 128 KB read is filler."""
import sys
ROM=0xC000
def check(name):
    m=open(name,'rb').read()[:ROM]; bad=[]
    for k in range(1,15):
        s=1<<k; same=total=0
        for a in range(0,ROM-2*s+1,2*s):
            for p,q in zip(m[a:a+s],m[a+s:a+2*s]):
                if p!=255 or q!=255: total+=1; same+=p==q
        if total and same/total>0.9: bad.append('A%d'%k)
    ones,zeros=255,0
    for v in m: ones&=v; zeros|=v
    if ones: bad.append('data bits always 1: %02X'%ones)
    if zeros!=255: bad.append('data bits always 0: %02X'%(255-zeros))
    print(name,'BAD: '+', '.join(bad) if bad else 'no stuck line found'); return m,bool(bad)
r=[check(n) for n in sys.argv[1:]]
if len(r)==2: print('reads identical in 0000-BFFF:',r[0][0]==r[1][0])
sys.exit(any(b for _,b in r))
