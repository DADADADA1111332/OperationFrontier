# OPERATION: FRONTIER — Training Range and Visual Quality Plan

## Training Range: required playable mode
Create a separate, persistent training map reachable from the front end / mode selection. Provide a return-to-lobby path. The raid map and raid save state must not be overwritten by training.

### Training lanes
1. Static paper / silhouette targets at 10 m, 25 m, 50 m, 100 m and 200 m.
2. Moving targets with configurable speed and direction.
3. Pop-up targets with random timing.
4. Armor practice: unarmored, helmet and vest target profiles; show hit region and damage result.
5. Recoil / burst practice: ammo refill, resettable weapon stations and clear lane markings.
6. Grenade / throwable range after throwable gameplay exists.
7. Movement practice: sprint, crouch, jump, slide only if slide is implemented; do not advertise unimplemented movement.
8. Sound awareness practice: directional footsteps and indoor/outdoor sound occlusion once audio assets exist.

### Feedback and controls
- Show hit marker, hit location, range, damage, accuracy and shots fired.
- Provide per-drill reset and a full reset.
- Infinite practice ammunition only inside training mode; do not transfer ammunition or items to raid inventory.
- Optional difficulty settings: target speed, target size, spawn cadence and distance.
- Training must work offline and never require paid services.
- Do not imply online leaderboards or multiplayer unless networking is implemented.

## Visual quality goals
- Maintain Unreal Engine 5.8. Do not change engine association.
- Create Low / Medium / High / Epic presets and a recommended RTX 4060 8GB preset.
- Use TSR / temporal upscaling and scalable shadow, global illumination, reflection, foliage and post-process settings.
- Use Lumen software/hardware features only when supported and performance-tested; do not force hardware ray tracing on all users.
- Use Nanite only for suitable static meshes and only when source assets support it.
- Use physically based materials, correct roughness/metalness, believable surface variation, decals, ambient occlusion, contact shadows and restrained post processing.
- Add original high-quality environment meshes, weapon meshes, character models, animations, VFX and lighting; settings alone cannot replace missing production assets.
- Profile GPU/CPU frame time, VRAM and memory on the target PC; keep a stable fallback preset for 8GB VRAM and 16GB RAM.

## Quality acceptance tests
- Compare the same scene at each preset and record resolution, average FPS, 1% low, GPU memory and CPU/GPU frame time.
- Verify no black screen, missing materials, shader compilation stalls or severe stutter after packaging.
- Test a long training session and repeated map transitions.
- Do not call the game visually equivalent to another commercial title without objective visual and runtime evidence.

## Implementation status
This document defines the required design and acceptance criteria. A complete training map, target behavior, scoring, drill menu, production art and benchmarked quality presets are not yet implemented or verified.
