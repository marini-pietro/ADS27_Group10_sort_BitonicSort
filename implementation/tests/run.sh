#!/usr/bin/env bash
set -euo pipefail
FLAGS="-std=c++20 -O2 -Wall -Wextra -Werror"
g++ $FLAGS -g -fsanitize=address,undefined test_bitonic.cpp -o test_bitonic
./test_bitonic
g++ $FLAGS bench_bitonic.cpp -o bench_bitonic
./bench_bitonic > results.csv
python3 plot.py
