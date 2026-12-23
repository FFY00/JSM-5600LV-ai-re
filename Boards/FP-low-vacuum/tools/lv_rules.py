#!/usr/bin/env python3
"""Checks the control rules written in ../code-reference.md against the real programs.
Random situations (goal, pressure now and one step ago, needle position) are put into the board's memory, one control step runs,
and the needle move is compared with the rules below. usage: lv_rules.py [cases per version]"""
import os, random, subprocess, sys, tempfile
from concurrent.futures import ProcessPoolExecutor
import lv_odd
def rule(goal,now,last,rev,ld):
    "needle move by the tables of the code reference. rev = reversals so far, ld = last direction (1 opened, FF closed)"
    band=10 if goal>=140 else 4; change=abs(now-last); lo,hi=goal-band,goal+band
    if change<=(5 if goal>=120 else 2):
        if lo<=now<=hi:
            if change>(5 if goal>=140 else 2): return 0
            top=min(270,goal+1); low=max(7,goal-1)
            m=1 if now<low else -1 if now>top else 0
            return m
        if now<lo: m=(5 if goal-now>10 else 1)+(last<lo); return 1 if ld==0xFF else m
        m=(5 if now-goal>=10 else 2 if now-goal>=8 else 1)+(last>hi); return -1 if ld==1 else -m
    if now<last:
        f=change
        if lo<last<hi and now<lo: return 1 if rev<3 else 0
        if goal>=130: return 1 if f>=20 else 0
        if goal>=60: return 3 if now<130 and f>=35 and now!=goal else 2 if now<80 and f>=20 and now!=goal else 1 if now<goal-2 else 0
        if goal>=30: return 3 if 50<now<80 and f>=20 else 2 if 40<=now<=50 and f>=10 and now!=goal else 1 if now<goal-2 else 0
        return 2 if 15<=now<=20 and f>=4 and now!=goal else 4 if now<10 else 0
    f=change
    if lo<last<hi and now>hi: return -1 if rev<3 else 0
    if goal<20: return -6 if f>=5 else 0
    if goal<50: return -4 if now<35 and f>=15 else -3 if now>=35 and f>=12 else 0
    if goal<130: return -3 if now<50 and f>=20 else -2 if now<100 and f>=15 else 0
    if goal<200: return -1 if now>170 and f>=20 else -2 if now>130 and f>=50 else 0
    return 0
def run(j):
    v,so,seed,n=j; r=random.Random(seed); b=lv_odd.Box(v,so); b.lv(); b.host('71020001'); b.auto(50); b.run(1); t=0x3E44 if b.new else 0x3ADE; pa=lambda g:b.rom[t+2*g]<<8|b.rom[t+2*g+1]; bad=[]
    for i in range(n):
        goal=r.randrange(10,271); near=[g for g in range(256) if abs(pa(g)-goal)<=r.choice([3,14,60,300])] or [100]; g1=r.choice(near); g0=min(255,max(0,g1+r.choice([r.randrange(-3,4),r.randrange(-25,26),r.randrange(-90,91)]))); pos=r.randrange(20,230); rev=r.randrange(5); ld=r.choice([0,1,0xFF])
        b.P.pir_force=g1; b.run(.37)
        for a,x in ((0xF780,rev),(0xF781,ld),(0xF83C,pos),(0xF83D,g0),(0xF840,goal>>8),(0xF841,goal&255),(0xF844,0),(0xF845,0),(0xF849,0),(0xF848,0),(0xF84B,1),(0xF84C,1),(0xF8BE,0),(0xF84F,0)): b.poke(a,x)
        if b.m(0xF83E)!=g1: continue
        b.poke(0xF84A,1); b.run(.04)
        got=b.pos-pos; want=rule(goal,pa(g1),pa(g0),rev,ld)
        if got!=want and len(bad)<6: bad.append('goal %d now %d last %d reversals %d direction %02X: rule %+d, program %+d'%(goal,pa(g1),pa(g0),rev,ld,want,got))
        elif got!=want: bad.append('')
    return v,n,bad
if __name__=='__main__':
    n=int(sys.argv[1]) if len(sys.argv)>1 else 3000; d=tempfile.mkdtemp(prefix='lvrule_'); J=[]
    for v in lv_odd.ROM:
        so=os.path.join(d,v+'.so'); subprocess.run(['gcc','-w','-O2','-shared','-fPIC','-o',so,os.path.join(lv_odd.H,'..','LV-'+v,'tools','lv_board.c'),'-lm'],check=True); J+=[(v,so,s,n//6) for s in range(6)]
    T={}
    with ProcessPoolExecutor(8) as x:
        for v,k,bad in x.map(run,J): a=T.setdefault(v,[0,0]); a[0]+=k; a[1]+=len(bad); [print(v,l) for l in bad[:3] if l]
    for v,(k,b) in T.items(): print(v,'%d situations, %d differ from the rules'%(k,b))
