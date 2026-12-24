#!/usr/bin/env python3
"""Does HT OFF from the PC still work when the send queue of the ACU is stuck? Whole simulated microscope with HT on.
usage: acu_stuck_ht_off.py SW-FOLDER RESULTS        SW-FOLDER as for Communication/virtual-microscope/tools/sessions.py
RESULTS is the output of acu_stuck.py. The rings printed there were made by the ACU itself. They are copied into the ACU by hand here,
with a writing position 12 bytes ahead. 20 s later HT OFF is tried for 40 s, from two different moments per ring. Takes about 4 minutes."""
import os,re,sys,tempfile
sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),*['..']*4,'Communication','virtual-microscope','tools')); sys.dont_write_bytecode=True
import stuck_queue as Q,sessions as S,vscope
def go(s,ring,rd,wait):
    s.run(wait); w=s.w['ACU']
    for i,b in enumerate(bytes.fromhex(ring)): w.poke(0xf7b4+i,b)
    w.poke(0xf7d5,rd); w.poke(0xf7d8,(rd+12)%32); s.run(20); at=w.peek(0xf7d5)
    return 'ring %s..., reading position %2d, %s at %02X: %s'%(ring[:24],rd,'STUCK' if at==rd else 'moved on',w.peek(0xf7b4+at),Q.ht_off(s,40))
if __name__=='__main__':
    S.SW=sys.argv[1]; vscope.cobus.TMP=tempfile.mkdtemp(prefix='vscope_'); L=dict.fromkeys(re.findall(r'ring (\w+), reading position (\d+)',open(sys.argv[2]).read()))
    s=S.scope(boards=vscope.FFY+('ACU108',)); S.beam(s)
    for r in Q.parallel([(go,(s,h,int(a),x)) for h,a in L for x in (.1,.137)],max(1,(os.cpu_count() or 2)//2)): print(r,flush=True)
