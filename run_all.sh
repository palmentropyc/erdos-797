#!/bin/sh
# Reproduces the checks. Needs Python 3.8 or later (standard library only); a few seconds. Exits non-zero on the first failure.
# If g++ is installed, regular.cpp is compiled in a temporary directory and used as a second program.
set -e
cd "$(dirname "$0")"
mkdir -p logs
PY=${PYTHON:-python3}
for f in verify small; do
  $PY -B $f.py > logs/$f.log 2>&1 || { cat logs/$f.log; exit 1; }
  cat logs/$f.log
  grep -q "^$f: OK" logs/$f.log
done
if command -v g++ > /dev/null 2>&1; then
  D=$(mktemp -d); trap 'rm -rf "$D"' EXIT
  g++ -O2 -std=c++11 -o "$D/regular" regular.cpp
  want() { # colours file expected-number-without
    out=$("$D/regular" "$1" < "$2"); echo "$2: $out"
    echo "$out" | grep -q "without an acyclic $1-colouring $3\$" || { echo "cross-check FAILED"; exit 1; }
  }
  { want 8 data/r7_12.g6 1; want 9 data/r7_12.g6 0; for n in 8 10 12; do want 6 data/r5_$n.g6 0; done
    for n in 7 8 9 10 11 12; do want 7 data/r6_$n.g6 0; done; echo "cross-check: OK"; } > logs/cross.log 2>&1 || { cat logs/cross.log; exit 1; }
  cat logs/cross.log
  grep -q "^cross-check: OK" logs/cross.log
else
  echo "g++ not found: the second program was not run"
fi
echo ALL OK
