# How the operation panel works

Marks are explained in the [README](README.md#how-far-to-trust-each-statement). All codes are in hex.

## Power-on

1. All key LEDs go off and the green CONT and BRT pair goes on. *[F: 0A48; E: `power`]*
2. The panel sends `3C`, `34`, `40` within 40 ms. This is the joystick filter filling up. It is harmless, because the last one means "centre". *[E: `power`]*
3. The panel waits. It never asks the PC for anything and has no timeouts. *[F: 0A22]*

## Contact with the PC

```mermaid
sequenceDiagram
  participant S as SEMMGR32.EXE
  participant O as OKB.EXE
  participant P as Panel
  S->>O: starts it if [OKB] OKB=ON
  loop up to 16 times, about 1 s apart
    O->>P: FF
  end
  P-->>O: FF 1 0 2 9 7 1 2 0 2
  O->>P: all LEDs off, FINE SHIFT on, present states
  P-->>O: key, knob and joystick bytes
  O->>P: LED bytes
```

- The panel must answer an `FF` within 500 ms. If none of the 16 is answered, `OKB.EXE` ignores the panel until it is restarted. *[D: 402C70]*
- **The older `OKB.EXE` of software 4.04 sends only one `FF`** and waits 0.5 s. *[D: 402CC0 in that file]* With it, a panel that is not ready at that moment stays dead.
- `OKB.EXE` only shows the version. It accepts any. *[D]*
- If only the panel is switched off and on later, its keys work again, but its LEDs are wrong until each state changes. *[D, F: 0A48; I]*
- No handshake lines are used. *[D: 404270; F]*

### Settings in `semmgr.ini`

| Section | Key | Effect |
|---|---|---|
| `[OKB]` | `OKB=ON` | `SEMMGR32.EXE` starts `OKB.EXE` *[D: SEMMGR32 408122]* |
| `[OKB]` | `PORT` | COM port. The program assumes COM2 if missing. The ini file in the installer has COM1 |
| `[OKB]` | `BAUDRATE`, `BYTESIZE`, `PARITY`, `STOPBITS` | Must be 9600, 8, 0, 0 (0 means one stop bit) |
| `[STAGE]` | `STAGE=ON` | Needed for the XY, TZ and R keys *[D: 404F10]* |
| `[STAGE]` | `AXIS_X`, `AXIS_Y`, `AXIS_T`, `AXIS_Z`, `AXIS_R` | `ON` for each motorized axis. X or Y for the XY key, T or Z for TZ, R for R. Off by default |

## Keys

- A key sends its code once when pressed. Nothing is sent on release, and it does not repeat. *[F: 0CF8; E: `keys`]*
- The matrix is scanned every 26.7 ms and three equal scans are needed. The code goes out 54 to 80 ms after pressing. *[F: 0BC2; C]*
- **A tap shorter than about 55 ms is never seen. From 80 ms it always is.** *[E: `short`]*
- Two keys in the same column send nothing. In different columns, column C wins over B, and B over A. *[E: `twokeys`]* Columns are in the [key matrix](1-hardware.md#key-matrix).

What the PC does with them *[D]*:

| Key | Ignored when |
|---|---|
| XY, TZ, R | Stage or axis not switched on in `semmgr.ini`, or joystick off centre |
| FINE SHIFT | Joystick off centre. Pressing it again resets the shift |
| VIEW, SCAN1–4, FREEZE, INST MAG | An auto function is running, or external scan |
| PHOTO | Joystick off centre, external scan, or the photo device is not ready |
| ACB, AUTO STIG, AUTO FOCUS | Joystick off centre, or external scan |
| STIG, COARSE | Toggled in `OKB.EXE` only |

Most of them also need the normal operation mode (mode 0).

- **STIG** switches the two upper knobs between contrast/brightness (green LEDs) and stigmator X/Y (yellow LEDs). *[F: 0F12; D]*
- **COARSE** switches the focus knob between coarse and fine. *[D]*

## Knobs

Each step sends one byte. The PC adds one for an even code and subtracts one for an odd code. *[F; D]* Clockwise is probably the even code. *[I, from M]*

- The limit is about 960 steps per second for all knobs together, because of the baud rate. Faster steps are lost. *[C; E: `fast`]*
- While an auto function runs, the PC ignores contrast, brightness, stigmator and focus. Magnification still works. *[D]*

## Joystick

The firmware averages nine samples (45 ms), then divides each axis into five zones. *[F: 0DE0; E: `joystick`]*

| Voltage on AN0 or AN1 | Zone |
|---|---|
| below 1.0 V | Low, fast |
| 1.0 to 2.0 V | Low, slow |
| 2.0 to 3.0 V | Centre |
| 3.0 to 4.0 V | High, slow |
| above 4.0 V | High, fast |

| | AN1 low | AN1 centre | AN1 high |
|---|---|---|---|
| **AN0 low** | `34` | `30` | `35` |
| **AN0 centre** | `32` | `40` | `33` |
| **AN0 high** | `36` | `31` | `37` |

Add 8 for fast (`38` to `3F`). If one axis is fast and the other slow, only the fast one is sent. A code is sent only when it changes.

| Mode key | Joystick moves |
|---|---|
| FINE SHIFT (at start) | Image: `30` 90°, `31` 270°, `32` 0°, `33` 180°, `34` 45°, `35` 135°, `36` 315°, `37` 225° |
| XY | Stage X, Y |
| TZ | Stage T, Z |
| R | Stage rotation, left/right only |

*[D]*

**The PC keeps moving until `40` arrives.** There is no repeat and no timeout on either side. *[F; D: 401630]* If the panel loses power or the cable is pulled while the joystick is held over, stop the stage from the PC screen.

`OKB.EXE` collects joystick bytes for 100 ms and uses only the latest. Key and knob bytes that arrive in that time are lost. So a key ignored while the joystick moves is normal. *[D: 401630]*
