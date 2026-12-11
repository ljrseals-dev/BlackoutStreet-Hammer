# Hammer 🔨

**Headless C++20 specification engine for the BlackoutStreet vertical slice.**
Part of the BlackoutStreet-Complete package; project overview in [`../README.md`](../README.md).

BlackoutStreet is the game. Hammer is the pure, testable contract layer that defines its rules.

## What it is
- Deterministic C++20 specs for attributes, weapons, movement, AI perception/cover, director state, audio cues and tooling contracts.
- A self-contained test runner (87 checks, no test framework) including the Earnest Seals tribute.
- `hammer_export_contracts`, which writes the shared values to `../contracts/blackout_contracts.json`.
- Zero dependency on Unreal Engine or anything downloaded.

## What it is not
A playable game, a renderer, a physics or networking stack, or anything that pulls map tiles, model weights or telemetry.

## Build and test
```bash
cmake -S . -B build -DHAMMER_WARNINGS_AS_ERRORS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```
Inside the monorepo this also runs `contracts_in_sync`. Standalone, that test is skipped.

## Layout
```
include/
  core/       CharacterAttributes
  weapons/    Seals-9 WeaponSpecification + WeaponCore
  movement/   MovementParameters + metrics
  ai/         Perception, CoverEvaluator, EnemyArchetype
  director/   HammerDirector, DirectorTiming, UE phase map
  world/      SubstationData (E. Seals Memorial)
  audio/      AudioManager
  tooling/    BruteGeniusSweep, PxlDirectorPlan
src/          weapon_core.cpp
tests/        test_hammer_slice.cpp
tools/        export_contracts.cpp
cmake/        CheckContracts.cmake
```

## Earnest Seals tribute
Preserved in the default weapon name/description (`Seals-9 Service Rifle`), the director radio lines (Approach → Resolved) and the substation location name. See `DECISIONS.md` H-004.

## License
MIT (see `../LICENSE`).
