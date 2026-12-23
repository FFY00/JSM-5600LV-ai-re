#!/usr/bin/env python3
"""Search for commands whose effect gets lost: run random series of 2 to 8 commands with random pauses, then send every stored setting again.
A DAC that changes had a wrong value. Works with the ROM and board file of V1.23 or V1.34.
usage: check_state.py ROM eos_board.so symbols.txt [number of series]
Expected and harmless: CH speed (5701 waits for the next scan command), CH mode (5902 and 5A00 were not sent), blanked (4701),
PMT (4002 is HT off), AFC coil (4C00 stops the sweep half way), AFC align (11 without opening the table entry), BEI latch (5001)."""
import sys,os,random,collections,ctypes
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from eos_sim import Sim,tx
from concurrent.futures import ProcessPoolExecutor
rom=open(sys.argv[1],'rb').read(); Y={l.split()[1]:int(l.split()[0],16) for l in open(sys.argv[3]) if l.strip()}
FIX='4801 4811 4900 4901 4A00 4A01 4B01 4B02 4B03 4B04 4B05 4D00 4D01 4C00 3D80 4F00 4F01 4F02 4F03 4F04 4F0C 4F10 4F11 4F12 4F13 4F14 4F15 4F17 5901 5902 5A00 5A01 4002 4004 4700 4701 5D00 5D01 5000 5001 5700 5701 3E00 3E01'.split()
def gen(R):
    if R.random()<.55: return R.choice(FIX)
    c=R.choice(['00','0900','0901','0800','1000','1500','1600','0A00','0B00','0E00','0F00','2900','0D','2D','0C','4C','3D','04','05','1100'])
    return c+('%02X'%R.randrange(55 if c=='00' else 0x88 if c=='0D' else 256) if len(c)==2 or c=='1100' else '%04X'%(R.randrange(1500,4000) if c=='0900' else R.randrange(4096)))
def job(seed):
    R=random.Random(seed); s=Sim(rom,sys.argv[2]); ctypes.c_int.in_dll(s.L,'turn_end').value=1; hw={}; bl=[0]; seq=[]
    def send(c,d):
        e=s.cmd(c,d,0)
        for x in e:
            if x[1]=='io': hw[x[2]]=x[3]
            elif x[1]=='blank': bl[0]=x[2]
        return e
    for x in s.boot:
        if x[1]=='io': hw[x[2]]=x[3]
    for _ in range(R.randrange(2,9)): c,d=gen(R),R.choice([.03,.1,.3,.7,1.5,2.5,5]); seq.append('%s+%g'%(c,d)); send(c,d)
    for c,d in (('5D00',.5),('4C00',.5),('4D00',7)): send(c,d)
    if not any(t.startswith('EF22') for t in tx(send('6F22',.5))): return seq,{'NO ANSWER':1}
    m=lambda n:s.m(Y[n]); w=lambda n:s.w(Y[n]); A=dict(hw); b=bl[0]; fa=m('focus_aid')
    for c in ['%s%04X'%(c,w(n)) for c,n in (('1000','afc'),('0900','ol_coarse'),('0901','ol_fine'),('0A00','stig_x'),('0B00','stig_y'),('0E00','shift_b'),('0F00','shift_a'))]+['%s%02X'%(c,m(n)) for c,n in (('04','gun_tilt_x'),('05','gun_shift_x'),('0D','mag_code'),('4B','scan_mode'),('4F','signal'))]: send(c,1)
    if fa in (1,2): send('4A01' if fa==1 else '4901',1)
    D={k:(A.get(k),hw[k]) for k in hw if A.get(k)!=hw[k] and not (k=='CH wobbler' and fa==2)}
    if b: D['blanked']=(1,m('blanked'))
    return seq,D
if __name__=='__main__':
    n=int(sys.argv[4]) if len(sys.argv)>4 else 500; c=collections.defaultdict(list)
    with ProcessPoolExecutor() as p:
        for q,d in p.map(job,range(n),chunksize=8):
            for k in d: c[k].append((q,d[k]))
    print('%d series, %s'%(n,'EOS stopped answering in %d'%len(c['NO ANSWER']) if 'NO ANSWER' in c else 'EOS always answered'))
    for k in sorted(c,key=lambda k:-len(c[k])): print('%s: %d'%(k,len(c[k]))); [print('    ',' '.join(q),'  was %s, should be %s'%d if isinstance(d,tuple) else '') for q,d in sorted(c[k],key=lambda x:len(x[0]))[:3]]
