#!/bin/sh
# Usage: sh tests/compare.sh (needs g++ and python3)
# Compare both solutions with the reference solver on small random boards.
set -e
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
g++ -O2 -std=c++17 -o "$tmp/part1" part1.cpp
g++ -O2 -std=c++17 -o "$tmp/part2" part2.cpp

check() {  # name, part, then gen.py arguments
    name=$tmp/$1; part=$2; shift 2
    python3 tests/gen.py "$@" > "$name.in"
    "$tmp/part$part" < "$name.in" > "$name.out"
    python3 tests/brute.py "$part" < "$name.in" > "$name.expected"
    cmp "$name.out" "$name.expected"
    echo "part $part, gen.py $*: ok ($(grep -vc '^-1$' "$name.expected") solvable)"
}

for part in 1 2; do
    "$tmp/part$part" < "samples/part$part.in" | cmp - "samples/part$part.out"
    echo "part $part samples: ok"
done

check a 1 1 100 4 5 8 25 lines & pids=$!
check b 1 2 40 5 7 12 40 lines & pids="$pids $!"
check c 1 3 10 6 9 20 60 lines & pids="$pids $!"
check d 1 4 40 5 5 8 30 & pids="$pids $!"
check e 2 5 12 3 5 8 30 & pids="$pids $!"
check f 2 6 5 4 4 8 40 & pids="$pids $!"
for pid in $pids; do wait "$pid"; done
