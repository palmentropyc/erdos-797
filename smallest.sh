#!/bin/sh
# Optional, needs g++ and geng from nauty: every graph G on n <= 11 vertices satisfies a(G) <= (maximum degree) + 1. The input of geng are the
# complements H, sorted by minimum degree d = 1, ..., n-1 (d = 0 is trivial: n colours). Only reduced graphs H are needed (see smallest.cpp): the
# vertices of degree > d are independent. If there are i of them, H has at most (d(n-i) + min(d,i)(n-i))/2 edges and i <= n-d-1; this gives the edge range.
# Control at the end: the program must find the complement of the square of the 12-cycle.
# Set GENG if geng has another name, JOBS for the number of processes.
cd "$(dirname "$0")"
GENG=${GENG:-geng}; JOBS=${JOBS:-4}; export GENG
D=$(mktemp -d); trap 'rm -rf "$D"' EXIT; export D
g++ -O3 -o "$D/smallest" smallest.cpp || exit 1
for n in 2 3 4 5 6 7 8 9 10 11; do
  d=1
  while [ $d -lt $n ]; do
    max=$((d * n / 2)); i=1
    while [ $i -le $((n - d - 1)) ]; do
      m=$i; [ $d -lt $i ] && m=$d
      e=$(((d + m) * (n - i) / 2)); [ $e -gt $max ] && max=$e; i=$((i + 1))
    done
    parts=1; [ $n -eq 11 ] && [ $d -le 6 ] && parts=8
    p=0; while [ $p -lt $parts ]; do echo "$n $d $(((d * n + 1) / 2)):$max $p/$parts"; p=$((p + 1)); done
    d=$((d + 1))
  done
done | xargs -P "$JOBS" -L 1 sh -c 'out=$($GENG -q -d$1 $0 $2 $3 | "$D/smallest" $1); echo "n $0, edges $2, part $3: $out"' | sort -k2n -k9n -k6 > "$D/out"
cat "$D/out"
c=$($GENG -q -d4 -D4 12 | "$D/smallest" 4); echo "control, 4-regular graphs H on 12 vertices: $c"
case "$c" in *"without an acyclic (D+1)-colouring 1") ;; *) echo "control FAILED"; exit 1;; esac
awk '{ for (j = 1; j < NF; j++) { if ($j == "tested") t += $(j + 1); } if ($0 !~ /without an acyclic \(D\+1\)-colouring 0$/) bad++; lines++ } END { print "lines " lines ", graphs tested " t ", lines with a failure " bad + 0; if (bad || !lines) exit 1 }' "$D/out" && echo "smallest: OK"
