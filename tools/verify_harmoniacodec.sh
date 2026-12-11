#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CODEC="${ROOT}/External/HarmoniaCodec-Music"
EXPECTED="2e1aad18f76310c8d2c6dcef4bd7c0d08c8fb221"

if [[ ! -d "${CODEC}/.git" ]]; then
  echo "ERROR: HarmoniaCodec source is not installed." >&2
  echo "Run: bash tools/install_harmoniacodec.sh" >&2
  exit 2
fi

ACTUAL="$(git -C "${CODEC}" rev-parse HEAD)"
if [[ "${ACTUAL}" != "${EXPECTED}" ]]; then
  echo "ERROR: expected HarmoniaCodec ${EXPECTED}, found ${ACTUAL}" >&2
  exit 3
fi

PYTHON="${PYTHON:-python3}"
if ! command -v "${PYTHON}" >/dev/null 2>&1; then
  echo "ERROR: Python 3.9+ is required (set PYTHON to select it)." >&2
  exit 4
fi

"${PYTHON}" -c 'import sys, numpy, scipy; assert sys.version_info >= (3, 9), "Python 3.9+ required"' || {
  echo "ERROR: NumPy and SciPy are required in the selected Python environment." >&2
  echo "Install the dependencies declared by External/HarmoniaCodec-Music/pyproject.toml." >&2
  exit 5
}

(
  cd "${CODEC}"
  "${PYTHON}" harmonia.py selftest --expanded
  "${PYTHON}" tools/model_status.py
)

echo "Reference-path verification completed."
echo "This does not validate trained-model quality or causal streaming."
