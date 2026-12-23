/* Which messages does a board react to, and what does it answer?  Built and run by probe.py.
   The real firmware is started and logged in on a bit-level RS485 wire by a small stand-in for FIS. Then
   for every first word 0000-FFFF a copy of the running board (fork) gets that one message.
   A reaction = program addresses that never ran while the board was idle or got unknown messages. */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#define SCI_FULL
#include BOARD
#ifdef HAS_ECHO
#define NO_ECHO echo=-1
#else
#define NO_ECHO (void)0
#endif
static u8 seen[65536]; static int watch;                 /* 1 = this address has run */
static u64 want; static int level=1;
static u8 rb[4096]; static int rn; static int rs=-1,rv; static u64 rt0;     /* what the board sent */
static void slice(void){                                 /* a quarter of a bit */
  int de=M[PORT]&DE; sci_rxd=(M[PORT]&NRE)?1:de?sci_txd():level; NO_ECHO;
  want+=256; while(cyc<want){ double s=1/PHI; emu_run(s); if(watch) seen[pc]=1; }
  int l=(M[PORT]&DE)?sci_txd():1;                         /* listen to the board */
  if(rs<0){ if(!l){ rs=0; rv=0; } } else { rs++; if((rs&3)==2){ int b=rs>>2;
    if(b==0){ if(l) rs=-1; } else if(b<9) rv|=l<<(b-1); else { if(l&&rn<4096) rb[rn++]=rv; rs=-1; } } } }
static void quiet(int bits){ for(int i=0;i<4*bits;i++) slice(); }
static void put(int b){ int f=(b<<1)|0x200; for(int i=0;i<10;i++){ level=f>>i&1; for(int k=0;k<4;k++) slice(); } level=1; }
static int nm; static u8 msgs[64][72];
static void turn(void){                                  /* give the board its turn, note the message it sends */
  rn=0; put(ADDR); quiet(60);
  int i=0; while(i<rn&&!rb[i]) i++;
  if(i<rn&&rb[i]==0xF1){ int k; for(k=0;k<70&&(rn<i+2||rn<i+rb[i+1]+3);k++) quiet(10);
    if(nm<64){ memcpy(msgs[nm++],rb+i+1,70); } rn=0; quiet(170); }
  for(int k=0;k<30&&rs>=0;k++) quiet(2);
  quiet(30); }
static void frame(const u8*d,int n){ u8 c=n; put(0xF1); put(n); for(int i=0;i<n;i++){ put(d[i]); c+=d[i]; } put((u8)-c); quiet(20); }
int main(int ac,char**av){
  static u8 rom[65536]; FILE*f=fopen(av[1],"rb"); int n=fread(rom,1,65536,f); fclose(f);
  double boot=atof(av[2]); int len=atoi(av[3]),par=strtol(av[4],0,16),jobs=atoi(av[5]);
  emu_init(rom,n); want=0;
#ifdef SETUP
  SETUP;
#endif
  quiet(1500);
  put(0xFA); quiet(100); put(0xFB); put(ADDR); quiet(100); put(0xFD); put(0x20); put(ADDR); quiet(100); put(ADDR); put(0xFE); quiet(60);
  while(now()<boot) turn();
  for(int i=6;i<ac;i++){ u8 d[8]; int k=strlen(av[i])/2; for(int j=0;j<k;j++){ unsigned x; sscanf(av[i]+2*j,"%2x",&x); d[j]=x; } frame(d,k); for(int q=0;q<20;q++) turn(); }
  watch=1; static const u16 un[]={0xBB00,0xBB01,0xBBFF,0xCC04,0xDD80,0xAAF2};
  for(int i=0;i<6;i++){ u8 d[8]={un[i]>>8,un[i],par>>8,par}; frame(d,len); for(int q=0;q<30;q++) turn(); }
  static u8 base[65536]; memcpy(base,seen,65536);
  int bg=nm; fprintf(stderr,"boot: %d messages, bad=%x, %.1f s\n",bg,emu_bad(),now()); fflush(stderr);
  for(int j=0;j<jobs;j++) if(!fork()){
    char name[300]; snprintf(name,300,"%s.%d",getenv("OUTFILE"),j); FILE*o=fopen(name,"w");
    for(int hi=j;hi<256;hi+=jobs) for(int lo=0;lo<256;lo++){
      fflush(o); if(!fork()){
        memset(seen,0,65536); nm=0; u8 d[8]={hi,lo,par>>8,par}; frame(d,len); for(int q=0;q<8;q++) turn();
        unsigned h=0,c=0; for(int a=0;a<65536;a++) if(seen[a]&&!base[a]){ h=h*31+a; c++; }
        fprintf(o,"%02X%02X %d %08X",hi,lo,c,h);
        for(int m=0;m<nm;m++){ fputc(' ',o); for(int i=0;i<msgs[m][0];i++) fprintf(o,"%02X",msgs[m][1+i]); }
        fputc('\n',o); fflush(o); _exit(0); }
      wait(0); }
    fclose(o); exit(0); }
  while(wait(0)>0); return 0; }
