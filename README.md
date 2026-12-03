# OPERATION: FRONTIER

An original Unreal Engine 5.8 tactical extraction-shooter prototype. The current playable codebase began as a single-player prototype; multiplayer is now being introduced incrementally and is not yet a complete playable feature.

## Current development status

A successful CI package confirms that the current Windows Development target compiled, cooked, staged, and packaged on the configured self-hosted UE 5.8 machine. It is not a substitute for full in-game QA.

Implemented in source:
- First-person movement, mouse look, jump, sprint, crouch and input bindings
- Sprint stamina drain, delayed regeneration, exhaustion stop, and live HUD stamina readout
- Player health/death handling and hitscan automatic fire with magazine/reload logic
- Inventory stacking/capacity handling and partial loot pickup
- Basic enemy line-of-sight detection, pursuit and close-range damage
- Extraction countdown and local persistent stash / successful-extraction save data
- Runtime HUD for health, stamina, ammunition, inventory, loot prompts and extraction countdown
- Equipment catalog, armor/helmet durability and backpack capacity
- Unreal automation tests for inventory, health and equipment
- An Unreal Editor Python script to generate a simple greybox test level
- Initial multiplayer foundation: replicated player squad index, server-side three-player squad assignment, replicated weapon ammo, and server-authoritative fire/reload requests

Multiplayer requirements and current limitations:
- Target: at least 16 human players per map instance; three players maximum per squad
- The new squad assignment is only a foundation. It does not yet provide sessions, matchmaking, invites, party UI, dedicated-server deployment, or a 16-player capacity/scale test
- Health-state replication, inventory/loot authority, extraction, and profile persistence still require server-authoritative RPC/replication work
- The current extraction and local save flow is single-player-oriented and must be redesigned before multiplayer extraction can be considered safe

Still planned or requiring further implementation/verification:
- Full front-end, operator selection, loadout, stash, vendor and raid-result screens
- Mission contracts, objective tracking, progression, unlocks and economy balancing
- Weapon handling polish: recoil patterns, sway, ADS, weapon switching, attachments with distinct behavior
- Armor hit zones, healing/consumables, bleeding and status effects
- Enemy ranged combat, squad behaviors, perception tuning and difficulty tiers
- Six production maps, extraction variants, dynamic events and loot distribution
- Original production art, animations, sound, VFX, accessibility, optimization and QA
- Clean-machine installation and end-to-end gameplay testing

## Requirements

- Windows 10/11 64-bit
- Unreal Engine 5.8 for source development
- Visual Studio 2022 with Desktop development with C++ and a compatible Windows SDK
- Python Script Plugin enabled in the project for automated greybox generation

## Build and open

1. Clone or download this repository.
2. Open `OperationFrontier.uproject` with Unreal Engine 5.8.
3. Allow Unreal / Visual Studio to compile the C++ module.
4. Run `Content/Python/generate_frontier_greybox.py` from the Unreal Editor if regenerating the development level.
5. Build navigation in the generated level if required, then press Play.

## Prototype controls

| Input | Action |
|---|---|
| WASD | Move |
| Mouse | Look |
| Space | Jump |
| Left Shift | Sprint (uses stamina) |
| Left Ctrl | Crouch |
| Left Mouse Button | Fire |
| R | Reload |
| E | Interact with a loot container |
| Enter | Restart / redeploy the current raid |

## Windows packaging

The workflow `Package Playable Windows Test Build (UE 5.8)` uses the configured self-hosted Windows runner with Unreal Engine 5.8 installed. Downloadable Windows Development artifacts are published to the workflow run's Artifacts section.

## Project principles

- Build single-player and multiplayer from shared gameplay systems, with server authority for competitive state
- Three players maximum per squad; target at least 16 human players per map instance
- Original names, code, levels and assets; no copied proprietary game assets
- Free tools and original/appropriately licensed assets wherever possible
- Incremental development: source validation, Unreal compilation, cooking and packaging, followed by runtime QA
