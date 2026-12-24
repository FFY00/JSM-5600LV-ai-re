#!/usr/bin/env python3
"""Can EOS take the whole bus down, and does HT OFF from the PC still work? All boards run their real programs on one simulated wire.
usage: eos_bus_hang.py filipe|terminus TEST [tries]
  shift_after_wobbler  wobbler off, image shift started 0.5 s later and kept running (the joystick does this)
  shift_stopped        the same, but the shift ends before the wobbler does (2 s after its off command)
  wait_3s              wobbler off, 3 s pause, then the image shift
  no_wobbler           image shift alone
  reset_wobbling       wobbler on and image shift running, then a lens reset (4801). The reset stops the wobbler for a while
  kv_wobbling          the same with a kV change
  reset_no_wobbler     image shift running, wobbler off, lens reset
  empty_queue          a send queue broken as it was found in a random test: the reading position ends on a byte FF, and EOS sends only F1 00. Put into its memory by hand
Needs what Communication/inter-board-bus/tools/cobus.py needs. Not real: beam, lenses, and EVAC V2.01 stands in for Filipe's V2.07."""
import os,sys
O=os.path.join(os.path.dirname(os.path.abspath(__file__)),*['..']*4); sys.path[:0]=[os.path.join(O,'Communication/inter-board-bus/tools'),os.path.join(O,'Tools')]
import scenarios as S
fam,test=sys.argv[1:3]; N=int(sys.argv[3]) if len(sys.argv)>3 else 8; mine=fam=='filipe'; D=0 if mine else 0x1A          # V1.23 has its queue 1A lower
w=S.wire(*(('FIS314','AUTO205','EOS134','HT121','EVAC201','LV107') if mine else ('FIS132','AUTO124','EOS123','HT118','EVAC201','LV104')),secs=14); n,h=w['EOS'],w['HT']
def send(x):
    b=bytes.fromhex(x)
    if mine: return S.pc(w,*b)
    m=w['FIS'].m; m.sc=c={'cdb':[0xC0,0,0,0,len(b)+1,0],'out':b+b'\0','in':b'','took':0}; m.ints|=0x80; w.run(.5,lambda:'done' in c); m.sc=None
ht_on=lambda: not h.peek(0xFFC1)&0x80
def turns(t): L=len(w.tap.out); w.run(t); return sum(who==(n.name,) and b not in(None,0) and 0x20<=b<0x80 for a,b,who in w.tap.out[L:])
def ht_off(t):                                      # the PC repeats HT OFF once a second
    t0=w.now
    while ht_on() and w.now-t0<t: send('4000'); w.run(1,lambda:not ht_on())
    return None if ht_on() else w.now-t0
sec=lambda t:'%.1f s'%t if t is not None else 'NEVER'
Q=bytes.fromhex('8e000800048f000800048e000800048f00080002028cff024a04048f00080004'); bad=0
for k in range(N):
    send('4001'); w.run(1.5); j=.013*k; on=ht_on()
    if test=='empty_queue':
        w.run(j)
        for i,v in enumerate(Q): n.poke(0xF80E-D+i,v)
        n.poke(0xF82F-D,22); n.poke(0xF832-D,19); w.run(3)
    elif test in('reset_wobbling','kv_wobbling','reset_no_wobbler'):
        if test!='reset_no_wobbler': send('4901'); w.run(.5)
        send('3D20005A'); w.run(.5+j); send('0005' if test=='kv_wobbling' else '4801'); w.run(4)
    else:
        if test!='no_wobbler': send('4901'); w.run(1); send('4900')
        w.run((3 if test=='wait_3s' else .5)+j); send('3D20005A'); w.run(.7 if test=='shift_stopped' else 3)
        if test=='shift_stopped': send('3D000000'); w.run(2.5)
    q=turns(5); a=ht_off(20); dead=q<20 or a is None; bad+=dead; r='HT was on: %s. EOS %s. HT OFF from the PC works after %s'%(on,'OR THE BUS IS DOWN' if dead else 'runs',sec(a))
    if dead: n.reset(); r+='. After a reset of EOS: %s'%sec(ht_off(20) if a is None else 0)
    print('%s %s %d: %s'%(fam,test,k+1,r),flush=True); w.run(5); send('3D000000'); w.run(1.5); send('3D80'); w.run(.5)
print('== %s, %s: EOS or the bus lost in %d of %d'%(fam,test,bad,N))
