#!/usr/bin/env python3
"""Can EVAC's send queue ever hold a length byte FF by itself?

A board on this bus keeps its outgoing messages in a ring: one length byte, then
the message.  If two routines write the ring at the same time the read index can
land in the middle of an old message and read some data byte as a length.  A
length of FF makes the board try to send 255 bytes -- in practice `F1 00` at
every turn, the read index never moves on, and the whole bus stops (see the HT
board's ht_stuck.py and the bus troubleshooting page).  The HT board only ever
got stuck when a real FF byte was already in its ring: a filament slider at 255,
a load current at 255, or an open-filament report (61FF).  With no FF byte in the
ring it always recovered.

EVAC never sends a free-running analogue value.  Everything it puts on the bus is
a small, enumerated code: a vacuum state, a fault number, a mode word, an airlock
or VV2 code, the DIP switches (7 bits), or the fixed 8-byte version frame.  This
script builds every frame EVAC V2.01 can send -- from the "Sent by EVAC" table in
4-firmware.md and the version frame assembled at 7FE6 -- computes each frame's
bytes and checksum exactly as the firmware does (length..checksum sum to 0 mod
256), and reports whether ANY byte of ANY frame is 0xFF.  The send ring stores
[length][data...][checksum]; the transmit interrupt (805C) prepends F1.  We check
every byte, F1 included.

No hardware, no emulator: pure enumeration of the documented message set.
"""

def frame(data):
    """Wire bytes F1, length, data..., checksum (checksum makes length..cksum sum to 0)."""
    body = [len(data)] + list(data)
    return [0xF1] + body + [(-sum(body)) & 0xFF]

def all_frames():
    f = {}
    for v in range(0x00, 0x07):            f[f"63{v:02x} vacuum state"] = frame([0x63, v])
    for v in range(0x00, 0x43):            f[f"64{v:02x} fault"]        = frame([0x64, v])  # 6400..6442; 6406 = vent refused
    for v in (0x02, 0x04):                 f[f"44{v:02x} HV/LV mode"]   = frame([0x44, v])
    for c, v in ((0x42, 0x04), (0x42, 0x02), (0x43, 0x04), (0x43, 0x02)):
        f[f"{c:02x}{v:02x} accept/refuse"] = frame([c, v])
    for v in range(0x00, 0x04):            f[f"67{v:02x} airlock status"] = frame([0x67, v])
    for v in (0x30, 0x31):                 f[f"77{v:02x} SET-H"]        = frame([0x77, v])
    for v in range(0x00, 0x80):            f[f"65{v:02x} DIP word"]     = frame([0x65, v])   # 7 DIP switches, 0..0x7F
    for yy in (0x04, 0x02, 0x84, 0x82):    f[f"7104 00{yy:02x} VV2"]    = frame([0x71, 0x04, 0x00, yy])
    # Version frame: 7FE6 enqueues a fixed 8-byte payload (sub_7fe6(0xef25,0x200,0x199,0x520)
    # -> data EF 25 02 00 01 99 05 20), length 8.  No dereferenced ASCII string.
    f["EF25 version frame"] = frame([0xEF, 0x25, 0x02, 0x00, 0x01, 0x99, 0x05, 0x20])
    return f

if __name__ == "__main__":
    F = all_frames()
    ff = {n: fr for n, fr in F.items() if 0xFF in fr}
    top = max(max(fr) for fr in F.values())
    payload_top = max(max(fr[2:-1]) for fr in F.values())   # data bytes only (skip F1, length, checksum)
    ck_top = max(fr[-1] for fr in F.values())
    hx = lambda fr: " ".join(f"{b:02x}" for b in fr)
    print(f"EVAC V2.01 send frames checked : {len(F)}")
    print(f"frames with a 0xFF byte        : {len(ff)}")
    for n, fr in ff.items():
        print("   FF:", n, "=", hx(fr))
    print(f"highest byte in any frame      : 0x{top:02x}   (0xF1 is the fixed frame-start, never stored as a length)")
    print(f"highest DATA byte              : 0x{payload_top:02x}   (version-frame header EF25; highest in the short control frames is 0x84, VV2 'moved by EVAC')")
    print(f"highest checksum               : 0x{ck_top:02x}")
    print("note: 0xEF == 15 (mod 16), so in the 16-byte ring it re-aliases the read index like 0xFF (see verdict)")
    print()
    print("version frame  :", hx(F["EF25 version frame"]))
    print("VV2 0084 frame :", hx(F["7104 0084 VV2"]))
    print()
    print("Verdict: no byte EVAC enqueues is 0xFF or 0xFE, the lengths that fully stop")
    print("the bus and block HT OFF (bus-thread whole-system test b49530a), so EVAC")
    print("cannot cause that stall by itself.  BUT the ring is only 16 bytes, so any")
    print("length == 15 (mod 16) -- 0F, 1F, ... EF, FF -- walks the read index back to")
    print("the same spot.  0xEF IS a data byte of the version frame, so a send-queue")
    print("race (4-firmware.md) can leave EVAC spraying wrong frames for tens of")
    print("seconds (b49530a: still wrong 16-45 s later in 34 of 78 tries), not one")
    print("short frame -- though HT OFF still worked within 0.6 s every time.")
