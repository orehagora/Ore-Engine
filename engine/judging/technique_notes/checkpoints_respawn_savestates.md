# Checkpoints, respawning placed enemies, persistent level flags, saves

## 1. What it must do for the player
- Dying or falling out of the world puts you back at the last checkpoint you reached, facing the way it says, with a camera already in place, quickly (under a second of black).
- Things you finished stay finished: an opened door, a pulled lever, a collected key or a beaten boss never come back.
- Ordinary placed enemies come back: on death, on resting at a checkpoint (Dark Souls-style rest: heal, refill, save, respawn ordinary foes, bosses stay dead - `library/titles/review/dark_souls.md` priority row 7, mechanics rows 28 and F9), and (by game choice) when you leave and re-enter a room.
- Progress survives quitting: one save slot, never corrupted by a crash mid-write.

## 2. How shipped games do it
**open-goal/jak-project (ISC)** - `goal_src/jak1/engine/entity/entity.gc` (actor birth/kill loop, reset of perms on death), `entity-h.gc` (perm record, actor bank), `engine/common-obs/process-drawable-h.gc` (status bits), `engine/game/game-info.gc` and `game-info-h.gc` (continue points, death handling, perm list copy in/out of levels), `game-save.gc`.
- Every placed actor in the level data has a small permanent record (16 bytes): a status bitfield, 8 bytes of free "user" data the actor may use (a door's open amount, a counter), the progress task it belongs to (if any) and a stable actor id. The live object is separate and disposable.
- Spawning is a streaming loop every frame: for each placed actor, if it is within the birth distance of the camera (220 m) and not marked dead, and has no live object, create it; if it is out of range, KILL the live object (not "die": its perm stays). Births per frame are capped (about 10, adapting from 25 down to 1 as frame time rises) and logic of far actors pauses beyond 50 m (also adapted to load).
- An actor that is destroyed or collected sets its own "dead" (and/or "complete") bit in its perm; it will not be born again while that bit stands.
- Death: the game blacks out for 0.1 s, stops spawning, kills every live actor and runs a reset over all perms with a "cause". For ordinary actors the cause's mask clears dead/complete and the user data, so they come back fresh. Actors tied to a progress task keep dead/complete; a separate "really complete" bit is cleared only by a new game. Then the player is rebuilt at the current continue point.
- Continue points are named records per level: position, orientation, camera position and rotation, which levels to have loaded and shown. Setting a new one resets the "deaths since this checkpoint" counter and timer (used for hints).
- Levels stream in and out: on unload, the perms of task-linked actors are copied into a global list keyed by actor id; on load they are copied back. That global list plus counters (collectibles per level, task bits) is what the save file stores.

**n64decomp/sm64 (CC0)** - `src/game/object_list_processor.c` (unload and the respawn mark), `macro_special_objects.c` (spawn lists honour the mark), `include/object_constants.h`, `src/game/save_file.c/.h`.
- Each placed object keeps a pointer back to its entry in the level's spawn list in RAM. When the object is deactivated (killed, collected) the code ORs a "do not respawn" byte into that spawn-list entry, unless the object is flagged "respawns persistently". Spawning an area skips marked entries.
- So within one visit to a level, leaving an area and coming back keeps things gone; leaving the level or dying reloads the level script and spawn lists from scratch, and everything returns. No per-object save data at all.
- The save file is tiny: a flags word (doors unlocked, keys, special switches, cannons), a bit per star per course, best coin score per course. Each file is stored twice with a checksum; writes happen only when something changed, then the copy is made; on load a bad checksum falls back to the backup.

**zeldaret/oot (none stated)** - `src/code/z_actor.c` (flag get/set), `include/save.h` (saved scene flags, respawn data), `src/code/z_play.c` (respawn point set-up, void out).
- Per scene (a dungeon or area) 32 permanent switch flags plus 32 temporary ones, chest-opened flags, room-cleared flags (permanent and temporary) and collectible flags (permanent and temporary). Placed actors carry a flag number in their parameters and check it at birth (a chest spawns open, a key does not spawn). Temporary flags are wiped when the scene changes, so puzzle state can reset by design.
- Respawn after a fall (void out) uses a respawn record: entrance, room, position, yaw, player start mode and a SNAPSHOT of the temporary switch and collectible flags taken when the record was set (on entering a room). The void out restores that snapshot, so a puzzle cannot be left half-solved. Other respawn kinds (returning from a side cave, a warp spell) are separate slots of the same record.

Differences: Jak = permanent per-actor records + streaming birth loop + cause-masked reset (the most general, fits rest/respawn rules directly); SM64 = mark in the level's spawn list, reset by reload (cheapest); OoT = numbered flag bits per scene with a permanent/temporary split and snapshot-restore on void out.

## 3. The technique in our words
```
enum PlacedBits : uint16 { DEAD=1, DONE=2, KEEP=4 /* boss / unique: survives rest and death */, SEEN=8 };
struct Placed { uint32 id; uint16 bits; uint8 user[8]; };          // id = hash(record name, item index) - stable
struct Checkpoint { std::string id; vec3 pos; float yaw; vec3 cam_pos; float cam_yaw; };
struct Progress {                                                    // one per record (level), saved
  std::vector<Placed> placed; std::bitset<256> flags; std::string checkpoint; int deaths_here; };

reset(cause):  // cause in {Death, Rest, RoomEnter, NewGame}
  for p in placed:
    if cause==NewGame: p.bits = 0, user = 0
    else if p.bits & KEEP: nothing                                  // bosses, keys, doors stay
    else if cause==Death || cause==Rest || (cause==RoomEnter && room_respawns): p.bits &= ~(DEAD|DONE), user = 0
  kill all live placed creatures; spawner rebuilds them next steps
spawner (each 60 Hz step, budget N births):
  for p in placed: near = dist(item.pos, player) < BIRTH; live = has_creature(p.id)
    if near && !live && !(p.bits & DEAD): spawn (<= N per step);  if !near && live: despawn quietly (no DEAD bit)
on creature death / pickup: p.bits |= DEAD (|= KEEP if item says unique)
checkpoint touched: progress.checkpoint = id; deaths_here = 0; (rest) heal, refill, reset(Rest), save()
player death: fade 0.1-0.5 s; reset(Death); place player and camera from checkpoint; snapshot flags restore
save(): write progress to file.tmp, flush, rename over file (keep file.bak of the previous good one)
```
Flags (doors, levers) are plain bits in `flags`, each placed thing that cares names its flag number in the record; a "temp" range of flags is cleared on room change and snapshotted at each checkpoint, like OoT.

## 4. Numbers that make it feel right
- Jak: birth distance 220 m, logic pause 50 m (both shrink under load), births 10 per frame (25 down to 1 by frame time), death blackout 0.1 s, perm record 16 bytes (status 16 bits, 8 user bytes, task, id).
- SM64: one byte per spawn entry for "do not respawn"; save file = flags word + a byte of star bits per course + coin scores; two copies with checksum.
- OoT: 32 permanent + 32 temporary switch flags per scene, 32 chest, 32 clear, 32 collect; respawn record 28 bytes including the temp flag snapshot.
- Ore today: fall-out respawn after 8 m below ground at the last floor point (`_safe`, game.cpp); sandbox wakes after `WAKE_TIME` at the bed or home and saves every 60 s (dark_souls.md row 47). Creature cap 12 live.
- For our scale: birth radius ~40 m (fixed levels are small), 2 births per step max, death-to-control under 1 s, autosave on checkpoint and every 30-60 s.

## 5. Edge cases and pitfalls
- Ids must be stable across edits: an index into the record's item list breaks when a prompt inserts an item; hash the item's kind + rounded position, and keep a "was" map when a record is rebuilt.
- Despawn (out of range) must never set DEAD, or walking away kills enemies for good (Jak keeps kill and die separate).
- Respawning enemies on top of the player at a checkpoint: do not birth anything within ~8 m of the respawn point for 2 s.
- A creature killed in the same step the player dies: decide order once (rules first, then death reset) so the result does not depend on the frame.
- Rest must not respawn KEEP things and must not re-arm one-shot triggers (cutscenes, first-time messages): those are flags, not placed respawnables.
- Saving mid-write: always temp file + rename; keep the last good copy. Never save while dead or during the death fade.
- Snapshot temp flags at the checkpoint, not at death, or a lever pulled then failed puzzle stays half done.
- Bot (`_bot`, `sandbox_bot.cpp`): after a reset its plan is stale; bump its epoch like `Survival::_wake` already does.

## 6. How it sits in Ore Engine
- New `engine/game/progress.cpp/.h`: `Placed`, `Progress`, `reset(cause)`, load/save JSON at `user_file("progress/<record>.json")` (next to `levels.json`, which already holds the Continue chain) with write_atomic (already used for levels.json).
- `Game::_creatures` (game.cpp) places creatures from level items: give each a `placed` id, skip DEAD ones, and move birth into a budgeted spawner run from `Game::physics` (60 Hz). Creature death (`Mobs::hurt` / the fixed-level creature) sets DEAD; items with `"keep": true` (bosses, keys) set KEEP.
- Checkpoints as level items (`"kind": "checkpoint"`, the review's `checkpoint_flag` model): touching one sets `_safe`-like state but from the item's pose; `physics`' fall-out branch (`player.position = _safe + ...`) becomes `respawn_at(checkpoint)` which also resets the follow camera.
- Sandbox: `Survival::_wake` already respawns at bed/home; resting at a bed (`Survival::sleep`) becomes the Rest cause: heal, refill healing charges, `reset(Rest)` for placed creatures, save. Ring-spawned wild creatures are not placed and need no record.
- Doors/levers: `flags` bits named in the record; `sandbox_world.cpp` save already stores blocks, so only fixed levels need the flag file.

## 7. Test idea
`--sim checks` addition (fixed level with 3 placed creatures, one marked keep, a checkpoint, a door flag):
- Kill creature A and the keep creature B, open the door; walk 60 m away and back: A and B absent, C present (despawn did not kill it), door open. PASS.
- Die: within 1 s the player is at the checkpoint pose (pos error < 0.05 m, yaw error < 1 deg) and the camera within 10 m; A is back, B stays dead, the door stays open.
- Rest at the checkpoint: hp == max, A back, B dead; progress file exists and re-loading it in a fresh Game gives the same bits.
- Kill the process during save (simulate by writing a truncated temp file): loading still gives the previous good progress.
- No creature born within 8 m of the player in the 2 s after a respawn.
