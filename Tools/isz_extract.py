#!/usr/bin/env python3
"""Unpack an InstallShield 3 archive (.z, magic 13 5d 65 8c).
usage: isz_extract.py ARCHIVE.z EXISTING_OUTPUT_DIR
Lists every file, but writes only programs, DLLs and text-like files (see the extension list below)."""
import struct,sys,os
from concurrent.futures import ProcessPoolExecutor
# PKWARE DCL explode. Method and code tables follow blast.c by Mark Adler (zlib contrib/blast, zlib licence).
def build(rep):
    ls=[]
    for r in rep:
        ls+= [r&15]*((r>>4)+1)
    cnt=[0]*16
    for l in ls: cnt[l]+=1
    offs=[0]*16
    for i in range(1,15): offs[i+1]=offs[i]+cnt[i]
    sy=[0]*len(ls)
    for s,l in enumerate(ls):
        if l: sy[offs[l]]=s; offs[l]+=1
    return cnt,sy
LIT=build([11,124,8,7,28,7,188,13,76,4,10,8,12,10,12,10,8,23,8,9,7,6,7,8,7,6,55,8,23,24,12,11,7,9,11,12,6,7,22,5,7,24,6,11,9,6,7,22,7,11,38,7,9,8,25,11,8,11,9,12,8,12,5,38,5,38,5,11,7,5,6,21,6,10,53,8,7,24,10,27,44,253,253,253,252,252,252,13,12,45,12,45,12,61,12,45,44,173])
LEN=build([2,35,36,53,38,23]); DST=build([2,20,53,230,247,151,248])
BASE=[3,2,4,5,6,7,8,9,10,12,16,24,40,72,136,264]; EXT=[0]*8+[1,2,3,4,5,6,7,8]
def explode(d):
    pos=[2]; bb=[0,0]
    def bits(n):
        while bb[1]<n: bb[0]|=d[pos[0]]<<bb[1]; pos[0]+=1; bb[1]+=8
        v=bb[0]&((1<<n)-1); bb[0]>>=n; bb[1]-=n; return v
    def dec(h):
        c=f=i=0
        for l in range(1,16):
            c|=bits(1)^1; n=h[0][l]
            if c<f+n: return h[1][i+c-f]
            i+=n; f=(f+n)<<1; c<<=1
        raise ValueError
    lit,di=d[0],d[1]; o=bytearray()
    while True:
        if bits(1):
            s=dec(LEN); L=BASE[s]+bits(EXT[s])
            if L==519: return bytes(o)
            s=2 if L==2 else di
            D=(dec(DST)<<s)+bits(s)+1
            for _ in range(L): o.append(o[-D])
        else: o.append(dec(LIT) if lit else bits(8))
def listz(p):
    d=open(p,'rb').read(); assert d[:4]==b'\x13\x5d\x65\x8c'
    nf=struct.unpack_from('<H',d,12)[0]; toc=struct.unpack_from('<I',d,41)[0]; nd=struct.unpack_from('<H',d,49)[0]
    q=toc; dirs=[]
    for _ in range(nd):
        n,cs,nl=struct.unpack_from('<HHH',d,q); dirs.append((d[q+6:q+6+nl].decode('latin1'),n)); q+=cs
    out=[]
    for dn,n in dirs:
        for _ in range(n):
            us,cs,of=struct.unpack_from('<III',d,q+3); sz=struct.unpack_from('<H',d,q+23)[0]; nl=d[q+29]
            out.append((dn,d[q+30:q+30+nl].decode('latin1'),us,cs,of)); q+=sz
    return d,out
def job(a):
    p,of,cs,us,o=a
    with open(p,'rb') as f: f.seek(of); b=f.read(cs)
    try: r=explode(b)
    except Exception as e: return o,repr(e)
    open(o,'wb').write(r); return o,len(r)==us
if __name__=='__main__':
    p,dst=sys.argv[1:3]; d,l=listz(p)
    js=[]
    for dn,fn,us,cs,of in l:
        print(dn,fn,us,cs)
        if fn.lower().rsplit('.',1)[-1] in('exe','dll','ini','txt','msg','dat','hlp','cnt','def'):
            n=(dn+'_'+fn).replace('\\','_').replace('/','_').replace('..','_'); js.append((p,of,cs,us,os.path.join(dst,n)))
    with ProcessPoolExecutor(8) as ex:
        for r in ex.map(job,js):
            if r[1] is not True: print('ERR',r)
