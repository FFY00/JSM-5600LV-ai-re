/* JSM-5600 EOS board (CD), U17, firmware V1.34, on the H8/338 core in ../../../../Tools.
   Build: gcc -O2 -shared -fPIC -o eos_board.so eos_board.c -lm ; driven by eos_sim.py.
   Adapted from ../../EOS-V1.23/tools: other address of the send routine, port 4 is logged, and more ways to restart the bus.
   Models the RS485 receiver, the 8-bit I/O bus to the lens, scan and video boards (address and
   write strobes on P1.5 and P1.4, data on P3) and the V50 enable input P1.6. No analogue behaviour. */
#define TMR_FULL
#include "../../../../Tools/h8338.h"
/* log kinds: 1 I/O bus write (a = group<<8|address, b = data), 2 port 6 change (a old, b new),
   3 port 1 bit 7 change, 4 serial byte sent, 5 serial byte received, 6 message queued (a = first word, b = length),
   7 stray strobe (chip select high), 8 port 8 or A/D read,
   9 rest of a queued message, 10 port 4 change (a old, b new) */
static u8 rxq[4096]; static int rxh,rxt; static u64 rxnext; int rx_gap=10240;
static u8 alat; int v50_ena=1;
void eos_rx(int b){ rxq[rxt++&4095]=b; }
int eos_rxleft(void){ return rxt-rxh; }
/* Bus master, just enough of it: log in node 22 behind node 20, then answer each token that EOS
   passes to 20 with the next one, 4 ms later, or after 20 ms of silence. The login bytes are 5 ms apart, so that the node can echo its address. A frame from the host goes out instead of the token. */
static u64 busy; static int master,last2,infr; static u8 frq[64][16]; static int frh,frt;
int turn_gap=40000;   /* cycles from the end of the turn of EOS to the next byte of node 20 */
int turn_end=0;   /* 1: end each host message as on the real bus, with 00 and the turn for node 21. Needed when messages come less than 40 ms apart */
static const u8 login[]={0xfa,0xfb,0x22,0xfd,0x20,0x22,0xfe}; static int li,known;
/* on: 0 no master, 1 log in (a node that was in the ring before gets the short login without the address scan), 2 always the full login, 3 carry on without a login */
void eos_master(int on){ master=on; li=on==3?7:0; if(on==2) known=0; }
void eos_frame(const u8*d,int n){ u8*f=frq[frt++&63],c=n; f[0]=n+4;f[1]=0xf1;f[2]=0;f[3]=n; for(int i=0;i<n;i++){f[4+i]=d[i];c+=d[i];} f[4+n]=-c; }   /* the FIS CPU sends a 00 after F1; EOS ignores it */
int eos_pending(void){ return frt-frh; }
static void board_reset(void){rxh=rxt=0;rxnext=0;alat=0;known=master=frh=frt=infr=last2=0;busy=0;v50_ena=1;}
static u8 board_read(u16 a,u8 v){
  if(a==0xFFB2) return (v&~0x40)|(v50_ena?0x40:0);
  if(a==0xFFBF||(a>=0xFFE0&&a<=0xFFE8)) lg(8,a,v);
  return v; }
static void board_write(u16 a,u8 v){
  if(a==0xFFB2){ u8 o=M[a];
    if((o^v)&0x80) lg(3,o>>7,v>>7);
    if((o&0x20)&&!(v&0x20)&&!(v&8)) alat=M[0xFFB6];             /* AL_G2 falls, CS_G2 low: latch the address */
    if((o&0x10)&&!(v&0x10)){ if(v&8) lg(7,alat,M[0xFFB6]); else lg(1,(v&7)<<8|alat,M[0xFFB6]); } }
  if(a==0xFFB7 && v!=M[a]) lg(10,M[a],v);
  if(a==0xFFBB && v!=M[a]) lg(2,M[a],v);
  if(a==0xFFDB && (M[0xFFB3]&0xC0)==0x40){ lg(4,v,0); busy=cyc+10240; 
    if(infr==1) { infr=v+2; } else if(infr>1){ if(--infr==1) infr=0; } else if(v==0xf1) { infr=1; } else { last2=(last2<<8|v)&0xffff; } } }   /* counts only with the RS485 driver on */
static void board_step(void){
  if(pc==0x1c56){ u16 p=M[(u16)(R[7]+2)]<<8|M[(u16)(R[7]+3)]; int n=R[6]&0xff; 
    lg(6,M[p]<<8|M[(u16)(p+1)],n); for(int i=2;i<n;i+=2) lg(9,M[(u16)(p+i)]<<8|M[(u16)(p+i+1)],0); }
  if(rxh!=rxt && cyc>=rxnext && !I_ && (M[0xFFDA]&0x50)==0x50){
    M[0xFFDD]=rxq[rxh++&4095]; lg(5,M[0xFFDD],0); busy=cyc; M[0xFFDC]|=0x40; rxnext=cyc+rx_gap; irq(28); } }
static void board_time(void){ if(master && rxh==rxt && cyc>busy+(li<7?50000:last2==0x2000?turn_gap:200000)){
    if(li<7){ if(li==1&&known) li=3; eos_rx(login[li++]); if(li==7) known=1; }
    else if(frh!=frt){ u8*f=frq[frh++&63]; for(int i=1;i<=f[0];i++) eos_rx(f[i]); if(turn_end){eos_rx(0);eos_rx(0x21);eos_rx(0);} } else eos_rx(0x22); busy=cyc; last2=0; } }
static int board_adc(int ch){return 0;}
