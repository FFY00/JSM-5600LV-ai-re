#!/usr/bin/env python3
"""Random orders for the LV board and EVAC V2.01 together: do both agree when things have calmed down?
usage: lv_pair_fuzz.py [runs per version [first seed]] | cases [name]
cases: fixed questions instead: count_* (how often VV2 and VV3 switch), 1pa_* and zero_steps (status question while VV2 is closed)"""
import os, random, subprocess, sys, tempfile
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
import lv_odd
ROOT=lv_odd.OUT; EV=os.path.join(ROOT,'Firmware/terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin')
def run(j):
    v,so,eso,seed=j; r=random.Random(seed); m=lv_odd.mod(v); rd=lambda p:open(p,'rb').read(); s=m.Pair(rd(os.path.join(ROOT,'Firmware',lv_odd.ROM[v])),so,rd(EV),eso); k=0 if v=='V1.07' else 2; M=lambda a:s.m(a-k); out=[]
    for ep in range(1):
        h=[]
        for i in range(r.randrange(2,7)):
            c=r.choice(['4401','4400','4401','4400','63FF','press','press','auto','auto1','manual','release','4301','4201'])
            h.append(c)
            if c=='press': s.press()
            elif c=='auto': s.auto(r.choice([10,30,50,100,130]))
            elif c=='auto1': s.auto(1)
            elif c=='manual': s.host('71000000'); s.host('7106%04X'%r.choice([0,0,2,3,60]))
            elif c=='release': s.host('7103')
            else: s.evac(c)
            if os.environ.get('SHOW'): print('%d %s %.0f s %s'%(seed,v,s.now(),c),flush=True)
            s.run(r.choice([.1,.5,2,10,40]))
        s.evac('4201'); h.append('4201'); ok=s.until(s.e.ready,300); s.run(3)
        if not ok: out.append(('EVAC not at HT READY after 300 s',h)); continue
        def state(): return ['LV mode: EVAC %d, LV board %d'%(s.e.m(0xF824),M(0xF847))]*(s.e.m(0xF824)!=M(0xF847))+['VV2 really %s, LV board believes %s'%(('closed','open')[s.P.vv2],('open','closed')[M(0xF84F)])]*(M(0xF847)==1 and s.e.m(0xF824)==1 and s.P.vv2==M(0xF84F))+['suspended at HT READY']*M(0xF848)
        a=state(); s.evac('63FF'); s.run(1); b=state(); h.append('%.0f s'%s.now())
        out+=[('before 63FF: '+x,h) for x in a]+[('AFTER 63FF: '+x,h) for x in b]
    return v,out,s.L.emu_bad() or s.e.L.emu_bad()
N=('FT1','VV2','VV3','VV4')
def case(j):
    v,so,eso,k=j; m=lv_odd.mod(v); rd=lambda p:open(p,'rb').read(); K=0 if v=='V1.07' else 2; ev=[]; last=[None]
    class T(m.Pair):
        def tick(s,dt):
            super().tick(dt); x=s.e.m(0xFFB3)&15
            if last[0] is not None: ev.extend((s.now(),N[i],'off' if x>>i&1 else 'on') for i in range(4) if (x^last[0])>>i&1)
            last[0]=x
    s=T(rd(os.path.join(ROOT,'Firmware',lv_odd.ROM[v])),so,rd(EV),eso); o=[]; ready=lambda lv:s.until(lambda:s.e.m(0xF824)==lv and s.e.ready(),400)
    def seg(w,f): t=s.now(); f(); o.append('%-28s '%w+(', '.join('%s %s %.1f s'%(n,c,q-t) for q,n,c in ev if q>=t) or 'no switching'))
    def st(w): o.append('%-28s VV2 %s, LV board believes %s, needle %d, %.0f Pa'%(w,('closed','open')[s.P.vv2],('open','closed')[s.m(0xF84F-K)],s.m(0xF83C-K),s.P.p))
    pump=lambda:(s.evac('4301'),s.run(90),s.evac('4201'),s.until(s.e.ready,300),s.run(5))
    if k=='count_change': o.append('%-28s '%'power-on to HT READY'+', '.join('%s %s %.1f s'%(n,c,q) for q,n,c in ev)); seg('HV to LV',lambda:(s.press(),ready(1),s.run(5))); seg('LV to HV',lambda:(s.press(),ready(0),s.run(5)))
    if k=='count_regulate': s.to_lv(); seg('30 Pa, 150 s',lambda:(s.auto(30),s.run(150))); seg('100 Pa, 100 s',lambda:(s.auto(100),s.run(100))); seg('1 Pa, after 20 s 30 Pa',lambda:(s.auto(1),s.run(20),s.auto(30),s.run(20)))
    if k=='count_vent_lv': s.to_lv(); seg('vent and pump in LV',pump)
    if k=='count_vent_hv': seg('vent and pump in HV',pump)
    if k.startswith('zero_'):
        s.to_lv(); s.host('71000000'); s.host('71060000'); s.run(15); s.host('711600FF'); s.run(5); st('manual 0, one more step down'); s.evac('63FF'); s.run(1); st('status question 63FF')
        if k=='zero_steps':
            for i in range(20): s.host('71160001'); s.run(.4)
            st('20 steps up')
        if k=='zero_1pa': s.auto(1); s.run(5); st('automatic 1 Pa')
        if k=='zero_again': s.host('71060000'); s.run(3); st('manual 0 again'); s.host('7106000A'); s.run(5); st('manual 10')
        if k=='zero_release': s.host('7103'); s.run(5); st('release 7103')
        if k=='zero_vent': pump(); st('vented and pumped')
        if k=='zero_hv': s.press(); ready(0); s.press(); ready(1); s.run(3); st('HV and back')
        s.auto(30); s.run(45); st('automatic 30 Pa')
        if k=='zero_long': s.run(290); st('335 s'); o.append('LV sent 710A (time limit): %s'%bool(s.got('710A')))
    if k.startswith('1pa_'):
        s.to_lv(); s.auto(1); s.run(8); st('1 Pa'); s.evac('63FF'); s.run(1); st('status question 63FF')
        if k=='1pa_manual': s.host('71000000'); s.host('7106003C'); s.run(20); st('manual position 60')
        elif k=='1pa_release': s.host('7103'); s.run(5); st('release 7103')
        elif k=='1pa_again': s.host('71000000'); s.host('71060000'); s.host('71060000'); s.run(3); s.host('7106000A'); s.run(5); st('manual 0 twice, then 10')
        elif k=='1pa_vent': pump(); st('vented and pumped')
        else: s.auto(30); s.run(60); st('automatic 30 Pa')
    return ['== %s %s'%(v,k)]+o
if __name__=='__main__':
    fixed=sys.argv[1:2]==['cases']; only=fixed and len(sys.argv)>2 and sys.argv[2]; f0=int(sys.argv[2]) if len(sys.argv)>2 and not fixed else 0; n=0 if fixed else int(sys.argv[1]) if len(sys.argv)>1 else 24; d=tempfile.mkdtemp(prefix='lvpair_'); cc=lambda o,c:subprocess.run(['gcc','-w','-O2','-shared','-fPIC','-o',o,c,'-lm'],check=True); e=os.path.join(d,'ev.so'); cc(e,os.path.join(ROOT,'Boards/FH-vacuum/EVAC-V2.01/tools/evac_board.c')); J=[]
    for v in lv_odd.ROM: so=os.path.join(d,v+'.so'); cc(so,os.path.join(lv_odd.H,'..','LV-'+v,'tools','lv_board.c')); J+=[(v,so,e,i+f0) for i in range(n)]
    if fixed:
        J=[(v,os.path.join(d,v+'.so'),e,k) for v in lv_odd.ROM for k in ('count_change','count_regulate','count_vent_lv','count_vent_hv','1pa_manual','1pa_auto','1pa_release','1pa_again','1pa_vent','zero_steps','zero_1pa','zero_again','zero_release','zero_vent','zero_hv','zero_long') if not only or k.startswith(only)]
        with ProcessPoolExecutor(12) as x:
            for o in x.map(case,J): print('\n   '.join(o),flush=True)
        sys.exit()
    c=Counter(); ex={}
    with ProcessPoolExecutor(12) as x:
        for v,o,bad in x.map(run,J):
            if bad: c[v,'UNKNOWN INSTRUCTION']+=1
            for t,h in o: c[v,t]+=1; ex.setdefault((v,t),[]).append(h)
    print('%d runs per version'%n)
    for k,q in sorted(c.items()): print(k[0],'%3d x'%q,k[1],' e.g.',' '.join(min(ex.get(k,[['']]),key=len)))
