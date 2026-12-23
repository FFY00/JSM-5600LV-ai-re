#!/usr/bin/env python3
"""Odd input orders and failures, run on LV V1.04 and V1.07 side by side.
usage: lv_odd.py [scenario ...]      (builds the two board models itself, about half a minute for all)
Uses the board model and the Sim class of each version's own lv_sim.py. Each line says what the firmware did."""
import importlib.util as iu, os, subprocess, sys, tempfile
from concurrent.futures import ProcessPoolExecutor
H=os.path.dirname(os.path.abspath(__file__)); OUT=os.path.join(H,'../../..'); sys.dont_write_bytecode=True
ROM={'V1.04':'terminus/FP/LV-FP-U9-V1.04-PS00015.bin','V1.07':'FFY00/FP/LV-FP-U9-V1.07-PS00015.bin'}
def mod(v):
    q=iu.spec_from_file_location('lv'+v[-2:],os.path.join(H,'..','LV-'+v,'tools','lv_sim.py')); m=iu.module_from_spec(q); q.loader.exec_module(m); return m
class Box:
    """A Sim plus names that hold for both versions. Variables from F836 up sit 2 lower in V1.04."""
    def __init__(s,v,so,**k):
        s.v=v; s.new=v=='V1.07'; m=mod(v); s.rom=open(os.path.join(OUT,'Firmware',ROM[v]),'rb').read(); s.out=[]
        class Q(m.Sim):
            def log(q): return super().log()
        s.s=Q(s.rom,so,**k); s.P=s.s.P
    def a(s,x): return x if s.new or x<0xF7C4 else x-2
    def m(s,x): return s.s.m(s.a(x))
    def poke(s,x,b): s.s.L.emu_poke(s.a(x),b)
    def w(s,x): return s.m(x)<<8|s.m(x+1)
    def __getattr__(s,n): return getattr(s.__dict__['s'],n)
    def say(s,t): s.out.append(t)
    pos=property(lambda s:s.m(0xF83C)); settled=property(lambda s:s.m(0xF849)==1); searching=property(lambda s:s.m(0xF84C)==1)
    def values(s,h,t0): return [int(x[4:8],16) for t,x in s.s.sent if x[:4]==h and t>=t0]
    def settle(s,mx=320): return s.s.until(lambda:s.settled,mx)
def step_zero(b):
    "7116 0000, needle step 0, as PC software 4.04 sends it"
    b.lv()
    for p in (20,80,130):
        b.host('7106%04X'%p); b.run(3); t=b.now(); b.host('71160000'); b.run(2); b.say('position %d, after 7116 0000: %d, needle reports %s, 7104 %s'%(p,b.pos,b.values('7186',t),b.values('7104',t)))
def wrap(b):
    "800 um: steps up from a position above the manual limit"
    b.lv(); b.host('71020001'); b.host('710600FA'); b.run(4); p=b.pos; b.poke(0xF84D,1)
    b.say('position %d, orifice flag set back to 800 um in memory'%p); q=[]
    for i in range(8): b.host('71160001'); q.append(b.pos)
    b.say('eight steps up: %s'%q)
def wrap_real(b):
    "The same reached with messages only: automatic at 200 Pa, then manual and steps up"
    b.lv(); b.auto(200); b.settle(); b.host('71000000','manual'); p=b.pos; q=[]
    for i in range(3): b.host('71160001'); q.append(b.pos)
    b.say('automatic left the needle at %d (limit 140), steps up give %s'%(p,q))
def wrap_blocked(b):
    "The same after a blocked air inlet: automatic opens the needle, then steps up by hand (800 um)"
    b.lv(); b.P.gain=0.03; b.auto(100); t=b.now(); b.until(lambda:b.got('710A',t),400); p=b.pos; q=[]
    for i in range(6): b.host('71160001'); q.append(b.pos)
    b.say('automatic gave up at %d, steps up: %s'%(p,q))
def vent_blip(b):
    "Gauge above the vent level for 0.3 s while a message arrives, then good again"
    b.lv(); b.auto(30); b.settle(); b.P.vented=1; b.s.L.emu_run(0.06); b.host('6700','any message'); b.P.vented=0; b.P.p=30; t=b.now(); b.run(60)
    b.say('suspended=%d after 60 s, pressure reports since: %d'%(b.m(0xF848),len(b.got('7107',t)))); b.P.leak=20; b.run(60); b.say('leak of 20 Pa: needle %d, reports %d, model %.0f Pa'%(b.pos,len(b.got('7107',t)),b.P.p))
    b.host('6304','HT READY again'); b.run(30); b.say('after the next 6304: suspended=%d, reports %d'%(b.m(0xF848),len(b.got('7107',t))))
def vent_quiet(b):
    "The same, but no message arrives during the 0.3 s"
    b.lv(); b.auto(30); b.settle(); b.P.vented=1; b.s.L.emu_run(0.3); b.P.vented=0; b.P.p=30; b.run(5); b.say('suspended=%d'%b.m(0xF848))
def vent_echo(b):
    "Gauge above the vent level for good, search running: one report for every message heard"
    b.lv(); b.auto(30); b.run(3); b.P.vented=1; b.run(1); t=b.now()
    for i in range(5): b.host('6700')
    b.say('5 messages heard, 7108 sent: %s'%['%04X'%x for x in b.values('7108',t)])
def leak_floor(b):
    "A leak keeps the pressure too high: how far does the needle close?"
    b.lv(); b.P.leak=60; b.auto(50); t=b.now(); b.until(lambda:b.got('710A',t),700); b.say('50 Pa asked: needle stopped at %d, timeout after %.0f s'%(b.pos,b.now()-t))
def leak_floor_all(b):
    "The same for several targets, a leak of target + 30 Pa"
    b.lv(); r=[]
    for pa in (10,20,30,70,100):
        b.P.leak=0; b.host('71020001'); b.host('71060000'); b.host('71060040'); b.run(20); b.P.leak=pa+30; b.auto(pa); t=b.now(); b.until(lambda:b.got('710A',t),500); r.append('%d Pa: %d'%(pa,b.pos)); b.host('6304')
    b.say('needle at the timeout: '+', '.join(r))
def blocked(b):
    "Air inlet blocked (pressure stays at 7 Pa): how far does the needle open?"
    b.lv(); b.P.gain=0.03; r=[]
    for pa in (30,100):
        b.host('71020001'); b.auto(pa); t=b.now(); b.until(lambda:b.got('710A',t),500); r.append('%d Pa: %d'%(pa,b.pos))
    b.say('needle at the timeout: '+', '.join(r))
def learn_off(b):
    "7142 00 with only some table entries filled"
    b.lv(); b.auto(30); b.settle(); b.auto(50); b.settle(); b.host('714200','learning off'); b.run(1); g=[b.m(0xF855+i) for i in range(12)]; n=[b.m(0xF887+i) for i in range(12)]; b.say('10-65 Pa gauge codes %s'%g); b.say('10-65 Pa positions   %s'%n)
    t=b.now(); b.auto(35); b.run(0.3); b.say('35 Pa then starts at %d (table in the ROM: 36)'%b.pos); b.settle(); b.say('settled after %.0f s at %d'%(b.now()-t,b.pos))
def ready_midway(b):
    "6304 during a search, without a vent before it"
    b.lv(); b.host('71060000'); b.P.gain=0.7; b.auto(100); b.run(40); t=b.now(); p=b.P.p; b.host('6304'); b.run(0.3); v=b.values('7107',t); b.say('target 100 Pa, model %.0f Pa, direction %04X: reports %s'%(p,b.w(0xF850),v)); t=b.now(); b.run(30); b.say('next reports %s'%b.values('7107',t)[:3])
def small_targets(b):
    "Targets 0 and 5 Pa: the position comes from memory outside the table"
    b.lv()
    for pa,x in ((5,0xF887+255),(0,0xF887+254)):
        for g in (0,77,200):
            b.host('71060032'); b.run(2); b.poke(x,g) if b.new else b.s.L.emu_poke(x-2,g); b.auto(pa); b.run(0.2); b.say('target %d Pa, memory cell holds %d: needle %d, 7185 %s'%(pa,g,b.pos,b.values('7185',0)[-1:])); b.host('71000000')
def big_target(b):
    "Targets above 270 Pa"
    b.lv(); b.host('71020001')
    for pa in (280,300,400,1000):
        b.host('71060064'); b.run(2); b.auto(pa); b.run(0.5); p=b.pos; b.run(60); b.say('target %d Pa: first %d, after a minute %d, model %.0f Pa'%(pa,p,b.pos,b.P.p)); b.host('71000000')
def odd_targets(b):
    "Targets that are not in the position table (all are above 135 Pa): where does the needle go first?"
    b.lv(); r=[]; b.host('71020001'); t=0x3E44 if b.new else 0x3ADE
    for start,pa in ((0,136),(40,136),(40,183),(100,183),(200,136),(200,175)):
        b.host('7106%04X'%start); b.run(25); g=b.m(0xF83E); now=b.rom[t+2*g]<<8|b.rom[t+2*g+1]; b.auto(pa); b.run(0.2); b.say('needle %d (%d Pa), target %d Pa: needle to %d'%(start,now,pa,b.pos)); b.host('71000000')
def pc_list(b):
    "Every pressure of the PC 5.26 list: is it in the position table, and is the first needle position always the same?"
    t=0x4044 if b.new else 0x3CDE; tab=[b.rom[t+2*i]<<8|b.rom[t+2*i+1] for i in range(256)]; pas=list(range(10,131))+list(range(140,271,10)); b.lv(); b.host('71020001')
    miss=[p for p in pas if p not in tab]; b.say('%d pressures from 10 up, not in the position table: %s'%(len(pas),miss or 'none')); r={}
    b.P.tau=.2; b.P.slew=2000
    for start in (0,250):
        for pa in pas:
            b.host('710600%02X'%start); b.run(2); b.auto(pa); b.run(.1); r.setdefault(pa,[]).append(b.pos); b.host('71000000')
    diff=[(p,q) for p,q in r.items() if q[0]!=q[1] and p>=14]; b.say('first position from needle 0 and from 250 differs for: %s'%(diff or 'none (14 Pa and up)'))
    bad=[(p,q[1],tab[q[1]]) for p,q in r.items() if p>=14 and tab[q[1]]!=p]; b.say('first position does not carry the target in the table for: %s'%(bad or 'none')); b.say('10 to 13 Pa: %s'%{p:r[p] for p in range(10,14)})
def first_jump(b):
    "First needle position: learned entries, targets between them, and targets under 14 Pa"
    b.lv(); t=0x3E44 if b.new else 0x3ADE; code=lambda pa:min(range(5,256),key=lambda g:abs((b.rom[t+2*g]<<8|b.rom[t+2*g+1])-pa)); g=code(33)
    def go(pa,start=0):
        b.host('7106%04X'%start); b.run(25); b.auto(pa); b.run(.2); p=b.pos; b.host('71000000'); return p
    b.say('nothing learned: 33 Pa %d, 8 Pa from 0: %d, 8 Pa from 40: %d, 13 Pa from 0: %d'%(go(33),go(8),go(8,40),go(13)))
    b.host('714027%02X63'%g,'free entry 39: gauge code of 33 Pa, position 99'); r=[]
    for pa in (29,31,32,33,34,36,37,38): r.append('%d Pa: %d'%(pa,go(pa)))
    b.say('learned 33 Pa at 99 (gauge code %d): '%g+', '.join(r)+'. Codes: '+', '.join('%d'%code(p) for p in (29,31,32,33,34,36,37,38)))
def learn_free(b):
    "Settling at values between the fixed ones: where they are kept"
    b.lv()
    for pa in (33,48,71,34):
        b.auto(pa); b.settle(); b.host('71000000'); b.say('settled at %d Pa: entries 39 to 42 now %s'%(pa,[(b.m(0xF855+i),b.m(0xF887+i)) for i in range(39,43)]))
def order_target_first(b):
    "Target sent before automatic, then start"
    b.lv(); b.host('71050032'); b.host('71000001'); b.host('71010001'); b.run(1); b.say('7185 %s, searching %d, target used %d'%(b.values('7185',0),b.searching,b.w(0xF842)))
def order_start_first(b):
    "Start before the target, target afterwards"
    b.lv(); b.host('71000001'); b.host('71010001'); b.host('71050032'); b.run(30); b.say('target asked %d, target used %d, needle %d'%(b.w(0xF842),b.w(0xF840),b.pos))
def target_midway(b):
    "New target without a new start while regulating"
    b.lv(); b.auto(30); b.settle(); b.host('71050064','100 Pa, no start'); b.run(60); b.say('still regulates to %d Pa, needle %d'%(b.w(0xF840),b.pos))
def lv_again(b):
    "4404 while regulating"
    b.lv(); b.auto(30); b.settle(); t=b.now(); b.host('4404'); b.say('control=%d (2 manual), searching=%d, sent %s'%(b.m(0xF84B),b.searching,[x for q,x in b.sent if q>=t]))
def hv_midway(b):
    "4402 while regulating, then LV again"
    b.lv(); b.auto(30); b.settle(); p=b.pos; b.host('4402'); b.run(5); b.say('needle stays at %d (%d before)'%(b.pos,p)); b.lv(); b.run(1); b.say('back in LV: control=%d, needle %d'%(b.m(0xF84B),b.pos))
def release_in_hv(b):
    "7103 in high vacuum"
    b.P.evac=1; b.host('71030000'); b.run(3); b.say('needle goes to %d in HV mode, sent %s'%(b.pos,[x for t,x in b.sent if t>b.now()-3.2]))
def orifice_midway(b):
    "Orifice changed while regulating, and set to the same value"
    b.lv(); b.auto(30); b.settle(); b.host('71020000','same value'); a=b.searching; b.host('71020001','400 um'); b.say('same value: searching=%d. Changed: searching=%d, control=%d'%(a,b.searching,b.m(0xF84B)))
def jam(b):
    "Needle jammed at 40"
    b.lv(); b.host('71060028'); b.run(3); b.P.stuck=1; b.auto(100); t=b.now(); b.until(lambda:b.got('710A',t),400); b.say('timeout after %.0f s, target ran to %d, 7186 reports the target (%d), any 7109: %s'%(b.now()-t,b.pos,b.values('7186',0)[-1],b.values('7109',0)))
def trip_in_range(b):
    "Upper limit TP1 set too low: the cut-off trips at 4.0 V"
    b.lv(); b.host('71020001'); b.host('710600C8'); b.run(4); t=b.now(); b.P.trip=1; b.host('710600FF'); b.run(5); b.say('7109 values %s, motor on=%d, needle goes on to %.0f'%(b.values('7109',t),b.P.relay,b.P.needle))
def lost_vv2(b):
    "EVAC never hears 'open VV2' when leaving the 1 Pa setting"
    b.lv(); b.auto(1); b.run(20); real=b.s.follow; b.s.follow=lambda o:None; b.auto(30); t=b.now(); b.run(2); b.s.follow=real; b.until(lambda:b.got('710A',t),400); b.say('VV2 open=%d, needle ran to %d, asked again: %s, last pressures %s'%(b.P.vv2,b.pos,b.values('7104',t),b.values('7107',t)[-2:]))
def garbage_table(b):
    "Table entries that make no sense"
    b.lv(); b.host('714004FFFF','entry 4 (30 Pa): FF FF'); b.auto(30); b.run(0.3); b.say('30 Pa starts at %d'%b.pos); b.run(3); b.say('needle %d, model %.0f Pa'%(b.P.needle,b.P.p)); b.settle(); b.say('settles at %d, entry now %d %d'%(b.pos,b.m(0xF859),b.m(0xF88B)))
def table_2002(b):
    "The table of Filipe's machine of March 2002 written by the PC: manual limit and first jumps"
    T={}
    for l in open(os.path.join(OUT,'sem-ffy00-adjustment-2002.tsv')):
        c=l.rstrip('\n').split('\t')
        if len(c)>5 and c[1]=='LV' and c[5]: k,w=c[2].rsplit('_',1); T.setdefault(k,{})[w]=int(c[5])
    o=[str(x)+'PA' for x in [*range(10,135,5),*range(140,280,10)]]+['USER%d'%i for i in range(1,12)]
    b.lv()
    for i,k in enumerate(o):
        if k in T: b.host('7140%02X%02X%02X'%(i,T[k]['DATA'],T[k]['POS']))
    b.host('710600FF'); b.say('manual limit with 800 um: %d'%b.pos); r=[]
    for pa in (10,30,50,100,130): b.host('71060000'); b.run(12); b.auto(pa); b.run(0.3); r.append('%d Pa: %d'%(pa,b.pos)); b.host('71000000')
    b.say('first positions: '+', '.join(r))
def zero_table(b):
    "A PC without a saved table writes 50 zero entries"
    b.lv(); b.auto(30); b.settle(); b.host('71000000')
    for i in range(50): b.host('7140%02X0000'%i)
    b.host('71060000'); b.run(10); b.auto(50); b.run(0.3); b.say('50 Pa starts at %d (table in the ROM: 53)'%b.pos)
def full_queue(b):
    "Transmit queue never emptied (no turn on the bus): what is lost, and does the program go on?"
    b.lv(); b.s.drain=lambda:[]
    for i in range(12): b.host('71160001')
    b.say('needle still follows: %d'%b.pos); b.s.send('7141FF'); b.run(5); p=b.pos; b.s.send('71160001'); b.run(2); b.say('table request with a full queue: next step obeyed=%s'%(b.pos!=p))
def full_both(b):
    "Table request while both queues are full, then the bus takes messages again"
    b.lv(); q=type(b.s).drain; b.s.drain=lambda:[]
    b.s.send('7141FF'); b.s.L.emu_run(0.6)
    try:
        while 1: b.s.send('670000')
    except AssertionError: pass
    b.s.L.emu_run(1); del b.s.drain; t=b.now(); b.run(10); b.say('after the bus is free again: entries sent %d, end %d'%(len(b.got('71C1',t)),len(b.got('71CF',t)))); used=(b.s.m(b.s.rx[2])-b.s.m(b.s.rx[1]))%32; b.say('unread messages: %d bytes of 32'%used); 
    if used<20: p=b.pos; b.host('71160001'); b.say('step obeyed=%s'%(b.pos!=p))
    else: b.say('the program is stuck, only a reset helps')
def run(j):
    v,n,so=j
    try: b=Box(v,so); globals()[n](b); o=b.out+(['UNKNOWN INSTRUCTION %04X'%(b.s.L.emu_bad()&0xffff)] if b.s.L.emu_bad() else [])
    except Exception as e: o=['ERROR %r'%e]
    return o
def main():
    al=[k for k,f in list(globals().items()) if callable(f) and getattr(f,'__doc__',0) and f.__module__==__name__ and k not in('Box','main','run','mod')]; nm=sys.argv[1:] or al; d=tempfile.mkdtemp(prefix='lvodd_'); so={}
    for v in ROM: so[v]=os.path.join(d,v+'.so'); subprocess.run(['gcc','-w','-O2','-shared','-fPIC','-o',so[v],os.path.join(H,'..','LV-'+v,'tools','lv_board.c'),'-lm'],check=True)
    J=[(v,n,so[v]) for n in nm for v in ROM]
    with ProcessPoolExecutor(min(6,os.cpu_count())) as x: R=list(x.map(run,J))
    for i,n in enumerate(nm):
        a,b=R[2*i],R[2*i+1]; print('\n== %s: %s'%(n,globals()[n].__doc__))
        if a==b: print(*['   both    '+l for l in a],sep='\n')
        else:
            for v,o in zip(ROM,(a,b)): print(*['   %s   '%v+l for l in o],sep='\n')
if __name__=='__main__': main()
