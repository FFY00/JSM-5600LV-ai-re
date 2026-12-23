#!/usr/bin/env python3
"""Run the real LV firmware (FP U9) in the H8/338 emulator against a simple needle valve and chamber.
usage: lv_sim.py LV_ROM lv_board.so [scenario ...]
       lv_sim.py LV_ROM lv_board.so --evac EVAC_ROM evac_board.so [pair scenario ...]
The RS485 wire itself is not modelled: messages are moved between the firmware's own message queues.
Needle speed and chamber response are invented. Firmware decisions and delays are real."""
import ctypes as C,os,sys
class Lv(C.Structure):
    _fields_=[(n,C.c_double) for n in 'needle slew p tau gain leak'.split()]+[(n,C.c_int) for n in 'vv2 evac vented amp_dead stuck trip valve_force pir_force relay dac dacb'.split()]
class Ev(C.Structure): _fields_=[('t',C.c_double),('kind',C.c_int),('a',C.c_int),('b',C.c_int)]
VN={0xF847:'LV mode',0xF848:'suspended',0xF849:'settled',0xF84B:'control (1 auto, 2 manual)',0xF84C:'search running',0xF84D:'orifice (1=800, 2=400)',0xF84E:'needle found at start',0xF84F:'EVAC says VV2 closed',0xF853:'learning',0xF792:'manual limit with 800 um',0xF8BB:'vent option',0xF8BC:'needle hold (1 closed, 2 open)'}
class Node:
    """One emulated board, with access to the message queues the firmware itself uses."""
    def __init__(s,rom,so,rx,tx):
        s.L=L=C.CDLL(os.path.abspath(so)); L.emu_now.restype=L.emu_run.restype=C.c_double; L.emu_run.argtypes=[C.c_double]; L.emu_ev.restype=C.POINTER(Ev)
        L.emu_init(rom,len(rom)); s.rx,s.tx=rx,tx; s.sent=[]
    def m(s,a): return s.L.emu_peek(a)
    def w(s,a): return s.m(a)<<8|s.m(a+1)
    def now(s): return s.L.emu_now()
    def send(s,h):                               # put a message in the receive queue, as the receive interrupt would
        d=bytes.fromhex(h); b,r,w=s.rx; p=s.m(w)
        used=(p-s.m(r))%32
        assert used+len(d)+1<32,'receive queue full'
        for x in bytes([len(d)])+d: s.L.emu_poke(b+p,x); p=(p+1)%32
        s.L.emu_poke(w,p)
    def drain(s):                                # take messages from the transmit queue, as the bus would
        b,r,w,z=s.tx; out=[]
        while s.m(r)!=s.m(w):
            p=s.m(r); n=s.m(b+p); d=bytes(s.m(b+(p+1+i)%z) for i in range(n)); s.L.emu_poke(r,(p+1+n)%z); out.append(d.hex().upper())
        s.sent+= [(s.now(),x) for x in out]; return out
# (buffer, read index, write index[, size])
LVQ=((0xF80B,0xF832,0xF833),(0xF7C4,0xF7E5,0xF7E8,32)); EVQ=((0xF885,0xF8AC,0xF8AD),(0xF84E,0xF85F,0xF862,16))
class Sim(Node):
    def __init__(s,rom,so,boot=True,**k):
        super().__init__(rom,so,*LVQ); s.P=Lv.in_dll(s.L,'P'); s.notes=[]; s.fails=0; s.search=0
        for a,b in k.items(): setattr(s.P,a,b)
        if boot: s.ok(s.until(lambda:any(x[1][:4]=='7186' for x in s.sent),60),'start-up finished'); s.search=s.now(); s.note('(needle search steps not listed)'); s.run(1)
    def tick(s,dt): s.L.emu_run(dt); s.follow(s.drain())
    def follow(s,out):                           # stands in for EVAC: VV2 follows 7104 while the chamber is pumped
        for x in out:
            if x[:4]=='7104' and s.P.evac:
                s.P.vv2=0 if x[4:]=='0001' else 1; s.send('71040004' if not s.P.vv2 else '71040002')
    def run(s,t):
        e=s.now()+t
        while s.now()<e and not s.L.emu_bad(): s.tick(0.02)
    def until(s,f,mx):
        e=s.now()+mx
        while s.now()<e and not s.L.emu_bad():
            s.tick(0.02)
            if f(): return True
        return False
    def note(s,x): s.notes.append((s.now(),'## '+x))
    def ok(s,c,x): s.fails+=not c; s.note(('PASS ' if c else 'FAIL ')+x)
    def host(s,h,why=''): s.note('receive %s %s'%(h,why)); s.send(h); s.run(0.1)
    def got(s,h,since=0): return [t for t,x in s.sent if x.startswith(h) and t>=since]
    def lv(s): s.P.evac=1; s.host('4404','LV mode'); s.host('6304','HT READY'); s.run(2)
    def auto(s,pa): s.host('71000001','automatic'); s.host('7105%04X'%pa,'go to %d Pa'%pa); s.host('71010001','start')
    def log(s):
        o=list(s.notes)+[(t,'send '+x+(' (%d Pa)'%int(x[4:],16) if x[:4]=='7107' else '')) for t,x in s.sent]; e=s.L.emu_ev()
        for i in range(s.L.emu_nev()):
            v=e[i]
            if v.kind==1 and s.search and v.t<s.search: continue
            o.append((v.t,{1:'needle target %d'%v.a,2:'motor '+('connected' if v.a else 'CUT OFF, LD1 on'),5:'%s = %d'%(VN.get(v.a,''),v.b)}[v.kind]))
        if s.L.emu_bad(): o.append((s.now(),'FAIL unknown instruction at %04X'%(s.L.emu_bad()&0xffff))); s.fails+=1
        o.sort(key=lambda q:q[0]); return ['%8.2f  %s'%q for q in o]
def settled(s): return s.m(0xF849)==1
def sc_start(r,b):
    "Power-on with the needle at code 200: no search, driven to 0"
    s=Sim(r,b,boot=False,needle=200); s.run(6); t=s.got('7186'); s.ok(bool(t) and t[0]<0.5,'start-up over in %.2f s'%t[0]); s.ok(s.m(0xF83C)==0 and s.P.needle<1,'target 0, needle driven from 200 to %.0f'%s.P.needle); return s
def sc_start_patched(r,b):
    "Same, with the time limit at 1CC2 changed from 9C40 to 7FFF in memory only: the search works"
    r=r[:0x1cc2]+b'\x7f\xff'+r[0x1cc4:]; s=Sim(r,b,needle=200); s.ok(abs(s.m(0xF83C)-200)<=8,'found the needle at %d (is 200) after %.1f s'%(s.m(0xF83C),s.got('7186')[0])); return s
def sc_start_message(r,b):
    "LV mode message in the first 0.3 s is obeyed, then forgotten when start-up ends"
    s=Sim(r,b,boot=False); s.P.evac=1; s.run(0.1); s.host('4404','LV mode'); s.run(3); s.ok(bool(s.got('71000002')) and s.m(0xF847)==0,'answered, but not in LV mode afterwards'); return s
def sc_auto_27(r,b):
    "Automatic, 27 Pa"
    s=Sim(r,b); s.lv(); s.auto(27); s.ok(s.until(lambda:settled(s),320),'settled'); s.run(60); s.ok(abs(s.P.p-27)<4,'pressure %.1f Pa'%s.P.p); return s
def sc_auto_curve_off(r,b):
    "Automatic, 30 then 60 then 30 Pa, real pressure 25 % below the ROM curve"
    s=Sim(r,b,gain=0.75); s.lv()
    for pa in(30,60,30):
        t=s.now(); s.auto(pa); s.run(0.5); s.ok(s.until(lambda:settled(s),320),'settled in %.0f s'%(s.now()-t)); s.run(5); s.ok(abs(s.P.p-pa)<=4,'pressure %.1f Pa'%s.P.p)
    return s
def sc_auto_1pa(r,b):
    "Lowest setting: VV2 closed instead of regulating"
    s=Sim(r,b); s.lv(); s.auto(1); s.run(40); s.ok(not s.P.vv2 and s.m(0xF83C)==0,'VV2 closed, needle target 0'); s.auto(30); s.run(1); s.ok(s.P.vv2==1,'VV2 open again'); return s
def sc_timeout(r,b):
    "A leak keeps the pressure above the target: gives up"
    s=Sim(r,b,leak=80); s.lv(); s.auto(20); t=s.now(); s.ok(s.until(lambda:s.got('710A'),700),'timeout 710A after %.0f s'%(s.now()-t)); s.run(1); return s
def sc_timeout_off(r,b):
    "Same with the timeout switched off by 7143"
    s=Sim(r,b,leak=80); s.lv(); s.host('714301'); s.auto(20); s.run(600); s.ok(not s.got('710A'),'no timeout in 600 s'); return s
def sc_limit(r,b):
    "Position signal leaves its window: motor cut off, then recovery by 7103"
    s=Sim(r,b); s.lv(); s.auto(27); s.run(20); s.P.valve_force=2; s.note('position signal to 0.04 V'); s.run(2); s.ok(bool(s.got('71090001')) and not s.P.relay,'reported 7109 0001, motor off')
    s.P.valve_force=-1; s.note('signal good again'); s.run(20); s.ok(not s.P.relay,'stays off by itself'); s.host('7103','release'); s.run(5); s.ok(s.P.relay==1 and s.m(0xF83C)==100,'motor on, needle target 100'); return s
def sc_limit_400(r,b):
    "Release after a lock with the 400 um orifice"
    s=Sim(r,b); s.lv(); s.host('71020001','400 um'); s.host('7103','release'); s.run(3); s.ok(s.m(0xF83C)==220,'needle target 220'); return s
def sc_limit_glitch(r,b):
    "Cut-off trips while the A/D value is good: the motor is reconnected at once"
    s=Sim(r,b); s.lv(); s.host('71060028','position 40'); s.run(2); s.P.trip=1; s.run(1); s.ok(s.P.relay==1 and bool(s.got('71090000')),'reconnected, 7109 0000'); return s
def sc_limit_standing(r,b):
    "7103 while the position signal is still bad: the motor is connected with no protection"
    s=Sim(r,b); s.lv(); s.P.valve_force=2; s.note('position signal to 0.04 V'); s.run(2); n=len(s.got('71090001')); s.host('7103','release'); s.run(20); s.ok(s.P.relay==1 and len(s.got('71090001'))==n,'motor on for 20 s, no new report'); return s
def sc_manual(r,b):
    "Manual: step, absolute position, 800 um limit, lowest position"
    s=Sim(r,b); s.lv(); a=s.m(0xF83C); s.host('71160001','up'); s.ok(s.m(0xF83C)==a+1,'one step up'); s.host('711600FF','down'); s.ok(s.m(0xF83C)==a,'one step down'); s.host('710600C8','position 200'); s.ok(s.m(0xF83C)==140,'held to 140 with 800 um')
    s.host('71020001','400 um'); s.host('710600C8','position 200'); s.ok(s.m(0xF83C)==200,'200 allowed with 400 um'); s.host('71060000','position 0'); s.run(3); s.host('71060000','position 0 again'); s.run(1); s.ok(s.P.vv2==0,'VV2 closed on the second request at 0'); s.host('71060003'); s.run(1); s.ok(s.P.vv2==1,'VV2 open from 3 up'); return s
def sc_vent(r,b):
    "Vent and pump down again while regulating"
    s=Sim(r,b); s.lv(); s.auto(27); s.until(lambda:settled(s),320); s.P.evac=0; s.P.vented=1; s.host('6305','VENT'); s.ok(s.m(0xF848)==1,'suspended'); n=len(s.sent); s.run(60); s.ok(len(s.sent)==n,'silent while vented'); s.P.vented=0; s.P.evac=1; s.host('6303','EVAC'); s.ok(s.until(lambda:settled(s),320),'settles again by itself'); return s
def sc_glitch_at_0(r,b):
    "Cut-off trips with the needle at rest at 0, as after every power-on: the firmware calls that out of range"
    s=Sim(r,b); s.lv(); s.P.trip=1; s.run(1); s.ok(not s.P.relay and bool(s.got('71090001')),'motor stays off, 7109 0001'); return s
def sc_no_4404(r,b):
    "4404 missed: a target is refused, and start runs once without one"
    s=Sim(r,b); s.P.evac=1; s.host('6304'); s.auto(27); s.run(60); s.ok(not s.got('7185'),'target ignored'); s.ok(s.m(0xF83C)==s.P.dac and s.m(0xF842)*256+s.m(0xF843)==0,'needle target %d, requested pressure 0'%s.m(0xF83C)); return s
def sc_shows_target(r,b):
    "Settled in automatic: the board reports the target, not the reading"
    s=Sim(r,b,gain=0.75); s.lv(); s.auto(30); s.until(lambda:settled(s),320); t=s.now(); s.run(60); v={int(x[4:],16) for q,x in s.sent if x[:4]=='7107' and q>=t}
    s.ok(v=={30},'reports %s, model pressure %.1f Pa'%(v,s.P.p)); s.host('71000000','manual'); s.P.leak=2; s.run(10); s.ok(int(s.sent[-1][1][4:],16)!=30,'manual reports the reading again'); return s
def sc_auto_idle(r,b):
    "Automatic selected but not started after a reset: reports 20 Pa whatever the pressure is"
    s=Sim(r,b); s.lv(); s.host('71060064','position 100'); s.host('71000001','automatic'); t=s.now(); s.run(20); v={int(x[4:],16) for q,x in s.sent if x[:4]=='7107' and q>=t}; s.ok(v=={20},'reports %s, model pressure %.0f Pa'%(v,s.P.p)); return s
def sc_disturbed(r,b):
    "Large leak after settling: the board leaves 'settled' and the time limit runs again"
    s=Sim(r,b); s.lv(); s.auto(27); s.until(lambda:settled(s),320); s.run(30); s.P.leak=60; s.note('leak of 60 Pa'); t=s.now(); s.run(20); s.ok(not settled(s),'no longer settled'); s.ok(s.until(lambda:s.got('710A'),400),'timeout after %.0f s'%(s.now()-t)); return s
def sc_stop_ignored(r,b):
    "7101 0000 is answered as stopped, but the search goes on"
    s=Sim(r,b,leak=80); s.lv(); s.auto(20); s.run(10); s.host('71010000','stop'); s.ok(bool(s.got('71010002')),'answers stopped'); s.ok(s.m(0xF84C)==1,'search still running'); return s
def sc_manual_limit(r,b):
    "The 800 um manual limit follows learned positions for 130 and 140 Pa"
    s=Sim(r,b); s.lv(); s.host('710600C8','position 200'); s.ok(s.m(0xF83C)==140,'limit 140 after reset'); s.host('714018A078','entry 24: position 120'); s.host('714019AA8C','entry 25: position 140'); s.host('710600C8','position 200'); s.ok(s.m(0xF83C)==130,'limit now %d'%s.m(0xF83C)); return s
def sc_vent_accepted(r,b):
    "4304 (vent accepted) already suspends the control"
    s=Sim(r,b); s.lv(); s.auto(27); s.run(20); s.host('4304'); s.ok(s.m(0xF848)==1,'suspended'); return s
def sc_vent_option_off(r,b):
    "4311 and 4310 without 4324 do nothing"
    s=Sim(r,b); s.lv(); s.host('71060028','position 40'); s.host('4311'); s.host('4310'); s.run(1); s.ok(s.P.dac==40 and not s.got('43'),'needle target stays 40, no answer'); return s
def sc_vent_option(r,b):
    "Vent option on, while regulating: needle fully open for 4311, back for 4310, then control resumes"
    s=Sim(r,b); s.lv(); s.host('4324','option on'); s.auto(27); s.until(lambda:settled(s),320); a=s.m(0xF83C); s.host('4304','vent accepted'); s.host('4311','VV2 about to open'); s.run(5)
    s.ok(s.P.dac==255 and bool(s.got('4314')),'needle driven to 255, answer 4314'); s.host('4310','VV2 about to close'); s.run(5); s.ok(s.P.dac==a and bool(s.got('4312')),'needle back at %d, answer 4312'%a); s.P.vented=1; s.P.evac=0; s.host('6305','VENT'); s.run(30)
    s.P.vented=0; s.P.evac=1; s.host('6303','EVAC'); s.ok(s.until(lambda:settled(s),320),'settles again'); return s
def sc_vent_option_cut(r,b):
    "Vent option on, manual control, 4310 lost: the needle stays fully open after the next pump-down"
    s=Sim(r,b); s.lv(); s.host('4324','option on'); s.host('71060050','position 80'); s.run(3); s.host('4304'); s.host('4311'); s.run(5); s.host('6305'); s.run(5); s.host('6303'); s.host('6304'); s.run(30); s.ok(s.P.dac==255 and s.m(0xF83C)==80,'needle at 255, board remembers 80'); s.host('71160001','one step up'); s.run(3); s.ok(s.P.dac==81,'one step puts it at 81'); return s
def sc_hv_reports(r,b):
    "4402 stops the pressure reports"
    s=Sim(r,b,evac=1); s.run(3); s.ok(s.got('7107')!=[],'reports before'); s.host('4402','HV mode'); n=len(s.got('7107')); s.P.p=60; s.run(30); s.ok(len(s.got('7107'))==n,'none after'); return s
def sc_gauge_open(r,b):
    "Gauge signal reads zero"
    s=Sim(r,b); s.lv(); s.P.pir_force=0; s.auto(30); s.run(400); s.ok(bool(s.got('710A')),'timeout 710A'); s.ok(s.m(0xF83C)>100,'needle was driven open to %d'%s.m(0xF83C)); return s
def sc_learn(r,b):
    "Learning run, 800 um"
    s=Sim(r,b,gain=0.8,tau=2); s.lv(); s.host('714201','learn'); s.ok(s.until(lambda:s.got('714202'),4000),'finished'); s.run(1)
    v=[s.m(0xF887+i) for i in range(0,25,2)]; s.ok(all(v) and v==sorted(v),'positions for 10-130 Pa: %s'%v); return s
def sc_version(r,b):
    "Version request"
    s=Sim(r,b); s.host('6F31'); s.run(0.2); s.ok(s.got('EF31')!=[],'answer '+s.sent[-1][1]); return s
# ---- both boards: the EVAC firmware runs too, and each hears the other ----
class Pair(Sim):
    def __init__(s,r,b,er,eb):
        sys.dont_write_bytecode=True; sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../../FH-vacuum/EVAC-V2.01/tools'))
        import evac_sim
        s.e=e=evac_sim.Sim(er,eb,evac_sim.PHOTO,1,hot=1); e.P.nc_only=3
        s.q=q=Node.__new__(Node); q.L=e.L; q.rx,q.tx=EVQ; q.sent=[]; s.link=True
        super().__init__(r,b)
        s.ok(s.until(e.ready,300),'EVAC reached HT READY in HV'); s.run(2)
    def tick(s,dt):
        s.L.emu_run(dt); s.e.L.emu_run(s.now()-s.e.now())
        a,c=s.drain(),s.q.drain()
        if s.link:
            for x in a: s.q.send(x)
            for x in c: s.send(x)
        s.P.vv2=int(not s.e.m(0xFFB3)>>1&1); s.P.evac=int(s.e.m(0xF824)==1 and s.e.m(0xF81A)&7==5)
    def evac(s,h,why=''): s.note('host to EVAC: %s %s'%(h,why)); s.q.send(h); s.send(h); s.run(0.3)
    def press(s): s.note('press LV'); s.e.P.sw|=8; s.run(1.5); s.e.P.sw&=~8
    def to_lv(s): s.press(); s.ok(s.until(lambda:s.e.m(0xF824)==1 and s.e.ready(),400),'EVAC reached HT READY in LV'); s.run(2)
    def log(s):
        o=super().log()+['%8.2f      EVAC sends %s'%q for q in s.q.sent]; vv=[l for l in s.e.log() if 'VV2' in l or 'FAULT' in l]
        o+=['%8.2f      EVAC: %s'%(float(l.split(None,1)[0]),l.split(None,1)[1]) for l in vv]
        o.sort(key=lambda l:float(l.split(None,1)[0])); return o
def pr_normal(*a):
    "LV on, 30 Pa, 1 Pa, 30 Pa, LV off"
    s=Pair(*a); s.ok(s.m(0xF847)==0,'LV board idle in HV'); s.to_lv(); s.ok(s.m(0xF847)==1,'LV board in LV mode'); s.auto(30); s.ok(s.until(lambda:settled(s),320),'settled'); s.auto(1); s.run(5); s.ok(not s.P.vv2 and s.m(0xF84F)==1,'EVAC closed VV2 and said so'); s.auto(30); s.run(5); s.ok(s.P.vv2 and s.m(0xF84F)==0,'EVAC opened VV2 and said so')
    s.press(); s.ok(s.until(lambda:s.e.m(0xF824)==0 and s.e.ready(),400),'EVAC back in HV'); s.ok(s.m(0xF847)==0,'LV board idle'); return s
def pr_repeat_lv(*a):
    "The PC asks for LV when the machine is already in LV"
    s=Pair(*a); s.to_lv(); s.evac('4401','LV again'); s.ok(s.e.m(0xF824)==1 and s.m(0xF847)==0,'EVAC still in LV, LV board has left it'); s.auto(30); s.run(20); s.ok(not s.got('7185'),'pressure target ignored'); s.evac('63FF','status poll'); s.ok(s.m(0xF847)==1,'a status poll repairs it'); return s
def pr_repeat_hv(*a):
    "The PC asks for HV when the machine is already in HV"
    s=Pair(*a); s.evac('4400','HV again'); s.ok(s.e.m(0xF824)==0 and s.m(0xF847)==1,'EVAC still in HV, LV board believes LV'); s.evac('63FF','status poll'); s.ok(s.m(0xF847)==0,'a status poll repairs it'); return s
def pr_poll_midway(*a):
    "Status poll while EVAC is switching from HV to LV"
    s=Pair(*a); s.press(); s.run(1); s.ok(s.m(0xF847)==1,'LV board in LV mode'); s.evac('63FF','status poll'); x=s.m(0xF847); y=s.e.m(0xF824); s.note('LV board LV=%d, EVAC LV=%d'%(x,y)); s.until(lambda:s.e.m(0xF824)==1 and s.e.ready(),400); s.run(5); s.ok(s.m(0xF847)==0 and s.e.m(0xF824)==1,'at HT READY EVAC is in LV, the LV board is not'); return s
def pr_board_dead(*a):
    "LV board disconnected from the bus"
    s=Pair(*a); s.link=False; s.to_lv(); s.run(30); s.ok(s.e.m(0xF833)==0,'no EVAC fault'); s.ok(s.P.vv2==1,'VV2 open anyway'); s.ok(s.m(0xF847)==0,'nothing regulates'); return s
def run(j):
    f=globals()[j[0]]; s=f(*j[1:]); l=s.log(); return s.fails,'\n===== %s: %s\n'%(j[0][3:],f.__doc__)+'\n'.join(l)
def main():
    a=sys.argv[1:]; rd=lambda p:open(p,'rb').read(); ev=None
    if '--evac' in a: i=a.index('--evac'); ev=(rd(a[i+1]),a[i+2]); names=a[2:i]+a[i+3:]
    else: names=a[2:]
    pre='pr_' if ev else 'sc_'; al=[k[3:] for k in globals() if k.startswith(pre)]; bad=0
    from concurrent.futures import ProcessPoolExecutor
    names=names or al
    with ProcessPoolExecutor(min(6,os.cpu_count())) as x:
        for f,t in x.map(run,[(pre+n,rd(a[0]),a[1])+(ev or ()) for n in names]): bad+=f; print(t,flush=True)
    sys.exit(bool(bad))
if __name__=='__main__': main()
