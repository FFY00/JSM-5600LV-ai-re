#!/usr/bin/env python3
"""Can the send queue of the LV board stop at a length byte FF or FE by itself? That stops the whole bus, and then HT OFF from the PC does not arrive.
usage: lv_stuck.py [histories per case, default 40] [case ...]       V1.04 and V1.07
Nothing in the program or its memory is changed. Each history is a random piece of real work. Then a command is put in at every 10 us around the
next real pressure report (7107, from a timer interrupt). If the queue broke, 40 s more are run, one message per 25 ms as on the bus.
  manual   needle moved by hand, position and pressure below 250: no FF in any message
  auto     automatic control. The board itself sends 7108 FFFF (pressure going down)
  high     400 um orifice, needle and pressure around 255 (7186 00FF, 7107 00FF)
  dump     as auto, but the command is 7141FF, the whole table, at 4000 random moments per history
  cutoff   as manual, auto and high in turn, but the interrupt is the motor cut-off (report 7109). It is tripped at every 1 us around the moment
           when the reply is put in, with the position signal still good (7109 0000) and lost (7109 0001). No pressure report is needed for this
STUCK = the reading position stands still at a byte FF or FE for the last 20 s and messages are waiting. One board, no other boards.
FF: the program adds 2, gets 1 and never moves on. FE: here the queue is simply held, because on the real bus program no board gets past it (stuck_queue.py).
A length one less than a multiple of 32 (1F, 3F ... DF) also stands still, but the bus goes on."""
import multiprocessing as mp, os, random, subprocess, sys, tempfile
from collections import Counter
H=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,H); sys.dont_write_bytecode=True
import lv_odd, lv_queue as Q
CMD=(('6F31','version, 8 bytes'),('714105','table entry, 5 bytes'),('7103','lock released, 2 bytes'),('714201','learning, 3 bytes'))
def one(s): p=s.m(s.tx[1]); return [] if p!=s.m(s.tx[2]) and s.m(s.tx[0]+p)==0xFE else Q.one(s)
def turns(s,t):                                    # one message leaves at every turn, EVAC answers 7104
    e=s.now()+t; o=[]
    while s.now()<e:
        s.L.emu_run(.025); x=one(s); o+=x; s.follow([m for m in x if len(m)==8])
    return o
def ring(s): return bytes(s.m(s.tx[0]+i) for i in range(32))
def sound(s):                                      # walk through the waiting messages: does every length fit?
    r=ring(s); p,w=s.m(s.tx[1]),s.m(s.tx[2]); n=0
    while p!=w:
        L=r[p]; h=''.join('%02X'%r[(p+1+i)%32] for i in range(min(L,31)))
        if L>31 or not Q.good(h) or L+1>(w-p)%32: return False
        p=(p+1+L)%32; n+=1
    return True
PUT={'V1.04':(0x196C,0x19D2),'V1.07':(0x1970,0x19D6)}       # from the length byte to the new writing position
def history(v,so,case,k):
    if case=='cutoff': case=('manual','auto','high')[k%3]; k//=3
    R=random.Random('%s%d'%(case,k)); m=lv_odd.mod(v); s=m.Sim(open(os.path.join(lv_odd.OUT,'Firmware',lv_odd.ROM[v]),'rb').read(),so,gain=R.uniform(.75,1.25)); s.lv(); s.P.tau=R.uniform(1.5,6); hi=case=='high' or case!='manual' and R.random()<.4
    if hi: s.host('71020001')
    if case in('manual','high'):
        s.host('71000000')
        for i in range(R.randint(2,5)): s.host('7106%04X'%(R.randint(20,120) if case=='manual' else R.choice((255,R.randint(200,255))))); s.run(R.uniform(2,12))
        s.host('7106%04X'%(R.randint(20,120) if case=='manual' else R.randint(140,215)))
    else:
        for i in range(R.randint(1,3)): s.auto(R.randrange(140,271,10) if hi and R.random()<.6 else R.randint(10,130)); s.run(R.uniform(2,25))
        if R.random()<.5: s.auto(R.randint(10,130))
    turns(s,R.uniform(.5,2 if case=='high' else 6)); return s
def put_time(s,v,cmd):                             # from the command to the start and end of storing its reply
    t=s.now(); s.send(cmd); a=None
    while s.now()<t+.05:
        s.L.emu_run(2e-7); p=s.L.emu_pc()
        if a is None and p==PUT[v][0]: a=s.now()-t
        if a is not None and p==PUT[v][1]: return a,s.now()-t
def cutoff(s,v,dt,cmd,lost):
    s.send(cmd); s.L.emu_run(dt)
    if lost: s.P.valve_force=2; s.L.emu_poke(0xF839 if v=='V1.07' else 0xF837,2)
    s.P.relay=0; s.L.emu_poke(0xFFC5,s.m(0xFFC5)|1)      # what the board model does when the comparator trips
    s.L.emu_run(.012); return judge(s)
def moment(s,dt,cmd,dump=False):
    if dt>0: s.L.emu_run(dt)
    s.send(cmd)
    if dump: turns(s,3.5)
    else: s.L.emu_run(.012)
    return judge(s)
def judge(s):
    if sound(s): return None
    ff=0xFF in ring(s) or 0xFE in ring(s); turns(s,20); seen=[]; w=[]
    while len(seen)<800: x=turns(s,.025); seen.append(s.m(s.tx[1])); w+=x
    r=seen[-1]; b=s.m(s.tx[0]+r); wait=r!=s.m(s.tx[2])
    if len(set(seen))==1 and wait: a='STUCK at %02X'%b if b>253 else 'still at another byte'
    else: a='wrong messages go on' if not sound(s) or not all(Q.good(x) for x in w[-12:]) else 'recovered'
    return a,ff,ring(s).hex()
def job(j):
    v,so,case,k,part,parts=j; s=history(v,so,case,k); C=Counter(); ex=[]
    if case=='dump':
        for i in range(part,4000,parts):
            r=Q.isolated(moment,s,random.Random('%d %d'%(k,i)).uniform(0,1),'7141FF',True); C['7141FF','moments']+=1
            if isinstance(r,str): return j[:4],Counter({('error',r):1}),[]
            if r: C['7141FF',r[0]]+=1; C['7141FF','FF or FE in the ring']+=r[1]; ex+=[(k,i,r)]*(r[0][:5]=='STUCK')
        return j[:4],C,ex
    if case=='cutoff':
        for c,_ in CMD:
            t=Q.isolated(put_time,s,v,c)
            if not isinstance(t,tuple): C['','no reply put in']+=1; continue
            for lost in(0,1):
                for i in range(-20,int((t[1]-t[0])*1e6)+20):
                    r=Q.isolated(cutoff,s,v,t[0]+i*1e-6,c,lost); C[c,'moments']+=1
                    if isinstance(r,str): return j[:4],Counter({('error',r):1}),[]
                    if r: C[c,r[0]]+=1; C[c,'FF or FE in the ring']+=r[1]; ex+=[(k,c,'lost' if lost else 'good',i,r)]*(r[0][:5]=='STUCK')
        return j[:4],C,ex
    t=Q.isolated(Q.report_times,s)
    if not t: return j[:4],Counter({('','no report within 4 s'):1}),[]
    d=t[0]-s.now()-.004
    if d>0: s.L.emu_run(d)
    for c,_ in CMD:
        for i in range(200,400):
            r=Q.isolated(moment,s,i*1e-5,c); C[c,'moments']+=1
            if isinstance(r,str): return j[:4],Counter({('error',r):1}),[]
            if r: C[c,r[0]]+=1; C[c,'FF or FE in the ring']+=r[1]; ex+=[(k,c,i,r)]*(r[0][:5]=='STUCK')
    return j[:4],C,ex
if __name__=='__main__':
    n=int(sys.argv[1]) if len(sys.argv)>1 else 40; cs=sys.argv[2:] or ['manual','auto','high','dump','cutoff']; d=tempfile.mkdtemp(prefix='lvs_'); J=[]; T={}; E={}
    for v in lv_odd.ROM:
        so=os.path.join(d,v+'.so'); subprocess.run(['gcc','-w','-O2','-shared','-fPIC','-o',so,os.path.join(lv_odd.H,'..','LV-'+v,'tools','lv_board.c'),'-lm'],check=True)
        J+=[(v,so,c,k,0,1) for c in cs if c!='dump' for k in range(n)]+[(v,so,'dump',k,p,8) for k in range(max(1,n//10)*('dump' in cs)) for p in range(8)]
    with mp.get_context('fork').Pool(max(1,(os.cpu_count() or 2)*3//4),maxtasksperchild=1) as P:
        for (v,_,c,k),C,ex in P.imap_unordered(job,J,1): T.setdefault((v,c),Counter()).update(C); E.setdefault((v,c),[]).extend(ex)
    names=dict(CMD); names.update({'7141FF':'whole table'})
    for v in lv_odd.ROM:
        print(v)
        for c in('manual','auto','high','dump','cutoff'):
            C=T.get((v,c),{})
            for x,z in C.items():
                if x[0] in('','error'): print('  %-7s %s: %d'%(c,x[1][:160],z))
            for m in sorted({x[0] for x in C}&set(names),key=list(names).index):
                print('  %-7s %-6s %-22s moments %6d, broken %5d (FF or FE in the ring %5d): %s'%(c,m,names[m],C[m,'moments'],sum(C[m,a] for a in('recovered','wrong messages go on','STUCK at FF','STUCK at FE','still at another byte')),C[m,'FF or FE in the ring'],', '.join('%s %d'%(a,C[m,a]) for a in('recovered','wrong messages go on','STUCK at FF','STUCK at FE','still at another byte') if C[m,a])))
            for e in sorted(E.get((v,c),[]),key=str)[:2]: print('      stuck, e.g. history %s: %s'%(' '.join(map(str,e[:-1])),e[-1][2]))
