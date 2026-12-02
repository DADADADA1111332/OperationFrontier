# OPERATION: FRONTIER

An original single-player tactical extraction-shooter project built with Unreal Engine 5.5.

## Repository status

This is an **initial C++ project scaffold**, not a finished or tested game. It currently includes:
- Unreal Engine 5.5 project descriptor and game/editor build targets
- A first-person character foundation with mouse look, WASD movement, jump, sprint, and crouch
- Basic keyboard/mouse input mappings
- Initial renderer defaults and generated-file ignore rules

Not yet implemented or validated: weapons, damage/armor, enemy AI, loot, inventory/stash, extraction flow, menus/HUD, save system, original art/audio, packaged Windows build, and performance testing.

## Requirements

- Unreal Engine 5.5 installed through Epic Games Launcher
- Visual Studio 2022 with the Desktop development with C++ workload and a compatible Windows SDK
- Windows 10/11 64-bit

## Open the project

1. Clone or download this repository.
2. Open OperationFrontier.uproject.
3. Allow Unreal to compile the C++ module when prompted.
4. Create a test map in Unreal Editor and place an AFrontierCharacter Blueprint or C++ character in the level.
5. Configure the GameMode default pawn to that character before testing input.

## Prototype controls

| Input | Action |
|---|---|
| WASD | Move |
| Mouse | Look |
| Space | Jump |
| Left Shift | Sprint |
| Left Ctrl | Crouch |

## Packaging

The manual GitHub Actions workflow packages a Windows Development build only on a **self-hosted Windows runner** that already has Unreal Engine 5.5 installed and licensed. A standard GitHub-hosted runner does not include Unreal Engine and is not sufficient for this workflow.

Set UE_5_5_ROOT on the runner to the Unreal Engine 5.5 installation directory. Register the runner with labels: self-hosted, Windows, X64, unreal-engine-5-5. Then run the workflow manually from the Actions tab.

## Project principles

- Single-player and offline-first
- Original names, code, levels, and assets; no copied proprietary game assets
- Build features incrementally and validate each milestone in Unreal Editor
