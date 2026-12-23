#!/usr/bin/env python3
"""Documentation-gap auditor (independent-review thread, 2026-12-23).
For each H8/338 disassembly (listings/*.asm with "==== sub_XXXX" headers), list the
routines whose 4/5-hex start address is never mentioned in any .md of that board, by size.
Caveat: a routine cited only inside a RANGE (e.g. "0278-070D arithmetic library") counts as
uncovered, and the shared ~2.3 KB math library near 0E58/0F0C is one such block. So the
percentages overstate real gaps; use the LARGE individual routines as the signal.
Does not parse the V50/6809 named-label disassemblies (AUTO, FIS, stage) - those are already
routine-named; see each page's own no-caller counts.
Usage: python3 -I Tools/doc_gap_audit.py Output
"""
import os,re,sys,glob
root=sys.argv[1]
# map each listing .asm to the board dir whose .md files we search for mentions
asms=glob.glob(root+'/Boards/**/*.asm',recursive=True)
hdr=re.compile(r'====\s+(?:sub_)?([0-9a-fA-F]{4,5})\b')
addr=re.compile(r'\b([0-9a-fA-F]{4,5})\b')
for a in sorted(asms):
    boarddir=os.path.dirname(os.path.dirname(a))  # listings/.. = version dir
    verdir=os.path.dirname(os.path.dirname(a))
    # gather routine starts in order of appearance with line positions
    starts=[]
    for line in open(a,encoding='utf-8',errors='replace'):
        m=hdr.search(line)
        if m: starts.append(int(m.group(1),16))
    if len(starts)<5: continue
    starts=sorted(set(starts))
    sizes={starts[i]:starts[i+1]-starts[i] for i in range(len(starts)-1)}
    # mentioned addresses: search all .md under the version dir AND its parent board dir
    mdtext=''
    for md in glob.glob(verdir+'/**/*.md',recursive=True)+glob.glob(os.path.dirname(verdir)+'/*.md'):
        mdtext+=open(md,encoding='utf-8',errors='replace').read().lower()
    mentioned=set(x.lower() for x in addr.findall(mdtext))
    uncovered=[(s,sz) for s,sz in sizes.items() if ('%04x'%s) not in mentioned and ('%05x'%s) not in mentioned]
    tot=sum(sizes.values()); unc=sum(sz for _,sz in uncovered)
    rel=os.path.relpath(a,root)
    print(f"\n== {rel}  routines={len(starts)} spanned≈{tot}B  uncovered={len(uncovered)} ({unc}B, {100*unc//max(tot,1)}%)")
    for s,sz in sorted(uncovered,key=lambda x:-x[1])[:12]:
        print(f"    {s:04X}  {sz:5d} B")
