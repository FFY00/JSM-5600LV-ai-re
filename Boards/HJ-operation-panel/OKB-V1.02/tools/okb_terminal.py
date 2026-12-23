#!/usr/bin/env python3
"""Test the real operation panel from any PC with a serial port (needs pyserial).
usage: okb_terminal.py PORT [log.txt]      PORT is COM1, /dev/ttyUSB0 ...
Asks for the version, switches every LED on for a moment, then names every byte the panel sends
until Ctrl+C. Bursts that look like the replay fault are marked (not when all bytes are equal). Close OKB.EXE first."""
import sys,time
KEYS='XY TZ R FINE_SHIFT VIEW SCAN1 SCAN2 SCAN3 SCAN4 FREEZE PHOTO STIG INST_MAG COARSE ACB AUTO_STIG AUTO_FOCUS'.split()
KNOB=('contrast','brightness','magnification','focus')
JOY=('AN0 low','AN0 high','AN1 low','AN1 high','both low','AN0 low, AN1 high','AN0 high, AN1 low','both high')
def name(b):
    if b<=0x10: return 'key '+KEYS[b]
    if 0x20<=b<=0x27: return 'knob %s %s'%(KNOB[(b-0x20)>>1],'-' if b&1 else '+')
    if 0x30<=b<=0x3f: return 'joystick %s, %s'%(JOY[b&7],'fast' if b&8 else 'slow')
    return 'joystick centred' if b==0x40 else 'start of version answer' if b==0xff else 'unknown'
def version(p):
    p.reset_input_buffer(); p.write(b'\xff'); r=p.read(10)
    return r[1:].decode('ascii','replace') if len(r)==10 and r[0]==0xff else None
def main(p,log=None):
    v=version(p); print('version answer:',v or 'NONE: check supply, cable and U9')
    for i,n in enumerate(KEYS):
        print('LED',n); p.write(bytes((2*i+1,))); time.sleep(.4); p.write(bytes((2*i,)))
    print('Now use the keys, knobs and joystick. Ctrl+C ends.'); t0=time.time(); last=0; w=[]
    while True:
        b=p.read(1)
        if not b: continue
        t=time.time()-t0; w=(w if t-last<.02 else [])[-10:]+[b[0]]; last=t
        s='%9.3f  %02X  %s%s'%(t,b[0],name(b[0]),'   <- burst, possible replay fault' if len(w)==11 and w[0]==w[1]==w[10] and len(set(w))>1 else ''); print(s,flush=True)
        if log: log.write(s+'\n'); log.flush()
if __name__=='__main__':
    import serial
    try: main(serial.Serial(sys.argv[1],9600,timeout=.5,rtscts=False,dsrdtr=False),open(sys.argv[2],'w') if len(sys.argv)>2 else None)
    except KeyboardInterrupt: pass
