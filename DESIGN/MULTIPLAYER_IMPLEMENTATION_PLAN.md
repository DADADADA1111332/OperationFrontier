# Multiplayer implementation plan

## Confirmed product requirements

- Each map instance targets at least 16 human players.
- Each squad has at most 3 players.
- A squad may deploy with fewer than 3 players; match capacity does not need to be divisible by 3.
- The initial implementation should reserve room to scale beyond 16 after profiling.
- Single-player and multiplayer should share gameplay data and systems where practical.

## Implemented foundation in this branch

- `AFrontierPlayerState` stores a replicated, zero-based squad index.
- `AFrontierGameMode` assigns joining players to the first squad with fewer than three members.
- The GameMode uses the custom PlayerState class.

This is not yet a playable multiplayer mode. The current branch does not enforce a 16-player session limit or prove that 16 clients can connect.

## Blocking work before multiplayer gameplay

1. Add a dedicated-server target and verify server/client builds.
2. Configure replicated player character movement and replicated health/injury state.
3. Convert weapon input to server RPCs; validate fire rate, ammo, reload, hit traces and damage on the server. Replicate ammo and relevant weapon state.
4. Make inventory mutations server-authoritative and replicate owner inventory safely.
5. Make loot containers replicate state and atomically reserve/remove items on the server to prevent duplicate pickup.
6. Replace the global single-player extraction flag and player-zero lookup with per-player/per-squad extraction state and server-side settlement.
7. Move profile/stash persistence out of the shared GameInstance assumptions into authenticated server-side persistence before public multiplayer.
8. Add party invites, lobby readiness, map selection, session discovery and deployment.
9. Add reconnect handling and protection against duplicate rewards.
10. Test with 2 clients first, then 3, 8 and 16 clients on a dedicated server. Record server frame time, bandwidth, client frame time, packet loss and latency.

## Important current code risks

- `AFrontierGameMode::CompleteExtraction()` currently gets player index 0 and uses one global completion boolean. This is not valid for multiple independent players.
- Weapon firing, health, inventory and loot components currently execute local gameplay logic without a complete server-authoritative RPC/replication model.
- `UFrontierGameInstance` writes a local SaveGame profile. A dedicated server must not treat a single local profile as the identity/storage for every connected player.
- A successful Windows client package does not prove a dedicated server target exists or that a 16-player match is stable.

## Acceptance gates

- Gate A: two clients connect to one dedicated server and receive distinct replicated squad assignments.
- Gate B: a three-player squad fills; the fourth player is assigned to another squad.
- Gate C: 16 clients connect to one map instance and are assigned to six squads (five full squads and one solo squad).
- Gate D: server-authoritative combat, loot, extraction, persistence and reconnect pass multiplayer tests.
- Gate E: sustained 16-player load test passes on the intended server hardware.
