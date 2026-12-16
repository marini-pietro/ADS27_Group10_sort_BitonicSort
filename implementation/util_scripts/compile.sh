#!/usr/bin/env bash

# Build bitonic_sort.cpp with C++20 and AddressSanitizer.

set -u

if ! command -v g++ >/dev/null 2>&1; then
    echo "Error: g++ was not found in PATH." >&2
    exit 1
fi

version=$(g++ -dumpfullversion -dumpversion 2>/dev/null) || {
    echo "Error: Could not determine the g++ version." >&2
    exit 1
}

gcc_major=${version%%.*}

if [[ ! $gcc_major =~ ^[0-9]+$ ]]; then
    echo "Error: Could not determine the g++ version (reported: $version)." >&2
    exit 1
fi

if (( gcc_major < 12 )); then
    echo "Error: GCC 12 or newer is required. Found GCC $version." >&2
    exit 1
fi

script_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd) || exit 1
source_file="$script_dir/../bitonic_sort.cpp"
output_file="$script_dir/../bitonic_sort"

if [[ ! -f $source_file ]]; then
    echo "Error: Source file not found: $source_file" >&2
    exit 1
fi

if ! g++ -std=c++20 -O2 -Wall -Wextra -Werror \
    -fsanitize=address "$source_file" -o "$output_file"; then
    exit 1
fi

echo "Build successful: $output_file"
