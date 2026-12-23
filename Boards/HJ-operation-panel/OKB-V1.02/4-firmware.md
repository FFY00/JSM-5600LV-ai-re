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
| A/D | AN0 and AN1 scanned all the time (ADCSR 71) |
| Watchdog | None |

## RS-232 protocol

One byte per message in both directions. No checksum, no acknowledgement, no repeat. All numbers are hex.

### Panel to PC

| Byte | Meaning | Address |
|---|---|---|
| 00–03 | XY, TZ, R, FINE SHIFT pressed | 0DA2–0DC0 |
| 04–09 | VIEW, SCAN1–4, FREEZE | 0D2A–0D5C |
| 0A | PHOTO | 0DC8 |
| 0B–10 | STIG, INST MAG, COARSE, ACB, AUTO STIG, AUTO FOCUS | 0D66–0D98 |
| 20 / 21 | Contrast or stigmator X, + / − | 0B62 |
| 22 / 23 | Brightness or stigmator Y, + / − | 0B92 |
| 24 / 25 | Magnification, + / − | 0C98 |
| 26 / 27 | Focus, + / − | 0CC8 |
| 30–37 | [Joystick](2-operation.md#joystick), slow | 0DE0 |
| 38–3F | Joystick, fast | 0DE0 |
| 40 | Joystick centred: stop | 0DE0 |
| FF 31 30 32 39 37 31 32 30 32 | Answer to FF: "102" "971202" | 103A |

The direction signs are how `OKB.EXE` uses the codes. *[D]*

### PC to panel

*[F: 0F12; E: `leds`]*

| Off / on | LED | | Off / on | LED |
|---|---|---|---|---|
| 00 / 01 | XY | | 12 / 13 | FREEZE |
| 02 / 03 | TZ | | 14 / 15 | PHOTO |
| 04 / 05 | R | | 16 / 17 | STIG. Off: green pair. On: yellow pair |
| 06 / 07 | FINE SHIFT | | 18 / 19 | INST MAG |
| 08 / 09 | VIEW | | 1A / 1B | COARSE |
| 0A / 0B | SCAN1 | | 1C / 1D | ACB |
| 0C / 0D | SCAN2 | | 1E / 1F | AUTO STIG |
| 0E / 0F | SCAN3 | | 20 / 21 | AUTO FOCUS |
| 10 / 11 | SCAN4 | | FF | Version request |

22 to FE are ignored. 600 commands without a pause were all carried out. *[E: `burst`]*

**The same number means different things in each direction.** `04` from the panel is the VIEW key, but `04` to the panel switches the R LED off.

## Routines

| Address | Name | Purpose |
|---|---|---|
| 0A22 | main | Set up, then loop: send a key, carry out one PC byte |
| 0A48 | app_setup | LEDs off, start the two timed tasks |
| 0AD2 | hw_setup | Ports, timers, A/D, serial port |
| 0BC2 | key_scan | Matrix scan and three-scan filter |
| 0CF8 | key_send | Key pattern to code, once per press |
| 0B62, 0B92, 0C98, 0CC8 | isr_irq6, 7, 2, 1 | Knobs |
| 0B3A | isr_adc_joystick | Stores AN0 and AN1 |
| 0DE0 | joystick_task | Average, zones, send on change |
| 0F12 | pc_command | LED commands and version |
| 08C4, 0908, 0896 | isr_rx, rx_get, rx_count | Receive queue |
| 093A, 0990 | isr_tx, tx_put | Send queue |
| 09EE | isr_rx_error | Receive error |

The full list is [names.txt](listings/names.txt). Routines with `unused` in their name are library code that is never started.

## Variables

| Address | Contents |
|---|---|
| FD80–FDAF | Timer task slots |
| FDB0–FDB9 | Send queue, 10 bytes. Write position FDFA, read position FDFB |
| FDBA–FDF9 | Receive queue, 64 bytes. Read position FDFC, write position FDFD |
| FDFE | Accepted key pattern. 0FFF = none |
| FE00, FE02 | Previous two scans |
| FE04, FE05 | Latest AN0, AN1 |
| FE06 | Key already sent |
| FE07 | Knob interrupt busy. Key scan waits |
| FE08–FE0F, FE10–FE17 | Last joystick samples |
| FE18 | Last joystick code |
| below FF1A | Stack |

## Firmware faults

1. **Old bytes can be sent again.** The send interrupt allows other interrupts before it moves its read position. *[F: 096E, 0976]* If a longer one, such as the joystick task, runs in that gap, the same byte goes out twice. The read position can then pass the write position, and the whole 10-byte queue is sent again: old keys, knob steps and joystick codes. In the emulator about 21 of 8000 slow knob steps did this. *[E: `replay`]* The rate depends on the real chip's serial timing, which is assumed, so **it is not confirmed on hardware**.
2. **A full send queue can be lost completely.** The test for "full" is wrong when the read position is 0. *[F: 0990–09BE]* One more byte then makes the queue look empty. It needs about ten waiting bytes, for example two knob steps during a version answer. *[E: `overflow`]* Unlikely in normal use.
3. **The main program and interrupts share `tx_put` without protection.** A key and a knob step at the same instant can overwrite each other. *[F: 0990; I]*
4. **DSR and CTS are driven although they are inputs in the circuit.** *[F: 0AE2]* See [serial port](1-hardware.md#serial-port).
5. An unused timer handler at 07F0 ends with the wrong return instruction. It never runs.

## PC program

`OKB.EXE`, from `Software/JSM-5610LV-software/5610E_Ver526/sem.z`. *[D]*

| Address | Purpose |
|---|---|
| 401630 | Reads the panel every 10 ms and acts on the bytes |
| 402C70 | Start check with FF, version |
| 404270 | Opens the COM port |
| 404F10 | Reads which stage axes are fitted |

## Emulator

The real program runs on a model of the board. Build and run from this folder:

```bash
gcc -O2 -w -shared -fPIC -o tools/okb_board.so tools/okb_board.c -lm
```

```bash
python3 tools/okb_sim.py ../../../Firmware/FFY00/HJ/OKB-HJ-U6-V1.02-PS00014.bin tools/okb_board.so
```

Add scenario names to run only some: `power version keys twokeys short knobs fast joystick leds burst stuck txrace replay overflow`. Results are in [emulator-timelines.txt](listings/emulator-timelines.txt).

**Limits of the model:** the serial chip takes over a waiting byte after one bit time, which is an assumption. Keys do not bounce, and the joystick is noise-free.

The listing was compared with a second disassembler (rizin): 1552 instructions and 408 branches, no differences.
