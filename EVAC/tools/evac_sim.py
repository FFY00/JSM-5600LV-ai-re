#!/usr/bin/env python3
"""Run the real EVAC firmware in the H8/338 emulator against a simple plant, print a readable timeline.
usage: evac_sim.py ROM evac_board.so [scenario ...]   (no scenario = all, in parallel)
Times after 'sim' speed-up are firmware timer time. Pump and piston speeds are invented."""
import ctypes as C,sys,os
from concurrent.futures import ProcessPoolExecutor
class Plant(C.Structure):
    _fields_=[(n,C.c_double) for n in 'pir setl seth t_open rough hv tau_rough tau_hv t_heat v4pos vv1pos piston'.split()]+[(n,C.c_int) for n in 'dip sw cw_ok dp_force rp1 rp2 lvfit mon_stuck mon_on v4_stuck vv1_stuck leak pir_force ctrl24 nc_only'.split()]
class Ev(C.Structure): _fields_=[('t',C.c_double),('kind',C.c_int),('a',C.c_int),('b',C.c_int)]
P1=['V1','V2','V3','V6','V7','SL','LMP']; P2=['FT1','VV2','VV3','VV4','VS1','VS2']
VN={0xf81a:'state',0xf81b:'step',0xf832:'fault class',0xf833:'FAULT CODE',0xf81f:'DP ready',0xf820:'vacuum level',0xf821:'HT ready flag',0xf822:'system on',0xf823:'vent requested',0xf824:'LV mode',0xf826:'lock',0xf817:'done'}
ST={1:'DP BACK',2:'DP BACK LOCK',3:'PRE EVAC',4:'PRE EVAC LOCK',5:'EVAC',6:'EVAC LOCK',7:'VENT',8:'VENT LOCK'}
MON={n:i for i,n in enumerate('V1 V2 V3 V6 V7 FT1 VV2 VV3 VV4 V5 V8 VV5'.split())}
LVDIP=0xff&~0x80
class Sim:
    def __init__(s,rom,so,dip=0xff,lv=0,hot=None,speed=1):
        s.L=L=C.CDLL(os.path.abspath(so)); L.emu_now.restype=L.emu_run.restype=C.c_double; L.emu_run.argtypes=L.emu_setspeed.argtypes=[C.c_double]; L.emu_ev.restype=C.POINTER(Ev)
        L.emu_init(rom,len(rom)); s.P=Plant.in_dll(L,'P'); s.P.dip=dip; s.P.lvfit=lv; s.speed(speed)
        if hot: s.P.t_heat=0
        s.notes=[]
    def speed(s,v): s.L.emu_setspeed(C.c_double(v))
    def run(s,t): s.L.emu_run(C.c_double(t))
    def m(s,a): return s.L.emu_peek(a)
    def now(s): return s.L.emu_now()
    def until(s,f,mx,dt=0.25):
        e=s.now()+mx
        while s.now()<e and not s.L.emu_bad():
            if f(): return True
            s.run(dt)
        s.note('TIMEOUT after %gs'%mx); return False
    def note(s,x): s.notes.append((s.now(),'## '+x))
    def press(s,bit,t=1.5): s.P.sw|=bit; s.run(t); s.P.sw&=~bit
    def ready(s): return s.m(0xf821)==1
    def log(s,steps=False):
        o=list(s.notes); n=s.L.emu_nev(); e=s.L.emu_ev(); last=None
        for i in range(n):
            t,k,a,b=e[i].t,e[i].kind,e[i].a,e[i].b; x=None
            if k in(1,2):
                x=', '.join(nm+(' ON' if (nm in('SL','LMP'))==bool(b>>j&1) else ' off') for j,nm in enumerate(P1 if k==1 else P2) if (a^b)>>j&1)
            elif k==3:
                r=[]
                if (a^b)&3: r.append('+24V-CTRL request %s'%('ON' if (b&3)==1 else 'OFF'))
                if (a^b)&12: r.append('HT permit %s'%('off' if b&12 else 'ON'))
                x=', '.join(r)
            elif k==5:
                if a in(0xf81b,0xf817,0xf826) and not steps: continue
                x='%s = %s'%(VN[a],('%d %s'%(b,ST.get(b,'(LV) '+ST.get(b-8,'?')))) if a==0xf81a else '%02X'%b if a==0xf833 else b)
            elif k==6 and b==1: x='send %04X'%(a&0xffff)
            if x: o.append((t,x))
        o.sort(key=lambda q:q[0]); return ['%9.2f  %s'%q for q in o]
def ok(s,want,name): s.note(('PASS ' if want else 'FAIL ')+name)
def cold(rom,so,lv,early=False):
    s=Sim(rom,so,LVDIP if lv else 0xff,lv,speed=4); s.P.t_heat=600 if early else 1000
    s.until(s.ready,2000,1); s.run(3); ok(s,s.ready(),'reached HT READY'); return s
def hot(rom,so,lv):
    s=Sim(rom,so,LVDIP if lv else 0xff,lv,hot=1); s.until(s.ready,300); s.run(3); return s
def sc_cold_nolv(r,so): return cold(r,so,0)
def sc_cold_lv(r,so): return cold(r,so,1)
def sc_cold_nolv_hot_at_600s(r,so): return cold(r,so,0,True)
def sc_hot_nolv(r,so): return hot(r,so,0)
def sc_hot_lv(r,so): return hot(r,so,1)
def sc_vent_nolv(r,so,lv=0):
    s=hot(r,so,lv); s.note('press VENT'); s.press(2); s.until(lambda:s.m(0xf81a)==7 and s.m(0xf817)==1,120); s.run(5); s.note('press EVAC'); s.press(1); s.until(s.ready,300); s.run(2); return s
def sc_vent_lv(r,so): return sc_vent_nolv(r,so,1)
def sc_lvmode(r,so):
    s=hot(r,so,1); s.note('press LV'); s.press(8); s.until(lambda:s.m(0xf824)==1 and s.ready(),400); s.run(3); s.note('press LV again'); s.press(8); s.until(lambda:s.m(0xf824)==0 and s.ready(),400); s.run(3); return s
def sc_lv_fitted_dip_off(r,so): s=hot(r,so,1); return s
def _dipoff(r,so): pass
def sc_lvboard_absent_dip_on(r,so): s=Sim(r,so,LVDIP,0,hot=1); s.run(40); return s
def sc_lvboard_present_dip_off(r,so): s=Sim(r,so,0xff,1,hot=1); s.until(s.ready,300); s.run(3); return s
def fault(r,so,f,t=40,lv=0,pre=None,speed=1):
    s=Sim(r,so,LVDIP if lv else 0xff,lv,hot=1,speed=speed)
    if pre=='ready': s.until(s.ready,300); s.run(5)
    f(s); s.run(t); return s
def S(**k):
    def f(s):
        s.note('inject '+str(k))
        for a,b in k.items(): setattr(s.P,a,b)
    return f
def sc_f_cw(r,so): return fault(r,so,S(cw_ok=0),5,pre='ready')
def sc_f_rp1(r,so): return fault(r,so,S(rp1=0),6,pre='ready')
def sc_f_rp2(r,so): return fault(r,so,S(rp2=0),6,1,pre='ready')
def sc_f_rp2_nolv(r,so): return fault(r,so,S(rp2=0),30,0,pre='ready')
def sc_f_pirani_unplug(r,so): return fault(r,so,S(pir=5.0,pir_force=255,hv=5.0),10,pre='ready')
def sc_f_leak_setl(r,so): return fault(r,so,S(leak=1),470,speed=4)
def sc_f_leak_seth(r,so): return fault(r,so,S(leak=2),1200,speed=4)
def sc_f_dropH(r,so):
    s=fault(r,so,S(leak=2),20,pre='ready'); s.P.pir=2.5; s.note('pirani to between SET-L and SET-H'); s.run(20); s.P.leak=0; s.note('leak gone'); s.until(s.ready,200); s.run(2); return s
def sc_f_drop_slow(r,so):
    s=fault(r,so,S(leak=1),0,pre='ready')
    s.P.hv=0.5; s.P.leak=0; s.P.tau_hv=10; s.P.rough=0.5; s.run(60); return s
def sc_f_drop_sudden(r,so):
    s=fault(r,so,lambda s:0,0,pre='ready'); s.P.pir=0.4; s.P.hv=0.4; s.P.rough=0.4; s.note('instant loss of vacuum: Pirani to 0.4 V in one step'); s.run(60); return s
def sc_f_v2_dead(r,so): return fault(r,so,S(mon_stuck=1<<MON['V2'],pir=0.4),60)
def sc_f_v4_stuck_closed(r,so): return fault(r,so,S(v4_stuck=0),420,speed=4)
def sc_f_v4_stuck_open(r,so): return fault(r,so,S(v4_stuck=1,v4pos=1.0),15)
def sc_f_vv1_stuck_closed(r,so): return fault(r,so,S(vv1_stuck=0),420,1,speed=4)
def sc_f_v5_dead(r,so): return fault(r,so,S(mon_stuck=1<<MON['V5']),15)
def sc_f_v8_dead(r,so): return fault(r,so,S(mon_stuck=1<<MON['V8']),15)
def sc_f_v1_on(r,so): return fault(r,so,S(mon_on=1<<MON['V1']),15)
def sc_f_dp_never_hot(r,so): s=Sim(r,so,speed=8); s.P.dp_force=0; s.run(1850); return s
def sc_f_dp_drop_recover(r,so):
    s=fault(r,so,S(dp_force=0),30,pre='ready'); s.speed(8); s.run(30); s.P.dp_force=1; s.note('DP thermostat hot again'); s.until(s.ready,1200,1); s.run(3); return s
def sc_f_dp_drop_forever(r,so):
    s=fault(r,so,S(dp_force=0),30,pre='ready'); s.speed(8); s.run(950); return s
def sc_f_dip16(r,so): s=Sim(r,so,0xff&~0x84,1,hot=1); s.run(20); return s
def sc_f_host_missing(r,so): s=Sim(r,so,0xff&~0x20,0,hot=1); s.run(150); return s
def sc_f_restart(r,so):
    s=fault(r,so,S(cw_ok=0),5,pre='ready'); s.P.cw_ok=1; s.note('cooling water back'); s.run(5); s.note('hold EVAC+VENT 4 s'); s.press(3,4); s.until(s.ready,200); s.run(2); return s
# DIP S2 as seen in Board Close-ups/FH.jpg: S2-1 and S2-7 ON; two-wire V4/VV1 switches as on wiring sheets 43 and 57
PHOTO=0xff&~0x82
def photo(r,so,t=None,speed=1,nc=3,dip=PHOTO,**k):
    s=Sim(r,so,dip,1,hot=1,speed=speed); s.P.nc_only=nc; s.note('DIP %02X, switch wiring %d, %s'%(dip,nc,k))
    for a,b in k.items(): setattr(s.P,a,b)
    if t: s.run(t)
    else: s.until(s.ready,300); s.run(3); ok(s,s.ready(),'reached HT READY')
    return s
def sc_photo_cold(r,so):
    s=Sim(r,so,PHOTO,1,speed=4); s.P.nc_only=3; s.P.t_heat=1000; s.until(s.ready,2000,1); s.run(3); ok(s,s.ready(),'reached HT READY'); return s
def sc_photo_hot(r,so): return photo(r,so)
def sc_photo_lvmode(r,so):
    s=photo(r,so); s.note('press LV'); s.press(8); s.until(lambda:s.m(0xf824)==1 and s.ready(),400); s.run(3); s.note('press LV again'); s.press(8); s.until(lambda:s.m(0xf824)==0 and s.ready(),400); s.run(3); return s
def sc_photo_vent(r,so):
    s=photo(r,so); s.note('press VENT'); s.press(2); s.until(lambda:s.m(0xf81a)==7 and s.m(0xf817)==1,120); s.run(5); s.note('press EVAC'); s.press(1); s.until(s.ready,300); s.run(2); return s
def sc_photo_v4_stuck_closed(r,so): return photo(r,so,420,4,v4_stuck=0)
def sc_photo_v4_stuck_open(r,so): return photo(r,so,15,v4_stuck=1,v4pos=1.0)
def sc_photo_vv1_stuck_open(r,so): return photo(r,so,15,vv1_stuck=1,vv1pos=1.0)
def sc_photo_v4_cable_off(r,so): return photo(r,so,420,4,nc=7)
def sc_photo_vv1_cable_off(r,so): return photo(r,so,420,4,nc=11)
def sc_photo_3wire_with_s27_on(r,so): return photo(r,so,15,nc=0)
def sc_photo_2wire_with_s27_off(r,so): return photo(r,so,15,dip=0xff&~0x80)
def sc_photo_v2_wire_off(r,so): return photo(r,so,60,mon_stuck=1<<MON['V2'],pir=0.4)
def sc_photo_vv3_wire_off(r,so): return photo(r,so,60,mon_stuck=1<<MON['VV3'],pir=0.4)
# all S2 off, as Filipe reported from the real board; plant=LV hardware fitted or not, nc=0 three-wire, 3 two-wire switches
def _alloff(r,so,lv,nc):
    s=Sim(r,so,0xff,lv,hot=1); s.P.nc_only=nc; s.until(lambda:s.ready() or s.m(0xf833),300); s.run(3)
    if s.ready(): s.note('press LV'); s.press(8); s.run(10); s.note('LV mode flag = %d'%s.m(0xf824))
    return s
def sc_alloff_lv_3wire(r,so): return _alloff(r,so,1,0)
def sc_alloff_lv_2wire(r,so): return _alloff(r,so,1,3)
def sc_alloff_nolv_3wire(r,so): return _alloff(r,so,0,0)
def sc_alloff_nolv_2wire(r,so): return _alloff(r,so,0,3)
# single DIP settings asked about for Filipe's board. No airlock coils (VS1, VS2) fitted.
def _dip(r,so,on,t=100,hot=1):
    s=Sim(r,so,0xff&~sum(0x80>>(n-1) for n in on),1,hot=hot); s.P.nc_only=3; s.note('S2 ON: %s'%(on,)); s.run(t); s.note('fault code %02X, HT ready %d'%(s.m(0xf833),s.m(0xf821))); return s
def sc_dip_1567(r,so): return _dip(r,so,(1,5,6,7))
def sc_dip_157(r,so): return _dip(r,so,(1,5,7))
def sc_dip_167(r,so): return _dip(r,so,(1,6,7))
def sc_dip_17(r,so): return _dip(r,so,(1,7))
# cold start, as in Debugging/JSM-5600LV-failed-evac.mp4
def sc_video_157_cold(r,so): return _dip(r,so,(1,5,7),100,0)
def sc_video_17_cold(r,so): return _dip(r,so,(1,7),1300,0)
def sc_dip_567(r,so): return _dip(r,so,(5,6,7))
ALL={k[3:]:v for k,v in list(globals().items()) if k.startswith('sc_') and k!='sc_lv_fitted_dip_off'}
def one(a):
    n,rp,so=a; r=open(rp,'rb').read()
    try:
        s=ALL[n](r,so); b=s.L.emu_bad(); return n,s.log(),hex(b) if b else '',s.now()
    except Exception as e: return n,[repr(e)],'exc',0
if __name__=='__main__':
    rp,so=sys.argv[1:3]; ns=sys.argv[3:] or list(ALL)
    with ProcessPoolExecutor(min(12,os.cpu_count() or 4)) as ex:
        for n,l,b,t in ex.map(one,[(n,rp,so) for n in ns]):
            print('\n===== %s (ended at %.0f s)%s'%(n,t,' BAD OPCODE '+b if b else '')); print('\n'.join(l))
