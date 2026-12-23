/* The RS485 wire of cobus.py: works out the level four times per bit from what every driver does, and gives it to every receiver.
   H8 boards run inside (node.c). FIS and AUTO run in Unicorn, 26 us at a time; their serial unit is here, their other ports are in Python. Compiled by cobus.py. */
#include <stdint.h>
#include <stddef.h>
typedef struct { int mask,cmd,rx,hold,shift,want,de,nre,txd,n,rn,rv,err,wait; } Uart;   /* -1 = empty */
/* drive: 2 = driver off, else the level. uc: Unicorn, now and next in us, next = the 5 or 10 ms timer, irq: Python decides on interrupts.
   flag = something in Python may have asked for one.
   ears: bit mask of boards that hear what `hurt` returns while the others hear the true line. 0 = everybody hears it. */
typedef struct { int v50,on,cut,drive; int (*slice)(int,int); Uart u; void*uc; double now,next; int64_t debt; int flag,pad; } Node;
typedef struct { int64_t k; int v,who; } Byte;                                           /* v: byte, -1-byte = bad stop bit, 256 = glitch */
typedef struct { int64_t a,b; int who,fight; } Over;
typedef struct { int64_t k,tk; int line,nn,tn,tv,twho,twait,nb,no; int (*hurt)(int,int); int (*irq)(int); int (*start)(void*,uint64_t,uint64_t,uint64_t,size_t); int (*rd)(void*,int,void*); int rcs,rip,rfl,bad,ears,heard; Node n[16]; Byte b[512]; Over o[64]; } Wire;
/* Serial unit of the V50, with the driver chip's enable logic of sheet 21: port D0 is copied to DE by U5 when TXD falls, D1 switches the receiver off at once. */
static void uart(Uart*u,int line){
  int t=1;
  if(u->shift>=0){ int b=u->n>>2; t=b==0?0:b<9?u->shift>>(b-1)&1:1; if(++u->n==40){ u->shift=u->hold; u->hold=-1; u->n=0; } }
  if(u->txd&&!t) u->de=u->want;
  u->txd=t; if(u->nre) line=1;
  if(!(u->cmd&4)){ u->rn=-1; return; }
  if(u->wait){ if(line) u->wait=0; return; }
  if(u->rn<0){ if(!line){ u->rn=0; u->rv=0; } return; }
  if((++u->rn&3)!=2) return;
  int b=u->rn>>2;
  if(b==0){ if(line) u->rn=-1; }
  else if(b<9) u->rv|=line<<(b-1);
  else { u->rn=-1; if(u->rx>=0) u->err|=0x10; if(!line){ u->err|=0x20; u->wait=1; } u->rx=u->rv; } }
static void tap(Wire*w,int line,int who){                                                /* a listening adapter: an ordinary serial receiver */
  if(w->twait){ if(line) w->twait=0; return; }
  if(w->tn<0){ if(!line){ w->tn=0; w->tv=0; w->tk=w->k; w->twho=who; } return; }
  if((++w->tn&3)!=2) return;
  int b=w->tn>>2,v;
  if(b==0){ if(!line) return; v=256; } else if(b<9){ w->tv|=line<<(b-1); return; } else { v=line?w->tv:-1-w->tv; w->twait=!line; }
  w->tn=-1; w->b[w->nb++]=(Byte){w->tk,v,w->twho}; }
#ifndef V50
#define V50 1.0      /* instructions of a V50 per microsecond */
#endif
static void cpu(Wire*w,int i){
  Node*n=w->n+i; Uart*u=&n->u; n->now+=1e6/38400; int due=n->now>=n->next; int64_t c=(int64_t)(n->now-n->debt); if(c<26&&!due) return;
  uint64_t v=0; n->debt+=c;
  if(due||n->flag||u->rx>=0||(u->hold<0&&!(u->mask&2)&&(u->cmd&1))){ w->rd(n->uc,w->rfl,&v); if(due||(v&0x200)) w->irq(i); }
  uint64_t cs=0,ip=0; w->rd(n->uc,w->rcs,&cs); w->rd(n->uc,w->rip,&ip);
  int e=w->start(n->uc,(cs&0xffff)*16+(ip&0xffff),0,0,(size_t)(c*V50)); if(e) w->bad=e; }
/* Returns at `end`, after `part` steps, or when the lists are nearly full. */
int wire_run(Wire*w,int64_t end,int part){ int64_t stop=part?w->k+part:end; if(stop>end) stop=end;
  while(w->k<stop){
    int lv=0,who=0,cnt=0;
    for(int i=0;i<w->nn;i++){ Node*n=w->n+i; int d=n->drive,line=n->cut?(d==0?0:1):w->ears>>i&1?w->heard:w->line;       /* cable out: it hears only itself */
      if(!n->on) d=2; else if(n->v50){ if(n->u.cmd&0x10){ n->u.err=0; n->u.cmd&=~0x10; } uart(&n->u,line); d=n->u.de?n->u.txd:2; cpu(w,i); } else d=n->slice(256,line);
      n->drive=d; if(d!=2&&!n->cut){ who|=1<<i; lv|=1<<d; cnt++; } }
    int line=lv&1?0:1;                                                                    /* two drivers fighting: the 0 wins */
    if(cnt>1){ if(w->no&&w->k-w->o[w->no-1].b<=19){ w->o[w->no-1].b=w->k; w->o[w->no-1].fight|=lv==3; } else w->o[w->no++]=(Over){w->k,w->k,who,lv==3}; }
    if(w->hurt){ w->heard=w->hurt(line,who); if(!w->ears) line=w->heard; }
    w->line=line; tap(w,line,who); w->k++;
    if(w->nb>500||w->no>60||w->bad) return 1; }
  return 0; }
int wire_size(void){ return sizeof(Wire); }
