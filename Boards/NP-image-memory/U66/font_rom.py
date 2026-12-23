#!/usr/bin/env python3
"""Check and draw the FIS font ROM (NP board, U66).

usage: font_rom.py FONT.bin NM-U28.bin NM-U31.bin OUTDIR

Writes character-set.png, photo-data-example.png, fault-examples.png and
glyphs.txt to OUTDIR, and prints the checks quoted in README.md. Needs Pillow.
"""
import sys
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

COLS, ROWS = 64, 28            # character RAM: 64 cells per row, rows 0-27 used
MU, PA, CURSOR = 0x12, 0x1A, 0x1B
NAMES = {0x0E: "alpha", 0x0F: "beta", 0x10: "gamma", 0x11: "lambda", 0x12: "mu",
         0x13: "phi", 0x14: "Omega", 0x15: "degree", 0x16: "male", 0x17: "female",
         0x1A: "Pa", 0x1B: "cursor block", 0x1C: "right arrow", 0x1D: "left arrow",
         0x1E: "up arrow", 0x1F: "down arrow", 0x20: "space", 0x7F: "blank"}


def name(c):
    if c < 8:
        return f"micron marker, {c + 1} px"
    return NAMES.get(c) or (chr(c) if 0x20 < c < 0x7F else "blank")


def glyph(rom, code):
    """8 rows of 8 pixels. A0-A2 = row, A3-A10 = code, bit 7 = leftmost."""
    return [[rom[code * 8 + r] >> (7 - x) & 1 for x in range(8)] for r in range(8)]


def cpu_data(even, odd):
    """Interleave the V50 program and expand its initialised data to RAM."""
    d = bytes(b for pair in zip(even, odd) for b in pair)
    ram, i = bytearray(1 << 20), 0x19EE0
    while d[i] in (0x84, 0x86):    # type, length, segment, offset, data
        n = int.from_bytes(d[i + 1:i + 3], "little")
        a = int.from_bytes(d[i + 3:i + 5], "little") * 16 + d[i + 5]
        if d[i] == 0x84:
            ram[a:a + n - 3] = d[i + 6:i + 3 + n]
        i += n + 3
    return ram[0x400:0x10400]      # data segment 0040


def string(ds, table, k, step):
    o = int.from_bytes(ds[table + k * step:table + k * step + 2], "little")
    return bytes(ds[o:ds.index(0, o)])


def screen(rom, cells, transform=lambda a, d: d):
    im = Image.new("1", (COLS * 8, ROWS * 8))
    for i, code in enumerate(cells):
        for r in range(8):
            a = code * 8 + r
            bits = transform(a, None)
            bits = rom[a] if bits is None else bits
            for x in range(8):
                if bits >> (7 - x) & 1:
                    im.putpixel((i % COLS * 8 + x, i // COLS * 8 + r), 1)
    return im


def font(size):
    try:
        return ImageFont.load_default(size)
    except TypeError:              # old Pillow
        return ImageFont.load_default()


def chart(rom, out):
    s, f = 5, font(13)
    pitch = 8 * s + 26
    im = Image.new("RGB", (60 + 16 * pitch, 30 + 16 * pitch), "white")
    d = ImageDraw.Draw(im)
    for n in range(16):
        d.text((60 + n * pitch + 14, 8), f"_{n:X}", fill="black", font=f)
        d.text((16, 30 + n * pitch + 12), f"{n:X}_", fill="black", font=f)
    for c in range(256):
        x, y = 60 + c % 16 * pitch, 30 + c // 16 * pitch
        d.rectangle([x - 1, y - 1, x + 8 * s, y + 8 * s], outline="#c08040", fill="black")
        for r, row in enumerate(glyph(rom, c)):
            for k, on in enumerate(row):
                if on:
                    d.rectangle([x + k * s, y + r * s, x + k * s + s - 1, y + r * s + s - 1], fill="white")
        d.text((x + 11, y + 8 * s + 3), f"{c:02X}", fill="#333333", font=f)
    im.save(out)


def main():
    rom, even, odd = (Path(p).read_bytes() for p in sys.argv[1:4])
    out = Path(sys.argv[4])
    ds = cpu_data(even, odd)

    print("size", len(rom), "bytes")
    print("last byte that is not FF: %04X" % max(i for i, b in enumerate(rom) if b != 0xFF))
    print("0800-7FFF all FF:", set(rom[0x800:]) == {0xFF})
    print("0400-07FF is the exact inverse of 0000-03FF:",
          all(rom[i] ^ rom[i + 0x400] == 0xFF for i in range(0x400)))
    print("blank codes below 80:", " ".join(f"{c:02X}" for c in range(128) if not any(rom[c*8:c*8+8])))

    kv = [string(ds, 0x10E, k, 4) for k in range(57)]
    mag = [string(ds, 0x352, k, 6) for k in range(136)]
    sig = [string(ds, 0xEBE, k, 4) for k in range(22)]
    value = [bytes(ds[0xB52 + 5 * k:0xB57 + 5 * k]) for k in range(14)]
    bar = [bytes(ds[0xBA0 + 8 * k:0xBA8 + 8 * k]) for k in range(20)]
    used = set(b"".join(kv + mag + sig + value + bar)) | {PA, CURSOR, *b"+-"}
    print("codes in the CPU's fixed text:", " ".join(f"{c:02X}" for c in sorted(used)))
    print("of these, blank in the ROM:", [f"{c:02X}" for c in sorted(used) if not any(rom[c*8:c*8+8])])
    print("kV", kv[0], "to", kv[-1], "| mag", mag[0], "to", mag[-1])
    print("signal", b" ".join(sig).decode())
    print("micron values", value)
    print("marker lengths, px:", [sum(b + 1 for b in row if b < 8) for row in bar])

    with open(out / "glyphs.txt", "w") as t:
        for c in range(128):
            t.write(f"{c:02X}  ROM {c*8:03X}-{c*8+7:03X}  {name(c)}\n")
            for r, row in enumerate(glyph(rom, c)):
                t.write("    " + "".join("#" if p else "." for p in row) + f"  {rom[c*8+r]:02X}\n")
            t.write("\n")

    # Photograph data at the positions held in the CPU program
    def at(col_addr):
        return ds[col_addr + 1] * COLS + ds[col_addr]
    cells = bytearray(b" " * (COLS * ROWS))

    def put(pos, text):
        cells[pos:pos + len(text)] = text
    k = mag.index(b"  x1,000")
    vi, bi = ds[0x356 + 6 * k], ds[0x357 + 6 * k]
    put(at(0x10C), kv[10]); put(at(0x350), mag[k])
    put(at(0xB4F), value[vi]); put(at(0xB9D), bar[bi])
    put(at(0xC50), b"0001"); put(at(0xD10), b"20"); put(at(0xD1C), b"30")
    put(at(0xEBA), sig[0])
    box = (16, 26 * 8, 38 * 8, 28 * 8)
    good = screen(rom, cells).crop(box)
    good.resize((good.width * 4, good.height * 4)).save(out / "photo-data-example.png")

    faults = [
        ("Healthy", None),
        ("No chip, or outputs reading FF", lambda a, _: 0xFF),
        ("Data bit 3 stuck at 0", lambda a, _: rom[a] & ~8),
        ("Row line A0 stuck at 0", lambda a, _: rom[a & ~1]),
        ("Code line A3 stuck at 0", lambda a, _: rom[a & ~8]),
        ("Code line A10 stuck at 1", lambda a, _: rom[a | 0x400]),
    ]
    f, step = font(14), 80
    sheet = Image.new("RGB", (good.width * 3 + 20, step * len(faults) + 6), "#606060")
    d = ImageDraw.Draw(sheet)
    for n, (title, fn) in enumerate(faults):
        im = screen(rom, cells, fn or (lambda a, _: None)).crop(box)
        d.text((10, n * step + 5), title, fill="white", font=f)
        sheet.paste(im.resize((im.width * 3, im.height * 3)).convert("RGB"), (10, n * step + 25))
    sheet.save(out / "fault-examples.png")
    chart(rom, out / "character-set.png")


main()
