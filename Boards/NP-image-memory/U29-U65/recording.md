# Record U29 and U65 at power-on

The chips stay in place. At every start each logic chip reads its whole memory once, and pin rows NP30 and NP31 carry that traffic. **One start is enough for both chips.** The other way is [reading them with an Arduino](README.md#way-a-step-by-step).

> **Status:** worked out from the drawings, the data sheets and the photo. Not yet done on a real board.

**⚠ Wait until the microscope may be switched on.** Turning the key also starts pumps and heaters. First finish [Stage A of the measurement plan](../../../open-questions.md#stage-a--power-off-mains-unplugged-safe-several-are-prerequisites), then record during a normal start.

## What you need

| Item | Requirement |
|---|---|
| Logic analyser | 8 channels, **inputs made for 5 V**, 24 MHz or more. 100 MHz is better |
| Laptop | Running on battery, so that it makes no second path to mains earth |
| 10 single wires | Short, 15 cm or less, insulated up to the contact. Look first whether NP30 and NP31 are pins or sockets |
| Multimeter | |

## Where to connect

Look at the board with NP30 and NP31 at the top edge. In both rows: *[P]*

```
 2  4  6  8  10
 1  3  5  7  9
```

| Channel | Pin | Signal |
|---|---|---|
| 0 | NP30 pin 3 | Clock of U29 (CCLK) |
| 1 | NP30 pin 6 | Data of U29 (DIN) |
| 2 | NP31 pin 3 | Clock of U65 |
| 3 | NP31 pin 6 | Data of U65 |
| 4 | NP30 pin 8 | INIT of U19 |
| 5 | NP30 pin 4 | DONE of U19 |
| 6 | NP31 pin 8 | INIT of U32 |
| 7 | NP31 pin 4 | DONE of U32 |
| Ground | NP30 pin 2 and NP31 pin 2 | 0 V |

*[S: 50, 51]*

**Leave these alone:** pin 1 is +5 V, pin 5 (PROGRAM) restarts the loading, pin 7 resets the processor, pins 9 and 10 set the loading mode. Pin 1 sits right beside pins 2 and 3, so check those twice.

With only four channels, take 0 to 3.

## Settings

| Setting | Value | Why |
|---|---|---|
| Threshold | About 1.5 V | The signals are 0 V and about 4 to 5 V |
| Sample rate | The highest that lasts 10 seconds. 24 MHz at least | The clock starts at 0.5 to 1.25 MHz. JEOL may have switched it to 4 to 10 MHz, and then 24 MHz can be too slow |
| Length | 10 s, started before the key is turned | Loading takes 0.3 to 0.7 s, or less than 0.1 s if fast |
| Trigger | None. Or, if the memory is short, channel 4 rising | INIT goes high just before the data starts |

*[Clock and order of signals: [Spartan data sheet](https://techwww.in.tu-clausthal.de/site/Dokumentation/IC_digital/Xilinx-FPGA/Spartan2/spartan.pdf); times: C]*

## Steps

1. Switch off and **pull the mains plug.** The breaker alone does not make everything dead.
2. Touch bare metal of the frame.
3. Check with the ohmmeter: NP30 pin 2 and NP31 pin 2 to the black wire on TM1, near 0 Ω. If not, stop: the pin numbers are not what they seem.
4. Connect the two grounds first, then the channels. Fix the wires so that none can slip.
5. Measure ohms between pin 1 and each wire that you connected. **None may be near 0 Ω.**
6. Connect the analyser to the laptop. Put the mains plug back. **From now on keep your hands away from the board.**
7. Start the recording. Turn the key to START within two seconds and let it spring back.
8. Save the recording before you do anything else.
9. Let the microscope go on as usual. Remove the wires only after the next normal shutdown, with the mains plug out.

With `sigrok-cli` and a common 24 MHz analyser, step 7 is:

```bash
sigrok-cli -d fx2lafw --config samplerate=24m --time 10000 --channels D0,D1,D2,D3,D4,D5,D6,D7 -O binary -o start.bin
```

The file has about 240 MB. A recording saved by PulseView can be changed with `sigrok-cli -i start.sr -O binary -o start.bin`.

## Check it

```bash
python3 check_copy.py start.bin --raw 0 1 -o u29.bin
```

```bash
python3 check_copy.py start.bin --raw 2 3 -o u65.bin
```

Other programs can export CSV: `python3 check_copy.py start.csv --csv "Channel 0" "Channel 1"`, with the column names from the first line.

**GOOD for both: done.** All messages are explained under [Is the copy good?](README.md#is-the-copy-good)

| Problem | Try |
|---|---|
| No start mark | Clock and data swapped, or the recording began too late |
| Bits lost or added | A higher sample rate, shorter wires. Or add `--least 2`, which ignores clock pulses of a single sample |
| Clock channel dead | Wrong pin, or the logic chip did not start. Look at INIT and DONE |
| **DONE stays low** | The loading failed. Switch off, pull the plug and take the wires off. If it still fails without them, U29 or U65 itself may be bad |
| No picture, or the PC does not find the microscope, with the wires on | The wires disturb the loading. Take them off with the plug out and start again |

Do not switch the microscope off and on again just for another recording. Take the second one at the next normal start.
