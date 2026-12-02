# OPERATION: FRONTIER — Audio Direction

## Non-negotiable raid rule
There is **no background music during active battlefield exploration or combat**. Do not start a music playlist when deploying into a raid. Do not add continuous musical beds under ordinary movement, looting, searching, or firefights.

The battlefield soundscape is environmental and diegetic:
- wind, rain, distant thunder, foliage, water, insects and birds where appropriate to the map
- industrial ambience such as generators, ventilation, metal creaks, alarms and distant machinery
- distant gunfire, explosions, vehicles and other spatially located world events
- indoor/outdoor acoustic differences, occlusion and reverberation
- silence and dynamic range are intentional; avoid constant noise layers

## 3D positional footsteps
Footsteps are a core tactical information channel, not generic UI audio.
- Use world-positioned sounds with attenuation, spatialization and occlusion; never play footsteps as a 2D UI sound.
- Select footstep material by physical surface: concrete, metal, wood, dirt, gravel, grass, sand, water and snow as maps require.
- Movement state changes cadence and loudness: walk, sprint, crouch, landing and jump.
- Crouch should be quieter and slower; sprint should be louder and faster. Surface and equipment should influence sound where implemented.
- Use left/right foot alternation synchronized to animation notifies when character animation assets exist. Until then, a movement-distance/timer fallback may be used for the greybox prototype.
- Enemy footsteps should also be spatialized so the player can locate threats by listening.
- Test direction, distance falloff, indoor/outdoor occlusion, stereo/headphone presentation, and performance.

## Music zones
Music is restricted to non-raid screens and transitions:
- Main menu / lobby / stash: optional Chinese and other localized vocal/instrumental playlists.
- Deployment and raid result: short transition cues or optional music.
- Active raid: music bus forced to silence by default; environmental and tactical audio remain active.
- Provide separate user volume controls for music, ambience and effects/foley.

## Licensing and delivery
- Only integrate audio with verified permission for embedding and redistribution inside a downloadable game, including commercial release.
- Keep source URL, creator, exact license version/text, download date and original file hash.
- Do not ship standalone redistributed music files; package assets as part of the game only where license permits.
- Review all candidate music and sound effects before shipping. Never infer a license from a search result title or "free download" label.

## Implementation status
This file defines the intended audio behavior. The repository does not yet contain a complete environment/footstep audio asset set or a verified runtime audio implementation. Do not claim 3D footsteps or environmental audio are working until assets are integrated and tested in a packaged build.
