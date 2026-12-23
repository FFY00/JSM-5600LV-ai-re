#!/usr/bin/env python3
"""Does any EVAC interrupt send a message on the bus?  (EOS send-queue race check.)

The EOS board (both versions) has a rare fault: a message sent from a timer
interrupt within ~0.1 ms of a 2-byte reply corrupts the transmit queue, and the
board then sends old or meaningless frames until a reset.  EOS and EVAC share the
same enqueue routine (EVAC 7EF6, containing the ring-buffer write at 7F60) with no
interrupt masking.  The question for EVAC: does any interrupt actually reach the
enqueue, and does the main loop run its own enqueue with interrupts enabled (so a
timer interrupt could cut in and re-enter the queue)?

This builds an instrumented copy of the H8 core and the EVAC board model in a temp
dir (the committed files are not touched) and runs the standard scenarios:

  * inISR        - times the send entry 7D9C was reached while inside an interrupt
  * ISR / caller - which interrupt vector, and which routine called send, each time
  * ML_enq       - instructions executed inside the enqueue [7EF6,7FE4] from the main loop
  * ML_enq_Ion   - of those, how many ran with the interrupt (I) bit clear = enabled
  * IRQ_in_enq   - times an interrupt actually fired while the PC was inside the enqueue

Run from this directory:  python3 send_race_test.py
Needs the ROM at ../../../../Firmware/terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin
"""
import os, sys, tempfile, shutil, subprocess, importlib.util, ctypes

HERE = os.path.dirname(os.path.abspath(__file__))
ROM  = os.path.join(HERE, "../../../../Firmware/terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin")
CORE = os.path.join(HERE, "../../../../Tools/h8338.h")
BOARD= os.path.join(HERE, "evac_board.c")

HDR_GLOBALS = ("\nint g_isr_depth=0,g_send_in_isr=0,g_last_isr_entry=0;"
               "\nint g_isr_log[64],g_caller_log[64],g_isr_log_n=0,g_enq_interrupted=0;"
               "\nlong g_enq_ml_total=0,g_enq_ml_iclear=0;\n")

def patch_header(src):
    s = open(src).read()
    end = s.index("*/") + 2
    s = s[:end] + HDR_GLOBALS + s[end:]
    s = s.replace("I_=1;pc=M[2*vec]<<8|M[2*vec+1];cyc+=20;}",
        "if(pc>=0x7ef6&&pc<=0x7fe4)g_enq_interrupted++; "
        "I_=1;pc=M[2*vec]<<8|M[2*vec+1];cyc+=20;g_isr_depth++;g_last_isr_entry=pc;}")
    s = s.replace("case 0x56:setccr(pop()>>8);pc=pop();return 10;",
        "case 0x56:setccr(pop()>>8);pc=pop();if(g_isr_depth>0)g_isr_depth--;return 10;")
    return s

def patch_board(src, hdr_name):
    s = open(src).read()
    s = s.replace('#include "../../../../Tools/h8338.h"', '#include "%s"' % hdr_name)
    s = s.replace(
        'static void board_step(void){ if(pc==0x7d9c&&(M[0]<<8|M[1])==0x15e)lg(6,R[6],1); }',
        'extern int g_isr_depth,g_send_in_isr,g_last_isr_entry,g_isr_log[],g_caller_log[],g_isr_log_n,g_enq_interrupted;\n'
        'extern long g_enq_ml_total,g_enq_ml_iclear;\n'
        'static void board_step(void){\n'
        '  if(pc>=0x7ef6&&pc<=0x7fe4&&g_isr_depth==0){ g_enq_ml_total++; if(I_==0)g_enq_ml_iclear++; }\n'
        '  if(pc==0x7d9c&&(M[0]<<8|M[1])==0x15e){\n'
        '    if(g_isr_depth>0){ int ret=(M[R[7]]<<8)|M[R[7]+1];\n'
        '      if(g_isr_log_n<64){ g_isr_log[g_isr_log_n]=g_last_isr_entry; g_caller_log[g_isr_log_n]=ret; g_isr_log_n++; }\n'
        '      g_send_in_isr++; }\n'
        '    lg(6,R[6],1);} }\n'
        'int emu_send_in_isr(void){return g_send_in_isr;}\n'
        'int emu_isr_log_n(void){return g_isr_log_n;}\n'
        'int emu_isr_log(int i){return (i>=0&&i<g_isr_log_n)?g_isr_log[i]:-1;}\n'
        'int emu_caller_log(int i){return (i>=0&&i<g_isr_log_n)?g_caller_log[i]:-1;}\n'
        'int emu_enq_interrupted(void){return g_enq_interrupted;}\n'
        'long emu_enq_ml_total(void){return g_enq_ml_total;}\n'
        'long emu_enq_ml_iclear(void){return g_enq_ml_iclear;}')
    s = s.replace('.v4_stuck=-1,.vv1_stuck=-1,.pir_force=-1};}',
        '.v4_stuck=-1,.vv1_stuck=-1,.pir_force=-1};'
        ' g_isr_depth=0;g_send_in_isr=0;g_last_isr_entry=0;g_isr_log_n=0;'
        'g_enq_interrupted=0;g_enq_ml_total=0;g_enq_ml_iclear=0;}')
    return s

def main():
    tmp = tempfile.mkdtemp(prefix="evac_race_")
    try:
        open(os.path.join(tmp, "h8338_probe.h"), "w").write(patch_header(CORE))
        open(os.path.join(tmp, "evac_probe.c"), "w").write(patch_board(BOARD, "h8338_probe.h"))
        so = os.path.join(tmp, "evac_probe.so")
        subprocess.run(["gcc", "-O2", "-shared", "-fPIC", "-o", so,
                        os.path.join(tmp, "evac_probe.c"), "-lm"], check=True)
        spec = importlib.util.spec_from_file_location("evac_sim", os.path.join(HERE, "evac_sim.py"))
        m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
        data = open(ROM, "rb").read()
        print("%-14s %6s %10s %10s %9s  send-in-interrupt events (ISR vector / caller)"
              % ("scenario", "inISR", "ML_enq", "ML_enq_Ion", "IRQ_in_enq"))
        for name in ["sc_cold_nolv", "sc_hot_nolv", "sc_vent_nolv", "sc_vent_lv", "sc_lvmode"]:
            s = getattr(m, name)(data, so); L = s.L
            for f in ("emu_send_in_isr", "emu_isr_log_n", "emu_isr_log", "emu_caller_log",
                      "emu_enq_interrupted"): getattr(L, f).restype = ctypes.c_int
            for f in ("emu_enq_ml_total", "emu_enq_ml_iclear"): getattr(L, f).restype = ctypes.c_long
            for f in ("emu_isr_log", "emu_caller_log"): getattr(L, f).argtypes = [ctypes.c_int]
            ev = ["%04X/%04X" % (L.emu_isr_log(i), L.emu_caller_log(i)) for i in range(L.emu_isr_log_n())]
            print("%-14s %6d %10d %10d %9d  %s"
                  % (name, L.emu_send_in_isr(), L.emu_enq_ml_total(), L.emu_enq_ml_iclear(),
                     L.emu_enq_interrupted(), " ".join(ev) if ev else "-"))
    finally:
        shutil.rmtree(tmp, ignore_errors=True)

if __name__ == "__main__":
    main()
