#!/usr/bin/env python3
"""Run the OKB V1.02 firmware in the emulator and check the documented behaviour.
usage: okb_sim.py ROM.bin okb_board.so [scenario ...]      exit code 1 if a check fails
Scenarios are independent, so they can run side by side."""
import ctypes as C,os,random,re,sys
class Ev(C.Structure): _fields_=[('t',C.c_double),('kind',C.c_int),('a',C.c_int),('b',C.c_int)]
rom=open(sys.argv[1],'rb').read()[:0x4000]
E=C.CDLL(os.path.abspath(sys.argv[2])); E.emu_run.argtypes=[C.c_double]; E.emu_run.restype=E.emu_now.restype=E.okb_imax.restype=E.okb_latency.restype=C.c_double; E.emu_ev.restype=C.POINTER(Ev)
KEYS={'VIEW':(0,0,4),'SCAN1':(0,1,5),'SCAN2':(0,2,6),'SCAN3':(0,3,7),'SCAN4':(0,4,8),'FREEZE':(0,5,9),
 'INST_MAG':(1,0,12),'COARSE':(1,1,13),'STIG':(1,2,11),'ACB':(1,3,14),'AT_STIG':(1,4,15),'AT_FC':(1,5,16),
 'XY':(2,0,0),'TZ':(2,1,1),'R':(2,2,2),'F_SFT':(2,3,3),'PHOTO':(2,4,10)}
KNOBS={'STG-X':(6,0,0x20),'STG-Y':(7,1,0x22),'MAG':(2,2,0x24),'FOCUS':(1,3,0x26)}
LEDS=[(0xB6,0,'XY'),(0xB6,1,'TZ'),(0xB6,2,'R'),(0xB6,3,'F_SFT')]+[(0xB2,i,n) for i,n in enumerate(('VIEW','SCAN1','SCAN2','SCAN3','SCAN4','FREEZE','PHOTO','STIG'))]+[(0xB3,i+2,n) for i,n in enumerate(('INST_MAG','COARSE','ACB','AT_STIG','AT_FC'))]
fails=[]
def boot(t=0.3): E.emu_init(rom,len(rom)); E.emu_run(C.c_double(t))
def run(t): E.emu_run(C.c_double(t))
def ev(k,since=0): 
    p=E.emu_ev(); return [(p[i].t,p[i].a,p[i].b) for i in range(since,E.emu_nev()) if p[i].kind==k]
def tx(since=0): return [a for t,a,b in ev(1,since)]
def hx(l): return ' '.join('%02X'%x for x in l) or '(nothing)'
def lit(): return [n for p,b,n in LEDS if not E.emu_peek(0xFF00|p)>>b&1]
def ck(name,ok,text): print('  %-4s %s: %s'%('ok' if ok else 'FAIL',name,text)); ok or fails.append(name)
def power():
    boot(); l=ev(1); print('  sent:',', '.join('%.1f ms %02X'%(t*1e3,a) for t,a,b in l))
    ck('start-up bytes',[a for t,a,b in l]==[0x3C,0x34,0x40],hx([a for t,a,b in l]))
    p2=E.emu_peek(0xFFB3); ck('LEDs',lit()==[] and p2&3==2,'all keys off, green pair on' )
    p3=E.emu_peek(0xFFB6); ck('port 3',p3&0xF0==0x90 and E.emu_peek(0xFFB4)==255,'P3.7 and P3.4 high, P3.6 and P3.5 driven low (%02X)'%p3)
def version():
    boot(); n=E.emu_nev(); E.okb_rx(255); run(.05); r=tx(n); ck('reply to FF',E.okb_maxq()<=8 and bytes(r)==b'\xff102971202',hx(r)+'  longest queue %d of 9'%E.okb_maxq())
def keys():
    for k,(c,r,code) in KEYS.items():
        boot(); n=E.emu_nev(); t=E.emu_now(); E.okb_key(c,r,1); run(.5); p=ev(1,n); E.okb_key(c,r,0); run(.2)
        ck(k,tx(n)==[code],'%s after %.0f ms'%(hx(tx(n)),(p[0][0]-t)*1e3 if p else -1))
def twokeys():
    boot(); n=E.emu_nev(); E.okb_key(0,1,1); E.okb_key(0,2,1); run(.4); ck('same column',tx(n)==[],hx(tx(n)))
    E.okb_key(0,2,0); run(.2); print('       then one released:',hx(tx(n)))
    boot(); n=E.emu_nev(); E.okb_key(0,1,1); E.okb_key(2,0,1); run(.4); ck('two columns: last scanned wins',tx(n)==[0],hx(tx(n)))
    boot(); n=E.emu_nev(); E.okb_key(1,0,1); run(.3); E.okb_key(0,0,1); run(.3); E.okb_key(1,0,0); run(.3); print('       INST_MAG stuck, then VIEW, then INST_MAG released:',hx(tx(n)))
def short():
    for d in (.02,.05,.06,.07,.08,.09,.1):
        c=0
        for i in range(20):
            boot(.3+i*.00133); n=E.emu_nev(); E.okb_key(0,0,1); run(d); E.okb_key(0,0,0); run(.2); c+=tx(n)==[4]
        print('       pressed %3.0f ms: seen %d of 20'%(d*1e3,c))
def knobs():
    for k,(i,b,code) in KNOBS.items():
        boot(); n=E.emu_nev(); E.okb_edge(i,b,1); run(.01); E.okb_edge(i,b,0); run(.01); ck(k,tx(n)==[code,code+1],'B high, then B low: '+hx(tx(n)))
def fast():
    random.seed(1)
    for hz in (200,500,900,1000,1500,3000):
        boot(); n=E.emu_nev(); N=hz//2
        for _ in range(N): E.okb_edge(1,3,1); run(random.uniform(.8,1.2)/hz)
        run(.05); print('       FOCUS %4d steps/s: %d of %d reached the PC'%(hz,len(tx(n)),N))
def joystick():
    for a,b,want in ((0,128,0x38),(70,128,0x30),(180,128,0x31),(255,128,0x39),(128,0,0x3A),(128,70,0x32),(128,180,0x33),(128,255,0x3B),
      (70,70,0x34),(70,180,0x35),(180,70,0x36),(180,180,0x37),(0,0,0x3C),(0,255,0x3D),(255,0,0x3E),(255,255,0x3F),(0,70,0x38),(70,0,0x3A),(255,180,0x39),(180,255,0x3B)):
        boot(); n=E.emu_nev(); E.okb_joy(a,b); run(.2); r=tx(n); m=E.emu_nev(); E.okb_joy(128,128); run(.2)
        ck('AN0=%3d AN1=%3d'%(a,b),r[-1:]==[want] and tx(m)[-1:]==[0x40],hx(r)+'  back to centre: '+hx(tx(m)))
    edge=lambda f:[v for v in range(1,256) if f(v)!=f(v-1)]
    memo={}
    def code(v):
        if v not in memo: boot(.05); E.okb_joy(v,128); run(.15); memo[v]=tx()[-1]
        return memo[v]
    print('       AN0 changes code at (of 255):',[(v,'%02X'%code(v)) for v in edge(code)])
def leds():
    boot()
    order=['XY','TZ','R','F_SFT','VIEW','SCAN1','SCAN2','SCAN3','SCAN4','FREEZE','PHOTO','STIG','INST_MAG','COARSE','ACB','AT_STIG','AT_FC']
    for i,n in enumerate(order):
        E.okb_rx(2*i+1); run(.01); on=lit(); g=E.emu_peek(0xFFB3)&3; E.okb_rx(2*i); run(.01)
        ck(n,on==[n] and lit()==[] and g==(1 if n=='STIG' else 2),'%02X on, %02X off'%(2*i+1,2*i))
    n=E.emu_nev()
    for v in list(range(0x22,0xff)): E.okb_rx(v)
    run(.4); ck('22 to FE',ev(1,n)==[] and ev(2,n)==[],'ignored')
def burst():
    boot(); n=E.emu_nev(); m=0
    for i in range(300): E.okb_rx(1); E.okb_rx(0)
    run(.8); ck('600 bytes without a pause',len(ev(2,n))==600 and not ev(3,n),'%d LED changes, %d overruns'%(len(ev(2,n)),len(ev(3,n))))
def txrace():
    for c in (0,16,32,48,64,80,96,128,1024):
        E.okb_tx(c,0); boot(); n=E.emu_nev(); E.okb_key(*KEYS['VIEW'][:2],1); run(.3)
        print('       transmitter takes over the byte after %4d clocks (%.1f us): VIEW sends %s'%(c,c/9.8304,hx(tx(n))))
    E.okb_tx(1024,0)
def replay():
    """single knob steps at random moments; more bytes than steps means the transmit queue was replayed"""
    for c in (128,256,512,1024):
        random.seed(2); boot(); E.okb_tx(c,0); n=E.emu_nev(); N=8000; sent=0; events=0; last=n
        for i in range(N//100):
            for _ in range(100): E.okb_edge(1,3,1); run(random.uniform(.003,.015))
            r=tx(last); last=E.emu_nev(); sent+=len(r)
            if len(r)>100: events+=(len(r)-100)//9 or 1
        print('       takeover after %4d clocks (%3.0f us): %d steps, %d bytes, about %d replays'%(c,c/9.8304,N,sent,events))
    E.okb_tx(1024,0)
    for i in range(3000):
        if i%300==0: boot()
        for k in ('STG-X','STG-Y','MAG','STG-Y','STG-X','MAG','STG-X','STG-Y','MAG'): E.okb_edge(*KNOBS[k][:2],1); run(random.uniform(.003,.005))
        run(.01); n=E.emu_nev(); E.okb_edge(1,3,1); run(.03); r=tx(n)
        if len(r)>1: print('       example, one FOCUS step (26) after steps of the other knobs:',hx(r)); break
def stuck():
    for a,b in (('SCAN1','XY'),('SCAN1','VIEW'),('INST_MAG','VIEW'),('INST_MAG','XY'),('XY','SCAN1'),('XY','STIG')):
        boot(); E.okb_key(*KEYS[a][:2],1); run(.3); n=E.emu_nev(); E.okb_key(*KEYS[b][:2],1); run(.3); r=tx(n); m=E.emu_nev(); E.okb_key(*KEYS[b][:2],0); run(.3)
        print('       %s stuck, %s pressed: %s, released: %s'%(a,b,hx(r),hx(tx(m))))
def overflow():
    for burst in (1,2,3,4,6):
        lost=[]; worst=99
        for k in range(10):
            boot()
            for _ in range(k): E.okb_edge(1,3,1); run(.003)
            n=E.emu_nev(); E.okb_rx(255); run(.0012)
            for _ in range(burst): E.okb_edge(6,0,1); run(.00005)
            run(.05); r=len(tx(n)); worst=min(worst,r)
            if r!=10+burst: lost.append(k)
        print('       %d knob steps during the version reply: bytes lost in %d of 10 queue positions, fewest sent %d of %d'%(burst,len(lost),worst,10+burst))
LIST=os.path.join(os.path.dirname(os.path.abspath(__file__)),'../listings/OKB-HJ-U6-V1.02.asm')
def insns(a,b): return [x for x in (int(l[1:5],16) for l in open(LIST) if re.match(r'[ *][0-9a-f]{4}: ',l)) if a<=x<=b]
def prep(k):
    """fill the send queue with known old codes; k moves the queue position"""
    boot()
    for q in ('STG-X','STG-Y','MAG')*3+('STG-X',)+('MAG',)*k: E.okb_edge(*KNOBS[q][:2],1); run(.004)
def cause():
    """one FOCUS step; another interrupt is forced while the send interrupt 093A runs"""
    for what,nm in ((1,'joystick task'),(2,'key scan'),(0,'second FOCUS step')):
        last=None; first=0
        for pc in insns(0x93a,0x98e)+[0xffff]:
            kinds={}; ex=''
            for k in range(10 if pc<0xffff else 0):
                prep(k); n=E.emu_nev(); E.okb_inject(pc,0,what,1); E.okb_edge(1,3,1); run(.03); r=tx(n); w=1+(what==0)
                if not E.okb_injected(): t='not reached'
                elif r==[0x26]*w: t='correct'
                elif len(r)>w+1: t='queue sent again'; ex=ex or hx(r)
                elif len(r)<w: t='byte lost'
                else: t='doubled' if set(r)=={0x26} else 'wrong byte '+hx(r)
                kinds[t]=kinds.get(t,0)+1
            s=', '.join('%s %d of 10'%x for x in sorted(kinds.items()) if x[0]!='not reached')+('  e.g. '+ex if ex else '')
            if s!=last:
                if last: print('       %s at %04X-%04X: %s'%(nm,first,prev,last))
                last,first=s,pc
            prev=pc
def timing():
    """how often the faults hit for different take-over times of the serial chip"""
    random.seed(7)
    for nm,d,g in (('64 clocks',64,0),('128 clocks',128,0),('half a bit',512,0),('one bit',1024,0),('next edge of the bit clock',0,1024),('next edge of the 16x clock',0,64)):
        E.okb_tx(d,g); bad=dup=rep=0; N=1200
        for i in range(300):
            if i%100==0: boot()
            n=E.emu_nev(); E.okb_key(0,0,1); run(random.uniform(.09,.12)); E.okb_key(0,0,0); run(random.uniform(.06,.09)); bad+=tx(n)!=[4]
        for i in range(N):
            if i%300==0: boot()
            n=E.emu_nev(); E.okb_edge(1,3,1); run(random.uniform(.013,.03)); r=len(tx(n)); dup+=r==2; rep+=r>2
        print('       take-over after %-27s 300 keys: %d wrong. %d knob steps: %d doubled, %d replays'%(nm,bad,N,dup,rep))
    E.okb_tx(1024,0)
def rollover():
    """VIEW held, then XY pressed as well"""
    random.seed(5); c={}; N=900
    for i in range(N):
        if i%30==0: boot()
        E.okb_key(0,0,1); run(random.uniform(.12,.15)); n=E.emu_nev(); E.okb_key(2,0,1); run(random.uniform(.12,.14)); r=hx(tx(n)); c[r]=c.get(r,0)+1; E.okb_key(0,0,0); E.okb_key(2,0,0); run(.1)
    print('       %d times: %s'%(N,', '.join('sent %s: %d'%x for x in c.items())))
    bad=[]
    for pc in insns(0xa2c,0xa44)+insns(0x896,0x8c2)+insns(0xcf8,0xdde)+insns(0x11cc,0x11f6):
        boot(); E.okb_key(0,0,1); run(.2); n=E.emu_nev(); E.okb_key(2,0,1)
        while E.emu_peek(0xFE02)<<8|E.emu_peek(0xFE03)!=0x23e: run(.0005)
        E.okb_inject(pc,0,2,0); run(.2)
        if E.okb_injected() and tx(n)!=[0]: bad.append('%04X'%pc)
    ck('wrong key only if the scan ends at',bad==['0CFC','0D00','0D02','0D04','0D06'],' '.join(bad))
def putrace():
    """a FOCUS step lands while the main program queues the code of VIEW (04)"""
    last=None
    for pc in insns(0x990,0x9ec):
        res={}
        for k in range(10):
            prep(k); E.okb_rx(0x55); run(.01); n=E.emu_nev(); E.okb_key(0,0,1); E.okb_inject(pc,0,0,1); run(.12); r=tx(n)
            if not E.okb_injected(): continue
            t='correct' if sorted(r)==[4,0x26] else 'step lost' if r==[4] else 'key lost' if r==[0x26] else 'key replaced by an old code'
            if E.emu_peek(0xFDBA)!=0x55: t+=', receive buffer overwritten'
            res[t]=res.get(t,0)+1
        if res and list(res)!=['correct']: print('       at %04X: %s'%(pc,', '.join('%s %d of %d'%(a,b,sum(res.values())) for a,b in res.items())))
def limits():
    random.seed(9); boot(); E.okb_key(1,2,1)
    for i in range(4000):
        E.okb_edge(1,3,1); run(random.uniform(.002,.006))
        if i%50==0: E.okb_joy(random.choice((0,70,128,200,255)),random.choice((0,70,128,200,255)))
        if i%7==0: E.okb_rx(random.choice((1,0,255)))
    print('       interrupts off for at most %.0f us (routine at %04X), knob direction read at most %.0f us after the step'%(E.okb_imax()*1e6,E.okb_imaxpc(),E.okb_latency()*1e6))
    ck('stack',E.okb_lowsp()>0xFE19,'lowest %04X, variables end at FE18'%E.okb_lowsp())
    for hz in (500,1000,2000,10000,30000,50000):
        boot(); n=E.emu_nev(); E.okb_rx(1); E.okb_key(0,0,1); t=E.emu_now(); i=0
        while E.emu_now()-t<.4: k=list(KNOBS.values())[i%4]; i+=1; E.okb_edge(k[0],k[1],1); run(random.uniform(.8,1.2)/hz)
        print('       all knobs chattering, %5d edges/s: XY LED command %s, VIEW %s, lowest stack %04X'%(hz,'done' if 'XY' in lit() else 'NOT done','sent' if 4 in tx(n) else 'NOT sent',E.okb_lowsp()))
def errors():
    boot(); E.okb_rx(0x101); run(.01); a=lit(); E.okb_rx(1); run(.01); ck('framing error',a==[] and lit()==['XY'],'damaged 01 ignored, next 01 works')
    for i in range(500): E.okb_rx(0x100)
    n=E.emu_nev(); E.okb_key(0,0,1); run(.4); E.okb_rx(3); run(.3); ck('receive line stuck low for 0.5 s',tx(n)==[4] and lit()==['XY','TZ'],'keys go on, LEDs work again afterwards')
    for k in (1,2,3):
        boot(); n=E.emu_nev(); [E.okb_rx(255) for _ in range(k)]; run(.1); print('       FF sent %d times without a pause: %s'%(k,hx(tx(n))))
    boot(); n=E.emu_nev(); E.okb_rx(255); run(.012); E.okb_rx(255); run(.05); ck('second FF after 12 ms',len(tx(n))==20,'%d bytes'%len(tx(n)))
    E.emu_init(rom,len(rom)); E.okb_joy(255,128); run(.3); print('       switched on with the joystick held:',hx(tx()))
    E.emu_init(rom,len(rom)); E.okb_key(0,0,1); run(.3); print('       switched on with VIEW held:',hx(tx()))
    E.emu_init(rom,len(rom)); t=None
    while E.emu_now()<.01 and t is None:
        run(.00001); t=E.emu_now() if E.emu_peek(0xFFB2)==255 and E.emu_peek(0xFFB6)&15==15 else None
    print('       all LEDs lit from reset until %.2f ms'%(t*1e3))
def bounce():
    """the contact of a held key opens for a moment"""
    for ms in (1,5,13,27,40):
        n=0
        for i in range(40):
            boot(); m=E.emu_nev(); E.okb_key(0,0,1); run(.2+i*.0013); E.okb_key(0,0,0); run(ms/1e3); E.okb_key(0,0,1); run(.12); n+=tx(m)==[4,4]
        print('       contact opens for %2d ms: VIEW sent twice in %d of 40'%(ms,n))
def stoploss():
    """version request while the joystick is being released: does the stop code 40 arrive?"""
    for knob in (0,1,2):
        lost=n=0
        for k in range(10):
            for ph in range(12):
                prep(k); E.okb_joy(180,128); run(.1); m=E.emu_nev(); E.okb_joy(128,128); run(.015+ph*.0025); E.okb_rx(255)
                for _ in range(knob): E.okb_edge(1,3,1); run(.001)
                run(.15); n+=1; lost+=0x40 not in tx(m)
        print('       FF sent around the release, %d knob steps at the same time: stop code lost in %d of %d'%(knob,lost,n))
def edge():
    """joystick resting exactly between two zones, with a little noise"""
    random.seed(3)
    for lsb in (1,2,4):
        for c in (102,103,105,108):
            boot(); m=E.emu_nev()
            for i in range(2000): E.okb_joy(round(c+random.uniform(-lsb,lsb)),128); run(.0025)
            print('       AN0 resting at %.2f V, noise +-%2.0f mV: %4.1f bytes per second'%(c*5/256,lsb*5000/256,len(tx(m))/5))
def soak():
    """ten minutes of random use: every key and knob byte is compared with what a perfect panel would send"""
    random.seed(1); boot(); m=E.emu_nev(); want=[0]*0x30; tk,tn,tj=E.emu_now()+.1,E.emu_now()+.13,E.emu_now()+.5; held=None; joy=False; code=[[4,5,6,7,8,9],[12,13,11,14,15,16],[0,1,2,3,10]]
    while E.emu_now()<600:
        t=min(tk,tn,tj); run(max(t-E.emu_now(),0))
        if t==tk:
            if held: E.okb_key(*held,0); held=None; tk=t+random.uniform(.12,.5)
            else: held=random.choice([(c,r) for c in range(3) for r in range(len(code[c]))]); E.okb_key(*held,1); want[code[held[0]][held[1]]]+=1; tk=t+random.uniform(.09,.3)
        elif t==tn: i,b,c=random.choice(((6,0,0x20),(7,1,0x22),(2,2,0x24),(1,3,0x26))); d=random.randint(0,1); E.okb_edge(i,b,1-d); want[c+d]+=1; tn=t+random.uniform(.004,.08)
        else: joy=not joy; E.okb_joy(random.choice((0,70,180,255)) if joy else 128,128); tj=t+random.uniform(.2,1)
    run(.2); r=tx(m); got=[r.count(i) for i in range(0x30)]
    print('       %d keys and knob steps: %d bytes too many, %d missing'%(sum(want),sum(max(g-w,0) for g,w in zip(got,want)),sum(max(w-g,0) for g,w in zip(got,want))))
def queuebreak():
    """an interrupt queues a byte while the main program queues a key code or the version answer: does the queue still work afterwards?"""
    for nm,start,want,rep in (('key code',lambda:E.okb_key(0,0,1),[4],1),('version answer',lambda:E.okb_rx(255),[0xff]+list(b'102971202'),10)):
        hit=wrong=dead=0
        for pc in insns(0x990,0x9ec):
            for k in range(10):
                for sk in range(0,rep,3):
                    prep(k); n=E.emu_nev(); E.okb_inject(pc,sk,0,1); start(); run(.12); E.okb_key(0,0,0); run(.1)
                    if not E.okb_injected(): continue
                    hit+=1; wrong+=sorted(tx(n))!=sorted(want+[0x26]); n=E.emu_nev(); E.okb_key(0,1,1); run(.12); E.okb_key(0,1,0); run(.1); E.okb_rx(255); run(.03)
                    dead+=tx(n)!=[5]+[0xff]+list(b'102971202')
        print('       knob step during %s: %d cases, %d with wrong bytes'%(nm,hit,wrong)); ck('queue works again afterwards',dead==0,'%d of %d cases stay broken'%(dead,hit))
def outrace():
    """every interrupt at every instruction of an LED command: is the right LED switched, and nothing else?"""
    P=lambda:tuple(E.emu_peek(a) for a in (0xFFB2,0xFFB3,0xFFB6)); n=bad=0
    for c in range(0x22):
        boot(); E.okb_rx(c^1); run(.01); E.okb_rx(c); run(.01); good=P()
        for pc in insns(0xa2c,0xa44)+insns(0xf12,0x1034):
            for what in (0,1,2,3):
                E.okb_rx(c^1); run(.003); E.okb_inject(pc,0,what,0x22 if what==3 else 1); E.okb_rx(c); run(.004)
                if E.okb_injected(): n+=1; bad+=P()!=good
    ck('LED outputs with an interrupt inside the command',bad==0 and n>1000,'%d wrong of %d cases'%(bad,n))
def coverage():
    for f in (version,keys,knobs,joystick,leds,errors,overflow):
        with open(os.devnull,'w') as z:
            o,sys.stdout=sys.stdout,z
            try: f()
            finally: sys.stdout=o
    un=[a for a in insns(0,0x1201) if not E.okb_covered(a)]; al=insns(0,0x1201); g=[]
    for a in un:
        i=al.index(a)
        if g and al.index(g[-1][1])==i-1: g[-1][1]=a
        else: g.append([a,a])
    print('       %d of %d instructions executed. Never: %s'%(len(al)-len(un),len(al),' '.join('%04X-%04X'%tuple(x) if x[0]!=x[1] else '%04X'%x[0] for x in g)))
ALL=[power,version,keys,twokeys,short,knobs,fast,joystick,leds,burst,stuck,txrace,replay,overflow,cause,timing,rollover,putrace,limits,errors,bounce,stoploss,edge,soak,queuebreak,outrace,coverage]
want=sys.argv[3:]
for f in ALL:
    if want and f.__name__ not in want: continue
    print(f.__name__); f()
    if E.emu_bad(): fails.append('bad opcode in '+f.__name__)
boot(.3); print('lowest RAM address written: %04X'%E.okb_lowest())
print('FAILED: '+', '.join(fails) if fails else 'all checks passed'); sys.exit(bool(fails))
