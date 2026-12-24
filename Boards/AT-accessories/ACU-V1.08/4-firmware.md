# Firmware reference

Addresses are ROM addresses in `Output/Firmware/terminus/AT/ACU-AT-U44-V1.08-PS00021.bin`. Source marks are explained in the [README](README.md#how-far-to-trust-each-statement).

Every routine, table and variable is named in [tools/symbols.txt](tools/symbols.txt), and the [pseudo-C](listings/ACU-AT-U44-V1.08.pseudo.c) uses the names. No reachable code is left unexplained.

## Processor

| Item | Value |
|---|---|
| MCU | Hitachi H8/338, mode 3, 9.8304 MHz internal clock |
| Code | 0104–3D4D. The rest of the first 32 KB is empty (FF). The dump beyond C000 is filler |
| Stack, RAM | Stack from FF80 down. Variables F780–F927. At reset 0118 clears F784–F927 and loads F780–F783 with 00 00 FF FF from ROM 0100 |
| TMR1 | One count every 104 µs, cleared by compare B at F0: **25.1 ms**. Compare A calls 3260. This is the only timer in use |
| TMR0, free-running timer | Set up at 2E34, never started |
| Serial | SCI0, 9600 baud, 8N1 |
| Watchdog | None. A program that hangs stays hung until a reset |

## Memory map

| Address | Contents |
|---|---|
| 0000–0103 | Vectors, and at 0100 the start values of F780–F783. Used: reset 0104, serial receive 1348, serial transmit 0F2A, TMR1 compare A 0786 |
| 0104, 0118 | Reset, clear the RAM |
| 0190–0353 | Arithmetic: 16 × 16 multiply, 32 / 16 divide, signed and unsigned |
| 035A–0C61 | Timer library, six equal channels. Five are never started |
| 0C62–1A53 | Bus driver and message queues |
| 1A54–3C97 | The application |
| 3C98–3D2B | X-ray input selection |
| 3D2C, 3D34, 3D3C | Tables of the BCX routines for 7200–7203, 721x and 722x, 7230–7238 |

## Routines

| Address | Purpose |
|---|---|
| 26A6 | Main loop and message dispatch |
| 2EE4 | Start-up: waits for 6000, reads S1, sets up the options |
| 2E34 | Ports, timers and serial port |
| 3260 | Reads the inputs, called every 25 ms |
| 2410, 25CC | Write, read on the internal bus |
| 0F2A, 1348 | Bus transmit and receive interrupts |
| 18A0 | Queues a message |
| 2B24, 309C, 30E4, 2D30, 2AE0 | Set up BCX, PCD, VSITF, ESITF, DMASW |
| 1FA4, 1E44, 3C98, 1D6C | BCX 7200 to 7203: on or off, beam mode, X-ray input, signal |
| 1B42, 2248, 1BE4, 22EE | BCX 721x and 722x: hor gain, vert gain, hor offset, vert offset |
| 2016, 2114, 214C, 1AC8, 1B14, 1C86, 1D10 | BCX 7230, 7231, 7232, 7233, 7235, 7236, 7238: calibration |
| 2394, 23D2 | 99xx and 9Axx: X and Y positions |
| 37BC, 3A66, 3558 | BCX line, spot and area calculation |
| 3194 | PCD in and out |
| 3C1A | HT READY relays |
| 2A52, 2986 | External scan on or off, channel |
| 1A54 | DMASW line |

**Never used:**

| Address | What it is |
|---|---|
| 389C | An older area calculation. It uses other constants for scan mode 1, 2 and the rest (last 4Bxx message, F857), and the gain presets of 7233 and 7235. So these messages have no effect in V1.08 |
| 36BC, 373C, 3B1A, 3B9A | Each stores one entry of a 6 × 4 word table (F898, F868, F8F8, F8C8). Nothing reads the tables |
| 1AF6, 1CF2 | Messages 7234 and 7237: empty |

## Variables

| RAM | Meaning |
|---|---|
| F780, F781, F830 | Last values written to U20, U24, U21 |
| F782, F863, F862 | Input readings: accepted, previous, newest |
| F784–F7B3 | Six timers, 4 words each: period, tick, repeats left (0 = stopped, 255 = for ever), routine. TMR1 A is F794 |
| F7B4–F7D3 | Transmit ring, 32 bytes. Read position F7D5, write position F7D8 |
| F7DA–F7F9 | List of boards found on the bus |
| F7FB–F81A | Receive ring, 32 bytes. Positions F822, F823. F81B holds the position of a frame not yet accepted |
| F81E, F81F | Address the turn is passed to, own address (32) |
| F820, F821 | Character count since the last event, bus state |
| F824 | Retries when the turn is passed on |
| F826, F7FA | Bytes left in the frame, its length (FF = none) |
| F828, F82A, F82C, F82E | DAC values: hor offset, hor gain, vert offset, vert gain |
| F831 | BCX has asked for the scan |
| F832–F838 | X start, X end, Y start, Y end |
| F83E–F84E | Calibration, see [BCX](2-operation.md#bcx-x-ray-and-beam-position-s1-1) |
| F852, F854 | Steps per 100 pixels, horizontal and vertical |
| F85A, F85B | ESITF channel, external scan asked |
| F85C–F860 | Option enabled: BCX, PCD, VSITF, ESITF, DMASW |
| F783, F861 | PCD commanded in. State: 0 out, 1 in by others, 2 in as commanded |
| F864–F867 | Lock message pending, LV mode, HT ready, vent locked |

## Bus driver

The state is in F821. The driver is the same design as in the other H8/338 boards. The [bus reference](../../../Communication/inter-board-bus/2-protocol.md) explains the protocol.

| State | Meaning |
|---|---|
| FA | Bus lost. Sends FA after every 102 characters of silence (0.11 s) until it is asked to join |
| F5 | Waits for its own address in the search for boards |
| FD | Takes the list of boards |
| F3 | Waits for its turn |
| F4, F2 | Receives a frame. After a frame, waits for a possible refusal |
| F1, F0 | Sends a frame. Waits 12 characters for a refusal, then counts it as delivered |
| FC | Passes the turn on. After 10 tries without a reaction it goes to FA |
| F9 | Refuses a frame |
| FE, FB | Only for the board with address 20 (FIS). Never entered here |

| Situation | What the driver does |
|---|---|
| Wrong checksum, or 3 bytes or less free in the receive ring | Refuses with F9 |
| Frame longer than 8 bytes | Skips it without a refusal |
| Its own frame is refused | Sends it again |
| A second F1 frame straight after a frame, with no other byte between | Skips it as a repeat. On the real bus a turn byte always comes between |
| Transmit ring full (30 bytes, six 4-byte messages) | **The message is lost.** The command itself is still carried out. Only the start announcements 72FF to 76FF wait for space |
| No turn for a long time, but the bus is alive | Messages wait in the ring |

*[F: 0F2A–1A53; E: checks `damaged_frames`, `lost_messages`, `flood`, `turn_refused`, `bus_lost_and_back`]*

## RS485 messages

Bus address 32. The [bus reference](../../../Communication/inter-board-bus/README.md) covers all boards. The frame is described in the [EVAC reference](../../FH-vacuum/EVAC-V2.01/4-firmware.md#rs485-bus). Data frames carry no address, so every board sees every message. Values are hexadecimal. "+ n" is a 16-bit value after the message.

| Received | From | Meaning |
|---|---|---|
| 6000 | EOS | **Start.** Sent at every kV change. Later ones are ignored |
| 6F32 | any | Report version. Answer EF32 0100 0898 1023 |
| 63xx | EVAC | Vacuum state. 6304 = HT READY |
| 4404 / other 44xx | EVAC | LV mode / not LV |
| 5A04 / 5A02 | EOS | External scan on / off |
| 7200 + 0, 1 | host | BCX off, on |
| 7201 + 0, 1, 2 | host | Line, spot, area |
| 7202 + 0, 1 | host | X-ray input 1, 2 |
| 7203 + 0, 1, 2 | host | Video, ratemeter |
| 7204 + 0, 1 | host | LINE10, LINE80 setting |
| 7210–7213 + n | host | Set hor gain, vert gain, hor offset, vert offset. Above 0FFF only the low 12 bits count *[E: `dac_values_too_large`]* |
| 7220–7223 + n | host | Change the same by a signed byte |
| 7230 + n, H, V | host | Set SPOT1 (0) or SPOT2 (1) |
| 7231 + n | host | Choose SPOT1 (0) or SPOT2 (1) for 7232 |
| 7232 | host | Store the present offsets for that spot. **Store SPOT1 first, then SPOT2:** the steps per pixel are calculated only when SPOT2 is stored, or by 7230 |
| 7233 + n, H, V | host | Set two gain presets. Used only by unused code. 7235 stores the present gains there |
| 7236 + 0, V, gain | host | Set LINE10. 7236 + 1, H sets its horizontal offset. 10 and 11 (hexadecimal) do the same for LINE80 |
| 7238 | host | Store the present offsets and vertical gain for LINE10 or LINE80, whichever 7204 chose last |
| 7300 / 7301 | host | Cup out / in |
| 7500 / 7501 | host | External scan off / on |
| 7510–7512 | host | External scan channel 1 to 3 |
| 7600 / 7601 | host | DMASW line low / high |
| 9900, 9901, 9A00, 9A01 + n | host | X start, X end, Y start, Y end |

| Sent | Meaning |
|---|---|
| 72FF–76FF | Option present |
| 5A01 / 5A00 | Ask EOS for external scan on / off |
| 7200 + 4, 2 | BCX on, off |
| 7201 + 80, 81, 82 | Line, spot, area set |
| 7202 + 2, 4 (one byte) | X-ray input 1, 2 |
| 7203 + 80, 81, 82 | Signal selected |
| 7290–7293 + n | Hor gain, vert gain, hor offset, vert offset |
| 7302, 7304, 7314, 73EF | See [PCD](2-operation.md#pcd-probe-current-detector-s1-2) |
| 7400 / 7401 | Allow / inhibit vent |
| 7502 / 7504 | External scan off / on |
| 7520–7527 | Channels asking, bits 0 to 2 = CH1 to CH3 |
| 7590–7592 | Channel selected |
| 75EF | External scan refused |

"host" means a request from the PC, sent on by FIS unchanged. EOS also sends 7202 itself, for signals 05 and 06. *[F: EOS V1.23 4DCE, 4DEE]*

**The PC program 5.26 has functions for 72xx, 73xx, 75xx, 99xx and 9Axx, but none for 74xx or 76xx.** So DMASW can be switched only with the general function `sem_SendTestCom`, or by the ACU itself together with the PCD. *[PC: all functions]*

Messages 7204, 7230 to 7238, 99xx and 9Axx are not answered. *[E: `bcx_steps_and_store`]*

### Missing and wrong values

| Case | Result |
|---|---|
| A value outside the lists above | Ignored without an answer. 33 such messages were tested *[E: `unknown_values`]* |
| **Exception: 7201 with 3 or more** | **Writes leftover values to all four DAC settings and answers with a meaningless 7201.** Do not send it |
| 7200, 7201, 7203, 7210 or 99xx without the value | Treated as 0 |
| 73, 75 or 76 with no second byte | Ignored |
| 5A04 or 5A02 twice | A second 5A04 gives 7504 again. A second 5A02 is ignored |

The PC program has log texts for the same items (`BcxMode`, `PcdWarning`, `EsitfPort`, `EsitfErr`, `VsitfStatus`, `VentLockMode`), which supports the meanings above. *[PC: SEMMGR32.EXE]*

## Two timing faults

Every 25 ms a timer interrupt reads the inputs (3260). It uses the same send queue and the same internal bus as the main program, and neither is protected against that. Both faults were made to happen in the emulator with the real firmware. Neither has been seen on a real board.

**1. The send queue can break.** The same fault was found in [EOS](../../CD-electron-optics/EOS-V1.34/4-firmware.md). The interrupt sends a message when an option input changes: a device asks for external scan, stops asking, or changes its video input, or the cup moves. If the main program is putting its own message in the queue at that moment, the two overwrite each other. *[F: 3260 calls 0E28 at 32DE–34F0; 18A0 reads the write position at 18FA and stores it at 1970; E: `send_queue_race`]*

| Message of the main program | Result |
|---|---|
| 2 bytes, for example 7401 (block venting) | The queue survives, but messages are lost or mixed. In one case 7401, 7521, 7590 and 5A01 were all replaced by a single 7501. **EVAC then never hears of the vent lock** |
| 4 bytes (BCX answers) or 8 bytes (version answer) | **The queue breaks.** The ACU sends wrong or empty messages at its turns, some of them up to 256 characters (0.27 s) long. **In some cases it stops the whole bus,** see below |

- With a broken queue the ACU still carries out commands, but its own reports are lost or wrong, the vent lock included.
- Of 3,035 broken queues, 78 % found their place again within 160 turns, with a few new messages in between. 14 % still sent wrong messages, and 8 % were stuck. The queue is only cleared at 0E6E, so a stuck one needs a reset or power-off. *(An earlier version of this page said that nearly all need a reset. That test cut long wrong messages off after 45 ms, which a real bus does not do.)*
- The dangerous time is about 0.07 ms, and an input must change in the same 25 ms step. **So it is very rare.** With only S1-3 and S1-4 ON, the version request is the only command that can break the queue.

### A broken queue can stop the bus, and with it HT OFF from the PC

> **Yes, the ACU can get there by itself.** If the broken queue makes it read FF or FE as a length, it blocks the bus for good. **HT OFF from the PC then does not work. Switch HT off with the key,** then reset the ACU or switch the microscope off.

| Length byte | What the ACU does *[F: 1188–11E4]* |
|---|---|
| FF | Sends an empty message, `F1 00`, at every turn. The reading position never moves |
| FE | Sends the same 256 bytes again and again, and never gives up the line |

**The program was not changed or forced.** Only the moment of the command was varied, in steps of 10 µs around a real input change. *[E: `acu_stuck.py`, [results](listings/stuck-queue.txt); 150 random histories per line]*

| Switches, and the answer being stored | Broken queues | Stuck |
|---|---|---|
| S1-3 and S1-4 ON (terminus' board), version request soon after the start | 661 | **63, all at FF** |
| All five ON, the same | 822 | **113, all at FF** |
| All five ON, version request after other work | 654 | 7, all at FF |
| All five ON, BCX command 7210 to 7213, any value | 462 | 15, all at FF |
| The same, value ending in FF or FE | 436 | **41: 23 at FF, 18 at FE** |

- **Where the FF comes from:** the ACU announces its options with `72FF` to `76FF` after every start, and these bytes stay in the 32-byte ring until new messages overwrite them. The answers to 7210 to 7213 carry a 12-bit gain or offset, and its low byte can be FF or FE too.
- **HT OFF:** five of these rings were copied into the ACU of the [simulated microscope](../../../Communication/virtual-microscope/README.md), with HT on. In 10 of 10 tries HT was still on 40 s after HT OFF in the program. *[E: `acu_stuck_ht_off.py`]*
- **How likely:** the command must arrive in the same 25 ms step as an input change. Even then the bus stops only about once in 6,000 times for the first line, and once in 9,000 for the last. *[C: average length of the dangerous time, 4.2 and 2.7 µs, divided by 25.1 ms]* So nobody may ever see it.
- **When it could happen:** the PC asks all boards for their version when it starts. **Do not switch or plug an external scan device while the PC program is starting.** With BCX, avoid doing so while gain or offset is being adjusted.
- Messages of 2 bytes cannot break the ring, because every message in the interrupt has 2 bytes as well. The interrupt at 3260 is the only one that sends. *[F]*
- Not searched: two input changes in a row at the dangerous moment, and a mixture with other boards that are faulty.

**2. An output command can be lost.** The interrupt changes the address on the internal bus while it reads the inputs. If the main program is writing an output at that moment, the byte goes to the wrong address. **No input has to change for this.** *[F: 2410 and 25CC both set P1 and P3; E: `write_race`]*

| Output | Lost or wrong, commands at random moments |
|---|---|
| HT READY relays (63xx) | 32 of 48,000 |
| PCD cup (7300, 7301) | 38 of 36,000 |
| DMASW (7600, 7601) | 19 of 36,000 |
| BCX position, one DAC (7212) | 56 of 36,000 |
| External scan channel (7510–7512) | 23 of 36,000 |

The program believes the output was set, and answers as usual. The next command for the same output repairs it. **With HT READY it matters most: the contacts can stay closed after the vacuum was lost,** until EVAC reports its next state.

## Running the tools

Run from the project folder. `acu_board.c` uses the emulator core in `Output/Tools`.

```bash
gcc -O2 -shared -fPIC -o /tmp/acu_board.so "Output/Boards/AT-accessories/ACU-V1.08/tools/acu_board.c" -lm
```

```bash
python3 -B "Output/Boards/AT-accessories/ACU-V1.08/tools/acu_sim.py" "Output/Firmware/terminus/AT/ACU-AT-U44-V1.08-PS00021.bin" /tmp/acu_board.so vent_lock
```

Without a scenario name it runs all 19 in a few seconds.

| Tool | Use |
|---|---|
| `acu_sim.py` | 19 situations as timelines ([output](listings/emulator-timelines.txt)) |
| `acu_checks.py` | Pass or fail tests of failures, wrong frames and every order of commands ([output](listings/checks.txt)). Same two arguments. The order tests take several minutes |
| `acu_stuck.py` | Can a broken send queue stop the bus by itself? ROM, `acu_board.so`, number of histories ([output](listings/stuck-queue.txt)). 150 take 2.5 minutes on 12 or more cores |
| `acu_stuck_ht_off.py` | Does HT OFF still work with such a queue? Needs the PC software, see the [simulated microscope](../../../Communication/virtual-microscope/README.md). 4 minutes |
| `real_bus.py` | The ACU on one simulated wire with the programs of FIS V3.14, AUTO V2.05, EOS V1.34, HT V1.21 and EVAC V2.01 ([output](listings/real-bus.txt)). No arguments. Needs python3 with unicorn |
| `check_bus.py` | Compares the bus accesses with the GAL equations. Its header shows how to build and run it |

`acu_board.c` adds the serial port and the board to the emulator core in `Output/Tools`.
