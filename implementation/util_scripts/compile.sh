#!/usr/bin/env bash

set -u

script_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd) || exit 1
source_file="$script_dir/../bitonic_sort.cpp"
output_file="$script_dir/../bitonic_sort"

if [[ ! -f $source_file ]]; then
    echo "Error: Source file not found: $source_file" >&2
    exit 1
fi

# Check the default g++ and versioned commands such as g++-12 or g++-13 to find the highest version available.
compiler=""
compiler_version=""

while IFS= read -r candidate; do
    command -v "$candidate" >/dev/null 2>&1 || continue

    version=$("$candidate" -dumpfullversion -dumpversion 2>/dev/null) || continue
    major=${version%%.*}
    [[ $major =~ ^[0-9]+$ ]] || continue

    if [[ -z $compiler_version ]] ||
       [[ $(printf '%s\n%s\n' "$compiler_version" "$version" | sort -V | tail -n 1) == "$version" ]]; then
        compiler=$candidate
        compiler_version=$version
    fi
done < <(
    {
        printf '%s\n' g++
        compgen -c | grep -E '^g\+\+-[0-9]+$' || true
    } | sort -u
)

if [[ -z $compiler ]]; then
    echo "Error: No g++ compiler was found in PATH." >&2
    exit 1
fi

# Abort if the compiler version is less than 12
major=${compiler_version%%.*}
if (( major < 12 )); then
    echo "Error: GCC 12 or newer is required. Newest found: GCC $compiler_version." >&2
    exit 1
fi

echo "Using $compiler (GCC $compiler_version)"

if ! "$compiler" -std=c++20 -O2 -Wall -Wextra -Werror \
    -fsanitize=address "$source_file" -o "$output_file"; then
    exit 1
fi

echo "Build successful: $output_file"
