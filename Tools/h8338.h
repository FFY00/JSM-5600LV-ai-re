/* H8/338 (H8/300 CPU, mode 3) emulator core. Single file: #include it once from a board file.

   CPU: H8/300 instruction set; daa and das are not implemented and count as bad opcodes.
   Peripherals, only as far as the JSM-5600 EVAC firmware needs them: TMR0/TMR1 compare A at
   phi/1024 (define TMR_FULL before including for compare A and B, all internal clocks and both
   clear modes), FRT compare A at phi/32, SCI0 transmit timing, A/D scan. No SCI receive, no SCI1,
   no external interrupts, no watchdog. Cycle counts are approximate.
   Define SCI_FULL for SCI0 at bit level: double-buffered transmitter, receiver with overrun and
   framing errors, speed from SMR and BRR. A wrapper around the board file sets sci_rxd to the level
   on pin RxD and reads sci_txd() for pin TxD (see Communication/inter-board-bus/tools/node.c).

   The board file must define these, all static:
     void board_reset(void);              called at the end of emu_init
     u8   board_read(u16 a,u8 v);         read of a register or port, v = stored value
     void board_write(u16 a,u8 v);        any write to RAM or registers, before it is stored (M[a] = old)
     void board_step(void);               before every instruction (pc = its address), e.g. to hook a routine
     void board_time(void);               after every instruction, e.g. to advance a model of the plant
     int  board_adc(int ch);              A/D result 0-255 for scan channel 0-3
   and call lg(kind,a,b) to add to the event log.  Build: see ../README.md or the board file. */
#include <stdint.h>
#include <string.h>
#include <math.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint64_t u64;
#ifndef PHI
#define PHI 9830400.0   /* system clock, Hz */
#endif
static u8 M[65536]; static u16 R[8]; static u16 pc; static u8 C_,V_,Z_,N_,H_,I_,U_;
static u64 cyc; u64 icount; int bad; u16 badpc;
int speed=1; /* >1 slows the CPU relative to timers, to skip idle loops faster */
static void board_reset(void); static u8 board_read(u16 a,u8 v); static void board_write(u16 a,u8 v); static void board_step(void); static void board_time(void); static int board_adc(int ch);
/* ---- event log ---- */
#define NL 200000
typedef struct {double t; int kind,a,b;} Ev; Ev ev[NL]; int nev;
static double now(void){return cyc/PHI;}
static void lg(int k,int a,int b){ if(nev<NL){ev[nev].t=now();ev[nev].kind=k;ev[nev].a=a;ev[nev].b=b;nev++;} }
static u16 ocra=0xffff; static u64 t0base,t1base,frbase,txdone,addone; static int t0run,t1run; static u8 tseen[2]; /* compare matches already flagged in this period */
#ifdef SCI_FULL
int sci_rxd=1; static int tsr,tdre,rbit,rsr,sflag; static u64 tstart,rnext;   /* sflag: RDRF 40, ORER 20, FER 10; tsr -1 = idle */
static u64 sci_bit(void){ return (u64)(32*(M[0xFFD9]+1))<<2*(M[0xFFD8]&3); }  /* cycles per bit */
int sci_txd(void){ if(tsr<0) return 1; int n=(cyc-tstart)/sci_bit(); return n==0?0:n<9?tsr>>(n-1)&1:1; }
static void sci_tick(void){ u64 b=sci_bit();
  if(tsr>=0&&cyc>=tstart+10*b) tsr=-1;
  if(tsr<0&&!tdre&&(M[0xFFDA]&0x20)){ tsr=M[0xFFDB]; tdre=1; tstart=cyc; }
  if(!(M[0xFFDA]&0x10)){ rbit=-1; return; }
  if(rbit==-1){ if(!sci_rxd){ rbit=0; rsr=0; rnext=cyc+b/2; } return; }
  if(rbit==-2){ if(sci_rxd) rbit=-1; return; }                                /* after a missing stop bit: wait for idle */
  if(cyc<rnext) return;
  rnext+=b;
  if(rbit==0) rbit=sci_rxd?-1:1;
  else if(rbit<9) rsr|=sci_rxd<<(rbit++-1);
  else { rbit=sci_rxd?-1:-2;
    if(sflag&0x40) sflag|=0x20; else { M[0xFFDD]=rsr; sflag|=sci_rxd?0x40:0x10; } } }
#endif
static u8 rd8(u16 a){
  if(a<0xFF88) return M[a];
  switch(a){
#ifdef SCI_FULL
   case 0xFFDC: return (M[a]&3)|(tdre?0x80:0)|sflag|(tsr<0&&tdre?4:0);
#else
   case 0xFFDC: return (M[a]&0x7f)|(cyc>=txdone?0x80:0)|4;
#endif
   case 0xFFCC: return t0run?(u8)((cyc-t0base)/1024):M[a];
   case 0xFFD4: return (u8)((cyc-t1base)/1024);
  } return board_read(a,M[a]); }
static void wr8(u16 a,u8 v){
  if(a<0xC000) return;
  board_write(a,v);
  switch(a){
   case 0xFFC9: case 0xFFD1: case 0xFF91: v&=(M[a]&0xE0)|0x1f; break; /* flags clear only */
   case 0xFFCC: t0base=cyc; tseen[0]=0; break;
   case 0xFFD4: t1base=cyc; tseen[1]=0; break;
   case 0xFF94: if(!(M[0xFF97]&0x10))ocra=(ocra&0xff)|v<<8; break; /* OCRS selects OCRA/OCRB at the same address */
   case 0xFF95: if(!(M[0xFF97]&0x10))ocra=(ocra&0xff00)|v; break;
   case 0xFFDB: txdone=cyc+10240; break;
#ifdef SCI_FULL
   case 0xFFDC: if(!(v&0x80))tdre=0; sflag&=v; break;
#else
   case 0xFFDC: v=(v&M[a])|(v&7); break;
#endif
   case 0xFFE8: if((v&0x20)&&!(M[a]&0x20))addone=cyc+122*4; v=(v&0x7f)|(M[a]&v&0x80); break;
  } M[a]=v; }
static u16 rd16(u16 a){a&=~1;return rd8(a)<<8|rd8(a+1);} static void wr16(u16 a,u16 v){a&=~1;wr8(a,v>>8);wr8(a+1,v);}
#define RB(n) ((n)&8?(u8)R[(n)&7]:(u8)(R[(n)&7]>>8))
static void SB(int n,u8 v){ if(n&8)R[n&7]=(R[n&7]&0xff00)|v; else R[n&7]=(R[n&7]&0xff)|v<<8; }
static u8 getccr(void){return I_<<7|(U_>>1&1)<<6|H_<<5|(U_&1)<<4|N_<<3|Z_<<2|V_<<1|C_;}
static void setccr(u8 c){I_=c>>7;U_=(c>>5&2)|(c>>4&1);H_=c>>5&1;N_=c>>3&1;Z_=c>>2&1;V_=c>>1&1;C_=c&1;}
static void nz8(u8 v){N_=v>>7;Z_=!v;V_=0;} static void nz16(u16 v){N_=v>>15;Z_=!v;V_=0;}
static u8 add8(u8 a,u8 b,int c,int x){int r=a+b+c;H_=((a&15)+(b&15)+c)>15;V_=((~(a^b))&(a^r))>>7&1;C_=r>255;u8 q=r;N_=q>>7;Z_=x?(Z_&&!q):!q;return q;}
static u8 sub8(u8 a,u8 b,int c,int x){int r=a-b-c;H_=((a&15)-(b&15)-c)<0;V_=((a^b)&(a^r))>>7&1;C_=r<0;u8 q=r;N_=q>>7;Z_=x?(Z_&&!q):!q;return q;}
static u16 add16(u16 a,u16 b){int r=a+b;H_=((a&0xfff)+(b&0xfff))>0xfff;V_=((~(a^b))&(a^r))>>15&1;C_=r>65535;u16 q=r;N_=q>>15;Z_=!q;return q;}
static u16 sub16(u16 a,u16 b){int r=a-b;H_=((a&0xfff)-(b&0xfff))<0;V_=((a^b)&(a^r))>>15&1;C_=r<0;u16 q=r;N_=q>>15;Z_=!q;return q;}
static int cc(int n){int r;switch(n>>1){case 0:r=1;break;case 1:r=!(C_|Z_);break;case 2:r=!C_;break;case 3:r=!Z_;break;case 4:r=!V_;break;case 5:r=!N_;break;case 6:r=!(N_^V_);break;default:r=!(Z_|(N_^V_));}return n&1?!r:r;}
static u8 bitop(u8 op,u8 b,u8 v,int*w){ int i=b>>7,n=b>>4&7; *w=0;
  if(op>=0x60&&op<=0x63){n=RB(b>>4)&7;op+=0x10;i=0;}
  switch(op){case 0x70:*w=1;return v|1<<n;case 0x71:*w=1;return v^1<<n;case 0x72:*w=1;return v&~(1<<n);case 0x73:Z_=!(v>>n&1);return v;
   case 0x67:*w=1;return (v&~(1<<n))|((C_^i)<<n);
   case 0x74:C_|=(v>>n&1)^i;return v;case 0x75:C_^=(v>>n&1)^i;return v;case 0x76:C_&=(v>>n&1)^i;return v;case 0x77:C_=(v>>n&1)^i;return v;}
  bad=1;return v;}
static void push(u16 v){R[7]-=2;wr16(R[7],v);} static u16 pop(void){u16 v=rd16(R[7]);R[7]+=2;return v;}
static int step(void){
  u16 a=pc; u8 b0=M[a],b1=M[a+1]; u16 w=M[(u16)(a+2)]<<8|M[(u16)(a+3)]; int h=b1>>4,l=b1&15,r=b0&15,c=2,k; u16 ea; u8 v;
  pc+=2; icount++;
  switch(b0>>4){
  case 2: v=rd8(0xff00|b1);SB(r,v);nz8(v);return 4;
  case 3: v=RB(r);nz8(v);wr8(0xff00|b1,v);return 4;
  case 4: if(cc(r))pc+=(int8_t)b1;return 4;
  case 8: SB(r,add8(RB(r),b1,0,0));return 2; case 9: SB(r,add8(RB(r),b1,C_,1));return 2;
  case 10: sub8(RB(r),b1,0,0);return 2; case 11: SB(r,sub8(RB(r),b1,C_,1));return 2;
  case 12: v=RB(r)|b1;SB(r,v);nz8(v);return 2; case 13: v=RB(r)^b1;SB(r,v);nz8(v);return 2;
  case 14: v=RB(r)&b1;SB(r,v);nz8(v);return 2; case 15: SB(r,b1);nz8(b1);return 2; }
  switch(b0){
  case 0:return 2; case 1:return 2; case 2:SB(l,getccr());return 2; case 3:setccr(RB(l));return 2;
  case 4:setccr(getccr()|b1);return 2; case 5:setccr(getccr()^b1);return 2; case 6:setccr(getccr()&b1);return 2; case 7:setccr(b1);return 2;
  case 8:SB(l,add8(RB(l),RB(h),0,0));return 2; case 9:R[l]=add16(R[l],R[h]);return 2;
  case 0xa:v=RB(l)+1;V_=v==0x80;N_=v>>7;Z_=!v;SB(l,v);return 2; case 0xb:R[l&7]+=h?2:1;return 2;
  case 0xc:v=RB(h);SB(l,v);nz8(v);return 2; case 0xd:R[l]=R[h];nz16(R[l]);return 2; case 0xe:SB(l,add8(RB(l),RB(h),C_,1));return 2;
  case 0x10:v=RB(l);k=v>>7;if(h)V_=(v^(v<<1))>>7&1;else V_=0;v<<=1;C_=k;N_=v>>7;Z_=!v;SB(l,v);return 2;
  case 0x11:v=RB(l);C_=v&1;v=h?(v>>1|(v&0x80)):v>>1;N_=v>>7;Z_=!v;V_=0;SB(l,v);return 2;
  case 0x12:v=RB(l);k=v>>7;v=v<<1|(h?k:C_);C_=k;N_=v>>7;Z_=!v;V_=0;SB(l,v);return 2;
  case 0x13:v=RB(l);k=v&1;v=v>>1|(h?k:C_)<<7;C_=k;N_=v>>7;Z_=!v;V_=0;SB(l,v);return 2;
  case 0x14:v=RB(l)|RB(h);SB(l,v);nz8(v);return 2;case 0x15:v=RB(l)^RB(h);SB(l,v);nz8(v);return 2;case 0x16:v=RB(l)&RB(h);SB(l,v);nz8(v);return 2;
  case 0x17:if(h)SB(l,sub8(0,RB(l),0,0));else{v=~RB(l);SB(l,v);nz8(v);}return 2;
  case 0x18:SB(l,sub8(RB(l),RB(h),0,0));return 2;case 0x19:R[l]=sub16(R[l],R[h]);return 2;
  case 0x1a:v=RB(l)-1;V_=v==0x7f;N_=v>>7;Z_=!v;SB(l,v);return 2;case 0x1b:R[l&7]-=h?2:1;return 2;
  case 0x1c:sub8(RB(l),RB(h),0,0);return 2;case 0x1d:sub16(R[l],R[h]);return 2;case 0x1e:SB(l,sub8(RB(l),RB(h),C_,1));return 2;
  case 0x50:R[l]=(R[l]&0xff)*RB(h);return 14;
  case 0x51:{u8 d=RB(h);u16 n=R[l];Z_=!d;N_=d>>7;if(d){R[l]=(n%d)<<8|((n/d)&0xff);}return 14;}
  case 0x54:pc=pop();return 8; case 0x56:setccr(pop()>>8);pc=pop();return 10;
  case 0x55:push(pc);pc+=(int8_t)b1;return 6; case 0x59:pc=R[h];return 4; case 0x5a:pc=w;return 6; case 0x5b:pc=rd16(b1);return 8;
  case 0x5d:push(pc);pc=R[h];return 6;
  case 0x5e:push(pc+2);pc=w;return 8; case 0x5f:push(pc);pc=rd16(b1);return 8;
  case 0x67:case 0x70:case 0x71:case 0x72:case 0x73:case 0x74:case 0x75:case 0x76:case 0x77:case 0x60:case 0x61:case 0x62:case 0x63:
    v=bitop(b0,b1,RB(l),&k);if(k)SB(l,v);return 2;
  case 0x68:case 0x6c:case 0x6e:case 0x6a:
    if(b0==0x68)ea=R[h&7];else if(b0==0x6c){if(h>7)ea=--R[h&7];else ea=R[h]++;c=6;}else if(b0==0x6e){ea=R[h&7]+w;pc+=2;c=6;}else{ea=w;pc+=2;c=6;}
    if(c==2)c=4;
    if(h>7){v=RB(l);nz8(v);wr8(ea,v);}else{v=rd8(ea);SB(l,v);nz8(v);}return c;
  case 0x69:case 0x6d:case 0x6f:case 0x6b:{u16 q;
    if(b0==0x69)ea=R[h&7];else if(b0==0x6d){if(h>7)ea=R[h&7]-=2;else{ea=R[h];R[h]+=2;}c=6;}else if(b0==0x6f){ea=R[h&7]+w;pc+=2;c=6;}else{ea=w;pc+=2;c=6;}
    if(c==2)c=4;
    if(h>7){q=R[l&7];nz16(q);wr16(ea,q);}else{q=rd16(ea);R[l&7]=q;nz16(q);}return c;}
  case 0x79:R[l&7]=w;nz16(w);pc+=2;return 4;
  case 0x7b:pc+=2;while(R[4]&0xff){wr8(R[6]++,rd8(R[5]++));R[4]=(R[4]&0xff00)|((R[4]-1)&0xff);c+=4;}return 8+c;
  case 0x7c:case 0x7d:case 0x7e:case 0x7f:ea=b0<0x7e?R[h&7]:(0xff00|b1);pc+=2;v=bitop(w>>8,w&255,rd8(ea),&k);if(k)wr8(ea,v);return 8;
  } bad=1;badpc=a;return 2; }
static void irq(int vec){push(pc);push(getccr()<<8|getccr());I_=1;pc=M[2*vec]<<8|M[2*vec+1];cyc+=20;}
void emu_init(const u8*rom,int n){memset(M,0xff,0xC000);memcpy(M,rom,n>0xC000?0xC000:n);memset(M+0xC000,0,0x4000);memset(R,0,sizeof R);
  M[0xFFC9]=0x10;M[0xFFD1]=0x10;M[0xFFDC]=0x84;M[0xFFD9]=0xff;M[0xFFCA]=M[0xFFCB]=0xff;
  nev=0;cyc=0;icount=0;bad=0;t0base=t1base=frbase=0;txdone=0;addone=0;I_=1;pc=M[0]<<8|M[1];
#ifdef SCI_FULL
  tsr=rbit=-1;tdre=1;sflag=0;sci_rxd=1;
#endif
  board_reset();}
#ifdef TMR_FULL /* t = address of TCR; assumes STCR = 0 */
static void tmr(u16 t,u64*base){ static const int pre[8]={0,8,64,1024}; int p=pre[M[t]&7],clr=M[t]>>3&3; if(!p)return;
  u64 n=(cyc-*base)/p; int a=M[t+2],b=M[t+3],top=clr==1?a:clr==2?b:255; if(t0run==0)t0run=1;
  if(n>=(u64)a&&a<=top&&!(tseen[t==0xFFD0]&1)){M[t+1]|=0x40;tseen[t==0xFFD0]|=1;}
  if(n>=(u64)b&&b<=top&&!(tseen[t==0xFFD0]&2)){M[t+1]|=0x80;tseen[t==0xFFD0]|=2;}
  if(n>(u64)top){*base+=(u64)p*(top+1);tseen[t==0xFFD0]=0;} }
#endif
double emu_run(double secs){ u64 endc=cyc+(u64)(secs*PHI);
  while(cyc<endc&&!bad){
    if(!I_){ /* priority order by vector number */
      if((M[0xFF90]&8)&&(M[0xFF91]&8))irq(16);
      else if((M[0xFFC8]&0x40)&&(M[0xFFC9]&0x40))irq(19);
      else if((M[0xFFC8]&0x80)&&(M[0xFFC9]&0x80))irq(20);
      else if((M[0xFFD0]&0x40)&&(M[0xFFD1]&0x40))irq(22);
      else if((M[0xFFD0]&0x80)&&(M[0xFFD1]&0x80))irq(23);
#ifdef SCI_FULL
      else if((M[0xFFDA]&0x40)&&(sflag&0x30))irq(27);
      else if((M[0xFFDA]&0x40)&&(sflag&0x40))irq(28);
      else if((M[0xFFDA]&0x80)&&tdre)irq(29);
#else
      else if((M[0xFFDA]&0x80)&&cyc>=txdone)irq(29);
#endif
      else if((M[0xFFE8]&0xC0)==0xC0)irq(35);
    }
    board_step();
    cyc+=(u64)step()*speed;
#ifdef SCI_FULL
    sci_tick();
#endif
#ifdef TMR_FULL
    tmr(0xFFC8,&t0base); tmr(0xFFD0,&t1base);
#else
    if((M[0xFFC8]&7)==3){ t0run=1; if((cyc-t0base)/1024>M[0xFFCA]){M[0xFFC9]|=0x40;t0base+=1024*(M[0xFFCA]+1);} }
    if((M[0xFFD0]&7)==3){ if((cyc-t1base)/1024>M[0xFFD2]){M[0xFFD1]|=0x40;t1base+=1024*(M[0xFFD2]+1);} }
#endif
    if((M[0xFF90]|M[0xFF96])!=0){ /* FRT phi/32, clear on OCRA */
      if(cyc-frbase>=32*(u64)(ocra+1)){M[0xFF91]|=8;frbase+=32*(u64)(ocra+1);} }
    if((M[0xFFE8]&0x20)&&cyc>=addone){ for(int i=0;i<4;i++)M[0xFFE0+2*i]=board_adc(i); M[0xFFE8]|=0x80;addone=cyc+122*3; }
    board_time();
  } return now(); }
double emu_now(void){return now();} int emu_nev(void){return nev;} Ev*emu_ev(void){return ev;} void emu_setspeed(double s){speed=(int)s;}
u8 emu_peek(int a){return M[a];} void emu_poke(int a,int v){M[a]=v;} int emu_bad(void){return bad?badpc|0x10000:0;} int emu_pc(void){return pc;} double emu_ic(void){return icount;}
