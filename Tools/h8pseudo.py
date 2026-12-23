#!/usr/bin/env python3
"""Fold H8/300 code (IAR-style C, r6 = accumulator/first argument) into pseudo-C.
usage: h8pseudo.py ROM.bin OUT.c [symbols.txt]   symbols: '<hexaddr> <name>' per line"""
import sys,re
from h8dis import *
m=open(sys.argv[1],'rb').read()[:ROM]; END=len(m)-4
sym={}
if len(sys.argv)>3:
    for l in open(sys.argv[3]):
        l=l.split('#')[0].split()
        if len(l)>=2: sym[int(l[0],16)]=l[1]
def fn(a): return sym.get(a,'sub_%04x'%a)
def mem(a,w=0):
    n=sym.get(a) or (REG.get(a&255) if a>=0xff88 else None) or 'm%04x'%a
    return n+('.w' if w else '')
PRO='6df06df16df26df36df46df56df6'
def entries():
    ex=set(); 
    for i in range(4,END,2):
        if m[i:i+4]==bytes.fromhex('6df06df1'): ex.add(i)
    # switch tables: jmp @r6 preceded by mov.w @(tbl,r6),r6
    sw={}
    for i in range(4,END,2):
        if m[i]==0x59 and m[i-4]==0x6f:
            t=m[i-2]<<8|m[i-1]; k=[]; a=t
            while a<END:
                v=m[a]<<8|m[a+1]
                if k and a>=min(k): break
                if v&1 or not(0x100<v<END): break
                k.append(v); a+=2
            sw[i]=(t,k); ex.update(k)
    return ex,sw
ex,sw=entries()
import re as _r
ins,calls,ent,lab=analyse(m,sorted(ex),END)
swt={x for t,k in sw.values() for x in k}
funcs=sorted(a for a in ent if a not in swt)
def P(e): return '(%s)'%e if ' ' in e else e
class St:
    def __init__(s): s.r={}; s.sp=None
    def b(s,n):
        if n in s.r: return s.r[n]
        w='r%d'%(n&7)
        if w in s.r:
            e=s.r[w]
            c=re.fullmatch(r'0x([0-9a-f]+)',e)
            if c: v=int(c[1],16); return '0x%x'%(v>>8 if n<8 else v&255)
            return ('hi' if n<8 else 'lo')+'(%s)'%e
        return rb(n)
    def w(s,n):
        if 'r%d'%n in s.r: return s.r['r%d'%n]
        if n in s.r or n+8 in s.r:
            h,l=s.b(n),s.b(n+8)
            if h in('0x0','0'): return l
            c=re.fullmatch(r'0x([0-9a-f]+)',h);d=re.fullmatch(r'0x([0-9a-f]+)',l)
            if c and d: return '0x%x'%(int(c[1],16)<<8|int(d[1],16))
            return '{%s:%s}'%(h,l)
        return 'r%d'%n
    def sb(s,n,e):
        w='r%d'%(n&7)
        if w in s.r:
            o=s.b(n^8); del s.r[w]; s.r[n^8]=o
        s.r[n]=e
    def sw(s,n,e):
        s.r.pop(n,0); s.r.pop(n+8,0); s.r['r%d'%n]=e
def slot(o):
    if o==-14: return 'A'
    if o>=2: return 'B%d'%((o-2)//2)+('' if o%2==0 else 'l')
    if o==-13: return 'Al'
    return 'L%d'%(-o)
def live(a,k,depth=0):
    nm=k if isinstance(k,str) else rb(k); base=nm[:2]
    for _ in range(12):
        if a not in ins: return False
        n,t,f,g=ins[a]; op,_x,ar=t.partition(' ')
        if t=='rts': return base=='r6'
        if f=='call': return False
        if f=='jmp' : a=g; continue
        parts=ar.rsplit(',',1)
        if re.match(r'sub\.\w|xor',op) and len(parts)==2 and parts[0]==parts[1] and base in parts[0]: return False
        src=parts[0] if op.startswith('mov') else ar
        if op.startswith('mov') and len(parts)==2 and '@' in parts[1]: src=ar
        if base in src and not ('@r7+' in ar): return True
        if len(parts)==2 and base in parts[1]: return False
        a+=n
    return False
out=open(sys.argv[2],'w')
W=lambda s: out.write(s+'\n')
def rn(t):  # parse reg
    return (int(t[1]),t[2:] )
for fi,f in enumerate(funcs):
    end=funcs[fi+1] if fi+1<len(funcs) else END
    body=[a for a in sorted(ins) if f<=a<end]
    W('\n// ==== %04x %s%s  callers: %s'%(f,fn(f),' '+ent[f] if ent[f].startswith('vec') else '',' '.join('%04x'%c for c in calls.get(f,[])) or 'NONE'))
    st=St(); sp=0; spat={}; stack={}; flags=None; pend=[]
    for a in body:
        n,t,fl,g=ins[a]
        if a in lab or a in swt:
            keep=[(k,v) for k,v in st.r.items() if v not in(k,rb(k) if isinstance(k,int) else k) and live(a,k)]
            for k,v in keep:
                nm=k if isinstance(k,str) else rb(k)
                if nm in('r6','r6l','r6h','r5','r5l'): W('    %04x: %s = %s'%(a,nm,v))
            st=St(); flags=None
            if a in spat: sp=spat[a]
            W('  L%04x:'%a+('  // case' if a in swt else ''))
        op,_,ar=t.partition(' ')
        def ea(s,w):
            s=s[1:]
            if s.startswith('h') : return mem(int(s[1:],16),w)
            if s.startswith('('):
                d,r=s[2:-1].split(','); d=int(d,16)
                if r=='r7': 
                    d=d-65536 if d>32767 else d
                    q=sp+d; return stack.get(q,slot(q)) if q<-15 and q in stack else slot(q)
                e=st.w(int(r[1])); return '%s[%s]'%(mem(d) if d>0x100 else 'ofs%d'%d,e)+('.w' if w else '')
            if s in('r7',): return slot(sp) 
            if re.fullmatch(r'r\d',s): return '*(%s)'%st.w(int(s[1]))+('.w' if w else '')
            return s+('.w' if w else '')
        def val(s,w):
            if s[0]=='#': 
                x=s[1:]; return '0x%x'%int(x.strip('h'),16)
            if s[0]=='@': return ea(s,w)
            return st.w(int(s[1])) if w else st.b(int(s[1])+(8 if s[2]=='l' else 0))
        def setr(s,e,w):
            if w: st.sw(int(s[1]),e)
            else: st.sb(int(s[1])+(8 if s[2]=='l' else 0),e)
        p=lambda x: W('    %04x: %s'%(a,x))
        w=op.endswith('.w')
        m2=re.match(r'(.*?),(@?\(?.*|r.*)$',ar)
        if op in('mov.w','mov.b'):
            i=ar.rfind(',r') if not ar.endswith(')') else ar.index(',@')
            s,d=(ar[:i],ar[i+1:]) if not re.match(r'r\w+,@',ar) else ar.split(',',1)
            if d.startswith('@-r7'):
                sp-=2; e=val(s,1); stack[sp]=e; 
                if sp<-15: pend.append(sp)
            elif s=='@r7+':
                stack.pop(sp,0); sp+=2; st.sw(int(d[1]),'pop')
            elif d[0]=='@':
                inc=re.fullmatch(r'@-r(\d)',d); e=val(s,w)
                if inc: p('*--%s = %s'%(st.w(int(inc[1])),e))
                else:
                    o=ea(d,w); p('%s = %s'%(o,e))
                flags=(e,'0')
            else:
                inc=re.fullmatch(r'@r(\d)\+',s)
                if inc:
                    k=int(inc[1]); e='*(%s)'%st.w(k)+('.w' if w else ''); st.sw(k,P(st.w(k))+' + %d'%(2 if w else 1))
                else: e=val(s,w)
                setr(d,e,w); flags=(e,'0')
        elif op in('adds','subs'):
            k,r=ar.split(','); k=int(k[1:])*(1 if op=='adds' else -1)
            if r=='r7': 
                sp+=k
                for q in list(stack):
                    if q<sp: stack.pop(q)
                pend=[q for q in pend if q>=sp]
            else:
                e=st.w(int(r[1])); st.sw(int(r[1]),P(e)+(' + %d' if k>0 else ' - %d')%abs(k))
        elif op in('add.b','add.w','sub.b','sub.w','and','or','xor','addx','subx','cmp.b','cmp.w'):
            s,d=ar.split(','); o={'ad':'+','su':'-','an':'&','or':'|','xo':'^','cm':'-'}[op[:2]]
            if d=='ccr': continue
            if d=='r7': p('sp op'); continue
            A,B=val(d,w),val(s,w)
            if op.startswith('cmp'): flags=(A,B)
            elif op[:3] in('sub','xor') and s==d and not op.endswith('x'): setr(d,'0x0',w); flags=('0','0')
            else:
                if op in('addx','subx'): 
                    setr(d,P(A)+' %s %s%s'%(o,P(B),' +C' if o=='+' else ' -C'),0)
                    if flags and op=='subx':
                        q=st.w(int(d[1])) if False else re.sub(r'^lo\((.*)\)$',r'\1',flags[0])
                        if s[0]=='#' and flags[1].startswith('0x'): flags=('w:'+q,'%d'%(int(s[1:].strip('h'),16)<<8|int(flags[1],16)))
                        else: flags=('w:'+q,flags[1])
                    continue
                e='%s %s %s'%(P(A),o,P(B)); setr(d,e,w); flags=(e,'0')
        elif op in('inc','dec'):
            e=P(val(ar,0))+(' + 1' if op=='inc' else ' - 1'); setr(ar,e,0); flags=(e,'0')
        elif op in('not','neg','shll','shlr','shal','shar','rotxl','rotxr','rotl','rotr'):
            e='%s(%s)'%(op,val(ar,0)); setr(ar,e,0); flags=(e,'0')
        elif op in('mulxu','divxu'):
            s,d=ar.split(','); st.sw(int(d[1]),'%s %s %s'%(P(st.b(int(d[1])+8) if op=='mulxu' else st.w(int(d[1]))),'*' if op=='mulxu' else '/%',P(val(s,0))))
        elif op in('bset','bclr','bnot'):
            b,o=ar.split(',',1); 
            if o[0]=='@':
                ad_=None
                q=ea('@'+o[1:],0) if o[1] in'hr' else o[1:]
                q=q+'.'+b.strip('#'); p('%s = %s'%(sym.get(q,q) ,{'bset':'1','bclr':'0','bnot':'~'}[op]))
            else: e='%s(%s,%s)'%(op,val(o,0),b); setr(o,e,0)
        elif op=='btst':
            b,o=ar.split(',',1); q=(ea(o,0) if o[1:2] in'hr' else o[1:]) if o[0]=='@' else val(o,0); flags=('%s.bit%s'%(q,b.strip('#')),'0')
        elif fl in('cond','jmp'):
            if fl=='jmp': c=''
            else:
                x,y=flags or('?','?'); c={'bne':'!=','beq':'==','bcs':'<u','bcc':'>=u','bhi':'>u','bls':'<=u','blt':'<s','bge':'>=s','bgt':'>s','ble':'<=s','bmi':'<s0:','bpl':'>=s0:'}.get(op,op)
                c='if (%s %s %s) '%(x,c,y)
            for k,v in st.r.items():
                nm=k if isinstance(k,str) else rb(k)
                if fl=='jmp' and live(g,k) and nm in('r6','r6l','r5','r5l') : p('%s = %s'%(nm,v))
            spat[g]=sp; 
            if g in ent and g in funcs and g!=f: p('%sgoto %s'%(c,fn(g)))
            else: p('%sgoto L%04x'%(c,g))
        elif fl in('call','icall'):
            args=[st.w(6) if 'r6' in st.r or 6 in st.r or 14 in st.r else 'r6']+[stack.get(q,'?') for q in sorted(pend)]
            p('r6 = %s(%s)'%(fn(g) if g is not None else '*'+st.w(6),', '.join(args)))
            keep={k:v for k,v in st.r.items() if k in('r7',)}; st=St(); flags=None
        elif fl=='ret': 
            if op=='jmp': p('switch jmp via table h%04x -> %s'%(sw[a][0],' '.join('L%04x'%x for x in sw[a][1])) if a in sw else t)
            else: p('return'); 
        else: p('asm: '+t)
