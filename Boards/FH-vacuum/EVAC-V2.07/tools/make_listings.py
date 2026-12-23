#!/usr/bin/env python3
"""Make the EVAC V2.07 listings. Works for the damaged dump (blocks with A10 set are left out) and for a good one.
usage: make_listings.py DUMP.bin OUT_DIR      writes evac-v207.asm and evac-v207.pseudo.c"""
import sys,os,re
sys.dont_write_bytecode=True
HERE=os.path.dirname(os.path.abspath(__file__)); TOOLS=os.path.join(HERE,'../../../../Tools'); sys.path[:0]=[HERE,TOOLS]
import h8dis as D, check_dump
rom,outdir=sys.argv[1:3]; data,bad,_=check_dump.check(rom)
if bad and bad!=['A10']: sys.exit('this fault is not handled')
half=bad==['A10']
ok=(lambda a:not a&0x400) if half else (lambda a:True)
m=bytes(v if ok(i) else 0x5c for i,v in enumerate(data))      # 5C is not an instruction
GAP=[(b,b+0x400) for b in range(0x400,0xc000,0x800)] if half else []
def follow(m,extra,ins,calls,ent,lab):
    todo=list(extra)
    while todo:
        a=todo.pop()
        while a not in ins and a<len(m)-4 and ok(a):
            n,t,f,g=D.dec(m,a)
            if not ok(a+n-1): break
            ins[a]=(n,t,f,g)
            if f=='call': calls.setdefault(g,[]).append(a); ent.setdefault(g,'sub_%04x'%g); todo.append(g)
            elif f in('cond','jmp'): lab.add(g); todo.append(g)
            if f in('jmp','ret','bad'): break
            a+=n
def analyse(m,extra=(),limit=None):
    ins,calls,ent,lab={},{},{},set()
    for v,n in D.VEC.items():
        t=m[2*v]<<8|m[2*v+1]
        if t not in(0,0xffff): ent.setdefault(t,'vec_'+n)
    for e in extra:
        if ok(e): ent.setdefault(e,'sub_%04x'%e)
    follow(m,list(ent),ins,calls,ent,lab)
    end=0x9ef0
    for s,e in GAP:                                            # code that runs on from a missing block
        if e>=end or e in ins: continue
        best=max((0,2),key=lambda o:score(m,e+o,ins)); lab.add(e+best); follow(m,[e+best],ins,calls,ent,lab)
    tb=tables(m); follow(m,[t for v in tb.values() for t in v[1].values()],ins,calls,ent,lab)
    for v in tb.values(): lab.update(v[1].values())
    skip={a for v in tb.values() for a in range(*v[2])}
    while True:                                                # cases reached only from a missing block: must decode cleanly into known code
        new=[]; prev=False
        for a in range(0x15e,end,2):
            if not ok(a): prev=False; continue
            if a not in ins and a not in skip and (prev or not ok(a-2)) and score(m,a,ins)>1000: new.append(a); break
            prev=(a in ins and a+ins[a][0]==a+2) or (a-2 in ins and ins[a-2][0]==4)
        if not new: break
        lab.update(new); follow(m,new,ins,calls,ent,lab)
    for c in calls.values(): c.sort()
    return ins,calls,ent,lab
def tables(m):
    """compiled switches: list of byte values, then the case addresses in reverse order"""
    r={}
    for a in range(0x15e,0x9ef0,2):
        if m[a:a+2]==b'\x79\x04' and m[a+4:a+6]==b'\x79\x05' and m[a+8:a+10]==b'\x6d\x56' or m[a:a+2]==b'\x79\x04' and m[a+4:a+6]==b'\x79\x05' and m[a+8:a+10]==b'\x6c\x56':
            n=(m[a+2]<<8|m[a+3])//2; t=m[a+6]<<8|m[a+7]
            if ok(t) and ok(t+3*n): r[a]=(t,{m[t+i]:m[t+n+2*(n-1-i)]<<8|m[t+n+2*(n-1-i)+1] for i in range(n)},(t,t+3*n))
    return r
def score(m,a,ins):
    n=0
    while ok(a) and a<len(m)-4:
        L,t,f,g=D.dec(m,a)
        if a in ins: return n+1000
        if f=='bad': return n
        n+=1; a+=L
    return n
D.analyse=analyse
ins,calls,ent,lab=analyse(m,D.entries(m))
os.makedirs(outdir,exist_ok=True); asm=os.path.join(outdir,'evac-v207.asm'); psc=os.path.join(outdir,'evac-v207.pseudo.c')
note='The damaged dump: blocks with address bit A10 set are missing and left out.' if half else 'From a complete dump.'
def gaps(a,b): return [g for g in GAP if a<g[1] and g[0]<b]
with open(asm,'w') as o:
    o.write('; EVAC firmware FH-U16 V2.07. %s\n; Made by tools/make_listings.py. * = jump target.\n'%note)
    a=0; end=0x9f20
    while a<end:
        if not ok(a): o.write('\n; ######## %04x-%04x MISSING ########\n\n'%(a,a+0x3ff)); a+=0x400; continue
        if a in ins:
            if a in ent: o.write('\n; ==== %s  called from: %s\n'%(ent[a],' '.join('%04x'%x for x in calls.get(a,[]))))
            n,t,f,g=ins[a]; o.write('%s%04x: %-12s %s%s\n'%('*' if a in lab else ' ',a,m[a:a+n].hex(),t,'   ; target missing' if g is not None and not ok(g) else '')); a+=n
        else:
            s=a
            while a<end and a not in ins and ok(a): a+=1
            for q,v in tables(m).items():
                if s==v[2][0]: o.write('; switch at %04x: %s\n'%(q,', '.join('%02x -> %04x'%c for c in v[1].items())))
            for i in range(s,a,16): o.write('.data %04x: %s\n'%(i,m[i:min(i+16,a)].hex(' ')))
tmp=os.path.join(outdir,'.blanked.tmp'); open(tmp,'wb').write(m); raw=psc+'.tmp'
sys.argv=['h8pseudo.py',tmp,raw,os.path.join(HERE,'symbols.txt')]
ns={'__name__':'pseudo'}; exec(compile(open(os.path.join(TOOLS,'h8pseudo.py')).read(),'h8pseudo.py','exec'),ns); ns['out'].close()
PIN={'P1DR':'V1 V2 V3 V6 V7 SL1 LMP'.split(),'P2DR':'FT1 VV2 VV3 VV4 VS1 VS2'.split()}     # schematic sheets 44-46
def pin(k):
    n=PIN.get(k[1],[]); i=int(k[2])
    if i>=len(n): return k[0]
    return '%s %s   [%s]'%(n[i],'ON' if (k[3]=='1')==(n[i] in('SL1','LMP')) else 'off',k[0])
last=0
with open(psc,'w') as o:
    o.write('// EVAC firmware FH-U16 V2.07, pseudo-C. %s\n// Made by tools/make_listings.py. A reading aid, not compilable; the .asm file is the authority.\n'%note)
    for l in open(raw):
        k=re.match(r'// ==== ([0-9a-f]{4})|\s+L?([0-9a-f]{4}):',l)
        if k:
            a=int(k[1] or k[2],16)
            for s,e in gaps(last,a):
                if last<=s and a>=e: o.write('// ######## %04x-%04x MISSING ########\n'%(s,e-1))
            last=max(last,a)
        o.write(re.sub(r'(P[128]DR)\.(\d) = ([01])',pin,l))
os.remove(tmp); os.remove(raw)
code=sum(v[0] for v in ins.values()); print(len(ins),'instructions,',code,'bytes;','not reached:',sum(1 for a in range(0x15e,0x9ef2) if ok(a))-code,'bytes')
