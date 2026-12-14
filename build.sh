#!/bin/bash
set -euo pipefail

if [[ "$(uname -s)" != Darwin ]]; then
    echo "This preview requires macOS and Apple's Command Line Tools." >&2
    exit 1
fi

project_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
app_dir="$project_dir/build/Eastern-Washington.app"
mkdir -p "$app_dir/Contents/MacOS"
cp "$project_dir/Info.plist" "$app_dir/Contents/Info.plist"
xcrun clang++ -std=c++17 -fobjc-arc -O2 -framework AppKit \
    "$project_dir/src/mac_ui.mm" "$project_dir/src/map.cpp" \
    -o "$app_dir/Contents/MacOS/Eastern-Washington"
printf 'Built: %s\nTo launch: open "%s"\n' "$app_dir" "$app_dir"
