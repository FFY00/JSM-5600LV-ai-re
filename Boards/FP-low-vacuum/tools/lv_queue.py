#!/usr/bin/env python3
"""Can a report sent from an interrupt break the send queue? LV V1.04 and V1.07.
usage: lv_queue.py [step in us [first us, last us]]
Nothing in the program is changed or forced. The machine is held just before a real pressure report (7107, sent by a
timer interrupt), and a command is put in at every moment around it. Messages leave one per 25 ms, as on the bus."""
import os, pickle, subprocess, sys, tempfile
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
import lv_odd
LEN={'7100':4,'7101':4,'7102':4,'7104':4,'7107':4,'7108':4,'7109':4,'7185':4,'7186':4,'7183':2,'710A':2,'7142':3,'71C1':5,'71CF':2,'EF31':8,'4312':2,'4314':2}
good=lambda x:LEN.get(x[:4])==len(x)//2
CMD=(('6F31','EF31','8 bytes, version'),('7103','7183','2 bytes, lock released'),('714201','7142','3 bytes, learning'),('71000001','7100','4 bytes, automatic'),('714105','71C1','5 bytes, one table entry'))
def one(s):                                        # the bus takes one message per turn
    b,r,w,z=s.tx; p=s.m(r)
    if p==s.m(w): return []
    n=s.m(b+p); d=bytes(s.m(b+(p+1+i)%z) for i in range(n%z)); s.L.emu_poke(r,(p+1+n)%z); return [d.hex().upper()]
def go(s,t):
    o=[]; e=s.now()+t
    while s.now()<e: s.L.emu_run(.025); o+=one(s)
    return o
def base(v,so):
    m=lv_odd.mod(v); s=m.Sim(open(os.path.join(lv_odd.OUT,'Firmware',lv_odd.ROM[v]),'rb').read(),so); s.lv(); s.host('71000000'); s.host('71060064'); s.run(20); s.P.tau=15; s.host('71060000'); s.run(4)   # slow, steady fall: a new value at every report
    while one(s): pass
    return s
def isolated(f,*a):                                # run f in a child, so the state of the board stays as it is
    r,w=os.pipe(); p=os.fork()
    if not p:
        try: d=pickle.dumps(f(*a))
        except BaseException as e: d=pickle.dumps('ERROR %r'%e)
        with os.fdopen(w,'wb') as h: h.write(d)
        os._exit(0)
    os.close(w)
    with os.fdopen(r,'rb') as h: d=h.read()
    os.waitpid(p,0); return pickle.loads(d)
def report_times(s):
    t=[]; w=s.tx[2]; old=s.m(w); e=s.now()+4
    while s.now()<e:
        s.L.emu_run(1e-5)
        if s.m(w)!=old: t.append(s.now()); old=s.m(w); s.L.emu_poke(s.tx[1],old)
    return t
def trial(s,dt,cmd,want):
    s.L.emu_run(dt); s.send(cmd); o=go(s,.3); s.send('6F31'); q=go(s,.3); sound=all(map(good,o+q)) and any(x.startswith('EF31') for x in q)
    return ('QUEUE BROKEN' if not sound else 'as it should be' if any(x.startswith(want) for x in o) else 'reply lost, queue still good'),o+q
def recovery(s,dt,cmd):                            # one version question a second: when does it answer properly again?
    s.L.emu_run(dt); s.send(cmd); go(s,.6); n=0
    for k in range(60):
        s.send('6F31'); q=go(s,1); n=n+1 if all(map(good,q)) and any(x.startswith('EF31') for x in q) else 0
        if n==3: return 'good again after %d s'%(k-1)
    return 'not good within 60 s'
def job(j):
    v,so,c,part,parts,step,A,Z=j; cmd,want,_=CMD[c]; s=base(v,so); t=isolated(report_times,s); s.L.emu_run(t[0]-s.now()-.004); r=[]
    while one(s): pass
    for i in range(part,int((Z-A)/step),parts): r.append((A+i*step,)+tuple(isolated(trial,s,(A+i*step)*1e-6,cmd,want)))
    br=[q[0] for q in r if q[1]=='QUEUE BROKEN']; return v,c,r,[b-a for a,b in zip(t,t[1:])],[isolated(recovery,s,x*1e-6,cmd) for x in br[::max(1,len(br)//3)][:3]]
if __name__=='__main__':
    step=float(sys.argv[1]) if len(sys.argv)>1 else 10; A,Z=map(float,sys.argv[2:4]) if len(sys.argv)>3 else (0,5000); d=tempfile.mkdtemp(prefix='lvq_'); J=[]
    for v in lv_odd.ROM:
        so=os.path.join(d,v+'.so'); subprocess.run(['gcc','-w','-O2','-shared','-fPIC','-o',so,os.path.join(lv_odd.H,'..','LV-'+v,'tools','lv_board.c'),'-lm'],check=True); J+=[(v,so,c,p,2,step,A,Z) for c in range(len(CMD)) for p in range(2)]
    R={}
    with ProcessPoolExecutor(12) as x:
        for v,c,r,g,h in x.map(job,J): q=R.setdefault((v,c),[[],g,[]]); q[0].extend(r); q[2].extend(h)
    for (v,c),(r,g,h) in R.items():
        r.sort(key=lambda q:q[0]); print('== %s command %s, answer %s. Reports every %.2f s, %d moments tried'%(v,CMD[c][0],CMD[c][2],min(g) if g else 0,len(r)))
        for k,n in Counter(q[1] for q in r).items(): e=next(q for q in r if q[1]==k); w=[q[0] for q in r if q[1]==k]; print('   %5.0f us  %-32s (%d to %d) e.g. %s'%(n*step,k,min(w),max(w),' '.join(e[2][:9])))
        if h: print('             after a break: '+', '.join('%s (%d of %d)'%(k,n,len(h)) for k,n in Counter(h).items()))
