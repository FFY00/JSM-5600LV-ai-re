#!/usr/bin/env python3
"""Compare a recording of the RS485 bus with what a healthy microscope does.

  buscheck.py capture.txt      same input as busdecode.py: hexadecimal bytes, a line may start with a time in seconds
  buscheck.py --bin raw.bin    raw bytes. Without times, everything about speed and waiting is left out

It prints three parts: what the machine did, what looks normal, what does not. "Normal" comes from the
firmware and from simulations. No real recording has been compared yet, so times are a rough guide.
Explanation: Communication/inter-board-bus/6-normal-recording.md
"""
import argparse, collections, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import busdecode as bd

NEEDED = (0x20, 0x21, 0x22, 0x24, 0x25)
# request, regular expression of the answer, longest wait in the simulation times about 3 (s), who answers
ANSWERS = [
    ('0[4-7C]..', lambda w: '%02X' % (0x80 + int(w[:2], 16)), .5, 'EOS'), ('0D..', lambda w: '8D', .5, 'EOS'),
    ('0[89ABEF]0[01]', lambda w: '%02X' % (0x80 + int(w[:2], 16)), .6, 'EOS'), ('1[05678]00', lambda w: '%02X' % (0x80 + int(w[:2], 16)), .5, 'EOS'),
    ('00..', lambda w: '4704', 1, 'EOS'), ('00..', lambda w: '80', 4, 'HT'), ('01..', lambda w: '81|77C0', 3, 'HT'), ('0[23]..', lambda w: '8' + w[1], 2, 'HT'),
    ('4000', lambda w: '4002', .5, 'HT'), ('4001', lambda w: '4004', .5, 'HT'),
    ('4201', lambda w: '4204|4202', .5, 'EVAC'), ('4301', lambda w: '4304|4302', .5, 'EVAC'), ('440[01]', lambda w: '440[24]', 1, 'EVAC'),
    ('4700', lambda w: '4702', .5, 'EOS'), ('4701', lambda w: '4704', .5, 'EOS'), ('4B0.', lambda w: '4B8' + w[3], .6, 'EOS'), ('510.', lambda w: '518', .5, 'EOS'),
    ('5201', lambda w: '5204', 1.5, 'AUTO'), ('5301', lambda w: '5304', 1.5, 'AUTO'), ('5401', lambda w: '5404', 1.5, 'AUTO'),
    ('5204', lambda w: '5202', 40, 'AUTO'), ('5304', lambda w: '5302', 90, 'AUTO'), ('5404', lambda w: '5402', 60, 'AUTO'),
    ('5D01', lambda w: '5D04', .5, 'EOS'), ('5D00', lambda w: '5D02', .5, 'EOS'), ('6000', lambda w: '80', 4, 'HT'),
    ('63FF', lambda w: '630', 1, 'EVAC'), ('64FF', lambda w: '64', .5, 'EVAC'), ('65FF', lambda w: '65', .5, 'EVAC'), ('7105', lambda w: '7185', .5, 'LV'), ('4804', lambda w: '4802', 6, 'EOS'),
]
VAC = {'6300': 'starting or locked', '6301': 'DP BACK', '6302': 'PRE EVAC', '6303': 'EVAC', '6304': 'HT READY', '6305': 'VENT', '6306': 'good, but airlock contact open'}
SHOW = {'4004': 'HT is on', '4002': 'HT is off', '6101': 'filament current present', '6100': 'no filament current', '61FF': 'filament open', '4404': 'low vacuum mode', '4402': 'high vacuum mode',
        '4304': 'vent accepted', '4204': 'pump-down accepted', '772F': 'EOS start-up finished', '5302': 'automatic focus finished', '5402': 'automatic stigmator finished', '5202': 'automatic contrast finished',
        '6904': 'HT collector voltage low', '77E1': 'FIS: the PC is silent'}


class Check:
    def __init__(s, items, timed):
        s.i, s.timed, s.good, s.bad, s.story = items, timed, [], [], []
        s.msg = [(i, ''.join('%02X' % b for b in i.data[2:4])) for i in items if i.kind == 'message']
        s.end = max((i.t for i in items if i.t is not None), default=0)
    def at(s, t): return 'at %.1f s' % t if s.timed and t is not None else ''
    def add(s, ok, good, bad): (s.good if ok else s.bad).append(good if ok else bad)

    def ring(s):
        n = collections.Counter(i.kind for i in s.i); tk = [i for i in s.i if i.kind == 'token']; junk = sum(len(i.data) for i in s.i if i.kind == 'noise')
        if not tk and not n['search']:
            s.bad.append('No turns and no search for boards. %s' % ('Nothing but unknown bytes: wrong speed (9600 baud, 8N1), or the two wires are swapped.' if junk > 20 else 'The bus is silent: FIS does not run, or the adapter is not connected.')); return False
        if not tk:
            q = [i.data[1] for i in s.i if i.kind == 'search']; last = collections.Counter(a.data[1] for a, b in zip(s.i, s.i[1:]) if a.kind == 'search' and b.kind == 'reset')
            miss = last.most_common(1)[0][0] if last else q[-1]
            s.bad.append('The log-in never finishes. The search ends at %02X: %s does not answer.' % (miss, bd.board(miss))); return False
        c = collections.Counter(i.data[0] for i in tk); boards = [a for a in c if c[a] > max(c.values()) * .05]
        miss = [bd.board(a) for a in NEEDED if a not in boards]
        s.add(not miss, 'All needed boards take turns: %s.' % ', '.join(bd.board(a) for a in boards), 'No turns of %s.' % ', '.join(miss))
        if s.timed:
            f = [i.t for i in tk if i.data[0] == 0x20]; r = sorted(b - a for a, b in zip(f, f[1:]) if b - a < .4)
            if r:
                low, exp = r[len(r) // 20], .0055 * len(boards)
                s.add(.5 * exp < low < 2 * exp, 'A quiet round takes %.0f ms with %d boards.' % (low * 1000, len(boards)), 'A quiet round takes %.0f ms with %d boards, expected about %.0f ms.' % (low * 1000, len(boards), exp * 1000))
            gap = [(b.t - a.t, a.t) for a, b in zip(s.i, s.i[1:]) if a.t > tk[0].t and b.t - a.t > .15]
            s.add(not gap, 'The bus never pauses.', '%d pauses. The longest is %.1f s %s.' % ((len(gap),) + (max(gap)[0], s.at(max(gap)[1])) if gap else (0, 0, '')))
        # log-in again after the first turns: the bus stopped
        first = next((i.t for i in s.i if i.kind == 'message'), None) if s.timed else None; stop, open_, seen, back = [], None, set(), 0
        for k, i in enumerate(s.i) if first is not None else ():
            if i.kind == 'reset' and i.t > first and open_ is None:
                c = collections.Counter(j.data[0] for j in s.i[max(0, k - 12):k] if j.kind == 'token').most_common(1)
                open_ = [i.t, c[0][0] if c and c[0][1] > 2 else None, None, any(a.t is not None and b.t - a.t > 2 for a, b in zip(s.i[max(0, k - 3):k], s.i[max(0, k - 2):k + 1]))]; stop.append(open_)
            elif i.kind in ('reset', 'search', 'order'): seen, back = set(), i.t
            elif i.kind == 'token' and open_:                                     # boards take turns for 0.2 s: the bus is back
                seen.add(i.data[0])
                if len(seen) > 2 and i.t > back + .2: open_[2] = i.t; open_ = None
        if s.timed and not stop: s.good.append('No new log-in after the start.')
        short = [x for x in stop if x[2] and x[2] - x[0] < 1]
        if short: s.bad.append('Short interruptions: %d, first %s. One in some minutes also happens in the simulation, see the page. Many: look at plugs, cable and supply.' % (len(short), s.at(short[0][0])))
        for x in stop:
            if x in short: continue
            who = 'FIS' if x[3] else bd.board(x[1]) if x[1] else 'A board'
            s.bad.append('%s %s: %s' % (who, s.at(x[0]), 'it restarted or was unplugged. The bus ran again after %.1f s.' % (x[2] - x[0]) if x[2] else 'it stopped answering, and the bus did not run again.'))
            if x[1] == 0x24: s.bad.append('  After a restart HT is off and its kV is 30, whatever the PC shows. Set the kV again before HT ON.')
            if x[3]: s.bad.append('  After a restart of FIS the PC can show HT off although it is on. Press HT ON, then HT OFF.')
        ref = n['refused']; m = max(1, len(s.msg)); s.add(ref < .25 * m, '%d refusals (F9) for %d messages.' % (ref, m), '%d refusals (F9) for only %d messages. A board refuses again and again: it hangs, or its receive buffer stays full.' % (ref, m))
        dam = [i for i in s.i if 'DAMAGED' in i.text or 'broken off' in i.text]; s.add(not dam, 'No damaged message.', '%d damaged messages, first %s. Look at plugs, terminator and cable.' % (len(dam), s.at(dam[0].t) if dam else ''))
        rep, run, prev = 0, 0, None
        for i, w in s.msg: run = run + 1 if i.text.replace(' (again)', '') == prev else 0; rep = max(rep, run); prev = i.text.replace(' (again)', '')
        s.add(rep < 10, 'No message is repeated for ever.', 'One message is sent %d times in a row.' % (rep + 1)); return True

    def talk(s):
        unknown = collections.Counter(w for i, w in s.msg if 'not in the list' in i.text)
        s.add(not unknown, 'All %d messages are known.' % len(s.msg), 'Unknown messages: %s.' % ', '.join('%s (%d times)' % x for x in unknown.most_common(12)))
        fail = collections.OrderedDict()
        ok = 0
        for k, (i, w) in enumerate(s.msg) if s.timed else ():
            for q, a, wait, who in ANSWERS:
                if not re.fullmatch(q, w) or (who == 'LV' or who == 'EVAC') and bd.board(i.data[1] if False else 0) == who: continue
                if i.t + wait > s.end: continue
                pat = a(w)
                if any(re.match('(?:%s)' % pat, x) for j, x in s.msg[k + 1:k + 400] if i.t <= j.t <= i.t + wait): ok += 1
                else: fail.setdefault((w[:2] + '..' if w[:2] in ('00', '01') else w, who), []).append(i.t)
        s.good.append('%d requests were answered in time.' % ok) if ok else None
        for (w, who), t in fail.items(): s.bad.append('%s was not answered by %s, %d times, first %s.' % (w, who, len(t), s.at(t[0])))

    def tell(s):
        last, low = {}, None
        for i, w in s.msg:
            d = i.data[2:-1]                            # without the checksum
            x = None; k = w
            if w in VAC and w != '63FF': x, k = 'vacuum: ' + VAC[w], 'vac'
            elif w in SHOW: x, k = SHOW[w], {'4004': 'ht', '4002': 'ht', '6101': 'fil', '6100': 'fil', '61FF': 'fil', '4404': 'lv', '4402': 'lv'}.get(w, None)
            elif w[:2] == '80' and len(d) == 2: n = d[1]; x, k = 'HT set to %g kV' % ((30 - n) if n < 27 else (57 - n) / 10), 'kv'
            elif w[:2] == '64' and w != '64FF':
                x, k = 'vacuum fault %s' % w[2:] if d[1] else 'no vacuum fault', 'fault'
                if d[1] and last.get(k) != x: s.bad.append('EVAC reports vacuum fault %s %s. See the EVAC fault table.' % (w[2:], s.at(i.t)))
            elif w[:2] == '65' and w != '65FF' and i.data[2] == 0x65: x, k = 'switches S2 on EVAC: ' + (' '.join(str(b + 1) for b in range(8) if d[1] >> b & 1) or 'none') + ' on', 's2'
            elif w[:2] == 'EF' and len(d) >= 8: x, k = '%s firmware V%d.%X%X, 20%02X-%02X-%02X' % (bd.board(d[1]), d[2], d[3], d[4], d[5], d[6], d[7]), 'v%d' % d[1]; x = x.replace(', 209', ', 199')
            elif w[:2] == '62' and len(d) == 2: s.load = max(getattr(s, 'load', 0), d[1]); s.over = getattr(s, 'over', None) or (i.t if d[1] >= 0xC2 else None)
            if x and (k is None or last.get(k) != x):
                last[k] = x; s.story.append('%9s  %s' % ('%.1f s' % i.t if s.timed and i.t is not None else '', x))
                if w == '61FF': s.bad.append('HT reports an open filament %s.' % s.at(i.t))
                if w == '6904': s.bad.append('HT reports a low collector voltage %s.' % s.at(i.t))
                if w == '77E1': s.bad.append('FIS says that the PC has gone silent %s. Normal only when the PC software is closed.' % s.at(i.t))
        # HT on although the vacuum is not ready
        ht = vac = False; since = None
        for i, w in s.msg:
            if w in ('4004', '4002'): ht = w == '4004'
            if w in VAC: vac = w == '6304'; since = i.t if not vac else None
            if ht and since is not None and s.timed and i.t > since + 1 and w not in VAC: s.bad.append('DANGER: HT is on while the vacuum is not ready, %s. Switch HT off.' % s.at(i.t)); break
        if getattr(s, 'load', 0): s.story.append('%9s  highest load current: %.0f uA' % ('', s.load * .78125))
        if getattr(s, 'load', 0) >= 0xC2: s.bad.append('DANGER: the load current went above 150 uA %s. The PC software must switch HT off about 0.6 s later.' % s.at(s.over))
        ht = False; fil = None
        for i, w in s.msg:                             # filament current gone while HT stays on
            if w in ('4004', '4002'): ht, fil = w == '4004', None
            if w == '6100' and ht: fil = i.t or 0
            if w == '6101': fil = None
        if ht and fil is not None: s.bad.append('HT is on without filament current %s. The filament is at 0, or it is broken.' % s.at(fil))

    def report(s):
        if s.ring(): s.talk(); s.tell()
        out = ['What the machine did'] + (s.story or ['  (no reports)']) + ['', 'Normal'] + ['  ' + x for x in s.good] + ['', 'NOT NORMAL' if s.bad else 'Nothing unusual found'] + ['  ' + x for x in s.bad]
        return '\n'.join(out)


def check(src):
    d, it, timed = bd.Decoder(), [], True
    for t, b in src:
        timed = timed and t is not None; it += d.feed(t, b)
    return Check(it + d.flush(), timed)


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); a.add_argument('file', nargs='?'); a.add_argument('--bin'); o = a.parse_args()
    if not (o.file or o.bin): a.error('no recording given')
    c = check(((None, b) for b in open(o.bin, 'rb').read()) if o.bin else bd.read_text(open(o.file))); print(c.report()); return 1 if c.bad else 0


if __name__ == '__main__': sys.exit(main())
