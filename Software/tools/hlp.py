"""Plain text of a Windows Help file (.HLP), format per the public description by M. Winterhoff. Usage: hlp.py FILE.HLP > text"""
import struct,sys
d=open(sys.argv[1],'rb').read()
H=lambda o:struct.unpack_from('<H',d,o)[0]; h=lambda o:struct.unpack_from('<h',d,o)[0]; I=lambda o:struct.unpack_from('<i',d,o)[0]
assert I(0)==0x35f3f
def file(o): used=I(o+4); return d[o+9:o+9+used]
dr=file(I(4)); 
psz=struct.unpack_from('<H',dr,4)[0]; root,_,npg,nlev=struct.unpack_from('<hhhh',dr,26); nent=struct.unpack_from('<i',dr,34)[0]; pg=38
files={}
p=root
for _ in range(nlev-1): p=struct.unpack_from('<h',dr,pg+p*psz+4)[0]
while p!=-1:
    o=pg+p*psz; n=struct.unpack_from('<h',dr,o+2)[0]; nx=struct.unpack_from('<h',dr,o+6)[0]; q=o+8
    for _ in range(n):
        e=dr.index(b'\0',q); files[dr[q:e].decode('latin1')]=struct.unpack_from('<i',dr,e+1)[0]; q=e+5
    p=nx
sy=file(files['|SYSTEM']); ver,flags=struct.unpack_from('<H',sy,2)[0],struct.unpack_from('<H',sy,10)[0]
print('files',len(files),[k for k in files if not k.startswith('|bm')],'minor',ver,'flags',flags,file=sys.stderr)
def lz(b,lim=None):
    o=bytearray(); i=0
    while i<len(b):
        c=b[i]; i+=1
        for k in range(8):
            if i>=len(b): break
            if c>>k&1:
                if i+1>=len(b): i+=2;break
                v=b[i]|b[i+1]<<8; i+=2; L=(v>>12)+3; D=(v&0xfff)+1
                for _ in range(L): o.append(o[-D] if D<=len(o) else 0)
            else: o.append(b[i]); i+=1
    return bytes(o)
ph=[]
if '|PhrIndex' in files:
    x=file(files['|PhrIndex']); im=file(files['|PhrImage'])
    n,cs,ims,imc=struct.unpack_from('<iiii',x,4); bits=struct.unpack_from('<H',x,24)[0]&15
    if imc!=ims: im=lz(im)
    bs=x[28:]; pos=0
    def bit():
        global pos
        w=struct.unpack_from('<I',bs,(pos>>5)*4)[0]; r=w>>(pos&31)&1; pos+=1; return r
    of=[0]
    for _ in range(n):
        v=0
        while bit(): v+=1<<bits
        v+=1
        for k in range(bits): v+=bit()<<k
        of.append(of[-1]+v)
    ph=[im[a:b] for a,b in zip(of,of[1:])]
print('phrases',len(ph),file=sys.stderr)
t=file(files['|TOPIC']); bsz=2048 if ver<=16 else 4096
blocks=[]
comp=flags in(4,8); bsz=4096 if flags!=8 else 2048
DS=16384
for o in range(0,len(t),bsz):
    b=t[o+12:o+bsz]; b=lz(b) if comp else b
    blocks.append(b)
def hall(b,n):
    o=bytearray(); i=0
    while i<len(b) and len(o)<n:
        c=b[i]; i+=1
        if c&1==0: o+=ph[c>>1] if c>>1<len(ph) else b''
        elif c&3==1: k=(c>>2)*256+b[i]+128; i+=1; o+=ph[k] if k<len(ph) else b''
        elif c&7==3: k=(c>>3)+1; o+=b[i:i+k]; i+=k
        elif c&15==7: o+=b' '*((c>>4)+1)
        else: o+=b'\0'*((c>>4)+1)
    return bytes(o)
# linear stream: every block decompresses to at most DS-12 bytes, records addressed by (block*DS + offset)
def rd(pos,n):
    o=b''
    while n>0:
        bn,off=divmod(pos,DS)
        if bn>=len(blocks): break
        c=blocks[bn][off:off+n]
        o+=c; n-=len(c); pos=(bn+1)*DS
        if n<=0: break
    return o
first=struct.unpack_from('<i',t,4)[0]
pos=first-12; seen=0
while 0<=pos<len(blocks)*DS and seen<200000:
    seen+=1
    r=rd(pos,21)
    if len(r)<21: break
    bs_,dl2,prev,nx,dl1,rt=struct.unpack('<iiiiiB',r)
    b=rd(pos,bs_)
    l1=b[21:dl1]; l2=b[dl1:]
    if dl2>len(l2): l2=hall(l2,dl2)
    if rt==2: print('\n=== '+l2.split(b'\0')[0].decode('cp932','replace'))
    elif rt in(0x20,0x23):
        s=' '.join(x.decode('cp932','replace') for x in l2.split(b'\0') if x.strip())
        if s.strip(): print(s)
    if nx in(-1,0) or nx-12<=pos: break
    pos=nx-12
