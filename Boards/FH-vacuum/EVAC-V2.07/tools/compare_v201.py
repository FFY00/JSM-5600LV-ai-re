#!/usr/bin/env python3
"""Match every readable V2.07 routine to its V2.01 counterpart and show what differs. Jump and call addresses are ignored, constants and RAM are not.
usage: compare_v201.py V207.asm V201.asm OUT.txt      (.asm files from make_listings.py and Tools/h8dis.py)"""
import sys,re,difflib
def load(p):
    """routines; one that runs over a missing block is split there. -> [start, [(address, text)], begins in a gap, ends in a gap]"""
    f=[];cur=None;after=False
    for l in open(p):
        if l.startswith('; ===='): cur=None; continue
        if 'MISSING' in l:
            if cur: cur[3]=True
            cur=None; after=True; continue
        k=re.match(r'[ *]([0-9a-f]{4}): \S+\s+(.*?)(\s+; .*)?$',l)
        if k:
            if cur is None: cur=[int(k[1],16),[],after,False]; f.append(cur)
            after=False; cur[1].append((int(k[1],16),k[2].strip()))
        elif l.startswith('.data') and after: continue
    return f
TABLES={0x897a:0x9ef2,0x8984:0x9efc,0x898e:0x9f06,0x8998:0x9f10,0x89a2:0x9f1a}   # text and tables at the end of the ROM, V2.01 -> V2.07
def norm(t,v201,pair,starts):
    """text without addresses. A routine becomes the address of its V2.07 counterpart, or "?" when that is not known (missing block)"""
    known=set(pair.values())
    def rou(v): return ('R%04x'%pair[v] if v in pair else 'R?') if v201 else ('R%04x'%v if v in known else 'R?')
    if re.match(r'jsr @h',t) and pair: return 'jsr '+rou(int(t[-4:],16))
    if re.match(r'(b..|bra|jmp|jsr|bsr) @?h',t): return re.sub(r'h[0-9a-f]{4}','L',t).replace('jmp @','bra ')
    k=re.match(r'mov\.w #h([0-9a-f]{4}),(r\d)$',t)
    if k and int(k[1],16) in starts: return 'mov.w #%s,%s'%(rou(int(k[1],16)) if pair else 'R',k[2])
    def h(k):
        v=int(k[1],16)
        if v201 and 0xf84e<=v<=0xf8b2: v+=4                       # the serial buffers moved by 4
        if v201: v=TABLES.get(v,v)
        return 'h%04x'%v
    return re.sub(r'h([0-9a-f]{4})',h,t)
def match(A,B,pair):
    sa={f[0] for f in A}; sb={f[0] for f in B}|MISSING_STARTS
    na=[[norm(t,1,pair,sa) for a,t in f[1]] for f in A]; res=[]
    for s,ins,g0,g1 in B:
        nb=[norm(t,0,pair,sb) for a,t in ins]; best=(0,None,None)
        cut=len(nb)*13//10+8                                     # a piece at a missing block is a head or a tail of the old routine
        def edges(x):                                          # differences, without V2.01 code that would sit in a missing block
            d=[list(q) for q in difflib.SequenceMatcher(None,x,nb,autojunk=False).get_opcodes() if q[0]!='equal']
            if g0 and d and d[0][3]==0: d[0][1]=d[0][2] if d[0][4]==0 else max(d[0][1],d[0][2]-(d[0][4]-d[0][3]))
            if g1 and d and d[-1][4]==len(nb): d[-1][2]=d[-1][1]+min(d[-1][2]-d[-1][1],d[-1][4]-d[-1][3])
            return [q for q in d if q[2]>q[1] or q[4]>q[3]]
        for i,x in enumerate(na):
            off=max(0,len(x)-cut) if g0 and not g1 else 0; x=x[off:] if off else x[:cut] if g1 and not g0 else x
            if FORCE.get(s,A[i][0])!=A[i][0]: continue
            if s not in FORCE and difflib.SequenceMatcher(None,x,nb,autojunk=False).quick_ratio()*(len(x)+len(nb))/2/len(nb)<max(.6,best[0]): continue
            d=edges(x); q=1-sum(q[2]-q[1]+q[4]-q[3] for q in d)/(2*len(nb))
            if q>best[0]: best=(q,i,[(a,b+off,c+off,e,f) for a,b,c,e,f in d])
        res.append(best if best[0]>=.6 and len(nb)>8 else (0,None,None))
    return res
# V2.07 start: V2.01 start, where the best match is not the right one (0 = new routine). Checked by reading. Only right for this build.
FORCE={0x2158:0,0x2248:0,0x29ce:0,0x2abe:0,0x3802:0x2fb4,0x4000:0x383c,0x3000:0x28a4,0x5000:0x4178,0x603a:0x4d64,0x6000:0x4c8e,0x9000:0,0x2000:0x1d54,0x2800:0x2332}
MISSING_STARTS=set()
if __name__=='__main__':
    B=load(sys.argv[1]);A=load(sys.argv[2]); o=open(sys.argv[3],'w'); w=lambda s:o.write(s+'\n')
    refs={int(m,16) for m in re.findall(r'jsr @h([0-9a-f]{4})',open(sys.argv[1]).read())}; MISSING_STARTS|=refs
    for f in B:                                                # callbacks handed to a timer or debounce routine are addresses too
        for (a,t),nx in zip(f[1],zip(*[[y for _,y in f[1][n:]]+['']*n for n in (1,2,3,4)])):
            k=re.match(r'mov\.w #h([0-9a-f]{4}),r6$',t)
            if k and any(re.match('jsr @h(048c|02e6|095e|0938)',y) for y in nx) and int(k[1],16)>=0x400: MISSING_STARTS.add(int(k[1],16))
    first=match(A,B,{})                                        # first pass finds the pairs, second pass compares with the calls resolved
    cand={}
    for f,(q,i,d) in zip(B,first):
        if i is not None and not f[2] and q>cand.get(A[i][0],(0,0))[0]: cand[A[i][0]]=(q,f[0])
    res=match(A,B,{a:b for a,(q,b) in cand.items()})
    w('; V2.07 routines against V2.01. "same" = the same instructions, addresses aside. ">" = only in V2.07, "<" = only in V2.01.')
    w('; Parts in missing blocks are not compared. A pairing is the best match found, so read a routine marked DIFFERS before drawing conclusions.')
    from collections import Counter; rows=Counter()
    for (s,ins,g0,g1),(q,i,d) in zip(B,res):
        part=', begins in a missing block' if g0 else ''; part+=', ends in a missing block' if g1 else ''
        if i is None:
            k='too short to compare' if len(ins)<=8 else 'no counterpart in V2.01'; w('\n%04x-%04x  %s, %d instructions%s'%(s,ins[-1][0],k,len(ins),part)); rows[k]+=1; continue
        av=A[i][1]; k='same' if not d else 'DIFFERS'; rows[k]+=1
        w('\n%04x-%04x  <- %04x  %s%s'%(s,ins[-1][0],av[0][0],k,part))
        for _,i1,i2,j1,j2 in d:
            for a,t in av[i1:i2]: w('   < %04x %s'%(a,t))
            for a,t in ins[j1:j2]: w('   > %04x %s'%(a,t))
    print(dict(rows))
