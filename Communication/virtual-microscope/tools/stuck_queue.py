#!/usr/bin/env python3
"""What a broken send queue of one board does to the whole microscope, with HT on. The start takes about 2 minutes.

usage: stuck_queue.py --sw FOLDER length             FOLDER as for sessions.py
       stuck_queue.py --sw FOLDER evac
       stuck_queue.py --sw FOLDER auto124
       stuck_queue.py --sw FOLDER break [FROM TO]    numbers of the random cases, default 0 100
  length  puts a message with length byte FF, FE, FD or 00 into the queue of each board (EOS, HT, AUTO, EVAC, LV, ACU), then tries HT OFF
  evac    the same for EVAC only, with many length bytes and three invented contents of the rest of its queue
  auto124 the same for AUTO V1.24, put among the other boards of Filipe's set in place of V2.05
  break   the image is moved with the joystick, stopped and moved again. Then the queue of EOS is broken as its timer would do it,
          when it interrupts the main program that is storing a reply. Only this one moment is made by hand, the rest is what the programs do
STUCK = the reading position did not move for 20 to 30 s."""
import argparse, collections, os, pickle, random, sys, tempfile, traceback
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import sessions as S, vscope
READ = {'EOS': 0xF82F, 'HT': 0xF8A5, 'EVAC': 0xF85F, 'LV': 0xF7E5, 'ACU': 0xF7D5}      # reading position. The writing position is 3 higher


def parallel(jobs, n):
    """Every job continues from the same moment, in a copy of this process."""
    run = []
    def end(): p, h = run.pop(0); d = h.read(); os.waitpid(p, 0); return pickle.loads(d)
    for f, a in jobs:
        r, w = os.pipe(); p = os.fork()
        if not p:
            try: d = pickle.dumps(f(*a))
            except BaseException: d = pickle.dumps(traceback.format_exc())
            with os.fdopen(w, 'wb') as h: h.write(d)
            os._exit(0)
        os.close(w); run.append((p, os.fdopen(r, 'rb')))
        if len(run) >= n: yield end()
    while run: yield end()


def ht_off(s, secs=25):
    t = s.w.now; s.dll('sem_SetHT', 0); return 'HT off after %.1f s' % (s.w.now - t) if s.until(lambda: not s.last['HT'], secs) else 'HT STILL ON'


def length(s, b, val, wait):
    s.run(wait)
    if b == 'AUTO': mu = s.a.m.mu; get, put = lambda a: mu.mem_read(a, 1)[0], lambda a, v: mu.mem_write(a, bytes([v])); ring, n, rd, wr = 0x5838, 128, 0x58B9, 0x58BC
    else: get, put, rd = s.w[b].peek, s.w[b].poke, READ[b]; wr = rd + 3; ring, n = (rd - 17, 16) if b == 'EVAC' else (rd - 33, 32)
    a = get(rd)
    for i in range(n): put(ring + i, val if i == a else (2, 0x99, 0x99)[(i - a - 1) % 3])
    put(wr, (a + 4) % n); s.run(30)
    o = [(x if x >= 0 else -x - 1, w) for t, x, w in s.w.tap.out if x is not None and t > s.w.now - 6]; k = [i for i in range(len(o) - 1) if o[i][0] == 0xF1 and o[i + 1][0] == val]
    wire = '. In the last 6 s F1 %02X %d times, every %s bytes, senders: %s' % (val, len(k), '/'.join(map(str, sorted({y - x for x, y in zip(k, k[1:])}))), ', '.join(sorted({n for _, w in o for n in w}))) if val == 0xFE else ''
    return '%-4s length byte %02X: %-8s %s' % (b, val, 'STUCK' if get(rd) == a != get(wr) else 'moved on', ht_off(s)) + wire


def auto124(s, val, wait):
    """The program of AUTO V1.24 in place of V2.05. It sends an extra 00 after F1."""
    s.run(wait); mu = s.a.m.mu; get, put = lambda a: mu.mem_read(a, 1)[0], lambda a, v: mu.mem_write(a, bytes([v])); ring, rd, wr = 0x5900, 0x59A3, 0x58FE; a = get(rd)
    for i in range(128): put(ring + i, val if i == a else (2, 0x99, 0x99)[(i - a - 1) % 3])
    put(wr, (a + 4) % 128); s.run(30); stuck = get(rd) == a != get(wr)
    o = [(x if x >= 0 else -x - 1, w) for t, x, w in s.w.tap.out if x is not None and t > s.w.now - 6]; b = [x for x, _ in o]; k = [i for i in range(len(o) - 2) if b[i:i + 3] == [0xF1, 0, val]]
    only = {n for _, w in o for n in w} == {s.w['AUTO'].name}
    return 'AUTO V1.24 length byte %02X: %-8s %s. In the last 6 s F1 00 %02X %d times, distances in bytes: %s. %s' % (val, 'STUCK' if stuck else 'moved on', ht_off(s), val, len(k), '/'.join(map(str, sorted({y - x for x, y in zip(k, k[1:])}))) or '-', 'Only AUTO sends' if only else 'Other boards send too')


FILL = (2, 0x63, 4), (2, 0x42, 4), (3, 0x84, 1, 0)
def evac(s, val, fill, wait):
    """With the first contents HT OFF comes after 1 s, with the others after 30 s."""
    s.run(wait); get, put = s.w['EVAC'].peek, s.w['EVAC'].poke; ring, rd, wr = 0xF84E, 0xF85F, 0xF862; a = get(rd); late = 30 if fill else 1
    for i in range(16): put(ring + (a + i) % 16, FILL[fill][(i - 1) % len(FILL[fill])] if i else val)
    put(wr, (a + 4) % 16); s.run(late); h = ht_off(s); s.run(10); n = len(s.w.tap.out); s.run(5)
    turns = sum(w == (s.w['EVAC'].name,) and b == 0x24 for _, b, w in s.w.tap.out[n:])
    return 'length byte %02X, contents %d: %s, tried after %2d s. Then %s, %d turns of EVAC in 5 s' % (val, fill, h, late, 'queue empty' if get(rd) == get(wr) else 'still sending, length %02X' % get(ring + get(rd)), turns)


def broken(s, k):
    R = random.Random(k); d = s.dll; get, put = s.x.peek, s.x.poke; move = lambda p, fast=0: d('sem_SetFineShiftPoint', p, fast)
    move(R.randint(1, 8), R.choice((0, 1))); s.run(R.uniform(.3, 2)); move(0); s.run(R.uniform(.02, .3)); move(R.randint(1, 8)); s.run(R.uniform(.05, .8))
    reply = R.choice((b'\x8d\x40', b'\x8c\xff', bytes.fromhex('EF22010304011026'))); L = len(reply); t = s.w.now; s.inwire = True; before = get(0xF832)
    while True:                                             # the timer has just made a report, and there is room for more
        s.w.run(.0004); s.part += .0004; s.other(); w = get(0xF832)
        if w != before and (get(0xF82F) - w - 1) % 32 >= 12: break
        before = w
        if s.w.now - t > 5: s.inwire = False; return 'no room in the queue, not tried'
    s.inwire = False; last = [get(0xF80E + (w - 4 + i) % 32) for i in range(4)]; report = [0x8F if last[0] == 0x8E else 0x8E] + last[1:]
    for i, v in enumerate([4, *reply, *report[L:]]): put(0xF80E + (w + i) % 32, v)
    put(0xF832, (w + L + 1) % 32); s.run(5); move(0); s.run(6); a = get(0xF82F)
    if a == get(0xF832): return 'recovered within 11 s'
    s.run(20); b = get(0xF82F); r = 'recovered within 31 s' if b == get(0xF832) else 'STUCK at length byte FF' if a == b and get(0xF80E + b) == 0xFF else 'goes on with wrong messages'
    return r + ', ' + ('HT OFF works' if 'off' in ht_off(s) else 'HT OFF FAILS')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); p.add_argument('--sw', required=True); p.add_argument('test', choices=('length', 'evac', 'auto124', 'break')); p.add_argument('cases', nargs='*', type=int, default=(0, 100)); A = p.parse_args()
    S.SW = A.sw; vscope.cobus.TMP = tempfile.mkdtemp(prefix='vscope_'); n = max(1, (os.cpu_count() or 2) * 3 // 4)
    if A.test == 'auto124': vscope.cobus.auto205 = vscope.cobus.auto.image
    s = S.scope(**({'boards': vscope.FFY + ('ACU108',)} if A.test == 'length' else {})); S.beam(s)
    if A.test == 'length':
        for r in parallel([(length, (s, b, v, x)) for b in ('EOS', 'HT', 'AUTO', 'EVAC', 'LV', 'ACU') for v in (0xFF, 0xFE, 0xFD, 0) + (0x7F,) * (b == 'AUTO') for x in (.1, .137)], n): print(r, flush=True)
    elif A.test == 'auto124':
        for r in parallel([(auto124, (s, v, x)) for v in (0xFF, 0xFE, 0xFD, 0xFC, 0x7F, 0) for x in (.1, .137)], n): print(r, flush=True)
    elif A.test == 'evac':
        for r in parallel([(evac, (s, v, f, x)) for v in (4, 0xF, 0x10, 0x20, 0x23, 0x42, 0x63, 0x65, 0x71, 0x84, 0x99, 0xBA, 0xEF, 0xFE, 0xFF) for f in range(3) for x in (.1, .137)], n): print(r, flush=True)
    else:
        for r, c in sorted(collections.Counter(parallel([(broken, (s, k)) for k in range(*A.cases)], n)).items()): print('%4d  %s' % (c, r))
