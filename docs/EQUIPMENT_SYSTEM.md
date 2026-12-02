# Equipment System

This project uses an original, data-driven equipment catalog. It is inspired by the broad tactical extraction-shooter genre and does not reproduce another game's proprietary names, assets, or code.

## Included catalog data

- 18 original firearms across assault rifles, SMGs, DMRs, sniper rifles, shotguns, LMGs, and pistols.
- 12 armor entries across helmets and plate carriers, with armor classes and durability.
- Ammunition definitions with caliber matching, damage multipliers, and armor penetration.
- Optics, muzzle, grip, stock, magazine, and tactical-light attachment entries.
- Backpack, chest-rig, headset, and tactical-equipment slot identifiers.

## Runtime behavior implemented

- The weapon component can switch weapons by catalog ID, selects compatible ammunition, reloads, and sends ballistic damage with penetration data.
- The health component routes ballistic hits through the target's equipment component.
- Helmet and vest durability decrease when they absorb a hit; penetration affects the damage reduction.
- Backpack gear increases the inventory slot capacity.
- The player receives a starter helmet, vest, and backpack.

## Current limitations

- Catalog entries are gameplay data, not finished 3D weapon/armor assets. Meshes, animations, sounds, reload montages, ADS optics, and polished inventory/loadout screens still need content work.
- Attachment data is catalogued and can be installed through the component API; several presentation/gameplay effects (optic zoom, suppressor audio, recoil animation, and magazine mesh changes) need dedicated implementation.
- Gear slots beyond backpacks currently store valid equipment IDs but do not yet provide full headset audio, tactical item use, or chest-rig-specific storage behavior.
- The armor system currently selects helmet protection when the hit bone name contains "head"; otherwise it uses the vest.
- These changes require an Unreal Engine 5.8 C++ build and in-editor automation test run before they can be called verified.
