#!/usr/bin/env python3
"""Compare h8dis.py listings with rizin's H8/300 disassembler: operation, registers, branch targets.
usage: h8dis_check.py LISTING.asm ROM.bin [LISTING.asm ROM.bin ...]   needs rizin"""
import re,tempfile,os,subprocess,sys
from collections import Counter
TMP=os.path.join(tempfile.mkdtemp(),'cmds')
def tg(t,b):
    m=re.search(r'\.([+-]\d+)',t)
    if m: return (int(b[0],16)+len(b[1])//2+int(m[1]))&0xffff
    if re.search(r'@@?[er]\d',t): return re.search(r'[er](\d)',t)[1]
    m=re.search(r'(?:0x|h)([0-9a-f]+)',t); return int(m[1],16)&0xffff if m else t
for asm,rom in zip(sys.argv[1::2],sys.argv[2::2]):
    L=[(int(l[1:5],16),l[7:19].strip(),l[20:].split(';')[0].strip()) for l in open(asm) if re.match(r'[ *][0-9a-f]{4}: ',l)]
    open(TMP,'w').write('\n'.join('pi 1 @ 0x%x'%x[0] for x in L)+'\n')
    o=subprocess.run(['rizin','-a','h8300','-n','-q','-e','scr.color=0','-i',TMP,rom],capture_output=True,text=True).stdout.splitlines()
    n=lambda s:sorted(int(v,16) for v in re.findall(r'(?<![\w])(?:0x|H\')?([0-9a-f]+)(?![\w])',re.sub(r'\b[re]\d[hl]?\b|:\d+','',s.lower()).replace('#','').replace('@','')) )
    r=lambda s:re.findall(r'\br\d[hl]?\b',re.sub(r'\be(\d)\b',r'r\1',s.lower()))
    c=Counter();ex={}
    for x,y in zip(L,o):
        k=[]
        if r(x[2])!=r(y) and not('push' in y or 'pop' in y): k.append('reg')
        a,b=x[2].split()[0].split('.')[0],y.split()[0].split('.')[0].lower()
        if a!=b and not (a=='mov' and b in('push','pop')): k.append('op')
        if k: c[x[2].split()[0]]+=1; ex[x[2].split()[0]]=(hex(x[0]),x[1],x[2],y)
    print(asm,len(L),len(o),'operation or register mismatches',sum(c.values()),dict(c)); [print('  ',v) for v in list(ex.values())[:6]]
    bad=[(hex(x[0]),x[1],x[2],y) for x,y in zip(L,o) if x[2].split()[0][0]=='b' and x[2].split()[0] not in('band','bor','bld','bst','bset','bclr','bnot','btst','bxor','bist','bild','biand','bior','bixor') or x[2].startswith(('jmp','jsr'))]
    print('  branches/calls',len(bad),'target differs',sum(tg(b[2],b)!=tg(b[3],b) for b in bad),[b for b in bad if tg(b[2],b)!=tg(b[3],b)][:4])
