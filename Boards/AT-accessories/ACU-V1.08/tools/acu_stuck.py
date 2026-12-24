#!/usr/bin/env python3
"""Can the send queue of the ACU stop at a length byte FF or FE by itself? That stops the whole bus, and then HT OFF from the PC does not arrive.
usage: acu_stuck.py ROM acu_board.so [histories per case, default 40] [case ...]
Nothing in the program or its memory is changed. Each history is a random piece of work. Then an external device asks for the scan (or lets go),
and a command arrives at every 10 us around the moment when the 25 ms input timer reports that. Only the moment of the command is chosen.
  boot34    S1-3 and S1-4 ON as on terminus' board. Version request in the first messages after the start
  boot      all five options ON, the same
  version   all five ON, 1 to 30 other commands before the version request
  bcx       all five ON, BCX in use. The command is 7210 to 7213 with a random 12-bit value
  bcxFF     the same, but the low byte of the value is FF or FE
STUCK = the reading position stands still at FF or FE for the last 40 of 160 turns, with messages waiting, or the line is never given up.
early = already so before any new message came. same message for ever = length + 1 is a multiple of 32. One board, no other boards."""
import os,pickle,random,sys,multiprocessing as mp
from collections import Counter
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); sys.dont_write_bytecode=True
import acu_checks as K
def good(s):                                       # does it answer four version requests in a row properly?
    [turn(s) for _ in range(12)]; K.sent(s); g=0
    for _ in range(4): give(s,(0x6f,0x32)); s.run(.012); [turn(s) for _ in range(3)]; g+=K.sent(s)==['EF32010008981023']
    return g==4
RING,RD,WR=0xf7b4,0xf7d5,0xf7d8
CASES=('boot34','boot','version','bcx','bcxFF')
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
def ring(s): return bytes(s.m(RING+i) for i in range(32))
def sound(s):                                      # walk through the waiting messages: does every length fit?
    r=ring(s); p,w=s.m(RD),s.m(WR)
    while p!=w:
        L=r[p]; a=r[(p+1)%32]
        if L!=(8 if a==0xef else 4 if a==0x72 and r[(p+2)%32]!=0xff else 2) or L+1>(w-p)%32: return False
        p=(p+1+L)%32
    return True
def turn(s):                                       # one turn. The bus waits until the message is over, also a long one of 256 bytes (0.27 s)
    t=s.L.emu_now(); s.L.acu_rx(0x32); s.run(.003)
    while s.m(0xf821)!=0xf3 and s.L.emu_now()-t<.6: s.run(.0005)
    if s.m(0xf821)!=0xf3: s.held=getattr(s,'held',0)+1; return
    s.L.acu_rx(0x21); s.run(.003)
def give(s,c): s.frame(*c,wait=0); s.L.acu_rx(0x21)
def work(s,R):
    v=R.randrange(4096); c=R.choice(((0x73,1),(0x73,0),(0x75,1),(0x75,0),(0x76,0),(0x76,1),(0x63,1),(0x63,4),(0x72,3,0,R.randrange(3)),(0x72,1,0,R.randrange(3)),(0x72,0x10+R.randrange(4),v>>8,v&255)))
    give(s,c); s.run(.012); [turn(s) for _ in range(R.randint(1,4))]
def history(rom,so,case,k):
    R=random.Random('%s%d'%(case,k)); on=(3,4) if case=='boot34' else (1,2,3,4,5); s=K.up(rom,so,*on,inputs=0xf3,eos=False); s.set('rx_free',1)
    if case[:3]=='bcx': give(s,(0x72,0,0,1)); s.run(.012); turn(s)
    for _ in range(0 if case[:4]=='boot' else R.randint(1,30)): work(s,R)
    if case[:4]=='boot': [turn(s) for _ in range(R.randint(0,2))]
    i=0xf3
    for _ in range(R.randrange(4)):                # the device asks and lets go before
        i^=R.choice((0x10,0x20,0x40)); s.set('inputs',i); s.run(.08); [turn(s) for _ in range(5)]
    for _ in range(8): turn(s)
    v=R.randrange(4096)
    if case=='bcxFF': v=v&0xf00|R.choice((0xfe,0xff))
    cmd=(0x6f,0x32) if case[:3]!='bcx' else (0x72,0x10+R.randrange(4),v>>8,v&255); s.inp0=i; s.next=i^R.choice((0x10,0x20,0x40)); return s,cmd
def stored(s,t):                                   # when does the program store a new writing position within t?
    o=s.m(WR); e=s.L.emu_now()+t
    while s.L.emu_now()<e:
        s.run(5e-6)
        if s.m(WR)!=o: return s.L.emu_now()
def moment(s,cmd,at,k):
    s.run(max(0,at-s.L.emu_now())); give(s,cmd); s.run(.02)
    if sound(s): return None
    ff=0xff in ring(s) or 0xfe in ring(s); R=random.Random(k); seen=[]; pos=[]; i=s.next; s.take=lambda: None
    for n in range(160):
        if 60<=n<120 and n%10==0:                  # later work: does it free the queue?
            if n%20: give(s,(0x6f,0x32)); s.run(.012)
            else: i^=0x10; s.set('inputs',i); s.run(.06)
        turn(s); pos.append(s.m(RD))
        if getattr(s,'held',0)>4: pos=[pos[-1]]*160; early=s.m(RING+pos[-1])>0xfd; break      # never gives up the line
        if n==59: early=len(set(pos[20:]))==1 and pos[-1]!=s.m(WR) and s.m(RING+pos[-1])>0xfd
    r=pos[-1]; b=s.m(RING+r); still=len(set(pos[120:]))==1 and r!=s.m(WR)
    x='STUCK at %02X'%b if still and b>253 else 'same message for ever' if still and b%32==31 else 'still, other byte %02X'%b if still else 'recovered' if sound(s) and good(s) else 'wrong messages go on'
    return x,ff,early,ring(s).hex(),r
def job(j):
    rom,so,case,k=j; s,cmd=history(rom,so,case,k); C=Counter(histories=1); ex=[]
    s.set('inputs',s.next); isr=isolated(stored,s,.12); s.set('inputs',s.inp0)
    now=s.L.emu_now()
    def only():                                    # the command alone
        give(s,cmd); return stored(s,.05)
    m=isolated(only)
    if not isinstance(isr,float) or not isinstance(m,float): C['error',str((isr,m))[:150]]+=1; return case,C,ex
    s.set('inputs',s.next); c0=isr-(m-now)
    if c0-.0005<now: C['error','too early']+=1; return case,C,ex
    s.run(c0-.0005-now-1e-5)
    for i in range(170):
        r=isolated(moment,s,cmd,c0-.0005+i*1e-5,k); C['moments']+=1
        if isinstance(r,str): C['error',r[:200]]+=1; break
        if r: C[r[0]]+=1; C['broken']+=1; C['FF']+=r[1]; C['early']+=r[2]; ex+=[(k,bytes(cmd).hex(),i,r)]*(r[0][:5]=='STUCK')
    return case,C,ex
if __name__=='__main__':
    rom=open(sys.argv[1],'rb').read(); a=sys.argv[3:]; n=int(a.pop(0)) if a and a[0].isdigit() else 40; T={}; E={}
    with mp.get_context('fork').Pool(max(1,(os.cpu_count() or 2)*3//4),maxtasksperchild=1) as P:
        for c,C,ex in P.imap_unordered(job,[(rom,sys.argv[2],c,k) for c in a or CASES for k in range(n)]): T.setdefault(c,Counter()).update(C); E.setdefault(c,[]).extend(ex)
    for c in a or CASES:
        t=T[c]; print('%-8s histories %d, moments %d, queue broken %d (FF or FE in the ring %d): %s'%(c,t['histories'],t['moments'],t['broken'],t['FF'],', '.join('%s %d'%(x,t[x]) for x in sorted(x for x in t if isinstance(x,str) and x[:5] in ('recov','wrong','still','STUCK','same ')))))
        print('         stuck before any new message came: %d.  histories with a stuck queue: %d'%(t['early'],len({e[0] for e in E[c]})))
        for x,y in t.items():
            if x[0]=='error': print('         error %s: %d'%(x[1],y))
        for e in sorted(E[c],key=str)[:2]: print('         e.g. history %d, command %s, moment %d: ring %s, reading position %d'%(e[0],e[1].upper(),e[2],e[3][3],e[3][4]))
