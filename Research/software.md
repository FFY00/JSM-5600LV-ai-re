# The PC software and the PC

What the web knows about JEOL's program for this family, the connection to the PC, and ways to keep it running. Searched on 2026-12-23. Quality marks are explained in the [README](README.md).

## The short answer

1. **JEOL's program works on 32-bit Windows 7 with a real microscope.** Shown in 2026 on a JSM-6060, a close relative. It needs an old Adaptec card, an ASPI driver and compatibility mode "Windows XP SP3". [Source 1](#1-a-jsm-6060-back-to-life-on-windows-7)
2. **The FlashPoint capture card can be replaced by a cheap USB video adapter.** The same owner wrote a replacement `FP3D32.DLL`. The code is not published.
3. **A Linux PC can pass JEOL's commands to a real JSM-5600.** Another project did it and published a recording. [Source 2](#2-linux-connected-to-a-real-jsm-5600)
4. **That recording is the first real data from this model that we have.** It agrees with our pages: software 5.26 cannot control a microscope with an old FIS.
5. **No newer JEOL software for the JSM-5600 was found.** 5.26 is the newest version found that names it.

## What it means for Filipe's microscope

| Point | Consequence |
|---|---|
| New PC with 32-bit Windows 7 | Realistic. Use a separate disk and keep the old PC until everything works |
| 64-bit Windows | The JSM-6060 owner failed with it. Drivers for the SCSI cards exist, so the obstacle is probably ASPI *[I]*. [iMekugi](#aspi-replacements) may solve it, but only [after a change](communication.md#imekugi-loses-commands). Not tried by anyone we found |
| Live picture | **Any adapter for black and white composite video should do.** The signal is a normal 525-line TV signal at 15.75 kHz by [JEOL's manual and our analysis](../Boards/NP-image-memory/GALs/README.md#tv-timing). Take it from VIDEO 2, the BNC socket. A small monitor there shows the picture without any PC |
| No capture card | The program runs if the FlashPoint drivers are **not** installed. If they are installed without the card, it crashes |
| Old FIS | Does not concern Filipe: V3.14 accepts the commands of 5.26 |

## First-hand reports

### 1. A JSM-6060 back to life on Windows 7

[wiki.recessim.com, JEOL JSM-6060](https://wiki.recessim.com/view/JEOL_JSM-6060), work log from September to October 2026. First-hand, with pictures. A relative: its program window looks the same as that of 5.26.

| Observation | Compared with our pages |
|---|---|
| Works with 32-bit Windows 7 Pro, AHA-2940, ForceASPI. All programs need compatibility mode XP SP3 | New. Answers "does it run on Windows 7", for a relative |
| 64-bit Windows 7 did not work | New |
| Microscope is SCSI ID 0, PC is ID 7. **Restart the PC after switching the microscope on,** so that the card finds it | Fits |
| `Option.exe` on the disc switches on panel and motor stage, and asks for the COM ports. Nothing to set in Windows | Same program on Filipe's disc |
| **Panel and stage need a straight cable, female to female.** A null modem cable does not work | Fits the straight wiring in the [stage drawing](../Boards/EF-motor-stage/STAGE-JV4.01/1-hardware.md) |
| Its version has `MS.EXE` and `MS5.EXE` for the two kinds of motor stage. Only one worked with that stage | 5.26 has only `MS.EXE` |
| A replacement `FP3D32.DLL` in the SEM folder shows a USB camera or video adapter in JEOL's window. Scans and freeze worked | We have a [stand-in without picture](../Software/tools/virtual-sem/README.md) |
| A DLL in the SEM folder records all SCSI traffic and passes it on | Possible in the same way with 5.26, see [our interface](../Software/tools/virtual-sem/interface.md) |
| Taking off the water sensor stops the machine, EVAC and VENT flash, the PC shows a message | Fits |

The page links no program code. Its other pages and pictures were checked too.

### 2. Linux connected to a real JSM-5600

[github.com/CyantusLYX/jsm5600-reverse-eng](https://github.com/CyantusLYX/jsm5600-reverse-eng), January to February 2026, in Chinese. **The same model** and the same software, 5.26. JEOL's program runs in Wine. A replacement `wnaspi32.dll` sends each command over the network to a Python program, and that one to the SCSI card.

First-hand recordings. The explanations were partly written by an AI and are partly wrong. **The repository has no licence, so its code must not be reused.** We only describe it. The Wine changes alone are marked LGPL.

| In the recording | Meaning |
|---|---|
| FIS answers **Ver1.21** | A version we did not know. Terminus has 1.32, Filipe 3.14 |
| `CC 80` and `CC 81` give the same answer, `02 00 00 80` | **Confirms our reading of V1.32:** old FIS versions do not know `CC 81` and repeat the table size. 128 values here, 142 in V1.32, 152 in V3.14 |
| Voltage, HT, vent and evacuate all "succeed" and nothing happens | **As [we predicted](../Communication/pc-to-hardware/README.md) for old FIS versions.** 5.26 sends with `FA`. V1.32 answers "good" and drops it *[tested in the emulator]*, V1.21 probably does the same *[I]*. In the recording of 1 February the bridge may not have passed on the data of `FA` either |
| After switching on, the first command fails with sense key 6, code 29 | The normal "power on" message. The program must see it, or it never asks for the vacuum state. **Only the excerpt in the project's report is a real recording of it.** The later bridge makes this answer up itself, because Linux takes the real one away, by its comments |
| Vacuum state 5 for 109 s, 2 for 96 s, then 3 for more than 125 s | Vented for 109 s, PRE EVAC 96 s, then EVAC, not finished when the recording ends. **PRE EVAC is the only complete pumping time from a real machine so far.** [Details](../Communication/pc-to-hardware/6-real-recording.md) |

#### How it works, compared with our simulator

| Part | Their project | Our [virtual-sem](../Software/tools/virtual-sem/README.md) |
|---|---|---|
| JEOL's program | Wine 11.2 with five changes for 16-bit parts | Normal Wine. 5.26 runs without changes when [copied by hand](../Software/5.26/9-other-computers.md#installing-by-hand), so the changes are not needed for it |
| SCSI | Replacement `wnaspi32.dll`, network port 9999 on the same PC, Python program, Linux SCSI device `/dev/sg` | The same idea, but **ends in a simulator**. The step to a real SCSI device is missing |
| Longest wait for one command | 1.2 s, can be changed | JEOL's program itself allows 5 s |
| Live picture | A separate window reads a USB video adapter and lies over JEOL's program | None |
| Capture card | `fp3d32.dll` that does nothing | The same |
| Answers without a microscope | Few, partly guessed | From the analysed firmware |

#### Is this a practical way to run the microscope without an old PC?

**Promising, but nobody has shown it working completely.**

| Step | State |
|---|---|
| Linux PC reaches FIS through a SCSI card | Shown on a real JSM-5600 |
| JEOL's program starts and reads values | Shown on a real JSM-5600 |
| It controls HT, vacuum and lenses | **Not shown.** Failed there, most likely because of the old FIS. Filipe's V3.14 takes these commands in our [firmware test](../Communication/pc-to-hardware/README.md) |
| Frozen pictures, long transfers | Not shown |
| Live picture by USB adapter | Written, no proof of a real picture. Works on the [JSM-6060](#1-a-jsm-6060-back-to-life-on-windows-7) under Windows |

For Filipe the 32-bit Windows 7 way is better proven today. The Linux way needs no old Windows and records everything. Both need a SCSI card and leave the old PC untouched as a fallback.

**The authors blame the lost "power on" message.** That fault was real, but by our analysis it is not the main one *[I]*. The three messages that are then missing are only questions to EVAC, and EVAC pumps without them. The larger cause is `FA`, see the [comparison with V1.32](../Boards/NM-image-processor/FIS-V1.32/2-operation.md#compared-with-a-real-jsm-5600).

| Way to reach the boards of an old FIS | Result with V1.32 in the emulator |
|---|---|
| Contents of `FA` sent as SCSI commands of their own, as the last published version does | **Nothing reaches the boards** |
| The same message, followed by `00`, sent with `C0` | Works |
| Software 4.04 instead of 5.26 | Does not help, it uses `FA` too |

**For us it answers a question:** a bridge between `wnaspi32.dll` and a Linux SCSI device is fast enough for the start and for minutes of reading values. Pictures are not proven.

### 3. A JSM-5600LV in a garage

[williamivy.com, Garage SEM](https://www.williamivy.com/posts/garage-sem/), undated, unfinished: the page ends before the first power-on. First-hand. **The same model.**

| Observation | Compared with our pages |
|---|---|
| JEOL also used **Matrox Orion** and Euresys Picolo cards besides the FlashPoint | New. A label on this PC names the Matrox. Look at the card in the PC before searching for drivers |
| The owner bought a Picolo with BNC input for RS-170 | RS-170 is a guess in the text, from what the three cards have in common. **It agrees with [our chip analysis](../Boards/NP-image-memory/GALs/README.md#tv-timing)** |
| No Windows could be installed until **bulging capacitors** on the mainboard were replaced | Good advice for any PC of 2000 |
| The software of the JSM-5610LV installs under Windows XP. Not yet tried with the microscope | The same software family as 5.26. **The text gives neither the version nor the address of the FTP site** it came from |
| "The video signal is not standard" (another owner told the author) | **Probably wrong for this model.** JEOL's manual and our chip analysis say normal TV video, and a cheap adapter shows it on the JSM-6060 |
| Two floppies unlock options for added boards | Fits the [floppies](../Software/JSM-5600-floppies/README.md) |
| Read out all chips first, with a self-made adapter for the H8 processors | Same plan as ours |

### 4. University manual, JSM-5600

[Kumamoto University](https://www.msre.kumamoto-u.ac.jp/wp/wp-content/uploads/2021/08/sem_jsm5600.pdf), 2005, in Japanese. First-hand. The PC runs Windows 95. **Already in 2005 no replacement PC could be bought:** the text warns that a dead PC means the end of the microscope. It says to switch the microscope on first, wait about 30 s until a message about the input link disappears from the display, and then start the PC.

## Versions of the software

| Version | Known from | Notes |
|---|---|---|
| **2.05** | The installation CD of another JSM-5600LV owner, [post of December 2007](owners-and-repairs.md) | **Older than 4.04** *[I, from the number]*. Still used by that owner in 2020. It may be the kind that fits an old FIS such as V1.32, because 4.04 and 5.26 do not. **That is only a guess:** nobody has looked at its files |
| 4.04 | Filipe's disk backups | JSM-5600, Windows NT 4 |
| **5.26** | Filipe's disc, and [Internet Archive](https://archive.org/details/jeol-jsm-5610-e-ver-526.tar) since 2022 | JSM-5600, 5600LV, 5610, 5610LV. Not downloaded, so not compared |
| 8.20 | [ResearchGate question](https://www.researchgate.net/post/Jeol_software_for_jsm_6390_scanning_electron_microscope_ver_820_does_not_start_on_windows_XP), seen only in search results | JSM-6390. The program is still called `jsm5000.exe`. A bad hard disk was the cause of the trouble there |
| Unknown | [JEOL's page of January 2002](http://web.archive.org/web/20020110054850/http://www.jeol.co.jp:80/hi-performance/sem/jsm5600.html), in Japanese | **JEOL document:** the JSM-5610 and 5610LV came with Windows 2000 and network support. The page still has the file name `jsm5600.html` |
| Unknown | [JEOL's page of 2003](http://web.archive.org/web/20031227014217/http://www.jeol.co.jp:80/english/products/product/jsm-lv-series/jsm-5510lv/index.htm) | **JEOL document:** JSM-5510LV with Windows 2000, Ethernet, live picture 640 × 480, stored pictures 1280 × 960 |
| Unknown | [Microwiki](https://microwiki.org/wiki/index.php/SEM_I-O) | JEOL sold an upgrade from 5600 to 5610 for about a year. "As far as I know" only software, Windows 95 to XP. Second-hand, and may come from an owner of one of these machines |

A [dealer's list](https://caeonline.com/buy/jeol/jsm-5600lv) names two used JSM-5600LV with "Windows 7". No details, so weak evidence.

**JEOL's own support:** in Japan the PC upgrades for the JSM-6390, JSM-6490 and JCM-5700 [ended in March 2019](https://www.jeol.co.jp/news/detail/20170929.2207.html). JEOL gave two reasons: 64-bit PCs, and control parts that are no longer made. There is no version for Windows 10. The JSM-5600 is older and not mentioned. *(Read in search results, the page itself did not load.)*

**Commercial way out:** [SEMTech Solutions](https://www.semtechsolutions.com/product/win11-jeol-jsm-5600lv-refurbished-sem/) replaces power supplies, SEM and vacuum control boards and PC of a JSM-5600LV by its own system with Windows 11. It does not keep JEOL's electronics.

## Network control

| Source | What it says |
|---|---|
| [Odemis](https://github.com/delmic/odemis/blob/master/install/linux/usr/share/odemis/hwtest/secom2-sim-jeol-excs.odm.yaml), open microscope software by Delmic | An example file controls a JEOL JSM-IT300 over the network with a driver called `EXCSSEM`. Port **22300** stands in a comment |
| [JEOL USA](https://www.jeolusa.com/RESOURCES/Electron-Optics/Documents-Downloads/automated-imaging-solutions-for-sem) | Newer microscopes have an official interface for Python and C#. JEOL gives out the description on request |

**Port and name are the same as in Filipe's CD folder `EXCS_V116`,** where [`EDSI.EXE`](../Software/5.26/11-network-control.md) listens on 22300. So the interface of 2003 seems to have stayed in use for more than ten years *[I]*. The driver itself is not in the public source, so the commands could not be compared.

[NPGS](https://www.jcnabity.com/micr_con.htm), a lithography program, also offers drivers for JEOL by a search result. The page did not load. No text of an EDS maker about its link to a JSM-5600 was found.

## Connecting the PC

### SCSI cards

| Card | Windows 10 and 11, 64-bit |
|---|---|
| AHA-2940 types U, UA, AU, UW | Work with an unsigned driver made by users |
| AHA-2940U2W | Listed both as failing and as working. Needs its own driver |
| **29160** family, the kind in Filipe's PC of 2002 *[I: from its driver name]* | Mostly reported working, also on Windows 11. Two readers failed |
| 29320LPE, for PCI Express | Works with Adaptec's signed Windows 7 driver |
| 20160 | Reported not working |

Source: [savagetaylor.com](https://www.savagetaylor.com/2018/02/11/scsi-on-windows-10-adaptec-aha-2940-adaptec-29xx-ultra-or-aic-7870-adaptec-78xx/), updated in 2026. First-hand for two cards, the rest from readers. All with disks and similar devices, not with a microscope.

### ASPI replacements

| Program | Notes |
|---|---|
| [iMekugi](https://github.com/Tchan0/iMekugi), open source (GPL 3) | **The most promising, but [it loses commands unless it is changed](communication.md#imekugi-loses-commands).** A `wnaspi32.dll` for present Windows. Can also send the commands over the network to a Windows or Linux PC with the SCSI card, and can record them. Last change 2023. Not tried with a microscope |
| [ForceASPI](https://radified.com/aspi/forceaspi.htm) | Installs Adaptec's own driver 4.60. Only for 32-bit Windows. **Works with a JSM-6060** |
| FrogAspi | Old. Its site is gone by several reports |

⚠ **iMekugi's instructions mention no password for the network.** Whoever reaches the port could control the high voltage *[I]*. Use a direct cable.

### Virtual machines

- **VMware Workstation can hand one SCSI device to Windows XP.** This works for [old scanners](https://negmaster.com/blog/howto/how-to-set-up-a-virtual-machine-for-vintage-scsi-scanners/) that need ASPI. The card must work in the host system first.
- VirtualBox dropped PCI pass-through in version 6.1. *(Search result only)*
- No report about a microscope was found. iMekugi or Wine with a replacement DLL need no such trick.

### Without a PC card

[SCSI2Pi](https://www.scsi2pi.net/en/initiator.html): a Raspberry Pi with a SCSI board sends any single command, for example `s2pexec -i 0 -c 12:00:00:00:24:00`, which only asks for the name. **A cheap way to test whether FIS answers,** without JEOL's software. Not tried with a microscope.

## Capture cards

| Source | What it says |
|---|---|
| [VISIONx](https://www.visionxinc.com/downloads/flashpoint_3d_installation.pdf), a dealer of these cards | **FlashPoint 3D driver for Windows 2000 and XP is described:** choose `s3Savage.inf` in the folder `WinNT`. The card then appears as "S3 Savage". The onboard graphics may have to be switched off. The dealer's [download page](https://www.visionxinc.com/machine-vision/fp3dinstall.html) offers version 1.54. Not downloaded |
| [Vision Systems Design](https://www.vision-systems.com/cameras-accessories/article/16736167/frame-grabber-comes-in-dual-formats-the-flashpoint-3d-plus-video-frame-grabber-is-available-in), 1999 | FlashPoint 3D **Plus**: PCI or AGP, takes NTSC, PAL and RS-170 |

1.54 is also the setup version on Filipe's PC in 2002. **The dealer's text fits the older card:** `s3Savage.inf` is the file name of the FlashPoint 3D driver on Filipe's disc, the 3Dx uses `S3SAVMX.INF`. 

**The maker's manual of 2001 settles most of it:** *[maker document]*

| Question | Answer |
|---|---|
| Windows | 95, 98, NT with Service Pack 3, **2000** and ME, for the FlashPoint 3D and the 3Dx. The text is older than XP |
| Driver folder on the maker's disc | `WinNT\3D` for both NT and 2000. **So the NT driver of the 3D was also meant for 2000.** Whether that holds for the older one on Filipe's disc is not tried |
| XP | Only the dealer's text says so |
| Inputs | Composite and S-Video on all models. RS-170 only on Plus and Pro, not on Lite |
| Video standard | NTSC is the default, PAL can be chosen |

A computer with its own graphics needs care: the [maker's note](http://web.archive.org/web/20030808200101/http://www.integraltech.com:80/art/downloaded%20from%20current%20site/fp3dx/tech%20notes/3dx%20%20dell%20optiplex.pdf) for a 3Dx in a Dell Optiplex with Windows 2000 needs VGA mode and 18 steps.

**The maker's old site is in the Internet Archive.** Integral Technologies is gone, but its site of 2002 and 2003 was saved with these files. *Only the manual and two notes were read. No program was downloaded or tried.*

| File | Saved |
|---|---|
| FlashPoint 3D user manual, September 2001 | [2003-08-09](http://web.archive.org/web/20030809003823/http://www.integraltech.com:80/art/downloaded%20from%20current%20site/fp3dx/documents/FP3D%20User%20Manual%20(9-01).pdf) |
| `FP3D_Setup_v2.exe`, newer than the 1.54 on the PC | [2003-08-08](http://web.archive.org/web/20030808155307/http://www.integraltech.com:80/art/downloaded%20from%20current%20site/fp3dnew/FP3D_Setup_v2.exe) |
| FlashPoint 3Dx setup 2.0.3 | [2003-02-10](http://web.archive.org/web/20030210010252/http://www.integraltech.com:80/art/downloaded%20from%20current%20site/fp3dx/software/FlashPoint%203Dx%20Setup%20Version%202.0.3.exe) |
| Linux driver for the FlashPoint 3D, 1.0-1 | [2002-12-22](http://web.archive.org/web/20021222145556/http://www.integraltech.com:80/art/downloaded%20from%20current%20site/legacyproducts/flashpoint%203D/software/FlashPoint3D-1.0-1.i386.rpm) |

The programming kit was behind a password there and was left alone.

Local copy of the manual, not published: `downloads/flashpoint-3d-user-manual-2001.pdf`, SHA-256 `e529bd2a1a5d22add8cc0629cfcf2418da66e602f9dda9d051909c0f4330d0ad`.

## Picture files

- **No description by JEOL was found.** Our [file format page](../Software/5.26/8-file-formats.md) is more complete than anything online.
- The text file next to each picture kept its form for decades: a [newer example](https://github.com/delmic/odemis/blob/master/src/odemis/dataio/test/jeol_example_sem.txt) in Odemis has the same `$CM_` and `$$SM_` lines, only many more.
- For the scale, use `$$SM_MICRON_BAR` (length in pixels) and `$$SM_MICRON_MARKER` (what it stands for). The [Bath data set](https://researchdata.bath.ac.uk/686/) explains them in this way, for a JEOL TEM.
- Bio-Formats reads other JEOL formats (`.dat`, `.img`, `.par`), not these. Normal picture programs open them.

## Questions left

| Question | Who could answer |
|---|---|
| Does version 2.05 send board messages with `C0`? | Its `SEM32.DLL` |
| Versions between 5.26 and 8.20, and what changed | Owners of a JSM-6x60 or 6390 |
| Does the replacement `FP3D32.DLL` work with 5.26? | The JSM-6060 owner, or a test |
| Do 5.26 and iMekugi work together? | A test with the [simulator](../Software/tools/virtual-sem/README.md) |
