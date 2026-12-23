#!/usr/bin/env python3
"""Check a read of the FIS font chip (NP U70 or U66) using only the read itself.

usage: check_font_dump.py READ.bin [PICTURE.png]

Codes 80-FF hold the inverse of codes 00-7F, so each half checks the other.
PICTURE shows codes 00-1F as read and as rebuilt from the inverted half (needs Pillow).
"""
import hashlib
import sys

GOOD = "78a8d4317a06deaf63ccb6cade053d7b8d7731bb005947303d0304f928d7e152"


def main():
    rom = open(sys.argv[1], "rb").read()
    if len(rom) != 0x8000:
        sys.exit(f"size is {len(rom)}, a 27C256 has 32768 bytes")
    sha = hashlib.sha256(rom).hexdigest()
    print("SHA-256", sha)
    print("good read" if sha == GOOD else "NOT the known good content")
    print("0800-7FFF all FF:", set(rom[0x800:]) == {0xFF})
    bad = [i for i in range(0x400) if rom[i] ^ rom[i + 0x400] != 0xFF]
    fixed = bytes(b ^ 0xFF for b in rom[0x400:0x800]) + rom[0x400:]
    if bad:
        lines = 0
        for i in bad:
            lines |= rom[i] ^ rom[i + 0x400] ^ 0xFF
        print(f"halves disagree in {len(bad)} bytes, {bad[0]:03X} to {bad[-1]:03X}, data lines:",
              " ".join(f"D{n}" for n in range(8) if lines >> n & 1))
        print("rebuilt from the inverted half:",
              "good content" if hashlib.sha256(fixed).hexdigest() == GOOD else "still not the good content")
    else:
        print("the two halves agree")
    if len(sys.argv) > 2:
        picture(rom, fixed, sys.argv[2])


def picture(rom, fixed, out):
    from PIL import Image, ImageDraw
    s, pitch = 5, 48
    im = Image.new("RGB", (20 + 16 * pitch, 4 * pitch + 70), "#606060")
    d = ImageDraw.Draw(im)
    for n, (title, data) in enumerate((("As read", rom), ("Rebuilt from the inverted half", fixed))):
        top = 8 + n * (2 * pitch + 30)
        d.text((10, top), title + ", codes 00-1F", fill="white")
        for c in range(32):
            x, y = 10 + c % 16 * pitch, top + 18 + c // 16 * pitch
            d.rectangle([x, y, x + 8 * s - 1, y + 8 * s - 1], fill="black")
            for r in range(8):
                for k in range(8):
                    if data[c * 8 + r] >> (7 - k) & 1:
                        d.rectangle([x + k * s, y + r * s, x + k * s + s - 1, y + r * s + s - 1], fill="white")
    im.save(out)


main()
