# Reverse engineering tools

Tools that are not tied to one board. Board-specific parts live with the board, for example [`../Boards/FH-vacuum/EVAC-V2.01/tools`](../Boards/FH-vacuum/EVAC-V2.01/tools).

| File | Use |
|---|---|
| `h8dis.py` | Disassembler for Hitachi H8/338 dumps (H8/300 instruction set) |
| `h8pseudo.py` | Turns the same dumps into rough pseudo-C. A reading aid, not compilable |
| `h8dis_check.py` | Compares a listing with rizin's H8/300 disassembler |
| `h8338.h` | H8/338 emulator core, in C. Needs a small board file |
| `busdecode.py` | Turns a recording of the RS485 bus between the boards into readable lines, or listens live |
| `v50dis.py` | Disassembler for NEC V50 programs (NM board FIS CPU, CD board AUTO CPU). Joins the two EPROMs too |
| `v50join.py` | Checks a new pair of V50 program dumps for reading faults, then joins them. 32 KB files are joined with a warning |
| `v50boot.py` | Runs a V50 program's start-up and saves the memory, so `v50dis.py` can show variables and strings |
| `v50dis_check.py` | Compares a V50 listing with `ndisasm` |
| `galdis.py` | Turns GAL16V8 fuse maps (`.jed`) into logic equations or Verilog, and checks dumps for damage |
| `galcheck.py` | Checks `galdis.py` with a second, separately written model of the chip, for every input. Needs `numpy` |
| `m6809dis.py` | Disassembler for Motorola 6809 programs (EF motor stage board) |
| `m6809.h` | 6809 emulator core, in C. Needs a small board file |
| `isz_extract.py` | Unpacks InstallShield 3 archives (`.z`), as used by the JEOL PC software |

Python 3 is enough for most. `h8dis_check.py` needs `rizin`, `v50dis_check.py` needs `ndisasm`, and the H8 emulator needs a C compiler. `v50dis.py` and `m6809dis.py` need the Python package `capstone`, and `v50boot.py` needs `unicorn`.

Ghidra and REA do not support the H8/300. They do support the V50, as 16-bit x86.

## Disassemble a dump

Run from this folder. Only the first 48 KB of a dump is read, because the rest is filler.

```bash
python3 h8dis.py ../Firmware/terminus/BJ/HT-BJ-U21-V1.18-PS00010.bin /tmp/ht.asm
```

```bash
python3 h8pseudo.py ../Firmware/terminus/BJ/HT-BJ-U21-V1.18-PS00010.bin /tmp/ht.c
```

```bash
python3 h8dis_check.py /tmp/ht.asm ../Firmware/terminus/BJ/HT-BJ-U21-V1.18-PS00010.bin
```

`h8pseudo.py` takes an optional third file with names, one `hexaddress name` per line.

Code is found by following the vector table, calls, jump tables and the usual start of a routine. Anything not reached is printed as `.data`, so look there for missed code.

**Checked against rizin, with no differences in operation, registers or branch targets:**

| Dump | Instructions |
|---|---|
| FH-U16 (EVAC) | 12,865 |
| CD-U17 (EOS) | 13,920 |
| FP-U9 (LV) | 5,480 |
| BJ-U21 (HT) | 4,716 |

## Disassemble a V50 program

The V50 runs 8086 code, and its two EPROMs hold the even and odd bytes. Run from this folder.

```bash
python3 v50dis.py --bin /tmp/fis.bin ../Firmware/terminus/NM/FIS-CPU-NM-U28-V1.32-TR0101-001.bin ../Firmware/terminus/NM/FIS-CPU-NM-U31-V1.32-TR0101-001.bin /tmp/fis.asm
```

For readable strings and variables, run the start-up first and give its memory to the disassembler. `--ds` is the data segment that the program loads into DS.

```bash
python3 v50boot.py --until F911:0008 /tmp/fis.bin /tmp/fis.ram
```

```bash
python3 v50dis.py --ds 40 --ram /tmp/fis.ram --names ../Boards/NM-image-processor/FIS-V1.32/tools/names.txt /tmp/fis.bin /tmp/fis.asm
```

`--ports` lists every I/O port and the places that use it. "Places to check" are addresses where two readings of the bytes overlap.

**Checked against ndisasm, with no differences in length, operation or branch targets:**

| Program | Instructions | Routines | Places to check |
|---|---|---|---|
| FIS CPU V1.32 (NM U28, U31) | 16,319 | 502 | 0 |
| FIS CPU V3.14 (NP U20, U21) | 19,497 (2 not compared) | 496 | 0 |
| V50-AUTO (CD board) | 43,471 | 1,082 | 9 |

The two programs come from the same Microsoft C compiler, and the switch table search depends on that.

## Emulate a dump

`h8338.h` has the processor and the few peripherals the EVAC firmware needs. The comment at its top lists what is missing. A board file supplies the ports, the A/D inputs and anything connected to them:

```c
#include "h8338.h"
static void board_reset(void){}
static u8   board_read(u16 a,u8 v){ return a==0xFFB6||a==0xFFB7 ? 0xff : v; }  /* P3 and P4 high */
static void board_write(u16 a,u8 v){ if(a==0xFFB2&&M[a]!=v) lg(1,M[a],v); }    /* log changes of P1 */
static void board_step(void){}
static void board_time(void){}
static int  board_adc(int ch){ return 128; }
```

```bash
gcc -O2 -shared -fPIC -o board.so board.c
```

Load it from Python with `ctypes`: `emu_init(rom, size)`, `emu_run(seconds)`, `emu_peek(address)`, and `emu_bad()`, which is not 0 after an unknown instruction. `emu_run` and `emu_now` work in `double`. [`evac_board.c`](../Boards/FH-vacuum/EVAC-V2.01/tools/evac_board.c) and [`evac_sim.py`](../Boards/FH-vacuum/EVAC-V2.01/tools/evac_sim.py) are a complete example.

For the serial port at bit level, receiving included, define `SCI_FULL` before the include. [`node.c`](../Communication/inter-board-bus/tools/node.c) uses it to put several boards on one wire.

## Disassemble and emulate a 6809 program

`--code` is where program code may be, `--table` a list of routine addresses. Read both from the dump.

```bash
python3 m6809dis.py ../Firmware/FFY00/EF/JV4.01-EF-IC4.bin /tmp/stage.asm --code 3000-A666 --end AF57 --table AEEA-AF4F --data 33A6-33A9 --data 33B9-33C0 --data 3772-377D --dp 10
```

For `m6809.h`, supply `rd()` and `wr()`, then call `reset6809()` and `step6809()`. [`stage_board.c`](../Boards/EF-motor-stage/STAGE-JV4.01/tools/stage_board.c) is a complete example.

**Checked** with one program only, 11,797 instructions. The core ran all of its commands without an unknown instruction. It has not been compared with another 6809 emulator.

## Decode the bus between the boards

```bash
python3 busdecode.py ../Communication/inter-board-bus/listings/sample-capture.txt
```

It reads text with or without times, raw bytes (`--bin`), or an RS485 adapter (`--listen /dev/ttyUSB0`, needs `pyserial`). It never sends. Quiet turns, searches and repeats are joined into one line, `--all` shows each. How to connect an adapter safely is in the [bus guide](../Communication/inter-board-bus/5-troubleshooting.md#listen-to-the-bus).

**Checked** only with recordings from the [simulated bus](../Communication/inter-board-bus/tools), not on a real microscope.

## Decode a GAL logic chip

```bash
python3 galdis.py ../Firmware/terminus/CD/CD-U7-PA00423.jed
```

```bash
python3 galdis.py --check ../Firmware/*/*/*.jed
```

With `--pins FILE.json` the equations use signal names instead of pin numbers. The files are in each board's `GALs` folder in [`../Boards`](../Boards). `--verilog` writes a model for simulation and `--table` prints a truth table. All three GAL16V8 modes are supported.

**Checked:** the fuse-to-pin map is identical to the one in MAME's `jedutil` for all three modes. The equations of the CD board fit its schematic: for example U7 comes out as the address decoder that the drawing shows.

## Unpack an InstallShield archive

The output folder must exist. All files are listed, but only programs, DLLs and text-like files are written.

```bash
python3 isz_extract.py "../../Software/JSM-5610LV-software/5610E_Ver526/sem.z" /tmp/sem
```
