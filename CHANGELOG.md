# Changelog

## [Unreleased] — 2026-12-10 — Optional HarmoniaCodec source integration

### Added
- Optional installer for the owner's HarmoniaCodec-Music repository, pinned to commit `2e1aad18f76310c8d2c6dcef4bd7c0d08c8fb221`.
- Separate reference-path verification script and offline Unreal WAV asset-handoff documentation.
- External codec checkout is ignored by Git; no source is copied into or re-licensed by this repository.

### Boundaries
- HarmoniaCodec remains an optional Python research tool; it is not linked into Hammer or Unreal runtime.
- No model weights, Python packages, runtime plugin, streaming decoder, or network build dependency is installed automatically.
- Upstream training, trained-weight, perceptual-quality, and causal-streaming limitations remain in force.

## [0.2.0] — 2026-12-10 — Unified package

### Added
- Single repository containing `Hammer/` and `UE5/BlackoutStreet/`, plus `contracts/`, `tools/`, `docs/`, CI.
- `hammer_export_contracts` and `contracts/blackout_contracts.json`; CTest `contracts_in_sync`.
- `tools/check_parity.py` (40 checks), `tools/check_package.py`, `tools/verify.sh`, `tools/package.sh`, `tools/export_contracts.sh`.
- Hammer: `director_timing.h`, `ue_phase_map.h`, `WeaponSpecification::StartingReserve()`, 28 more test checks (87 total), `-Wall -Wextra -Wpedantic`, optional `-Werror`.
- UE5: `BlackoutTribute.h`, dispatcher lines and `bContactsEngaged` on `ABlackoutDirector`, `DefaultGameplayTags.ini`, `StartingReserveAmmo` and `Description` on the weapon data asset, automation tests `BlackoutStreet.Contracts.*`.
- GitHub Actions: Hammer (g++, clang++), parity, lint; optional self-hosted UE5 job.
- Key art, architecture/build/parity/phase/decision docs.

### Changed
- Hammer movement defaults aligned to UE5 ADR UE-003 values (walk 420, friction 8, air control 0.35, jump 350).
- UE5 weapon recoil default 0.4/0.15 → 0.5/0.2 (Hammer Seals-9 values); weapon display name defaults to the Seals-9 tribute name.
- Decision records renumbered with prefixes (H-, UE-, P-). Duplicate LICENSE/THIRD_PARTY/CHANGELOG consolidated.

### Fixed
- Removed invalid `AbilitySystemGlobalsClassName` pointing at the ASC class.
- Client `OnPhaseChanged` now reports the real previous phase.
- Declared the gameplay tags the C++ already requested.
- Removed empty out-of-module `Tests/BlackoutStreetTests.Build.cs`; stale Catch2 references removed from Hammer docs.

### Known gaps
- UE5 code is not compiled or run in this package.
- Phase 1 abilities, damage effect, hit feedback, and everything in Phases 3–9 on the UE5 side (see `docs/PHASES.md`).

## [0.1.0] — 2026-12-10 — Skeletons
- Hammer vertical-slice specs and tests; UE5 Phase 0/1 skeleton (see the original archives).
