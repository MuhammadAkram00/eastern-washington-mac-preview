#!/bin/bash
set -euo pipefail

project_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cmake -S "$project_dir" -B "$project_dir/build" -DCMAKE_BUILD_TYPE=Release "$@"
cmake --build "$project_dir/build" --config Release --parallel
if [[ "$(uname -s)" == Darwin ]]; then
    printf 'To launch: open "%s/build/eastern-washington.app"\n' "$project_dir"
else
    printf 'To launch: "%s/build/eastern-washington"\n' "$project_dir"
fi
