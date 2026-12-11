# Phase status and exit criteria

Legend: ✅ done and verified here · 🟡 written, not verified in Unreal · ⬜ not started

## Phase 0: Repo and environment: ✅
- [x] Monorepo, docs, licenses, CI, version pinning (UE 5.5)
- [x] Hammer builds and tests headless; contracts generated and checked
- [ ] Plugins/submodules for GASShooter patterns, Cesium, Tracy (user-driven; record commit + license in `THIRD_PARTY.md` when added)

## Phase 1: Core loop
| Item | Hammer | UE5 |
|------|:------:|:---:|
| Character, camera, input binding surface | n/a | 🟡 |
| ASC + replicated AttributeSet | ✅ (attributes, damage) | 🟡 |
| Weapon actor + data asset (Seals-9 defaults) | ✅ (fire/reload rules) | 🟡 |
| Gameplay tags | n/a | 🟡 |
| `GA_FireHitscan`, `GA_FireProjectile`, `GA_Reload`, `GA_NightVision` | rules ✅ | ⬜ |
| Hitscan TargetActor | n/a | ⬜ |
| Damage execution / GameplayEffect | ✅ | ⬜ |
| Hit feedback, floating damage numbers | n/a | ⬜ |
| Ammo wiring on fire/reload | ✅ | ⬜ |
| Automation tests: contracts | ✅ | 🟡 written (`BlackoutStreet.Contracts.*`) |
| Automation tests: damage, reload, ammo | ✅ headless | ⬜ |

**Exit:** project opens in UE 5.5 without errors, `BlackoutStreet.Contracts.*` pass, player can fire, reload and take damage in a greybox.

## Phase 2: Movement tuning
Hammer: parameter + metric contracts and sweep scoring ✅. UE5: values applied 🟡; tunable DataAsset ⬜; Brute Genius sweep script ⬜ (`UE5/BlackoutStreet/Scripts/`). Record seeds (ADR UE-008).

## Phase 3: Enemies
Hammer: perception, cover selection, archetypes (Rusher/Suppressor/Flanker) ✅. UE5: Behavior Trees, EQS, AI Perception, enemy attribute sets ⬜.

## Phase 4: World
Hammer: substation + power-state contract ✅. UE5: greybox block, wet-street material, rain, cover volumes, Cesium/ArcGIS decision ⬜ (no map ships; see BUILD.md).

## Phase 5: Blackout event
Hammer: five-phase director, dispatcher lines, timing ✅. UE5: replicated director with tags, dispatcher lines, contacts flag 🟡. Missing: light/sign kill, emergency lights, night-vision post-process (noise/bloom/FOV), perception range changes ⬜.

## Phase 6: Audio
Hammer: ambient cue per phase ✅. UE5 ⬜.

## Phase 7: Cinematics
Hammer: PXL Director shot-plan data ✅. UE5 ⬜.

## Phase 8–9: Optimisation, ship
Target: 60 fps at 1080p with upscaling on RTX 3060-class hardware. Tracy profiling, DLSS/Reflex toggle with fallback. ⬜
