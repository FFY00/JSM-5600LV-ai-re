#!/usr/bin/env python3
"""Check ../messages.tsv and write its tables into ../3-messages.md, below the introduction.

messages.tsv: tab separated, first line = column names, every line with all columns, no double quotes
(GitHub shows it as a table only then). Code = first two bytes of the message, x = any digit."""
import csv, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
TSV, MD = os.path.join(HERE, '..', 'messages.tsv'), os.path.join(HERE, '..', '3-messages.md')
text = open(TSV, encoding='utf-8').read()
if '"' in text: sys.exit('messages.tsv: double quote in line %d' % (text[:text.index('"')].count('\n') + 1))
rows = list(csv.reader(text.splitlines(), delimiter='\t', strict=True))
for n, r in enumerate(rows, 1):
    if len(r) != len(rows[0]): sys.exit('messages.tsv: line %d has %d columns, not %d' % (n, len(r), len(rows[0])))
    if n > 1 and not re.fullmatch('[0-9A-Fx]{4}', r[0]): sys.exit('messages.tsv: line %d: bad code %s' % (n, r[0]))
out, group = [], None
for r in rows[1:]:
    if r[7] != group:
        group = r[7]
        out.append('\n## %s\n\n| Code | Meaning | From | Acted on by | Value | Answer | Remarks |\n|---|---|---|---|---|---|---|' % group)
    c = ['**%s**' % r[0] if 'dangerous' in r[6] else r[0]] + r[1:7]
    out.append('|' + ''.join(' %s |' % x if x else ' |' for x in c))
md = open(MD, encoding='utf-8').read()
open(MD, 'w', encoding='utf-8').write(md[:md.index('\n## ')].rstrip('\n') + '\n' + '\n'.join(out) + '\n')
print(len(rows) - 1, 'messages')
