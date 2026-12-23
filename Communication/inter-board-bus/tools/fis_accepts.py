#!/usr/bin/env python3
"""Call every message routine of a FIS program with all 256 second bytes, and list which ones it stores.

  fis_accepts.py 3.14      or 1.32

"accepts" = the routine writes to its registers. "not in list" = no line in ../messages.tsv for that code.
Routines that store any value (00-FF) show values that no board sends."""
import sys, os, re
sys.dont_write_bytecode = True
from unicorn import UC_HOOK_MEM_WRITE
V=sys.argv[1][0]; O=os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')); sys.path[:0]=[O+'/Boards/'+('NP-image-memory/FIS-V3.14/tools' if V=='3' else 'NM-image-processor/FIS-V1.32/tools')]
if V=='3': import scenarios314 as S; LO,HI=0x5080,0x52F0
else: import scenarios as S; LO,HI=0x1800,0x3B00
p=[O+'/Boards/NP-image-memory/FIS-V3.14/listings/FIS-CPU-NP-U20-U21-V3.14.pseudo.c',O+'/Boards/NM-image-processor/FIS-V1.32/listings/FIS-CPU-NM-U28-U31-V1.32.pseudo.c'][V!='3']
H={}
for a,b,c in re.findall(r'^/\* ==== F_\w*?_msg_([0-9A-F]{2})(?!_empty)\w* ([0-9a-f]{4}):([0-9a-f]{4})',open(p,errors='replace').read(),re.M): H.setdefault(a,(int(b,16),int(c,16)))
rows=[l.split('\t') for l in open(O+'/Communication/inter-board-bus/messages.tsv')][1:]
def listed(h): return any(len(r[0])>=4 and all(x in 'xn' or x==y for x,y in zip(r[0].replace(' ',''),h)) for r in rows)
m=S.up(); n=S.node(m,0x21); w=[]
n.mu.hook_add(UC_HOOK_MEM_WRITE,lambda u,k,a,s,v,d: w.append((a,v&0xffff)) if LO<=a<HI else None)
def runs(l):
    r=[]
    for x in l:
        if r and r[-1][1]==x-1: r[-1][1]=x
        else: r.append([x,x])
    return ' '.join('%02X'%a if a==b else '%02X-%02X'%(a,b) for a,b in r)
for h,(cs,ip) in sorted(H.items()):
    acc=[];un=[]
    for b in range(256):
        w.clear(); n.mu.mem_write(0x600,bytes([int(h,16),b,1,2,3,4,0,0]))
        try: n.call(cs,ip,[0x600,0])
        except Exception as e: w.append(('ERR',str(e)[:30]))
        if w: acc.append(b); 
        if w and not listed('%s%02X'%(h,b)): un.append(b)
    print(h,'%04x:%04x'%(cs,ip),'accepts',runs(acc),'| not in list:',runs(un))
