#!/usr/bin/env python3
"""Join two EVAC dumps with A10 stuck: one read with A10 at 0 (lower blocks) and one with A10 at 1 (upper blocks).
usage: join_halves.py LOWER.bin UPPER.bin OUT.bin
The inputs are only read. OUT must not exist yet. Bytes from C000 up are filler and are written as FF.
Checks: each file is stuck at A10 only, the halves differ, and the program fits together where one half meets the other."""
import sys,os
sys.dont_write_bytecode=True
HERE=os.path.dirname(os.path.abspath(__file__)); sys.path[:0]=[HERE,os.path.join(HERE,'../../../../Tools')]
import h8dis as D, check_dump
ROM=0xC000
def fit(m):
    """how well the two halves fit: (calls from one half into the other, of these onto a routine start, border instructions, bad ones)"""
    ins={}; calls=set(); todo=[m[2*v]<<8|m[2*v+1] for v in D.VEC]; todo=[t for t in todo if 0x15e<=t<ROM]
    bad=set(); border=set()
    while todo:
        a=todo.pop()
        while a not in ins and 0x15e<=a<ROM-4 and not a&1:
            n,t,f,g=D.dec(m,a); ins[a]=n
            if f=='bad' or t.startswith('.word'): bad.add(a); break
            if (a^(a+n))&0x400: border.add(a)
            if f=='call':
                todo.append(g)
                if (a^g)&0x400: calls.add(g)
            elif f in('cond','jmp') and g is not None: todo.append(g)
            if f in('jmp','ret'): break
            a+=n
    start=sum(m[g:g+2] in(b'\x6d\xf0',b'\x6d\xf1',b'\x6d\xf2',b'\x6d\xf3',b'\x6d\xf4',b'\x6d\xf5',b'\x6d\xf6') for g in calls)
    over=sum(1 for a,n in ins.items() if n==4 and a+2 in ins)    # two readings of the same bytes
    return len(ins),len(calls),start,len(border),len(bad),over
if __name__=='__main__':
    if len(sys.argv)!=4: sys.exit(__doc__)
    lo,up,out=sys.argv[1:]
    if os.path.exists(out): sys.exit('OUT exists already, choose a new name')
    a,ba,_=check_dump.check(lo); b,bb,_=check_dump.check(up)
    if ba!=['A10'] or a[:2]!=b'\x01\x5e': sys.exit('REFUSED: LOWER is not a read with A10 at 0')
    if not bb: sys.exit('Not needed: UPPER is a complete dump by itself')
    if bb!=['A10'] or b[:2]==b'\x01\x5e': sys.exit('REFUSED: UPPER is not a read with only A10 stuck, at 1')
    odd=sum(b[i]!=b[i^0x400] for i in range(ROM))//2
    if odd: print('WARNING: %d bytes differ inside the block pairs of UPPER, so A10 or the read was not steady'%odd)
    m=bytes((b if i&0x400 else a)[i] for i in range(ROM))
    n,c,s,bo,bad,ov=fit(m)
    print('joined: %d instructions; %d of %d calls between the halves reach a routine start; %d places where the program runs over a block border; %d bad instructions, %d overlaps'%(n,s,c,bo,bad,ov))
    ok=not odd and n>10000 and c>40 and s>=.9*c and bad<=2 and ov<=5
    print('RESULT: '+('the halves fit together' if ok else 'THE HALVES DO NOT FIT, do not use the file as a dump'))
    if ok: open(out,'xb').write(m+b'\xff'*(0x20000-ROM)); print('written:',out)
    sys.exit(not ok)
