/* Small 6809 core for firmware study. Provide rd() and wr(), then call reset6809() and step6809().
   Cycle counts are the data-sheet values for the common modes; indexed extras are included. */
#include <stdint.h>
typedef uint8_t u8; typedef uint16_t u16; typedef int8_t s8; typedef int16_t s16; typedef uint32_t u32;
static u8 rd(u16 a); static void wr(u16 a,u8 v);
static struct {u8 a,b,dp,cc;u16 x,y,u,s,pc;unsigned long long cyc;int wai,bad;} R;
enum{C_=1,V_=2,Z_=4,N_=8,I_=16,H_=32,F_=64,E_=128};
#define D_ ((u16)(R.a<<8|R.b))
static void setd(u16 v){R.a=v>>8;R.b=(u8)v;}
static u16 rd2(u16 a){u8 h=rd(a);return h<<8|rd(a+1);}
static void wr2(u16 a,u16 v){wr(a,v>>8);wr(a+1,(u8)v);}
static u8 f8(void){return rd(R.pc++);} static u16 f16(void){u16 v=rd2(R.pc);R.pc+=2;return v;}
static void fl(int m,int v){if(v)R.cc|=m;else R.cc&=~m;}
static void nz8(u8 v){fl(N_,v&128);fl(Z_,!v);} static void nz16(u16 v){fl(N_,v&0x8000);fl(Z_,!v);}
static u8 add8(u8 a,u8 b,int c){int r=a+b+c;fl(H_,(a^b^r)&16);fl(V_,(~(a^b)&(a^r))&128);fl(C_,r&256);nz8(r);return r;}
static u8 sub8(u8 a,u8 b,int c){int r=a-b-c;fl(V_,((a^b)&(a^r))&128);fl(C_,r&256);nz8(r);return r;}
static u16 add16(u16 a,u16 b){u32 r=a+b;fl(V_,(~(a^b)&(a^r))&0x8000);fl(C_,r>>16);nz16(r);return r;}
static u16 sub16(u16 a,u16 b){u32 r=(u32)a-b;fl(V_,((a^b)&(a^r))&0x8000);fl(C_,(r>>16)&1);nz16(r);return r;}
static u8 logic(u8 v){fl(V_,0);nz8(v);return v;}
static u16 *ixr(int p){return p==0?&R.x:p==1?&R.y:p==2?&R.u:&R.s;}
static u16 idx(void){u8 p=f8();u16*r=ixr(p>>5&3);u16 e;
 if(!(p&128)){int o=p&31;if(o&16)o-=32;R.cyc+=1;return *r+o;}
 switch(p&15){case 0:e=(*r)++;R.cyc+=2;break;case 1:e=*r;*r+=2;R.cyc+=3;break;case 2:e=--*r;R.cyc+=2;break;case 3:*r-=2;e=*r;R.cyc+=3;break;
 case 4:e=*r;break;case 5:e=*r+(s8)R.b;R.cyc+=1;break;case 6:e=*r+(s8)R.a;R.cyc+=1;break;case 8:{s8 o=f8();e=*r+o;R.cyc+=1;break;}
 case 9:{u16 o=f16();e=*r+o;R.cyc+=4;break;}case 11:e=*r+D_;R.cyc+=4;break;case 12:{s8 o=f8();e=R.pc+o;R.cyc+=1;break;}
 case 13:{u16 o=f16();e=R.pc+o;R.cyc+=5;break;}case 15:e=f16();R.cyc+=2;break;default:e=0;R.bad=1;}
 if(p&16){e=rd2(e);R.cyc+=3;}return e;}
static u16 dir(void){return R.dp<<8|f8();}
static void psh(u16*s,u16 o,u8 m){
#define P2(v){u16 q=(v);*s-=2;wr2(*s,q);R.cyc+=2;}
#define P1(v){u8 q=(v);--*s;wr(*s,q);R.cyc++;}
 if(m&128)P2(R.pc)if(m&64)P2(o)if(m&32)P2(R.y)if(m&16)P2(R.x)if(m&8)P1(R.dp)if(m&4)P1(R.b)if(m&2)P1(R.a)if(m&1)P1(R.cc)}
static void pul(u16*s,u16*o,u8 m){
#define G2(d){u16 q=rd2(*s);*s+=2;d=q;R.cyc+=2;}
#define G1(d){d=rd((*s)++);R.cyc++;}
 if(m&1)G1(R.cc)if(m&2)G1(R.a)if(m&4)G1(R.b)if(m&8)G1(R.dp)if(m&16)G2(R.x)if(m&32)G2(R.y)if(m&64)G2(*o)if(m&128)G2(R.pc)}
static u16 tg(int r){switch(r){case 0:return D_;case 1:return R.x;case 2:return R.y;case 3:return R.u;case 4:return R.s;case 5:return R.pc;
 case 8:return R.a;case 9:return R.b;case 10:return R.cc;case 11:return R.dp;}R.bad=1;return 0;}
static void ts(int r,u16 v){switch(r){case 0:setd(v);break;case 1:R.x=v;break;case 2:R.y=v;break;case 3:R.u=v;break;case 4:R.s=v;break;case 5:R.pc=v;break;
 case 8:R.a=v;break;case 9:R.b=v;break;case 10:R.cc=v;break;case 11:R.dp=v;break;default:R.bad=1;}}
static int cond(int c){int n=!!(R.cc&N_),z=!!(R.cc&Z_),v=!!(R.cc&V_),cy=!!(R.cc&C_),r;
 switch(c>>1){case 0:r=1;break;case 1:r=!(cy|z);break;case 2:r=!cy;break;case 3:r=!z;break;case 4:r=!v;break;case 5:r=!n;break;case 6:r=!(n^v);break;default:r=!(z|(n^v));}
 return (c&1)?!r:r;}
static u8 rmw(int op,u8 v){int c=R.cc&C_;u8 r;switch(op){
 case 0:r=sub8(0,v,0);return r;case 3:r=~v;fl(V_,0);fl(C_,1);nz8(r);return r;case 4:fl(C_,v&1);r=v>>1;nz8(r);return r;
 case 6:fl(C_,v&1);r=v>>1|(c?128:0);nz8(r);return r;case 7:fl(C_,v&1);r=(v>>1)|(v&128);nz8(r);return r;
 case 8:fl(C_,v&128);r=v<<1;fl(V_,(v^r)&128);nz8(r);return r;case 9:fl(C_,v&128);r=v<<1|c;fl(V_,(v^r)&128);nz8(r);return r;
 case 10:r=v-1;fl(V_,v==128);nz8(r);return r;case 12:r=v+1;fl(V_,v==127);nz8(r);return r;case 13:return logic(v);
 case 15:fl(C_,0);return logic(0);}R.bad=1;return v;}
static void alu(int op,u8 v,int b){u8*r=b?&R.b:&R.a;int c=R.cc&C_;switch(op){case 0:*r=sub8(*r,v,0);break;case 1:sub8(*r,v,0);break;case 2:*r=sub8(*r,v,c);break;
 case 4:*r=logic(*r&v);break;case 5:logic(*r&v);break;case 6:*r=logic(v);break;case 8:*r=logic(*r^v);break;case 9:*r=add8(*r,v,c);break;
 case 10:*r=logic(*r|v);break;case 11:*r=add8(*r,v,0);break;default:R.bad=1;}}
static void intr(u16 vec,int full){if(full){R.cc|=E_;psh(&R.s,R.u,0xff);}else{R.cc&=~E_;psh(&R.s,R.u,0x81);}R.cc|=I_;if(vec!=0xfff8)R.cc|=F_;R.pc=rd2(vec);}
static void reset6809(void){R.dp=0;R.cc=I_|F_;R.cyc=0;R.bad=0;R.pc=rd2(0xfffe);}
static void step6809(void){int pg=0;u8 op=f8();while(op==0x10||op==0x11){pg=op;op=f8();R.cyc++;}
 int hi=op>>4,lo=op&15;u16 e;
 if(hi==0||hi==6||hi==7){e=hi==0?dir():hi==6?idx():f16();if(lo==14){R.pc=e;R.cyc+=hi==7?4:3;return;}
  u8 r=rmw(lo,lo==15?0:rd(e));if(lo!=13)wr(e,r);R.cyc+=hi==7?7:6;return;}
 if(hi==4){R.a=rmw(lo,R.a);R.cyc+=2;return;}if(hi==5){R.b=rmw(lo,R.b);R.cyc+=2;return;}
 if(hi==2){if(pg==0x10){u16 o=f16();R.cyc+=5;if(cond(lo)){R.pc+=o;R.cyc++;}}else{s8 o=f8();R.cyc+=3;if(cond(lo))R.pc+=o;}return;}
 if(hi==1){switch(lo){case 2:R.cyc+=2;return;case 3:R.cyc+=4;return;case 6:{u16 o=f16();R.pc+=o;R.cyc+=5;return;}case 7:{u16 o=f16();R.s-=2;wr2(R.s,R.pc);R.pc+=o;R.cyc+=9;return;}
  case 9:{int a=R.a,c=R.cc&C_,k=0;if((a&15)>9||R.cc&H_)k|=6;if(c||a>0x99||((a>>4)>8&&(a&15)>9))k|=0x60;a+=k;fl(C_,c||a>255);R.a=a;nz8(R.a);R.cyc+=2;return;}
  case 10:R.cc|=f8();R.cyc+=3;return;case 12:R.cc&=f8();R.cyc+=3;return;case 13:R.a=R.b&128?255:0;nz16(D_);R.cyc+=2;return;
  case 14:{u8 p=f8();u16 a=tg(p>>4),b=tg(p&15);ts(p>>4,b);ts(p&15,a);R.cyc+=8;return;}case 15:{u8 p=f8();ts(p&15,tg(p>>4));R.cyc+=6;return;}}R.bad=1;return;}
 if(hi==3){switch(lo){case 0:R.x=idx();fl(Z_,!R.x);R.cyc+=4;return;case 1:R.y=idx();fl(Z_,!R.y);R.cyc+=4;return;case 2:R.s=idx();R.cyc+=4;return;case 3:R.u=idx();R.cyc+=4;return;
  case 4:R.cyc+=5;psh(&R.s,R.u,f8());return;case 5:R.cyc+=5;pul(&R.s,&R.u,f8());return;case 6:R.cyc+=5;psh(&R.u,R.s,f8());return;case 7:R.cyc+=5;pul(&R.u,&R.s,f8());return;
  case 9:pul(&R.s,&R.u,0x80);R.cyc+=3;return;case 10:R.x+=R.b;R.cyc+=3;return;case 11:pul(&R.s,&R.u,1);pul(&R.s,&R.u,R.cc&E_?0xfe:0x80);R.cyc+=3;return;
  case 13:setd(R.a*R.b);fl(Z_,!D_);fl(C_,R.b&128);R.cyc+=11;return;case 15:R.cyc+=7;R.cc|=E_;psh(&R.s,R.u,0xff);if(!pg)R.cc|=I_|F_;R.pc=rd2(pg==0x10?0xfff4:pg==0x11?0xfff2:0xfffa);return;}R.bad=1;return;}
 {int b=hi>=12,md=hi&3,w=0;static const u8 cy[4]={2,4,4,5};
  if(lo==13&&hi==8){s8 o=f8();R.s-=2;wr2(R.s,R.pc);R.pc+=o;R.cyc+=7;return;}
  w=(lo==3||lo>=12);
  if(md==0){e=R.pc;R.pc+=(w?2:1);}else e=md==1?dir():md==2?idx():f16();
  R.cyc+=cy[md]+(w?1:0);
  if(!w){if(lo==7)wr(e,logic(b?R.b:R.a));else alu(lo,rd(e),b);return;}
  if(lo==3){u16 v=rd2(e);if(b)setd(add16(D_,v));else if(pg==0x10)sub16(D_,v);else if(pg==0x11)sub16(R.u,v);else setd(sub16(D_,v));R.cyc++;return;}
  if(!b){if(lo==12){u16 v=rd2(e);sub16(pg==0x10?R.y:pg==0x11?R.s:R.x,v);R.cyc++;return;}
   if(lo==13){R.s-=2;wr2(R.s,R.pc);R.pc=e;R.cyc+=2;return;}
   u16*r=pg?&R.y:&R.x;if(lo==14)*r=rd2(e);else wr2(e,*r);nz16(*r);fl(V_,0);return;}
  if(lo==12){setd(rd2(e));nz16(D_);fl(V_,0);return;}if(lo==13){wr2(e,D_);nz16(D_);fl(V_,0);return;}
  {u16*r=pg?&R.s:&R.u;if(lo==14)*r=rd2(e);else wr2(e,*r);nz16(*r);fl(V_,0);}}}
