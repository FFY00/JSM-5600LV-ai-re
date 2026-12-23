# RS-232 protocol, and how to build or reuse a panel

Everything needed to use this panel with other software, or to connect your own panel to `OKB.EXE`. All numbers in code style are hex. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## Line

- 9600 baud, 8 data bits, no parity, 1 stop bit, no handshake. *[F: 0B26]*
- One byte is one message, in both directions. The only longer message is the version answer.
- No checksum, acknowledgement or repeat. Nothing is sent when idle, so a dead cable cannot be noticed.
- A damaged byte is dropped by the panel. The next one works. *[E: `errors`]*

**The same number means different things in each direction.** `04` from the panel is the VIEW key. `04` to the panel switches the R LED off.

## Panel to PC

| Byte | Meaning | Firmware |
|---|---|---|
| `00` `01` `02` `03` | Keys XY, TZ, R, FINE SHIFT | 0DA2–0DC0 |
| `04` | Key VIEW | 0D2A |
| `05` `06` `07` `08` | Keys SCAN1 to SCAN4 | to 0D54 |
| `09` | Key FREEZE | 0D5C |
| `0A` | Key PHOTO | 0DC8 |
| `0B` `0C` `0D` | Keys STIG, INST MAG, COARSE | 0D66–0D98 |
| `0E` `0F` `10` | Keys ACB, AUTO STIG, AUTO FOCUS | 0D66–0D98 |
| `20` / `21` | Contrast or stigmator X, + / − | 0B62 |
| `22` / `23` | Brightness or stigmator Y, + / − | 0B92 |
| `24` / `25` | Magnification, + / − | 0C98 |
| `26` / `27` | Focus, + / − | 0CC8 |
| `30` to `37` | [Joystick](2-operation.md#joystick), slow | 0DE0 |
| `38` to `3F` | The same eight directions, fast | 0DE0 |
| `40` | Joystick centred: stop | 0DE0 |
| `FF 31 30 32 39 37 31 32 30 32` | Answer to `FF`: "102" "971202" | 103A |

`11`–`1F`, `28`–`2F` and `41`–`FF` do nothing in `OKB.EXE`. *[E: `stray`]* The + and − signs are how `OKB.EXE` uses the codes. *[D]*

## PC to panel

*[F: 0F12; E: `leds`]*

| Off / on | LED | | Off / on | LED |
|---|---|---|---|---|
| `00` / `01` | XY | | `12` / `13` | FREEZE |
| `02` / `03` | TZ | | `14` / `15` | PHOTO |
| `04` / `05` | R | | `16` / `17` | STIG. Off: green pair. On: yellow pair |
| `06` / `07` | FINE SHIFT | | `18` / `19` | INST MAG |
| `08` / `09` | VIEW | | `1A` / `1B` | COARSE |
| `0A` / `0B` | SCAN1 | | `1C` / `1D` | ACB |
| `0C` / `0D` | SCAN2 | | `1E` / `1F` | AUTO STIG |
| `0E` / `0F` | SCAN3 | | `20` / `21` | AUTO FOCUS |
| `10` / `11` | SCAN4 | | `FF` | Version request |

`22` to `FE` are ignored. LED commands need no pause: 600 in a row were all carried out. *[E: `burst`]*

## Use this panel with other software

1. Open the port with DTR and RTS **on**. The panel then has no clash on [DSR and CTS](1-hardware.md#serial-port). *[I]*
2. Wait about one second after switching the panel on. It sends `3C 34 40` by itself. *[E: `power`]*
3. Send `FF` and wait for all ten bytes (about 11 ms) before sending `FF` again. Without the pause only the first request gets a full answer. *[E: `errors`]*
4. Set every LED you want. After power-on all are off except the green pair.
5. Avoid `FF` while somebody uses the panel. See [firmware fault 4](4-firmware.md#4-a-full-send-queue-is-lost). Treat each key byte as "pressed". There is no release byte.
6. Add up knob bytes. A fast turn sends up to 960 per second.
7. On a joystick byte start moving. On `40` stop. **Add your own time limit to every movement,** because a dead cable sends no `40`. JEOL's program has none. Asking for the version during a movement shows that the panel is alive, but with two knob steps at the same moment it can itself lose the `40` (4 of 120 tries). *[E: `stoploss`]*
8. Expect [old codes](4-firmware.md#firmware-faults) now and then. Two rules catch most of it:
   - Drop everything after a doubled byte if about ten bytes follow without a gap.
   - Ignore a second identical key byte within about 100 ms.

[`tools/okb_terminal.py`](tools/okb_terminal.py) is a small example that does steps 1 to 5 and names every byte. It was tested against the emulated panel, not on a real one. It needs `pyserial`:

```bash
python3 tools/okb_terminal.py /dev/ttyUSB0 log.txt
```

## Connect your own panel to `OKB.EXE`

Only three wires are needed: TXD, RXD and 0 V. `OKB.EXE` never looks at the handshake lines. *[D: 404270]* On socket Q+7 pin 2 is data to the PC, pin 3 data from the PC and pin 5 is 0 V. *[S: 78]* These are true RS-232 levels, so a microcontroller needs a level converter such as a MAX232.

Your panel must:

1. **Answer `FF` within 500 ms** with `FF` and nine more bytes. `OKB.EXE` shows characters 1–3 as version and 4–9 as date (YYMMDD). It accepts any text. *[D: 402C70]*
2. Be ready before `OKB.EXE` starts. Version 5.26 tries for about 16 s, [4.04](4-firmware.md#pc-program) for only half a second.
3. Send **`40` after every joystick movement**, also after a reset or a loss of contact. Nothing else stops the stage or image.
4. Send a joystick byte only on a change. Each one makes `OKB.EXE` [ignore keys and knobs for 100 ms](2-operation.md#joystick). Repeating it would block them.
5. Hold a joystick direction for more than 100 ms. Shorter ones do nothing. *[E: `nudge`]*
6. Not change its own LEDs on a key press. The PC sends the LED command if it accepts the key.
7. Ignore LED commands it does not have, and accept them at any time.

Any of the keys, knobs or the joystick may be left out. `OKB.EXE` cannot tell. *[D]*

### What `OKB.EXE` turns the bytes into

This is the list to use if you want to drive the microscope directly instead. The functions are in `SEM32.DLL`, see [replacing the software](../../../Software/5.26/5-replacing-it.md). *[D: 401630, 402070; E: `keys`, `knobs`, `joystick`]*

| Byte | Call or message to the main program |
|---|---|
| `04` | Message 4CB / 4D, 1 or 0 |
| `05`–`08` | Message 4CB / 15, 0 to 3 |
| `09` | Message 4CD / 6, 10001 or 10000 |
| `0A` | Message 4CB / 31 |
| `0C` | `sem_SetInstMagMode` |
| `0E`, `0F`, `10` | Message 4CC / 2, 1, 0 |
| `03` | `sem_ResetFineShift` if FINE SHIFT is already on |
| `00`–`02`, `0B`, `0D` | Nothing. Only the mode and LED change |
| `20`, `21` | `sem_SetContFineRel`, with STIG `sem_SetStigXFineRel` |
| `22`, `23` | `sem_SetBrtFineRel`, with STIG `sem_SetStigYFineRel` |
| `24`, `25` | `sem_SetMagRel` |
| `26`, `27` | `sem_SetOLFineRel`, with COARSE `sem_SetOLCrsRel` |

Knob steps that arrive together are added into one call. Ten quick focus steps give `sem_SetOLFineRel(10)`.

Joystick, with slow = 0 and fast = 1 as the speed:

| Byte | FINE SHIFT: `sem_SetFineShiftPoint(point, speed)` | XY | TZ | R |
|---|---|---|---|---|
| `30` | 3 | `StartStageX(speed,1)` | `StartStageT(speed,1)` | `StartStageR(speed,1)` |
| `31` | 7 | `StartStageX(speed,0)` | `StartStageT(speed,0)` | `StartStageR(speed,0)` |
| `32` | 1 | `StartStageY(speed,1)` | `StartStageZ(speed,1)` | stop |
| `33` | 5 | `StartStageY(speed,0)` | `StartStageZ(speed,0)` | stop |
| `34` | 2 | `StartStageXY(speed,1,1)` | `StartStageTZ(speed,1,1)` | as `30` |
| `35` | 4 | `StartStageXY(speed,1,0)` | `StartStageTZ(speed,1,0)` | as `30` |
| `36` | 8 | `StartStageXY(speed,0,1)` | `StartStageTZ(speed,0,1)` | as `31` |
| `37` | 6 | `StartStageXY(speed,0,0)` | `StartStageTZ(speed,0,0)` | as `31` |
| `40` | 0 (stop) | `StopStage` | `StopStage` | `StopStageR` |
