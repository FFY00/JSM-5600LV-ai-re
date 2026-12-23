/* JSM-5600 EVAC board (FH) and a simple model of the vacuum plant, on the H8/338 core in ../../../../Tools.
   Build: gcc -O2 -shared -fPIC -o evac_board.so evac_board.c -lm ; driven by evac_sim.py.
   The PLANT (pressures, pump speeds, piston delays) is INVENTED so the firmware has something to
   react to. Only firmware decisions and firmware timing are evidence; plant timing is not. */
#include <math.h>
#include "../../../../Tools/h8338.h"
/* ---- plant, all settable from Python ---- */
typedef struct {
  double pir,setl,seth;            /* Pirani volts, comparator set points */
  double t_open,rough,hv;          /* tau s for venting, roughing plateau V, HV plateau V */
  double tau_rough,tau_hv;
  double t_heat;                   /* s until DP thermostat trips hot */
  double v4pos,vv1pos,piston;      /* 0 closed..1 open, stroke s */
  int dip;                         /* raw P3 for CS0, 0 = ON */
  int sw;                          /* bits: 0 EVAC 1 VENT 2 LOCK 3 LV 4 ALS pressed */
  int cw_ok,dp_force,rp1,rp2,lvfit;/* dp_force -1 auto,0 cold,1 hot */
  int mon_stuck;                   /* bit per monitor forced to read OFF: V1 V2 V3 V6 V7 FT1 VV2 VV3 VV4 V5 V8 VV5 */
  int mon_on;                      /* same bits forced to read ON */
  int v4_stuck,vv1_stuck;          /* -1 free, 0 stuck closed, 1 stuck open */
  int leak;                        /* 1: gross leak, cannot reach SET-L ; 2: cannot reach SET-H */
  int pir_force;                   /* -1 or ADC code */
  int ctrl24;
  int nc_only;                     /* bit0: V4, bit1: VV1 limit switch is two-wire (NO contact unconnected); bit2/bit3: V4/VV1 switch cable unplugged */
} Plant;
Plant P;
static double tnext_plant;
static int coil(int port,int bit){return P.ctrl24 && !(M[0xFFB2+port]>>bit&1);}
static u8 mon(int idx,int on){ if(P.mon_stuck>>idx&1)on=0; if(P.mon_on>>idx&1)on=1; return on?0:1; }
static u8 p3(void){ int cs=M[0xFFC1]&7,v=0xff;
  int s=P.sw;
  if(cs==0) return P.dip;
  if(cs==1){ double t=now(); int hot=P.dp_force<0? t>P.t_heat : P.dp_force;
    v=(P.pir>P.seth?0:0x80)|(P.pir>P.setl?0:0x40)|((s&1)?0:0x20)|((s&2)?0:0x10);
    v|=((P.v4pos>0.95&&!(P.nc_only&4))?0:8)|((P.v4pos<0.05&&!(P.nc_only&5))?0:4)|(P.cw_ok?0:2)|(hot?1:0); 
    return v; }
  if(cs==2){ v=((s&4)?0:0x80)|mon(10,P.ctrl24)<<6|mon(4,coil(0,4))<<5|mon(3,coil(0,3))<<4|mon(9,P.ctrl24)<<3|mon(2,coil(0,2))<<2|mon(1,coil(0,1))<<1|mon(0,coil(0,0)); return v; }
  if(cs==3){ int f=P.lvfit;
    v=mon(11,f&&P.ctrl24)<<7|((s&8)?0:0x40)|((f&&P.vv1pos>0.95&&!(P.nc_only&8))?0:0x20)|((f&&P.vv1pos<0.05&&!(P.nc_only&10))?0:0x10);
    v|=mon(8,f&&coil(1,3))<<3|mon(7,f&&coil(1,2))<<2|mon(6,f&&coil(1,1))<<1|mon(5,f&&coil(1,0)); return v; }
  if(cs==4) return 0xff&~((s&16)?0x40:0)&~8;
  return 0xff; }
static u8 board_read(u16 a,u8 v){
  if(a==0xFFB6) return p3();
  if(a==0xFFB7) return (v&0xf0)|(P.rp1?0:1)|(P.rp2?0:2)|0xc;
  return v; }
static void board_write(u16 a,u8 v){
  switch(a){
   case 0xFFB2: if(M[a]!=v)lg(1,M[a],v); break;
   case 0xFFB3: if((M[a]^v)&0x3f)lg(2,M[a],v); break;
   case 0xFFBF: if(M[a]!=v)lg(3,M[a],v); break;
   case 0xFFC1: if((M[a]^v)&0xb8)lg(4,M[a],v); break;
   case 0xF81A: case 0xF81B: case 0xF832: case 0xF833: case 0xF81F: case 0xF820: case 0xF821: case 0xF822: case 0xF823:case 0xF824:case 0xF826: case 0xF817:
     if(M[a]!=v)lg(5,a,v); break;
  } }
/* 7D9C is the routine that sends a word to the host; r6 = the word */
static void board_step(void){ if(pc==0x7d9c&&(M[0]<<8|M[1])==0x15e)lg(6,R[6],1); }
static int adcv(double v){int x=(int)(v/5*256); return x<0?0:x>255?255:x;}
static int board_adc(int ch){ switch(ch){case 0:return P.pir_force>=0?P.pir_force:adcv(P.pir);case 1:return adcv(P.setl);case 2:return adcv(P.seth);} return 0; }
static void plant(double dt){
  P.ctrl24 = M[0xFFBF]&1 && !(M[0xFFBF]&2) ? P.cw_ok : ((M[0xFFBF]&3)==3||(M[0xFFBF]&3)==0? P.ctrl24&&P.cw_ok : 0);
  int v1=coil(0,0),v2=coil(0,1),v3=coil(0,2),v6=coil(0,3),v7=coil(0,4),vv4=coil(1,3);
  double s=dt/P.piston; int t4=P.v4_stuck<0?v7:P.v4_stuck,t1=P.vv1_stuck<0?vv4:P.vv1_stuck;
  P.v4pos+=t4?s:-s; if(P.v4pos<0)P.v4pos=0;if(P.v4pos>1)P.v4pos=1;
  P.vv1pos+=t1?s:-s; if(P.vv1pos<0)P.vv1pos=0;if(P.vv1pos>1)P.vv1pos=1;
  double tgt=P.pir,tau=1e9;
  if(v6&&v2){tgt=0.4;tau=P.t_open;} else if(v2&&v3){tgt=P.rough;tau=P.tau_rough;} else if(P.v4pos>0.5){tgt=P.hv;tau=P.tau_hv;}
  if(P.leak==1&&tgt>P.setl-0.2)tgt=P.setl-0.2; if(P.leak==2&&tgt>P.seth-0.1)tgt=P.seth-0.1;
  P.pir+=(tgt-P.pir)*(1-exp(-dt/tau)); (void)v1; }
static void board_time(void){ const double pdt=0.01; if(now()>=tnext_plant){plant(pdt);tnext_plant+=pdt;} }
static void board_reset(void){ tnext_plant=0;
  P=(Plant){.pir=0.4,.setl=2.1,.seth=2.9,.t_open=5,.rough=2.6,.hv=3.5,.tau_rough=30,.tau_hv=20,.t_heat=900,.piston=1,.dip=0xff,.cw_ok=1,.dp_force=-1,.rp1=1,.rp2=1,.v4_stuck=-1,.vv1_stuck=-1,.pir_force=-1};}
