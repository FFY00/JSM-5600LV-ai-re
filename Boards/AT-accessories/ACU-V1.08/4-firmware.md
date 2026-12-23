# Firmware reference

Addresses are ROM addresses in `Output/Firmware/terminus/AT/ACU-AT-U44-V1.08-PS00021.bin`.

## Processor

| Item | Value |
|---|---|
| MCU | Hitachi H8/338, mode 3, 9.8304 MHz internal clock |
| Code | 0104–3D4D. The other 32 KB of the ROM is empty (FF). The dump beyond C000 is filler |
| Stack, RAM | Stack from FF80 down. Variables F780–F927 |
| TMR1 | 25.1 ms, compare A calls 3260 |
| TMR0, free-running timer | Set up, never used |
| Serial | SCI0, 9600 baud, 8N1 |

## Routines

| Address | Purpose |
|---|---|
| 26A6 | Main loop and message dispatch |
| 2EE4 | Start-up, waits for 6000, reads S1 |
| 3260 | Reads inputs every 25 ms |
| 2410, 25CC | Write, read on the internal bus |
| 0F2A, 1348 | Bus transmit and receive interrupts |
| 18A0 | Queues a message (32-byte buffer) |
| 2B24, 309C, 30E4, 2D30, 2AE0 | Set up BCX, PCD, VSITF, ESITF, DMASW |
| 1FA4, 1E44, 3C98, 1D6C | BCX 7200 to 7203 |
| 37BC, 3A66, 3558 | BCX line, spot and area calculation |
| 3194 | PCD in and out |
| 3C1A | HT READY relays |
| 2A52, 2986 | External scan on or off, channel |
| 1A54 | DMASW line |

The full list is in [tools/symbols.txt](tools/symbols.txt).

**Unused:** 389C (an older area calculation) and 36BC, 373C, 3B1A, 3B9A have no callers. Message 4Bxx is stored in F857, but only 389C reads it. 1AF6 and 1CF2 (messages 7234, 7237) are empty.

## Main variables

| RAM | Meaning |
|---|---|
| F780, F781, F830 | Last values written to U20, U24, U21 |
| F782, F863, F862 | Input readings: accepted, previous, newest |
| F85C–F860 | Option enabled: BCX, PCD, VSITF, ESITF, DMASW |
| F783, F861 | PCD commanded in. State: 0 out, 1 in by others, 2 in as commanded |
| F864–F867 | Lock message pending, LV mode, HT ready, vent locked |
| F85A, F85B | ESITF channel, external scan asked |
| F831 | BCX scan asked |
| F82A, F828, F82E, F82C | DAC values: hor gain, hor offset, vert gain, vert offset |
| F832–F838 | X start, X end, Y start, Y end |
| F83E–F84E | Calibration, see [BCX](2-operation.md#bcx-x-ray-and-beam-position-s1-1) |

## RS485 messages

Bus address 32. The [bus reference](../../../Communication/inter-board-bus/README.md) covers all boards. The frame is described in the [EVAC reference](../../FH-vacuum/EVAC-V2.01/4-firmware.md#rs485-bus). Data frames carry no address, so every board sees every message. Values are hexadecimal. "+ n" is a 16-bit value after the message.

| Received | From | Meaning |
|---|---|---|
| 6000 | EOS | Start |
| 6F32 | any | Report version. Answer EF32 0100 0898 1023 |
| 63xx | EVAC | Vacuum state. 6304 = HT READY |
| 4404 / other 44xx | EVAC | LV mode / not LV |
| 5A04 / 5A02 | EOS | External scan on / off |
| 7200 + 0, 1 | host | BCX off, on |
| 7201 + 0, 1, 2 | host | Line, spot, area |
| 7202 + 0, 1 | host | X-ray input 1, 2 |
| 7203 + 0, 1, 2 | host | Video, ratemeter |
| 7204 + 0, 1 | host | LINE10, LINE80 setting |
| 7210–7213 + n | host | Set hor gain, vert gain, hor offset, vert offset |
| 7220–7223 + n | host | Change the same by a signed byte |
| 7230 + n, H, V | host | Set SPOT1 (0) or SPOT2 (1) |
| 7231, 7232 | host | Choose a spot, store the current offsets for it |
| 7233, 7235 | host | Set or store two gain presets (used only by unused code) |
| 7236 + n, ... | host | Set LINE10 (0, 1) or LINE80 (10, 11) |
| 7238 | host | Store the current line setting |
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

"host" means a request that comes from the PC side. Which board forwards it was not traced, except that EOS itself sends 7202. *[F: EOS 4DCE, 4DEE]*

The PC program has log texts for the same items (`BcxMode`, `PcdWarning`, `EsitfPort`, `EsitfErr`, `VsitfStatus`, `VentLockMode`), which supports the meanings above. *[PC: SEMMGR32.EXE]*

## Running the tools

Run from the project folder. `acu_board.c` uses the emulator core in `Output/Tools`.

```bash
gcc -O2 -shared -fPIC -o /tmp/acu_board.so "Output/Boards/AT-accessories/ACU-V1.08/tools/acu_board.c" -lm
```

```bash
python3 -B "Output/Boards/AT-accessories/ACU-V1.08/tools/acu_sim.py" "Output/Firmware/terminus/AT/ACU-AT-U44-V1.08-PS00021.bin" /tmp/acu_board.so vent_lock
```

Without a scenario name it runs all 19 in a few seconds. `check_bus.py` compares the bus accesses with the GAL equations. Its header shows how to build and run it. The shared emulator core has no serial receive, so `acu_board.c` adds it.
