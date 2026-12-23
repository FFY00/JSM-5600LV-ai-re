#!/usr/bin/env python3
"""H8/300 disassembler for H8/338 firmware dumps (register names and vectors are those of the H8/338).
usage: h8dis.py ROM.bin OUT.asm [extra_entry_hex ...]
Recursive descent from the vector table, then from every pointer-like/prologue gap."""
import sys,struct
REG={0x88:'SMR1',0x89:'BRR1',0x8A:'SCR1',0x8B:'TDR1',0x8C:'SSR1',0x8D:'RDR1',0x90:'FRT_TIER',0x91:'FRT_TCSR',0x92:'FRCH',0x93:'FRCL',0x94:'OCRH',0x95:'OCRL',0x96:'FRT_TCR',0x97:'FRT_TOCR',0xA8:'DADR0',0xA9:'DADR1',0xAA:'DACR',0xAC:'P1PCR',0xAD:'P2PCR',0xAE:'P3PCR',0xB0:'P1DDR',0xB1:'P2DDR',0xB2:'P1DR',0xB3:'P2DR',0xB4:'P3DDR',0xB5:'P4DDR',0xB6:'P3DR',0xB7:'P4DR',0xB8:'P5DDR',0xB9:'P6DDR',0xBA:'P5DR',0xBB:'P6DR',0xBD:'P8DDR',0xBE:'P7DR',0xBF:'P8DR',0xC0:'P9DDR',0xC1:'P9DR',0xC3:'STCR',0xC4:'SYSCR',0xC5:'MDCR',0xC6:'ISCR',0xC7:'IER',0xC8:'TMR0_TCR',0xC9:'TMR0_TCSR',0xCA:'TMR0_TCORA',0xCB:'TMR0_TCORB',0xCC:'TMR0_TCNT',0xD0:'TMR1_TCR',0xD1:'TMR1_TCSR',0xD2:'TMR1_TCORA',0xD3:'TMR1_TCORB',0xD4:'TMR1_TCNT',0xD8:'SMR0',0xD9:'BRR0',0xDA:'SCR0',0xDB:'TDR0',0xDC:'SSR0',0xDD:'RDR0',0xE0:'ADDRA',0xE2:'ADDRB',0xE4:'ADDRC',0xE6:'ADDRD',0xE8:'ADCSR',0xEA:'ADCR'}
VEC={0:'RESET',3:'NMI',4:'IRQ0',5:'IRQ1',6:'IRQ2',7:'IRQ3',8:'IRQ4',9:'IRQ5',10:'IRQ6',11:'IRQ7',12:'ICIA',13:'ICIB',14:'ICIC',15:'ICID',16:'OCIA',17:'OCIB',18:'FOVI',19:'CMI0A',20:'CMI0B',21:'OVI0',22:'CMI1A',23:'CMI1B',24:'OVI1',27:'ERI0',28:'RXI0',29:'TXI0',30:'TEI0',31:'ERI1',32:'RXI1',33:'TXI1',34:'TEI1',35:'ADI'}
CC='bra brn bhi bls bcc bcs bne beq bvc bvs bpl bmi bge blt bgt ble'.split()
def rb(n): return 'r%d%s'%(n&7,'hl'[n>>3])
def rw(n): return 'r%d'%(n&7)
def ad(a): return REG[a&255] if a>=0xFF88 and (a&255) in REG else 'h%04x'%a
def dec(m,a):
    """-> (length,text,flow,target); flow in '', 'jmp','cond','call','ret','bad'"""
    b0,b1=m[a],m[a+1]; w=m[a+2]<<8|m[a+3] if a+3<len(m) else 0
    h,l=b1>>4,b1&15; hi=b0>>4
    R=lambda n,t,f='',g=None:(n,t,f,g)
    bad=R(2,'.word h%02x%02x'%(b0,b1),'bad')
    if hi==2: return R(2,'mov.b @%s,%s'%(ad(0xff00|b1),rb(b0&15)))
    if hi==3: return R(2,'mov.b %s,@%s'%(rb(b0&15),ad(0xff00|b1)))
    if hi==4:
        t=(a+2+(b1-256 if b1>127 else b1))&0xffff
        return R(2,'%s h%04x'%(CC[b0&15],t),'jmp' if b0==0x40 else 'cond',t)
    if hi>=8:
        return R(2,'%s #h%02x,%s'%(['add.b','addx','cmp.b','subx','or','xor','and','mov.b'][hi-8],b1,rb(b0&15)))
    if b0==0: return R(2,'nop') if b1==0 else bad
    if b0==1: return R(2,'sleep') if b1==0x80 else bad
    if b0==2: return R(2,'stc ccr,%s'%rb(l))
    if b0==3: return R(2,'ldc %s,ccr'%rb(l))
    if b0 in(4,5,6,7): return R(2,'%s #h%02x,ccr'%({4:'orc',5:'xorc',6:'andc',7:'ldc'}[b0],b1))
    two={8:'add.b',0xc:'mov.b',0xe:'addx',0x14:'or',0x15:'xor',0x16:'and',0x18:'sub.b',0x1c:'cmp.b',0x1e:'subx'}
    if b0 in two: return R(2,'%s %s,%s'%(two[b0],rb(h),rb(l)))
    tw={9:'add.w',0xd:'mov.w',0x19:'sub.w',0x1d:'cmp.w'}
    if b0 in tw: return R(2,'%s %s,%s'%(tw[b0],rw(h),rw(l))) if h<8 and l<8 else bad
    if b0 in(0xa,0x1a,0xf,0x1f): return R(2,'%s %s'%({10:'inc',26:'dec',15:'daa',31:'das'}[b0],rb(l))) if h==0 else bad
    if b0 in(0xb,0x1b): return R(2,'%s #%d,%s'%('adds' if b0==0xb else 'subs',2 if h else 1,rw(l))) if h in(0,8) and l<8 else bad
    if 0x10<=b0<=0x13 or b0==0x17:
        n={0x10:('shll','shal'),0x11:('shlr','shar'),0x12:('rotxl','rotl'),0x13:('rotxr','rotr'),0x17:('not','neg')}[b0]
        return R(2,'%s %s'%(n[h>>3],rb(l))) if h in(0,8) else bad
    if b0 in(0x50,0x51): return R(2,'%s %s,%s'%('mulxu' if b0==0x50 else 'divxu',rb(h),rw(l)))
    if b0==0x54: return R(2,'rts','ret') if b1==0x70 else bad
    if b0==0x56: return R(2,'rte','ret') if b1==0x70 else bad
    if b0==0x55:
        t=(a+2+(b1-256 if b1>127 else b1))&0xffff; return R(2,'bsr h%04x'%t,'call',t)
    if b0==0x59: return R(2,'jmp @%s'%rw(h),'ret')
    if b0==0x5a: return R(4,'jmp @h%04x'%w,'jmp',w)
    if b0==0x5b: return R(2,'jmp @@h%02x'%b1,'ret')
    if b0==0x5d: return R(2,'jsr @%s'%rw(h),'icall')
    if b0==0x5e: return R(4,'jsr @h%04x'%w,'call',w)
    if b0==0x5f: return R(2,'jsr @@h%02x'%b1,'icall')
    bn=('bset','bnot','bclr','btst')
    if 0x60<=b0<=0x63: return R(2,'%s %s,%s'%(bn[b0&3],rb(h),rb(l)))
    def bitop(c,b,o):
        i=b>>7; n=(b>>4)&7
        if 0x60<=c<=0x63: return '%s %s,%s'%(bn[c&3],rb(b>>4),o)
        if 0x70<=c<=0x73 and not i: return '%s #%d,%s'%(bn[c&3],n,o)
        t={0x67:('bst','bist'),0x74:('bor','bior'),0x75:('bxor','bixor'),0x76:('band','biand'),0x77:('bld','bild')}.get(c)
        return '%s #%d,%s'%(t[i],n,o) if t else None
    if b0==0x67 or 0x70<=b0<=0x77:
        t=bitop(b0,b1,rb(l)); return R(2,t) if t else bad
    if b0 in(0x68,0x69,0x6c,0x6d,0x6e,0x6f):
        W=b0&1; r=rw(l) if W else rb(l); s='mov.w' if W else 'mov.b'; e=rw(h)
        if b0<0x6a: o='@'+e; n=2
        elif b0<0x6e:
            n=2; o=('@-'+e) if h>7 else '@'+e+'+'
        else: n=4; o='@(h%04x,%s)'%(w,e)
        return R(n,'%s %s,%s'%((s,r,o) if h>7 else (s,o,r)))
    if b0 in(0x6a,0x6b):
        W=b0&1; r=rw(l) if W else rb(l); s='mov.w' if W else 'mov.b'
        if h not in(0,8): return bad
        return R(4,'%s %s,@%s'%(s,r,ad(w)) if h else '%s @%s,%s'%(s,ad(w),r))
    if b0==0x79: return R(4,'mov.w #h%04x,%s'%(w,rw(l))) if h==0 and l<8 else bad
    if b0==0x7b: return R(4,'eepmov')
    if 0x7c<=b0<=0x7f:
        o='@%s'%rw(h) if b0<0x7e else '@'+ad(0xff00|b1)
        t=bitop(m[a+2],m[a+3],o); return R(4,t) if t else bad
    return bad
ROM=0xC000   # on-chip ROM of the H8/338; the rest of a 128 KB dump is filler
def analyse(m,extra=(),limit=None):
    limit=limit or len(m)-4
    ins={}; calls={}; ent={}
    for v,n in VEC.items():
        t=m[2*v]<<8|m[2*v+1]
        if t!=0xffff and t: ent.setdefault(t,'vec_'+n)
    todo=list(ent)+list(extra); 
    for e in extra: ent.setdefault(e,'sub_%04x'%e)
    lab=set()
    def run(todo):
        while todo:
            a=todo.pop()
            while a not in ins and a<limit:
                n,t,f,g=dec(m,a); ins[a]=(n,t,f,g)
                if f=='call': calls.setdefault(g,[]).append(a); ent.setdefault(g,'sub_%04x'%g); todo.append(g)
                elif f=='cond' or f=='jmp': lab.add(g); todo.append(g)
                if f in('jmp','ret','bad'): break
                a+=n
    run(todo); return ins,calls,ent,lab
def entries(m):
    """routines reached only through pointers (standard prologue) and jump tables"""
    ex=set()
    for i in range(4,len(m)-4,2):
        if m[i:i+4]==bytes.fromhex('6df06df1'): ex.add(i)
        if m[i]==0x59 and m[i-4]==0x6f:
            t=m[i-2]<<8|m[i-1]; k=[]; a=t
            if t>=len(m)-4: continue
            while a<len(m)-4 and not(k and a>=min(k)) and 0x100<(m[a]<<8|m[a+1])<len(m)-4 and not m[a+1]&1: k.append(m[a]<<8|m[a+1]); a+=2
            ex.update(k)
    return sorted(ex)
if __name__=='__main__':
    m=open(sys.argv[1],'rb').read()[:ROM]
    ins,calls,ent,lab=analyse(m,entries(m)+[int(x,16) for x in sys.argv[3:]])
    out=open(sys.argv[2],'w'); a=0; gaps=[]
    end=max(ins)+8
    while a<end:
        if a in ins:
            if a in ent: out.write('\n; ==== %s  called from: %s\n'%(ent[a],' '.join('%04x'%x for x in calls.get(a,[]))))
            n,t,f,g=ins[a]
            out.write('%s%04x: %-12s %s\n'%('*' if a in lab else ' ',a,m[a:a+n].hex(),t)); a+=n
        else:
            s=a
            while a<end and a not in ins: a+=1
            gaps.append((s,a))
            for i in range(s,a,16): out.write('.data %04x: %s\n'%(i,m[i:min(i+16,a)].hex(' ')))
    print(len(ins),'instructions',len(ent),'routines','bad:',[hex(k) for k,v in ins.items() if v[2]=='bad'][:20])
    print('gaps',[(hex(s),hex(e),e-s) for s,e in gaps if e-s>2])
