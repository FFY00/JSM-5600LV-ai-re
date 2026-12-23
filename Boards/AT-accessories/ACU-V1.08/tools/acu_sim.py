#!/usr/bin/env python3
"""Run the real ACU firmware (AT U44 V1.08) in the H8/338 emulator and print what it does.
usage: acu_sim.py ROM acu_board.so [scenario ...]      (no scenario = all)
The other end of the RS485 bus is a minimal stand-in for the EOS board: it registers address 32, then
hands it the token. Its timing is invented. Board decoding follows the schematic and the GAL dumps."""
import ctypes as C,sys,os
class Ev(C.Structure): _fields_=[('t',C.c_double),('kind',C.c_int),('a',C.c_int),('b',C.c_int)]
LN={20:('U20',['PCD relay off (cup out)','DMASW line high']),21:('U21',['XRAY1_2','RM1_2','LSP','EXT_SCAN','LSP_EN']),22:('U24',['RY1','RY2','ES0','ES1'])}
DN={10:'hor gain',11:'hor offset',12:'vert gain',13:'vert offset'}
VN={0xf831:'self-requested scan (F831)',0xf857:'F857',0xf856:'line speed set',0xf858:'spot number',0xf85a:'ESITF channel',0xf85b:'ESITF external scan',0xf861:'PCD state',0xf865:'LV mode',0xf866:'HT ready',0xf867:'vent locked'}
class Sim:
    def __init__(s,rom,so,on=(),inputs=0xff):
        s.L=L=C.CDLL(os.path.abspath(so)); L.emu_run.argtypes=[C.c_double]; L.emu_run.restype=L.emu_now.restype=C.c_double; L.emu_ev.restype=C.POINTER(Ev)
        d=0xff
        for k in on: d&=~(1<<(k-1))
        L.emu_init(rom,len(rom)); s.set('dip',d); s.set('inputs',inputs); s.notes=[]
    def set(s,n,v): C.c_int.in_dll(s.L,n).value=v
    def get(s,n): return C.c_int.in_dll(s.L,n).value
    def m(s,a): return s.L.emu_peek(a)
    def w(s,a): return s.m(a)<<8|s.m(a+1)
    def run(s,t): s.L.emu_run(t)
    def note(s,x): s.notes.append((s.L.emu_now(),'## '+x))
    def bus(s,*b,wait=.03):
        for x in b: s.L.acu_rx(x)
        s.run(wait)
    def join(s):
        """bus start-up as the slave firmware expects it from address 20"""
        s.bus(0xfa,wait=.05); s.bus(0xfb); s.bus(0x32); s.bus(0xfd); s.bus(0x32); s.bus(0x20); s.bus(0xfe)
    def token(s,n=1):
        """give the ACU its turn; when it passes the turn on (state F3 again), the next board answers with 21"""
        for _ in range(n):
            t=s.L.emu_now(); s.L.acu_rx(0x32); s.run(.003)
            while s.m(0xf821)!=0xf3 and s.L.emu_now()-t<.045: s.run(.0005)
            s.L.acu_rx(0x21); s.run(max(.003,t+.05-s.L.emu_now()))
    def msg(s,*d,t=6):
        """data frame, as bytes; then give the ACU the token t times so that it can answer"""
        s.note('receive '+bytes(d).hex().upper()); q=[len(d)]+list(d); s.L.acu_rx(0x21); s.bus(0xf1,*q,-sum(q)&255); s.token(t)
    def inp(s,v,why): s.note('inputs %02X: %s'%(v,why)); s.set('inputs',v); s.token(7)
    def start(s):
        s.run(1); s.join(); s.token(2); s.msg(0x60,0x00,t=0)
        for _ in range(200):
            s.token()
            if s.m(0xffd0)&0x40: break      # TMR1 compare A interrupt on = start-up finished
        s.note('start-up finished'); s.token(4)
    def log(s,raw=False):
        o=list(s.notes); e=s.L.emu_ev(); n=s.L.emu_nev(); i=0; tx=[]
        while i<n:
            t,k,a,b=e[i].t,e[i].kind,e[i].a,e[i].b; x=None
            if k==6: x='send '+''.join('%02X'%e[i+1+j].a for j in range(a)); i+=a
            elif k in LN:
                nm,bits=LN[k]; x=nm+' = %02X  '%b+' '.join(bits[j]+'='+str(b>>j&1) for j in range(len(bits)))
                if a==b: x=None
            elif k in DN: x='DAC %-11s %d'%(DN[k],b)
            elif k==5: x='%s = %d'%(VN.get(a,'%04X'%a),b) if a in VN else None
            elif raw and k==1: x='tx %02X'%a
            if x: o.append((t,x))
            i+=1
        o.sort(key=lambda q:q[0]); r=[]; c=0
        for i,(t,x) in enumerate(o):            # fold refused retries of the same message
            c+=1
            if i+1<len(o) and o[i+1][1]==x and x[:4]=='send': continue
            r.append((t,x+(' (tried %d times, queue full)'%c if c>1 else ''))); c=0
        o=r; return ['%8.3f  %s'%q for q in o]
def st(*on,inputs=0xff):
    def f(rom,so): s=Sim(rom,so,on,inputs); s.start(); return s
    return f
S={}
def sc(f): S[f.__name__]=f; return f
@sc
def boot_all_off(r,so): return st()(r,so)
@sc
def boot_photo_dip_3_4(r,so): return st(3,4)(r,so)
@sc
def boot_all_on(r,so): return st(1,2,3,4,5)(r,so)
@sc
def version(r,so): s=st()(r,so); s.msg(0x6f,0x32); return s
@sc
def bus_dead(r,so):
    s=Sim(r,so,(1,2,3,4,5)); s.run(30); s.note('30 s, nobody on the bus. start-up finished: %s'%bool(s.m(0xffd0)&0x40)); return s
@sc
def vent_lock(r,so):
    s=st(3)(r,so); s.note('external unit not connected, both inputs open')
    s.msg(0x63,0x01); s.msg(0x63,0x04); s.inp(0xf7,'RY4 only'); s.inp(0xfb,'RY3 only'); s.inp(0xf3,'both VENT LOCK inputs pulled to 0 V'); s.inp(0xff,'open again'); s.msg(0x63,0x05); return s
@sc
def vent_lock_safe_at_boot(r,so):
    s=st(3,inputs=0xf3)(r,so); s.msg(0x63,0x04); return s
@sc
def vent_lock_lv(r,so):
    s=st(3)(r,so); s.msg(0x63,4); s.msg(0x44,4); s.inp(0xf3,'both VENT LOCK inputs pulled to 0 V in LV mode'); s.msg(0x63,1); s.msg(0x63,4); s.msg(0x44,2); s.msg(0x63,4); return s
@sc
def esitf(r,so):
    s=st(4)(r,so); s.inp(0xef,'CH1 asks for external scan'); s.msg(0x5a,4); s.inp(0xff,'CH1 released'); s.msg(0x5a,2)
    s.inp(0xdf,'CH2 asks'); s.msg(0x5a,4); s.inp(0xff,'CH2 released'); s.msg(0x5a,2); s.inp(0xbf,'CH3 asks'); s.msg(0x5a,4); s.inp(0xff,'released'); s.msg(0x5a,2); return s
@sc
def esitf_two_channels(r,so):
    s=st(4)(r,so); s.inp(0xcf,'CH1 and CH2 ask together'); s.msg(0x5a,4); s.inp(0xdf,'CH1 released, CH2 still asks'); s.msg(0x5a,2); return s
@sc
def esitf_from_pc(r,so):
    s=st(4)(r,so); s.msg(0x75,1); s.msg(0x75,0x11); s.inp(0xdf,'CH2 asks'); s.msg(0x5a,4); s.msg(0x75,0x12); s.msg(0x75,0); s.msg(0x5a,2); s.msg(0x75,1); s.msg(0x5a,4); return s
@sc
def esitf_active_at_boot(r,so):
    s=st(4,inputs=0xef)(r,so); s.note('CH1 was already asking at start-up'); s.token(20); return s
@sc
def pcd(r,so):
    s=st(2,5)(r,so); s.msg(0x73,1); s.inp(0xfe,'cup reports in'); s.msg(0x73,0); s.inp(0xff,'cup reports out'); s.inp(0xfe,'cup moved in by hand'); s.msg(0x73,1); s.inp(0xff,'cup out'); return s
@sc
def pcd_stuck(r,so):
    s=st(2,5)(r,so); s.msg(0x73,1); s.note('cup never reports in, 20 s'); s.token(330); s.inp(0xfe,'cup in'); s.msg(0x73,0); s.note('cup stays in, 20 s'); s.token(330); return s
@sc
def dmasw(r,so):
    s=st(5)(r,so); s.msg(0x76,0); s.msg(0x76,1); return s
def bcx(s):
    s.msg(0x72,0,0,1); s.msg(0x5a,4); return s
def pt(v): return [v>>8,v&255]
@sc
def bcx_modes(r,so):
    s=bcx(st(1)(r,so)); s.msg(0x72,1,0,1); s.msg(0x72,1,0,0); s.msg(0x72,1,0,2); s.msg(0x72,2,0,1); s.msg(0x72,2,0,0); s.msg(0x72,3,0,1); s.msg(0x72,3,0,2); s.msg(0x72,3,0,0); s.msg(0x72,0,0,0); s.msg(0x5a,2); return s
@sc
def bcx_geometry(r,so):
    s=bcx(st(1)(r,so))
    for x0,x1,y0,y1,w in ((319,319,239,239,'centre'),(0,0,0,0,'top left'),(639,639,479,479,'bottom right')):
        s.note('spot at pixel %d,%d (%s)'%(x0,y0,w)); s.msg(0x99,0,*pt(x0)); s.msg(0x99,1,*pt(x1)); s.msg(0x9a,0,*pt(y0)); s.msg(0x9a,1,*pt(y1)); s.msg(0x72,1,0,1)
    for a in ((0,639,0,479),(160,479,120,359),(0,319,0,239)):
        s.note('area x %d-%d, y %d-%d'%a); s.msg(0x99,0,*pt(a[0])); s.msg(0x99,1,*pt(a[1])); s.msg(0x9a,0,*pt(a[2])); s.msg(0x9a,1,*pt(a[3])); s.msg(0x72,1,0,2)
    for y in (0,239,479):
        s.note('line at y %d'%y); s.msg(0x9a,0,*pt(y)); s.msg(0x72,1,0,0)
    s.msg(0x72,4,0,1); s.msg(0x72,1,0,0); return s
@sc
def bcx_adjust(r,so):
    s=bcx(st(1)(r,so)); s.msg(0x72,0x10,*pt(1000)); s.msg(0x72,0x20,0,5); s.msg(0x72,0x20,0,0xfb); s.msg(0x72,0x11,*pt(1000)); s.msg(0x72,0x21,0,5); s.msg(0x72,0x21,0,0xfb)
    s.msg(0x72,0x12,*pt(2000)); s.msg(0x72,0x22,0,0xfb); s.msg(0x72,0x13,*pt(2100)); s.msg(0x72,0x23,0,0xfb); s.msg(0x72,0x10,*pt(5000)); s.msg(0x72,0x10,*pt(0xfff0)); return s
@sc
def messages_ignored_when_switch_off(r,so):
    s=st()(r,so)
    for m in ((0x72,0,0,1),(0x73,1),(0x63,4),(0x75,1),(0x76,1)): s.msg(*m)
    return s
if __name__=='__main__':
    rom=open(sys.argv[1],'rb').read(); names=sys.argv[3:] or list(S)
    for n in names:
        s=S[n](rom,sys.argv[2]); print('===== %s'%n); print('\n'.join(s.log())); print('unknown instruction: %s\n'%('none' if not s.L.emu_bad() else hex(s.L.emu_bad())))
