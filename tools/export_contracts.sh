#!/usr/bin/env bash
# Rebuild Hammer and regenerate contracts/blackout_contracts.json.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD="${BUILD_DIR:-$ROOT/Hammer/build}"
cmake -S "$ROOT/Hammer" -B "$BUILD" >/dev/null
cmake --build "$BUILD" --target hammer_export_contracts >/dev/null
"$BUILD/hammer_export_contracts" > "$ROOT/contracts/blackout_contracts.json"
echo "wrote contracts/blackout_contracts.json"
