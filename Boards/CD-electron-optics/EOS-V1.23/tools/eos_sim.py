#!/usr/bin/env python3
"""Run the real EOS firmware (board CD, U17) in the H8/338 emulator, send it RS485 commands and print what it does.
usage: eos_sim.py ROM eos_board.so [scenario ...]        no scenario = all, in parallel
       eos_sim.py ROM eos_board.so cmd "40 04" "4F 03"    send your own commands after start-up
Only digital behaviour is modelled: bus traffic, DAC codes, switches and delays. No lens, beam or video."""
import ctypes as C,sys,os
from concurrent.futures import ProcessPoolExecutor
class Ev(C.Structure): _fields_=[('t',C.c_double),('kind',C.c_int),('a',C.c_int),('b',C.c_int)]
# (group, address of the low byte) of 12-bit DACs, single-byte DACs and latches
DAC12={(0,0x00):'OL fine',(0,0x01):'ACC ref',(0,0x04):'OL coarse',(0,0x05):'CL1',(0,0x08):'AFC coil',(0,0x09):'wobbler/DFU amplitude',(0,0x0C):'stig A',(0,0x0D):'stig B',
 (1,0x40):'mag A',(1,0x41):'mag B',(1,0x44):'shift A',(1,0x45):'shift B',(2,0xAC):'video gain',(2,0xAD):'brightness',(2,0xBC):'shadow contrast',(2,0xBD):'compo brightness',
 (3,0x8C):'H size',(3,0x8D):'H pos',(3,0x90):'V size',(3,0x91):'V pos',(3,0x94):'scan corr A',(3,0x95):'scan corr B',(3,0x98):'rot 98',(3,0x99):'rot 99',(3,0x9C):'rot 9C',(3,0x9D):'rot 9D'}
REG={(0,0x10):'CE latch',(0,0x14):'CE 14',(0,0x30):'gun shift X',(0,0x31):'gun tilt X',(0,0x34):'gun shift Y',(0,0x35):'gun tilt Y',(1,0x50):'range',(1,0x54):'V offset',(1,0x55):'V gain',(1,0x58):'H offset',(1,0x59):'H gain',
 (1,0x74):'AFC align 74',(1,0x75):'AFC align 75',(2,0xA0):'DH latch',(2,0xA4):'PMT HV lo',(2,0xA8):'PMT HV hi',(2,0xB0):'BEI latch',(2,0xB4):'HV2 lo',(2,0xB8):'HV2 hi',(2,0xC8):'option C8',(3,0x80):'CH speed',(3,0x84):'CH mode',(3,0x88):'CH wobbler'}
UPD={(0,0x20),(0,0x24),(0,0x28),(0,0x2C),(1,0x60),(1,0x78),(2,0xC0),(2,0xC4),(3,0xA0),(3,0xA4),(3,0xA8),(3,0xAC),(3,0xB0)}
class Sim:
    def __init__(s,rom,so,bus=1,boot=5.0):
        s.L=L=C.CDLL(os.path.abspath(so)); L.emu_run.argtypes=[C.c_double]; L.emu_run.restype=L.emu_now.restype=C.c_double; L.emu_ev.restype=C.POINTER(Ev)
        L.emu_init(rom,len(rom)); L.eos_master(bus); s.out=[]; s.n=0; s.hi={}; s.fr=[]; s.p6=0xff; s.fail=0
        s.run(boot); s.boot=s.take()
    def run(s,t): s.L.emu_run(t)
    def m(s,a): return s.L.emu_peek(a)
    def w(s,a): return s.m(a)<<8|s.m(a+1)
    def take(s):
        """events since the last call: ('io',name,value), ('tx',bytes), ('blank',0/1), ('v50',0/1), ('bad',text)"""
        e=s.L.emu_ev(); r=[]
        for i in range(s.n,s.L.emu_nev()):
            t,k,a,b=e[i].t,e[i].kind,e[i].a,e[i].b
            if k==4:
                s.fr.append(a)
                f=s.fr
                while f and f[0]!=0xf1: f.pop(0)
                if len(f)>2 and len(f)==f[1]+3: r.append((t,'tx',bytes(f[2:-1]),(sum(f[1:])&255)==0)); s.fr=[]
            elif k==1:
                g,ad=a>>8,a&255
                if (g,ad) in UPD: continue
                if (g,ad&~2) in DAC12 and ad&2: s.hi[g,ad&~2]=b
                elif (g,ad) in DAC12: r.append((t,'io',DAC12[g,ad],(s.hi.get((g,ad),0)&15)<<8|b))
                elif (g,ad) in REG: r.append((t,'io',REG[g,ad],b))
                else: r.append((t,'bad','unknown I/O address %d.%02X'%(g,ad),b))
            elif k==2 and (a^b)&0x20: r.append((t,'blank',0 if b&0x20 else 1,0))
            elif k==3: r.append((t,'v50',b,0))
            elif k==7: r.append((t,'bad','strobe with chip select high',b))
            elif k==8: r.append((t,'bad','read of register %04X'%a,b))
        s.n=s.L.emu_nev()
        if s.n>=199000: s.note('LOG FULL')
        return r
    def note(s,x): s.out.append('            '+x)
    def show(s,ev,t0=0):
        last=None
        for x in ev:
            if x[1]=='tx': y='send '+x[2].hex(' ').upper()+('' if x[3] else ' BAD CHECKSUM')
            elif x[1]=='io': y='%s = %X'%(x[2],x[3])
            elif x[1]=='blank': y='BEAM '+('BLANKED' if x[2] else 'ON')
            elif x[1]=='v50': y='I/O bus to '+('V50' if x[2] else 'EOS')
            else: y='!! %s %X'%(x[2],x[3])
            if y!=last: s.out.append('%10.3f  %s'%(x[0]-t0,y))
            last=y
    def cmd(s,h,t=0.4,show=1):
        d=bytes.fromhex(h); s.take(); t0=s.L.emu_now(); s.L.eos_frame(d,len(d)); s.run(t); ev=s.take()
        if show: s.out.append('  >> '+d.hex(' ').upper()); s.show(ev,t0)
        return ev
    def ok(s,c,name): s.note(('PASS ' if c else 'FAIL ')+name); s.fail+=not c
def io(ev,n): return [x[3] for x in ev if x[1]=='io' and x[2]==n]
def tx(ev): return [x[2].hex().upper() for x in ev if x[1]=='tx']
def T(rom,a,n): return [rom[a+2*i]<<8|rom[a+2*i+1] for i in range(n)]
def sc_boot(r,so):
    s=Sim(r,so); s.show(s.boot); s.ok('772F' in tx(s.boot),'ready message 772F'); s.ok([x[2] for x in s.boot if x[1]=='blank'][-1:]==[0],'beam unblanked at the end'); return s
def sc_nobus(r,so):
    s=Sim(r,so,bus=0,boot=1.0); s.ok(not io(s.boot,'range'),'start-up stops before the magnification is set'); s.ok(s.m(0xffbb)&0x10==0x10,'P6.4 stays high: green LED LD1 stays dark')
    s.L.eos_master(1); s.run(5); e=s.take(); s.ok('772F' in tx(e) and not s.m(0xffbb)&0x10,'continues when the bus appears, LD1 lights'); return s
def sc_version(r,so): s=Sim(r,so); s.ok(tx(s.cmd('6F22'))==['EF22010203990719'],'version'); return s
def sc_blank(r,so):
    s=Sim(r,so); a=s.cmd('4701'); s.ok(tx(a)==['4704'] and s.m(0xffbb)&0x20==0,'4701 blanks'); a=s.cmd('4700'); s.ok(tx(a)==['4702'] and s.m(0xffbb)&0x20,'4700 unblanks')
    s.cmd('7720'); a=s.cmd('4700'); s.ok(s.m(0xffbb)&0x20==0,'after 7720, 4700 does not unblank'); s.cmd('7721'); s.cmd('4700'); s.ok(s.m(0xffbb)&0x20,'after 7721 it does'); return s
def sc_blank_kv(r,so):
    s=Sim(r,so); s.cmd('7720'); a=s.cmd('0000',4); s.ok(s.m(0xffbb)&0x20==0,'lock 7720 survives a kV change'); a=s.cmd('48 01',4); s.ok(s.m(0xffbb)&0x20==0,'and a lens reset'); return s
def sc_kv(r,so):
    s=Sim(r,so); t=T(r,0x94fe,55); bad=[]
    for i in range(55):
        a=s.cmd('00%02X'%i,2.5,0); v=io(a,'ACC ref')
        if v[-1:]!=[t[i]] or '6000' not in tx(a): bad.append((i,v,tx(a)))
    s.note(str(bad)[:300]); s.ok(not bad,'all 55 kV codes end at the ACC reference in table 94FE'); [s.cmd(c,4) for c in ('0037','0014','2001','2000')]; return s
def sc_relative(r,so):
    s=Sim(r,so); s.ok(s.m(0xf7b0)==0x12,'start-up ends at magnification code 12 (x70)')
    for c in ('28000040','0801FFF0'): s.ok(not io(s.cmd(c),'CL1'),c+' does not change CL1')
    s.ok(io(s.cmd('08000900'),'CL1')==[0x900],'0800 sets CL1'); return s
def sc_cal_lengths(r,so):
    s=Sim(r,so)
    for c,n,v in (('1E000123','H offset',0x23),('1E010124','V offset',0x24),('1E020125','H gain',0x25),('1E030126','V gain',0x26),('1E08210900','H pos',0x900),('1E09210901','V pos',0x901),('1E0A210902','H size',0x902),('1E0B210903','V size',0x903)):
        s.ok(io(s.cmd(c),n)==[v],c+' sets '+n)
    s.cmd('09000700',1); s.ok('1E840700' in tx(s.cmd('1E04')),'1E04 accepted with 2 bytes'); return s
def sc_option_gain(r,so):
    s=Sim(r,so); s.cmd('4F10'); a=s.cmd('4F00'); s.ok(io(a,'video gain')==[0],'leaving option signal 10 for signal 00 sets the video gain to 0 instead of 400')
    a=s.cmd('15000721'); s.ok(io(a,'video gain')==[0x400],'the next contrast command repairs it'); return s
def sc_led(r,so):
    s=Sim(r,so,boot=0); t=0
    while t<1 and (t<.01 or s.m(0xffbb)&0x10): s.run(.002); t+=.002
    s.note('LD1 lights at %.2f s'%t); s.ok(.1<t<.3,'LD1 is dark first, then lights'); return s
def sc_kv_noblank(r,so):
    s=Sim(r,so); s.cmd('3E01'); a=s.cmd('0005',4,0); s.ok(not [x for x in a if x[1]=='blank'] and io(a,'OL coarse')[-1]==0x97e and 0 in io(a,'OL coarse'),'after 3E01 a kV change ramps the objective lens and does not blank'); s.ok(set(io(a,'ACC ref'))=={T(r,0x94fe,55)[5]},'and sets the ACC reference without a ramp'); return s
def sc_ol(r,so):
    s=Sim(r,so); s.cmd('09000800',1.2); s.cmd('09010123'); s.cmd('29000001'); s.cmd('29010001'); s.cmd('2900FFFF'); s.cmd('09000100',1.2); s.cmd('2900FFFF'); return s
def sc_wd(r,so):
    s=Sim(r,so); s.cmd('0D00',.3,0)
    for v in (1300,1500,1700,1779,1800,1900,2000,2100,2200,2300,2430,2600,2800,3000,3200,3400,3600,3800,4000):
        a=s.cmd('0900%04X'%v,1.1,0)+s.cmd('0D00',.4,0); s.note('30 kV, OL coarse %4d: WD %5.1f mm, magnification x%d, sent %s'%(v,s.w(0xfa3e)/10,magval(r,s.m(0xf7b0)),[x for x in tx(a) if x[:2]in('68','1F')]))
    return s
def magval(r,c): return r[0x94de+(c&31)]*10**(c>>5)
def sc_lenses(r,so):
    s=Sim(r,so)
    for c in ('08000123','28000010','0A000900','0B000A00','2A00FFF0','10000900','1140','1250','0411','0522','0633','0744','25FE'): s.cmd(c,1.0 if c[:2]=='10' else .4)
    return s
def sc_shift(r,so):
    s=Sim(r,so)
    for c in ('0E000900','0F000700','0E0109000700','4C20','4C80','4C00','3D220000','3D22005A','3D22002D','3D800000','3D000000'): s.cmd(c,.6)
    return s
def sc_mag(r,so):
    s=Sim(r,so); s.cmd('09000898',1.2,0); rows=[]; prev=None
    for b in range(0x88):
        a=s.cmd('0D%02X'%b,.2,0); g=io(a,'range'); m=io(a,'mag A')
        rows.append((b,s.m(0xf7b0),magval(r,s.m(0xf7b0)),g[-1:] and g[-1],m[-1:] and m[-1],io(a,'scan corr A')[-1:]))
    for q in rows:
        k=(q[3],)
        if q[0] in(0,1,0x87) or q[0]&31==0 or k!=prev: s.note('code %02X -> used %02X = x%d, range %s, mag DAC %s, corr %s'%(q[0],q[1],q[2],q[3],q[4],q[5]))
        prev=k
    [s.cmd(c,.3) for c in ('0D88','2DFF','2D01')]; return s
def sc_scan(r,so):
    s=Sim(r,so)
    for i in range(7): s.cmd('4B%02X'%i)
    for c in ('4F05','4F06','4F00','5A01','5A00','5901','5902','7201','5901','5902'): s.cmd(c)
    return s
def sc_signal(r,so):
    s=Sim(r,so)
    for i in list(range(16))+[0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0]: s.cmd('4F%02X'%i)
    return s
def sc_video(r,so):
    s=Sim(r,so)
    for c in ('4004','4002','15000900','16000900','4F01','15000900','16000900','4F02','15000900','16000900','4F03','15000900','16000900','17000123','18000234','5001','5000','5103','5100','5C00','5C01'): s.cmd(c)
    return s
def sc_video_v50(r,so): s=Sim(r,so); [s.cmd(c) for c in ('5D01','15000900','95000900','95000A00','96000900','97000123','8D33','5D00','15000900')]; return s
def sc_wobbler(r,so):
    s=Sim(r,so)
    for c in ('4901','4900','4A01','0C40','4A00','4D01','4D00'): s.cmd(c,2.5 if c in('4900',) else .5)
    return s
def sc_reset(r,so):
    s=Sim(r,so); a=s.cmd('4801',5,0); q=io(a,'ACC ref'); s.note('ACC ref steps: '+' '.join('%d'%v for v in q)); s.show([x for x in a if x[1]!='io'],a[0][0])
    a=s.cmd('4811',5,0); q=io(a,'OL coarse'); s.note('OL coarse steps: '+' '.join('%d'%v for v in q)); s.show([x for x in a if x[1]!='io'],a[0][0]); s.cmd('4803',5); return s
def sc_cal(r,so):
    s=Sim(r,so)
    for i in range(12): s.cmd('1E%02X01000100'%i,.5)
    for c in ('1F03','1F05','1F06','1F08','1F09000A','1F090030'): s.cmd(c,1.0)
    return s
def sc_rot(r,so): s=Sim(r,so); [s.cmd(c) for c in ('14000001000200030004','14010111','14020222','14030333','14040444')]; return s
def sc_misc(r,so): s=Sim(r,so); [s.cmd(c) for c in ('77D0','77D1','5701','5700','5801','3E00','3E01','4100','4600','5F00','0100','1900')]; return s
ALL={k[3:]:v for k,v in list(globals().items()) if k.startswith('sc_')}
def one(a):
    n,rom,so=a; s=ALL[n](rom,so)
    if s.L.emu_bad(): s.ok(0,'unknown instruction at %04X'%(s.L.emu_bad()&0xffff))
    x=[q for q in s.out if '!!' in q]
    return '=== %s\n'%n+'\n'.join(s.out)+('\n%d UNEXPECTED ACCESSES'%len(x) if x else ''),s.fail
if __name__=='__main__':
    rom=open(sys.argv[1],'rb').read(); so=sys.argv[2]; a=sys.argv[3:]
    if a[:1]==['cmd']:
        s=Sim(rom,so)
        for c in a[1:]: s.cmd(c,1.0)
        print('\n'.join(s.out)); sys.exit()
    with ProcessPoolExecutor() as ex: r=list(ex.map(one,[(n,rom,so) for n in (a or ALL)]))
    print('\n\n'.join(x[0] for x in r)); print('\n%d scenarios, %d failed checks'%(len(r),sum(x[1] for x in r)))
