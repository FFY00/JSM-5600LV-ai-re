/* JSM-5600 LV board (FP) and a simple model of the needle valve, gauge and chamber, on the H8/338
   core in ../../../../Tools. Build: gcc -O2 -shared -fPIC -o lv_board.so lv_board.c -lm ; driven by lv_sim.py.
   Adapted from Boards/FP-low-vacuum/LV-V1.04/tools: same model, V1.07 addresses.

   REAL: the firmware. FROM THE SCHEMATIC (sheet 60): servo law, limit window, vent comparator,
   the LIMIT flip-flop, the scaling of the four A/D inputs. INVENTED: how fast the needle moves and the
   chamber responds, and how far the real pressure curve is from the one in the ROM (gain, tau).

   The core only knows timer modes used by EVAC, so TMR0 and TMR1 are done here as this firmware
   sets them: cleared on compare B (FF, 256 counts), phi/1024 and phi/64. */
#include <math.h>
#include "../../../../Tools/h8338.h"
typedef struct {
  double needle;               /* needle position in DAC codes, 0-255 */
  double slew;                 /* needle speed, codes/s */
  double p,tau,gain;           /* chamber Pa, time constant s, pressure = gain * ROM curve */
  double leak;                 /* Pa added whatever the needle does */
  int vv2;                     /* 1 = air inlet VV2 open */
  int evac;                    /* 1 = chamber being pumped (LV EVAC); 0 = pressure follows vent */
  int vented;                  /* 1 = gauge above 4.125 V */
  int amp_dead;                /* motor amplifier output stuck: MOTOR reads this code if not 0 */
  int stuck;                   /* needle jammed */
  int trip;                    /* 1 = pulse the cut-off once, position signal still good */
  int valve_force,pir_force;   /* -1 or A/D code */
  int relay;                   /* flip-flop: 1 = motor connected, LIMIT high */
  int dac,dacb;                /* AD7528 latches */
} Lv;
Lv P;
static double tnext; static u64 n0,n1;
static int tab(int t,int i){return M[t+2*i]<<8|M[t+2*i+1];}   /* ROM tables: 3E44 gauge code to Pa, 4044 needle code to Pa */
static double curve(double c){ int i=c<0?0:c>254?254:(int)c; double f=c-i,a=tab(0x4044,i),b=tab(0x4044,i+1); if(f<0)f=0;if(f>1)f=1; return a+(b-a)*f; }
static int gauge(double p){ int i; for(i=0;i<255;i++) if(tab(0x3e44,i)>=p-0.5) break; return i; }
static double valve_v(void){ return P.valve_force>=0?P.valve_force/51.2:0.25+4.425*P.needle/256; }   /* TP2 */
static int limit_hit(void){ double v=valve_v(); return v<0.148||v>4.8; }                              /* upper level set by VR2, 3.5-5.4 V */
static int was_out;   /* C31 couples the comparators to the flip-flop, so only ENTERING the limit trips it */
static int clamp(double x){int i=(int)(x+0.5);return i<0?0:i>255?255:i;}
static int board_adc(int ch){ switch(ch){
  case 0:return P.pir_force>=0?P.pir_force:gauge(P.p);
  case 1:return clamp(valve_v()*51.2);
  case 3:return P.vented?2:250; } return 0; }
static int motor_adc(void){ if(P.amp_dead) return P.amp_dead; double e=(P.dac-P.needle)*3.46; /* R26/R23 = 88.5, 39 mV per code */ if(e>10)e=10; if(e<-10)e=-10; return clamp((2.49+0.208*e)*51.2); }
static void relay(int on){ if(on!=P.relay){ P.relay=on; lg(2,on,0); if(!on&&(M[0xFFC7]&1)) M[0xFFC5]|=1; } }  /* LIMIT falling = IRQ0; pending bit kept at unused FFC5 */
static u8 board_read(u16 a,u8 v){ if(a==0xFFBB) return (v&0x7f)|(P.relay?0x80:0); return v; }
static void board_write(u16 a,u8 v){
  if(a==0xFFBB){                                  /* P6: 0 A0, 3 CS, 4 WE, 5 CLR, 6 PRESET (active low) */
    if(!(v&0x18)){ if(v&1){P.dacb=M[0xFFB7];} else if(P.dac!=M[0xFFB7]){P.dac=M[0xFFB7];lg(1,P.dac,0);} }
    if(!(v&0x40)&&(v&0x20)) relay(1); else if(!(v&0x20)&&(v&0x40)) relay(0);
  }
  switch(a){ case 0xF847: case 0xF848: case 0xF849: case 0xF84B: case 0xF84C: case 0xF84D: case 0xF84E: case 0xF84F: case 0xF853: case 0xF792: case 0xF8BB: case 0xF8BC: if(M[a]!=v)lg(5,a,v); }
}
static void board_step(void){}
static void board_time(void){
  /* timers */
  u64 t=cyc/(1024*256),u=cyc/(64*256);
  t0base=cyc;   /* keeps the core's own TMR0 compare A, which would tick every 241 counts, from firing */
  if(t!=n0){ n0=t; M[0xFFC9]|=0xC0; }
  if(u!=n1){ n1=u; M[0xFFD1]|=0xC0; }
  if(!I_){ if((M[0xFFC5]&1)&&(M[0xFFC7]&1)){M[0xFFC5]&=~1;irq(4);}
    else if((M[0xFFC8]&0x80)&&(M[0xFFC9]&0x80))irq(20);
    else if((M[0xFFD0]&0x80)&&(M[0xFFD1]&0x80))irq(23); }
  /* single conversion of AN4 (motor) goes to ADDRA; the core fills AN0-3 on every scan */
  if((M[0xFFE8]&0x17)==4) M[0xFFE0]=motor_adc();
  if(now()>=tnext){ const double dt=0.005; tnext+=dt;
    if(P.relay&&!P.stuck){ double d=P.dac-P.needle,m=P.slew*dt; P.needle+=d>m?m:d<-m?-m:d; }
    { int o=limit_hit(); if((o&&!was_out)||P.trip) relay(0); was_out=o; P.trip=0; }
    double tgt=P.vented?1e5:P.evac?(P.vv2?P.gain*curve(P.needle):1)+P.leak:1;
    P.p+=(tgt-P.p)*(1-exp(-dt/P.tau)); if(P.vented)P.p=1e5; }
}
static void board_reset(void){ tnext=0;n0=n1=0;was_out=0;
  P=(Lv){.needle=40,.slew=60,.p=1,.tau=4,.gain=1,.vv2=1,.valve_force=-1,.pir_force=-1}; }
