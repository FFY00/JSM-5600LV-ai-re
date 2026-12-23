#!/usr/bin/env python3
"""The LV board on the simulated bus with Filipe's other boards (FIS V3.14, AUTO V2.05, EOS V1.34, HT V1.21, EVAC V2.01).
usage: lv_bus.py [scenario ...]     with both versions. The start-up (11 s of microscope time) runs once per version, then every
scenario continues from there in its own process."""
import importlib.util as iu, os, shutil, signal, sys, tempfile
from collections import Counter
H=os.path.dirname(os.path.abspath(__file__)); BUS=os.path.join(H,'../../../Communication/inter-board-bus/tools'); sys.path[:0]=[BUS,os.path.join(H,'../../../Tools')]; sys.dont_write_bytecode=True
FFY=('FIS314','AUTO205','EOS134','HT121','EVAC201')
class B:
    def __init__(s,lv,boards=FFY,secs=11):
        import cobus, scenarios as sc
        q=iu.spec_from_file_location('lvs',os.path.join(H,'..','LV-V1.0'+lv[-1],'tools','lv_sim.py')); m=iu.module_from_spec(q); q.loader.exec_module(m)
        s.sc=sc; s.w=cobus.Wire(*boards,lv); s.n=s.w['LV']; s.new=lv=='LV107'; s.P=m.Lv.in_dll(s.n.L,'P'); s.P.evac=1; s.P.vv2=1; s.w.run(secs)
    now=property(lambda s:s.w.now)
    def m(s,a): return s.n.peek(a if s.new else a-2)
    def pc(s,h,gap=.12): s.sc.pc(s.w,*bytes.fromhex(h)); s.w.run(gap)
    def said(s,t0,who='LV'):
        "messages one board put on the wire since t0"
        return [l.split('sends')[1].split()[0]+l.split('sends')[1].split()[1] if len(l.split('sends')[1].split()[0])<=2 else ''.join(l.split('sends')[1].split()[:2]) for l in s.sc.decoded(s.w,t0).split('\n') if 'sends' in l and l.split()[1].startswith(who)]
    def f9(s,t0): return sum(1 for t,b,w in s.w.tap.out if t>=t0 and b==0xF9)
    def lv(s): s.pc('4404'); s.pc('6304'); s.w.run(.5)
    def auto(s,pa): s.pc('71000001'); s.pc('7105%04X'%pa); s.pc('71010001')
    def waiting(s): m=s.w['FIS'].m; return (m.r(0x5004)-m.r(0x5003))%128          # bytes in the send queue of FIS
    def alive(s):
        s.lv(); s.pc('71000000'); s.pc('71060028',.4); a=s.m(0xF83C); s.pc('71060032',.4); return 'obeys' if (a,s.m(0xF83C))==(40,50) else 'DOES NOT OBEY (%d, %d)'%(a,s.m(0xF83C))
def P(*a): print('  ',*a,flush=True)
def table_burst(b):
    "The PC writes all 50 table entries at once, as at its start"
    for i in range(50):
        e=b.now+3
        while b.waiting()>100 and b.now<e: b.w.run(.02)
        b.pc('7140%02X%02X%02X'%(i,i+1,100+i),.002)
    t=b.now; b.w.run(4); g=[b.m(0xF855+i) for i in range(50)]; q=[b.m(0xF887+i) for i in range(50)]
    P('entries stored:',sum(x==i+1 for i,x in enumerate(g)),'and',sum(x==100+i for i,x in enumerate(q)),'of 50, refused (F9):',b.f9(0),'then the board',b.alive())
def table_read(b):
    "The PC asks for the whole table, as at its normal end"
    t=b.now; b.pc('7141FF',0); b.w.run(4); s=b.said(t); e=[x for x in b.w.tap.out if x[2]==(b.n.name,) and x[0]>t]; P(len(s),'messages, first',s[:2],'last',s[-2:]); P('the board',b.alive())
def table_read_busy(b):
    "The same while the PC sends 60 more messages without a pause"
    t=b.now; b.pc('7141FF',0); n=0
    while n<60:
        if b.waiting()<90: b.pc('7105%04X'%n,0); n+=1
        b.w.run(.01)
        if b.now-t>12: break
    b.w.run(4); P('PC messages accepted: %d, entries sent: %d, F9 on the wire: %d'%(n,sum(x.startswith('71C1') for x in b.said(t)),b.f9(t))); t=b.now; P('the board',b.alive(),'- F9 in this test:',b.f9(t))
def hung(b):
    "The LV program hangs, its bus driver goes on"
    a=0x1A6C if b.new else 0x1A68; ad=0x1A82 if b.new else 0x1A88; b.n.poke(ad,0x40); b.n.poke(ad+1,0xFE); t=b.now; b.w.run(.2); n=0
    while n<60 and not b.f9(t): b.pc('6F99',.05); n+=1
    q=b.now; P('main program stopped at %04X, first F9 after %d messages'%(ad,n)); t=b.now; b.pc('6F22',.6); s=b.said(t,'EOS'); P('PC asks EOS for its version: EOS sends',s,', F9 seen:',b.f9(t)); P(b.sc.decoded(b.w,t)[:900].replace('\n','\n   ')); b.n.reset(); b.w.run(5); t=b.now; b.pc('6F22',.6); P('after a reset of LV: EOS sends',b.said(t,'EOS'),'the board',b.alive() if b.lv() is None else '')
def reset_regulating(b):
    "The LV board restarts while it regulates to 100 Pa"
    b.lv(); b.auto(100); b.w.run(4); t=b.now; P('needle %d'%b.m(0xF83C)); b.n.reset(); b.P.evac=1; b.P.vv2=1; b.w.run(5); P('5 s after the reset: needle %d, LV mode %d, control %d, sent %s'%(b.m(0xF83C),b.m(0xF847),b.m(0xF84B),b.said(t))); P('messages of other boards caused by it:',dict(Counter(b.said(t,'FIS')+b.said(t,'EVAC'))))
def power_regulating(b):
    "The LV board has no power for 3 s while it regulates"
    b.lv(); b.auto(100); b.w.run(4); b.n.on=False; b.w.run(3); b.n.on=True; b.n.reset(); b.P.evac=1; b.P.vv2=1; t=b.now; b.w.run(6); P('6 s later: needle %d, LV mode %d, sent %s'%(b.m(0xF83C),b.m(0xF847),b.said(t)))
def cable_regulating(b):
    "The bus cable of LV is out for 3 s while it regulates"
    b.lv(); b.auto(100); b.w.run(4); b.w.cut={b.n.name}; b.w.run(3); b.w.cut=set(); t=b.now; b.w.run(6); P('6 s later: needle %d, LV mode %d, control %d, sent %s'%(b.m(0xF83C),b.m(0xF847),b.m(0xF84B),b.said(t)[:8]))
def fis_reset(b):
    "FIS restarts while LV regulates"
    b.lv(); b.auto(100); b.w.run(4); b.w['FIS'].reset(); t=b.now; b.w.run(11); P('11 s later: needle %d, LV mode %d, control %d, suspended %d, sent %s'%(b.m(0xF83C),b.m(0xF847),b.m(0xF84B),b.m(0xF848),b.said(t)[:10]))
def start_of_automatic(b):
    "Delay from the PC's start message to the needle report, with everything on the bus"
    b.lv(); t=b.now; b.auto(50); b.w.run(.5); P(b.sc.decoded(b.w,t).replace('\n','\n   ')[:1500])
def step_zero(b):
    "7116 0000 over the bus, three times from different positions"
    b.lv()
    for p in (20,90,130): b.pc('7106%04X'%p,.5); t=b.now; b.pc('71160000',.4); P('position %d: afterwards %d, sent %s'%(p,b.m(0xF83C),b.said(t)))
ALL=[k for k,f in list(globals().items()) if callable(f) and getattr(f,'__doc__',0) and getattr(f,'__module__','')==__name__ and k not in('B','P')]
def main():
    names=sys.argv[1:] or ALL; D=tempfile.mkdtemp(prefix='lvbus_'); kids=[]
    for v in ('LV104','LV107'):
        k=os.fork()
        if k: kids.append(k); continue
        b=B(v); sub=[]
        for n in names:
            while len(sub)>=5: sub.remove(os.waitpid(-1,0)[0])           # five at a time per version
            c=os.fork()
            if c: sub.append(c); continue
            f=os.open(os.path.join(D,n+'.'+v),os.O_CREAT|os.O_WRONLY); os.dup2(f,1); os.dup2(f,2); signal.alarm(110)
            try: globals()[n](b)
            except Exception as e: P('ERROR %r'%e)
            sys.stdout.flush(); os._exit(0)
        for c in sub: os.waitpid(c,0)
        os._exit(0)
    for k in kids: os.waitpid(k,0)
    for n in names:
        print('\n== %s: %s'%(n,globals()[n].__doc__)); t=[open(os.path.join(D,n+'.'+v)).read() for v in ('LV104','LV107')]
        if t[0]==t[1]: print('  both versions:\n'+t[0],end='')
        else: print('  V1.04:\n'+t[0]+'  V1.07:\n'+t[1],end='')
    shutil.rmtree(D)
if __name__=='__main__': main()
