#!/usr/bin/env python3
"""Compare ../messages.tsv with what the real firmware did with every message code.

  check_messages.py ../listings/probe      folder with the outputs of probe.py, named BOARD-LENGTH.txt

Lists codes the firmware answers or singles out and the table does not give to that board, the opposite, and
answers that the table does not list as sent by that board."""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(HERE, '..', 'messages.tsv'), encoding='utf-8') if l[0] != '#' and l.strip()]
BOARD = {'HT': 'HT', 'EO': 'EOS', 'EV': 'EVAC', 'LV': 'LV', 'AC': 'OPTION'}
def fits(code, word): return re.fullmatch(code.replace('x', '.'), word)
def have(board, word, col): return any(fits(r[0], word) and (board in r[col].replace(',', ' ').split() or r[col] in ('all',)) for r in rows)
per = {}
for f in sorted(glob.glob(os.path.join(sys.argv[1], '*-?.txt'))):
    per.setdefault(os.path.basename(f).rsplit('-', 1)[0], []).append(f)
for name, files in per.items():
    board = BOARD[name[:2]]; seen, wrong, sent = set(), [], set()
    for f in files:
        for l in open(f):
            m = re.match(r'([0-9A-F]{4})(?:-([0-9A-F]{2}))? +\d+ *(.*)', l)
            if not m: continue
            a = int(m[1], 16); b = a & 0xFF00 | int(m[2] or m[1][2:], 16)
            for w in range(a, b + 1): seen.add('%04X' % w)
            if (m[3] or b - a < 16) and not any(have(board, '%04X' % w, 3) for w in range(a, b + 1)): wrong.append(l[:9].strip() + (' -> ' + m[3] if m[3] else ''))
            for x in m[3].split():
                if len(x) in (4, 8, 12, 16, 20) and not have(board, x[:4], 2): sent.add(x[:4])
    silent = [r[0] for r in rows if board in r[3].replace(',', ' ').split() and not any(fits(r[0], w) for w in seen)]
    print('%s\n  reacts, not in the table: %s\n  in the table, no reaction: %s\n  answers not in the table: %s' % (
        name, '; '.join(sorted(set(wrong))) or '-', ' '.join(silent) or '-', ' '.join(sorted(sent)) or '-'))
