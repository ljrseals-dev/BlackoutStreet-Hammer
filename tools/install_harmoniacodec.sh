#!/usr/bin/env bash
set -euo pipefail

# Installs the owner's HarmoniaCodec-Music source at a reviewed, immutable
# commit. No weights are downloaded and no game build step invokes this script.
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DEST="${ROOT}/External/HarmoniaCodec-Music"
REPO_URL="https://github.com/ljrseals-dev/HarmoniaCodec-Music.git"
PIN="2e1aad18f76310c8d2c6dcef4bd7c0d08c8fb221"

if ! command -v git >/dev/null 2>&1; then
  echo "ERROR: git is required." >&2
  exit 1
fi

if [[ -e "${DEST}" ]]; then
  echo "ERROR: destination already exists: ${DEST}" >&2
  echo "Inspect it manually; this installer will not overwrite or update it." >&2
  exit 2
fi

mkdir -p "$(dirname "${DEST}")"
git clone --filter=blob:none --no-checkout "${REPO_URL}" "${DEST}"
git -C "${DEST}" fetch --depth 1 origin "${PIN}"
git -C "${DEST}" checkout --detach "${PIN}"

ACTUAL="$(git -C "${DEST}" rev-parse HEAD)"
if [[ "${ACTUAL}" != "${PIN}" ]]; then
  echo "ERROR: HarmoniaCodec commit mismatch: ${ACTUAL}" >&2
  exit 3
fi

for required in README.md harmonia.py pyproject.toml MODEL_STATUS.json; do
  if [[ ! -f "${DEST}/${required}" ]]; then
    echo "ERROR: pinned source is missing ${required}" >&2
    exit 4
  fi
done

echo "HarmoniaCodec-Music source installed."
echo "Repository: ${REPO_URL}"
echo "Commit:     ${ACTUAL}"
echo "Location:   ${DEST}"
echo "No Python packages, model weights, or Unreal plugins were installed."
echo "Follow docs/HARMONIACODEC_INTEGRATION.md for isolated verification."
