#!/usr/bin/env python3
"""Can an interrupt lose or misdirect a valve/pump/heater write?  (ACU write_race check.)

The ACU board (V1.08) has a timing fault: an input interrupt changes an external
bus-address latch while the main program is writing an output, so the output lands
at the wrong address (about 1 in 1500).  Does EVAC have anything like it?

EVAC's outputs are plain H8 port bits, not an addressed external latch:
  P1DR (FFB2), P2DR (FFB3, bits 0-5), P8DR (FFBF), P9DR (FFC1).
Every valve/pump/heater write in the firmware is a single atomic bset/bclr
instruction (e.g. VV3 = `bclr #2,@P2DR`), which the H8 runs as one uninterruptible
read-modify-write.  The only multi-instruction read-modify-write on an output port
is `P2DR = (P2DR & 0x3F) | 0x40` (set/clear bit 6, the RS485 driver enable), done by
the main loop (7E46..7E4C) and by the transmit interrupt (805C); both keep bits 0-5.

This builds an instrumented copy of the core and board model in a temp dir (the
committed files are untouched) and runs the standard scenarios, reporting:

  * valve_MAIN - writes that CHANGE a valve/pump bit, from the main program
  * valve_ISR  - writes that CHANGE a valve/pump bit from inside an interrupt (want 0)
  * bit6_ISR   - writes that change P2DR bit 6 (driver enable) from an interrupt (normal)
  * bit6_race  - times an interrupt fired inside the main loop's bit-6 RMW window 7E46..7E4C

valve_ISR = 0 everywhere means no interrupt ever touches a valve/pump bit, so an
output write cannot be lost or misdirected by an interrupt.  bit6_race counts the one
shared read-modify-write; a hit there would only drop a driver-enable toggle (one RS485
frame), never a valve.

Run from this directory:  python3 output_write_test.py
"""
import os, sys, tempfile, shutil, subprocess, importlib.util, ctypes

HERE = os.path.dirname(os.path.abspath(__file__))
ROM  = os.path.join(HERE, "../../../../Firmware/terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin")
CORE = os.path.join(HERE, "../../../../Tools/h8338.h")
BOARD= os.path.join(HERE, "evac_board.c")

def patch_header(src):
    s = open(src).read()
    end = s.index("*/") + 2
    s = (s[:end] +
         "\n\nint g_isr_depth=0,g_bit6_race=0;\nlong g_valve_isr=0,g_valve_main=0,g_bit6_isr=0;\n" +
         s[end:])
    s = s.replace("I_=1;pc=M[2*vec]<<8|M[2*vec+1];cyc+=20;}",
        "if(pc>=0x7e46&&pc<=0x7e4c)g_bit6_race++; "
        "I_=1;pc=M[2*vec]<<8|M[2*vec+1];cyc+=20;g_isr_depth++;}")
    s = s.replace("case 0x56:setccr(pop()>>8);pc=pop();return 10;",
        "case 0x56:setccr(pop()>>8);pc=pop();if(g_isr_depth>0)g_isr_depth--;return 10;")
    return s

def patch_board(src, hdr):
    s = open(src).read()
    s = s.replace('#include "../../../../Tools/h8338.h"', '#include "%s"' % hdr)
    s = s.replace('   case 0xFFB2: if(M[a]!=v)lg(1,M[a],v); break;',
        '   case 0xFFB2: if(M[a]!=v){ if(g_isr_depth>0)g_valve_isr++; else g_valve_main++; lg(1,M[a],v);} break;')
    s = s.replace('   case 0xFFB3: if((M[a]^v)&0x3f)lg(2,M[a],v); break;',
        '   case 0xFFB3: if((M[a]^v)&0x3f){ if(g_isr_depth>0)g_valve_isr++; else g_valve_main++; lg(2,M[a],v);}'
        ' if((M[a]^v)&0x40&&g_isr_depth>0)g_bit6_isr++; break;')
    s = s.replace('   case 0xFFBF: if(M[a]!=v)lg(3,M[a],v); break;',
        '   case 0xFFBF: if(M[a]!=v){ if(g_isr_depth>0)g_valve_isr++; else g_valve_main++; lg(3,M[a],v);} break;')
    s = s.replace('   case 0xFFC1: if((M[a]^v)&0xb8)lg(4,M[a],v); break;',
        '   case 0xFFC1: if((M[a]^v)&0xb8){ if(g_isr_depth>0)g_valve_isr++; else g_valve_main++; lg(4,M[a],v);} break;')
    s = s.replace('static void board_step(void)',
        'extern int g_isr_depth,g_bit6_race; extern long g_valve_isr,g_valve_main,g_bit6_isr;\n'
        'long emu_valve_isr(void){return g_valve_isr;}\n'
        'long emu_valve_main(void){return g_valve_main;}\n'
        'long emu_bit6_isr(void){return g_bit6_isr;}\n'
        'int emu_bit6_race(void){return g_bit6_race;}\n'
        'static void board_step(void)')
    s = s.replace('.v4_stuck=-1,.vv1_stuck=-1,.pir_force=-1};}',
        '.v4_stuck=-1,.vv1_stuck=-1,.pir_force=-1};'
        ' g_isr_depth=0;g_valve_isr=0;g_valve_main=0;g_bit6_isr=0;g_bit6_race=0;}')
    return s

def main():
    tmp = tempfile.mkdtemp(prefix="evac_outw_")
    try:
        open(os.path.join(tmp, "h8338_probe.h"), "w").write(patch_header(CORE))
        open(os.path.join(tmp, "evac_probe.c"), "w").write(patch_board(BOARD, "h8338_probe.h"))
        so = os.path.join(tmp, "evac_probe.so")
        subprocess.run(["gcc", "-O2", "-shared", "-fPIC", "-o", so,
                        os.path.join(tmp, "evac_probe.c"), "-lm"], check=True)
        spec = importlib.util.spec_from_file_location("evac_sim", os.path.join(HERE, "evac_sim.py"))
        m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
        data = open(ROM, "rb").read()
        print("%-16s %11s %10s %9s %10s" % ("scenario", "valve_MAIN", "valve_ISR", "bit6_ISR", "bit6_race"))
        ti = tr = 0
        for name in ["sc_cold_nolv", "sc_hot_nolv", "sc_vent_nolv", "sc_vent_lv", "sc_lvmode"]:
            s = getattr(m, name)(data, so); L = s.L
            for f in ("emu_valve_main", "emu_valve_isr", "emu_bit6_isr"): getattr(L, f).restype = ctypes.c_long
            L.emu_bit6_race.restype = ctypes.c_int
            vm, vi, b6, br = L.emu_valve_main(), L.emu_valve_isr(), L.emu_bit6_isr(), L.emu_bit6_race()
            ti += vi; tr += br
            print("%-16s %11d %10d %9d %10d" % (name, vm, vi, b6, br))
        print("\nTOTAL valve/pump writes in interrupt context:", ti)
        print("TOTAL interrupts inside the main-loop bit-6 RMW window:", tr)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)

if __name__ == "__main__":
    main()
