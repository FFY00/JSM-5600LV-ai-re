/* One H8 board as a node on the simulated RS485 wire. cobus.py builds one library per board:
     gcc -O2 -shared -fPIC -DBOARD='"path/to/xx_board.c"' -DPORT=0xFFB3 -DDE=0x40 -DNRE=0x80 -o xx.so node.c -lm
   PORT, DE, NRE: data register and bits of driver enable and receiver disable (sheets 15, 19, 44, 59, 62).
   The board file is the existing one of that board. Its own byte-level model of the bus stays unused. */
#define SCI_FULL
#include BOARD
static u64 want;
#ifdef HAS_ECHO
#define NO_ECHO echo=-1
#else
#define NO_ECHO (void)0
#endif
/* Run until `cycles` after the last call, with the wire at `line`. Returns 2 while the driver is off, else the level sent. */
int node_slice(int cycles,int line){
  sci_rxd=(M[PORT]&NRE)?1:line; NO_ECHO;
  want+=cycles; if(cyc<want) emu_run((want-cyc)/PHI);
  return (M[PORT]&DE)?sci_txd():2; }
void node_reset(const u8*rom,int n){ emu_init(rom,n); want=0; }
double node_pos(void){ return cyc; }
