# Hammer 🔨 — Architectural Decisions

## H-001 — Project Identity
The overarching specification engine is officially named **Hammer 🔨**.  
“BlackoutStreet” remains the game / vertical-slice title; Hammer is the headless C++20 specification and contract layer.

## H-002 — Headless First
Unreal Engine runtime is treated as currently unreachable for automated verification in this repository.  
All gameplay logic is implemented as pure C++20 specifications to guarantee determinism, testability, and portability.  
The UE5 project (when present) consumes these contracts; it does not own the authoritative rules.

## H-003 — GAS Abstraction
The Gameplay Ability System patterns from GASShooter are abstracted into standard C++ structs and classes  
(`Hammer::Core::CharacterAttributes`, `Hammer::Specs::WeaponCore`, etc.) so the core loop can be unit-tested  
without engine overhead. The eventual UE5 integration maps these contracts onto real GAS AttributeSets / Abilities.

## H-004 — Earnest Seals Tribute
The Earnest Seals tribute is hard-coded into:
- `WeaponSpecification` defaults (Seals-9 Service Rifle)
- `HammerDirector` dispatcher messages
- `SubstationData` location name  

so the tribute survives any future engine migration or refactor.

## H-005 — One-Core Rule
Movement parameters follow the Project Borealis PBCharacterMovement *philosophy* only.  
No second attribute / ability framework is introduced alongside the Hammer contracts.

## H-006 — Tooling Boundaries
- Brute Genius: offline parameter sweeps only.
- PXL Director: shot-planning data only; no geometric solver or renderer lives in this repo.
- engine-mcp / Unreal MCP remain separate processes (stdio / loopback) and are never linked here.
