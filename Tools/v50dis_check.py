#!/usr/bin/env python3
"""Compares a v50dis.py listing with ndisasm (NASM's disassembler, separate code from capstone).

  v50dis_check.py LISTING.asm JOINED.bin

Each instruction is decoded again on its own. Reports differences in length, operation or
branch target, and bytes in the listing that differ from the image.
"""
import re, subprocess, sys, tempfile

SAME = {'je': 'jz', 'jne': 'jnz', 'jae': 'jnc', 'jb': 'jc', 'jbe': 'jna', 'ja': 'ja', 'jge': 'jnl', 'jg': 'jg', 'jle': 'jng',
        'jp': 'jpe', 'jnp': 'jpo', 'lcall': 'call', 'ljmp': 'jmp', 'cwde': 'cbw', 'wait': 'fwait', 'sal': 'shl', 'cdq': 'cwd'}
PAD = 16                              # ndisasm needs room after each instruction


def main():
    lst, img = open(sys.argv[1]).read().split('\n'), open(sys.argv[2], 'rb').read()
    base = 0x100000 - len(img)
    items, bad = [], 0
    for l in lst:
        m = re.match(r'  ([0-9A-F]{4}):([0-9A-F]{4})  ((?:[0-9a-f]{2})+) +(\S.*)', l)
        if not m: continue
        seg, off, raw, txt = int(m[1], 16), int(m[2], 16), bytes.fromhex(m[3]), m[4].split(';')[0].strip()
        a = seg * 16 + off - base
        if img[a:a + len(raw)] != raw: print('bytes differ', l); bad += 1
        items.append((seg, off, raw, txt, l))
    # one slot per instruction, filled up with nop, so each is decoded alone
    buf = b''.join(i[2] + b'\x90' * (PAD - len(i[2])) for i in items)
    with tempfile.NamedTemporaryFile() as f:
        f.write(buf); f.flush()
        out = subprocess.run(['ndisasm', '-b16', f.name], capture_output=True, text=True, check=True).stdout
    got = {}
    for l in out.split('\n'):
        m = re.match(r'([0-9A-F]{8})  ([0-9A-F]+) +(.*)', l)
        if m: got[int(m[1], 16)] = (len(m[2]) // 2, m[3])
    for n, (seg, off, raw, txt, l) in enumerate(items):
        if n * PAD not in got: print('no result', l); bad += 1; continue
        size, nd = got[n * PAD]
        strip = lambda t: re.sub(r'^(rep|repe|repne|repz|repnz|lock|[cdes]s) +', '', t).replace('[cs:', '[')
        op, ndop = strip(txt).split()[0], strip(strip(nd)).split()[0]
        ok = size == len(raw) and SAME.get(op, op) == SAME.get(ndop, ndop)
        t = re.match(r'(?:jmp|call|j\w+|loop\w*) (?:word |short |near )*0x([0-9a-f]+)$', nd)
        mine = re.search(r'(?:loc|sub)_([0-9A-F]{4})_([0-9A-F]{4})$', txt)
        if ok and t and mine and raw[0] not in (0x9A, 0xEA):       # relative: move from the slot to the real place
            ok = (int(t[1], 16) - n * PAD + off) & 0xffff == (int(mine[1], 16) * 16 + int(mine[2], 16) - seg * 16) & 0xffff
        if not ok: print('differs:', l.strip(), '| ndisasm:', nd); bad += 1
    print('%d instructions compared, %d differences' % (len(items), bad))


if __name__ == '__main__': main()
