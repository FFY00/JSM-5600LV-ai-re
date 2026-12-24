# Firmware reference

Addresses are ROM addresses in `Output/Firmware/FFY00/HJ/OKB-HJ-U6-V1.02-PS00014.bin`. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## Processor

| Item | Value |
|---|---|
| MCU | H8/330, 16 KB program memory, 512 bytes RAM |
| Program | 0100–1201. The rest is empty |
| Clock | 9.8304 MHz |
| Serial | 9600 baud, 8N1 (BRR 01, SMR 02) *[F: 0B26]* |
| TMR0 A | 1.667 ms, 16 ticks: key scan every 26.7 ms *[F: 0AAA]* |
| TMR1 A | 208 µs, 24 ticks: joystick every 5 ms *[F: 0ABE]* |
| Interrupts | IRQ1, 2, 6, 7 on falling edges, TMR0 A, TMR1 A, serial, A/D |
| A/D | AN0 and AN1, one scan for each joystick run, every 5 ms *[F: 0B3A, 0EFC]* |
| Watchdog | None |

## RS-232 protocol

All bytes, the timing and what a replacement panel or program must do are in [5-protocol.md](5-protocol.md).

## Start and main loop

1. `reset` sets the stack to FF1A. `ram_init` clears FD80–FE19. *[F: 0100, 119A]* Its copy of start values is empty, but the loop still runs once and writes FFFF to FD80. This is harmless.
2. `hw_setup` sets the ports and starts the timers, the A/D converter and the serial port.
3. `app_setup` switches the LEDs and starts the two timed tasks.
4. `main` repeats for ever: send a waiting key, then carry out one byte from the PC. *[F: 0A2C–0A44]*

Everything else happens in interrupts. The program never sleeps and never checks itself.

| Register | Value | Meaning |
|---|---|---|
| SYSCR | C5 | RAM on. The standby bit is set, but no sleep instruction exists |
| P1, P2, P3, P8 | outputs | LEDs, handshake lines, columns. P8 is low until the first scan |
| P4, P6, P9 | inputs | Rows, encoders |
| TMR0 TCR | 12 | Clock / 64, cleared after 256 counts |
| TMR1 TCR | 11 | Clock / 8, cleared after 256 counts |
| ISCR, IER | C6 | IRQ1, 2, 6, 7 on falling edges |
| ADCSR | 71 | One scan of AN0 and AN1, interrupt at the end |
| BRR, SMR, SCR | 01, 02, 70 | 9600 baud, 8N1. The send interrupt is on only while bytes wait |

## Routines

| Address | Name | Purpose |
|---|---|---|
| 0100 | reset | Stack, RAM, then `main` |
| 0A22 | main | Set up, then the endless loop |
| 0A48 | app_setup | LEDs off, start the timed tasks |
| 0AD2 | hw_setup | Ports, timers, A/D, serial port |
| 0114, 0254 | tmr0_setup, tmr1_setup | Load the timer registers |
| 0130, 0270 | tmr0a_start_task, tmr1a_start_task | Register a task: routine, ticks between runs, number of runs (FF = for ever) |
| 01F6 | isr_tmr0a_key_scan_tick | Every 1.667 ms. Every 16th time runs `key_scan` |
| 0334 | isr_tmr1a_joystick_tick | Every 208 µs. Every 24th time runs `joystick_task` |
| 0BC2 | key_scan | Matrix scan and three-scan filter |
| 0CF8 | key_send | Accepted pattern to code, once per press |
| 0B62, 0B92, 0C98, 0CC8 | isr_irq6, 7, 2, 1 | One knob step: read B, send the code |
| 0B3A | isr_adc_joystick | Stores AN0 and AN1, stops the converter |
| 0DE0 | joystick_task | If a new scan is ready: average, zones, send on change, start the next scan |
| 0F12 | pc_command | LED commands and version answer |
| 0846 | sci_setup_9600 | Serial port |
| 08C4, 0896, 0908 | isr_rx, rx_count, rx_get | Receive queue |
| 0990, 093A | tx_put, isr_tx | Send queue |
| 09EE | isr_rx_error | Clears framing, parity and overrun errors. The damaged byte is dropped |
| 010C, 0110 | irq_disable, irq_enable | Interrupts off and on |
| 119A | ram_init | Clears the variables |
| 11E0, 11CC | save_regs, restore_regs | Used by the compiler at the start and end of a routine |
| 019C, 02DC, 0392–0845 | names ending in `unused` | Library for timers that this program never starts. Nothing calls it, and the emulator never ran it |

`joystick_task` contains a wait for the A/D converter (0DF2) and `key_scan` and `key_send` a wait for a busy knob (0C48, 0D1C). None of them ever takes effect. *[E: `coverage`]* The names used in the listing are in [names.txt](listings/names.txt).

## Variables

| Address | Contents |
|---|---|
| FD80, 82, 84, 86 | Key scan task: ticks between runs (16), ticks counted, runs left (FF = for ever), routine |
| FD88, 8A, 8C, 8E | The same for the joystick task (24 ticks) |
| FD90–FDAF | The same for four timers that are not used |
| FDB0–FDB9 | Send queue, 10 bytes |
| FDBA–FDF9 | Receive queue, 64 bytes. No check for full |
| FDFA, FDFB | Send queue: write position, read position |
| FDFC, FDFD | Receive queue: read position, write position |
| FDFE | Accepted key pattern. High byte: column (0 A, 1 B, 2 C). Low byte: rows, 0 = pressed. 0FFF = none |
| FE00, FE02 | Previous two scans |
| FE04, FE05 | Latest AN0, AN1 (high 8 bits, 0–255) |
| FE06 | 1 = accepted key already sent |
| FE07 | Knob interrupt running. Always 0 when anything else looks at it |
| FE08–FE0F, FE10–FE17 | Last eight samples of AN0, AN1 |
| FE18 | Last joystick code |
| up to FF19 | Stack. Lowest use seen is FEC8, so 175 bytes are spare *[E: `limits`]* |

## Timing

| What | Time |
|---|---|
| Interrupts switched off | at most 126 µs *[E: `limits`]* |
| Knob step to reading its direction | at most 115 µs *[E: `limits`]* |
| One byte on the line | 1.04 ms |
| Key press to first bit | 54 to 80 ms |
| Joystick move to first bit | up to about 45 ms |

## Firmware faults

### 1. Old codes are sent again (replay)

**Cause.** The send interrupt `isr_tx` does this in the wrong order *[F: 093A–0980]*:

1. It gives the byte to the serial chip (0964, 096A).
2. It allows other interrupts (096E).
3. Only then it stores the new read position (0978).

If the joystick task or the key scan falls due before that, it runs at 096E and takes about 120 µs. By then the serial chip is ready again, and a second send interrupt starts inside the first. It sends **the same byte again** and moves the read position. The first one then moves it once more, past the write position. The queue now looks almost full, and all ten places are sent.

Example, one focus step (`26`) after steps of other knobs: `26 26 24 20 22 24 20 22 24 20 26`. The first two are the new byte, the rest are old ones. *[E: `cause`]*

| Where the joystick task strikes | Result, 10 queue positions tried |
|---|---|
| 093A–096E | Whole queue sent again in 10 of 10 |
| 0972–0976 | Byte doubled in 10 of 10 |
| 0978–0980, only when the queue wraps | One wrong byte from the receive queue |
| after 0980 | No fault |

In ten minutes of very busy random use, 383 bytes too many came out for 15513 keys and knob steps. With the correction below it was none. *[E: `soak`]*

**How often** depends on how fast the serial chip takes over a byte. [The manual](../../../Research/operation-panel.md#processor-h8330) does not say. *[E: `timing`]*

| Take-over after | 1200 slow knob steps | 300 keys |
|---|---|---|
| Half a bit or one bit | 2 replays | none |
| Next edge of the bit clock | 114 replays, 9 doubled | none |
| 64 to 128 clocks | 118 to 136 replays | 27 to 33 wrong |
| Next edge of the 16x clock | 457 replays, 147 doubled | 152 wrong |

The panel was sold and used for years, so the lines with wrong keys are unlikely. *[I]* A [log of a real panel](3-troubleshooting.md#open-questions) would settle it.

**Effect on the PC.** *[E: `replayed` in the PC results]*

- Old knob steps are counted again. Old PHOTO, FREEZE or STIG keys act again.
- Later in use the last joystick code in the queue is the true one, so nothing keeps moving.
- **Just after start the queue still holds the version answer `31 30 32 39 37 …`.** The PC takes these digits as joystick codes. The image shift then starts and does not stop, and PHOTO, ACB, auto and stage keys are ignored. **Moving the joystick once and letting go cures it.**

**Possible cure, tried only in the emulator.** Replace the four bytes `5E 00 01 10` at 096E with `00 00 00 00`. Interrupts then stay off until the routine ends, and the fault is gone at every serial timing tried: 0 replays in 8000 steps. Keys, knobs, joystick and LEDs still pass all tests. Faults 2 to 6 stay. The program is inside U6, so this needs a second, empty chip of the same type, a programmer and a socket adapter. [What to buy, and the read lock to avoid](../../../Research/operation-panel.md#buying-and-programming-a-new-one). **Keep the original chip.** `OKB.EXE` does not check the program.

### 2. A second key can send the first key again

`key_send` reads the key pattern and then the "already sent" flag, and the key scan can run in between. *[F: 0CFC–0D06]* If a second key is pressed while the first is held, the **first** key is then sent again and the second is lost. In the emulator this happened in 62 of 900 tries (7 %). *[E: `rollover`]* It does not depend on the serial chip, so **real panels must do it too**. It needs the second key in a column that wins over the first: C over B over A.

### 3. A held key can act twice

One scan without contact counts as "released" at once, while pressing needs three scans. *[F: 0C7A]* If a worn contact opens during a scan, the key is sent again within 80 ms. An opening of 5 ms does it in about 1 of 5 cases, 27 ms or more always. *[E: `bounce`]*

### 4. A full send queue is lost

The test for "full" is wrong when the read position is 0. *[F: 0990–09BE]* One more byte then makes the queue look empty. It needs about ten waiting bytes, for example two knob steps during a version answer. *[E: `overflow`]* A joystick stop can be among the lost bytes. *[E: `stoploss`]*

### 5. A knob step during a key can spoil the key

The main program and the interrupts share `tx_put` without protection. *[E: `putrace`]*

| A knob step or joystick code arrives at | Result |
|---|---|
| 09C2–09C8 | The key is replaced by an old code |
| 09CC–09D0 | The key is lost |
| 09D2–09DA, only when the queue wraps | The knob step or joystick code is lost. One receive byte is overwritten |

The window is only a few microseconds long, so this is rare. In two runs of ten minutes with very busy random use, one key was lost in total. *[E: `soak`]* A lost joystick stop would be the worst case.

**The queue does not break for good.** This is the same mistake as in the [ACU](../../AT-accessories/ACU-V1.08/4-firmware.md#two-timing-faults), where the queue can stay broken until a reset. Here a knob step was placed at every instruction of `tx_put`, with all ten queue positions. *[E: `queuebreak`]*

| The main program was queueing | Cases | Wrong bytes at that moment | Queue still wrong afterwards |
|---|---|---|---|
| A key code | 274 | 54 | **0** |
| The version answer | 1150 | 222 | **0** |

The reason is that each entry here is a single byte. In the ACU a message has several bytes, so its parts can get mixed. *[I]*

**The second ACU fault, an output that lands in the wrong place, does not exist here.** The panel has no address bus for its outputs. Each LED has its own pin and is switched by one instruction that cannot be interrupted, and the interrupts write only to the key columns (port 8). *[F: 0F1A–1032, 0BCA–0C3A]* Every kind of interrupt was tried inside the LED commands: 0 wrong LEDs in 1916 cases. *[E: `outrace`]*

### 6. The joystick zones have no dead band

A new code is sent every time the average crosses a zone border, however little. *[F: 0DE0]* A joystick that rests exactly on a border, with 20 mV of noise, sends about 20 codes per second. *[E: `edge`]* Each one makes `OKB.EXE` ignore the rest of the panel for 100 ms. **With `OKB.EXE` 5.26 only 10 of 25 key presses and 62 of 200 knob steps then arrived.** *[E: `edge` in the PC results]* 50 mV away from the border nothing happens.

### 7. Smaller ones

- DSR and CTS are driven although they are inputs in the circuit. *[F: 0AE2]* See [serial port](1-hardware.md#serial-port).
- An unused timer handler at 07F0 ends with the wrong return instruction. It never runs.

## PC program

`OKB.EXE` has 68 routines of its own. All were matched between 5.26 and 4.04, and only five differ. *[D]*

| | 5.26 (2002) | 4.04 (2000) |
|---|---|---|
| Work routine 401630 | Called by a Windows timer every 10 ms | Own thread, runs all the time |
| Start check | 402C70: up to 16 times | 402CC0: once |
| Opens the port | 404270: 16 tries, 1 s apart | 404180: one try |
| DTR and RTS | Off | Left at the Windows default, probably on |
| Waiting | Sleeps | Loads the processor fully |

Meaning of keys, knobs and joystick is identical. Both original programs were run against the emulated panel and did the same in all tests except the start. *[[results](listings/pc-program-results.txt)]*

| Address in 5.26 | Purpose |
|---|---|
| 401630 | Reads the panel and acts on the bytes |
| 402070 | Sends summed knob steps to the microscope |
| 402C70 | Start check with FF, version |
| 404270 | Opens the COM port |
| 404F10 | Reads which stage axes are fitted |
| 4030E0 | Single-step version of the knob code. Never called |

## Emulator

The real program runs on a model of the board. Build and run from this folder:

```bash
gcc -O2 -w -shared -fPIC -o tools/okb_board.so tools/okb_board.c -lm
```

```bash
python3 tools/okb_sim.py ../../../Firmware/FFY00/HJ/OKB-HJ-U6-V1.02-PS00014.bin tools/okb_board.so
```

Add scenario names to run only some: `power version keys twokeys short knobs fast joystick leds burst stuck txrace replay overflow cause timing rollover putrace limits errors bounce stoploss edge soak queuebreak outrace coverage`. All together take several minutes. They are independent, so they can run side by side. Results are in [emulator-timelines.txt](listings/emulator-timelines.txt).

JEOL's own `OKB.EXE` can run against the emulated panel, without Windows (needs `unicorn` and `pefile`):

```bash
python3 tools/okb_pc.py OKB.EXE ../../../Firmware/FFY00/HJ/OKB-HJ-U6-V1.02-PS00014.bin tools/okb_board.so
```

Scenarios: `start late keys blocked knobs joystick nudge lostkeys edge unplug replayed stray`. Results are in [pc-program-results.txt](listings/pc-program-results.txt). Its Windows, port and `SEM32.DLL` parts are stand-ins.

**Limits of the model:** the serial chip takes over a waiting byte after one bit time unless a scenario says otherwise, which is an assumption. Joystick noise is added only in `edge`. The filters at the knobs are not modelled.

The listing was compared with a second disassembler (rizin): 1552 instructions and 408 branches, no differences.
