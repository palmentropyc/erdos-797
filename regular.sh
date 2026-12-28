#!/bin/sh
# Optional, needs g++ and geng from nauty (https://pallini.di.uniroma1.it): all 6-regular graphs on 13 vertices and all 5-regular graphs on 14 vertices,
# about 10 core-minutes. With the argument "long" also all 6-regular graphs on 14 vertices (about 2 core-hours).
# Set GENG if geng has another name.
set -e
cd "$(dirname "$0")"
GENG=${GENG:-geng}
D=$(mktemp -d); trap 'rm -rf "$D"' EXIT
g++ -O3 -std=c++11 -o "$D/regular" regular.cpp
run() { # degree vertices graphs
  out=$($GENG -q -d$1 -D$1 $2 | "$D/regular" $(($1 + 1))); echo "$1-regular, $2 vertices: $out"
  [ "$out" = "graphs $3, without an acyclic $(($1 + 1))-colouring 0" ] || { echo FAILED; exit 1; }
}
run 6 13 367860
run 5 14 3459386
if [ "$1" = long ]; then run 6 14 21609301; fi
echo "regular: OK"
