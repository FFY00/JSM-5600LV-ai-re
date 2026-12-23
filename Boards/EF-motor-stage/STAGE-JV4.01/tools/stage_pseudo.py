#!/usr/bin/env python3
"""Turns the JV4.01 dump into rough pseudo-C. A reading aid, not compilable.

Usage: stage_pseudo.py DUMP names.txt OUT.c

Tuned to this program's compiler: D and address 1002 hold the two operands, decimal numbers are passed by address.
Library routines (3000-3987, A436-A666) are left out, read them in the .asm file. Needs Output/Tools/m6809dis.py.
"""
import re, sys, pathlib
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[4] / 'Tools'))
import m6809dis
if len(sys.argv) != 4: sys.exit(__doc__)
_D = m6809dis.Dis(open(sys.argv[1], 'rb').read(), 0x3000, 0xa666, [(0xaee8, 0xaf4f)])
seen, calls, jumps, d = _D.seen, _D.calls, _D.jumps, _D.d
_N = m6809dis.load_names(sys.argv[2])
NAMES = {a: n for a, n in _N.items() if 0x3000 <= a < 0xa667}; GN = {a: n for a, n in _N.items() if a not in NAMES}
LIBF={0x3115:'+',0x3126:'-',0x3137:'*',0x3154:'/'}
NOTP={5000,6000,8000,10000,7000,9000,12000}
def fn(a): return NAMES.get(a,'sub_%04X'%a)
def gl(a): return GN.get(a,'g_%04X'%a if a<0x3000 else 'k_%04X'%a)
def cstr(a):
    s='';
    while 32<=d[a]<127 and len(s)<60: s+=chr(d[a]);a+=1
    return s if d[a]==0 and s else None
def fconst(a): return None
P=lambda e: e if re.fullmatch(r'[\w.]+|\w+\([^()]*\)|\*?&?\w+',e) else '('+e+')'
def deref(p):
    if p.startswith('&'): return p[1:]
    m=re.fullmatch(r'\d+|-\d+',p)
    if m:
        a=int(p)%65536
        return gl(a)
    return '*'+P(p)
def addr(p):
    m=re.fullmatch(r'-?\d+',p)
    if m:
        a=int(p)%65536
        if 0xa667<=a<0xaf58 and cstr(a) is not None: return '"%s"'%cstr(a)
        if (0x1000<=a<0x3000 and a not in NOTP) or (0xa667<=a<0xaf58): return '&'+gl(a)
    return p
SW={}
for q,(n,m,o) in list(seen.items()):
    if m=='cmpx' and o=='$02' and seen.get(q-2,('','',''))[2]==', y++':
        N=int(seen[q-5][2][1:]);T=int(seen[q-9][2][1:])%65536;p=q
        while seen[p][1]!='lbra':p+=seen[p][0]
        SW[q-11]=(T,N,int(seen[p][2][1:],16)); assert seen[q-11][2]=='x'
class Fn:
    def __init__(s,a): s.a=a;s.skip=set();s.out=[];s.lab={};s.sps={}
    def run(s):
        # collect block order
        ins=[];w=[s.a];vis=set();blocks=set([s.a])
        while w:
            a=w.pop()
            while a not in vis and a in seen:
                vis.add(a);n,m,o=seen[a]
                t=re.fullmatch(r'\$([0-9a-f]+)',o) if (re.match(r'l?b(?!it|sr)',m) or m=='jmp') else None
                if t: t=int(t[1],16);w.append(t);blocks.add(t)
                if a in SW:
                    T,N,df=SW[a]
                    for t in [df]+[d[T+2*N+2*i]<<8|d[T+2*N+2*i+1] for i in range(N)]: w.append(t);blocks.add(t)
                    break
                if m in('bra','lbra','jmp','rts','rti') or (m=='puls' and 'pc' in o) or (m=='tfr' and o.endswith('pc')):break
                a+=n
                if t and m in('bra','lbra','jmp'): blocks.add(a)
        s.sp={s.a:0};order=sorted(vis);s.vis=vis
        s.D='D';s.A='A';s.B='B';s.m2='m02';s.m2b='m02b';s.X='X';s.Y='Y';s.cur=0;s.push=[];s.cmp=None;s.pend=False
        dead=False
        targets=set()
        for i,a in enumerate(order):
            n,m,o=seen[a]
            if a in blocks:
                if not dead: s.flush();
                s.out.append((a,'L',a))
                if a in s.sp: s.cur,s.push=s.sp[a]if isinstance(s.sp[a],tuple) else (s.sp[a],[])
                s.push=list(s.push)
                s.D='D';s.A='A';s.B='B';s.m2='m02';s.m2b='m02b';s.dirty=False;s.call=False;s.X='X';s.Y='Y'
                dead=False
            s.pc=a
            dead=s.step(a,n,m,o)
            nxt=a+n
            if not dead: s.sp.setdefault(nxt,(s.cur,list(s.push)))
        return s
    def emit(s,t,k='S'): s.out.append((s.pc,k,t))
    def flush(s):
        if s.call: s.emit(s.D+';');s.call=False
        elif s.dirty and s.D not in('D',): s.emit('D = %s;'%s.D)
        s.dirty=False
    def setD(s,e,call=False):
        if s.call: s.emit(s.D+';')
        s.D=e;s.A=None;s.B=None;s.call=call;s.dirty=True
    def useD(s): s.call=False;s.dirty=False;return s.D if s.D is not None else 'CONCAT(%s,%s)'%(s.A,s.B)
    def getA(s):
        s.dirty=False
        if s.A is not None:return s.A
        s.call=False;return 'HI(%s)'%s.D if s.D!='D' else 'A'
    def getB(s):
        s.dirty=False
        if s.B is not None:return s.B
        s.call=False
        return 'LO(%s)'%s.D if s.D!='D' else 'B'
    def setA(s,e):
        if s.call:s.emit(s.D+';');s.call=False
        if s.B is None: s.B='LO(%s)'%s.D
        s.A=e;s.D=None;s.dirty=False
    def setB(s,e):
        if s.call:s.emit(s.D+';');s.call=False
        if s.A is None: s.A='HI(%s)'%s.D
        s.B=e;s.D=None;s.dirty=False
    def loc(s,k):
        off=s.cur+k
        if off>=2: return 'arg%d'%((off-2)//2+1)+('' if off%2==0 else '_lo')
        if off<0:
            for i,(po,e) in enumerate(s.push):
                if off==po: return '{%s}'%e
            return 'v%d'%-off
        return 'ret'
    def mem(s,o,w):
        """operand -> C lvalue"""
        o=o.strip()
        m=re.fullmatch(r'#(-?\d+)',o)
        if m: return m[1]
        m=re.fullmatch(r'\$([0-9a-f]{2})',o)
        if m:
            a=int(m[1],16)
            if a==2: return s.m2 if w else s.m2b
            if a==3: return s.m2 if s.m2b=='m02b' else s.m2b
            return 'z%02X'%a
        m=re.fullmatch(r'\$([0-9a-f]{4})',o)
        if m: return gl(int(m[1],16))
        m=re.fullmatch(r'\[\$1002\]',o)
        if m: return deref(s.m2)
        m=re.fullmatch(r'\[(-?\d+), s\]',o)
        if m: return deref(s.loc(int(m[1])))
        m=re.fullmatch(r'(-?\d+), s',o)
        if m: return s.loc(int(m[1]))
        m=re.fullmatch(r', s',o)
        if m: return s.loc(0)
        m=re.fullmatch(r'(-?\d+)?,? ?([xy])',o)
        r=re.fullmatch(r'(?:(-?\d+|d))?, ([xy])',o)
        if r:
            reg=s.X if r[2]=='x' else s.Y
            if r[1]=='d': i=s.useD(); b=reg;
            else: i=r[1] or '0';b=reg
            if re.fullmatch(r'-?\d+',b) and r[1]=='d': return '%s[%s]'%(gl(int(b)%65536),i)
            if i=='0': return deref(b)
            return '%s[%s]'%(P(b),i)
        return '<%s>'%o
    def con(s,e): return addr(e)
    def step(s,a,n,m,o):
        if a in s.skip: return False
        if m in('inca','inc','deca','dec') :
            op='+' if m[0]=='i' else '-'
            if len(m)==4: s.setA('%s %s 1'%(P(s.getA()),op))
            else: l=s.mem(o,0);s.emit('%s = %s %s 1;'%(l,l,op))
            return False
        if m=='andb' and o=='$03': s.setD('%s & %s'%(P(s.useD()),P(s.m2)));s.skip.add(a+n);s.cmp=(s.D,'0');return False
        if a in SW:
            T,N,df=SW[a];e=s.m2
            for i in range(N):
                k=d[T+2*i]<<8|d[T+2*i+1];t=d[T+2*N+2*i]<<8|d[T+2*N+2*i+1]
                ks="'%c'"%k if 32<k<127 and N>12 else str(k)
                s.emit(('%s == %s'%(P(e),ks),t),'IF');s.sp.setdefault(t,(s.cur,list(s.push)))
            s.emit(df,'GO');s.sp.setdefault(df,(s.cur,list(s.push)))
            s.swend=a
            return True
        w=m[-1] in 'dxyus' and m not in('ands',)
        if m=='leas':
            k=int(o.split(',')[0]);s.cur+=k
            while s.push and s.push[-1][0]<s.cur: s.push.pop()
        elif m=='pshs':
            if o=='a, b': s.cur-=2;s.push.append((s.cur,s.con(s.useD())))
            elif o in('a','b'): s.cur-=1;s.push.append((s.cur,s.getA() if o=='a' else s.getB()))
            elif o in 'xy': s.cur-=2;s.push.append((s.cur,s.X if o=='x' else s.Y))
            else: s.emit('push %s;'%o)
        elif m=='puls': s.emit('pull %s;'%o); return 'pc' in o
        elif m=='ldd': s.setD(s.mem(o,1))
        elif m=='lda': s.setA(s.mem(o,0))
        elif m=='ldb': s.setB(s.mem(o,0))
        elif m=='ldx': s.X=s.mem(o,1)
        elif m=='ldy': s.Y=s.mem(o,1)
        elif m=='std':
            if o=='$02': s.m2=s.useD();s.m2b='m02b'
            elif o=='$00': s.X0=s.useD();s.emit('z00 = %s;'%s.X0)
            else:
                e=s.useD();s.emit('%s = %s;'%(s.mem(o,1),s.con(e) if not o.startswith('$') else e))
                if '(' in e or True: s.D=s.mem(o,1);s.A=s.B=None
        elif m=='sta':
            if o=='$02': s.m2b=s.getA()
            else:
                e=s.getA();s.emit('%s = %s;'%(s.mem(o,0),e))
        elif m=='stb':
            if o=='$02': s.m2b=s.getB()
            else: s.emit('%s = %s;'%(s.mem(o,0),s.getB()))
        elif m in('addd','subd'):
            x=s.mem(o,1);D=s.useD()
            if m=='addd' and x=='1' and D.startswith('~'): s.setD('-'+D[1:])
            elif m=='addd' and re.fullmatch(r'-?\d+',x) and D.startswith('&FRAME'):
                k=int(D[6:])+int(x);s.setD('&'+s.loc(k-s.cur))
            elif x=='0': s.setD(D);s.cmp=(D,'0')
            else: s.setD('%s %s %s'%(P(D),'+' if m=='addd' else '-',P(s.con(x)))); 
            s.cmp=(s.D,'0')
            if m=='subd': s.cmp=(D,x) if not re.fullmatch(r'-?\d+',D) or x=='0' else (x,D)
            s.dirty=True
        elif m in('adda','suba','anda','ora','eora'):
            op={'adda':'+','suba':'-','anda':'&','ora':'|','eora':'^'}[m];s.setA('%s %s %s'%(P(s.getA()),op,P(s.mem(o,0))));s.cmp=(s.A,'0')
        elif m in('addb','subb','andb','orb','eorb'):
            op={'addb':'+','subb':'-','andb':'&','orb':'|','eorb':'^'}[m];s.setB('%s %s %s'%(P(s.getB()),op,P(s.mem(o,0))));s.cmp=(s.B,'0')
        elif m=='cmpd': s.cmp=(s.useD(),s.con(s.mem(o,1)))
        elif m=='cmpa':
            x=s.mem(o,0)
            if re.fullmatch(r'\d+',x) and 32<int(x)<127: x="'%c'"%int(x)
            s.cmp=(s.getA(),x)
        elif m=='cmpb': s.cmp=(s.getB(),s.mem(o,0))
        elif m in('tfr',):
            if o=='a, b':
                s.setB(s.getA())
            elif o=='b, a': s.setA(s.getB() if s.B is not None else '(char)'+P(s.useD()))
            elif o=='s, d': s.setD('&FRAME%d'%s.cur)
            elif o=='y, d': s.setD(s.Y)
            elif o=='d, y': s.Y=s.useD()
            elif o=='d, x': s.X=s.useD()
            else: s.emit('tfr %s;'%o)
            return o.endswith('pc')
        elif m=='sex': s.setD(('(int)'+P(s.getB())) if not re.fullmatch(r'-?\d+',s.getB()) else s.getB())
        elif m=='clra':
            if s.B is not None and s.D is None: b=s.B;s.setD('(uchar)'+P(b) if not b.isdigit() else b)
            else: s.setA('0')
        elif m=='clrb': s.setB('0')
        elif m=='comb': s._d=s.useD() if s.D else None;s.D='~'+P(s._d) if s._d else s.D;s.A=s.B=None
        elif m=='coma': pass
        elif m=='nega': s.setA('-'+P(s.getA()))
        elif m=='lslb': s.setD(P(s.useD())+'*2')
        elif m=='rola': pass
        elif m in('leay','leax'):
            k,r=[x.strip() for x in o.split(',')][:2]
            base={'s':'&FRAME%d'%s.cur,'x':s.X,'y':s.Y}.get(r,r)
            if k=='d':
                i=s.useD()
                e='&%s[%s]'%(base[1:] if base.startswith('&') else P(base),i)
            elif base.startswith('&FRAME'): e='&'+s.loc(int(k))
            else: e=P(base)+'+'+k if k!='0' else base
            if m=='leay': s.Y=e
            else: s.X=e
        elif m=='tsta': s.cmp=(s.getA(),'0')
        elif m=='tstb': s.cmp=(s.getB(),'0')
        elif m in('jsr','lbsr','bsr'):
            t=int(o[1:],16);nargs=[e for _,e in reversed(s.push)]
            if t in LIBF:
                l,r=deref(s.con(s.useD())),deref(s.con(s.m2));s.setD('&(%s %s %s)'%(P(l),LIBF[t],P(r)))
            elif t==0x3165: s.setD('&(-%s)'%P(deref(s.con(s.useD()))))
            elif t==0x31a9: l,r=deref(s.con(s.useD())),deref(s.con(s.m2));s.emit('%s = %s;'%(l,r));s.D='D';s.A=s.B=None;s.dirty=False
            elif t==0x31b0: s.emit('%s = %s;'%(deref(s.con(s.m2)),deref(s.con(s.useD()))));s.D='D';s.A=s.B=None;s.dirty=False
            elif t==0x317b: s.cmp=(deref(s.con(s.useD())),deref(s.con(s.m2)))
            elif t==0x31c6: s.setD('&((float)%s)'%P(s.useD()))
            elif t==0x31cf: s.setD('&((float)%s)'%P(s.getB()))
            elif t==0x31db: s.m2='&((float)%s)'%P(s.m2)
            elif t==0x31e8: s.setD('(int)%s'%P(deref(s.con(s.useD()))))
            elif t==0xa45b: s.setD('%s * %s'%(P(s.useD()),P(s.m2)))
            elif t==0xa4b7: s.setD('%s / %s'%(P(s.useD()),P(s.m2)))
            elif t==0xa518: s.setD('%s >> %s'%(P(s.useD()),P(s.m2)))
            elif t==0xa545: s.setD('%s << %s'%(P(s.useD()),P(s.m2)))
            elif t==0xa567: s.setA('!%s'%P(s.getA()))
            elif t==0xa56f: s.setD('!%s'%P(s.useD()))
            else: s.setD('%s(%s)'%(fn(t),', '.join(nargs)),True);s.m2='m02'
        elif re.match(r'l?b(?!it)',m) and m not in('bra','lbra'):
            c=m.lstrip('l')if m!='lblt' else 'blt'
            c=m[1:] if m.startswith('lb') else m
            op={'beq':'==','bne':'!=','bge':'>=','blt':'<','bgt':'>','ble':'<=','bhi':'>u','bls':'<=u','bcc':'>=u','bcs':'<u','bmi':'<0?','bpl':'>=0?'}.get(c,c)
            l,r=s.cmp or('?','?');t=int(o[1:],16)
            s.call=False;s.dirty=False
            s.emit(('%s %s %s'%(P(l) if ' ' in l else l,op,r),t),'IF');s.sp.setdefault(t,(s.cur,list(s.push)))
        elif m in('bra','lbra','jmp'):
            if o.startswith('$'):
                t=int(o[1:],16);s.flush() if (s.dirty or s.call) else None;s.emit(t,'GO');s.sp.setdefault(t,(s.cur,list(s.push)))
            else: s.emit('jump %s;'%o)
            return True
        elif m=='rts':
            if s.call or (s.D not in('D',None) and s.dirty): e=s.D;s.call=False;s.emit('return %s;'%e)
            elif s.A not in(None,'A') and False: pass
            else: s.emit('return;')
            s.dirty=False
            return True
        elif m=='rti': s.emit('return_from_interrupt;');return True
        else: s.emit('asm("%s %s");'%(m,o))
        return False
NEG={'==':'!=','!=':'==','>=':'<','<':'>=','>':'<=','<=':'>','>u':'<=u','<=u':'>u','>=u':'<u','<u':'>=u'}
def neg(c):
    m=re.match(r'(.*) (==|!=|>=|<=|>=u|<=u|>u|<u|<|>) (.*)$',c)
    return '%s %s %s'%(m[1],NEG[m[2]],m[3]) if m else '!(%s)'%c
def structure(out):
    # thread jumps to jumps
    code=[list(x) for x in out]
    pos=lambda: {x[2]:i for i,x in enumerate(code) if x[1]=='L'}
    p=pos()
    def final(t,dep=0):
        i=p.get(t)
        if i is None: return t
        while i<len(code) and code[i][1]=='L': i+=1
        if i<len(code) and code[i][1]=='GO' and dep<8 and code[i][2]!=t: return final(code[i][2],dep+1)
        return t
    for x in code:
        if x[1]=='GO': x[2]=final(x[2])
        if x[1]=='IF': x[2]=(x[2][0],final(x[2][1]))
    ch=True
    while ch:
        ch=False
        # drop goto to next label, unreachable gotos, unused labels
        used={x[2] for x in code if x[1]=='GO'}|{x[2][1] for x in code if x[1]=='IF'}
        new=[]
        for i,x in enumerate(code):
            if x[1]=='L' and x[2] not in used: ch=True;continue
            if new and new[-1][1]=='GO' and x[1]!='L': ch=True;continue
            new.append(x)
        code=new;new=[];i=0
        while i<len(code):
            x=code[i]
            if x[1] in('GO','IF'):
                t=x[2] if x[1]=='GO' else x[2][1];j=i+1;hit=False
                while j<len(code) and code[j][1]=='L':
                    if code[j][2]==t: hit=True
                    j+=1
                if hit: ch=True;i+=1;continue
                if x[1]=='IF' and i+1<len(code) and code[i+1][1]=='GO':
                    j=i+2;hit=False
                    while j<len(code) and code[j][1]=='L':
                        if code[j][2]==t: hit=True
                        j+=1
                    if hit: new.append([x[0],'IF',(neg(x[2][0]),code[i+1][2])]);i+=2;ch=True;continue
            new.append(x);i+=1
        code=new
    return loops(code)
def loops(code):
    i=0
    while i<len(code)-4:
        # L top ; IF c exit ; GO body ; L inc ; ... GO top ; L body ; ... ; (L exit)
        if code[i][1]=='L' and code[i+1][1]=='IF' and code[i+2][1]=='GO' and code[i+3][1]=='L':
            top=code[i][2];ex=code[i+1][2][1];body=code[i+2][2];inc=code[i+3][2]
            k=i+4
            while k<len(code) and code[k][1]=='S':k+=1
            if k+1<len(code) and code[k][1]=='GO' and code[k][2]==top and code[k+1][1]=='L' and code[k+1][2]==body:
                e=next((q for q,x in enumerate(code) if x[1]=='L' and x[2]==ex),None)
                if e and e>k and code[e-1][1]=='GO' and code[e-1][2]==inc:
                    code=code[:i+2]+code[k+1:e-1]+code[i+3:k+1]+code[e:]
        i+=1
    # drop unused labels
    used={x[2] for x in code if x[1]=='GO'}|{x[2][1] for x in code if x[1]=='IF'}
    return [x for x in code if x[1]!='L' or x[2] in used]
def pr(code,lo,hi,ind,w,ext=None):
    i=lo
    p={x[2]:k for k,x in enumerate(code) if x[1]=='L'}
    refs={}
    for k,x in enumerate(code):
        t=x[2] if x[1]=='GO' else x[2][1] if x[1]=='IF' else None
        if t is not None: refs.setdefault(t,[]).append(k)
    T='    '*ind
    while i<hi:
        a,k,v=code[i]
        if k=='L' and i+1<hi and code[i+1][1]=='IF':
            e=p.get(code[i+1][2][1])
            if e is not None and i+1<e<=hi and code[e-1][1]=='GO' and code[e-1][2]==v and all(i<r<e or r in DONE for r in refs.get(v,[])) and \
               all(all(i<=r<e or r in DONE for r in refs.get(code[q][2],[])) for q in range(i+1,e) if code[q][1]=='L'):
                DONE.add(i+1);DONE.add(e-1)
                w('%swhile (%s) {'%(T,neg(code[i+1][2][0])));CONT.append(v)
                for r in refs[v]:
                    if r!=e-1: code[r][1]='S' if code[r][1]=='GO' else code[r][1]; code[r][2]='continue;' if code[r][1]=='S' else code[r][2]
                pr(code,i+2,e-1,ind+1,w);w(T+'}');i=e;continue
        if k=='L':
            if refs.get(v) and not all(r in DONE for r in refs[v]): w('%sL%04X:'%('    '*max(ind-1,0),v))
            i+=1;continue
        if k=='S': w('%s%-60s // %04X'%(T,v,a) if ind<8 else T+v);i+=1;continue
        if k=='GO': w('%sgoto L%04X;'%(T,v));i+=1;continue
        c,t=v;j=p.get(t)
        # forward if?
        if j is not None and i<j<=hi:
            ok=all(all((i<=r<j) or r in DONE or r==i for r in refs.get(code[q][2],[])) for q in range(i+1,j) if code[q][1]=='L')
            if ok:
                # else part?
                if code[j-1][1]=='GO' and p.get(code[j-1][2]) is not None and j<p[code[j-1][2]]<=hi:
                    e=p[code[j-1][2]]
                    ok2=all(all(j<=r<e or r==i or r in DONE for r in refs.get(code[q][2],[])) for q in range(j,e) if code[q][1]=='L')
                    if ok2:
                        DONE.add(i);DONE.add(j-1)
                        w('%sif (%s) {'%(T,neg(c)));pr(code,i+1,j-1,ind+1,w);w(T+'} else {');pr(code,j,e,ind+1,w);w(T+'}');i=e;continue
                DONE.add(i);w('%sif (%s) {'%(T,neg(c)));pr(code,i+1,j,ind+1,w);w(T+'}');i=j;continue
        w('%sif (%s) goto L%04X;'%(T,c,t));i+=1
DONE=set();CONT=[]
def decomp(a):
    global DONE
    f=Fn(a);f.dirty=False;f.call=False;f.run();DONE=set()
    c=structure(f.out);L=[];pr(c,0,len(c),1,L.append)
    mx=0
    return L
if __name__=='__main__':
    out=open(sys.argv[3],'w')
    fs=[a for a in sorted(calls) if 0x3988<=a<0xa436 or a in(0x3076,)]
    for a in fs:
        L=decomp(a);na=max([int(x) for l in L for x in re.findall(r'\barg(\d+)',l)]+[0])
        out.write('\n%s(%s)   // %04X\n{\n'%(fn(a),', '.join('arg%d'%i for i in range(1,na+1)),a)+'\n'.join(L)+'\n}\n')
