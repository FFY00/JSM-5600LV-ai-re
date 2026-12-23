#!/usr/bin/env python3
"""Random messages and faults for LV V1.04 and V1.07, to find anything the chosen scenarios miss.
usage: lv_fuzz.py [runs] [seconds of microscope time]     prints only what breaks a rule, and a count
Rules: no unknown instruction; the program goes on reading messages; no needle move in HV mode except by 7101, 7103, 7106, 7116;
every state variable keeps a defined value; the needle ends at the position the program believes in."""
import os, random, subprocess, sys, tempfile
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
import lv_odd
H=lv_odd.H
W=['4402','4404','4404','4404','6303','6304','6304','6305','4304','4324','4322','4310','4311','71040004','71040002','71040084','71000001','71000001','71000000','71010001','71010001','71010000','71020000','71020001','7103','71160001','711600FF','71160000','71430001','71430000','714201','714200','7141FF','6F31','6F99','6700','4300','63FF','7199','710A','0000','FFFF']
STATE={0xF847:(0,1),0xF848:(0,1),0xF849:(0,1),0xF84A:(0,1),0xF84B:(0,1,2),0xF84C:(0,1,2),0xF84D:(1,2),0xF84F:(0,1),0xF852:(0,1),0xF853:(0,1),0xF8BB:(0,1),0xF8BC:(0,1,2)}
def run(j):
    v,so,seed,secs=j; r=random.Random(seed); b=lv_odd.Box(v,so); bad=[]; hist=[]; b.P.evac=1; end=b.now()+secs
    while b.now()<end and len(bad)<3:
        k=r.random()
        if k<.55: m=r.choice(W)
        elif k<.8: m='7105%04X'%r.choice([0,1,2,5,7,10,13,14,20,30,50,100,130,140,200,270,271,500,65535,r.randrange(300)])
        elif k<.9: m='7106%04X'%r.randrange(256)
        elif k<.95: m='7140%02X%02X%02X'%(r.choice([r.randrange(50),50,255,200]),r.randrange(256),r.randrange(256))
        else:
            m=None; x=r.choice(['leak','gain','vented','stuck','trip','amp_dead','vv2']); val={'leak':r.choice([0,0,30,200]),'gain':r.choice([1,1,.3,1.5]),'vented':r.choice([0,0,1]),'stuck':r.choice([0,0,1]),'trip':1,'amp_dead':0,'vv2':r.choice([1,1,0])}[x]; setattr(b.P,x,val); hist.append('%s=%s'%(x,val))
        hv=b.m(0xF847)!=1; pos=b.pos
        if m:
            hist.append(m)
            try: b.s.send(m)
            except AssertionError: bad.append('receive queue stays full')
        b.run(r.choice([.02,.1,.1,.5,2,8])); 
        if m and hv and b.pos!=pos and m[:4] not in('7101','7103','7106','7116','4404') and not any(h[:4] in('7101','7103','7106','7116') for h in hist[-6:-1]): bad.append('needle moved in HV by %s: %d to %d'%(m,pos,b.pos))
        for a,ok in STATE.items():
            if not b.new and a>0xF880: continue
            if b.m(a) not in ok: bad.append('%04X = %d'%(a,b.m(a)))
        if b.s.L.emu_bad(): bad.append('unknown instruction at %04X'%(b.s.L.emu_bad()&0xffff)); break
        if bad and not bad[-1].endswith(']'): bad[-1]+=' after %s'%hist[-7:]
    b.P.stuck=0; b.P.trip=0; b.P.vented=0; t=b.now(); b.run(5)
    if (b.s.m(b.s.rx[2])-b.s.m(b.s.rx[1]))%32: bad.append('stopped reading messages after %s'%hist[-7:])
    b.lv(); b.host('71000000'); b.host('71060028'); b.run(1); b.host('71060032'); b.run(4)
    if b.pos!=50: bad.append('does not obey after 4404, 6304: position %d after %s'%(b.pos,hist[-7:]))
    return v,len(hist),bad
if __name__=='__main__':
    n=int(sys.argv[1]) if len(sys.argv)>1 else 40; secs=int(sys.argv[2]) if len(sys.argv)>2 else 400; d=tempfile.mkdtemp(prefix='lvfuzz_'); J=[]
    for v in lv_odd.ROM:
        so=os.path.join(d,v+'.so'); subprocess.run(['gcc','-w','-O2','-shared','-fPIC','-o',so,os.path.join(H,'..','LV-'+v,'tools','lv_board.c'),'-lm'],check=True); J+=[(v,so,s,secs) for s in range(n)]
    c=Counter(); q=Counter(); seen=Counter()
    with ProcessPoolExecutor(8) as x:
        for v,k,bad in x.map(run,J):
            c[v]+=k; q[v]+=bool(bad)
            for e in bad:
                key=(v,e.split(' after ')[0][:34]); seen[key]+=1
                if seen[key]<=2: print(v,e,flush=True)
    for v in c: print(v,'%d messages and faults in %d runs, %d runs broke a rule'%(c[v],n,q[v]))
