# OPERATION: FRONTIER

An original offline-first, single-player tactical extraction shooter project targeting Unreal Engine 5.5.

## Current development status

This repository contains a growing C++ gameplay prototype. **It is not yet a verified playable release.** Implemented in source:
- First-person movement, mouse look, jump, sprint, crouch and input bindings
- Player health/death handling and hitscan automatic fire with magazine/reload logic
- Inventory stacking and capacity handling
- Loot containers with partial pickup when the inventory is full
- Basic enemy line-of-sight detection, pursuit and close-range damage
- Extraction countdown and persistent stash / successful-extraction save data
- Runtime HUD for health, ammunition, inventory, loot prompts and extraction countdown, plus a custom player controller
- Unreal automation tests for inventory stacking/removal and health damage/death
- An Unreal Editor Python script to generate a simple greybox test level

Not yet completed or validated:
- UE5.5 C++ compilation and in-editor playtesting
- A generated and reviewed level, navigation build, and end-to-end raid test
- Full menus, inventory/stash screens, extraction/death result screens and settings
- Weapon models, animations, recoil, audio, VFX, enemy ranged combat and advanced AI
- Final original environment/character assets, optimization, accessibility and QA
- Windows packaging and installation testing

No source change should be treated as compiled or runtime-tested until a UE5.5 Windows environment actually builds and runs it.

## Requirements

- Windows 10/11 64-bit
- Unreal Engine 5.5
- Visual Studio 2022 with Desktop development with C++ and a compatible Windows SDK
- Enable the **Python Editor Script Plugin** if you want to generate the greybox level using the supplied script

## Build and open

1. Clone or download this repository.
2. Open `OperationFrontier.uproject` in Unreal Engine 5.5.
3. Allow Unreal / Visual Studio to compile the C++ module.
4. In Unreal Editor, run `Content/Python/generate_frontier_greybox.py` from the Output Log Python console or the Execute Python Script command.
5. Build navigation in the generated level if the NavMeshBoundsVolume is not automatically covered, then press Play.

The greybox generator creates a basic outdoor test area with a floor, simple industrial cover, a PlayerStart, loot containers, an enemy, an extraction trigger and a navigation volume. It is a development layout, not final art.

## Prototype controls

| Input | Action |
|---|---|
| WASD | Move |
| Mouse | Look |
| Space | Jump |
| Left Shift | Sprint |
| Left Ctrl | Crouch |
| Left Mouse Button | Fire |
| R | Reload |
| E | Interact with a loot container |
| Enter | Restart / redeploy the current raid |

## Packaging

The manual GitHub Actions workflow packages a Windows Development build only on a **self-hosted Windows runner** that already has Unreal Engine 5.5 installed. A standard GitHub-hosted runner does not include Unreal Engine and cannot perform this project build.

Set `UE_5_5_ROOT` on the runner to the Unreal Engine 5.5 installation directory. Register the runner with labels `self-hosted`, `Windows`, `X64`, and `unreal-engine-5-5`, then run the workflow manually from the Actions tab.

## Project principles

- Single-player and offline-first
- Original names, code, levels and assets; no copied proprietary game assets
- Free tools and original/appropriately licensed assets wherever possible
- Incremental development with real Unreal compilation, playtesting and packaging before release
