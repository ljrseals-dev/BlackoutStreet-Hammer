#!/usr/bin/env bash
# Build release archives into dist/: .zip, .tar.gz and SHA256SUMS.
# Verifies everything first, then packs a clean tree (no build output, no caches).
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
VERSION="$(tr -d '[:space:]' < VERSION)"
NAME="BlackoutStreet-Complete-${VERSION}"
"$ROOT/tools/verify.sh"

STAGE="$(mktemp -d)"
trap 'rm -rf "$STAGE"' EXIT
mkdir -p "$STAGE/$NAME"
tar --exclude='./dist' --exclude='./Hammer/build' --exclude='__pycache__' --exclude='*.pyc' \
    -cf - . | tar -xf - -C "$STAGE/$NAME"

OUT="$ROOT/dist"
rm -rf "$OUT" && mkdir -p "$OUT"
( cd "$STAGE" && find "$NAME" -exec touch -d '2026-12-10 00:00:00' {} + )
( cd "$STAGE" && tar --sort=name --owner=0 --group=0 --numeric-owner -czf "$OUT/$NAME.tar.gz" "$NAME" )
( cd "$STAGE" && zip -qr -X "$OUT/$NAME.zip" "$NAME" )
( cd "$OUT" && sha256sum "$NAME.zip" "$NAME.tar.gz" > SHA256SUMS )
ls -l "$OUT"
