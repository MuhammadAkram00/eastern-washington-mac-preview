#!/bin/bash
set -euo pipefail
project_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
mkdir -p "$project_dir/build"
clang++ -std=c++17 -g -fsanitize=address,undefined \
    -I "$project_dir/src" "$project_dir/tests/travel_tests.cpp" \
    "$project_dir/src/map.cpp" -o "$project_dir/build/travel-tests"
"$project_dir/build/travel-tests"
