#!/usr/bin/env bash
set -euo pipefail
FLAGS="-std=c++20 -O2 -Wall -Wextra -Werror"
g++ $FLAGS bench_bitonic.cpp -o bench_bitonic
./bench_bitonic > results.csv