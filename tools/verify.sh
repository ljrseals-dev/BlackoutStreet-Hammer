#!/usr/bin/env bash
# One command to run every check that does not need Unreal Engine.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD="${BUILD_DIR:-$ROOT/Hammer/build}"
cmake -S "$ROOT/Hammer" -B "$BUILD" -DHAMMER_WARNINGS_AS_ERRORS=ON >/dev/null
cmake --build "$BUILD"
ctest --test-dir "$BUILD" --output-on-failure
python3 "$ROOT/tools/check_parity.py"
python3 "$ROOT/tools/check_package.py"
echo "ALL CHECKS PASSED"
