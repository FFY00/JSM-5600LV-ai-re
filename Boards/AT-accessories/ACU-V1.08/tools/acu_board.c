/* JSM-5600 ACU board (AT, "ATT CPU B.", PK02591) on the H8/338 core in ../../../../Tools.
   Build: gcc -O2 -shared -fPIC -o acu_board.so acu_board.c -lm ; driven by acu_sim.py.
   Decoding of the internal bus follows sheets 62-64 and the equations in the four GAL dumps.
   Adds what the core lacks: SCI0 receive. Bytes to receive are queued with acu_rx(). */
#ifdef BUSLOG
#include <stdio.h>
#endif
#define TMR_FULL   /* TMR1 is cleared by compare B (TCR = 13), so the full timer model is needed */
#include "../../../../Tools/h8338.h"
int dip=0xff;        /* S1 as read, bit n = switch n+1, 0 = ON */
int inputs=0xff;     /* U29: bit0 PCD in, bit2 RY3, bit3 RY4, bits 4-6 ES_SL0-2, 0 = active */
int latch[3]={-1,-1,-1};              /* U20, U21, U24 */
int dac[4]={-1,-1,-1,-1}; static int in[4]; /* hor gain, hor offset, vert gain, vert offset */
static int addr=0xff; static u8 q[4096]; static int qh,qt; static u64 rxnext;
int rx_free=0;   /* 1: receive also while the program sends its silent timing characters (driver off), as the real chip does. Needed to hit an exact moment */
void acu_rx(int b){q[qt++&4095]=b;} int acu_rxleft(void){return qt-qh;}
int acu_latch(int i){return latch[i];} int acu_dac(int i){return dac[i];}
static void board_reset(void){int i;for(i=0;i<3;i++)latch[i]=-1;for(i=0;i<4;i++)dac[i]=-1,in[i]=0;addr=0xff;qh=qt=0;rxnext=0;rx_free=0;}
/* P3: bits 0-3 board code, bit4 /AL, bit5 /WE, bit6 /RD, bit7 0 = internal bus */
static int cod(u8 p3){int c=p3&15; return (p3&0x80)||c>2?-1:c;}
static u8 board_read(u16 a,u8 v){
  if(a==0xFFB7){u8 p=M[0xFFB6]; if(p&0x40)return 0xff;
    if(cod(p)==0&&(addr&0xfc)==0x00)return dip;
    if(cod(p)==2&&(addr&0xfc)==0x80)return inputs; return 0xff;}
  if(a==0xFFDC)return (cyc>=txdone?0x84:4)|(v&0x40);
  return v;}
static void setdac(int i,int v){if(dac[i]!=v)lg(10+i,dac[i],v);dac[i]=v;}
static void update(u8 p3){ if(cod(p3)!=1)return;
  if((addr&0xfc)==0x18){setdac(0,in[0]);setdac(1,in[1]);}
  if((addr&0xfc)==0x28){setdac(2,in[2]);setdac(3,in[3]);}}
static void setl(int i,int v){lg(20+i,latch[i],v);latch[i]=v;}
static void board_write(u16 a,u8 v){
#ifdef BUSLOG   /* every state of the bus pins, for check_bus.py */
  if(a==0xFFB6||a==0xFFB2)fprintf(stderr,"BUS %02X %02X %04X\n",a==0xFFB6?v:M[0xFFB6],a==0xFFB2?v:M[0xFFB2],pc);
#endif
  if(a==0xFFB6){u8 o=M[a],p1=M[0xFFB2];
    if(!(o&0x10)&&(v&0x10)&&!(v&0x80)){addr=p1;}
    if(!(o&0x20)&&(v&0x20)){int c=cod(o),k=addr&0xfc;
      if(c==0&&k==0x80)setl(0,p1); if(c==1&&k==0x28)setl(1,p1); if(c==2&&k==0x00)setl(2,p1);
      if(c==1&&(k==0x10||k==0x20)){int i=(k==0x20?2:0)+(addr&1); if(addr&2)in[i]=(in[i]&0xff)|(p1&15)<<8; else in[i]=(in[i]&0xf00)|p1;}}
    update(v); }
  if(a==0xFFDB&&(M[0xFFBB]&1))lg(1,v,0);                 /* byte on the bus, driver enabled */
  if((a==0xF831||(a>=0xF856&&a<=0xF867))&&M[a]!=v)lg(5,a,v);
}
/* 18A0 queues a message: r6l = length, first stack argument = pointer to the bytes */
static void board_step(void){ if(pc==0x18a0){u16 p=rd16(R[7]+2);int n=R[6]&0xff,i;lg(6,n,0);for(i=0;i<n;i++)lg(7,M[(u16)(p+i)],0);} }
static void board_time(void){
  if(qh<qt&&cyc>=rxnext&&(rx_free||cyc>=txdone)&&!I_&&(M[0xFFDA]&0x50)==0x50&&!(M[0xFFBB]&1)){
    M[0xFFDD]=q[qh++&4095];M[0xFFDC]|=0x40;rxnext=cyc+12000;lg(2,M[0xFFDD],0);irq(28);}
}
static int board_adc(int ch){return 0;}
