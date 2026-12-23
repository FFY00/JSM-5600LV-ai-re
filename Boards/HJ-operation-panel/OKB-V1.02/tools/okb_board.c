/* HJ board (OP B., operation keyboard) for the shared H8 emulator core.
   The core models an H8/338. U6 is an H8/330, so this file adds what the OKB firmware needs:
   the A/D interrupt on vector 30, the encoder interrupts IRQ1/2/6/7, serial receive with errors,
   and a transmitter whose take-over time can be chosen (it is not known for the real chip).
   Build: gcc -O2 -shared -fPIC -o okb_board.so okb_board.c -lm */
#define TMR_FULL
#include "../../../../Tools/h8338.h"
#define BYTE 10240                    /* clocks per serial byte: 10 bits at 9600 baud */
#define NEVER (~(u64)0>>1)
static int keys[3];                   /* closed switches per column, bit = row */
static int adc[2]={128,128};          /* AN0, AN1 */
static u8 enc;                        /* encoder inputs: bits 0-3 = P6.0-P6.3 */
static int irqs;                      /* pending IRQ, bit = number */
static int rxq[4096]; static int rxr,rxw; static u64 rxt;      /* bytes on their way in, +100h = framing error */
static u64 shift; static int txp;     /* end of the byte being shifted out; 1 = TDR written, 2 = TDRE cleared */
static int txdelay=1024,txgrid;       /* take-over: fixed delay after TDRE is cleared, or at the next multiple of txgrid clocks */
static u16 lo,lowsp; static int maxq; /* lowest RAM address written, lowest stack pointer, longest transmit queue */
static u8 cov[65536]; static u64 ioff,imax; static u16 ipc,imaxpc;    /* executed instructions; longest time with interrupts off */
static u64 et,elat; static int epend; /* encoder edge to reading its direction input */
static int injpc=-1,injwhat,injarg,injskip,injdone;
static void edge(int irqn,int bit,int level){ enc=(enc&~(1<<bit))|level<<bit; irqs|=1<<irqn; et=cyc; epend=1; }
static void board_reset(void){ M[70]=M[60]; M[71]=M[61]; /* the core raises vector 35 for the A/D */
  keys[0]=keys[1]=keys[2]=0; adc[0]=adc[1]=128; enc=0; irqs=0; rxr=rxw=0; rxt=0; shift=0; txp=0; lo=lowsp=0xffff; maxq=0;
  ioff=0; imax=elat=0; epend=0; injpc=-1; }
static u8 board_read(u16 a,u8 v){
  if(a==0xFFB7){ u8 r=0x3f; for(int c=0;c<3;c++) if(!(M[0xFFBF]>>c&1)) r&=~keys[c]; return r|0xc0; }
  if(a==0xFFBB){ if(epend){ epend=0; if(cyc-et>elat) elat=cyc-et; } return (v&0xf0)|enc; }
  return v; }
static void board_write(u16 a,u8 v){
  if(a<0xFF80&&a<lo&&a>=0xC000) lo=a;
  if(a==0xFFDB){ lg(1,v,pc); txp=1; }                              /* byte sent to the PC */
  if(a==0xFFDC&&txp==1&&!(v&0x80)) txp=2;
  if((a==0xFFB2||a==0xFFB3||a==0xFFB6)&&M[a]!=v) lg(2,a&255,v);    /* LED ports */
  if(a==0xFDFA){ int n=(v-M[0xFDFB]+10)%10; if(n>maxq) maxq=n; } }
static void board_step(void){ cov[pc]=1;
  if(pc==injpc&&!injskip--){ injpc=-1; injdone=1;
    if(injwhat==0) edge(1,3,injarg);                               /* one FOCUS step */
    if(injwhat==1){ M[0xFD8A]=0; M[0xFD8B]=24; M[0xFFD1]|=0x40; }  /* joystick task due now */
    if(injwhat==2){ M[0xFD82]=0; M[0xFD83]=16; M[0xFFC9]|=0x40; }  /* key scan due now */
    if(injwhat==3){ M[0xFFDD]=injarg; M[0xFFDC]|=0x40; } } }       /* byte received */
static void board_time(void){
  if(R[7]<lowsp&&R[7]>0xFC00) lowsp=R[7];
  if(I_){ if(!ioff){ ioff=cyc; ipc=pc; } } else { if(ioff&&cyc-ioff>imax&&ipc>0x120){ imax=cyc-ioff; imaxpc=ipc; } ioff=0; }
  if(txp==1) txdone=NEVER;
  if(txp==2){ txp=0; u64 t=cyc>shift?cyc:shift;                    /* an idle transmitter needs time, a busy one takes over at its stop bit */
    if(cyc>=shift) t=txgrid?(cyc/txgrid+1)*txgrid:cyc+txdelay;
    txdone=t; shift=t+BYTE; }
  if(rxr!=rxw&&cyc>=rxt){ int v=rxq[rxr];
    if(M[0xFFDC]&0x40){ lg(3,v,0); M[0xFFDC]|=0x20; }              /* overrun: byte lost */
    else{ M[0xFFDD]=v; M[0xFFDC]|=v&0x100?0x10:0x40; } rxr=(rxr+1)&4095; rxt=cyc+BYTE; }
  if(I_) return;
  static const int num[4]={1,2,6,7};
  for(int i=0;i<4;i++) if(irqs>>num[i]&1&&M[0xFFC7]>>num[i]&1){ irqs&=~(1<<num[i]); irq(4+num[i]); return; }
  if((M[0xFFDA]&0x40)&&(M[0xFFDC]&0x38)) irq(27);
  else if((M[0xFFDA]&0x40)&&(M[0xFFDC]&0x40)) irq(28); }
static int board_adc(int ch){ return ch<2?adc[ch]:0; }
void okb_key(int col,int row,int on){ if(on) keys[col]|=1<<row; else keys[col]&=~(1<<row); }
void okb_joy(int a0,int a1){ adc[0]=a0; adc[1]=a1; }
void okb_edge(int irqn,int bit,int level){ edge(irqn,bit,level); }
void okb_rx(int v){ if(rxr==rxw) rxt=cyc+BYTE; rxq[rxw]=v; rxw=(rxw+1)&4095; }
void okb_tx(int delay,int grid){ txdelay=delay; txgrid=grid; }
void okb_inject(int at,int skip,int what,int arg){ injpc=at; injskip=skip; injwhat=what; injarg=arg; injdone=0; }
int okb_injected(void){ return injdone; } int okb_covered(int a){ return cov[a]; }
int okb_lowest(void){ return lo; } int okb_lowsp(void){ return lowsp; } int okb_maxq(void){ return maxq; }
double okb_imax(void){ return imax/PHI; } int okb_imaxpc(void){ return imaxpc; } double okb_latency(void){ return elat/PHI; }
