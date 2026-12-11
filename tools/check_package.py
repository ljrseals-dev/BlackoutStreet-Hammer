#!/usr/bin/env python3
"""Structural lint for the BlackoutStreet package (no Unreal Engine needed)."""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
errs: list[str] = []


def need(path: str) -> None:
    if not (ROOT / path).exists():
        errs.append(f"required file missing: {path}")


for f in [
    "README.md", "LICENSE", "VERSION", "CHANGELOG.md", "THIRD_PARTY.md", "CONTRIBUTING.md",
    ".gitignore", ".gitattributes", ".github/workflows/ci.yml",
    "docs/ARCHITECTURE.md", "docs/BUILD.md", "docs/DECISIONS.md", "docs/PARITY.md",
    "docs/PHASES.md", "docs/art/BlackoutStreet-Hammer-KeyArt.jpg",
    "contracts/blackout_contracts.json",
    "Hammer/CMakeLists.txt", "Hammer/README.md", "Hammer/DECISIONS.md",
    "UE5/BlackoutStreet/BlackoutStreet.uproject",
    "UE5/BlackoutStreet/Config/DefaultEngine.ini",
    "UE5/BlackoutStreet/Config/DefaultGame.ini",
    "UE5/BlackoutStreet/Config/DefaultGameplayTags.ini",
]:
    need(f)

version = (ROOT / "VERSION").read_text().strip() if (ROOT / "VERSION").exists() else ""
if not re.fullmatch(r"\d+\.\d+\.\d+", version):
    errs.append(f"VERSION is not semver: {version!r}")

cl = (ROOT / "CHANGELOG.md").read_text() if (ROOT / "CHANGELOG.md").exists() else ""
m = re.search(r"^## \[(\d+\.\d+\.\d+)\]", cl, re.M)
if not m or m.group(1) != version:
    errs.append(f"CHANGELOG top entry {m.group(1) if m else None} != VERSION {version}")

game_ini = ROOT / "UE5/BlackoutStreet/Config/DefaultGame.ini"
if game_ini.exists():
    pv = re.search(r"^ProjectVersion=(\S+)", game_ini.read_text(), re.M)
    if not pv or pv.group(1) != version:
        errs.append(f"DefaultGame.ini ProjectVersion {pv.group(1) if pv else None} != VERSION {version}")

cm = ROOT / "Hammer/CMakeLists.txt"
if cm.exists():
    pv = re.search(r"project\(HammerSpecs VERSION (\S+)", cm.read_text())
    if not pv or pv.group(1) != version:
        errs.append(f"Hammer CMake version {pv.group(1) if pv else None} != VERSION {version}")

up = ROOT / "UE5/BlackoutStreet/BlackoutStreet.uproject"
if up.exists():
    try:
        proj = json.loads(up.read_text())
        mods = {x["Name"] for x in proj.get("Modules", [])}
        if "BlackoutStreet" not in mods:
            errs.append(".uproject does not declare module BlackoutStreet")
    except json.JSONDecodeError as e:
        errs.append(f".uproject is not valid JSON: {e}")

# Every .cpp/.h under the UE module has the copyright banner; every header has #pragma once.
src = ROOT / "UE5/BlackoutStreet/Source"
for p in src.rglob("*"):
    if p.suffix in (".h", ".cpp", ".cs"):
        text = p.read_text(encoding="utf-8")
        if "Copyright (c) 2026 Blackout Street Project" not in text.splitlines()[0:3].__str__():
            errs.append(f"missing copyright banner: {p.relative_to(ROOT)}")
        if p.suffix == ".h" and "#pragma once" not in text:
            errs.append(f"missing #pragma once: {p.relative_to(ROOT)}")
        if p.suffix == ".h" and '.generated.h"' in text:
            last_inc = [l for l in text.splitlines() if l.startswith("#include")][-1]
            if ".generated.h" not in last_inc:
                errs.append(f"generated.h must be the last include: {p.relative_to(ROOT)}")

# Relative markdown links resolve.
for md in ROOT.rglob("*.md"):
    if any(part in {"build", "dist", "node_modules"} for part in md.parts):
        continue
    for target in re.findall(r"\]\((?!https?://|#|mailto:)([^)\s#]+)", md.read_text(encoding="utf-8")):
        if not (md.parent / target).exists():
            errs.append(f"broken link in {md.relative_to(ROOT)}: {target}")

for e in errs:
    print("PACKAGE FAIL ", e)
print(f"package lint: {len(errs)} problem(s)")
sys.exit(1 if errs else 0)
