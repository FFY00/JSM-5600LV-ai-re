/* JSM-5600 HT I/O board (BJ) and a simple model of the gun, on the H8/338 core in ../../../../Tools.
   Build: gcc -O2 -shared -fPIC -o ht_board.so ht_board.c -lm ; driven by ht_sim.py.
   The GUN (load current, filament threshold) is INVENTED so the firmware has something to read.
   Only firmware decisions and firmware timing are evidence.
   RS485 is modelled byte by byte: bytes from other boards arrive through the receive interrupt, and
   the board's own bytes come back to it (sheet 15, U27). The firmware switches its receiver off (SCR
   bit 4) while it sends, and bytes that arrive then are lost. */
#include "../../../../Tools/h8338.h"
typedef struct {
  int evac_ok;      /* 1 = HT READY contact closed on BJ1 */
  int fil_ok;       /* 1 = filament intact */
  int fil_min;      /* FIL latch value from which the filament monitor sees current */
  int load;         /* load current, ADC counts without the offset; -1 = simple model */
} Gun;
Gun G;
static int latch[4];                       /* ACC, FIL, GB-C, GB-F as the DACs see them */
static u8 rxq[256]; static u8 rxh,rxt; static u64 rxnext; static int echo; static u64 echot;
static int hton(void){ return !(M[0xFFC1]&0x80); }
/* The filament transistors get their drive from the detector transformer (sheets 11, 14), so current needs
   HT READY, HT-ON and DET-ON (P9.5) as well as the latch. Read from the drawing, not measured. */
static int filcur(void){ return G.fil_ok&&latch[1]>=G.fil_min&&G.evac_ok&&hton()&&!(M[0xFFC1]&0x20); }
static u8 board_read(u16 a,u8 v){
  if(a==0xFFBF) return (v&0xfc)|(G.evac_ok?0:1)|(filcur()?0:2);
  if(a==0xFFBE){ int x=G.load; if(x<0) x=G.evac_ok&&hton()&&filcur()? latch[1]/2 : 0; x+=10; return x>255?255:x; }
  return v; }
static void board_write(u16 a,u8 v){
  if(a==0xFFBB){ u8 up=v&~M[a]; for(int i=0;i<4;i++) if(up>>i&1){ int n=(u8)~M[0xFFB7]; if(n!=latch[i]) lg(1+i,latch[i],n); latch[i]=n; } }
  if(a==0xFFC1&&((M[a]^v)&0xbf)) lg(5,M[a],v);
  if(a==0xFFB3&&((M[a]^v)&1)) lg(6,M[a]&1,v&1);
  if(a==0xFFDB){ int drive=(M[0xFFB3]&0xC0)==0x40; lg(7,v,drive); if(drive){echo=v;echot=cyc+10240;} }
}
static void board_step(void){}
static void rxbyte(u8 b){ if(!(M[0xFFDA]&0x10)) return;   /* receiver switched off: the byte is lost */
  M[0xFFDD]=b; M[0xFFDC]=0xC4; irq(28); }
static void board_time(void){
  if(I_) return;
  if(echo>=0&&cyc>=echot){ u8 b=echo; echo=-1; rxbyte(b); return; }
  if(rxh!=rxt&&cyc>=rxnext&&echo<0){ u8 b=rxq[rxh++]; rxnext=cyc+10240; rxbyte(b); } }
static int board_adc(int ch){ return 0; }
static void board_reset(void){ G=(Gun){1,1,20,-1}; for(int i=0;i<4;i++)latch[i]=-1; rxh=rxt=0; echo=-1; rxnext=0; }
void bus_put(int b){ rxq[rxt++]=b; }
int  bus_idle(void){ return rxh==rxt&&echo<0; }
int  get_latch(int i){ return latch[i]; }
