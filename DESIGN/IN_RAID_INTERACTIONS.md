# OPERATION: FRONTIER — In-Raid Inspection, Tags and Emotes

## Player-facing requirement
During an active raid, players can inspect their equipped firearm and knife cosmetics, send contextual world tags/pings, and perform character emotes. These actions must not interrupt core movement/combat more than necessary and must not compromise the tactical audio direction.

## 1. Weapon and knife inspection
- Dedicated inspect input (suggested default: hold/press I) plays a first-person inspect animation for the currently equipped firearm.
- Inspect shows the equipped weapon's cosmetic skin, finish, attachments and visible wear; it must not change weapon stats.
- Knife has its own inspect animation and cosmetic presentation when the knife is equipped/selected.
- Inspection is cosmetic only: no ammo reload, no free ammo, no invulnerability, no hitbox changes, no damage changes.
- Inspect should be cancelable by firing, reloading, sprinting, taking damage, switching weapons, or interacting.
- Do not allow inspect to hide the world or block threat awareness for an excessive duration.
- Add an inspect animation set for each weapon family and knife family; reuse family animations only when they fit the weapon silhouette.
- Skins are cosmetic inventory items with preview, equip, and save support. No pay-to-win attributes.

## 2. Contextual tags / tactical pings
- A radial ping wheel (suggested default: middle mouse button) supports quick callouts:
  - Enemy spotted
  - Danger / incoming fire
  - Loot / supply
  - Location / move here
  - Need assistance
  - Extraction / objective
  - Defend / hold position
  - Clear / affirmative
- Aiming at a world location or object places a world-space marker with distance and a short lifetime.
- Ping markers should be visible to the local player and, if multiplayer is added later, replicated to teammates only.
- In the current single-player prototype, pings can mark the local HUD/world for planning and objective interaction; do not fabricate teammates or network features.
- Contextual voice/text label should be localized. Optional spoken callout is a separate audio feature and should respect voice language settings.
- Rate-limit repeated pings and avoid covering the reticle or important UI.

## 3. Emotes / gestures
- A radial emote wheel (suggested default: hold H) contains non-verbal gestures such as wave, point, thumbs-up, stop, surrender/hands-up, and celebratory gesture.
- Emotes are cosmetic and must not grant combat advantages, damage immunity, hitbox changes or movement exploits.
- While performing an emote, movement and weapon firing behavior must be explicitly defined; default is to lower/holster weapon and allow cancel by movement, firing, taking damage, or interaction.
- Emote text/name is localized. Emote audio is optional and must not be confused with tactical enemy audio.
- Single-player implementation plays the local character animation only. Do not imply multiplayer visibility until networking exists.

## 4. Input and accessibility
- All actions must be remappable.
- Provide hold/toggle options for radial menus and inspect.
- Keyboard/mouse first; controller support can be added with radial selection and confirmation.
- Respect UI scale, subtitle settings, colorblind-safe ping shapes/icons, and audio volume categories.
- Provide a setting to disable cosmetic emotes and reduce ping visual clutter.

## 5. Audio and tactical fairness
- Active raid continues to have no background music.
- Inspect and emote sounds are short, spatialized world sounds only where appropriate.
- Pings use restrained UI feedback; do not play loud 2D sounds that mask footsteps.
- Enemy and player footsteps remain higher priority than cosmetic sounds.

## 6. Implementation status
This document records the requested feature design. The current project does not yet have complete first-person weapon/knife inspect animations, cosmetic skin rendering/equip UI, ping wheel, emote wheel, or multiplayer replication. These must be implemented and tested in UE 5.8 before they are advertised as available.
