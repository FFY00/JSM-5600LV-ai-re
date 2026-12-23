/* Model of the stage boards EF and EH around the 6809 core, to run firmware JV4.01. stage_sim.py builds it.
   Axis 0 = X, 1 = Y, 2 = Z or R. Positions are encoder counts.
   INVENTED, not known: clock, switches 200 counts before a hard end, speed of Z and R (taken as the same counts/s as X and Y).
   CALCULATED from the firmware (91EB): X and Y speed and the steps between their ranges, if its speed unit is mm/s.
   The encoder scale and the direction of each axis come from the firmware. */
#include <string.h>
static unsigned char M[65536];
#include "m6809.h"      /* Output/Tools */
double HZ=2000000.0;                   /* bus clock: assumed */
double cnt[3],lo[3]={-1e12,-1e12,-1e12},hi[3]={1e12,1e12,1e12},gain[3]={12,12,12}; /* counts, switch positions, counts/s per DAC step at full range */
int fitted=3,rjump=0,stuck[3],mag=0xff,keyrow=0; static int dac[3],ctl; unsigned char rx[65536],tx[262144]; int rxn,rxi,txn; static unsigned long long rxt,last;
static int rdr,rdrf,dtr; int wild; unsigned short wildpc,wildad; double txtime[262144];
static double basec[3];
static int limits(void){int v=0;for(int i=0;i<3;i++){if(i==2&&(fitted<3))continue;if(i==2&&rjump)continue;if(cnt[i]<=lo[i])v|=1<<(2*i);if(cnt[i]>=hi[i])v|=2<<(2*i);}
 if(fitted==3){v|=128;if(rjump)v|=48;}return v;}
static const double rf[4]={1,100/460.,100/2100.,.01};   /* speed range bits 6-5: 0 = fastest; steps from the firmware, 91EB */
static void motion(void){double dt=(R.cyc-last)/HZ;last=R.cyc;if(!(ctl&16))return;for(int i=0;i<3;i++){double v=dac[i]*gain[i]*rf[(ctl>>5)&3]*((ctl>>i&1)?1:-1)*dt;
 if(i==2)v=dac[i]*gain[i]*((ctl>>2&1)?1:-1)*dt;
 if(stuck[i])v=0;cnt[i]+=v;double m=200;if(cnt[i]>hi[i]+m)cnt[i]=hi[i]+m;if(cnt[i]<lo[i]-m)cnt[i]=lo[i]-m;}}
static int enc(int i){long c=(long)__builtin_floor(cnt[i]-basec[i]);return c&0xfff;}
static u8 rd(u16 a){
 if(a>=0x3000)return M[a]; if(a>=0x1000)return M[a];
 motion();
 switch(a){case 0x200:rdrf=0;return rdr;case 0x201:return 0x10|(rdrf?8:0);case 0x800:return 0;case 0xa00:return keyrow;case 0xc00:return 0;
 case 0xe00:return limits();case 0xe02:return enc(0)>>8;case 0xe03:return enc(0);case 0xe04:return enc(1)>>8;case 0xe05:return enc(1);
 case 0xe0a:return enc(2)>>8;case 0xe0b:return enc(2);case 0xe0c:return mag;case 0xe10:return 0;}
 wild++;wildad=a;wildpc=R.pc;return 0xff;}
static void wr(u16 a,u8 v){if(a>=0x3000){wild++;wildad=a;wildpc=R.pc;return;}if(a>=0x1000){M[a]=v;return;}motion();
 switch(a){case 0x200:tx[txn]=v;txtime[txn++]=R.cyc/HZ;return;case 0x201:case 0x202:case 0x203:case 0x800:case 0xa00:case 0:case 1:return;
 case 0xe06:dac[0]=v;return;case 0xe07:dac[1]=v;return;case 0xe08:dac[2]=v;return;case 0xe09:case 0xe18:case 0xe1e:return;
 case 0xe0e:if(!(v&128)||!(ctl&128))for(int i=0;i<3;i++)basec[i]=cnt[i];ctl=v;return;}
 wild++;wildad=a;wildpc=R.pc;}
void boot(unsigned char*rom,int fill){memset(M,fill,65536);memcpy(M+0x3000,rom+0x3000,0xd000);dac[0]=dac[1]=dac[2]=0;ctl=0;rxn=rxi=txn=0;rdrf=0;last=0;rxt=0;wild=0;reset6809();}
void reboot(void){dac[0]=dac[1]=dac[2]=0;ctl=0;rxn=rxi=0;rdrf=0;last=0;rxt=0;reset6809();}
void send(unsigned char*p,int n){if(rxi==rxn){rxi=rxn=0;}memcpy(rx+rxn,p,n);rxn+=n;}
int run(double sec){unsigned long long e=R.cyc+(unsigned long long)(sec*HZ);while(R.cyc<e){
  if(rxi<rxn&&!rdrf&&R.cyc>=rxt){rdr=rx[rxi++];rdrf=1;rxt=R.cyc+(unsigned long long)(HZ*10/19200);}
  if(rdrf&&!(R.cc&F_)&&(M[0x1000]|1))intr(0xfff6,0);
  step6809();if(R.bad)return R.pc;}motion();return 0;}
int peek(int a){return M[a&0xffff];} void poke(int a,int v){M[a]=v;} int pc(void){return R.pc;} double now(void){return R.cyc/HZ;} int control(void){return ctl;} int dacv(int i){return dac[i];}
