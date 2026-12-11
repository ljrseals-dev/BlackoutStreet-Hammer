# Build guide

## 1. Verify without Unreal (any OS with CMake, a C++20 compiler, Python 3)

```bash
tools/verify.sh
```

This configures Hammer with warnings-as-errors, builds, runs `hammer_slice` and `contracts_in_sync` through CTest, then runs the parity and package checks. Manual equivalent:

```bash
cmake -S Hammer -B Hammer/build -DHAMMER_WARNINGS_AS_ERRORS=ON
cmake --build Hammer/build
ctest --test-dir Hammer/build --output-on-failure
python3 tools/check_parity.py
python3 tools/check_package.py
```

## 2. Change a shared value

1. Edit the Hammer header (e.g. `Hammer/include/weapons/weapon_spec.h`).
2. `tools/export_contracts.sh` to regenerate `contracts/blackout_contracts.json`.
3. Update the matching UE5 file named in `python3 tools/check_parity.py` output.
4. `tools/verify.sh` until green.

## 3. Open the game (needs Unreal Engine 5.5)

1. Install UE 5.5 (see ADR UE-001 for why 5.5).
2. Right-click `UE5/BlackoutStreet/BlackoutStreet.uproject` → *Generate project files* (or `GenerateProjectFiles` from the engine's `Build/BatchFiles`).
3. Build the `BlackoutStreetEditor` target (Development Editor).
4. Open the project. First launch will warn that `/Game/Maps/Greybox_CityBlock` is missing. Create a level with that name under `Content/Maps/` (or change `GameDefaultMap`/`EditorStartupMap` in `Config/DefaultEngine.ini`).
5. Create Enhanced Input assets (Move, Look, Jump, Fire, Aim, Reload, NightVision) and assign them on the character/controller Blueprint; the C++ expects them as `EditDefaultsOnly` properties.
6. Run the contract tests in the editor: *Tools → Session Frontend → Automation → `BlackoutStreet.Contracts`*, or headless:

```
UnrealEditor-Cmd BlackoutStreet.uproject -ExecCmds="Automation RunTests BlackoutStreet.Contracts; Quit" -unattended -nop4 -nullrhi
```

If the first compile reports errors, they are real: the C++ was written against UE 5.5 APIs but has not been built. Please send the log; fixes are normally small.

## 4. Release archives

```bash
tools/package.sh      # runs verify, then writes dist/*.zip, dist/*.tar.gz, dist/SHA256SUMS
```

## Before any public release

- **Legal review.** The key art shows a real police department's name and patch, and the tribute names a real person. Confirm you have the right to use both in a distributed game.
- Cesium ion / ArcGIS terms and attribution (see `THIRD_PARTY.md`) if real-world map data is used.
- Epic EULA obligations for any Marketplace/Fab content.
