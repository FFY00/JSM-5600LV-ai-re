# History of Filipe's microscope

Put together from labels, chip dates, firmware dates, disk backups and pictures. **Sure** means it is written on something. **Inferred** means it follows from chip codes or comparison.

| When | What | How sure |
|---|---|---|
| About October 2000 | Newest original parts on the boards | Inferred, [chip codes](sem-ffy00-parts.md#what-the-codes-say) |
| After 2000-08-11 | Scan generator board CH built or changed to revision I or later | Sure, [parts on the photo](Documents/drawing-revisions.md#which-version-is-in-which-microscope) match that revision |
| December 2000 | First adjustment values on the floppy | Sure, [file dates](sem-ffy00-adjustment-2002.md) |
| January 2001 | Built. JEOL's label says "2001 1" | Year sure, month inferred |
| February and March 2002 | Disk backups made. PC software 4.04. No motor stage set | Sure |
| February 2002 or later | FIS and V50-AUTO program chips replaced. The blank chips are of week 6, 2002, the V50-AUTO program is dated 2002-08-05 | Chip dates sure |
| **About 2004 or 2005** | **Large upgrade, see below** | Inferred |
| December 2005 | One file on the backup floppy carries this date, `ADJUST.INI`. **Its contents are older than February 2002**, so somebody saved or copied old values then | Date sure, [reason unknown](sem-ffy00-adjustment-2002.md#the-four-sets) |
| 2022-10-14 | Cable list drawn, probably for a move | Date sure, reason inferred |
| 2022-12-11 | Failed pump-down filmed | Sure |
| 2023 or later | Valve drivers on FH replaced | Sure that it was after the video. Chip code 3153 read as 2023, week 15 |
| 2026-12-23 | Board photos, chips dumped, DIP switch S2 set to 1 and 7 | Sure |

## About 2004 or 2005: a large upgrade

Several things date from the same time:

- The four H8 processors (EVAC, HT, EOS, LV) carry codes 4F1 and 4H1, read as June and August 2004. Terminus' carry 9F1 and 9J1.
- The motor stage boards have parts of week 44, 2004. In 2002 the machine had no motor stage in its settings.
- The main file of PC software 5.26 is dated 2004-05-18, and the disc January 2005.
- One file of the backup floppy is dated December 2005. Putting in new software is a likely reason to take out that disk. *[inferred, weak]*

**Likely explanation:** the motor stage was added in or after November 2004, together with new firmware and new PC software. *[inferred]* The firmware itself is older, from 2001, so the version number does not tell when a chip was fitted. A code starting with 4 could also mean 1994, but the program inside is from 2001 and the same position held a 1999 chip in terminus' machine.

**Why it matters:** the settings of 2002 come from before this upgrade. Compare with them, but do not load them back without checking each one.

## The video of 2022-12-11

14.6 s, showing FH. Times count from the moment the first lamps come on. Lamps were timed frame by frame (30 frames a second), sounds from the sound track.

| Time | Lamps | Sound |
|---|---|---|
| 0 s | LD3, V8, V5, RP1 on | Two clicks |
| 3.7 s | VV5, RP2 on | Two clicks |
| 10.1 s | FT1 on | Click |
| 10.5 s | V5, V8, FT1, LD3 off | Clicks |
| 10.6 s | RP1 off | |
| 11.2 to 11.3 s | VV5, RP2 off | Two clicks |

- **This is the order and timing the [EVAC firmware](Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md#case-the-2022-failed-pump-down) gives for fault 37.**
- **The relays or valves really switched.** Each click follows its lamp by 0.1 to 0.2 s. A lamp alone makes no sound.
- **At least one pump probably ran.** A steady noise starts with RP1, 5 to 7 dB above the room, and is gone after the shutdown. With RP2 it grows by only 1 to 3 dB, so whether RP2 ran is less certain. *[inferred]*
- Nothing is visible of the pressure, the pumps or the screen.
- V1, V2, V3, V4, V6, V7 and all VV lamps except VV5 stay dark. Pumping never got as far as the chamber.
