#!/usr/bin/env python3
"""Could a dumper planted in on-chip RAM survive a warm reset and run?

The idea under test (for recovering the dead-A10 V2.07 chip): on a bench board,
run external code in mode 1 (on-chip ROM disabled), fill the 2 KB on-chip RAM
(F780-FF7F) with a dumper and plant the firmware's software-timer callback
pointers (F7E4, F7EC, F7F4) to aim at it, then warm-reset into mode 2/3 (ROM
enabled) so the factory firmware runs with the ROM readable -- hoping it calls
through a planted pointer before it clears RAM.

This builds an instrumented copy of the H8 core and the EVAC board model in a
temp dir (committed files untouched) and, at reset, plants every RAM byte with
0xAA and the three callback slots with a pointer to 0xF790 (inside RAM). Then it
watches, per scenario:

  * ram_exec     - instructions ever fetched from RAM (F780-FF7F): >0 would mean a
                   planted pointer was followed (the idea could work)
  * slotN_clr@   - the step at which each callback slot (F7E4/F7EC/F7F4) is first
                   overwritten by the firmware's init (the sentinel destroyed)
  * I_clr@       - the step at which the firmware first enables interrupts (I=0)
  * first_irq@   - the step at which the first interrupt actually fires

If every slot is cleared BEFORE interrupts are enabled, and ram_exec is 0, the
planted pointers are gone before the only mechanism that could use them (the
maskable timer-callback ISR) can run -- so the idea cannot work.  NMI is a null
vector (0x0002 -> 0x0000) so it is not a route either.

Run from this directory:  python3 self_read_test.py
Needs the ROM at ../../../../Firmware/terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin
"""
import os, tempfile, shutil, subprocess, importlib.util, ctypes

HERE = os.path.dirname(os.path.abspath(__file__))
ROM  = os.path.join(HERE, "../../../../Firmware/terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin")
CORE = os.path.join(HERE, "../../../../Tools/h8338.h")
BOARD= os.path.join(HERE, "evac_board.c")

HDR_GLOBALS = ("\nlong g_ic=0; int g_planted=0;"
               "\nlong g_ram_exec=0; int g_ram_exec_pc=0;"
               "\nlong g_slot_clr[3]={0,0,0}; long g_i_clr=0; long g_first_irq=0;\n")

def patch_header(src):
    s = open(src).read()
    end = s.index("*/") + 2
    s = s[:end] + HDR_GLOBALS + s[end:]
    # count the first interrupt that actually fires
    s = s.replace("I_=1;pc=M[2*vec]<<8|M[2*vec+1];cyc+=20;}",
        "if(!g_first_irq)g_first_irq=g_ic; I_=1;pc=M[2*vec]<<8|M[2*vec+1];cyc+=20;}")
    return s

PROBE = (
 'extern long g_ic; extern int g_planted;\n'
 'extern long g_ram_exec; extern int g_ram_exec_pc;\n'
 'extern long g_slot_clr[3]; extern long g_i_clr; extern long g_first_irq;\n'
 'static const int g_slotaddr[3]={0xF7E4,0xF7EC,0xF7F4};\n'
 'static void board_step(void){\n'
 '  if(!g_planted){ for(int a=0xF780;a<=0xFF7F;a++)M[a]=0xAA;\n'
 '    for(int k=0;k<3;k++){ M[g_slotaddr[k]]=0xF7; M[g_slotaddr[k]+1]=0x90; }\n'
 '    M[0xF790]=0x54; /* rts, harmless if ever executed */ g_planted=1; }\n'
 '  g_ic++;\n'
 '  if(pc>=0xF780&&pc<=0xFF7F){ g_ram_exec++; if(!g_ram_exec_pc)g_ram_exec_pc=pc; }\n'
 '  for(int k=0;k<3;k++) if(!g_slot_clr[k] && !(M[g_slotaddr[k]]==0xF7&&M[g_slotaddr[k]+1]==0x90)) g_slot_clr[k]=g_ic;\n'
 '  if(!g_i_clr && I_==0) g_i_clr=g_ic;\n'
 '}\n'
 'long emu_steps(void){return g_ic;}\n'
 'long emu_ram_exec(void){return g_ram_exec;}\n'
 'int  emu_ram_exec_pc(void){return g_ram_exec_pc;}\n'
 'long emu_slot_clr(int k){return (k>=0&&k<3)?g_slot_clr[k]:-1;}\n'
 'long emu_i_clr(void){return g_i_clr;}\n'
 'long emu_first_irq(void){return g_first_irq;}\n')

def patch_board(src, hdr_name):
    s = open(src).read()
    s = s.replace('#include "../../../../Tools/h8338.h"', '#include "%s"' % hdr_name)
    s = s.replace(
        'static void board_step(void){ if(pc==0x7d9c&&(M[0]<<8|M[1])==0x15e)lg(6,R[6],1); }',
        PROBE)
    # reset the probe globals in board_reset so scenarios do not accumulate
    s = s.replace('.v4_stuck=-1,.vv1_stuck=-1,.pir_force=-1};}',
        '.v4_stuck=-1,.vv1_stuck=-1,.pir_force=-1};'
        ' g_ic=0;g_planted=0;g_ram_exec=0;g_ram_exec_pc=0;'
        'g_slot_clr[0]=g_slot_clr[1]=g_slot_clr[2]=0;g_i_clr=0;g_first_irq=0;}')
    return s

def main():
    tmp = tempfile.mkdtemp(prefix="evac_selfread_")
    try:
        open(os.path.join(tmp, "h8338_probe.h"), "w").write(patch_header(CORE))
        open(os.path.join(tmp, "evac_probe.c"), "w").write(patch_board(BOARD, "h8338_probe.h"))
        so = os.path.join(tmp, "evac_probe.so")
        subprocess.run(["gcc", "-O2", "-shared", "-fPIC", "-o", so,
                        os.path.join(tmp, "evac_probe.c"), "-lm"], check=True)
        spec = importlib.util.spec_from_file_location("evac_sim", os.path.join(HERE, "evac_sim.py"))
        m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
        data = open(ROM, "rb").read()
        print("Planted: all RAM F780-FF7F = 0xAA; callback slots F7E4/F7EC/F7F4 -> 0xF790 (in RAM).")
        print("Question: is any planted pointer followed (ram_exec>0), or are the slots cleared")
        print("before interrupts are enabled (slotN_clr < I_clr)?\n")
        print("%-14s %8s %9s  %8s %8s %8s  %8s %9s"
              % ("scenario","steps","ram_exec","slot0_clr","slot1_clr","slot2_clr","I_clr","first_irq"))
        for name in ["sc_cold_nolv", "sc_hot_nolv", "sc_vent_nolv", "sc_vent_lv", "sc_lvmode"]:
            s = getattr(m, name)(data, so); L = s.L
            for f in ("emu_steps","emu_ram_exec","emu_slot_clr","emu_i_clr","emu_first_irq"):
                getattr(L, f).restype = ctypes.c_long
            L.emu_ram_exec_pc.restype = ctypes.c_int
            L.emu_slot_clr.argtypes = [ctypes.c_int]
            rx = L.emu_ram_exec()
            tail = ("  RAM-EXEC at %04X!" % L.emu_ram_exec_pc()) if rx else ""
            print("%-14s %8d %9d  %8d %8d %8d  %8d %9d%s"
                  % (name, L.emu_steps(), rx,
                     L.emu_slot_clr(0), L.emu_slot_clr(1), L.emu_slot_clr(2),
                     L.emu_i_clr(), L.emu_first_irq(), tail))
    finally:
        shutil.rmtree(tmp, ignore_errors=True)

if __name__ == "__main__":
    main()
