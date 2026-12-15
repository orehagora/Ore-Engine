# Breakdown: Valorant (2020, the five against five bomb mode, single player with nine AI)

Facts came from Wikipedia (rounds, timers, modes, roles, ranks) and web-search summaries of economy, weapon and rule guides; Fandom and other refusing sites were not used.
Numbers are for the current release as the pages describe it; prices and the agent count change by patch, which section 10 notes.
Other players are AI. Compared with `review/counter_strike.md`: see the end of section 2.

## 1. Core idea

Two teams of five play short rounds on one hand-made map with two or three places where a bomb ("the spike") can be planted.
Attackers win a round by planting it and keeping it safe until it goes off, or by killing every defender; defenders win by
killing every attacker, defusing, or running out the 100-second clock. Nobody respawns inside a round, guns kill in a few
shots and one head shot often kills, and credits earned decide what you buy next round. The twist that defines it: every
player picks an **agent**, a character with 4 abilities (two bought each round, one free that recharges, one "ultimate" that
charges by kills and orbs) that smoke, flash, wall off, trap, heal, scout, dash or revive. What cannot be removed: no-respawn
rounds, the plant/defuse objective, money between rounds, tight hitscan gunplay, and agent abilities that shape fights.

## 2. Mechanics

**Camera and view**
- V1 First-person view: eyes at head height; a held gun at bottom right; default field of view about 103 (memory).
- V2 Mouse look: free yaw and pitch; raw input (memory).
- V3 Crosshair and spread: a customisable cross; the gap shows spread while moving and shooting (memory).
- V4 Scope zoom: sniper rifles and some rifles zoom one or two steps; scoped you are slower and less accurate while moving (memory).
- V5 Spectate after death: watch a living team-mate (memory).

**Movement**
- V6 Run: a fixed top speed with each gun slowing it a little (memory: knife about 6.75 m/s, rifles about 5.4 m/s).
- V7 Walk (hold a key): about half speed and silent (memory).
- V8 Crouch: lower body and head; slow; accurate (memory).
- V9 Jump: one jump about 1 m; no double jump except from agent abilities (memory).
- V10 Ladders and ropes: climb with the movement keys; slow and noisy (memory).
- V11 Fall damage: none for ordinary drops (memory); a few agent dashes fly you over gaps.
- V12 Moving inaccuracy: stopping below the weapon's movement threshold restores stationary movement accuracy. Patch 3.0 set the threshold at 27.5% speed. Patch 9.10 records rifle movement penalties of 3° walking and 6° running. The Vandal lists 0.25° standing first-shot spread and 10° added airborne spread. [Riot patch 3.0](https://playvalorant.com/en-us/news/game-updates/valorant-patch-notes-3-0/), [Riot patch 9.10](https://playvalorant.com/en-gb/news/game-updates/valorant-patch-notes-9-10/), [Vandal weapon data](https://wiki.playvalorant.com/en-us/Vandal).
- V13 Agent dashes and jumps: some agents have a dash or a rising lift as an ability (see V28).

**Combat**
- V14 Hitscan shooting: weapon damage depends on hit zone and distance. The Vandal deals 160 head, 40 body and 34 legs within its documented 0–50 m band. Against 150 total health and shields, that is one headshot, four body shots or five leg shots. The Phantom deals 156 to the head out to 20 m and 140 beyond 20 m. Check lethality against the equipped shield at each distance. [Riot rifle comparison](https://playvalorant.com/en-us/news/dev/valorant-data-drop-phantom-vs-vandal/), [Vandal weapon data](https://wiki.playvalorant.com/en-us/Vandal), [Phantom weapon data](https://wiki.playvalorant.com/en-us/Phantom).
- V15 Health and armour: 100 health for every character plus up to 50 shield, so a full shield needs about 150 damage to kill (summary); the shield absorbs part of each hit (light 25, heavy 50: memory).
- V16 Hit zones: head about 2.5x of the base, body 1x, legs 0.85x (memory).
- V17 Recoil pattern: holding fire climbs in a fixed shape per gun; resets after a pause (memory).
- V18 Magazine and reload: each gun has a magazine and reserve; reload about 2-3 s (memory).
- V19 Weapon slots: primary, sidearm, knife, spike (attackers), up to two abilities' worth of items (memory).
- V20 Weapon prices: free start pistol; a hand cannon 800; shotguns 850-1,850; submachine guns about 1,600; rifles 2,050-2,900 (two rifles at 2,900); heavy 3,200 and the big sniper 4,700 (older guides 4,500) (guide summaries; patch-dependent).
- V21 Shooting through walls: thin material lets bullets through with less damage (memory).
- V22 Knife: always carried; a quick run weapon (memory).
- V23 Friendly fire: none (memory; a main difference from the older shooter, see below).

**Economy and buying**
- V24 Credits: the first round of each half gives 800; a round win gives 3,000 each; a loss ladder of 1,900, 2,400 then 2,900 for each loss in a row, reset by a win; a kill pays 200; a plant gives 300 to the attackers (summary); cap 9,000 per player (summary).
- V25 Survival bonus: one guide says a living player of a losing team keeps a flat 1,000 instead of the loss bonus, other sources disagree.
- V26 Buy phase: 30 seconds at the start of a round (summary), in your spawn area only; guns and shields and abilities (memory for the ability prices: 100-400 for basic ones).
- V27 Keeping gear: a survivor keeps guns and shield; dropped guns can be picked up; a team-mate can ask for a gun and be given one (memory).

**Agents and abilities**
- V28 Agent: a character with 4 abilities in a "kit": two basic abilities bought with credits (charges stack), one signature ability that recharges free or by a trigger, and one ultimate. 4 roles: duelists, sentinels, initiators, controllers (Wikipedia); 29 agents in the text and 31 in the table, a count the page itself disagrees on; 5 are free at account creation (Wikipedia).
- V29 Ultimate points: charged by kills, deaths, planting, defusing and orbs on the map; when full, one press uses it; whether it carries between halves is not known (memory).
- V30 Ability kinds, grouped by effect (never listed by agent): a vision-blocking cloud, a blinding flash, a damaging fire or blast, a wall, a trap that reveals or slows, a drone or dart that scouts, a heal or a revive, a dash or a lift, a decoy, a lock-down net (all memory for details).
- V31 Ability limits: each ability needs a cooldown or buy; ability damage and effects can be destroyed or avoided (memory).
- V32 Agent choice: picked before the round; each team may have no duplicate agent (memory).

**Objective**
- V33 The Spike starts on the ground in front of attacker spawn. An attacker can collect it by crossing over it or using the pickup bind. It can be deliberately dropped, also drops when the carrier dies, and can only be recovered by attackers. Ore reserves the opening pickup for its human attacker. [Spike item behavior](https://wiki.playvalorant.com/en-us/Spike).
- V34 Planting: only in a site zone; hold the use button for about 4 s (memory; summary could not confirm); letting go or moving cancels.
- V35 Spike timer: detonates 45 s after planting (Wikipedia; one article says 40 s); it ends the round when it goes off.
- V36 Defusing: hold use on the spike; about 7 s with a "half-defuse" checkpoint at the halfway mark (memory; summary could not confirm).
- V37 Round end rules: attackers win if the spike goes off or all defenders die; defenders win if all attackers die before a plant, if the 100 s clock expires with no plant (Wikipedia), or if the spike is defused.
- V38 Round clock: 100 seconds plus a short freeze (memory).

**Match structure**
- V39 Rounds: first to 13; 12 rounds a half and sides swap (PlayVS rulebook summary); at 12-12 unrated uses a sudden-death round and competitive uses overtime where one team must lead by two (Wikipedia; sources differ).
- V40 Other modes in the same game (not needed, listed to keep them out): quick 5-round-win modes, a 4-round spike rush with random weapons, deathmatches to 40 kills, team deathmatch to 100, an escalation mode (Wikipedia).
- V41 Ranked ladder: Iron to Radiant, three tiers each except top, level 20 required, unlocked after 5 games (Wikipedia).

**UI, sound and information**
- V42 HUD: health and shield, credits, ammo, round clock, scores, abilities bar with charges and ultimate points (memory).
- V43 Minimap: a corner radar of the map showing team-mates and what they see (memory).
- V44 Pings and quick chat; voice lines from agents (memory).
- V45 Positional sound: footsteps (running only), gunfire, reloads and ability sounds are heard in direction (memory).
- V46 Kill feed and scoreboard (memory).
- V47 Anti-cheat: kernel-level software (Wikipedia) — left out.
- V48 Saving: no mid-match save (memory).

**What differs mechanically from `review/counter_strike.md`**
1. Every player has a kit of four abilities: bought charges, a recharging one, an ultimate (CS has only grenades bought as items).
2. Round clock is 100 s and the spike is 45 s (CS2: 1:55 and 40 s); first to 13 in 24 rounds in both, but overtime exists.
3. Economy: 3,000 per win, loss ladder 1,900/2,400/2,900, kill 200 flat, cap 9,000 (CS: 3,250-3,500, five loss steps, kills pay by weapon kind, cap 16,000).
4. No friendly fire and no weapon-kill-reward kinds; shield is a 50-point pool and everyone has 100 health.
5. Plant about 4 s (CS 3.2 s) and defuse about 7 s with a half-defuse save (CS 10 s or 5 s with a kit); no defuse kit to buy.
6. Abilities replace smoke/flash/fire grenades: effects can be cleaned, scouted, destroyed by gunfire.
7. Agent choice (4 roles) and ultimate points are new; CS has no characters.
8. Fall damage is absent; movement has wall/dash abilities for some agents.
9. Gun prices: one dearer rifle (2,900 for two rifles; CS 2,700-3,100 in the same range), a big sniper 4,700 against CS 4,750.

## 3. Themes and features

- **Setting:** near-future, bright, saturated cities and ruins on several continents with a "tech magic" layer; our version is a different world.
- **Tone:** stylish, competitive, banter between agents.
- **World structure:** one map per match; sites with a ground marker.
- **Modes:** the bomb mode is this file's scope; others are listed in V40 and skipped.
- **Single-player shape:** our game is a bot match with a chosen bot level and a map choice; you are one of ten.
- **Teams look different:** attackers and defenders have separate agent look sets.

## 4. Level layout and count

**Count:** several maps in rotation (the exact count is not in the sources read; memory: about 10 in a pool of 8-12); each map has 1 to 3 plant sites (Wikipedia: "1 to 3 per map"); most have two, a few three.
**Layout style:** a closed arena of about 100 x 100 m to 200 x 200 m; attacker spawn at one end, defender spawn nearer the sites; a mid lane linking the sites; each site a yard with boxes and several entrances; chokes before sites; short rotate paths between sites; ropes, ladders and two-level sites; some maps have teleporters or one-way doors (memory).
**Order and gates:** no progression; pick a map; within a match gates are the round clock, the buy phase and the first to 13.
**Match length:** a round 1.5-2.5 min, a match 25-45 min (memory).
**Units in play order** (a new player's path through the original; maps by kind of place only, our names in section 7; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Training range: an indoor shooting hall and a small plant-and-defuse yard | small | about 10-15 minutes (memory) | movement, aim at static and moving targets, the four ability keys, planting and defusing the urn against passive bots |
| 2 | First match map: a city street map, two plant sites, three lanes (mid plus two) | about 100 x 100 m (memory) | short match 12-15 minutes (our scale), full 25-45 minutes (memory) | buy phase and credits, rounds and the half switch, the attack and defence bot squads, the round clock |
| 3 | A desert town map with two teleporter pairs and no mid lane (memory) | about 120 x 120 m (memory) | as unit 2 | teleporters (a rotate shortcut that makes a noise) |
| 4 | A three-site map in a walled hilltop garden (memory) | about 150 x 150 m (memory) | as unit 2 | a third plant site; defenders spread thinner |
| 5 | A vertical city map with climbing ropes and high ledges (memory) | about 120 x 120 m (memory) | as unit 2 | ropes, two-level sites |
| 6+ | Further maps in the pool (8-12 in rotation, memory) | 100-200 m across | as unit 2 | one-way doors, breakable walls, lifts, open long sightlines (memory) |

**Unit 1 for our build**: the training range is unit 0 (a few minutes); the first playable unit is the city street map with two sites, a short match of 12-15 minutes.

**Scaled for our TV game (suggestion):** one map with two sites, rounds to 7 (a short match of 13 rounds max), 12-15 minutes.

picture wanted: a top view of one map shape with three lanes and two sites, in our own style.

## 5. Everything with AI

All nine other players are AI. Every bot is a full player: 100 health, up to 50 shield, the same guns, run speed, credits rules (V24), and an agent picked before the round.

**Our replacement setting (Ember Court):** two crews of small folk fighting over a hill of old lamp furnaces. Attackers: the **Tinderfolk** (imps and goblins with lamp-oil gear) who want to light a **fuse-urn** at one of two furnaces. Defenders: the **Hollowfolk** (hollow armours and bone fighters) who guard the furnaces. They are not human, wear no uniforms, and do not look like the original's agents.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | Duelist agent (self-sufficient, entry fragger) | Pushes first through a choke, uses a dash or flash to enter, takes the first fight, trades kills; holds an ultimate for a clutch | **Tinder imp** [`imp`] and **Hollow knight** [`knight_enemy`, grey]: fast, small, a short dash. |
| P2 | Initiator agent (scouts and flushes) | Scouts with a drone-like ability, flashes or reveals before the team pushes, follows 2-5 m behind the entry | **Tinder goblin** [`goblin`] and **Hollow wisp** [`fire_sprite`, pale]. |
| P3 | Controller agent (smokes) | Drops vision-blocking clouds on chokes before a push or a retake; holds back, leads the timing | **Tinder brute** [`orc_brute`] and **Hollow haunt** [`haunted_armour`]. |
| P4 | Sentinel agent (holds and traps) | Holds one site with traps, a wall and a heal; falls back when outnumbered; calls out what it sees | **Tinder rat-thief** [`rat`, scaled] and **Hollow warden** [`skeleton_warrior`]. |
| P5 | Attacker entry (the one who goes first) | Leads the push through a choke after the team's smoke and flash; checks nearest angles in order; trades | One of P1. |
| P6 | Attacker spike carrier | Carries the spike, stays behind, plants once the site is clear or time is low (about 4 s still), then hides near it to stop a defuse | A Tinder goblin with a **fuse-urn** on its back. |
| P7 | Attacker lurker | Goes alone down the lane the team does not push; walks silently; waits to shoot rotating defenders from behind | A Tinder imp. |
| P8 | Attacker sniper | Buys the big sniper when rich, holds a long line, moves after a shot | A Tinder goblin with a long tube. |
| P9 | Defender site anchor | Stays on a site; holds an angle; uses a trap or wall; falls back; calls out | A Hollow warden. |
| P10 | Defender rotator | Holds mid; rotates to a site on hearing or seeing the attack; goes to the planted spike | A Hollow haunt. |
| P11 | Defender sniper | Holds the longest line | A Hollow knight with a long tube. |
| P12 | Defender defuser | After a plant all living defenders go to the spike; one defuses (about 7 s with a half mark) while others cover; starts only when the clock allows | Any Hollow with the **snuff cup** (a cup that douses the urn). |
| P13 | Bot brain: buying | Looks at its credits and the team's: full buy, save, force, or only a sidearm; buys basic ability charges first; picks the nearest better gun; asks for or drops a gun for a mate | Same on "coin" money. |
| P14 | Bot brain: agent choice | Picks a free agent that fills a missing role; no duplicates | A choice at start. |
| P15 | Bot brain: route and site choice | Attackers pick a plan: rush a site, split, or go slow and take mid; defenders spread over sites and mid; routes from the map's path grid | Same. |
| P16 | Bot brain: ability use | Casts a cloud before pushing a choke, a flash before peeking, a trap on a known lane; uses the ultimate when it is full and a fight is worth it; saves charges when poor | Same abilities as data. |
| P17 | Bot brain: holding angles and cover | Goes to a cover spot with a view of an approach, crouches or walks, waits, peeks corners in a fixed order | Spots marked in map data. |
| P18 | Bot brain: hearing and seeing | Sees an enemy in its field of view; reacts after 0.2-0.6 s by skill (memory); hears footsteps and gunfire within a range, turns, looks or holds; remembers last seen | Same. |
| P19 | Bot brain: aiming | Aims at head or chest with an error that falls with skill; stops moving to shoot; bursts at range, sprays close | Same. |
| P20 | Bot brain: teamwork and morale | Follows a leader, trades kills, retakes a lost site together; more careful after losing | Same. |
| P21 | Bot skill levels | Several levels from easy to hard changing reaction time, aim error, ability use | Four levels of our own words. |
| P22 | Bot danger reaction | Leaves the spike's blast area; hides from ability effects; avoids fire and damage zones | Same. |
| P23 | Practice-range bots (ambient) | Strafe and shoot back (summary); a toy | Left out. |

## 6. Goals and achievements

- **Goal of a match:** your team reaches 13 round wins (or wins overtime). Of a round: V37.
- **Lose:** your team is down 13.

**Unit 1 must-complete** (each one a check can tell is done):
- Win one short match on the first map against the bot team (first to 7 round wins).
- Plant the urn at least once as attacker and defuse it at least once as defender.
- Buy a rifle in a buy phase.
- Down at least 5 bots over the match.
- Use each of the player's ability keys at least once.

Achievement kinds (our words):
1. Win your first round. 2. Win a full match against bots at each level. 3. Win on every map. 4. Plant the urn and see it burst.
5. Defuse with under one second left. 6. Win a round as the last one alive against two or more. 7. Down all five in one round.
8. Win a round with only sidearms. 9. Blind an enemy and down him blind. 10. Use every kind of ability once.
11. Charge an ultimate and use it for a kill. 12. Win the pistol round on both halves. 13. Earn the credit cap.
14. Win a match without losing a round in one half. 15. Win a match from 0-6 down. 16. Win with the knife.
17. Win a round through a wall shot. 18. Win overtime.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, "Radiant" and every rank name | Title "Ember Court" (working); rank names none. |
| Every agent: name, face, voice, backstory, and every ability's name and look (examples I recall: a wind duelist, a dart scout, a light healer, a sky bomber; from memory) | **Tinderfolk** and **Hollowfolk** crews (section 5); ability names our own: "smother cloud", "glare puff", "tripline", "spark wall", "mend wisp", "dash puff". |
| The spike (look and name), its plant tone and countdown beeps | **Fuse-urn**: a clay urn with a burning fuse; plant = standing it up; a rising crackle. |
| Gun names, looks, prices table, recoil patterns | Our own guns by kind: "popper" (free pistol), "slug pistol", "chatter" (SMG), "scatter" (shotgun), "rivet rifle", "nail rifle", "long tube" (big sniper), "drum gun" (heavy); our own prices in the same ranges. |
| Map names, layouts, call-out names, the teleporter and one-way gimmicks (copied by recall: none named here) | Our own maps from section 4 style rules; each a lamp-furnace hill. |
| Shield names "light" and "heavy" (generic; allowed) | Our own "plate" and "lid" for look. |
| Credit symbol and orb shapes | "Coins"; "spark orbs". |
| The ultimate meter's look and sounds | Our own bar and chime. |
| Voice lines and round announcer text | Our own short beeps and words from the stream announcer. |
| The skins, sprays, battle pass, anti-cheat | Left out. |
| Music and sounds | Our own sounds. |

**Not-allowed list for a building agent:** no agent from the original in look or kit, no map layout copy, no named ability, no
gun silhouette, no spike look, no "Radiant" rank art. Report each to the owner with its replacement.

## 8. Match against what we already have

**Base:** only the block sandbox has combat and AI, and it is first person, which fits; but it is a voxel world with no
hitscan, no teams, no credits and no abilities. Scores follow `review/counter_strike.md` for matching rows and add the new
ability and agent rows.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| V1 First-person view | first person | 85 | Set field of view in the record |
| V2 Mouse look | `game.cpp look` | 95 | As is |
| V3 Crosshair and spread | sandbox crosshair | 55 | Gap from spread |
| V4 Scope zoom | none | 5 | Zoom and slow |
| V5 Spectate | none | 5 | Camera on another body |
| V6 Run speed per gun | `mover.speed` | 75 | Multiplier per item |
| V7 Silent walk | none | 30 | Hold key, no steps |
| V8 Crouch | none | 10 | Lower box and eyes |
| V9 Jump | `mover.jump` | 80 | As is |
| V10 Ladders | `_on_ladder` voxel only | 40 | Box ladder |
| V11 No fall damage | fall damage rule | 60 | Turn off per record |
| V12 Moving inaccuracy | none | 0 | Spread from speed |
| V13 Agent dashes | none | 5 | A burst of speed |
| V14 Hitscan gun | `Mobs::pick` ray, `bow.cpp` | 35 | Fire path with no flight |
| V15 Health and shield | hit points and armour | 60 | Scale to 100 and 50 |
| V16 Hit zones | one box per creature | 15 | Split by height |
| V17 Recoil pattern | none | 0 | Per-gun offsets |
| V18 Magazine and reload | bow takes arrows | 20 | Magazine and reload time |
| V19 Weapon slots | hotbar | 55 | Fixed slots |
| V20 Weapon prices | none | 0 | Our prices in items data |
| V21 Shooting through walls | none | 0 | Wall thickness |
| V22 Knife | melee attack | 75 | A knife item |
| V23 No friendly fire | creatures hurt player only | 70 | Team flag |
| V24 Credits ladder | none | 0 | A money record |
| V25 Survival bonus | none | 0 | Rule in the record |
| V26 Buy phase | village trade list | 20 | Timed buy screen |
| V27 Keep gear | pickups, bag | 45 | Carry across rounds |
| V28 Agent kit with 4 abilities | none | 5 | New: ability data per agent |
| V29 Ultimate points | `xp` bar | 20 | Charge by events |
| V30 Ability kinds | burst arrow, `Mobs::_puff` | 20 | Cloud, flash, wall, trap each new |
| V31 Cooldowns | `Bow` draw times | 30 | Recharge timers |
| V32 Agent choice | none | 0 | A pick screen |
| V33 Spike carried | `hold` on creatures | 25 | One special item |
| V34 Planting 4 s in a zone | hold timer | 35 | Zone plus timer |
| V35 Spike timer 45 s | boomer windup, lethal | 45 | Same pattern on an object |
| V36 Defuse with half-defuse | hold timer | 25 | Same timer plus a checkpoint |
| V37 Round end rules | LEVEL CLEAR | 15 | New rules |
| V38 Round clock | day clock | 25 | A countdown |
| V39 Rounds, halves, overtime | none | 5 | A match record |
| V40 Other modes | none | 0 | Left out |
| V41 Rank ladder | none | 0 | Left out |
| V42 HUD | sandbox HUD | 50 | Credits, abilities, clock |
| V43 Minimap | none (no map) | 5 | New |
| V44 Pings and quick chat | none | 5 | New |
| V45 Positional sound | none (no positional audio) | 0 | New |
| V46 Kill feed and scoreboard | none | 5 | New |
| V47 Anti-cheat | none | 0 | Not needed; left out |
| V48 No mid-match save | `sandbox_world.cpp` save | 70 | Turn saving off |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1 Duelist bot | `hostile` + `teleport` | 30 | Fast first push, dash |
| P2 Initiator bot | none | 15 | Scout, flash |
| P3 Controller bot | none | 10 | Cloud use |
| P4 Sentinel bot | `ranged` | 40 | Trap and hold |
| P5 Attacker entry | `hostile` | 30 | Team plan |
| P6 Spike carrier | `hold` | 25 | Plant behaviour |
| P7 Lurker | `neutral` | 20 | Silent flank |
| P8 Sniper | `ranged` (long range) | 50 | Hold a line |
| P9 Site anchor | `ranged` + placed | 45 | Hold a spot |
| P10 Rotator | `_think` chase | 30 | Rotation on a sound |
| P11 Defender sniper | `ranged` | 50 | Same as P8 |
| P12 Defuser | none | 15 | Walk and hold |
| P13 Buying brain | none | 0 | New |
| P14 Agent choice | none | 0 | New |
| P15 Route and site choice | A* in the walking sim only | 35 | Plans per map |
| P16 Ability use | none | 5 | New |
| P17 Holding angles | none | 10 | Spots in map data |
| P18 Hearing and seeing | notice within 16 m through walls | 30 | Cone, sound, memory |
| P19 Aiming | none | 10 | Error and burst |
| P20 Teamwork and morale | tamed companion follows | 20 | Leader follow, trades |
| P21 Skill levels | none | 5 | Four values |
| P22 Danger reaction | creatures walk off drops, flee when hit | 15 | Avoid zones |
| P23 Practice bots | none | 0 | Not needed; left out |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Hand-made arena level | level editor, fixed levels | 40 | Build a map from models |
| F2 Two or three sites with zones | none | 20 | A zone item |
| F3 Lanes, chokes, rotations | none | 20 | Layout rules |
| F4 Cover and angles | props, walls | 55 | Box and wall models |
| F5 Two-level sites | block levels | 30 | Stairs and ladders |
| F6 Attacker and defender spawns | spawn point | 25 | Two spawn sets |
| F7 Map choice and match menu | main menu | 30 | Choice screen |
| F8 Team look sets | actors with tints | 45 | New crews |
| F9 Streamer reactions | `REACTS` | 70 | died, win |
| F10 Achievements | `achievements.*` | 80 | Data |
| F11 Title and loading | menu | 85 | As is |
| F12 Auto-player for a team shooter | sandbox bot | 20 | New brain |
| F13 Guns and held props | `bow`, held items | 40 | Guns as props |
| F14 Ability effect art | `_puff` | 15 | Cloud, flash, wall |

**Counts:** 48 + 23 + 14 = 85 rows (Mechanics, AI things, Features and layout); at 80 or more: 5 of 85 (6%).

## 9. To build (everything under 80)

### Code
1. **A hitscan shooter base in the box level** (V14 35, V12 0, V17 0, V18 20, V16 15, V21 0, V15 60).
2. **Teams, rounds and the match rules** (V37 15, V38 25, V39 5, P1-P12, F6 25).
3. **Credits and the buy phase** (V24 0, V25 0, V26 20, V27 45, V20 0, P13 0).
4. **The spike**: carry, plant, timer, defuse with half mark (V33 25, V34 35, V35 45, V36 25).
5. **Agent kits and abilities with recharge and ultimate points** (V28 5, V29 20, V30 20, V31 30, V32 0, P14 0, P16 5).
6. **Bot brain for teams**: plans, roles, angles, hearing, aiming, morale, levels (P15 35, P17 10, P18 30, P19 10, P20 20, P21 5, P22 15).
7. **Movement set**: silent walk, crouch, crouch spread, dash (V7 30, V8 10, V13 5, V10 40).
8. **Info and UI**: minimap, pings, positional sound, kill feed (V43 5, V44 5, V45 0, V46 5, V42 50, V3 55).
9. **Auto-player for team shooters** (F12 20).
### Model and art
1. Two crews of six bodies each with weapons in hand (F8 45, F13 40).
2. A fuse-urn and a snuff cup.
3. Ability effect art: cloud, flash, wall, trap, wisp (F14 15).
4. Map kit: arena walls, crates, site marks, ladders (F1 40, F4 55, F5 30).
5. HUD art: credits, ability bar, ultimate meter.

## 10. Not verified

- **Looked up:** Wikipedia (team size, 13 rounds, 100 s clock, 45 s spike, 1-3 sites, roles, ranks, other modes); web-search summaries of the economy (win 3,000, loss ladder, kill 200, plant 300, cap 9,000, pistol round 800), weapon prices, health and shield (100 + 50), the Vandal damage, and the buy phase (30 s) and rule differences.
- **Conflicts:** the agent count (29 in the text, 31 in the table); the spike timer (45 vs 40 s); overtime rule (sudden death vs win-by-two); the survival bonus (1,000 or none); some prices (Bulldog 2,050 vs 2,100, Operator 4,700 vs 4,500).
- **Still from memory:** plant time (about 4 s), defuse time (about 7 s) and the half-defuse save, field of view, movement speeds, hit zone multipliers, shield sizes, reload times, ability prices, map count, run lengths, every bot behaviour and reaction time.
- **Read in our project:** WHAT_WE_HAVE.md and `review/counter_strike.md` only.
- **Owner decision:** agents with ability kits are this game's trademark; we keep the mechanics and replace every look and name. Our setting is "Ember Court".
- **Deepen pass (30 Nov 2026)**: added the section 4 unit table (training range, then maps in a new player's order) and the unit 1 must-complete list. No new lookup: which maps a new player meets first, the map kinds (teleporter town, three-site garden, rope city), their sizes and the range minutes are all from memory (marked); the map count is still memory.
