# Blackout Street · Hammer 🔨

![Blackout Street key art](docs/art/BlackoutStreet-Hammer-KeyArt.jpg)

**Blackout Street** is a UE5 first-person vertical slice: a rainy night city block, AI combat, a scripted power cut and night vision.
**Hammer** is the headless C++20 specification layer that defines its rules and can be tested without Unreal Engine.
This repository is the complete package: both halves, the contract between them, and the tooling that keeps them in agreement.

## What's in the box

| Path | What it is | Verified here? |
|------|------------|----------------|
| `Hammer/` | Headless C++20 specs (attributes, Seals-9 weapon, movement, AI perception/cover, director, audio, tooling) + 87-check test runner | Yes: builds `-Werror` on g++ and clang++, tests pass |
| `UE5/BlackoutStreet/` | Unreal Engine 5.5 C++ project: GAS character, attribute set, weapon + data asset, replicated director, input, config, gameplay tags, contract automation tests | **No**: needs UE 5.5, not compiled in this package |
| `contracts/blackout_contracts.json` | Shared numbers and tribute strings, generated from Hammer | Yes: CTest fails if it drifts from the headers |
| `tools/` | `check_parity.py` (UE sources vs contracts), `check_package.py` (structure/versions/links), `verify.sh`, `package.sh` | Yes |
| `docs/` | Architecture, build guide, parity rules, phase plan, decisions | |
| `.github/workflows/ci.yml` | Hammer on g++/clang++, parity, lint; optional self-hosted UE5 job | Hammer/parity/lint steps run locally; the UE5 job has never run |

## Verify in one command

```bash
tools/verify.sh        # Hammer build + ctest + UE5/Hammer parity + package lint
```

Requires CMake ≥ 3.20, a C++20 compiler and Python ≥ 3.9. No network access, no downloads.

## Open the game

See [docs/BUILD.md](docs/BUILD.md). Short version: UE 5.5 → generate project files for `UE5/BlackoutStreet/BlackoutStreet.uproject` → build → create the map `/Game/Maps/Greybox_CityBlock` (no content assets ship in this package).

## Honest status

| Phase | Hammer (spec) | UE5 (runtime) |
|------:|---------------|---------------|
| 0 Repo & environment | Done | Done |
| 1 Core loop | Done | **Skeleton**: character, GAS, attributes, weapon base. Fire/reload/night-vision abilities, damage effect and hit feedback not written |
| 2 Movement tuning | Contract + scoring | Parameters applied; no tunable asset or sweep yet |
| 3 Enemies | Perception + cover contracts | Not started |
| 4 World | Substation contract | Not started (no map, no content) |
| 5 Blackout event | Director + dispatcher lines | Director with replication, tribute lines and tags; no lights/post-process yet |
| 6 Audio | Cue contract | Not started |
| 7 Cinematics | Shot-plan contract | Not started |
| 8–9 Optimise, ship | n/a | Not started |

Full detail and exit criteria: [docs/PHASES.md](docs/PHASES.md). Nothing in `UE5/` has been compiled or run; treat it as a reviewed, contract-checked skeleton until it has opened in the editor once.

## Earnest Seals tribute

The tribute is data, not decoration: the **Seals-9 Service Rifle** (name and description), the **E. Seals Memorial Substation**, and the five dispatcher radio lines live in Hammer, are exported to `contracts/`, are mirrored in `UE5/.../Core/BlackoutTribute.h`, and `tools/check_parity.py` fails the build if any of them drift or disappear. See [docs/DECISIONS.md](docs/DECISIONS.md) (H-004).

## Documents

[Architecture](docs/ARCHITECTURE.md) · [Build guide](docs/BUILD.md) · [Parity rules](docs/PARITY.md) · [Phases](docs/PHASES.md) · [Decisions](docs/DECISIONS.md) · [Third party](THIRD_PARTY.md) · [Changelog](CHANGELOG.md) · [Contributing](CONTRIBUTING.md)

## License

MIT, see [LICENSE](LICENSE). Third-party components keep their own licenses ([THIRD_PARTY.md](THIRD_PARTY.md)).
