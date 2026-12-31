#!/bin/bash
# Probe D=31 at several radii. No conclusion about the existence of a
# moat follows from a proper subset of the sections.
set -eu
folder=$(mktemp -d)
sed -e 's/<= 28/<= 31/g' -e 's/<=28/<=31/g' -e 's/4\*28/4*31/' -e 's/D=28/D=31/' sections28.cpp > "$folder/probe.cpp"
g++ -O3 -march=native -fopenmp -I. -std=c++17 "$folder/probe.cpp" -o "$folder/probe"
export OMP_NUM_THREADS=1
for a in 8000000000 16000000000 24000000000 40000000000 60000000000 80000000000 120000000000 160000000000; do
    for frac in 1 5 9; do
        k=$((frac * a / (20 * 16384)))
        "$folder/probe" "$a" 8192 16384 8192 "$k" "$((k+4))" || test $? = 1
    done
done
