# Breakdown: Doom (1993, single-player campaign; the Ultimate Doom 4-episode version where it differs)

Facts come from the original published source code (the monster table, the attack, pickup, weapon and collision code, read on GitHub), a general encyclopedia page and search listings; the community Doom wiki refused automated reads (403), so wiki-only facts are marked "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`. Map units below are the engine's own units (the player is 16 wide and 56 tall, steps up to 24); one tic is 1/35 s.

## 1. Core idea

A fast first-person shooter in small, hand-built maze-like bases. You run, never jump, and strafe round slow projectiles while a crowd of hand-placed monsters wakes by sight and sound. The loop: shoot your way to a coloured key, open the matching door, find the exit switch; ammo and health are always a little short, so weapon choice matters. Monsters hurt each other when a stray shot hits a different kind. What cannot be removed: the quick run speed with strafing, the weapon ladder from pistol to a huge energy gun, hand-placed monsters with distinct attack patterns (hitscan, fireball, charge, bite), key-and-door progress, explosive splash (rockets, barrels), and short levels with a kills / items / secrets score at the end.

## 2. Mechanics

Weapon numbers come from the source (damage per hit; shots per second = 35 / tics in the fire cycle).

**Camera and view**
1. **First-person view, no looking up or down**: eye at about 41 units; the shot aims up and down by itself at whatever is under the crosshair line. Turn with keys or mouse.
2. **Status bar and face**: a bar along the bottom with health %, armour %, current ammo, all four ammo counts and caps, owned weapons, three key slots and a face that shows damage and the last hit's direction (memory).
3. **Automap**: a line map of the level you have seen; a map pickup shows the rest (memory).

**Movement**
4. **Run, walk and strafe**: running is the default speed pair "walk 25 / run 50" forward and 24 / 40 sideways in input units (verified: movement tables in the source); strafing and turning are separate keys.
5. **No jump, no crouch, no fall damage**: height is only stairs and lifts; you step up at most 24 units and cross gaps by walking (verified: step limit 24 in the movement code).
6. **Use button**: opens doors, flips switches, calls lifts; reaches 64 units (verified: USERANGE in the source).
7. **Teleporters**: a floor line moves you to a pad; anything standing there is killed outright (telefrag, 10000 damage) when a player lands on it (verified: the stomp code has no exception for a player occupant; a monster teleporting onto an occupied pad is blocked instead, except on map 30).

**Combat**
8. **Fist and berserk**: fist hit 2-20 (even values), times 10 under berserk (20-200); cycle 22 tics, about 1.6 hits a second.
9. **Chainsaw**: 2-20 per hit, about 4.4 swing cycles a second, two hit checks each; pulls you to the target (memory); does not push the target.
10. **Pistol**: 1 shot per 19 tics (about 1.8/s); each bullet does 5, 10 or 15; the first shot of a held-down series is dead accurate, later ones spread.
11. **Shotgun**: 7 pellets of 5/10/15 each, 1 shell, 44 tics a shot (0.8/s).
12. **Chaingun**: 8 tics per 2 bullets listed (about 8.75/s), 1 bullet each, same 5/10/15 damage, first shot accurate.
13. **Rocket launcher**: projectile at 20 units a tic; direct hit 20 x (1..8) = 20-160 and a blast of up to 128 falling off with distance from the edge of the target (verified); 1 rocket, 20 tics a shot (1.75/s); hurts you too; the two biggest bosses are immune to blast.
14. **Plasma rifle**: projectile at 25 units a tic, 5 x (1..8) = 5-40, 1 cell a shot; source states give a 23-tic cycle (about 1.5/s), which looks too slow for how the weapon is known to feel (it is one of the fastest guns), so the true rate is unsure (see section 10).
15. **BFG**: 40 cells a shot, 60 tics a cycle; ball at 25 units a tic doing 100 x (1..8) = 100-800 on direct hit, then on explosion 40 invisible rays over a 90 degree fan from the player, each hit doing 15 rolls of 1-8 (15-120, average about 68) to anything in line of sight (verified).
16. **Weapon pickups**: an found weapon gives 2 clip loads of its ammo, a monster's dropped weapon gives 1 (verified).
17. **Ammo kinds and caps**: caps bullets 200, shells 50, cells 300, rockets 50; a backpack doubles every cap and adds one load of each; one pickup load is 10 bullets, 4 shells, 20 cells or 1 rocket, and a box is 5 loads; the two extreme skill levels easiest and Nightmare double every ammo pickup (verified).
18. **Splash and barrels**: a barrel has 20 health and when killed explodes with blast 128; it chains to neighbouring barrels and monsters; a blast hurts the shooter too, nothing behind a wall (needs line of sight) (verified).
19. **Armour**: green gives 100 points absorbing a third of each hit, blue gives 200 absorbing half; refused if you already have as much; small helmet bonus +1 up to 200 (verified).
20. **Health**: start at 100; small pickup +10, large +25, bonus flask +1 (cap 200), sphere +100 (cap 200), a pack that sets health to 100 and gives the fist; ordinary cap 100 (verified except cap 100 which is from memory).
21. **Timed powerups**: invulnerability 30 s, invisibility 60 s (monsters aim worse), light-amp goggles 120 s, radiation suit 60 s (verified from the tic constants); map, berserk have no timer.
22. **Damage floors and lighting**: acid or lava sectors hurt every second or so (5, 10 or 20 per hit, memory); flickering, strobing and dark sectors are set per sector (memory).
23. **Pain and flinch**: each monster has a chance (out of 256) that a hit stops its attack and makes it flinch; low numbers mean it rarely flinches (table in section 5).
24. **Monster wake and noise**: a gunshot spreads sound through connected sectors and wakes every monster that can hear; closed doors stop it, and lines marked sound-block cut it after one more sector; some monsters are marked "ambush" and wait for sight, not sound; monsters see only a front half-circle (verified).
25. **Infighting**: a monster hit by another kind's attack turns on it, unless the attacker is of its own species (a knight and a baron count as one); then it keeps that grudge for a while (verified in outline; the grudge length is from memory).
26. **Monster attack timing**: after one attack it skips a chance to attack once; it fires a missile with probability about (256 - distance)/256 so near monsters fire often; faster and more aggressive on the hardest level (verified).

**Level logic**
27. **Keys and doors**: three colours, each a card or a skull (six items, either one opens its colour's door); doors are walked up to and used; some open by walking over a line (memory for the exact set).
28. **Switches, lifts, crushers, stairs that rise**: lines or switches trigger a numbered group of sectors to move, open, lower or crush; used for secrets, traps (monsters released when you take an item) and exits.
29. **Secrets**: hidden rooms and items counted separately for the end screen.
30. **Level exit, boss-death triggers and secret exits**: an exit switch ends the map; on the last map of an episode killing the boss (two barons, the cyborg, the spider) opens the exit (verified); four hidden extra maps are reached by a secret exit (section 4).
31. **Intermission screen**: kills %, items %, secrets %, time against a par time (memory for the par values).
32. **Difficulty**: five levels; the two easiest halve the damage you take (verified for the easiest) and double ammo pickups; the hardest makes monsters fast and bring back (respawn) (memory); each placed monster carries flags saying which levels it appears on.
33. **Death**: at 0 health you lose the level; load a save or restart the level with just the pistol and 50 bullets (memory).
34. **Saving**: save to a slot at any time from a menu, load later (memory).
35. **Pickups on monsters**: a dead soldier drops a clip, a shotgun guy drops a shotgun, the machine-gun soldier drops a chaingun (verified).

Out of scope: deathmatch and 2-4 player co-op (see section 3), cheats, demo recording.

## 3. Themes and features

- **Tone**: loud, grimy industrial-base-to-hell horror in a violent comic style; no dialogue, a few text screens between episodes; a loud metal-flavoured music loop per level.
- **Three settings**: a military research base on a moon, a second base that falls apart over a red landscape, and a hell with bone and flesh walls; the extra episode is a darker mix of both.
- **Look**: low-detail textured walls and flat sprites with eight turning angles; strong colour per area; flat-lit sectors with flicker. Our PS1 renderer already matches the era's feel.
- **Modes**: five difficulty levels; deathmatch and co-op over a network exist but are left out. If wanted later, bots would take every other player's place: roam, grab the best weapon, strafe fireballs, retreat to health when low.
- **Level scoring**: kills, items and secrets as percentages and a time against a par.
- **Cheat codes**: left out.

## 4. Level layout and count

**Count** (Ultimate Doom, verified by search listings and encyclopedia): 4 episodes of 9 maps = 36 maps, 27 of them in the first three episodes (3 x 9, 8 main maps + 1 secret map each); the first-three-episode game is the 1993 version, the fourth episode came in 1995. Four secret maps, one per episode, each reached by a hidden exit from one named earlier map. The last main map of each episode is a boss map. Typical map: a few hundred to a couple of thousand units across, 30-150 placed monsters (memory), 1-3 key colours, 1-3 secrets.

**Boss maps (verified from the boss-death code)**: episode 1 final map has two barons (killing both lowers a floor to the exit); episode 2 final map has a cyborg; episode 3 has a spider boss; episode 4 uses the cyborg on map 6 (opens a door) and the spider on map 8 (lowers the floor).

**Layout style and rules (style only, no copy of any map):**
- **One tight base, not a world**: a handful of rooms joined by corridors, doors and lifts; you loop back through the start region several times; monsters are placed per room by the designer.
- **Key-gated loops**: a coloured door shown early, its key found at the far end, a one-way shortcut back; the three colours often make three sub-quests per map.
- **Traps on pickups**: lifting a key or item lowers a wall and releases a wave; a "closet" of monsters waiting behind a moving wall.
- **Height without stacking**: platforms, stairs and lifts at different heights, but never one room above another (verified from the encyclopedia: areas cannot stack).
- **Secrets**: moving walls, lifts and sector changes hide an item room; pointing at odd textures is the hint.
- **Hazard pits**: slime or lava pools with a safe edge, a suit or a bridge.
- **Pacing**: a quiet start with a pistol and a few weak soldiers, the first big gun in map 2-3, boss at map 8, secret map optional.
- **Run length**: about 10-30 minutes a map for a first visit (memory), a whole episode 1-2 hours, all 27 maps 6-10 hours.

**Units in play order** (the original's own units, episode 1 then the next episodes; kinds of place only, no map copied; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Map 1: a small sci-fi base, hangar and courtyard with a slime pool | small, about 10 rooms (memory) | about 5-10 minutes (memory) | fist, pistol, shotgun; former-human soldiers (pistol and shotgun kinds), the fireball thrower; doors, a lift, damaging slime floor, an exit switch, 1-3 secrets |
| 2 | Map 2: a reactor plant, larger, first key door | medium | about 10-15 minutes (memory) | first coloured key and keyed door, the charging melee demon, chaingun, chainsaw (memory), barrels |
| 3 | Map 3: a chemical refinery with slime channels | medium | about 10-15 minutes (memory) | the near-invisible charging demon (memory), two key colours, the hidden exit to the secret map (memory) |
| 4-7 | Maps 4-7: control rooms, labs, processing halls, computer rooms | medium to large | about 10-20 minutes each (memory) | rocket launcher (memory), traps that open monster closets on picking up an item, the flying skull (memory), three key colours, radiation suit and armour |
| 8 | Map 8: boss arena | small | about 5-10 minutes (memory) | two heavy horned bosses; killing both lowers the floor to the end of the episode |
| 9 | Secret map: a military base reached from map 3's hidden exit | medium | about 10-15 minutes (memory) | optional; more of the same monsters, extra ammo |
| 10-18 | Episode 2: a corrupted moon base drifting toward hell | as episode 1 | 1-2 hours for the set | the flying gas-bag, plasma rifle (memory), teleporters, the cyborg boss on its last map |
| 19-27 | Episode 3: hell itself, lava and flesh | as episode 1 | 1-2 hours for the set | lava and hell floors, the BFG (memory), the spider boss on its last map |
| 28-36 | Episode 4 (1995 edition): hard mixed maps | as episode 1 | 1.5-2 hours for the set | harder monster mixes; both bosses again (maps 6 and 8) |

**Unit 1 for our build**: map 1, a small sci-fi base (hangar, courtyard, slime pool), about 10 rooms, 5-10 minutes; no key door yet (keys start in unit 2).

**Scaled for our TV game (suggestion)**: 3 episode-like sets of 4 short block maps (12 maps) plus 1 secret map each, one boss map as the last map of each set; each map 15-40 monsters, 1-2 key colours, 1 secret; one run of the whole thing about 1.5-2 hours by the auto-player.

picture wanted: a plan sketch showing the loop-and-key style (start room, coloured doors, shortcut arrow back to start), drawn in our own style, for the level-building agent.

## 5. Everything with AI

Health/damage classes use the source numbers; damage is the player-facing damage on a 100-health scale. Our scale: 20 health points, so multiply by 0.2 and round up (a 3-15 hit becomes 1-3). Speeds are source `speed` values (zombie type 8 is the baseline; ratios carry over). "Melee" is when the player is close; "ranged" is beyond.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Zombieman (former human) | 20 health (a pistol takes 2-4 bullets), speed 8, flinch chance 200/256; hitscan, one bullet, 3-15; wakes by sight or sound; drops a clip; ammo-poor early monster | **Pebble goblin** [`goblin`, hooded green]: small hunched goblin that flicks an instant-hit stone (hitscan); drops a pouch |
| E2 | Shotgun guy | 30 health, speed 8, flinch 170; three hitscan pellets of 3-15 each in one shot (so up to 45 up close); drops a shotgun | **Triple-tosser** [`security_drone`, retinted rust]: hovering lamp-bot that fires three pellets at once; drops its gun |
| E3 | Imp (brown fireball thrower) | 60 health, speed 8, flinch 200; melee clawing 3-24 up close, otherwise a fireball (speed 10 per tic, damage 3-24, 1-8 times 3); also wakes by sound; most common mid-game monster | **Spore flinger** [`mushroom_walker`]: walking toadstool that lobs glowing spore balls (same speeds) and bonks up close |
| E4 | Demon (pink biter) | 150 health, speed 10 (fastest standard walker), flinch 180; melee only, bite 4-40; runs straight at you | **Mire biter** [`sewer_gator`]: low armoured reptile that rushes and snaps, melee only |
| E5 | Spectre (partly invisible demon) | Same as Demon (150 health, speed 10, bite 4-40) but drawn as a flickering shadow shape, hard to see | **Glass biter**: a Mire biter with a near-transparent shimmer tint; needs a see-through shader (new tint, [`sewer_gator`]) |
| E6 | Lost soul (flaming skull) | 100 health, speed 8, flinch 256 (hardly ever flinches); flies; charges at 20 units a tic, hit does 3 x (1-8) = 3-24; keeps charging in loops; wakes by sound; the Pain monster spawns up to 20 (later) | **Ram mine** [`hover_mine`, retinted green]: floating spiked ball that winds up and rams in loops |
| E7 | Cacodemon | 400 health, speed 8, flinch 128; flies; melee bite 10-60; ranged fireball 5-40 (speed 10 per tic; 5 x 1-8); bulky floating | **Bell drifter** [`jellyfish`, retinted violet]: big floating jelly bell that spits a goo ball and slaps in melee |
| E8 | Hell knight | 500 health, speed 8, flinch 50 (rarely); melee 10-80 (10 x 1-8), ranged green bolt 8-64 (speed 15 per tic); large two-legged | **Cliff brute** [`orc_brute`, retinted slate]: huge hunched brute that slams or throws a slug ball; same-species immunity with its taller cousin |
| E9 | Baron of Hell | 1000 health, speed 8, flinch 50; same attacks as a knight (melee 10-80, bolt 8-64); a knight and baron never hurt each other's missiles; the first-episode boss pair | **Rubble king** [`stone_golem`]: slate-grey giant that throws rock-balls and crushes up close |
| E10 | Cyborg demon (big boss) | 4000 health, speed 16 (about twice as quick as a standard walker), flinch 20/256 (almost never); fires a rocket (speed 20 per tic, direct 20-160 plus blast 128, refire chance high: cap 160 so about 37% per check) with no melee; immune to rocket splash; blast knocks the player about; second-episode boss | **Rampart engine** [`mech_walker`]: war machine with a rocket mount, same immunity to blasts |
| E11 | Spider mastermind (big brain boss) | 3000 health, speed 12, flinch 40; wide body (radius 128); fires a burst of 3 hitscan bullets like a chaingun (3-15 each), keeps firing with only 4% chance of stopping; immune to splash; slow to turn; third-episode boss | **Needle crawler** [`scorpion`, scaled x5, retinted brass]: huge scorpion that rakes a fan of instant needles; same immunity to splash |
| E12 | Barrel | 20 health, no movement; explodes with blast 128 chaining; scatters light bursts | **Fuel drum** [`oil_drum`, retinted yellow-grey]: static, same blast |
| E13 | Dormant "ambush" and trap monsters | Marked ambush: wait for sight, not sound; trap closets open when you lift an item; a few come by teleporter flash to a spot beside you | **Placement rules** (not a creature): per-monster flags `ambush`, `wave_trigger`, `teleport_in` on the placed spawn |
| E14 | Other Doom II monsters in the 1993 sequel (skipped) | Not in this game: machine-gun soldier, revenant, mancubus, arachnotron, arch-vile, pain elemental. Left for a sequel breakdown | none now |

Each replacement keeps the original's health class, damage range, speed ratio, wake rule, projectile speed and flinch chance. Doom's own trademark behaviours are flagged in section 10: invisible biters, a fireball thrower in melee-or-ranged mode, boss with splash immunity.

**Allies and other AI**: none in the single-player game. Doom has no merchants, no allies and no animals. In the network modes bots would stand in for players (roam, grab weapons, strafe, retreat on low health), not built now.

## 6. Goals and achievements

- **Goal**: find the exit of every map; kill the boss at the end of each episode; optionally get 100% kills, items and secrets.
- **Win**: the end of an episode (or all of them).
- **Lose**: health 0 (restart the map or load).

**Unit 1 must-complete** (each one a check can tell is done):
- Reach the exit switch of map 1 and press it (the intermission screen shows).
- Pick up the shotgun.
- Kill at least 10 monsters in map 1.
- Find at least one secret in map 1.
- Cross or skirt the slime pool without dying.

Achievement kinds (our words):
1. Finish the first map.
2. Finish an episode.
3. Finish the game on each difficulty.
4. Finish a map with all enemies killed.
5. Find every secret on one map.
6. Find a secret map.
7. Use all three key colours on one map.
8. Beat a boss.
9. Kill a boss without taking damage.
10. Win a map without using the pistol at all.
11. Kill an enemy with a barrel blast.
12. Make two enemies fight each other.
13. Survive after being reduced to 1 health.
14. Finish a map in under its par time.
15. Kill 100 enemies in one map.
16. Use every weapon in one map.
17. Walk away from an exit with 200 health and 200 armour.
18. Beat a map with fists only (berserk).
19. Kill a heavy with the chainsaw.
20. Telefrag something.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "DOOM" and its logo | An original title per game, genre font (record `title`) |
| The marine hero, his helmet face on the status bar | A nameless soldier in one of our people bodies (`h_soldier`); our own face tile on the bar (HUD) |
| Mars bases, Phobos, Deimos, hell, episode and map names ("Knee-Deep in the Dead", "The Shores of Hell", "Inferno", "Thy Flesh Consumed", "Hangar", "Toxin Refinery" etc.) | Our own set and map names written per game |
| All monster names and looks (imp, demon, spectre, lost soul, cacodemon, baron, hell knight, cyberdemon, spider mastermind, zombieman) | Section 5 replacements |
| Weapon names and looks (pistol with that sprite, shotgun, chaingun, rocket launcher, plasma rifle, "BFG 9000", chainsaw) | Our own held tools with plain names: "sidearm", "scatter-gun", "rattle gun", "rocket tube", "bolt caster", "big caster"; looks from the held-tool builder |
| Item names and looks (stimpack, medikit, soul sphere, megasphere, berserk pack, backpack, blue/green armour looks) | Our items: "small tonic", "large tonic", "bright orb", "lantern orb" etc.; models `potion_bottle`, `medkit`, `shield_orb`, `heart` |
| Key names and looks (red, blue, yellow keycards and skulls) | Our own: "rivet key" tokens in three colours (shape differs: round key discs not cards) (`key`) |
| The marine's grin face, "I'm too young to die", "Hey, not too rough", "Hurt me plenty", "Ultra-violence", "Nightmare!" | Our own skill names |
| The exact layouts of the first-episode maps and the boss rooms | Our own maps (section 4 style only) |
| Music (E1M1 and every track) and sound effects (monster roars, the door open sound) | `music_title`/`music_walk` and project sounds |
| Cheat codes and the "IDDQD" family | None |
| Intermission screen look and the "kills / items / secrets" panel look | Our own panel with our words and layout |
| Story text screens (the Phobos disaster, the demon invasion, "doomed" ending) | Our own short text screens |
| Status bar layout (arms box, face, big red numbers) | Our own bar layout and numbers |

**Not-allowed list for a building agent**: no brown horned imp, no pink bull demon, no one-eyed floating red ball, no horned green-pink giant, no cyborg with a rocket arm, no spider with a brain on legs, no cyan "BFG" green ball and blast look, no keycard-and-skull-key look, no green marine face on the bar, no copy of any named map, no original music or sound, no original item or weapon sprite, no marine in green armour with a white helmet. Report each one to the owner with the replacement and where it lives.

## 8. Match against what we already have

**Base it would run on**: the block sandbox (`engine/game/creatures.cpp`, `survival.cpp`, `sandbox.cpp`, first person, voxel levels built in the level editor's block mode, stage 5c). It has first-person combat, creatures with chase / ranged / windup attacks and a `bow`; levels would be hand-built block levels with doors and keys. The walking sim has fixed levels and a `next` chain but no combat. Anything in the walking sim only (level chain, goal) counts as 50 at most for this game.

### Mechanics

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 First-person view | `game.cpp look`, hand model, pitch limit +-80 | 80 | Autoaim vertical option and a "no mouse-look" lock are data/small |
| 2 Status bar and face | sandbox HUD hearts, pips, hotbar (`hud.cpp sandbox_ui`) | 45 | Number bar with ammo and a face tile; new draw code |
| 3 Automap | compass and place name only | 5 | A top-down line map from visited cells |
| 4 Run, walk, strafe | sandbox mover 4.3 m/s, WASD | 80 | Speed numbers only |
| 5 No jump, no crouch, no fall damage | sandbox jump and fall damage | 70 | Set jump 0 and turn fall damage off in data for this record |
| 6 Use button | `sandbox.cpp use_press`, `toggle_door` (doors, chests, levers) | 65 | Add switches and lifts as use targets |
| 7 Teleporters | realm gateway travel, creature `teleport` puff | 35 | Pad to pad within one level |
| 8 Fist and berserk | `attack` melee, hand dmg 1 | 50 | Add berserk multiplier and a faster hit |
| 9 Chainsaw | melee loop at 0.45 s per hit | 40 | Fast repeated hit with no gap, pulls to target |
| 10 Pistol | bow draw-and-release only; no instant-hit gun | 35 | Instant hit with first-shot accuracy and spread |
| 11 Shotgun | none | 20 | Seven rays in a cone |
| 12 Chaingun | none | 20 | Held fire at 8.75/s |
| 13 Rocket launcher | burst arrow (6 dmg radius 3 m) | 40 | A projectile with splash that also hurts the user; boss immunity flag |
| 14 Plasma rifle | bow bolt on an arc | 35 | Fast straight energy ball |
| 15 BFG | none | 15 | Charge, ball, then a fan of rays |
| 16 Weapon pickups with ammo | items with `uses`, pickups | 50 | Ammo-per-weapon pickup data |
| 17 Ammo kinds and caps | arrow count only (stack 64) | 30 | Four ammo counters with caps and backpack doubling |
| 18 Splash and barrels | `area` attack shape, `breaks_blocks`, boomer blast | 70 | A static creature with an area death blast; chain reaction needs a hook |
| 19 Armour | one suit, 4% per point, wear (`survival.cpp hurt`) | 60 | Change to a fixed fraction (a third or a half) and points that drain |
| 20 Health and caps | 20 health, hunger heal, `heart` pickups | 65 | Scale to 100; small/large/bonus/sphere pickups as data |
| 21 Timed powerups | none timed | 20 | Timer buffs: invulnerable, invisible, light, suit |
| 22 Damage floors and lighting | lava `harms` 3 per 0.6 s; light level and torches | 60 | A harm number per block kind; flicker is new |
| 23 Pain and flinch chance | flinch pose on any hit (no chance) | 40 | A flinch chance per kind that interrupts a windup |
| 24 Monster wake by sound | notices within 16 m through walls, no sound alert | 35 | Sound flood fill from a shot; ambush flag |
| 25 Infighting | creatures target the player only; bolts hurt the player only | 5 | Missiles hurt other kinds; retarget the attacker |
| 26 Monster attack timing | `attacks` data with `every`, `windup`, `range` | 70 | Skip-one-attack rule and distance-chance are new |
| 27 Keys and doors | key items open a realm gate (`opens`); doors have no locks | 40 | Key colour on a door block; three colours |
| 28 Switches, lifts, crushers | none (`moving-platforms` not done) | 5 | Sector-style movers: lift, door, floor lowering; triggers |
| 29 Secrets | `secret_found` sound; stat counters | 25 | A hidden-wall block and a secret counter |
| 30 Exit, boss-death triggers, secret exits | level goal and `next` (walking sim only) | 40 | Exit switch in the block world; boss death opens a way |
| 31 Intermission screen | stats per kind; achievements | 25 | Kills / items / secrets / time panel |
| 32 Difficulty levels | `creatures` toggles per record (`hostile: none`) | 15 | Skill flag per spawn and damage/ammo multipliers |
| 33 Death and restart | KNOCKED OUT, wake at bed with bundle | 55 | Change to restart the map with just the pistol; one flag |
| 34 Saving | one JSON save every 60 s and on leave | 60 | Quick-save at any time; per-level |
| 35 Monster drops | `drops` [item, min, max, chance] | 85 | Data only: clip, shotgun, chaingun |

### AI things

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Pebble goblin (hitscan soldier) | `ranged` with bolts (16 m/s, drop 4 m/s2) | 65 | Hitscan = instant bolt and 3-15 scale; model `goblin` exists |
| E2 Triple-tosser (3 pellets) | `ranged` single bolt | 55 | Three bolts per shot as a fan; `security_drone` exists |
| E3 Spore flinger (melee or fireball) | `attacks` data with target and ranged shapes | 75 | Data entry per range; `mushroom_walker` exists |
| E4 Mire biter (fast melee) | `hostile` fast + `damage` | 85 | Data only; `sewer_gator` exists |
| E5 Glass biter (translucent) | `hostile` + model tint | 45 | Needs a see-through look on a creature |
| E6 Ram mine (flying charge) | `hostile` fast, flyer motion set only the dragon | 30 | Flying creature that charges and loops |
| E7 Bell drifter (flier, spit and bite) | `ranged` + `jellyfish` flyer set | 35 | Flying movement for a non-dragon |
| E8 Cliff brute (melee or bolt, heavy) | `boss` slam + `ranged` | 70 | Data plus two attack ranges; same-species immunity flag |
| E9 Rubble king (heavy, bolts) | same | 70 | Same as E8 |
| E10 Rampart engine (rocket boss) | `boss` `volley`/`slam`; splash immunity absent | 55 | Rocket projectile with splash; blast immunity flag |
| E11 Needle crawler (instant burst boss) | `boss` volley | 45 | Hitscan burst with a small stop chance; splash immunity |
| E12 Fuel drum (explosive prop) | `area` attack on death, boomer | 65 | A static creature; chain blast |
| E13 Placement rules (ambush, wave, teleport-in) | spawn pool only (no placed spawns) | 15 | A placed-spawn list in the level with flags |

### Features and layout

| Item | Closest we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Hand-built block levels | level editor block mode (fill box, place block, spawn point), undo | 60 | Add a monster / key / exit placement tool |
| F2 Key-gated loop style | none (door blocks without locks) | 25 | Coloured key doors and shortcuts |
| F3 Episode and map chain | `next` chain with `levels.json` (walking sim) | 40 | Move onto the block base; secret-exit branch |
| F4 Boss maps | boss bar within 40 m | 40 | A boss room and a boss-death trigger |
| F5 Height without stacking, stairs, lifts | stairs and slabs in blocks; no lifts | 45 | Lifts are mechanic 28 |
| F6 Hazard pits (slime) | lava blocks, `melt` texture | 70 | Re-tint; harm number |
| F7 Wave traps on pickups | none | 10 | Trigger volumes on pickup |
| F8 Look and feel (flat lit, low detail) | PS1 renderer, fog, no shadows | 85 | Matches; no changes beyond sprite-like monsters (we use models) |
| F9 Sound and music | 54 sounds, two music loops | 55 | A loop per map; alert sounds exist |
| F10 Status bar and numbers | sandbox HUD | 45 | Same row as 2 |
| F11 Auto-player | sandbox bot (fights, eats, crafts) | 45 | Needs key, door, exit, ammo and secret handling |
| F12 Difficulty and score sheets | none | 15 | Same as 31 and 32 |

**Counts**: mechanics 35 + AI 13 + features 12 = 60 rows. At 80 or more: mechanics 3 (rows 1, 4, 35), AI 1 (E4), features 1 (F8) = 5 of 60 (8%).

## 9. To build (everything under 80)

**Code**
1. **Instant-hit and projectile weapon set** with ammo kinds, caps and a weapon ladder (rows 10-17, 20; E1, E2, E11). Pistol, shotgun, chaingun, rocket, plasma, big caster; hitscan with first-shot accuracy; one ammo counter per type; the biggest single block of the game.
2. **Placed monsters in fixed levels with flags** (E13, F1; lifts rows 24, 25, 26): spawn list per map with skill, ambush and wave tags; wake by sound flood; same-species immunity and infighting (rows 24, 25).
3. **Keys, switches, lifts and exits** (rows 6, 7, 27, 28, 30; F2, F3, F4): coloured key doors, use-switches, sector-style movers, boss-death trigger.
4. **Flying and charging creatures** (E6, E7): flyers other than the dragon, a charge-and-loop move.
5. **Splash and blast rules** (rows 13, 18; E10, E11, E12): projectile splash that hurts the user, blast-immune bosses, chaining drums.
6. **Armour fraction, powerup timers, flinch chance, difficulty multipliers** (rows 19, 21, 23, 32, 33).
7. **Status bar, automap, intermission** (rows 2, 3, 31; F10, F12).
8. **Auto-player support** for keys, doors, exits (F11).

**Model / art**
1. Retints: `goblin`, `security_drone`, `mushroom_walker`, `sewer_gator`, `hover_mine`, `jellyfish`, `orc_brute`, `stone_golem`, `mech_walker`, `scorpion` (scaled), `oil_drum` for the section 5 table.
2. A see-through "glass biter" tint (E5).
3. Three key disc models and a face tile for the bar (new, coloured round discs; a wide round face).
4. A few lift and switch props (`lever`, `pressure_plate` exist).
picture wanted: a status bar layout sketch in our style with face tile, three key slots and ammo counts.

## 10. Not verified

- **Looked up**: original published source code on GitHub (monster table, attack formulas and ranges, pickup values, move input tables, use range, telefrag code, weapon ammo costs and tic cycles, collision and splash rules, boss-death rules, powerup durations); a general encyclopedia page (episodes, weapons list, difficulty count, release, 2.5D facts); search listings for the level counts, secret exits and boss-map names. The community Doom wiki (doomwiki.org) and a Fandom wiki refused automated reads (403 / 402), so wiki-only figures are from memory.
- **Still from memory (not verified)**: par times, per-level monster counts, damaging floor numbers, the Nightmare respawn and speed rules, saving details, intermission layout, difficulty names, health cap 100, whether a map's level has the exact key set, the plasma rifle's true rate, the exact grudge length of infighting.
- **Plasma doubt**: the weapon-state reading gave a 23-tic cycle (about 1.5 shots a second) that does not match how the gun plays; the numbers in row 14 are marked unsure.
- **Conflict**: one search listing gave different names and entry points for the secret maps (a different listing, likely another version); we trust the one that agreed with the other sources: secret exits from the 3rd, 5th, 6th and 2nd maps of the four episodes.
- **Trademark behaviours for the owner to decide**: invisible (shadow) biters, a flying skull that charges, a splash-immune boss pair, the boss-brain cube spawner of the sequel (not used).
- **Read in our project**: `library/titles/WHAT_WE_HAVE.md` and template only; no code opened.
- **Scale rule**: our health is 20, Doom's 100; multiply damage by 0.2 and round up; map units to metres is not fixed (a block is 1 m; Doom's 56-unit-tall player becomes 1.8 m, so one block ≈ 31 units).
- **Deepen pass (30 Nov 2026)**: added the section 4 unit table (36 maps in play order by kind of place) and the unit 1 must-complete list. Which map first gives the chainsaw, the rocket launcher, the plasma rifle and the BFG, the near-invisible demon's and flying skull's first maps, room counts and every per-map minute figure are from memory (marked); a search found no map-by-map weapon list (DoomWiki refuses automated reads). Counts (4 x 9 maps, one secret map per episode, boss maps) were already sourced above; that the secret exit of episode 1 is on map 3 is from memory.
