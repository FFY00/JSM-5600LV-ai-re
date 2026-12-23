# How the operation panel works

Marks are explained in the [README](README.md#how-far-to-trust-each-statement). All codes are in hex.

## Power-on

1. The panel starts about half a second after its supply comes on. *[C]* All key LEDs go off and the green CONT and BRT pair goes on. *[F: 0A48; E: `power`]*
2. The panel sends `3C`, `34`, `40` within 40 ms of its start. This is the joystick filter filling up. It is harmless, because the last one means "centre". *[E: `power`]*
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

- The panel must answer an `FF` within 500 ms. If none of the 16 is answered, `OKB.EXE` ignores the panel until it is restarted. *[D: 402C70]* A panel switched on up to 15 s late was found, at 17 s it was not. *[E: `late`]*
- **The older `OKB.EXE` of software 4.04 sends only one `FF`** and waits 0.5 s. *[D: 402CC0 in that file]* With it, a panel that is not ready at that moment stays dead.
- **After a failed search `OKB.EXE` keeps the COM port open.** A terminal on the same PC cannot use it until `OKB.EXE` is closed. *[D]*
- `OKB.EXE` can be restarted alone, from the menu of the SEMMGR32 icon next to the clock. *[I, not tried; see [PC programs](../../../Software/5.26/1-programs.md)]*
- `OKB.EXE` only shows the version. It accepts any. *[D]*
- If only the panel is switched off and on later, its keys work again, but its LEDs are wrong until each state changes. *[D, F: 0A48; I]*
- No handshake lines are used. *[D: 404270; F]*
- With `OKB=ON` and no panel, the start of the PC software probably takes about 10 s longer, because it waits for `OKB.EXE`. *[I]*

### Settings in `semmgr.ini`

| Section | Key | Effect |
|---|---|---|
| `[OKB]` | `OKB=ON` | `SEMMGR32.EXE` starts `OKB.EXE`. **Missing after a standard installation, and the default is off** *[D: SEMMGR32 408122]* |
| `[OKB]` | `PORT` | COM port. The program assumes COM2 if missing. The ini file in the installer has COM1 |
| `[OKB]` | `BAUDRATE`, `BYTESIZE`, `PARITY`, `STOPBITS` | Must be 9600, 8, 0, 0 (0 means one stop bit) |
| `[STAGE]` | `STAGE=ON` | Needed for the XY, TZ and R keys *[D: 404F10]* |
| `[STAGE]` | `AXIS_X`, `AXIS_Y`, `AXIS_T`, `AXIS_Z`, `AXIS_R` | `ON` for each motorized axis. X or Y for the XY key, T or Z for TZ, R for R. Off by default |

## Keys

- A key sends its code once when pressed. Nothing is sent on release, and it does not repeat. *[F: 0CF8; E: `keys`]*
- The matrix is scanned every 26.7 ms and three equal scans are needed. The code goes out 54 to 80 ms after pressing. *[F: 0BC2; C]*
- **A tap shorter than about 55 ms is never seen. From 80 ms it always is.** *[E: `short`]*
- A worn contact can make a held key act twice, and a second key pressed while one is held can send the first again. See the [firmware faults](4-firmware.md#firmware-faults).
- Two keys in the same column send nothing. In different columns, column C wins over B, and B over A. *[E: `twokeys`]* Columns are in the [key matrix](1-hardware.md#key-matrix).

The PC ignores a key in these states. All were tried with the original program. *[D; E: `blocked` in the [PC results](listings/pc-program-results.txt)]*

| State | Ignored |
|---|---|
| Joystick off centre | XY, TZ, R, FINE SHIFT, PHOTO, ACB, AUTO STIG, AUTO FOCUS |
| Auto function running | VIEW, SCAN1–4, FREEZE, INST MAG, PHOTO, ACB, AUTO STIG, AUTO FOCUS. Also the contrast, brightness and focus knobs |
| Photo running | FREEZE, INST MAG, ACB, AUTO STIG, AUTO FOCUS |
| External scan | VIEW, SCAN1–4, FREEZE, INST MAG, PHOTO, ACB, AUTO STIG, AUTO FOCUS |
| Another operation mode than the normal one | VIEW, SCAN1–4, FREEZE, INST MAG, PHOTO |
| Photo device not ready, or image frozen in SCAN1 | PHOTO |
| Stage or axis not switched on in `semmgr.ini` | XY, TZ, R |

- STIG, COARSE and the magnification knob always work.
- Pressing an auto key again does not stop the function, because it is ignored while running.
- FINE SHIFT pressed again resets the shift.
- The LEDs of VIEW, FREEZE, INST MAG, PHOTO and the scan keys change as soon as `OKB.EXE` accepts the key. The main program then reports the real state and corrects them. The ACB, AUTO STIG and AUTO FOCUS LEDs change only on that report. *[D: 404A80–404E20; E: `keys`]*
- **STIG** switches the two upper knobs between contrast/brightness (green LEDs) and stigmator X/Y (yellow LEDs). *[F: 0F12; D]*
- **COARSE** switches the focus knob between coarse and fine. *[D]*

## Knobs

Each step sends one byte. The PC adds one for an even code and subtracts one for an odd code. *[F; D]* Clockwise is probably the even code. *[I, from M]*

- The limit is about 960 steps per second for all knobs together, because of the baud rate. Faster steps are lost. *[C; E: `fast`]*
- Steps that arrive together are added into one movement.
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

**The PC keeps moving until `40` arrives.** There is no repeat and no timeout on either side. *[F; D: 401630; E: `unplug`]*

| If the cable or supply fails while the joystick is held over | |
|---|---|
| The joystick is released | The stage or image goes on moving |
| The cable is plugged in again | It still goes on |
| The joystick is moved once and released | It stops |
| The panel is reset or powered again with the joystick centred | It stops, because the panel sends `40` at start |

The fastest way is to stop the stage on the PC screen. If the stage program knows the right holder, it also stops a forbidden direction itself, checked about every 0.3 s. See [who keeps which limit](../../EF-motor-stage/STAGE-JV4.01/2-operation.md#who-keeps-which-limit). **Z in TZ mode is the dangerous one, because it can run towards the lens.** *[I]*

After a joystick byte `OKB.EXE` listens for 100 ms, uses only the latest joystick byte and throws away the rest. *[D: 401630]* As a result *[E: `nudge`, `lostkeys`]*:

- A push shorter than about 100 ms does nothing.
- **Keys and knob steps sent in that time are lost.** VIEW or STIG pressed from 20 ms before to 58 ms after the joystick started was lost in 40 of 40 tries.
- The same happens once more when the joystick is released.
