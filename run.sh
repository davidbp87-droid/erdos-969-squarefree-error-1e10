#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o solve solve.c -lm
tmp=$(mktemp -d)
nice -n 10 ./solve 10000000 "$tmp/results.json"
python3 - "$tmp/results.json" <<'PY'
import json,sys
d=json.load(open(sys.argv[1]))
assert d['Q_N']==6079291 and d['max_E']['n']==4026914 and d['min_E']['n']==8771781
assert d['max_norm']['n']==43 and d['min_norm']['n']==80157
print("small-run extrema OK")
PY
python3 alt_verify.py results.json
python3 verify.py
echo "RUN.SH PASS"
