#!/usr/bin/env python3
"""Check an H8/338 dump for a stuck address or data line, before trusting it.
usage: check_dump.py DUMP.bin [ANOTHER_READ.bin]
If only A10 is stuck it also says which half the file holds. Two such halves can be joined with join_halves.py.
Looks only at 0000-BFFF, the ROM of the H8/338. The rest of a 128 KB read is filler."""
import sys
ROM=0xC000
def check(name):
    m=open(name,'rb').read()[:ROM]; bad=[]
    if len(m)<ROM: bad.append('shorter than 48 KB')
    else:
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
        if m[:2]!=b'\x01\x5e': bad.append('start is %s, not the usual reset vector 015e'%m[:2].hex())
    text=[]
    if 'A10' in bad:
        low=m[:2]==b'\x01\x5e'
        text.append('A10 stayed at %s: the file holds the %s'%(('0','lower half (0000-03FF, 0800-0BFF, ...), the one already known') if low else ('1','UPPER half (0400-07FF, 0C00-0FFF, ...), if the rest of the read is good')))
        if not low:
            bad=[b for b in bad if not b.startswith('start is')]
            if bad==['A10']: text.append('this can be the missing half: join it with the old dump, see join_halves.py')
    i=m.find(bytes.fromhex('7906ef25'))
    if i>0:
        d,y,v=[m[i-k:i-k+2].hex() for k in(16,10,4)]                # pushed before EF25: month and day, version and year, format
        text.append('version record near %04X: %s %s %s = V%s.%s, year %s, date %s-%s'%(i,v,y,d,v[1],y[:2],y[2:],d[:2],d[2:]))
    print(name); print('  '+('BAD: '+', '.join(bad) if bad else 'no stuck line found')); [print('  '+t) for t in text]
    return m,bad,text
if __name__=='__main__':
    r=[check(n) for n in sys.argv[1:]]
    if len(r)==2: print('reads identical in 0000-BFFF:',r[0][0]==r[1][0])
    sys.exit(any(x[1] for x in r))
