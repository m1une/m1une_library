#!/usr/bin/env bash
# With no arguments, check every header in a separate translation unit.
set -euo pipefail
export CXX="${CXX:-g++}"
if (( $# )); then
    printf '%s\0' "$@"
else
    git ls-files -co --exclude-standard -z -- '*.hpp'
fi | xargs -0 -P "${JOBS:-2}" -n 1 bash -c '
    printf "#include \"%s\"\n" "$1" |
        "$CXX" -std=gnu++20 -I. -x c++ -fsyntax-only -
' check-header
