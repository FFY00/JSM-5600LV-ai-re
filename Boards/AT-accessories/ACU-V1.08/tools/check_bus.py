#!/usr/bin/env python3
"""Compare the bus accesses of the ACU program with the equations of the four GALs.

1. Finds every call of the bus routines 2410 (write) and 25CC (read) in the listing.
2. Runs all emulator scenarios, takes every state of ports 1 and 3, and feeds it to the
   decoded equations. Reports which chip selects became active, and on which address.

Build with -DBUSLOG:  gcc -O2 -shared -fPIC -DBUSLOG -o acu_buslog.so acu_board.c -lm
Run:                  python3 check_bus.py ROM ./acu_buslog.so
"""
import collections,os,re,subprocess,sys
here=os.path.dirname(os.path.abspath(__file__))
rom,so=sys.argv[1:3]
eq={}
for l in open(os.path.join(here,'../../GALs/equations.txt')):
    m=re.match(r'(!n\w+)\s*=\s*(.*)',l) or re.match(r'()\s+#\s*(.*)',l)
    if m:
        if m[1]: name=m[1][1:]; eq[name]=[]
        eq[name].append([t.strip() for t in m[2].split('&')])
def low(n,s): return any(all(s[t.lstrip('!')]!=t.startswith('!') for t in term) for term in eq[n])

listing=[l for l in open(os.path.join(here,'../listings/ACU-AT-U44-V1.08.asm')) if re.match(r'[ *][0-9a-f]{4}:',l)]
sites={l[1:5] for l in listing if re.search(r'jsr @h(2410|25cc)$',l.strip())}
print('call sites in the program:',len(sites))
ports=[l[1:5] for l in listing if re.search(r',@P[13]DR$|#\d,@P[13]DR',l.strip())]
print('writes to ports 1 and 3 outside 2410-26A4:',[p for p in ports if not '2410'<=p<='26a4'])

r=subprocess.run([sys.executable,'-B',os.path.join(here,'acu_sim.py'),rom,so],capture_output=True,text=True)
latched=0xff; prev=0xff; active=collections.Counter(); groups=collections.Counter(); states=0; last=set()
for l in r.stderr.splitlines():
    if not l.startswith('BUS'): continue
    p3,p1=(int(x,16) for x in l.split()[1:3]); states+=1
    s={'EXT':bool(p3&128),'nRD':bool(p3&64),'nWE':bool(p3&32),'nAL':bool(p3&16)}
    for b in range(4): s['ADD%d'%b]=bool(p3>>b&1)
    s['nINT_ENA']=not low('nINT_ENA',s)
    for n in ('nCD0','nCD1','nCD2','nCD3'): s[n]=not low(n,s)
    intal=not low('nINT_AL',s)
    if intal and not prev: latched=p1             # U25 takes the address when /AL rises
    prev=intal
    for b in range(2,8): s['A%d'%b]=bool(latched>>b&1)
    # chips behind U36 see the gated strobes
    t=dict(s,nWE=not low('nINT_WE',s),nRD=not low('nINT_RD',s))
    if not s['nINT_ENA'] : groups[p3&15]+=1
    if low('nEXT_CD',s): groups['EXT']+=1
    now={n for n in ('nWR_U21','nVERT_CS','nHOR_CS','nVERT_UPD','nHOR_UPD','nWR_RELAYS','nRD_STATUS','nRD_DIPSW','nWR_24V') if low(n,t)}
    for n in now-last: active[(n,'CD%d'%(p3&3),'%02X'%latched)]+=1
    last=now
print('bus states checked:',states)
print('groups used while the internal bus is open:',dict(groups))
print('chip selects that became active:')
for (n,g,a),c in sorted(active.items(),key=lambda x:(x[0][1],x[0][2])): print('  %s %s  %-11s %5d times'%(g,a,n,c))
