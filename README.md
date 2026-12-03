# OPERATION: FRONTIER

An original Unreal Engine 5.8 tactical extraction-shooter project for Windows PC. The first playable slice is being built around Frontier Industrial and a functional front-end → deployment → combat → loot → extraction → stash → lobby loop.

## Current development status

This branch is still an in-progress gameplay blockout. A source-validation pass does not mean the generated levels have been opened and played in Unreal Editor.

Implemented in source:
- First-person movement, mouse look, jump, sprint, crouch and input bindings
- Health, six body-part injuries, bleeding treatment, hitscan fire and reload
- Equipment catalog, armor/helmet durability, backpack capacity and inventory stacking
- Basic enemy perception, pursuit and melee attack
- Loot container interaction and local stash/profile save
- HUD for health, stamina, armor, injuries, ammunition, inventory and interaction prompts
- Native front-end menu with profile summary, deploy action and a Quartermaster panel for buying/crafting catalog items
- Purchase/craft validation against known catalog IDs, ingredient recipe previews, credits checks and local profile persistence
- Separate lobby GameMode that does not spawn a combat pawn
- Replicated player health/injury, equipment, inventory and loot state with server-side mutation paths for combat, medical actions and looting
- Player-specific extraction timers in extraction zones; successful local extraction commits the extracting character's inventory and returns to the lobby
- Procedural Unreal Editor scripts for the lobby and a larger Frontier Industrial gameplay blockout
- Initial multiplayer foundation: replicated player squad index, server-side three-player squad assignment, replicated weapon ammo and server-authoritative fire/reload requests

Frontier Industrial blockout layout:
- Warehouse A and B, maintenance hangar and cold storage
- Container yard, truck lanes, perimeter walls and concrete cover
- Fuel depot, pipe racks, loading dock, control tower, office block and checkpoint
- Ten loot containers, eight AI guard placements, two extraction pads and a player insertion point
- Runtime-generated navigation mesh bounds for AI pathfinding

## Known limitations — do not mistake this slice for the finished game

- The map is an engine-primitive blockout, not production art. It still needs original environment meshes, materials, decals, lighting polish, sound, VFX and animation.
- The two generated levels must be created by the UE 5.8 Editor scripts before packaging.
- The lobby currently provides local deploy/exit and local-profile shop/crafting, not matchmaking or party invites.
- Shop, crafting and stash are currently local SaveGame features; online account wallets, server-authoritative transactions and shared-market anti-cheat are not implemented.
- The extraction save flow still uses a local GameInstance SaveGame profile. It is not safe as the persistent identity/storage system for a public dedicated-server multiplayer release.
- The multiplayer branch still needs per-player server persistence, reconnect, party/session services and 16-player load-test coverage.
- AI behavior currently targets the first local player and is not yet a squad-based combat AI system.
- The procedural map is playable greybox geometry; no claim is made that it has passed a full human playtest.

## Requirements

- Windows 10/11 64-bit
- Unreal Engine 5.8
- Visual Studio 2022 with Desktop development with C++ and a compatible Windows SDK
- Python Script Plugin enabled in the project for automated level generation

## Build and open

1. Clone the repository and open OperationFrontier.uproject with Unreal Engine 5.8.
2. Compile the C++ module.
3. Run Content/Python/generate_frontier_lobby.py in the Unreal Editor.
4. Run Content/Python/generate_frontier_greybox.py in the Unreal Editor. It now generates L_FrontierIndustrial.
5. Build navigation in the Industrial level if needed, save both levels, and press Play. The project startup map is the lobby.

The Windows packaging workflow compiles the project, generates both levels, cooks both configured maps, packages the client and performs a startup smoke test. That smoke test is not a substitute for entering the map and testing the complete raid loop.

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
| E | Search a loot container |
| H / G / V / B | Medical items |
| J / K | Repair vest / helmet |
| Enter | Restart the current raid after death |

## Multiplayer product requirements

- Three players maximum per squad.
- At least 16 real human players on every map.
- Dedicated-server authoritative combat and loot are required before multiplayer is considered playable.
- Squad assignment code is an early foundation only; no 16-player match has been validated.

## Project principles

- Preserve the existing UE 5.8 codebase and build forward in small testable slices.
- Share gameplay systems between single-player and multiplayer where practical, with server authority for competitive state.
- Use original or appropriately licensed assets; do not copy proprietary game content.
- Separate source checks, C++ compilation, level generation, cooking, packaging, runtime playtests and multiplayer load tests as distinct acceptance gates.
