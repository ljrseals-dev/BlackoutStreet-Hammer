# Third-party components

All third-party code and assets keep their original licenses. Nothing is vendored in this package, and no build step downloads anything.

## References and plugins

| Component | Source | Role | License | Status |
|-----------|--------|------|---------|--------|
| Unreal Engine 5.5 | Epic Games | Runtime | Epic EULA | Required to build `UE5/` |
| GameplayAbilities, EnhancedInput | Epic (engine plugins) | GAS, input | Epic EULA | Enabled in `.uproject` |
| GASShooter | github.com/tranek/GASShooter | Weapon/ability patterns | See upstream | Pattern inspiration only, not vendored |
| PBCharacterMovement | github.com/ProjectBorealis/PBCharacterMovement | Movement parameter philosophy | See upstream | Parameters only, component not imported |
| Cesium for Unreal | github.com/CesiumGS/cesium-unreal | Optional real-world streaming | Apache-2.0 | Deferred; user supplies ion token; attribution required |
| Tracy | github.com/wolfpld/tracy | Profiling (Phase 8) | BSD-3-Clause | Planned |
| NVIDIA Streamline | NVIDIA developer program | DLSS / Reflex | NVIDIA proprietary | Planned; toggle + fallback required |
| meshoptimizer | github.com/zeux/meshoptimizer | Import-time asset pipeline | MIT | Planned |
| ArcGIS | Esri | Alternative to Cesium | Esri terms | Deferred (use one, not both) |
| HarmoniaCodec-Music | github.com/ljrseals-dev/HarmoniaCodec-Music | Optional offline audio-asset research handoff | MIT (upstream declaration) | Source checkout pinned by `docs/HARMONIACODEC_INTEGRATION.md`; not linked into UE5/Hammer; no trained weights included |

Hammer itself has **no** third-party dependencies (Catch2 was listed in an earlier draft but never used; see P-006).

## Author tooling repositories (specification/tooling layer only)

| Repo | Role | Hard boundary |
|------|------|---------------|
| ljrseals-dev/game-engine-docs | Headless C++20 specifications | Spec layer; does not render |
| ljrseals-dev/engine-mcp | Modern Cinema scenes via stdio | Does not control Unreal |
| ljrseals-dev/video-prompt (PXL Director) | Shot planning | Specs only; no solver in-engine |
| ChiR24/Unreal_mcp | UE5 editor control by agent | Loopback only; capability token on |
| ljrseals-dev/redesigned-fiesta (Brute Genius) | Parameter search | Offline sweeps only |

## Recording policy
When adding a submodule or plugin: record the exact commit, the license text or SPDX id, update this file and `CHANGELOG.md`, never re-license third-party code.

## Content and art
No Marketplace/Fab content is bundled. `docs/art/BlackoutStreet-Hammer-KeyArt.jpg` is project concept art supplied by the project owner; see the legal-review note in `docs/BUILD.md`.
