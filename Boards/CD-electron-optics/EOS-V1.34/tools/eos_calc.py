#!/usr/bin/env python3
"""Expected DAC codes and test point voltages for the EOS boards (CE, CF, CH, DH). Works with the V1.23 and V1.34 ROM.
usage: eos_calc.py ROM kv=30 [ol=2430] [cl1=800] [afc=2048] [zero=0] [mag=1000] [tiltx=128 shiftx=128 tilty=128 shifty=128]
                   [stigx=2048 stigy=2048] [cont=2127] [bri=1829] [sx=2048 sy=2048] [dfu=255] [hgain=128 vgain=128]
       eos_calc.py ROM tables          the tables printed in 6-formulas-and-voltages.md
Numbers are decimal. zero = OFFSET in ADJUST.INI [OLWD], minus 141. The digital half (codes) copies the program's own integer arithmetic; check_calc.py compares it with the
real program in the emulator. The analogue half (volts) is calculated from the resistors on the schematic sheets. Nothing is measured."""
import struct,sys
def f32(x): return struct.unpack('f',struct.pack('f',x))[0]
def cut(n): k=max(0,n.bit_length()-24); return float(n>>k<<k)                # whole number to float as in the program (07EA): surplus bits are cut off, not rounded
KVLIST=[30-c if c<28 else round(3-(c-27)*.1,1) for c in range(55)]           # kV of each code
class Digital:
    def __init__(s,rom):
        s.r=rom; s.o=rom.find(bytes([18,19,20,22,23,25,27,30,33,35,37,40]))-0xa11c   # the tables are the same in both versions, 0C3E lower in V1.23
        s.w=lambda a: rom[a+s.o]<<8|rom[a+s.o+1]; s.b=lambda a: rom[a+s.o]
    def acc(s,kv): return s.w(0xa13c+2*kv)
    def zone(s,kv,ol):
        if kv<10:
            n=2
            if ol>=2416: n=9 if kv>4 else 3
            if ol>=3130: n=8-kv if kv<=4 else 11 if kv<=6 else 10
            return n
        if kv>=43: return 0 if ol<=2415 else 2 if kv>51 else 3 if kv>48 else 9
        return (1 if kv>25 else 2) if ol<2416 else 12
    def strength(s,kv,ol,afc=2048,zero=0):
        """objective lens strength in units of 1e-7"""
        n=s.zone(kv,ol); c=(ol-zero)+((afc-2048)//24 if afc>2048 else -((2048-afc)//24))
        a=s.w(0xa218+2*n)*(c&0xffff); b=(s.w(0xa232+4*n)<<16|s.w(0xa234+4*n))*100
        return ((a+b) if n==8 else (a-b))&0xffffffff
    def wd(s,kv,ol,afc=2048,zero=0):
        """working distance in 0.1 mm, and the raw value of message 6800"""
        v=int(f32(f32(cut(s.strength(kv,ol,afc,zero))*f32(1e-7))*10000)); i,d=256,128
        while d: i+= d if s.w(0xa31c+2*i)>v&0xffff else -d; d>>=1
        return i+30,v
    def ol_for(s,kv,wd):
        """coarse focus code that command 1F09 chooses for a distance in 0.1 mm (AFC centred, zero 0)"""
        best=None
        for ol in range(1000,4096):
            e=abs(s.wd(kv,ol)[0]-wd)
            if best is None or e<best[0]: best=(e,ol,ol)
            elif e==best[0]: best=(e,best[1],ol)
        return (best[1]+best[2])//2 if best[0]==0 else best[1]
    def magvalue(s,code): return s.b(0xa11c+(code&31))*10**(code>>5)
    def magcode(s,m): return min(range(0x88),key=lambda c:abs(s.magvalue(c)-m)/m if s.b(0xa11c+(c&31)) else 9)
    def mag(s,kv,code,wd,st):
        """used code, magnification, range (0 = x1 .. 3 = x1000), mag DAC, scan correction DAC"""
        mn=18 if wd<110 else 14 if wd<180 else 9 if wd<300 else 5 if wd<450 else 0
        code=max(min(code,0x87),mn); m=s.b(0xa11c+(code&31)); dec=code>>5; g=dec
        while 1:
            d=0xd800//m
            if g<dec: d//=10
            if g>dec: d=d*10&0xffff
            if dec==4: d//=10
            if d<409:
                if g<3: g+=1
                else: g=3; break
            elif d<4095: break
        c=int(f32(f32(s.w(0xa1aa+2*kv)*1950//1000)*f32(cut(st)*f32(1e-7))))&0xffff
        if c>4095: g-=1; c//=10
        if c<192 and g<3: g+=1; c*=10
        if d*c>9242331: g-=1; d//=10
        return code,m*10**dec,g&3,d,c&4095
    def dfu(s,kv,code,wd,amount):
        """dynamic focus DAC and CE latch"""
        dec=code>>5; k=70 if wd<110 else 50 if wd<180 else 35 if wd<300 else 25 if wd<450 else 18
        v=s.acc(kv)*18//s.b(0xa11c+(code&31))*k//18
        if v<255: v*=10; dec+=1
        if v>4095:
            if dec: v//=10; dec-=1
            else: v=4095
        return v*amount//255, dec*4+1 if dec<4 else 0x1f
    def wobbler(s,kv,code):
        a=s.acc(kv)
        return a*50//s.b(0xa11c+(code&31))//10**((code>>5)-2) if code>0x4e else a
    def cl1_contrast(s,cl1):
        """contrast of the built-in table for a CL1 code, and the two scale factors in %"""
        T=lambda i:s.w(0xa0a8+2*i); X=lambda i:s.w(0xa0ce+2*i); r=(T(0),s.b(0xa0f4),s.b(0xa108))
        for i in range(18):
            if X(i)>cl1>=X(i+1): r=(T(i)-(T(i)-T(i+1))*(X(i)-cl1)//(X(i)-X(i+1)),s.b(0xa0f4+i),s.b(0xa108+i))
        return r
# ---------------------------------------------------------------- analogue half: volts from codes, resistors in kilo-ohm
STIG_WD=(60,80,150,200,300,380,480); STIG_KV=(300,250,200,150,100,50,10,5)       # 0.1 mm and 0.1 kV of the table entries
def stig_table(T,kv,wd):
    """stigmator value from the table T[kV zone 0-7][distance 0-6], for a kV code and a working distance in 0.1 mm. The program adds the difference that was set by hand"""
    e=300-10*kv if kv<=0x1a else 57-kv; k=sum(kv>=x for x in (5,10,15,20,25,47)); w=sum(wd>x for x in STIG_WD[1:-1]); a,b=STIG_WD[w:w+2]; top,span=STIG_KV[k],STIG_KV[k]-STIG_KV[k+1]
    x,y=(T[k][i]-int((T[k][i]-T[k+1][i])*(top-e)/span) for i in (w,w+1)); return max(0,min(4095,x-int((x-y)*(a-wd)/(a-b))))
def afc_entry(kv,wd): return (kv>=0x15)+(kv>=0x1b),(wd>=100)+(wd>=260)       # which entry of the 3 x 3 AFC alignment table is used, no interpolation
def acc_ref(n): return 2.5*n/4096                                            # CE TP16
def ce(A,ol=0,fine=0,cl1=0,afc=2048):
    r={'TP16 ACC-REF':A,'TP4 objective':0.9*(A*ol/4096/1.43+A*fine/4096/5880-2.5/1960),'TP3 CL1':A*(cl1/4096/2.35+1/7.42)-2.5/2785,'TP1 CL2':A*6.81/14,'TP14 AFC':A*14.3*(afc/4096/4.99-0.1)}
    r['I objective (A)']=r['TP4 objective']/1.65; r['I CL1 (A)']=r['TP3 CL1']/3.3; r['I CL2 (A)']=r['TP1 CL2']/3.3; r['I AFC (mA)']=r['TP14 AFC']/24*1e3; return r
def gun(A,tx,sx,ty,sy):
    b=lambda n:A*(2*n/256-1); tp7=-b(tx)-.5*b(sx); tp6=-.5*b(sx)-5/7.87*b(tx); tp13=-b(ty)-.5*b(sy); tp12=-.5*b(sy)-5/7.87*b(ty)
    return {'TP7':tp7,'TP6':tp6,'TP13':tp13,'TP12':tp12,'TP11 tilt X':-.442*tp7,'TP8 shift X':-.442*tp6,'TP9 tilt Y':-.442*tp13,'TP10 shift Y':-.442*tp12}
GUN_BLANKED={'TP11 tilt X':-1.105,'TP9 tilt Y':-1.105,'TP8 shift X':.442*2.5*18.9/28.9,'TP10 shift Y':.442*2.5*18.9/28.9}
def stig(n): return 2.5*(1-n/2048)                                           # CE TP17 (DAC B, command 0A) and TP15 (DAC A, command 0B)
def shift(n,A=0,afc=2048,al=128):                                            # CF TP9 (H), TP11 (V)
    v12=A*(afc/4096*10/4.99-1); return -10/2.74*(1.25*(n/2048-1)+v12*(al/128-1))
RF=(219.0,734.6,2210.,2210.); RS=(1/(1/1430+1/1.1),1/(1/1430+1/11),1/(1/1430+1/150),1430.)
def scan(tp5,corr_done,magdac,gain,rng,off=128):
    """CF: volts at TP6 (or TP8), TP3 (or TP4), TP1 (or TP2) and coil current for a voltage at TP5 (or TP7)"""
    t6=-tp5*magdac/4096; t3=15*t6*(1/12.1+gain/256/15.8)+15*2.5*(off/256/232-1/464); t1=t3*(1+RF[rng]/7500); return t6,t3,t1,t1/RS[rng]+t1/(7500+RF[rng])
def cf_gain(rng,gain): return 15*(1/12.1+gain/256/15.8)*(1+RF[rng]/7500)*(1/RS[rng]+1/(7500+RF[rng]))    # A per V at TP6
def v_pos(pos,size,frac=1.): return -10*(-3*pos/4096/4.99-2.5*frac*size/4096/4.22+3/6.04)                 # CH TP9
def dh(cont=0,bri=2048,gain=1024,sha=0,comp=2048): return {'TP2 PMT control':2.7/2.67*4*1.5*cont/4096,'TP9 brightness':18.2*2.7*(bri/4096/10-1/20),'TP10 gain':2.7*gain/4096*.499,'TP8':-2.7*sha/4096,'TP6':-2.7*comp/4096}
def tables(D):
    print('kV | code | ACC DAC | TP16 V | CL2 TP1 V | CL1 TP3 V at 0, 2048, 4095 | AFC TP14 V at 0, 4095')
    for kv in (0,5,10,15,20,25,27,47,52,54):
        n=D.acc(kv); A=acc_ref(n); print('%s | %02X | %d | %.3f | %.3f | %.3f, %.3f, %.3f | %.3f, %.3f'%(KVLIST[kv],kv,n,A,ce(A)['TP1 CL2'],ce(A,cl1=0)['TP3 CL1'],ce(A,cl1=2048)['TP3 CL1'],ce(A,cl1=4095)['TP3 CL1'],ce(A,afc=0)['TP14 AFC'],ce(A,afc=4095)['TP14 AFC']))
    print('\nObjective lens: coarse code / TP4 V / current A, zero 0, AFC 2048')
    for kv in (0,5,10,15,20,25,27,47,54):
        A=acc_ref(D.acc(kv)); print("%s kV |"%KVLIST[kv]," | ".join('%d / %.3f / %.3f'%(o,ce(A,o)['TP4 objective'],ce(A,o)['I objective (A)']) for o in (D.ol_for(kv,w) for w in (80,100,150,200,300,480))))
if __name__=='__main__':
    D=Digital(open(sys.argv[1],'rb').read())
    if sys.argv[2:]==['tables']: tables(D); sys.exit()
    p=dict(kv=30,ol=2430,cl1=800,afc=2048,zero=0,mag=1000,tiltx=128,shiftx=128,tilty=128,shifty=128,stigx=2048,stigy=2048,cont=1821,bri=2048,sx=2048,sy=2048,dfu=255,hgain=128,vgain=128)
    for a in sys.argv[2:]: k,v=a.split('='); assert k in p,k; p[k]=float(v) if k=='kv' else int(v)
    kv=min(range(55),key=lambda c:abs(KVLIST[c]-p['kv'])); n=D.acc(kv); A=acc_ref(n); wd,raw=D.wd(kv,p['ol'],p['afc'],p['zero']); st=D.strength(kv,p['ol'],p['afc'],p['zero'])
    u=D.mag(kv,D.magcode(p['mag']),wd,st)
    print('kV code %02X (%s kV), ACC DAC %d, working distance %.1f mm, message 6800%04X'%(kv,KVLIST[kv],n,wd/10,raw))
    print('magnification x%d, range x%d, mag DAC %d, scan correction DAC %d'%(u[1],10**u[2],u[3],u[4]))
    print('dynamic focus DAC %d, CE latch %02X; wobbler DAC %d'%(*D.dfu(kv,u[0],wd,p['dfu']),D.wobbler(kv,u[0])))
    out=lambda b,d: print(b+': '+', '.join('%s %+.3f'%x for x in d.items()))
    out('CE',ce(A,p['ol'],0,p['cl1'],p['afc'])); out('CE gun',gun(A,p['tiltx'],p['shiftx'],p['tilty'],p['shifty'])); print('CE TP17 (stig X) %+.3f, TP15 (stig Y) %+.3f'%(stig(p['stigx']),stig(p['stigy'])))
    print('CF TP9 (shift X) %+.3f, TP11 (shift Y) %+.3f'%(shift(p['sx']),shift(p['sy'])))
    print('CF coil current per volt at TP5: %.4g A, per volt at TP7: %.4g A'%(cf_gain(u[2],p['hgain'])*u[3]/4096,cf_gain(u[2],p['vgain'])*u[3]/4096)); out('DH',dh(p['cont'],p['bri']))
