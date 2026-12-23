# Speed of vacuum loss that the firmware misses. usage: vacuum_loss_sweep.py TOOLS_DIR ROM ./evac_board.so
import sys; sys.path.insert(0,sys.argv[1]); sys.dont_write_bytecode=True
import evac_sim as e
from concurrent.futures import ProcessPoolExecutor
def job(a):
    T,ph=a; s=e.Sim(open(sys.argv[2],'rb').read(),sys.argv[3],hot=1); s.until(s.ready,300); s.run(1+ph)
    n=max(1,round(T/0.02))
    s.P.tau_hv=s.P.tau_rough=1e9
    v0=s.P.pir
    for i in range(1,n+1): s.P.pir=v0+(0.4-v0)*i/n; s.run(T/n if T else 0.02)
    s.run(20); return T,s.m(0xf833)==6, s.m(0xf821)
if __name__=='__main__':
    js=[(T,ph/10) for T in(0,.25,.5,.75,1,1.5,2,3,4,5) for ph in range(5)]
    r={}
    with ProcessPoolExecutor(12) as x:
        for T,ok,f in x.map(job,js): r.setdefault(T,[]).append('fault06' if ok else 'MISSED(HTflag=%d)'%f)
    for T in r: print(T,'s fall 3.5->0.4 V, SET window crossed in %.2f s'%(T*.8/3.1),r[T])
