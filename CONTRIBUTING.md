# Contributing

1. Run `tools/verify.sh` before every push. CI runs the same checks.
2. Shared rule or number? Edit **Hammer first**, run `tools/export_contracts.sh`, then fix whatever `tools/check_parity.py` reports in `UE5/`. Commit the regenerated `contracts/blackout_contracts.json` in the same change.
3. Never weaken or delete tribute text (weapon name/description, substation name, dispatcher lines). Changing it deliberately means editing Hammer H-004 as well.
4. Keep one gameplay core: GAS. Don't add a second attribute or ability framework.
5. UE5 changes: note in your PR whether you compiled in UE 5.5 and whether `BlackoutStreet.Contracts.*` passed. Don't mark a phase complete in `docs/PHASES.md` until it has.
6. Bump `VERSION`, `CHANGELOG.md`, `Hammer/CMakeLists.txt` and `DefaultGame.ini` together (`check_package.py` enforces this).
7. Third-party additions: follow the recording policy in `THIRD_PARTY.md`.
