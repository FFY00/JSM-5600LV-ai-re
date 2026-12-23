#!/usr/bin/env python3
"""When can a timer report break the EOS send queue, for how long is the moment dangerous, and does EOS recover?
usage: eos_queue.py ROM eos_board.so [step in us]      works for V1.34 and V1.23, each with its own eos_board.so
The program is not changed or forced. The turn that carries a command is given a little later each time, in steps over 8 ms, so that the answer is queued at every moment around a real report.
Every result is compared with the messages of the same command sent long before the report."""
import ctypes as C,os,pickle,sys
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
import eos_sim
# name, commands before it, first word of the report
REP={'focus report':(('09000900',),0x1F00,.6),'image shift step':(('4C00','4C80','4C22'),0x8F00,.25),'lens ramp':(('4811',),0x4812,1.9)}
CMD=(('0D40','2 bytes'),('6F22','8 bytes, version'),('15000F52','4 bytes'))
def isolated(f,*a):                                # run f in a child process, so that the state of the board stays as it is
    r,w=os.pipe(); p=os.fork()
    if not p:
        try: d=pickle.dumps(f(*a))
        except BaseException as e: d=pickle.dumps('ERROR %r'%e)
        with os.fdopen(w,'wb') as h: h.write(d)
        os._exit(0)
    os.close(w)
    with os.fdopen(r,'rb') as h: d=h.read()
    os.waitpid(p,0); return pickle.loads(d)
def put(s,dt,c):                                   # queue the command LEAD before the report; it leaves with the next turn, which node 20 gives dt later than usual
    G=C.c_int.in_dll(s.L,'turn_gap'); s.run(.1-LEAD); s.take(); s.L.eos_frame(bytes.fromhex(c),len(c)//2); G.value=40000+int(dt*1e7); s.run(.02+dt); G.value=40000
def offset(s,dt,c,word,lead):                      # ms from the report to the answer, both when they are queued
    global LEAD
    LEAD=lead; n=s.L.emu_nev(); put(s,dt,c); s.run(.05); e=s.L.emu_ev(); L=[(e[i].t,e[i].a) for i in range(n,s.L.emu_nev()) if e[i].kind==6]; r=[t for t,a in L if a==ANS[c]]; p=[t for t,a in L if a==word]
    return min(((x-y)*1e3 for x in r for y in p),key=abs) if r and p else 99
def question(s,t): s.take(); s.L.eos_frame(bytes.fromhex('6F22'),2); s.run(t); return eos_sim.tx(s.take())
def queued(s,word,t,lead):                              # time of the next report with this first word
    s.run(lead); n=s.L.emu_nev(); s.run(t); e=s.L.emu_ev(); return next(e[i].t for i in range(n,s.L.emu_nev()) if e[i].kind==6 and e[i].a==word)
def trial(s,dt,c): put(s,dt,c); s.run(.9); a=eos_sim.tx(s.take()); s.L.eos_frame(bytes.fromhex('4C00'),2); s.run(.5); return a,question(s,.4)
def recovery(s,dt,c,how):
    put(s,dt,c); s.run(.9); s.L.eos_frame(bytes.fromhex('4C00'),2); s.run(.5); ok=0
    if how=='log-in': s.L.eos_master(1); s.run(1)
    for k in range(60):
        q=question(s,1); ok=ok+1 if q==[VER] else 0
        if ok==3: return 'good after %d s'%(k-1)
    return 'not good within 60 s'
CYCLE=8000    # us. More would reach the turn time-out of EOS, 18 ms after the end of its own turn
ANS={'0D40':0x8D40,'6F22':0xEF22,'15000F52':0x9500}; LEAD=.02
VER=''
def start(rom,so,rep):
    global VER
    s=eos_sim.Sim(open(rom,'rb').read(),so,boot=5); VER=eos_sim.tx(s.cmd('6F22',.4,0))[0]; pre,word,t=REP[rep]
    for c in pre: s.cmd(c,.05,0)
    s.run(t-.05)
    T=isolated(queued,s,word,1.6,.1); s.run(T-s.L.emu_now()-.1); return s
def job(j):
    rom,so,rep,c,part,parts,step=j; s=start(rom,so,rep); word=REP[rep][1]; global LEAD
    LEAD=min((x*1e-3 for x in range(10,95)),key=lambda l:abs(isolated(offset,s,0,c,word,l)+4)); span=[isolated(offset,s,d*1e-6,c,word,LEAD) for d in (0,CYCLE)]
    base=Counter(isolated(trial,s,0,c)[0]); r=[]; assert VER in isolated(trial,s,0,c)[1]
    for dt in [x*step for x in range(part,int(CYCLE/step),parts)]:
        a,b=isolated(trial,s,dt*1e-6,c); g=Counter(a)
        bad=any(x not in base and x[:2] not in ('8E','8F','1F','68','8A','8B','47','48','89','90') for x in g) or any(len(x)!=8 and x not in base for x in g) or VER not in b
        r.append((dt,'QUEUE BROKEN' if bad else 'good' if not base-g else 'message lost, queue good',a[:6]))
    br=[x[0] for x in r if x[1]=='QUEUE BROKEN']; h=[(w,isolated(recovery,s,x*1e-6,c,w)) for x in br[::max(1,len(br)//2)][:2] for w in('waiting','log-in')]
    return rep,c,r,h,span
if __name__=='__main__':
    rom,so=sys.argv[1:3]; step=float(sys.argv[3]) if len(sys.argv)>3 else 10; P=8; R={}
    with ProcessPoolExecutor(min(16,os.cpu_count())) as p:
        for rep,c,r,h,span in p.map(job,[(rom,so,rep,c,i,P,step) for rep in REP for c,_ in CMD for i in range(P)]): q=R.setdefault((rep,c),([],[],span)); q[0].extend(r); q[1].extend(h)
    for (rep,c),(r,h,span) in R.items():
        r.sort(); print('== %s, command %s, reply %s, %d moments. Answer %.1f to %.1f ms from the report'%(rep,c,dict(CMD)[c],len(r),*span))
        for k,n in Counter(x[1] for x in r).items(): w=[x for x in r if x[1]==k]; print('   %6.0f us  %-26s (%g to %g) e.g. %s'%(n*step,k,w[0][0],w[-1][0],' '.join(w[0][2])[:150]))
        for w in('waiting','log-in'):
            q=Counter(b for a,b in h if a==w)
            if q: print('      %s: '%w+', '.join('%s (%d)'%x for x in sorted(q.items())))
