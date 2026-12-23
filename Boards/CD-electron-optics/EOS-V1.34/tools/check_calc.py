#!/usr/bin/env python3
"""Compare the digital half of eos_calc.py with the real program: random kV, focus, AFC, magnification and dynamic focus settings.
usage: check_calc.py ROM eos_board.so [number of random series]       works with the ROM and board file of V1.23 or V1.34"""
import sys,os,random
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from eos_sim import Sim,io,tx
from eos_calc import Digital,stig_table,afc_entry
from concurrent.futures import ProcessPoolExecutor
rom=open(sys.argv[1],'rb').read(); D=Digital(rom)
def last(e,n): v=io(e,n); return v[-1] if v else None
def job(seed):
    R=random.Random(seed); s=Sim(rom,sys.argv[2]); bad=[]; n=0
    for _ in range(3):
        kv=R.randrange(55); s.cmd('00%02X'%kv,4,0)
        for _ in range(12):
            ol=R.randrange(1000,4096) if R.random()<.8 else R.randrange(4096); af=R.choice([2048,2048,R.randrange(4096)]); code=R.randrange(0x88); amt=R.randrange(256)
            s.cmd('1000%04X'%af,.5,0); a=s.cmd('0900%04X'%ol,1.2,0); w=[int(x[4:],16) for x in tx(a) if x[:4]=='1F00'][-1]; raw=[int(x[4:],16) for x in tx(a) if x[:4]=='6800'][-1]
            wd,v=D.wd(kv,ol,af); a=s.cmd('0D%02X'%code,.6,0); u=D.mag(kv,code,wd,D.strength(kv,ol,af)); c=int([x for x in tx(a) if x[:2]=='8D'][-1][2:],16)
            got=(w,raw,c,(last(a,'range')-1)&3,last(a,'mag A'),last(a,'scan corr A')); want=(wd,v&0xffff,u[0],u[2],u[3],u[4]); n+=1
            if D.strength(kv,ol,af)>>31: got,want=got[:1]+got[2:],want[:1]+want[2:]      # lens so weak that the strength is negative: message 6800 is meaningless and can be off by one
            if got!=want: bad.append((kv,ol,af,code,got,want))
            s.cmd('0C%02X'%amt,.2,0); a=s.cmd('4A01',.4,0); g=(last(a,'wobbler/DFU amplitude'),last(a,'CE latch')); e=D.dfu(kv,c,wd,amt)
            if g!=e: bad.append(('dynamic focus',kv,c,wd,amt,g,e))
            s.cmd('4A00',.2,0); a=s.cmd('4901',.3,0); g=last(a,'wobbler/DFU amplitude'); e=D.wobbler(kv,c)
            if g!=e: bad.append(('wobbler',kv,c,g,e))
            s.cmd('4900',2.5,0)
    return n,bad
def job_tables(seed):
    """stigmator and AFC alignment tables: fill them with random values in RAM, then compare for random kV and focus. Addresses: V1.34, or 1A lower in V1.23"""
    R=random.Random(seed); s=Sim(rom,sys.argv[2]); o=0 if tx(s.cmd('6F22'))==['EF22010304011026'] else 0x1a; bad=[]; n=0
    t=[[[R.randrange(4096) for _ in range(7)] for _ in range(8)] for _ in 'XY']; a=[R.randrange(256) for _ in range(18)]
    for i in (0,1):
        for k in range(8):
            for w in range(7): q=0xf950-o+28*k+4*w+2*i; s.L.emu_poke(q,t[i][k][w]>>8); s.L.emu_poke(q+1,t[i][k][w]&255)
    for i,x in enumerate(a): s.L.emu_poke(0xfa30-o+i,x)
    for _ in range(12):
        kv=R.randrange(55); s.cmd('00%02X'%kv,4,0)
        for _ in range(4):
            ol=R.randrange(1500,3900); e=s.cmd('0900%04X'%ol,1.5,0); wd=D.wd(kv,ol,2048)[0]; r,c=afc_entry(kv,wd); n+=1
            got=(s.w(0xf7be),s.w(0xf7c0),last(e,'AFC align 75'),last(e,'AFC align 74')); want=(stig_table(t[0],kv,wd),stig_table(t[1],kv,wd),a[6*r+2*c],a[6*r+2*c+1])
            if got!=want: bad.append(('tables',kv,ol,got,want))
    return n,bad
if __name__=='__main__':
    with ProcessPoolExecutor() as p: N=int(sys.argv[3]) if len(sys.argv)>3 else 48; r=list(p.map(job,range(N)))+list(p.map(job_tables,range(N//3+1)))
    b=[y for x in r for y in x[1]]; print('%d random settings, %d differences'%(sum(x[0] for x in r),len(b))); print('\n'.join(map(str,b[:10])))
