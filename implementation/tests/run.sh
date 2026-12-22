#!/usr/bin/env bash
set -euo pipefail
FLAGS="-std=c++20 -O2 -Wall -Wextra -Werror"
g++ $FLAGS -g -fsanitize=address,undefined test_bitonic.cpp -o test_bitonic
./test_bitonic
