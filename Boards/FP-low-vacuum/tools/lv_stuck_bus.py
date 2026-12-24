#!/usr/bin/env python3
"""The fault of lv_stuck.py on the whole simulated bus, with the real programs of all boards. No PC software.
usage: lv_stuck_bus.py [starts per version, default 24]       about 25 minutes on 24 processors
Automatic control runs. A command is put into the receive queue of LV at every 10 us around a real pressure report. Nothing else is made by hand.
When the queue broke, 20 s more are run. If it stands still, the PC asks EOS for its version (6F22), as a test whether the bus still works."""
import multiprocessing as mp, os, random, sys, warnings
warnings.simplefilter('ignore')
from collections import Counter
H=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,H); sys.dont_write_bytecode=True
import lv_bus as B, lv_queue as Q
RD,WR,RING=0xF7E5,0xF7E8,0xF7C4                    # V1.07. In V1.04 everything sits 2 lower, B.m() does that
OLD=('FIS132','AUTO205','EOS123','HT118','EVAC201')     # terminus' boards for V1.04. V1.07 runs with Filipe's
def put(b,h):
    d=bytes.fromhex(h); base,r,w=((0xF80B,0xF832,0xF833) if b.new else (0xF809,0xF830,0xF831)); p=b.n.peek(w)
    for x in bytes([len(d)])+d: b.n.poke(base+p,x); p=(p+1)%32
    b.n.poke(w,p)
def state(b): return b.m(RD),b.m(WR),bytes(b.m(RING+i) for i in range(32))
def sound(b):
    p,w,r=state(b)
    while p!=w:
        L=r[p]; h=''.join('%02X'%r[(p+1+i)%32] for i in range(min(L,31)))
        if L>31 or not Q.good(h) or L+1>(w-p)%32: return False
        p=(p+1+L)%32
    return True
def forked(f,*a):
    r,w=os.pipe(); k=os.fork()
    if not k:
        try: x=repr(f(*a))
        except BaseException as e: x=repr('error %r'%e)
        os.write(w,x.encode()); os._exit(0)
    os.close(w); x=b''
    while True:
        y=os.read(r,65536)
        if not y: break
        x+=y
    os.close(r); os.waitpid(k,0); return eval(x)
def last(b): return b.n.peek(0xF8C5 if b.new else 0xF8BF)
def report_at(b):                                  # moment of the next pressure report
    t=b.now; n=len(b.w.tap.out); q=last(b)
    while b.now<t+3:
        b.w.run(.0002)
        if last(b)!=q: return b.now
def attempt(b,dt,cmd):
    b.w.run(dt); put(b,cmd); b.w.run(.004)
    if sound(b): return None
    ff=255 in state(b)[2]; b.w.run(20); S=set()
    for i in range(16): b.w.run(.5); q,w2,r2=state(b); S.add(q)
    if len(S)>1 or q==w2: return 'moves on',ff,None
    t=b.now; b.pc('6F22',.8); a=b.said(t,'EOS')
    while not a and b.now<t+15: b.w.run(.5); a=b.said(t,'EOS')
    return 'still at %02X'%r2[q],ff,'bus works' if a and b.now<t+1 else 'EOS answers late, within 15 s' if a else 'BUS STOPPED, no answer in 15 s',q,r2.hex()
def job(j):
    v,k=j; R=random.Random('%s%d'%(v,k)); b=J0[v]; b.lv(); b.P.gain=R.uniform(.75,1.25); b.P.tau=R.uniform(1.5,6)
    for i in range(R.randint(1,3)): b.auto(R.randint(10,130)); b.w.run(R.uniform(2,15))
    t=forked(report_at,b); C=Counter(); X={}
    if not t: return v,Counter({('','no report'):1}),X
    b.w.run(max(0,t-b.now-.0016))
    for c in ('7103','6F31','714201'):
        for i in range(0,180):
            r=forked(attempt,b,i*1e-5,c); C[c,'moments']+=1
            if r: a=('error',r[:200]) if isinstance(r,str) else r[:3]; C[c,a]+=1; X.setdefault(a[::2],(k,c,i)+tuple(r[3:]))
    return v,C,X
if __name__=='__main__':
    n=int(sys.argv[1]) if len(sys.argv)>1 else 24; J0={'LV104':B.B('LV104',boards=OLD),'LV107':B.B('LV107')}; T={}; E={}
    with mp.get_context('fork').Pool(max(1,(os.cpu_count() or 2)*3//4),maxtasksperchild=1) as P:
        for v,C,X in P.imap_unordered(job,[(v,k) for k in range(n) for v in J0],1): T.setdefault(v,Counter()).update(C); E.setdefault(v,{}).update(X)
    for v in J0:
        print(v)
        for c in('7103','6F31','714201',''):
            for (a,r),z in sorted(T[v].items(),key=str):
                if a==c: print('  %-6s %6d  %s'%(a,z,r if isinstance(r,str) else ', '.join(str(x) for x in (r[0],'FF was in the ring' if len(r)>1 and r[1] else 'no FF in the ring',r[2] if len(r)>2 else '') if x)))
        for a,x in sorted(E[v].items(),key=str):
            if a[0]!='moves on': print('  example, %s: start %d, %s at %d0 us, reading position and queue: %s'%(', '.join(map(str,a)),x[0],x[1],x[2],' '.join(map(str,x[3:]))))
