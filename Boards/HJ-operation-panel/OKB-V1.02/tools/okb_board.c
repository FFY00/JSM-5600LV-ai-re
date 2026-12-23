/* HJ board (OP B., operation keyboard) for the shared H8 emulator core.
   The core models an H8/338. U6 is an H8/330, so this file adds what the OKB firmware needs:
   the A/D interrupt on vector 30, the encoder interrupts IRQ1/2/6/7 and serial receive.
   Build: gcc -O2 -shared -fPIC -o okb_board.so okb_board.c -lm */
#define TMR_FULL
#include "../../../../Tools/h8338.h"
#define BYTE 10240                    /* clocks per serial byte: 10 bits at 9600 baud */
static int keys[3];                   /* closed switches per column, bit = row */
static int adc[2]={128,128};          /* AN0, AN1 */
static u8 enc;                        /* encoder inputs: bits 0-3 = P6.0-P6.3 */
static int irqs;                      /* pending IRQ, bit = number */
static u8 rxq[4096]; static int rxr,rxw; static u64 rxt; static int gap=BYTE;
static u64 shift; static int wrote; static int txdelay=1024;   /* transmitter: end of the byte being shifted out */
static u16 lo; static int maxq;       /* lowest RAM address written, longest transmit queue */
static void board_reset(void){ M[70]=M[60]; M[71]=M[61]; /* the core raises vector 35 for the A/D */
  keys[0]=keys[1]=keys[2]=0; adc[0]=adc[1]=128; enc=0; irqs=0; rxr=rxw=0; rxt=0; gap=BYTE; shift=0; wrote=0; lo=0xffff; maxq=0; }
static u8 board_read(u16 a,u8 v){
  if(a==0xFFB7){ u8 r=0x3f; for(int c=0;c<3;c++) if(!(M[0xFFBF]>>c&1)) r&=~keys[c]; return r|0xc0; }
  if(a==0xFFBB) return (v&0xf0)|enc;
  return v; }
static void board_write(u16 a,u8 v){
  if(a<0xFF80&&a<lo&&a>=0xC000) lo=a;
  if(a==0xFFDB){ lg(1,v,0); wrote=1; }                                         /* byte sent to the PC */
  if((a==0xFFB2||a==0xFFB3||a==0xFFB6)&&M[a]!=v) lg(2,a&255,v);    /* LED ports */
  if(a==0xFDFA){ int n=(v-M[0xFDFB]+10)%10; if(n>maxq) maxq=n; } }
static void board_step(void){}
static void board_time(void){
  if(wrote){ wrote=0;                       /* idle shifter: TDR empties after txdelay (assumed one bit). The core has no second buffer */
    if(cyc>=shift){ shift=cyc+txdelay+BYTE; txdone=cyc+txdelay; } else { txdone=shift; shift+=BYTE; } }
  if(rxr!=rxw&&cyc>=rxt){ if(M[0xFFDC]&0x40) lg(3,rxq[rxr],0);     /* overrun: byte lost */
    else{ M[0xFFDD]=rxq[rxr]; M[0xFFDC]|=0x40; } rxr=(rxr+1)&4095; rxt=cyc+gap; }
  if(I_) return;
  static const int num[4]={1,2,6,7};
  for(int i=0;i<4;i++) if(irqs>>num[i]&1&&M[0xFFC7]>>num[i]&1){ irqs&=~(1<<num[i]); irq(4+num[i]); return; }
  if((M[0xFFDA]&0x40)&&(M[0xFFDC]&0x40)) irq(28); }
static int board_adc(int ch){ return ch<2?adc[ch]:0; }
void okb_key(int col,int row,int on){ if(on) keys[col]|=1<<row; else keys[col]&=~(1<<row); }
void okb_joy(int a0,int a1){ adc[0]=a0; adc[1]=a1; }
void okb_edge(int irqn,int bit,int level){ enc=(enc&~(1<<bit))|level<<bit; irqs|=1<<irqn; }
void okb_rx(int v){ if(rxr==rxw) rxt=cyc+gap; rxq[rxw]=v; rxw=(rxw+1)&4095; }
void okb_txdelay(int c){ txdelay=c; }
int okb_lowest(void){ return lo; } int okb_maxq(void){ return maxq; }
