# Tasks for the owner

Updated 14 Dec 2026. Three parts: things only you can do, things left out because they copy one specific game (each with the nearest thing built instead), and things you made or changed by hand.

## A. Only you can do these

- [ ] **Set the API key.** Paste it into `library/claude_key.txt` (git-ignored, read when the app starts) or set `ANTHROPIC_API_KEY` on the PC yourself (I never see or type it). Until then no live Claude call has ever been tested.
- [ ] **Play the block sandbox by hand** for ten minutes (type `minecraft` in the game box, numpad `+` to take over, numpad `-` for game only). Nothing has been played by a real hand yet. Check: mouse look, mining speed, the bag and chest screens, doors, sleeping in a bed.
- [ ] **Play the walking sim by hand** (mouse look, `+` to free the mouse).
- [ ] **Approve or reject new models** when I send a wanted list (dragon, bed, woolly animal, underworld creatures).
- [ ] **Tallerman:** add `"angered_by": ["hit", "looked_at"],` to `tallerman` if wanted.
- [ ] **Decide on the open pieces:** keyword engine for the room box (the streamer and game boxes are done); the open gear requests (`python tools/gear_requests.py`); live commentary (runs only with Ask Claude on, `tools/claude_talk.py`).

## B. Left out because it copies one game: you would do these yourself

The data files below are where you would change things.

| # | Left out | Nearest thing I can build | Where you would change it |
|---|---|---|---|
| 1 | Creature that sneaks up and explodes, destroying blocks | A creature that charges and knocks you back, or one that bursts into a harmless slowing cloud | `game/sandbox/creatures.json` on any creature: "attacks": [{"shape": "area", "radius": 3, "damage": 6, "windup": 1.5, "breaks_blocks": true, "self_destruct": true}] (abilities you can switch on: game.md "Creature abilities") |
| 2 | Tall dark creature that teleports and carries blocks | A fast stalker that only moves while you look away | `game/sandbox/creatures.json` on any creature: "teleport": {"range": 8, "cooldown": 4, "when": ["hit", "looked_at"]}, "carry": true, "takes_blocks": true, "takes": ["dirt", "grass"] (game.md "Creature abilities") Built by the owner: `game/sandbox/creatures.json` key `tallerman` (blocky_human, teleport, carry). |
| 3 | Spider that climbs walls | Built: the dusk beetle climbs walls and roofs (owner's request, 25 Nov 2026); it still hops and leaves at dawn | `game/sandbox/creatures.json` `giant_beetle` "climb": true, or on any creature (game.md "Creature abilities") |
| 4 | That game's exact block and item textures | Our own PS1-style textures (built; lava, slag, wheat, door, ladder and glass made 26 Nov 2026: `melt`, `slag`, `wheat_0..3`, `door`, `ladder`, `glass` in `tools/make_textures.py` `BLOCK_SET`) | `game/sandbox/blocks.json`, `assets/textures/` |
| 5 | Dark-glass rectangular portal with purple swirl, lit by fire | Built (stage 4): the Kilnlands gateway is an arch of copper blocks round a 1 x 3 opening, woken by a kiln lamp; the Hollow Steppe gateway is a 3 x 3 plate of ember blocks with a 2-high veil on its middle, woken by a steppe sigil; amber and pale-teal veils | `game/sandbox/realms.json` realms.kiln.gate / realms.steppe.gate (shape, frame, key, veil); `game/sandbox/blocks.json` copper_block, ember_block, kiln_veil, steppe_veil (tex, c) |
| 6 | Dark-red rock underworld with that game's fortress, fire-rod shooters, pig people, floating fireball ghosts | Built (stage 4): the Kilnlands, a cavern of grey-umber slag over still lava (melt) with amber glowshards on the ceiling; no structures; slag crawlers, kiln hounds (packs) and kiln maws (neutral), all melee | `game/sandbox/realms.json` realms.kiln (floor, ceiling, lava, ground, stone, glow, ores, sky, ambient, fog, light); `game/sandbox/blocks.json` slag, ash_soil, melt, glowshard, ember_ore; `game/sandbox/creatures.json` voidling_small, shadow_hound, lamplight |
| 7 | Fire rods, powder and eye keys; the buried stronghold with the 12-slot frame | Built (stage 4): kiln lamp (crystal, copper ingots, a torch) and steppe sigil (ember shards from the Kilnlands, crystal, iron); gateways built by hand anywhere | `game/sandbox/recipes.json` kiln_lamp, steppe_sigil, copper_block, ember_block; `game/sandbox/items.json` kiln_lamp, steppe_sigil, ember_shard (opens) |
| 8 | Pale floating islands in a void with dark pillars and healing crystals | Built (stage 4): the Hollow Steppe, a low dark-slate plain with grey dust under a deep-blue sky; three glowing bell stones on the ground (ringing one calls the dragon down to rest; nothing heals it) | `game/sandbox/realms.json` realms.steppe (base, amp, ground, stone, sky, ambient, fog, light, bells); `game/sandbox/blocks.json` slate, dust, bell_stone |
| 9 | Black dragon with purple eyes and its exact fight | Built: "the ashwing", the dragon_red model (amber eyes; black by default, red kept as tints_red): circles the middle, a fan of embers, a dive; in the air a hit does 30%; a rung bell brings it down beside the bell for 8 s; drops wingscales (scale armour); a way home opens | `game/sandbox/creatures.json` key `dragon_red` (called, health, speed, scale, h, r, circle, land_time, land_offset, jaw_time, air_damage, attacks, drops, xp); colours: `assets/enemies/dragon_red/dragon_red.json` `parts` (default) and `tints_red`; recipes.json scale_armour |
| 10 | 8-to-1 distance between dimensions | Built (stage 4): through the veil to the realm's middle; the way back puts you where you entered (no scaling) | `engine/game/realms.cpp` travel (return_at, saved as "return_at"); realms.json realms.*.x (where each realm lies) |
| 11 | That game's names, title, logo and font | The typed prompt as the loading title (built), our own names for everything else | record `title`; names in the json files |
| 12 | That game's music and sounds | Our own synthesised sounds (built) | `assets/sounds/`, `tools/make_sounds.py` |
| 13 | The default player skin of that game | Any streamer preset as the player (built) | streamer box |

## C. Made or changed by the owner: the owner's version wins

Write one line here when you make or change something by hand (file, and what it replaces). Every agent brief points here.
Rules for Claude and its agents (owner, 25 Nov 2026):
- The owner's code, level, area or art replaces ours: move it to where ours lived (same folder, name and data keys, so everything stays in one place), wire it in, delete our version, and update docs, index, catalog and memory to describe the owner's version. Say in the report what was replaced.
- **Code is the exception: the better version stays** (owner: "it should just do the more optimal one"). Compare the two on the tests, frame rate and size; keep the one that is correct and faster or simpler, a tie goes to the owner's. Good parts of the other may be merged in. Report which was kept and the numbers. Levels, areas and art: the owner's always wins.
- Never revert it to ours; warn before running a script that would regenerate the file.
- Fixing and tidying it is allowed: bugs, crashes, failing tests, naming, performance, fitting it to the data formats.
- One limit: where the owner's piece copies one specific game, we move it, wire it and fix bugs so it runs, but do not redraw, restyle or extend it, and do not build more pieces in that style (SKILL.md rule 6).

- `game/sandbox/creatures.json` key `boomer` (owner's creature, seen 25 Nov 2026): keep as written.
  - Wired by Claude (25 Nov 2026), nothing else changed: added `"model": "blocky_human"` (a built-in six-box humanoid made in code, now in `engine/game/creatures.cpp`; no model was called boomer, so it never appeared) and `"tint": "#3fae3f"`. The attacks nesting and the `breaks_blocks` spelling were already fixed by the owner. `gun_powder` now exists as an item (items.json, called "gunpowder", a plain material).
- `game/sandbox/creatures.json` key `tallerman` (owner's creature, 25 Nov 2026): keep as written. A dark blocky_human (tint #101010, scale 1.2) that teleports, carries dirt or sand and hits for 4; neutral, night only. Loaded and spawn-tested by Claude, not changed.
- `game/sandbox/creatures.json` key `zombie`, its `drops` (owner, 25 Nov 2026): rotten meat 1-2 and a 5% iron ingot. Claude made `rotten_meat` an item (items.json, food 2), added the optional fourth drop value (chance) the iron ingot uses, and removed one stray `],` after the drops list that stopped the whole file from loading (no other change). An earlier hand version read `["rotten_meat", "iron_ore", 0, 1]`; the loader now reads such an entry as both items 0-1 with a warning.

Colours are the easiest change by hand: most creatures and blocks take a tint from data, with no modelling needed.
