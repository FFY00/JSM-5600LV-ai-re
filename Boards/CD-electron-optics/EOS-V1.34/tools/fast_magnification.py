#!/usr/bin/env python3
"""The magnification changed much too fast from the PC, with HT on. Does the bus survive, and does HT OFF still work? All boards run their real programs on one simulated wire.
usage: fast_magnification.py filipe|terminus GAP_ms [KIND] [SERIES]
  GAP_ms  pause between two commands. A hand on the knob does not get below about 50
  KIND    any of these words joined: rel (steps, 2D) or abs (values, 0D), focus, shift (image moving), df (dynamic focus on), kv
Why: owners of a JSM-5610LV wrote in 2008 that this froze their microscope, see Research/software.md.
Needs what Communication/inter-board-bus/tools/cobus.py needs. Not real: beam, lenses, the PC, and EVAC V2.01 stands in for Filipe's V2.07."""
import os,sys,random
O=os.path.join(os.path.dirname(os.path.abspath(__file__)),*['..']*4); sys.path[:0]=[os.path.join(O,'Communication/inter-board-bus/tools'),os.path.join(O,'Tools')]
import scenarios as S
fam,gap=sys.argv[1],float(sys.argv[2])/1000; kind=sys.argv[3] if len(sys.argv)>3 else 'rel'; N=int(sys.argv[4]) if len(sys.argv)>4 else 6; mine=fam=='filipe'
w=S.wire(*(('FIS314','AUTO205','EOS134','HT121','EVAC201','LV107') if mine else ('FIS132','AUTO124','EOS123','HT118','EVAC201','LV104')),secs=14); n,h,m=w['EOS'],w['HT'],w['FIS'].m
refused=0
def send(x):
    global refused
    b=bytes.fromhex(x)
    if mine:                                        # S.pc writes straight into the send queue of FIS. The real program refuses when it is full (FAD3E, key 9, code 81)
        room=lambda:(m.r(0x5001)-m.r(0x5004)-1)%128>len(b) and ((m.r(0x4F7D)-m.r(0x4F7E))%128 or 127)>2
        if not room(): refused+=1; w.run(5,room)
        return S.pc(w,*b) if room() else None
    m.sc=c={'cdb':[0xC0,0,0,0,len(b)+1,0],'out':b+b'\0','in':b'','took':0}; m.ints|=0x80; w.run(.5,lambda:'done' in c); m.sc=None
on=lambda: not h.peek(0xFFC1)&0x80
R=random.Random(int(gap*1000)+sum(map(ord,kind))); lost=cmds=0; slow=0
for k in range(N):
    send('4001'); w.run(1); mag=0x30; was=on()
    if 'shift' in kind: send('3D20005A'); w.run(.5)
    if 'df' in kind: send('4A01'); w.run(.5)
    T=w.now+4+R.random()*3
    while w.now<T:
        d=R.choice([1,1,1,2,4,-1,-1,-2,-4]); mag=max(9,min(0x87,mag+d))
        send('0D%02X'%mag if 'abs' in kind else '2D%02X'%(d&255)); w.run(gap); cmds+=1
        if 'focus' in kind: send('2910%04X'%(R.randrange(-30,30)&0xffff)); w.run(gap); cmds+=1
        if 'kv' in kind and R.random()<.05: send('00%02X'%R.randrange(55)); w.run(gap); cmds+=1
    t=w.now; send('4000'); w.run(3,lambda:not on())
    while on() and w.now-t<20: send('4000'); w.run(1,lambda:not on())
    dt=w.now-t; dead=on(); lost+=dead; slow=max(slow,0 if dead else dt)
    print('%d: HT was on: %s. HT OFF %s'%(k+1,was,'DOES NOT WORK' if dead else 'after %.1f s'%dt),flush=True)
    if dead: n.reset(); w.run(6); send('4000'); w.run(1)
    for c in('4C00','3D000000','4A00'): send(c); w.run(.4)
    w.run(2)
print('== %s, %g ms, %s: %d commands, %d times the queue was full, HT OFF failed in %d of %d, slowest %.1f s'%(fam,gap*1000,kind,cmds,refused,lost,N,slow))
