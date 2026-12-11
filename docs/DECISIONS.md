# Decisions

Each sub-project keeps its own records; this file covers decisions about the package as a whole.

- Hammer: [`Hammer/DECISIONS.md`](../Hammer/DECISIONS.md) (H-001 … H-006: identity, headless-first, GAS abstraction, **H-004 Earnest Seals tribute**, one-core rule, tooling boundaries)
- UE5: [`UE5/BlackoutStreet/docs/DECISIONS.md`](../UE5/BlackoutStreet/docs/DECISIONS.md) (ADR UE-001 … UE-008: engine 5.5, GAS only, movement philosophy, world streaming, director authority, replication, no telemetry, determinism)

## P-001 Monorepo layout
Hammer, the UE5 project, contracts, tools and docs live in one repository so a single commit can change a rule and its consumer. Hammer still builds standalone (`cmake -S Hammer`).

## P-002 Hammer owns shared values, except movement
Shared numbers and tribute text are edited in Hammer first. Exception: the original Hammer movement defaults (walk 600, jump 420, air control 0.2) were placeholders, while UE5 ADR UE-003 recorded deliberate values (walk 420, accel 2048, friction 8, air control 0.35, jump 350). Hammer was aligned to UE5 for these five fields. Revisit after the Phase 2 sweeps.

## P-003 Contracts are generated, committed and checked
`hammer_export_contracts` writes `contracts/blackout_contracts.json`. CTest fails if the committed copy differs. `tools/check_parity.py` compares UE5 literals to it. No code generation into UE5 sources (keeps UE builds free of a custom pre-build step).

## P-004 Five Hammer phases, four UE phases
Approach and ActiveFight both map to PreFight; UE selects the dispatcher line with `bContactsEngaged`. See ARCHITECTURE.md.

## P-005 Be explicit about what is unverified
CI cannot compile Unreal. Everything under `UE5/` is marked unverified until the optional self-hosted UE5 job (or a developer) has built it and run `BlackoutStreet.Contracts.*`. The README status table and this record must change when that happens.

## P-006 Hammer has no test-framework dependency
Earlier docs listed Catch2, but the test runner is self-contained and never used it. Catch2 was removed from the dependency list; adding it later needs a pinned tag and a new decision.

## P-007 Bugs fixed while merging
- `DefaultGame.ini` set `AbilitySystemGlobalsClassName` to the ASC class (wrong type; it expects a `UAbilitySystemGlobals` subclass). Removed; the parity check guards against its return.
- C++ requested `State.Lighting.*` tags that no ini declared. `Config/DefaultGameplayTags.ini` added.
- `OnRep_CurrentPhase` broadcast `(Current, Current)` on clients. It now broadcasts the real previous phase.
- An empty `Tests/BlackoutStreetTests.Build.cs` sat outside any module; replaced by real automation tests inside the module.
- The `.tar.gz` of Hammer contained an empty `build/` and `docs/`; the `.zip` did not. Otherwise the two were identical and are now one tree.
