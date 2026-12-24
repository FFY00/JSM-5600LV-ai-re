#!/usr/bin/env python3
"""What happens after the send queue of EOS breaks while the image is moving, with all boards on one wire and HT on.
usage: eos_queue_break.py filipe|terminus REST CASES      for example: filipe 07FE 160
REST is the stored image shift of both axes (0E, 0F). One axis then moves, the other keeps REST, so its low byte is in every report.
Only the break is made by hand, as the timer routine does it when it interrupts the main program that stores a reply. Cases without room in the queue are not tried.
STUCK = the reading position was the same 11 and 31 s after the break. HT OFF is sent once a second for 25 s."""
import sys,os,pickle,random,collections
fam,rest,NC=sys.argv[1],sys.argv[2],int(sys.argv[3]); H=os.path.join(os.path.dirname(os.path.abspath(__file__)),'eos_bus_hang.py'); sys.argv=[H,fam,'x','1']
src=open(H).read(); exec(src[:src.index("Q=bytes.fromhex(")])
RD=0xF82F-D; WR=0xF832-D; RG=0xF80E-D; get,put=n.peek,n.poke
send('4001'); w.run(1.5); send('0E00'+rest); w.run(.5); send('0F00'+rest); w.run(2)
def case(k):
    R=random.Random(k); send('3D20'+R.choice(['0000','005A','00B4','010E'])); w.run(R.uniform(.03,.6))
    reply=R.choice([b'\x8d\x40',bytes.fromhex('EF22010304011026')]); L=len(reply); t=w.now; before=get(WR)
    while True:
        w.run(.0004); x=get(WR)
        if x!=before and (get(RD)-x-1)%32>=12: break
        before=x
        if w.now-t>3: return 'no room, not tried'
    last=[get(RG+(x-4+i)%32) for i in range(4)]; rep=[0x8F if last[0]==0x8E else 0x8E]+last[1:]
    ring=bytes(get(RG+i) for i in range(32)); has=('FE' if 0xFE in ring else '')+('FF' if 0xFF in ring else '')
    for i,v in enumerate([4,*reply,*rep[L:]]): put(RG+(x+i)%32,v)
    put(WR,(x+L+1)%32); w.run(5); send('3D000000'); w.run(6); a=get(RD)
    if a==get(WR): return 'recovered (ring had %s)'%(has or 'neither')
    w.run(20); b=get(RD); v=get(RG+b); s='recovered later' if b==get(WR) else 'STUCK at %02X'%v if a==b else 'wrong messages'
    return s+', HT OFF '+('FAILS' if ht_off(25) is None else 'works')+' (ring had %s)'%(has or 'neither')
c=collections.Counter(); run=[]
def end():
    p,h=run.pop(0); c[pickle.loads(h.read())]+=1; os.waitpid(p,0)
for k in range(NC):
    r,q=os.pipe(); p=os.fork()
    if not p:
        try: d=case(k)
        except BaseException as e: d='ERROR '+repr(e)
        with os.fdopen(q,'wb') as f: f.write(pickle.dumps(d))
        os._exit(0)
    os.close(q); run.append((p,os.fdopen(r,'rb')))
    if len(run)>=8: end()
while run: end()
for k,v in sorted(c.items()): print(fam,rest,v,k,flush=True)
