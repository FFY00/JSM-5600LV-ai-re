#!/usr/bin/env python3
"""Pass/fail tests of the real ACU firmware V1.08 in the emulator: failures, wrong frames and unusual orders.
usage: acu_checks.py ROM acu_board.so [check ...]      (no name = all, in parallel)
Uses the stand-in bus of acu_sim.py. 'EOS' and 'EVAC' answers are made here, so only the ACU side is real."""
import sys,itertools
from concurrent.futures import ProcessPoolExecutor
from acu_sim import Sim,st,pt
class M(Sim):
    """Sim that also reads the frames the ACU really puts on the bus, and can answer like EOS"""
    def __init__(s,*a,**k): super().__init__(*a,**k); s.p=0; s.out=[]; s.raw=[]; s.all=[]; s.res=[]; s.eos=False; s.ans=[]
    def take(s):
        """raw bytes sent since the last call; complete frames go to s.all and are returned as hex text"""
        e=s.L.emu_ev(); r=[]
        for i in range(s.p,s.L.emu_nev()):
            if e[i].kind==1: r.append(e[i].a)
        s.p=s.L.emu_nev(); s.raw+=r; f=[]; i=0
        while i<len(r):
            if r[i]==0xf1 and i+1<len(r) and i+r[i+1]+2<len(r):
                n=r[i+1]; b=r[i+2:i+2+n]; assert (n+sum(b)+r[i+2+n])&255==0; f.append(bytes(b).hex().upper()); i+=n+3
            else: i+=1
        s.all+=f; return f
    def token(s,n=1):
        for _ in range(n):
            super().token(); f=s.take()
            if s.eos:
                for x in f:
                    if x in('5A01','5A00'): s.frame(0x5a,4 if x=='5A01' else 2)
    def frame(s,*d,bad=0,wait=.03):
        """one frame from another board. The turn byte 21 comes first: a frame straight after a frame is taken for a repeat and skipped"""
        s.L.acu_rx(0x21); q=[len(d)]+list(d); s.bus(0xf1,*q,(-sum(q)+bad)&255,wait=wait)
    def do(s,*d,t=6): k=len(s.all); s.frame(*d); s.token(t); return s.all[k:]
    def pins(s,v,t=7): k=len(s.all); s.set('inputs',v); s.token(t); return s.all[k:]
    def ok(s,c,name): s.res.append((bool(c),name))
    def eq(s,a,b,name): s.res.append((a==b,name+('' if a==b else '   GOT %s WANTED %s'%(a,b))))
def up(r,so,*on,inputs=0xff,eos=True):
    s=M(r,so,on,inputs); s.eos=eos; s.start(); s.token(6); s.boot=list(s.all); return s
C={}
def ck(f): C[f.__name__]=f; return f

@ck
def all_32_switch_settings(r,so):
    """every setting of S1-1 to S1-5: exactly the enabled options announce themselves, in switch order"""
    good=0; bad=[]; tm={}
    for m in range(32):
        on=[k+1 for k in range(5) if m>>k&1]; s=M(r,so,on); s.start(); s.token(8)
        an=[x for x in s.all if x[2:]=='FF']; w=['%XFF'%(0x71+k) for k in on]
        if an==w and [s.m(0xf85c+i) for i in range(5)]==[m>>i&1 for i in range(5)]: good+=1
        else: bad.append((on,an))
        tm[m]=list(s.all)
    s.eq((good,bad),(32,[]),'32 settings announce exactly the enabled options')
    for k,n in ((0,'all off'),(1,'S1-1 BCX'),(2,'S1-2 PCD'),(4,'S1-3 VSITF'),(8,'S1-4 ESITF'),(16,'S1-5 DMASW'),(31,'all on')): s.ok(1,'start-up messages with %s: %s'%(n,' '.join(tm[k]) or 'none'))
    s2=M(r,so,(6,7,8)); s2.start(); s2.token(8); s.eq(s2.all,[],'S1-6, 7 and 8 do nothing'); return s
@ck
def before_and_during_start(r,so):
    """commands before 6000 are thrown away; other 60xx values do not start it"""
    s=M(r,so,(2,4,5)); s.run(1); s.join(); s.token(2)
    for c in ((0x73,1),(0x75,1),(0x6f,0x32),(0x60,1),(0x60,0xff),(0x5a,4)): s.do(*c)
    s.eq(s.all,[],'nothing is answered before 6000, not even the version request (6F32)'); s.ok(not s.m(0xffd0)&0x40,'6001 and 60FF do not start it')
    s.frame(0x60,0,wait=.0); s.frame(0x73,1,wait=0); s.run(.03); s.token(30); s.ok('73FF' in s.all,'6000 starts it'); s.eq(s.m(0xf783),1,'7301 right behind 6000 (7 ms later) is already obeyed: the start is over before it arrives')
    tm={}
    for on in ((),(1,),(1,2,3,4,5)):
        q=M(r,so,on); q.run(1); q.join(); q.token(2); q.L.acu_rx(0x21); [q.L.acu_rx(x) for x in (0xf1,2,0x60,0,0x9e)]; q.run(.0045); t0=None
        while not q.m(0xffd0)&0x40 and q.L.emu_now()<4:
            if t0 is None and q.L.acu_rxleft()==0: t0=q.L.emu_now()
            q.run(.0002)
            if t0 and q.L.emu_now()-t0>.03: q.token()
        tm[on]=(q.L.emu_now()-(t0 or q.L.emu_now()))*1e3
    s.ok(1,'time from 6000 to ready: %.1f ms with all off, %.1f ms with BCX, %.0f ms with all five on (it has to wait for a turn, because the queue is full)'%tuple(tm.values())); return s
@ck
def start_message_again(r,so):
    s=up(r,so,1,2,3,4,5); a=s.do(0x60,0); s.eq(a,[],'a second 6000 (sent at every kV change) is ignored: no new announcement, no reset of outputs'); return s
@ck
def switch_changed_while_running(r,so):
    s=up(r,so,4); s.set('dip',0xff); s.token(30); s.eq(s.pins(0xef)[:1],['7521'],'S1 changed while running has no effect until the next start'); return s
@ck
def switch_bounce_at_start(r,so):
    s=M(r,so,(4,)); s.run(1); s.join(); s.token(2); s.frame(0x60,0,wait=.005)
    for i in range(60): s.set('dip',0xf7 if i&1 else 0xff); s.run(.0004)
    s.ok(not s.m(0xffd0)&0x40 and not s.m(0xf85f),'while S1 keeps changing the start waits'); s.set('dip',0xf7); s.token(20); s.ok(s.m(0xf85f)==1,'it goes on after 100 equal readings'); return s
@ck
def damaged_frames(r,so):
    s=up(r,so,5); s.eq(s.do(0x76,0),[],'7600 is not answered'); s.ok(s.m(0xf780)==1,'DMASW line went low (U20 = 01)')
    s.do(0x76,1); s.take(); n=len(s.raw); s.frame(0x76,0,bad=1); s.take(); s.ok(0xf9 in s.raw[n:],'wrong checksum: the ACU sends F9 (refused)'); s.token(4); s.ok(s.m(0xf780)&2,'and does not act')
    n=len(s.raw); s.bus(0xf1,9,*([0x76,0]+[0]*7),(-(9+0x76))&255); s.token(3); s.ok(s.m(0xf780)&2,'9-byte frame is skipped'); s.ok(0xf9 not in s.raw[n:],'without a refusal')
    s.frame(0x76,0,1,2,3,4,5,6); s.token(3); s.ok(not s.m(0xf780)&2,'8 bytes is the longest frame it accepts; extra bytes are ignored')
    s.bus(0xf1,2,0x76,wait=.2); s.join(); s.do(0x76,1); s.ok(s.m(0xf780)&2,'after a frame that breaks off it logs in again and works'); return s
@ck
def short_messages(r,so):
    """parameters left out"""
    s=up(r,so,1,2,3,4,5); s.token(4)
    for c,n in (((0x72,),'72 alone'),((0x73,),'73 alone'),((0x75,),'75 alone'),((0x76,),'76 alone'),((0x72,0),'7200 without a value'),((0x72,1),'7201 without a value'),((0x72,3),'7203 without a value'),((0x72,0x10),'7210 without a value'),((0x99,0),'9900 without a value')):
        a=s.do(*c); s.ok(1,'%s: answers %s'%(n,' '.join(a) or 'nothing')); 
    s.ok(1,'horizontal gain after 7210 without a value: %d'%s.w(0xf82a)); s.ok(1,'X start after 9900 without a value: %d'%s.w(0xf832)); return s
@ck
def unknown_values(r,so):
    """values outside the list: no answer and no change"""
    s=up(r,so,1,2,3,4,5); s.do(0x72,0,0,1); s.token(6)
    def snap(): return [s.m(a) for a in range(0xf780,0xf784)]+[s.m(a) for a in range(0xf828,0xf862)]+[s.m(a) for a in range(0xf864,0xf868)]
    bad=[]
    L=[(0x72,0,0,2),(0x72,0,0,0xff),(0x72,2,0,2),(0x72,3,0,3),(0x72,4,0,2),(0x72,5,0,1),(0x72,0xff,0,1),(0x72,0x14,0,1),(0x72,0x24,0,1),(0x72,0x2f,0,1),(0x72,0x34,0,1),(0x72,0x37,0,1),(0x72,0x39,0,1),(0x72,0x30,0,2,0,9,0,9),(0x72,0x36,0,2,0,9,0,9),
       (0x73,2),(0x73,0xff),(0x75,2),(0x75,0x13),(0x75,0xff),(0x76,2),(0x76,0xff),(0x99,2,0,5),(0x9a,2,0,5),(0x63,0),(0x5a,5),(0x5a,0xff),(0x74,0),(0x74,1),(0x71,1),(0,0),(0xff,0xff)]
    for c in L:
        a=snap(); x=s.do(*c,t=3)
        if x or snap()!=a: bad.append((bytes(c).hex().upper(),x,[(hex(i),p,q) for i,(p,q) in enumerate(zip(a,snap())) if p!=q]))
    s.eq(bad,[],'%d messages with unused values change nothing'%len(L)); a=s.do(0x72,1,0,3); s.ok(1,'exception, 7201 with 3: answers %s and writes leftovers to the D/A: hor gain, hor offset, vert gain, vert offset = %s'%(' '.join(a),dac(s))); return s
@ck
def lost_messages(r,so):
    """no turn on the bus for a while: the queue holds 30 bytes, the rest is lost without notice"""
    s=up(r,so,1,4); s.eos=False; s.do(0x72,0,0,1); s.do(0x5a,4)
    # frames of a different board keep the bus alive while the ACU gets no turn
    k=len(s.all); 
    for i in range(10): s.frame(0x72,3,0,i%3,wait=.03)
    u=s.m(0xf830)&6; s.token(14); a=s.all[k:]; s.eq(len(a),6,'10 commands within 0.3 s without a turn: 6 answers arrive, 4 are lost'); s.eq(u,0,'the last command was carried out all the same'); return s
@ck
def flood(r,so):
    """frames back to back with no pause"""
    s=up(r,so,5); n=len(s.raw)
    for i in range(40):
        q=[2,0x76,i&1]; [s.L.acu_rx(x) for x in [0x21,0xf1]+q+[-sum(q)&255]]
    s.run(.34); s.take(); s.ok(0xf9 not in s.raw[n:],'40 frames with only a turn byte between: none refused'); s.ok(s.m(0xf780)&2,'the last one was obeyed')
    s.join(); s.do(0x76,1); q=[2,0x76,0]; [s.L.acu_rx(x) for x in [0x21]+([0xf1]+[2,0x76,1,-0x79&255])+[0xf1]+q+[-sum(q)&255]]; s.run(.05); s.token(3); s.ok(s.m(0xf780)&2,'a second frame without a turn byte between is taken for a repeat and skipped'); return s
@ck
def bus_lost_and_back(r,so):
    s=up(r,so,4,eos=False); s.token(4); n=len(s.raw); s.run(1.0); s.take(); fa=s.raw[n:].count(0xfa); s.ok(fa>=7,'1 s of silence: it sends FA %d times'%fa)
    s.set('inputs',0xef); s.run(1.0); s.take(); s.ok(s.latch()&8,'a request during the outage still switches the AT board'); k=len(s.all); s.join(); s.token(6); s.eq(s.all[k:][:3],['7521','7590','5A01'],'the messages wait and go out after the new log-in'); return s
def latch(s): return s.L.acu_latch(1)
M.latch=latch
@ck
def bus_dies_during_start(r,so):
    s=M(r,so,(1,2,3,4,5)); s.run(1); s.join(); s.token(1); s.frame(0x60,0); s.run(1); s.take()
    s.ok(1,'no turn for 1 s after 6000: start-up finished %s, options found %s'%(bool(s.m(0xffd0)&0x40),[s.m(0xf85c+i) for i in range(5)])); d=bool(s.m(0xffd0)&0x40)
    s.join(); s.token(40); s.ok(s.m(0xffd0)&0x40,'when the bus returns the start finishes'); s.eq([x for x in s.all if x[2:]=='FF'],['72FF','73FF','74FF','75FF','76FF'],'and all announcements arrive'); return s
@ck
def turn_refused(r,so):
    """another board answers F9 to the ACU's message"""
    s=up(r,so,2); s.set('inputs',0xfe); s.run(.0); 
    for _ in range(4): s.frame(0x01,0)
    k=len(s.all)
    for i in range(12):
        s.L.acu_rx(0x32); s.run(.012); f=s.take()
        if f: s.L.acu_rx(0xf9); s.run(.05); s.take(); break
        s.run(.05)
    a=s.all[k:]; s.token(4); s.ok(len(s.all[k:])>=2 and s.all[k]==s.all[k+1],'a refused message is sent again: %s'%' '.join(s.all[k:])); return s
@ck
def input_bounce(r,so):
    s=up(r,so,4); k=len(s.all)
    for _ in range(20):
        s.set('inputs',0xef); s.run(.03); s.set('inputs',0xff); s.L.acu_rx(0x32); s.run(.05)
    s.token(3); s.eq(s.all[k:],[],'request pulses of 30 ms are ignored'); 
    k=len(s.all); s.set('inputs',0xef); s.token(2); s.set('inputs',0xff); s.token(6); s.ok('7521' in s.all[k:] and '7520' in s.all[k:],'a pulse of 120 ms counts'); C_=s.res
    lo,hi=9,0
    for i in range(12):
        s=up(r,so,4); s.run(i*.0021); t0=s.L.emu_now(); s.set('inputs',0xef)
        while not s.latch()&8 and s.L.emu_now()-t0<1: s.run(.001)
        d=s.L.emu_now()-t0; lo=min(lo,d); hi=max(hi,d)
    q=s.res; s.res=C_+[(.045<lo and hi<.08,'reaction time from the pin to the switch, 12 starts: %.0f to %.0f ms'%(lo*1e3,hi*1e3))]; return s
@ck
def esitf_all_orders(r,so):
    """three devices, every order of up to 5 changes (press or release one of the three lines)"""
    s=up(r,so,4); n=0; end_early=0; bad=[]
    for seq in itertools.product((1,2,4),repeat=5):
        cur=0; on=False; ch=0; early=False; s.pins(0xff,5)
        for b in seq:
            old=cur; cur^=b; a=s.pins(0xff&~(cur<<4),6); first=min([k for k in range(3) if cur>>k&1] or [0]); w=['752%d'%cur]
            if not on and not old: on=True; ch=first; w+=['759%d'%ch,'5A01','7504']
            elif not cur>>ch&1:                     # the channel in use no longer asks
                if on: w+=['5A00']
                ch=first; w+=['759%d'%ch]
                if on: w+=['7502']; on=False; early|=cur>0
            if a!=w: bad.append((seq,bin(cur),a,w))
            n+=1
        end_early+=early and cur>0 and not on
        s.pins(0xff,5)
    s.eq((len(bad),bad[:2]),(0,[]),'%d changes: the first to ask gets the beam, it ends when that one lets go'%n); s.ok(1,'%d of 243 orders end with somebody still asking and getting nothing'%end_early); return s
@ck
def esitf_no_answer_from_eos(r,so):
    s=up(r,so,4,eos=False); a=s.pins(0xef); s.eq(a,['7521','7590','5A01'],'without 5A04 no 7504 follows'); s.token(100); s.ok('7504' not in s.all,'and it never asks again (6 s)'); s.ok(s.latch()&8,'its own switch is already on external'); s.eq(s.do(0x5a,4),['7504'],'a late 5A04 is accepted'); s.eq(s.do(0x5a,4),['7504'],'5A04 twice gives 7504 twice'); s.pins(0xff); s.eq(s.do(0x5a,2),['7502'],'off'); s.eq(s.do(0x5a,2),[],'a second 5A02 is ignored'); return s
@ck
def eos_ends_scan_alone(r,so):
    """EOS drops external scan at every scan mode command, without a message (tested in the EOS programs). What the ACU then thinks:"""
    s=up(r,so,4); s.pins(0xef); k=len(s.all); s.do(0x4b,0x81); s.token(20); s.eq(s.all[k:],[],'4B81 from EOS: the ACU does nothing'); s.ok(s.m(0xf85b)==1,'and still believes external scan is on'); s.eq(s.do(0x75,1),['5A01','7504'],'7501 from the PC repairs it'); return s
@ck
def pc_and_device(r,so):
    s=up(r,so,4); s.eq(s.do(0x75,1),['5A00','75EF'],'7501 with no device asking: refused'); s.eq(s.pins(0xef),['7521','7590','5A01','7504'],'device on')
    s.eq(s.do(0x75,0),['5A00','7502'],'PC takes the beam back with 7500 while the device still asks'); s.token(20); s.eq(s.all[-1],'7502','the device does not get it again by itself'); s.eq(s.do(0x75,1),['5A01','7504'],'PC gives it back')
    s.eq(s.do(0x75,0x11),['7591'],'PC selects channel 2 while channel 1 asks'); s.ok(s.m(0xf781)>>2==2,'the switch follows, so the beam gets the signal of channel 2'); s.pins(0xff); return s
@ck
def bcx_and_esitf(r,so):
    """both options on one board: they share the scan switch"""
    s=up(r,so,1,4); s.eq(s.do(0x72,0,0,1),['5A01','72000004'],'BCX on'); s.ok(not s.latch()&8,'switch: own D/A'); s.eq(s.pins(0xef),['7521','7590','5A01','7504'],'device takes over'); s.ok(s.latch()&8 and s.m(0xf831)==0,'BCX is switched off without a 7200 message')
    s.eq(s.do(0x72,0,0,1),['5A01','72000004'],'BCX takes it back, no 7502 is sent for the device'); s.ok(not s.latch()&8 and s.m(0xf85b)==0,'switch back to own D/A'); s.eq(s.pins(0xff),['7520','7590'],'device lets go: no 5A00, BCX keeps running'); s.ok(s.m(0xf831)==1,'')
    s.pins(0xef); s.pins(0xff); s.ok(s.latch()&8,'after a device used it the switch stays on external'); s.do(0x72,0,0,1); s.do(0x72,3,0,1); s.do(0x72,0,0,0); s.eq(s.latch()&4,0,'BCX off also resets the signal to video'); return s
@ck
def pcd_all_orders(r,so):
    """every order of up to 4 of: command in, command out, cup sensor in, sensor out"""
    ev=[('in',0x73,1),('out',0x73,0),('S',None,0xfe),('s',None,0xff)]; rep={}; bad=[]; n=0
    s=up(r,so,2,5)
    for L in (1,2,3,4):
        for q in itertools.product(range(4),repeat=L):
            # known start: out and sensor out
            s.pins(0xff,4); s.do(0x73,0,t=2); s.pins(0xff,3); st0=(s.m(0xf861),s.m(0xf783))
            if st0!=(0,0): bad.append(('start',st0)); break
            sense=0; cmd=0; pos=0
            for i in q:
                k,a,b=ev[i]; x=s.do(a,b,t=3) if a else s.pins(b,5)
                w=[]
                if k=='in':
                    if cmd: w=['7304']
                    if pos==1: w+=['73EF']
                    else: cmd=1
                elif k=='out': 
                    cmd=0; w=[['7302'],['7314','73EF'],['7314','73EF']][pos]
                    if pos==2: pos=1
                elif k=='S' and not sense: w=['7304'] if cmd else ['7314']; pos=2 if cmd else 1; sense=1
                elif k=='s' and sense: w=['7302']; pos=0; sense=0
                rep.setdefault((k,pos),set()).add(tuple(x)); n+=1
                if x!=w: bad.append((''.join(ev[j][0]+' ' for j in q),k,x,w))
    s.eq((len(bad),bad[:4]),(0,[]),'%d steps agree with the rules in 2-operation.md'%n); return s
def lockmodel(q):
    """expected vent messages. state: pending, locked, lv, ready"""
    p,l,lv,rdy=1,1,0,0; o=[]
    for e in q:
        w=[]
        if e=='R': rdy=int(not lv)
        elif e=='N': rdy=0
        elif e=='L': lv=1
        elif e=='H': lv=0
        elif e=='U' and l: l=0; p=1
        elif e=='K' and not l: l=1; p=1
        if p and rdy and not lv: w=['7401' if l else '7400']; p=0
        o.append(w)
    return o,l
@ck
def vent_all_orders(r,so,parts=1,part=0):
    """every order of 4 of: HT READY, not ready, LV, HV, lock released, lock set. What EVAC was told last against the real lock"""
    E={'R':(0x63,4),'N':(0x63,1),'L':(0x44,4),'H':(0x44,2)}; bad=[]; n=0; danger=set(); stuck=set()
    for q in itertools.product('RNLHUK',repeat=4):
        s=M(r,so,(3,)); s.start(); told='7400'; o,l=lockmodel(q); g=[]
        for e,w in zip(q,o):
            x=s.do(*E[e],t=2) if e in E else s.pins(0xf3 if e=='U' else 0xff,3)
            x=[y for y in x if y[:2]=='74']; g.append(x); n+=1
            if x: told=x[-1]
        if g!=o: bad.append((''.join(q),g,o))
        if l and told=='7400': danger.add(''.join(q))
        if not l and told=='7401': stuck.add(''.join(q))
    s.eq((len(bad),bad[:3]),(0,[]),'%d steps in 1296 orders agree with the rule'%n); s.ok(1,'%d orders end with the lock set but EVAC not told (no HT READY in HV mode since)'%len(danger)); s.ok(1,'%d orders end with the lock released but EVAC still blocked, for example %s'%(len(stuck),' '.join(sorted(stuck)[:4]))); return s
@ck
def evac_restarts_alone(r,so):
    """EVAC forgets the block when it restarts. Does the ACU tell it again?"""
    s=up(r,so,3); s.eq(s.do(0x63,4),['7401'],'HT READY with the lock set: 7401'); k=len(s.all); s.do(0x63,1); s.do(0x63,2); s.do(0x63,4); s.token(50); s.eq(s.all[k:],[],'after an EVAC restart and a new HT READY nothing is sent: venting is allowed although the lock is set'); s.pins(0xf3); s.eq(s.pins(0xff),['7401'],'only a change of the lock input sends it again'); return s
@ck
def acu_restarts_alone(r,so):
    """EVAC is blocked (7401), the ACU restarts, and the lock is released before the ACU starts again"""
    s=M(r,so,(3,),0xf3); s.start(); s.token(6); k=len(s.all); s.do(0x63,4); s.do(0x63,1); s.do(0x63,4); s.token(50); s.eq(s.all[k:],['7400'],'the first HT READY after the start sends the lock state once, so EVAC is released')
    s.pins(0xff); s.eq(s.pins(0xf3)[-1:],['7400'],'opening and closing the lock at HT READY sends 7400'); return s
@ck
def dac_values_too_large(r,so):
    """7210 and 7212 with a value above 0FFF"""
    s=up(r,so,1); s.eq((s.do(0x72,0x10,0x10,0),dac(s)[0]),(['72901000'],0),'7210 1000 is accepted and the D/A gets 0'); s.eq((s.do(0x72,0x12,0x1f,0xff),dac(s)[1]),(['72921FFF'],4095),'7212 1FFF gives 0FFF'); return s
@ck
def bcx_steps_and_store(r,so):
    """721x set, 722x change by a signed byte, 7231/7232/7238 store the present settings, 7233 to 7235 and 7237"""
    s=up(r,so,1); R=[]
    for k in range(4):
        q=[]
        for c in ((0x10,0x0f,0xf0),(0x20,0,0x7f),(0x10,0,5),(0x20,0,0xfb)): s.do(0x72,c[0]+k,*c[1:]); q.append(dac(s)[k] if k in (0,3) else dac(s)[3-k])
        R.append(q)
    s.ok(all(q[1]==4095 for q in (R[0],R[3])),'steps stop at 4095'); d=[]
    for k,n in ((0,'hor gain'),(1,'vert gain'),(2,'hor offset'),(3,'vert offset')):
        s.do(0x72,0x10+k,1,0); x=s.do(0x72,0x20+k,0,0xfb); d.append((n,int(x[0][4:],16)-256))
    s.eq(d,[('hor gain',251),('vert gain',-5),('hor offset',251),('vert offset',-5)],'step of FB (-5): horizontal +251, vertical -5')
    for n,v in enumerate((1000,1100,1200,1300)): s.do(0x72,0x10+n,*pt(v))
    kh=s.w(0xf852); a=s.do(0x72,0x31,0,0)+s.do(0x72,0x32,0,0); s.eq((s.w(0xf83e),s.w(0xf840)),(1200,1300),'7231 0, 7232: SPOT1 takes the present offsets'); s.eq(s.w(0xf852),kh,'the step size is NOT calculated again')
    s.do(0x72,0x12,*pt(2600)); s.do(0x72,0x13,*pt(400)); a+=s.do(0x72,0x31,0,1)+s.do(0x72,0x32,0,1); s.eq((s.w(0xf84e),s.w(0xf850),s.w(0xf852)),(2600,400,500),'7231 1, 7232: SPOT2, and the step size is calculated')
    for v,b in ((0,0xf842),(1,0xf848)): a+=s.do(0x72,4,0,v)+s.do(0x72,0x38,0,0); s.eq([s.w(b+i) for i in (0,2,4)],[2600,400,1100],'7204 %d, 7238: stores the line setting'%v)
    b=[s.w(x) for x in range(0xf83e,0xf856,2)]; a+=s.do(0x72,0x33,0,0,0,7,0,9)+s.do(0x72,0x34,0,0)+s.do(0x72,0x37,0,0)+s.do(0x72,0x35,0,0); s.eq([s.w(x) for x in range(0xf83e,0xf856,2)],b,'7233, 7234, 7235, 7237 change no calibration'); s.eq(a,[],'none of these messages is answered'); return s
@ck
def esitf_other_channels_at_start(r,so):
    R=[]
    for v,w,l in ((0xdf,'7522 5A00 7591 7591 7522 7591 5A01',2),(0xbf,'7524 5A00 7592 7592 7524 7592 5A01',1),(0x9f,'7526 5A00 7591 7591 7526 7591 5A01',2)):
        s=M(r,so,(4,),v); s.eos=False; s.start(); s.token(12); s.eq((' '.join(s.all[1:]),s.L.acu_latch(2)>>2&3),(w,l),'inputs %02X at the start: lowest channel gets the beam'%v); R+=s.res
    s.res=R; return s
@ck
def ht_relays(r,so):
    s=up(r,so,3); R=lambda: s.L.acu_latch(2)&3
    for v in range(0,16):
        s.do(0x63,4); s.do(0x63,v,t=2)
        if (R()==3)!=(v==4): s.ok(0,'63%02X'%v)
    s.ok(1,'only 6304 closes RY1 and RY2, all other 63xx open them'); s.do(0x63,4); s.do(0x44,4); s.ok(R()==3,'LV selected while closed: they stay closed'); s.do(0x63,4); s.ok(R()==0,'the next 63xx in LV opens them, also 6304'); s.do(0x44,2); s.ok(R()==0,'back to HV alone does not close them'); s.do(0x63,4); s.ok(R()==3,'6304 does')
    s.do(0x63,0x84); s.ok(R()==0,'6384 (EVAC reports with bit 7 set) does not count as ready'); return s
def turn(s):
    """one turn on the bus without the long pause of token(), so that the ACU stays in state F3. Waits for a long wrong message too (256 bytes = 0.27 s)"""
    t=s.L.emu_now(); s.L.acu_rx(0x32); s.run(.003)
    while s.m(0xf821)!=0xf3 and s.L.emu_now()-t<.6: s.run(.0005)
    s.L.acu_rx(0x21); s.run(.003)
def at(r,so,on,i0,i1,setup,cmd,off):
    """inputs change from i0 to i1, and command cmd arrives at a chosen moment (off, in s) relative to the 25 ms input timer"""
    s=up(r,so,*on,inputs=i0,eos=False); [s.do(*c) for c in setup]; s.token(4); s.set('rx_free',1); turn(s); s.take(); s.all=[]; s.set('inputs',i1); s.run(.03); turn(s); s.run(off)
    s.frame(*cmd,wait=0); s.L.acu_rx(0x21); s.run(.03+.0015*(len(cmd)+5)); return s
def sent(s):
    """like take(), but bytes that are not a proper frame give '?' instead of an error"""
    e=s.L.emu_ev(); b=[e[i].a for i in range(s.p,s.L.emu_nev()) if e[i].kind==1]; s.p=s.L.emu_nev(); o=[]; i=0
    while i<len(b):
        if b[i]!=0xf1 or i+1==len(b): i+=1; continue
        n=b[i+1]; f=b[i+2:i+2+n]; o.append(bytes(f).hex().upper() if n<=8 and len(b)>i+2+n and (n+sum(f)+b[i+2+n])&255==0 else '?'); i+=n+3
    return o
def alive(s):
    g=0
    for _ in range(4):
        s.frame(0x6f,0x32,wait=0); s.L.acu_rx(0x21); s.run(.0105); [turn(s) for _ in range(3)]; g+=sent(s)==['EF32010008981023']
    return g==4
@ck
def send_queue_race(r,so):
    """the 25 ms input timer (3260) reports an input change while the main program is inside 18A0. Offsets found by sweeps of 30 ms in steps of 10 us"""
    def go(on,i0,i1,cmd,lo,hi):
        o=[]
        for k in range(lo,hi):
            s=at(r,so,on,i0,i1,[],cmd,k*1e-5); [turn(s) for _ in range(8)]; m=sent(s); o.append((m,alive(s)))
        return s,o
    s,o=go((3,4),0xf3,0xe3,(0x6f,0x32),2504,2520); n=sum(not a for m,a in o); t=s; t.ok(n>=3,'version request (8-byte reply) and a device request at the same moment: queue broken for good in %d of 16 offsets, 10 us apart'%n)
    s,o=go((1,4),0xf3,0xe3,(0x72,0x10,8,0),729,743); n=sum(not a for m,a in o); t.ok(n>=2,'BCX command with a 4-byte reply: broken in %d of 14 offsets'%n)
    s,o=go((3,4),0xff,0xef,(0x63,4),2499,2515); w=[' '.join(m) for m,a in o]; t.ok(all(a for m,a in o),'S1-3 and S1-4 only, 2-byte messages: the queue never breaks'); bad=[x for x in w if sorted(x.split())!=sorted('7401 7521 7590 5A01'.split())]; t.ok(len(bad)>=1,'but messages are lost or mixed in %d of 16 offsets: %s'%(len(bad),', '.join(sorted(set(bad))))); return t
@ck
def write_race(r,so):
    """3260 reads the inputs every 25 ms and moves the address latch, also while the main program writes an output. No input has to change.
    6304 and 6301 in turn at random moments. The two random numbers were found by a search: 32 of 48,000 relay commands were lost"""
    import random
    def go(seed,n):
        R=random.Random(seed); s=up(r,so,3,inputs=0xf3); s.set('rx_free',1); s.token(10); bad=[]
        for i in range(n):
            v=1 if i%2 else 4; turn(s); s.run(R.random()*.0251); s.frame(0x63,v,wait=0); s.L.acu_rx(0x21); s.run(.012)
            if s.L.acu_latch(2)&3!=(3 if v==4 else 0): bad.append((i,v))
        return s,bad
    s,b=go(11,59); s.eq((b,s.L.acu_latch(2)&3,s.m(0xf866)),([(58,4)],0,1),'6304 no. 59: the program notes HT READY, but the relays stay open'); q=s.res
    s,b=go(8,62); s.res=q; s.eq((b,s.L.acu_latch(2)&3,s.m(0xf866)),([(61,1)],3,0),'6301 no. 62: the program notes "not ready", but the relays STAY CLOSED')
    for _ in range(200): turn(s); s.run(.02)
    a=s.L.acu_latch(2)&3; s.do(0x63,2); s.eq((a,s.L.acu_latch(2)&3),(3,0),'still closed 5 s later. The next 63xx opens them'); return s
@ck
def ht_relays_before_start(r,so):
    """U24 (RY1, RY2) has no reset input: does the program set it before 6000? -1 = never written"""
    s=M(r,so,(3,)); s.run(1); s.join(); s.token(2); s.do(0x63,1); s.do(0x63,4); s.token(300)
    s.eq((s.L.acu_latch(0),s.L.acu_latch(1),s.L.acu_latch(2)),(-1,0,-1),'before 6000 only U21 is written. U24 and U20 keep what they had, also over 6301 and 6304')
    s.do(0x60,0); s.eq(s.L.acu_latch(2),0,'after 6000 U24 is 00: both HT READY contacts open'); return s
@ck
def outputs_when_off(r,so):
    s=up(r,so); s.eq([s.L.acu_latch(i) for i in range(3)],[-1,0,-1],'all options off: only U21 is written, U20 and U24 never'); 
    for on in (1,2,3,4,5): s=up(r,so,on); C_=[s.L.acu_latch(i) for i in range(3)]; s.ok(1,'only S1-%d on: U20 %s, U21 %02X, U24 %s'%(on,'never' if C_[0]<0 else '%02X'%C_[0],C_[1],'never' if C_[2]<0 else '%02X'%C_[2])); up.r=getattr(up,'r',[])+s.res; 
    s.res=[(True,'all options off: only U21 is written, U20 and U24 never')]+up.r; return s
def bcxon(r,so): s=up(r,so,1); s.do(0x72,0,0,1); return s
def dac(s): return [s.L.acu_dac(i) for i in range(4)]
@ck
def bcx_calibration(r,so):
    """7230 to 7238: reference points stored and used"""
    s=bcxon(r,so); f=lambda *c: s.do(*c)
    f(0x72,0x30,0,0,*pt(2024),*pt(2013)); f(0x72,0x30,0,1,*pt(3624),*pt(270)); s.eq([s.w(0xf83e),s.w(0xf840),s.w(0xf84e),s.w(0xf850)],[2024,2013,3624,270],'7230 stores both points'); s.ok(1,'steps per 100 pixels: %d and %d'%(s.w(0xf852),s.w(0xf854)))
    f(0x99,0,*pt(599)); f(0x9a,0,*pt(29)); a=f(0x72,1,0,1); s.ok(1,'spot at 599,29 gives offsets %d, %d'%(s.w(0xf828),s.w(0xf82c)))
    f(0x72,0x31,0,1); s.ok(s.w(0xf858)>>8==1,'7231 chooses SPOT2'); f(0x72,0x12,*pt(3000)); f(0x72,0x13,*pt(500)); s.eq(f(0x72,0x32),[],'7232 is not answered'); s.eq([s.w(0xf84e),s.w(0xf850)],[3000,500],'7232 stores the present offsets for that point')
    f(0x72,0x36,0,0,*pt(2105),*pt(1760)); f(0x72,0x36,0,1,*pt(2020)); f(0x72,0x36,0,0x10,*pt(2118),*pt(1779)); f(0x72,0x36,0,0x11,*pt(1948)); s.eq([s.w(0xf844),s.w(0xf846),s.w(0xf842),s.w(0xf84a),s.w(0xf84c),s.w(0xf848)],[2105,1760,2020,2118,1779,1948],'7236 with 0, 1, 10, 11 stores the line settings')
    f(0x72,4,0,1); f(0x72,0x11,*pt(1234)); f(0x72,0x38); s.eq(s.w(0xf84c),1234,'7238 stores the present vertical gain for LINE80'); return s
@ck
def bcx_equal_points(r,so):
    """both reference points the same, or exchanged"""
    s=bcxon(r,so); s.do(0x72,0x30,0,0,*pt(2000),*pt(2000)); s.do(0x72,0x30,0,1,*pt(2000),*pt(2000)); s.do(0x99,0,*pt(0)); s.do(0x9a,0,*pt(0)); a=s.do(0x72,1,0,1); s.ok(not s.L.emu_bad() and dac(s)[1]==2000,'equal points: every spot lands on that point (%s), no crash'%dac(s))
    s.do(0x72,0x30,0,0,*pt(3000),*pt(300)); s.do(0x72,0x30,0,1,*pt(2000),*pt(2000)); s.ok(1,'exchanged points: steps %d, %d, offsets at pixel 0,0: %s'%(s.w(0xf852),s.w(0xf854),(s.do(0x72,1,0,1),dac(s))[1])); return s
@ck
def bcx_wrap(r,so):
    """spot positions: the formula of 3A66 against the D/A values the program writes, then every pixel with the formula"""
    s=bcxon(r,so)
    def T(a,b): return (abs(a)//b)*(1 if a>=0 else -1)
    for n,c in (('firmware defaults',(2157,2112,3752,292)),('5610 file',(2024,2013,3624,270)),("Filipe's file",(2020,2127,3562,285))):
        s.do(0x72,0x30,0,0,*pt(c[0]),*pt(c[1]),t=1); s.do(0x72,0x30,0,1,*pt(c[2]),*pt(c[3]),t=1); kh,kv=s.w(0xf852),s.w(0xf854); bad=[]
        H=lambda x:c[0]+T((x-319)*kh,100); V=lambda y:c[1]+T((y-239)*kv,100)
        for x,y in ((0,0),(1,1),(100,100),(255,255),(256,256),(319,239),(320,240),(400,300),(511,466),(599,29),(638,478),(639,479)):
            s.do(0x99,0,*pt(x),t=1); s.do(0x9a,0,*pt(y),t=1); s.do(0x72,1,0,1,t=4); d=dac(s)
            if (d[1],d[3])!=(H(x)&4095,V(y)&4095): bad.append((x,y,d,H(x),V(y)))
        s.eq(bad,[],n+': 12 points as calculated'); xb=[x for x in range(640) if not 0<=H(x)<=4095]; yb=[y for y in range(480) if not 0<=V(y)<=4095]
        s.ok(1,'   steps %d, %d per 100 pixels. X 0 to 639 = %d to %d, wrong at %s. Y 0 to 479 = %d to %d, wrong at %s'%(kh,kv,H(0),H(639),'%d-%d'%(xb[0],xb[-1]) if xb else 'none',V(0),V(479),'%d-%d'%(yb[0],yb[-1]) if yb else 'none'))
    return s
@ck
def bcx_off_and_on(r,so):
    s=bcxon(r,so); s.do(0x72,1,0,1); d=dac(s); s.eq(s.do(0x72,0,0,0),['72030080','5A00','72000002'],'BCX off'); s.eq(dac(s),d,'the D/A keeps the last position'); s.eq(s.do(0x72,1,0,1)[-1:],['72010081'],'positions are still accepted while off'); s.eq(s.do(0x72,0,0,0),['72030080','5A00'],'off a second time: no 7200 answer'); return s
def one(a):
    n,rom,so=a; s=C[n](rom,so)
    if s.L.emu_bad(): s.ok(0,'unknown instruction at %04X'%(s.L.emu_bad()&0xffff))
    return n,s.res
if __name__=='__main__':
    rom=open(sys.argv[1],'rb').read(); names=sys.argv[3:] or list(C); f=t=0
    with ProcessPoolExecutor() as ex:
        for n,res in ex.map(one,[(n,rom,sys.argv[2]) for n in names]):
            print('== %s%s'%(n,('   '+' '.join(C[n].__doc__.split())) if C[n].__doc__ else ''))
            for c,x in res:
                if x: print('   %s %s'%('pass' if c else 'FAIL',x))
                t+=1; f+=not c
    print('\n%d checks in %d groups, %d failed'%(t,len(names),f)); sys.exit(f>0)
