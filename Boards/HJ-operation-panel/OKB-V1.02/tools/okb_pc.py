#!/usr/bin/env python3
"""Run JEOL's OKB.EXE (5.26 or 4.04) together with the emulated panel, without Windows.
usage: okb_pc.py OKB.EXE ROM.bin okb_board.so [scenario ...]
The program code is the original. Windows, the serial port and SEM32.DLL are small stand-ins:
the port is the emulated panel, and every sem_ call or message to the main program is printed."""
import os,struct,sys
sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../../../Communication/pc-to-hardware/tools'))
import ctypes as C
import sem32emu
from sem32emu import *
sem32emu.NARGS.update(SetupComm=3,SetCommMask=2,GetCommState=2,SetCommState=2,SetCommTimeouts=2,SetTimer=4,KillTimer=2,LoadStringA=4,
 DefWindowProcA=4,Shell_NotifyIconA=2,PostQuitMessage=1,CreateThread=6,PostMessageA=4,SendMessageA=4)
class Ev(C.Structure): _fields_=[('t',C.c_double),('kind',C.c_int),('a',C.c_int),('b',C.c_int)]
E=C.CDLL(os.path.abspath(sys.argv[3])); E.emu_run.argtypes=[C.c_double]; E.emu_now.restype=C.c_double; E.emu_ev.restype=C.POINTER(Ev)
rom=open(sys.argv[2],'rb').read()[:0x4000]
KEY=dict(VIEW=(0,0),SCAN1=(0,1),SCAN2=(0,2),SCAN3=(0,3),SCAN4=(0,4),FREEZE=(0,5),INST_MAG=(1,0),COARSE=(1,1),STIG=(1,2),ACB=(1,3),AT_STIG=(1,4),AT_FC=(1,5),XY=(2,0),TZ=(2,1),R=(2,2),F_SFT=(2,3),PHOTO=(2,4))
KNOB=dict(CONT=(6,0),BRT=(7,1),MAG=(2,2),FOCUS=(1,3))
LED=[(0xB6,0,'XY'),(0xB6,1,'TZ'),(0xB6,2,'R'),(0xB6,3,'F_SFT')]+[(0xB2,i,n) for i,n in enumerate(('VIEW','SCAN1','SCAN2','SCAN3','SCAN4','FREEZE','PHOTO','STIG'))]+[(0xB3,i+2,n) for i,n in enumerate(('INST_MAG','COARSE','ACB','AT_STIG','AT_FC'))]
sched=[]                                                                    # (time, action): things that happen while the PC program waits
def adv(t):
    end=E.emu_now()+t
    while sched and sched[0][0]<=end:
        at,f=sched.pop(0); E.emu_run(max(at-E.emu_now(),0)); f()
    if end>E.emu_now(): E.emu_run(end-E.emu_now())
def later(*l): now=E.emu_now(); sched[:]=sorted([(now+t,f) for t,f in l],key=lambda x:x[0])
class Okb(Sem32):
    def __init__(s,exe,ini=None,port=True):
        s.ini={'semmgr.ini':{k:v for k,v in (ini or {}).items()}}; s.port=port
        s.tick,s.heap,s.size,s.tls,s.boxes,s.debug,s.inimiss=1000,HEAP,{},{},[],[],set()
        s.link=True; s.read=0; s.calls=[]; s.state={}; s.thread=None; s.until=None; s.inject=b''; s.dcb=0; s.sent=[]
        mu=s.mu=Uc(UC_ARCH_X86,UC_MODE_32); mu.mem_map(0,0x10000); mu.mem_write(0,b'\xff'*4)
        pe=s.pe=pefile.PE(exe); s.base=pe.OPTIONAL_HEADER.ImageBase; img=pe.get_memory_mapped_image()
        mu.mem_map(s.base,(len(img)+0x3000)&~0xfff); mu.mem_write(s.base,bytes(img))
        mu.mem_map(STACK,0x200000); mu.mem_map(HEAP,0x1000000); mu.mem_map(STUB,0x1000); mu.mem_map(STOP,0x1000); mu.mem_write(STUB,b'\xf4'*0x1000)
        s.names=[]
        for d in pe.DIRECTORY_ENTRY_IMPORT:
            for i in d.imports: mu.mem_write(i.address,struct.pack('<I',STUB+4*len(s.names))); s.names.append(i.name.decode())
        mu.hook_add(UC_HOOK_CODE,s.stub,None,STUB,STUB+0xfff)
        s.new=pe.FILE_HEADER.TimeDateStamp>0x3b000000                        # 5.26 is of 2002, 4.04 of 2000
        s.proc=0x403c10 if s.new else 0x403b60
    def stub(s,mu,addr,size,u):
        n=s.names[(addr-STUB)//4]
        if not n.startswith('sem_'): return Sem32.stub(s,mu,addr,size,u)
        sp=mu.reg_read(UC_X86_REG_ESP); a=struct.unpack('<4I',mu.mem_read(sp,16))
        if n.startswith('sem_Get') : v=s.state.get(n[7:],0)
        else:
            v=0; sh=[struct.unpack('<h',struct.pack('<H',x&0xffff))[0] for x in a[1:]]
            k=3 if n[-2:] in('XY','TZ') else 2 if 'StartStage' in n or 'Point' in n else 0 if 'Stop' in n or 'Reset' in n else 1
            if 'Handle' not in n: s.note('%s(%s)'%(n[4:],','.join(map(str,sh[:k]))))
        mu.reg_write(UC_X86_REG_EAX,v&0xffffffff); mu.reg_write(UC_X86_REG_ESP,sp+4); mu.reg_write(UC_X86_REG_EIP,a[0])
    def note(s,t): s.calls.append((E.emu_now(),t))
    # time and port
    def bytes_in(s):
        p=E.emu_ev(); n=E.emu_nev(); r=[p[i].a for i in range(s.read,n) if p[i].kind==1 and p[i].t+.00104<=E.emu_now()]
        k=s.read
        while k<n and (p[k].kind!=1 or p[k].t+.00104<=E.emu_now()): k+=1
        s.read=k; return bytes(r)
    def pump(s): 
        b=s.bytes_in(); s.buf=getattr(s,'buf',b'')+s.inject+(b if s.link else b''); s.inject=b''
    def w_Sleep(s,n): adv(n/1e3); s.tick+=n
    def w_GetTickCount(s): adv(1e-3); s.tick+=1; return s.tick
    def w_ReadFile(s,h,p,n,got,o):
        if s.until and E.emu_now()>=s.until: raise Stop('time')
        s.pump()
        if len(s.buf)<n: adv(1e-3); s.pump()
        b=s.buf[:n]; s.buf=s.buf[n:]; s.mu.mem_write(p,b); s.mu.mem_write(got,struct.pack('<I',len(b))); return 1
    def w_WriteFile(s,h,p,n,got,o):
        b=bytes(s.mu.mem_read(p,n)); s.sent+=b
        if s.link: [E.okb_rx(x) for x in b]
        s.mu.mem_write(got,struct.pack('<I',n)); return 1
    def w_CreateFileA(s,*a): s.note('open '+s.cstr(a[0])); s.read=E.emu_nev(); s.buf=b''; return 0x99 if s.port else 0xffffffff
    def w_GetCommState(s,h,p): s.mu.mem_write(p,struct.pack('<III',28,9600,0x1011)+bytes(16)); return 1    # Windows default: DTR and RTS on
    def w_SetCommState(s,h,p): s.dcb=s.u32(p+8); s.cfg=(s.u32(p+4),)+tuple(s.mu.mem_read(p+18,3)); return 1
    def w_SetupComm(s,*a): return 1
    w_SetCommMask=w_SetCommTimeouts=w_SetTimer=w_KillTimer=w_SetupComm
    def w_LoadStringA(s,h,i,p,n): s.mu.mem_write(p,b'\0'); return 0
    def w_CreateThread(s,a,b,f,*r): s.thread=f; return 0x55
    def w_SendMessageA(s,h,m,w,l):
        if m==0x4a: s.note('version text "%s"'%s.cstr(s.u32(l+8)))
        elif m==0x4d1: s.note('"started"' if w==100 else '"stopped"')
        else: s.note('message %X %X %X'%(m,w,l))
        return 0
    w_PostMessageA=w_SendMessageA
    # driving it
    def start(s): s.call(s.proc,1,1,0,0); return s
    def run(s,t):
        end=E.emu_now()+t
        if s.new:
            while E.emu_now()<end: s.call(0x401630); adv(.01)
        elif s.thread:
            s.until=end
            try: s.call(s.thread,0)
            except Stop: pass
            s.until=None
        else: adv(t)
    def event(s,code,v): s.call(s.proc,1,0x4d5,code,v)                       # state change reported by the main program
    def out(s): r=[t for _,t in s.calls]; s.calls=[]; return r
def panel(t=.3): E.emu_init(rom,len(rom)); E.emu_run(t)
def lit(): return [n for p,b,n in LED if not E.emu_peek(0xFF00|p)>>b&1]
def key(o,k,hold=.12): E.okb_key(*KEY[k],1); o.run(hold); E.okb_key(*KEY[k],0); o.run(.1)
AXES={('stage','stage'):'ON',**{('stage','axis_'+a):'ON' for a in 'xytzr'}}
def fresh(**k): panel(); o=Okb(sys.argv[1],**k); o.start(); return o
def start():
    o=fresh(); o.run(.05); print('  ',o.out()); print('   LEDs:',lit(),' flags %04X: DTR %s, RTS %s'%(o.dcb,'on' if o.dcb>>4&3 else 'off','on' if o.dcb>>12&3 else 'off'),o.debug)
    print('   FF sent:',o.sent.count(255))
def late():
    """panel switched on after the program started"""
    for d in (0,.3,.9,3.2,15,17):
        panel(.0); o=Okb(sys.argv[1]); o.link=d==0
        def on(): E.emu_init(rom,len(rom)); o.read=0; o.link=True
        t0=o.tick; w,g=o.w_Sleep,o.w_GetTickCount
        def step(f):
            r=f()
            if not o.link and o.tick-t0>=d*1000: on()
            return r
        o.w_Sleep=lambda n:([step(lambda:w(1)) for _ in range(n)],None)[1]; o.w_GetTickCount=lambda:step(g)
        o.start(); a=o.out(); o.run(.05); o.out(); key(o,'SCAN2'); print('   panel on after %4.1f s: %s, LEDs %s, SCAN2 gives %s'%(d,'found' if '"started"' in a else 'NOT found',lit(),[x for x in o.out() if 'Point' not in x]))
def keys():
    for k in KEY:
        o=fresh(ini=AXES); o.state['PrdStatus']=1; o.out(); a=lit(); key(o,k); b=lit(); r=o.out(); key(o,k); print('   %-9s %-36s LEDs %s; again: %s LEDs %s'%(k,r,b,o.out(),lit()))
def blocked():
    base=dict(PrdStatus=1)
    cases=[('stage off in semmgr.ini',{},base,None),('joystick held',AXES,base,'joy'),('auto focus running',AXES,base,(0x72,1)),('photo running',AXES,base,(0x55,1)),('external scan',AXES,dict(base,EsitfExt=1),None),('operation mode 1',AXES,dict(base,OperationMode=1),None),('no photo device',AXES,{},None),('frozen in SCAN1',AXES,dict(base,FreezeMode=1),None)]
    for nm,ini,st,ev in cases:
        dead=[]
        for k in KEY:
            o=fresh(ini=ini); o.state.update(st)
            if ev=='joy': E.okb_joy(180,128); o.run(.3)
            elif ev: o.event(*ev)
            o.run(.05); o.out(); key(o,k); r=[x for x in o.out()]
            if ev=='joy': r=[x for x in r if 'Point' not in x and 'Stage' not in x]
            l=k in('STIG','COARSE','XY','TZ','R') and k in lit()
            if not r and not l: dead.append(k)
        for k,(i,b) in KNOB.items():
            o=fresh(ini=ini); o.state.update(st)
            if ev=='joy': E.okb_joy(180,128); o.run(.3)
            elif ev: o.event(*ev)
            o.run(.05); o.out(); E.okb_edge(i,b,1); o.run(.25)
            if not [x for x in o.out() if 'Rel' in x]: dead.append(k+' knob')
        print('   %-24s ignored: %s'%(nm,', '.join(dead) or 'nothing'))
def knobs():
    for st in (0,1):
        o=fresh(); 
        if st: key(o,'STIG'); key(o,'COARSE')
        for k,(i,b) in KNOB.items():
            o.out(); E.okb_edge(i,b,1); o.run(.05); a=o.out(); E.okb_edge(i,b,0); o.run(.05); print('   %s%-5s B high %s, B low %s'%('STIG, COARSE on: ' if st else '',k,a,o.out()))
    o=fresh(); o.out(); [(E.okb_edge(1,3,1),E.emu_run(.002)) for _ in range(10)]; o.run(.05); print('   10 fast FOCUS steps:',o.out())
def joystick():
    for m in ('F_SFT','XY','TZ','R'):
        for a,b in ((70,128),(180,128),(128,70),(128,180),(70,70),(70,180),(180,70),(180,180),(0,128)):
            o=fresh(ini=AXES); 
            if m!='F_SFT': key(o,m)
            o.out(); E.okb_joy(a,b); o.run(.4); r=o.out(); E.okb_joy(128,128); o.run(.3); print('   %-5s AN0=%3d AN1=%3d: %s, released: %s'%(m,a,b,r,o.out()))
def nudge():
    for d in (30,50,80,100,120,150,200,300):
        r=set()
        for ph in range(20):
            o=fresh(); o.run(.05+ph*.0017); o.out(); t=E.emu_now(); later((.001,lambda:E.okb_joy(180,128)),(.001+d/1e3,lambda:E.okb_joy(128,128))); o.run(.7)
            l=[(x-t,y) for x,y in o.calls]; a=[x for x,y in l if '(7' in y]; b=[x for x,y in l if '(0' in y]; r.add(round((b[0]-a[0])*1e3) if a and b else 0)
        print('   joystick over for %3d ms: image moves for %s ms'%(d,'%d to %d'%(min(r),max(r))))
def lostkeys():
    """keys and knobs used together with the joystick: what the PC never sees"""
    got=tot=0
    for ph in range(10):
        o=fresh(); o.run(.05+ph*.0013); o.out(); later((.02,lambda:E.okb_joy(180,128)),*[(.01*i+.0031,lambda:E.okb_edge(2,2,1)) for i in range(60)]); o.run(.8)
        got+=sum(int(x.split('(')[1][:-1]) for x in o.out() if x.startswith('SetMagRel')); tot+=60
    print('   MAG steps 10 ms apart while the joystick is moved once: %d of %d arrive'%(got,tot))
    for k in ('VIEW','STIG'):
        n=0
        for ph in range(40):
            o=fresh(); o.run(.05+ph*.0013); o.out(); later((.05,lambda:E.okb_joy(180,128)),(.03+ph*.002,lambda:E.okb_key(*KEY[k],1)),(.25,lambda:E.okb_key(*KEY[k],0))); o.run(.5); n+=k in lit()
        print('   %s pressed 20 ms before to 58 ms after moving the joystick: %d of 40 arrive'%(k,n))
def edge():
    """joystick resting between centre and left (2.0 V) with 20 mV of noise: how many keys and knob steps get through?"""
    import random; random.seed(3)
    for c in (128,102):
        o=fresh(); o.run(.3); o.out(); n=0; later(*[(.0025*i,lambda:E.okb_joy(round(c+random.uniform(-1,1)),128)) for i in range(4800)],*[(.3+.4*i,lambda:E.okb_key(0,2,1)) for i in range(25)],*[(.45+.4*i,lambda:E.okb_key(0,2,0)) for i in range(25)],*[(.31+.05*i,lambda:E.okb_edge(2,2,1)) for i in range(200)])
        o.run(11); r=o.out(); print('   resting at %.1f V: SCAN2 %d of 25, magnification steps %d of 200'%(c*5/256,sum(x=='message 4CB 15 1' for x in r),sum(int(x.split('(')[1][:-1]) for x in r if x.startswith('SetMagRel'))))
def unplug():
    o=fresh(ini=AXES); key(o,'XY'); o.out(); E.okb_joy(0,128); o.run(.4); print('   joystick over:',o.out()); o.link=False; E.okb_joy(128,128); o.run(3); print('   cable out, joystick released, 3 s later:',o.out() or 'no stop')
    o.link=True; o.run(1); print('   cable back:',o.out() or 'still no stop'); E.okb_joy(180,128); o.run(.3); E.okb_joy(128,128); o.run(.3); print('   joystick touched again:',o.out())
    o=fresh(ini=AXES); key(o,'XY'); E.okb_joy(0,128); o.run(.4); o.out(); E.emu_init(rom,len(rom)); o.read=0; o.run(.3); print('   panel reset during movement:',o.out(),'LEDs',lit())
def replayed():
    """the send fault right after start: the panel sends its version digits again"""
    o=fresh(); o.out()
    E.okb_inject(0x96e,0,1,0); E.okb_edge(1,3,1); o.run(.5); print('   one FOCUS step, fault forced:',o.out()); o.run(1); key(o,'ACB'); print('   ACB pressed afterwards:',o.out() or 'ignored'); E.okb_joy(180,128); o.run(.3); E.okb_joy(128,128); o.run(.3); o.out(); key(o,'ACB'); print('   after moving the joystick once:',o.out())
def stray():
    for v in range(256):
        o=fresh(ini=AXES); o.state['PrdStatus']=1; o.out(); o.inject=bytes([v]); o.run(.15); r=o.out(); l=lit()
        if v<0x11 or 0x20<=v<0x28 or 0x30<=v<=0x40: continue
        if r or l!=['F_SFT','SCAN1']: print('   %02X does something: %s %s'%(v,r,l))
    print('   all other bytes are ignored')
ALL=[start,late,keys,blocked,knobs,joystick,nudge,lostkeys,edge,unplug,replayed,stray]
if __name__=='__main__':
    for f in ALL:
        if sys.argv[4:] and f.__name__ not in sys.argv[4:]: continue
        print(f.__name__); f(); sys.stdout.flush()
