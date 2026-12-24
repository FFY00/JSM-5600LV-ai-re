#!/usr/bin/env python3
"""Can the send queue of the AUTO board stop at a length byte FF by itself? That stops the whole bus, and then HT OFF from the PC does not arrive.
usage: auto_stuck.py [tries per case, default 2000]         the ring alone, in Python. Fast
       auto_stuck.py --program [tries, default 48]           the real program in the emulator, and the same moment in the Python ring. Slow, about 1 minute per try
Scan mode 0 (Scan 1) is on, so a timer interrupt puts the report 66cc bb00 in the ring every 0.7 s. The PC gives commands. Once, the report comes while the
main program is storing one of its own messages. Only this moment is set by hand. The board gets a turn of the bus every 33 ms and sends one message.
cc = contrast, bb = brightness of the exposure marker: FF = one step too low, 00 = right. The result depends strongly on cc,
so every try has another cc from 00 to 08, where nothing else is said.
STUCK FF = the reading position stands still at a byte FF, and the board sends F1 00 at every turn.
STUCK FE = the counter of sent bytes (8 bits) starts again before the message ends. The message never ends. V1.24 sends one byte more, so FD does the same."""
import multiprocessing as mp, os, random, sys
from collections import Counter
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
TURN, N = .033, 128
ENDLESS = (0xFE,) if 'V2.05' in os.path.abspath(__file__) else (0xFE, 0xFD)
# The timer strikes after this many bytes of the message are stored (0 = after reading the writing position), and for how many instructions
# this is the case (E: counted in the program, all moments of 5202 and EF21). Before and after that, nothing breaks. -1 = after the last byte
SLOTS = {2: ((0, 5), (1, 16), (2, 15), (3, 10)), 8: ((0, 5), (1, 16), (2, 15), (3, 15), (4, 15), (5, 15), (6, 15), (7, 15), (8, 15), (9, 10))}


class Ring:
    """F: queue_message, tx_space, isr_serial_tx"""
    def __init__(q): q.b, q.rd, q.wr = bytearray(N), 0, 0
    def put(q, d, hit=None, report=None):
        if (q.rd - q.wr) % N - 2 < len(d) and q.rd != q.wr: return False
        w = q.wr; d = bytes([len(d)]) + d
        for i in range(len(d) + 1):
            if i == hit: q.put(report)
            if i < len(d): q.b[(w + i) % N] = d[i]
        q.wr = (w + len(d)) % N; return True
    def turn(q):
        if q.rd == q.wr: return None
        n = q.b[q.rd]
        if n in ENDLESS: return None
        a = bytes(q.b[(q.rd + 1 + i) % N] for i in range(n)) if n < 255 else None
        q.rd = (q.rd + (n + 1 & 255)) % N; return a


def talk(R, w):
    "What the program sends for a command: (seconds after the command, message). E: order and times from conditions.py"
    H = bytes.fromhex; v = lambda h: H(h) + R.randrange(0x400, 0xC00).to_bytes(2, 'big'); t = R.uniform(1, 8)
    if w == 0x6F21: return [(0, H('EF21020005020805'))]
    acb = [v('9500'), v('9600')] * R.choice((1, 2)); before = R.choice(([H('900007D0')], acb, []))        # E: all of these were seen, they depend on what ran before
    end = {0x5201: acb, 0x5301: [v('8900')], 0x5401: [v('8A00'), v('8B00')]}[w]; tail = end + [H('5D00')] if w != 0x5301 else before + [H('5D00')] + end
    return [(0, H('5D01')), (.04, H('%02X04' % (w >> 8)))] + [(t, x) for x in tail + [H('4B00'), H('%02X02' % (w >> 8))]]


def story(R, w, bb, which):
    """Some minutes of commands in Scan 1, then the bad moment in message WHICH of command W, then ten more minutes."""
    q = Ring(); t0 = R.uniform(0, 1); todo = []; t = 0; TURN = R.uniform(.031, .038); gap = lambda: R.uniform(.64, .80)      # E: both vary like this
    def command(t, w): todo.extend((t + dt, x) for dt, x in talk(R, w))
    for _ in range(R.randint(1, 6)): t += R.uniform(12, 90); command(t, R.choice((0x5201, 0x5301, 0x5401)))
    t += R.uniform(12, 90); m = talk(R, w); at = next(x for x in m if x[1] == which); mark = t + at[0], at[1]; todo += [(t + a, x) for a, x in m]; hit = t + at[0]; end = hit + 600
    while t < end: t += R.uniform(12, 90); command(t, R.choice((0x5201, 0x5301, 0x5401)))
    todo.sort(key=lambda x: x[0]); rep, turn, done = t0, 0, None; report = lambda: bytes((0x66, *(bb() if callable(bb) else bb), 0)); i = 0; still = 0
    while True:
        a = todo[i][0] if i < len(todo) else 1e9; t = min(a, rep, turn)
        if t > end: return 'wrong messages go on', end - hit
        if t == a:
            x = todo[i][1]; i += 1
            if done is None and (a, x) == mark: s = SLOTS[len(x)]; done = R.choices([p for p, _ in s], [n for _, n in s])[0]; q.put(x, done, report()); rep = t + gap()
            elif not q.put(x): todo.insert(i, (t + TURN, x))        # full: the program repeats it and does nothing else
        elif t == rep: rep += gap(); q.put(report())
        else:
            turn += TURN; r = q.rd; q.turn()
            if done is not None:
                if q.rd == q.wr: return 'recovered', t - hit
                if q.rd == r: return 'STUCK %02X' % q.b[r], t - hit


def many(job):
    w, name, which, n = job; R = random.Random(repr(job)); c = Counter(); late = []
    for _ in range(n):
        cc = R.randrange(9); bb = {'bb = FF': (cc, 0xFF), 'bb = FE': (cc, 0xFE), 'bb = FF and FE': lambda: (cc, R.choice((0xFF, 0xFF, 0xFE))), 'cc = FF': (0xFF, 0), 'cc, bb = 00 to 08': (cc, R.randrange(9))}[name]
        r, t = story(R, w, bb, which); c[r] += 1; late += [t] * (r[0] == 'S')
    return job, c, sorted(late)


# ---- the real program

class Bus:
    """Gives the board its turn every 33 ms, byte by byte. Replaces the simple bus of board.py, which empties the ring at once."""
    def __init__(b, m):
        from board import QUEUE, WAITING; import conditions as C, unicorn as U
        b.LOADED = QUEUE + 0x4F; b.X = __import__('unicorn.x86_const', fromlist=['x']); b.m, b.d, b.next, b.arm, b.busy, b.out, b.broke = m, C.Direct(m), m.t, None, False, [], None
        b.d.log_in(); m.bus = False; b.due0, b.ticks0 = m.due, m.ticks; m.due = lambda: b.due0() or m.t >= b.next; m.ticks = b.ticks
        m.u.hook_add(U.UC_HOOK_CODE, b.queue, None, QUEUE, QUEUE); m.u.hook_add(U.UC_HOOK_CODE, b.idle, None, WAITING, WAITING)
    def ticks(b):
        m = b.m; due = m.due; m.due = b.due0; busy = b.busy; b.busy = True; b.ticks0(); m.due = due
        while m.t >= b.next: b.next += TURN; b.turn()
        b.busy = busy
    def turn(b):
        m, d = b.m, b.d; a = m.serial_in(0x21)
        for i in range(700):
            x = m.serial_in(None); a += x
            if not x and i > 2 or len(a) > 600: break
        if len(a) > 600: b.out.append((m.t, bytes(a))); m.stop = 'endless'; return
        if a[:1] == [0xF1]: m.serial_in(0x00)
        for i in range(12): m.serial_in(None)
        if a[:1] != [0xF1]: return
        b.out.append((m.t, bytes(a))); f = a[1:]; f = f[1:] if f[0] == 0 and len(f) > 2 and f[1] else f; n = f[0]; p = f[1:1 + n]
        if n and len(p) == n and not n & 1: w = [p[i] << 8 | p[i + 1] for i in range(0, n, 2)]; m.sent.append((m.t, w)); m.host(w)
    def idle(b, u, a, s, x):
        if not b.m.queue: b.m.t += .001                             # quicker: the empty waiting loop is passed in steps of 1 ms
    def queue(b, u, a, s, x):
        m = b.m; m.stuck = 0
        if b.busy: return
        m.t += .0001
        if m.stop or m.limit and m.t > m.limit: m.stop = m.stop or 'time limit'; u.emu_stop(); return     # the program repeats for ever when the ring is full
        if b.arm is not None:
            sp = (u.reg_read(b.X.UC_X86_REG_SS) << 4) + u.reg_read(b.X.UC_X86_REG_SP); w = m.u.mem_read((m.rw(sp + 8) << 4) + m.rw(sp + 6), 2)
            if w == b.arm: b.arm = None; b.busy = True; m._go(b.hit); return
        if m.due(): b.busy = True; m._go(b.now)
    def now(b): b.m.ticks(); b.d.go(1); b.busy = False
    def hit(b):
        m, d = b.m, b.d; m.u.ctl_flush_tb()                      # without this, Unicorn 2.1.4 runs on through code it already knows
        while d.pc() != b.LOADED: d.go(1)                            # the writing position is read. From here to its end the message is in danger
        d.go(b.moment); m.u.mem_write(d.var['report_ticks_4B'], bytes(2)); m.interrupt(0xFA); d.go(1); b.broke = True; b.busy = False


def real(k):
    """The program runs, breaks its ring, and runs on for 25 s. The Python ring starts from the same memory, with the same later messages."""
    m, b = START[(0, 1, 1, 2)[k // 6 % 4]]; d = b.d; R = random.Random('p%d' % k); word, arm = ((0x6F21, 'EF21'), (0x5201, '5202'), (0x5301, '5302'), (0x5401, '5402'), (0x5301, '4B00'), (0x5301, '5304'))[k % 6]
    m.run(seconds=R.uniform(22, 40)); b.moment = R.randint(0, 135 if arm == 'EF21' else 45); b.arm = bytes.fromhex(arm); m.queue.append([word]); m.run(until=lambda m: b.broke, seconds=60)
    if not b.broke: return k, arm, None, None
    new = []; old = m.interrupt; q = Ring(); n0 = len(b.out)
    state = lambda: (bytes(m.u.mem_read(d.TX, N)), m.rb(d.RD), m.rb(d.WR))
    from board import QUEUE; import unicorn as U, unicorn.x86_const as X
    m.run(until=lambda m: m.rb(d.WR) != -1, seconds=.0001); ring, rd, wr = state(); q.b, q.rd, q.wr = bytearray(ring), rd, wr
    def seen(u, a, s, x):
        sp = (u.reg_read(X.UC_X86_REG_SS) << 4) + u.reg_read(X.UC_X86_REG_SP); n = m.rb(sp + 6); o, g = m.rw(sp + 8), m.rw(sp + 10); new.append((len(b.out), bytes(u.mem_read((g << 4) + o, n))))
    m.u.hook_add(U.UC_HOOK_CODE, seen, None, QUEUE + 1, QUEUE + 1); m.u.ctl_remove_cache(QUEUE & ~0xFFF, QUEUE + 0x1000); m.stop = None; m.run(seconds=25)
    late = b.out[-12:]; stuck = m.rb(d.RD) != m.rb(d.WR) and m.rb(d.TX + m.rb(d.RD)) in (0xFF, *ENDLESS) and (len(b.out[-1][1]) > 600 or len({x for _, x in late}) == 1 and len(late[0][1]) < 5)
    i, r2 = 0, None
    for turn in range(n0, len(b.out) + 1):
        while i < len(new) and new[i][0] <= turn: q.put(new[i][1]); i += 1
        r = q.rd; q.turn()
        if q.rd == r and q.rd != q.wr: r2 = 'STUCK %02X' % q.b[q.rd]; break
    return k, arm, 'STUCK %02X' % m.rb(d.TX + m.rb(d.RD)) if stuck else 'in step again' if m.rb(d.RD) == m.rb(d.WR) else 'wrong messages', r2 or ('in step again' if q.rd == q.wr else 'wrong messages'), b''.join(x for _, x in b.out[n0:n0 + 5]).hex()[:120], late[-1][1][:12].hex()


def program(n):
    import conditions as C
    for off in ([], [0x1E0C, 0x00FE], [0x1E0C, 0x02FF]):
        m = C.scene(20); C.command(m, 0x5201); C.command(m, 0x5301); C.send(m, [0x4B80], s=2)
        if off: C.send(m, off, s=2)
        print('    reports', '%04X %04X' % tuple(m.sent[-1][1]), flush=True); START.append((m, Bus(m)))
    c = Counter()
    with mp.get_context('fork').Pool(4, maxtasksperchild=1) as P:
        for k, w, *r in P.imap_unordered(real, TRIES or range(n)): c[('FF', 'FF', 'FF', '00')[k // 6 % 4], w, r[0], r[1]] += 1; print('   ', k, w, *r, flush=True)
    for x in sorted(c, key=str): print('  bb = %s, bad moment in %s: program %s, Python ring %s: %d' % (*x, c[x]))


START, TRIES = [], []
if __name__ == '__main__':
    n = next((int(a) for a in sys.argv[1:] if a.isdigit()), None)
    if '--only' in sys.argv: TRIES = [n]
    if '--program' in sys.argv: program(n or 48); sys.exit()
    jobs = [(w, bb, x, n or 2000) for w in (0x6F21, 0x5201, 0x5301, 0x5401) for _, x in talk(random.Random(1), w) if len(x) != 4 for bb in ('bb = FF', 'bb = FE', 'bb = FF and FE', 'cc = FF', 'cc, bb = 00 to 08')]
    with mp.Pool(4) as P:
        for (w, bb, i, k), c, late in P.imap(many, jobs):
            print('  %04X, bad moment in %-16s %-18s' % (w, i.hex().upper() + ',', bb + ':'), ', '.join('%s %.1f %%' % (r, 100 * c[r] / k) for r in ('recovered', 'wrong messages go on', 'STUCK FF', 'STUCK FE', 'STUCK FD') if c[r]), '(half of them within %.1f s)' % late[len(late) // 2] if late else '', flush=True)
