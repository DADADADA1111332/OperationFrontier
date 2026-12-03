# Frontier Industrial — first playable map scope

## Product goal

Make Frontier Industrial the first complete playable raid slice, preserving the existing Unreal Engine 5.8 project and existing gameplay components.

The intended single-player loop is:

1. Launch into the front-end lobby.
2. Review local credits and stash summary.
3. Deploy to Frontier Industrial.
4. Explore the industrial yard, warehouses, hangar, cold storage, container yard, fuel depot and control tower.
5. Fight AI guards, manage health/injuries/ammunition and search loot containers.
6. Reach an extraction pad and remain inside through the countdown.
7. Commit carried loot to the local stash and return to the lobby.

## Implemented in this development slice

- Native front-end widget with Deploy and Exit actions.
- Lobby-only GameMode with no combat pawn.
- Lobby level generation script.
- Expanded Industrial blockout generation script with distinct districts, cover, loot points, AI placements and two extraction pads.
- Industrial GameMode assigned in the generated map.
- Per-actor extraction timers, rather than one timer shared by every actor in an extraction zone.
- Replicated health/injury, equipment, inventory and loot quantities, with server-authoritative mutation paths for damage, medical items and looting.
- Extraction completion now commits the inventory belonging to the character who entered the extraction, then returns to the lobby.
- Packaging workflow generates both maps and includes both in the cook list.

## Current map layout

- Insertion: south-central truck lane.
- Warehouse A/B: north-east industrial logistics district.
- Maintenance hangar: north-west district.
- Container yard: central-west.
- Cold storage: south-west.
- Fuel depot and pipe racks: east/south-east.
- Control tower: north-west overlook.
- Checkpoint and office block: southern perimeter.
- Extractions: west perimeter gate and east dock.
- Eight AI guard placements and ten searchable loot containers.

## Required acceptance gates

### Gate 1 — source and compile
- Source validator passes.
- Unreal Header Tool and UE 5.8 Editor target compile pass.
- Unreal Header Tool and UE 5.8 Game target compile pass.

### Gate 2 — map generation and cook
- Lobby script creates Content/Maps/L_FrontierLobby.umap.
- Industrial script creates Content/Maps/L_FrontierIndustrial.umap.
- Both maps load in the editor without missing classes.
- Navigation mesh covers the playable industrial yard and AI can navigate to targets.
- Both maps cook and package.

### Gate 3 — single-player raid loop
- Game starts in lobby with no combat pawn and visible menu.
- Deploy opens Frontier Industrial and spawns the player at insertion.
- Player can move, sprint, crouch, fire, reload and take damage.
- AI guards detect, pursue and attack.
- Loot containers can be searched and item quantities are added to the backpack.
- Extraction countdown starts on entry and cancels if the player leaves.
- Successful extraction saves carried loot and returns to lobby.
- Relaunching the game preserves the local stash.

### Gate 4 — playability and polish
- Human playtest confirms the map is navigable and objectives are understandable.
- Add production-quality environment art, materials, collision cleanup, audio, VFX and animation.
- Profile performance on the RTX 4060 8GB target at 1080p.
- Fix issues found by repeated raid playtests.

## Explicit non-claims

This procedural level is still a greybox built from engine primitive meshes. It is not a finished art-quality map. Source validation and a successful package do not prove the complete raid loop works; Gate 3 requires a real play session.


## Out-of-raid economy slice

The lobby Quartermaster exposes the local-profile economy through a native UI:
- Select from catalog weapons, armor, ammunition and attachments, plus materials and medical supplies.
- Enter a purchase quantity and buy into the stash using credits.
- Enter a crafting batch count and craft using stored materials.
- Preview unit purchase price, batch output and required ingredients.
- View stash/material stacks and updated credit balance.
- Reject unknown item IDs instead of allowing arbitrary prefix-matching items to be purchased or crafted.
- Persist successful purchases and crafting transactions through the local SaveGame profile.

This is a local single-player economy foundation. A production multiplayer release still needs account-backed server persistence, server-authoritative wallet/inventory transactions, trade/market rules and transaction audit logs.
