#!/bin/bash
# Usage: bash build.sh [portable]
set -eu
flags=(-O3 -march=native -fopenmp -std=c++17 -I.)
for d in 28 31; do
    if [[ ${1:-} = portable ]]; then
        sed 's/"wide.h"/"portable.h"/' "sections$d.cpp" | g++ "${flags[@]}" -x c++ - -o "sections$d"
    else
        g++ "${flags[@]}" "sections$d.cpp" -o "sections$d"
    fi
done
g++ -std=c++17 -O3 reference28.cpp -o reference28
