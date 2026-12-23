#!/usr/bin/env python3
"""Can an interrupt spoil a needle write or a motor release? LV V1.04 and V1.07.
usage: lv_ports.py
The only interrupt that writes a port the main program also writes is the motor cut-off (IRQ0, port 6). Here the cut-off
trips at every moment of a needle write, in steps of 0.5 us, and at 300 random moments. The program itself is not changed."""
import os, random, subprocess, sys, tempfile
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
import lv_odd
from lv_queue import isolated, go, good as sound
# name, message, expected needle value, position signal good at the trip?, versions, preparation
CASES=[('manual position 80','71060050',80,1,('V1.04','V1.07'),()),('manual position 80, position signal lost','71060050',80,0,('V1.04','V1.07'),()),('release 7103','7103',100,1,('V1.04','V1.07'),()),('vent option 4311, needle full open','4311',255,1,('V1.07',),('4324',))]
IRQ={'V1.04':0x213E,'V1.07':0x1E6C}; WR={'V1.04':[(0x23D8,0x244A),(0x3764,0x37B0)],'V1.07':[(0x2112,0x2182),(0x35CE,0x3610),(0x3DF0,0x3E26)]}
def latency(s,msg,want):                           # from the message to the new needle value
    t=s.now(); s.send(msg); 
    while s.P.dac!=want and s.now()<t+.05: s.L.emu_run(2e-7)
    return s.now()-t
def trial(s,v,x,msg,want,good):
    t=s.now(); s.send(msg); s.L.emu_run(max(0,x-3e-6))
    while s.now()<t+x: s.L.emu_run(2e-7)
    at=s.L.emu_pc(); n=s.L.emu_nev()
    if not good: s.P.valve_force=2; s.L.emu_poke(0xF839 if v=='V1.07' else 0xF837,2)
    s.P.relay=0; s.L.emu_poke(0xFFC5,s.m(0xFFC5)|1)      # exactly what the board model does when the comparator trips
    e=s.now()+5e-4
    while s.now()<e and s.L.emu_pc()!=IRQ[v]: s.L.emu_run(2e-7)
    hit=s.L.emu_pc()==IRQ[v]; ms=go(s,.2); s.send('6F31'); q=go(s,.3); broken=not(all(map(sound,ms+q)) and any(m.startswith('EF31') for m in q))
    ev=s.L.emu_ev(); d=[ev[i].a for i in range(n,s.L.emu_nev()) if ev[i].kind==1]
    return at,('interrupt seen' if hit else 'NO INTERRUPT')+(', needle value right' if s.P.dac==want and set(d)<={want} else ', NEEDLE VALUE WRONG %s'%d)+', motor '+('on' if s.P.relay else 'off')+', 7109 '+('/'.join(sorted({m[4:] for m in ms if m[:4]=='7109' and sound(m)})) or 'lost')+(', SEND QUEUE BROKEN' if broken else '')
def job(j):
    v,so,c,part,parts=j; name,msg,want,good,_,pre=CASES[c]; m=lv_odd.mod(v); s=m.Sim(open(os.path.join(lv_odd.OUT,'Firmware',lv_odd.ROM[v]),'rb').read(),so); s.lv(); s.host('71000000'); s.host('71060028'); s.run(5)
    for p in pre: s.host(p)
    s.run(1); L=isolated(latency,s,msg,want); R=random.Random(c)
    xs=[L+(k*.5-90)*1e-6 for k in range(360)]+[R.random()*2*L for _ in range(300)]; return v,c,L,[isolated(trial,s,v,x,msg,want,good) for x in xs[part::parts]]
if __name__=='__main__':
    d=tempfile.mkdtemp(prefix='lvp_'); J=[]
    for v in lv_odd.ROM:
        so=os.path.join(d,v+'.so'); subprocess.run(['gcc','-w','-O2','-shared','-fPIC','-o',so,os.path.join(lv_odd.H,'..','LV-'+v,'tools','lv_board.c'),'-lm'],check=True); J+=[(v,so,c,p,2) for c in range(len(CASES)) if v in CASES[c][4] for p in range(2)]
    A={}
    with ProcessPoolExecutor(12) as x:
        for v,c,L,r in x.map(job,J): A.setdefault((v,c),[L,[]])[1].extend(r)
    for (v,c),(L,r) in A.items():
        inside={p for p,_ in r if any(a<=p<=b for a,b in WR[v])}; print('== %s %s (%s). %d moments, %.2f ms after the message. Interrupted at %d different instructions of the write routines'%(v,CASES[c][0],CASES[c][1],len(r),L*1e3,len(inside)))
        for k,n in Counter(q[1] for q in r).items(): print('   %4d x %s'%(n,k))
