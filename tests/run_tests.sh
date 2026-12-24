#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD="$(mktemp -d)"
trap 'rm -rf "$BUILD"' EXIT
CXX="${CXX:-c++}"
for mode in normal advanced; do
  "$CXX" -std=c++17 -Wall -Wextra -pedantic -I"$ROOT/tests" "$ROOT/tests/test_${mode}.cpp" -o "$BUILD/test_${mode}"
  "$BUILD/test_${mode}"
done
echo "All offline checks passed (no hardware was tested)."
