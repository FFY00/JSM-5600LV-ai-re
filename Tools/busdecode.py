#!/usr/bin/env python3
"""Turn a recording of the RS485 bus between the boards into readable lines.

  busdecode.py capture.txt             one byte per item in hexadecimal, any separators, # starts a comment.
                                       A line may start with a time in seconds: "12.3456 F1 04 13 01 00 00 E8"
  busdecode.py --bin capture.bin       raw bytes, no times
  busdecode.py --listen /dev/ttyUSB0   listen live (needs pyserial). Never sends. --save FILE keeps the bytes
  options: --all      one line for everything (normally quiet rounds, searches and repeats are joined)
           --raw      add the bytes of each message
           --messages FILE   message names (default Communication/inter-board-bus/messages.tsv)

9600 baud, 8N1. What the bytes mean: Communication/inter-board-bus/2-protocol.md
From Python: Decoder(names).feed(time, byte) returns finished Items, .flush() the rest.
"""
import argparse, os, re, sys
from collections import namedtuple

HERE = os.path.dirname(os.path.abspath(__file__))
NAMES = os.path.join(HERE, '..', 'Communication', 'inter-board-bus', 'messages.tsv')
BOARD = {0x20: 'FIS', 0x21: 'AUTO', 0x22: 'EOS', 0x23: 'PANEL', 0x24: 'HT', 0x25: 'EVAC',
         0x30: 'PRD', 0x31: 'LV', 0x32: 'OPTION', 0x33: 'LBG'}
Item = namedtuple('Item', 't kind text data')    # kind: token message refused reset search found order noise
MAXLEN = 140       # a normal message has at most 24 bytes. The HT board can send one of 131, see 3-messages.md


def board(a): return BOARD.get(a, '%02X' % a)


def load_names(path=NAMES):
    """messages.tsv: code (hex, x = any digit), meaning, sender, ... The line with the column names is skipped."""
    out = []
    if path and os.path.exists(path):
        for line in open(path, encoding='utf-8'):
            f = line.rstrip('\n').split('\t')
            if len(f) >= 3 and re.fullmatch('[0-9A-Fx]{4}', f[0]): out.append((re.compile(f[0].replace('x', '.')), f))
    out.sort(key=lambda e: e[1][0].count('x'))
    return out


class Decoder:
    def __init__(s, names=None):
        s.names = load_names() if names is None else names
        s.buf, s.t0, s.last = [], None, None       # an unfinished frame or log-in item
        s.turn = None                              # who was given the token last
        s.asked = None                             # address of the last search question
        s.prev = None                              # last message, to spot repeats
    def name(s, data):
        w = ''.join('%02X' % b for b in data[:2])
        return next((f for r, f in s.names if len(w) == 4 and r.fullmatch(w)), None)

    def feed(s, t, b):
        out = []
        # A pause inside a frame means it broke off: no board waits longer than about 50 ms
        if s.buf and t is not None and s.last is not None and t - s.last > .06: out += s.flush()
        s.last = t
        if s.buf: return out + s.more(b)
        if b == 0: return out                      # filler of the drivers
        s.t0 = t
        if b in (0xF1, 0xFB, 0xFD): s.buf = [b]; return out
        if b == 0x20 and s.prev == 'FA': s.buf = [0xFA, b]; return out      # short log-in: no search before it
        return out + [s.single(b)]

    def single(s, b):
        if b == 0xFA: s.turn, s.prev = None, 'FA'; return Item(s.t0, 'reset', 'log-in wanted (FA)', [b])
        s.prev = None if s.prev == 'FA' else s.prev
        asked, s.asked = s.asked, None
        if b == asked: return Item(s.t0, 'found', '%02X (%s) answers' % (b, board(b)), [b])
        if b == 0xF9: return Item(s.t0, 'refused', 'REFUSED (F9), message must be repeated', [b])
        if 0x20 <= b < 0x80: s.turn = b; return Item(s.t0, 'token', 'turn of %s' % board(b), [b])
        return Item(s.t0, 'noise', 'unknown byte %02X' % b, [b])

    def more(s, b):
        k, d = s.buf[0], s.buf
        if k == 0xF1:
            if b == 0 and len(d) == 1: return []   # FIS and AUTO send F1 00
            d.append(b)
            if len(d) == 2 and not 1 <= b <= MAXLEN: return s.flush()
            return [s.message()] if len(d) == d[1] + 3 else []
        if k == 0xFB:
            if b == 0: return []
            d.append(b); s.buf = []
            if b == 0xFD: s.buf = [0xFD]; return []
            if not 0x20 <= b < 0x80: return [Item(s.t0, 'noise', 'unknown byte FB', [0xFB])] + s.feed(s.last, b)
            s.asked = b
            return [Item(s.t0, 'search', 'is there a board %02X (%s)?' % (b, board(b)), d)]
        # FD, or FA in a short log-in: 20 22, then 22 from that board, 22 24, 24 from that board, ... ended by FE
        if 0x20 <= b < 0x80: d.append(b); return []
        if b not in (0xF1, 0xFA, 0xFB, 0xFD, 0xFE): return []                  # 00 or noise
        out = s.order(b == 0xFE)
        s.buf = []
        if b == 0xFE: s.turn = 0x20; return out
        s.t0 = s.last
        if b != 0xFA: s.buf = [b]; return out
        return out + [s.single(b)]

    def order(s, done):
        a, ring = s.buf[1:], []
        for x in a:
            if x not in ring: ring.append(x)
        silent = [x for x in ring if x != 0x20 and a.count(x) < 2]
        what = 'short log-in' if s.buf[0] == 0xFA else 'log-in'
        return [Item(s.t0, 'order', what + (' finished: ' if done else ' BROKE OFF: ') + ', '.join(
            board(x) + (' (no answer)' if x in silent else '') for x in ring), s.buf)]

    def message(s):
        d, s.buf = s.buf, []
        data = d[2:-1]
        words = ' '.join(''.join('%02X' % x for x in data[i:i + 2]) for i in range(0, len(data), 2))
        if sum(d[1:]) & 255: return Item(s.t0, 'noise', 'DAMAGED message: %s' % words, d)
        f = s.name(data)
        who = board(s.turn) if s.turn else '?'
        again = ' (again)' if s.prev == (s.turn, data) else ''
        s.prev = (s.turn, data)
        return Item(s.t0, 'message', '%-5s sends %s%s%s' % (who, words, '  ' + f[1] if f else '  (not in the list)', again), d)

    def flush(s):
        if not s.buf: return []
        d, s.buf = s.buf, []
        if d[0] in (0xFA, 0xFD): s.buf = d; out = s.order(False); s.buf = []; return out
        return [Item(s.t0, 'noise', 'broken off: ' + ' '.join('%02X' % x for x in d), d)]


def lines(items, every=False, raw=False):
    """Text lines. Runs of the same thing (turns, searches, FA, repeats of a refused message) become one line
    each, unless every is set."""
    run, kind, noise = [], None, 0
    def fmt(t, x): return ('%10.3f  ' % t if t is not None else '') + x
    def group(i):
        if i.kind in ('search', 'found'): return 'search'
        if i.kind == 'reset' and kind == 'search': return 'search'      # the search starts again
        if i.kind == 'reset' or i.kind == 'order' and 'BROKE OFF' in i.text: return 'reset'
        return i.kind if i.kind in ('token', 'refused') else 'refused' if i.text.endswith('(again)') and kind == 'refused' else None
    def fold():
        nonlocal noise, run, kind
        if kind == 'search':
            n = len(run)
            while run[n - 1].kind == 'reset': n -= 1
            if n < len(run):                       # FA after the last question is not part of the search
                rest, run = run[n:], run[:n]; yield from fold(); run, kind = rest, 'reset'
        a, b = run[0].t, run[-1].t
        span = ' in %.2f s' % (b - a) if a is not None and b - a > .005 else ''
        data = [i.data[0] for i in run]; n, noise = noise, 0
        if kind == 'token':
            ring = []
            for x in data:
                if x in ring: break
                ring.append(x)
            x = ('quiet: %d turns%s, order ' % (len(run), span) if len(run) > len(ring) else 'turns: ') + ' '.join('%02X' % x for x in ring)
            if len(run) == len(ring) + 1 or len(run) < 4: x = 'turns: ' + ' '.join('%02X' % x for x in data)
        elif kind == 'search':
            found = list(dict.fromkeys(i.data[0] for i in run if i.kind == 'found')); tries = 1 + sum(i.kind == 'reset' for i in run)
            stops = [run[i - 1].data[1] for i in range(1, len(run)) if run[i].kind == 'reset' and run[i - 1].kind == 'search']
            q = [i.data[1] for i in run if i.kind == 'search']
            x = 'search%s%s: %d questions, ends at FB %02X. Answered: %s' % (span, ', %d times' % tries if tries > 1 else '', len(q), max(set(stops), key=stops.count) if stops else q[-1], ', '.join('%02X %s' % (y, board(y)) for y in found) or 'none') if q else run[0].text
        elif kind == 'reset':
            bad = [i for i in run if i.kind == 'order']
            x = 'log-in wanted (FA), %d times%s' % (sum(i.kind == 'reset' for i in run), span) + ('. %d x %s' % (len(bad), bad[-1].text) if bad else '')
        else:
            m = [i for i in run if i.kind == 'message']
            x = 'REFUSED (F9)' + (' %d times%s, repeated each time:%s' % (sum(i.kind == 'refused' for i in run), span, m[-1].text[11:]) if m else '')
        yield fmt(a, x + (' (%d stray bytes)' % n if n else ''))
    for i in items:
        if every: yield fmt(i.t, i.text + ('   [' + ' '.join('%02X' % b for b in i.data) + ']' if raw else '')); continue
        if i.kind == 'noise' and len(i.data) == 1: noise += 1; continue        # cut-off bytes of a driver switching
        g = group(i)
        if run and g != kind: yield from fold(); run = []
        kind = g
        if g: run.append(i); continue
        yield fmt(i.t, i.text + ('   [' + ' '.join('%02X' % b for b in i.data) + ']' if raw else ''))
    if run: yield from fold()


def read_text(f):
    for line in f:
        line = line.split('#')[0].strip()
        t = None
        m = re.match(r'(\d+\.\d+)\s+(.*)', line)
        if m: t, line = float(m[1]), m[2]
        for x in re.findall(r'(?:0x)?([0-9A-Fa-f]{2})(?![0-9A-Fa-f])', line): yield t, int(x, 16)


def listen(port, save=None):
    import serial, time
    p = serial.Serial(timeout=.02); p.port, p.baudrate = port, 9600
    p.rts = p.dtr = False                       # some adapters use RTS or DTR to switch their driver on
    p.open(); p.reset_input_buffer()
    t0 = time.monotonic()
    while True:
        b = p.read(1)
        t = time.monotonic() - t0
        if b and save: save.write('%.4f %02X\n' % (t, b[0])); save.flush()
        yield (t, b[0]) if b else (t, None)


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('file', nargs='?'); a.add_argument('--bin'); a.add_argument('--listen'); a.add_argument('--save')
    a.add_argument('--all', action='store_true'); a.add_argument('--raw', action='store_true')
    a.add_argument('--messages', default=NAMES)
    o = a.parse_args()
    d = Decoder(load_names(o.messages))
    def items(src):
        for t, b in src:
            if b is None: continue
            yield from d.feed(t, b)
        yield from d.flush()
    if o.listen: src = listen(o.listen, open(o.save, 'w') if o.save else None)
    elif o.bin: src = ((None, b) for b in open(o.bin, 'rb').read())
    else: src = read_text(open(o.file) if o.file and o.file != '-' else sys.stdin)
    try:
        for x in lines(items(src), o.all, o.raw): print(x, flush=True)
    except (KeyboardInterrupt, BrokenPipeError): pass


if __name__ == '__main__': main()
