# Architecture

```
                 ┌──────────────────────────────┐
                 │  Hammer/  (C++20, headless)  │  authoritative for shared rules
                 │  specs + tests, no UE, no net │
                 └──────────────┬───────────────┘
                                │ hammer_export_contracts
                                ▼
                 ┌──────────────────────────────┐
                 │ contracts/blackout_contracts │  generated JSON, committed
                 │ .json                        │  (CTest: contracts_in_sync)
                 └──────────────┬───────────────┘
                                │ tools/check_parity.py
                                ▼
                 ┌──────────────────────────────┐
                 │ UE5/BlackoutStreet/ (UE 5.5) │  runtime: the only place the game runs
                 │ GAS · replicated director    │
                 └──────────────────────────────┘
```

## Rules of the road

1. **One core.** Gameplay runs on Unreal's Gameplay Ability System only. Hammer's `CharacterAttributes` and `WeaponCore` are *contracts* that GAS attributes and abilities must honour; they are never linked into the game.
2. **Hammer owns shared numbers and the tribute text.** Change them in Hammer, regenerate the contracts, then update UE5. The checker tells you what is out of step.
3. **Movement is the one exception** (P-002): the UE5 values from ADR-003 were deliberate, so Hammer was aligned to them rather than the reverse.
4. **The director is the sole event authority.** `ABlackoutDirector` owns PreFight → PowerCut → DarkPhase → Resolve. Lights, post-process, audio and AI subscribe via `OnPhaseChanged` or gameplay tags `State.Lighting.*`.
5. **Server-authoritative from day one.** ASC (Mixed replication), attribute set, weapon and director replicate even though the slice ships single-player.
6. **No hidden network or telemetry.** Nothing downloads at build or run time.

## Phase model

Hammer has five narrative phases, UE5 has four. The mapping is data (`director/ue_phase_map.h`, exported to the contracts):

| Hammer | UE5 `EBlackoutPhase` | Dispatcher line selected by |
|--------|----------------------|-----------------------------|
| Approach | PreFight | `bContactsEngaged == false` |
| ActiveFight | PreFight | `bContactsEngaged == true` |
| PowerCut | PowerCut | n/a |
| DarkPhase | DarkPhase | n/a |
| Resolved | Resolve | n/a |

## Source map (UE5 module `BlackoutStreet`)

| Area | Files |
|------|-------|
| Core | `BlackoutStreetGameMode`, `BlackoutPlayerController`, `BlackoutTribute.h` |
| Character | `BlackoutCharacter` (first-person camera, Enhanced Input, PB-style movement values, ASC init) |
| Ability system | `BlackoutAbilitySystemComponent`, `BlackoutAttributeSet` (Health, MaxHealth, Armor, Stamina, MaxStamina, Ammo, ReserveAmmo, meta Damage) |
| Weapons | `BlackoutWeapon`, `BlackoutWeaponDataAsset` (Seals-9 defaults) |
| Director | `BlackoutDirector` (replicated phase machine, timing, dispatcher lines) |
| Tests | `Private/Tests/BlackoutContractTests.cpp` (UE automation; not yet run) |

## Hammer map

| Header | Contract |
|--------|----------|
| `core/character_attributes.h` | Health/stamina, damage |
| `weapons/weapon_spec.h`, `weapon_core.h`, `src/weapon_core.cpp` | Seals-9 spec; fire/reload rules |
| `movement/movement_spec.h` | Movement parameters + sweep metrics |
| `ai/perception.h`, `ai/cover_eval.h` | Sight/hearing, cover scoring, archetypes |
| `director/hammer_director.h`, `director_timing.h`, `ue_phase_map.h` | Phases, dispatcher lines, durations, UE mapping |
| `world/substation_spec.h` | E. Seals Memorial Substation, power state |
| `audio/audio_manager.h` | Ambient cue per phase |
| `tooling/brute_genius.h`, `pxl_director.h` | Offline sweep scoring; shot planning data |
