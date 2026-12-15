# Breakdown: Max Payne (2001, single player, PC original; ports share the design)

Facts looked up on Wikipedia (release, modes, bullet time, health, weapons classes, adaptive AI, comic-panel story) and in a web-search summary (about ten seconds of slow motion on a full meter). The fan wikis (Fandom, Giant Bomb) refuse reads, so everything else is marked "(memory)".
Our side comes from `library/titles/WHAT_WE_HAVE.md`; no project code was opened.

## 1. Core idea

A third-person shooter where the player slows time to win gunfights. Tap a key and the world crawls while you aim; dive sideways and you fire in slow motion while sliding through the air. Health is topped up with pills found or dropped. The story is told in comic-panel scenes with a gravel voice-over, and the mood is cold, rainy, doomed. What cannot be removed: slow-motion dodge-and-shoot with a meter that only kills refill, a pill-based health pool, rooms of armed enemies who take cover and flank, and the narrated comic story frame.

## 2. Mechanics

### Camera and view
- **Third-person camera**: behind and above the hero, over the shoulder; mouse aims, the hero turns with the view. Wall push-in so the camera does not clip (memory).
- **Aim**: free aim with a crosshair; a sniper rifle has a zoomed scope view (memory).

### Movement
- **Walk and run**: ordinary ground movement, strafe, jump, crouch (memory). Climb ladders and push through doors (memory).
- **Shoot-dodge**: a dive in any direction in bullet time, the hero fires while airborne and lands prone; getting up costs a second or so (memory).
- **Slow-motion walk**: bullet time also slows the hero's own walk so aiming stays easy (memory).

### Bullet time
- **Meter**: an hourglass beside the health figure; it drains while slow motion is on and refills only by killing enemies (Wikipedia). A full meter lasts close to ten seconds (search summary).
- **Slowdown factor**: the world runs at about a third of speed, the hero somewhat faster than that (memory).
- **Hit camera**: the last kill of a room may play a short slow-motion camera that follows the bullet (memory).

### Combat
- **Weapon classes**: handguns, assault rifles, shotguns, grenades (Wikipedia); also a melee bat, a sniper rifle and a launcher (memory). One hand-gun can be doubled to two for more fire and faster ammo use (Wikipedia).
- **Carry rule**: the hero carries every weapon found, no weight; ammo kept per weapon (memory).
- **Health**: a figure on the HUD fills red as he is hurt; pain-killers heal (Wikipedia). Pills found in cabinets, lying about, or dropped by foes. Carry limit 8 pills (memory); each pill heals about a quarter of the bar (memory).
- **Death**: dying reloads the last save; saving is allowed almost anywhere (memory), but the hardest mode caps saves.
- **Adaptive AI**: on the default difficulty the game quietly adjusts each area: doing well adds foes and removes pickups, doing badly adds pickups and softens foes (Wikipedia).
- **Cover and grenades**: enemy gunmen duck behind objects, back away and throw grenades (Wikipedia).

### World rules
- **Breakable scenery**: glass, lamps and pillars shatter and splinter under fire (memory).
- **Explosives**: barrels and gas cans explode and hurt everyone near (memory).
- **Doors and keys**: a few puzzle-like door/code/lever tasks and one hallucination maze (memory).

### Saving and UI
- **Saves**: quick save and quick load, anywhere, plus autosave at chapter starts (memory). In one hard mode, seven saves per chapter (Wikipedia).
- **HUD**: health figure, bullet-time hourglass, weapon and ammo, pill count (memory).
- **Comic-panel story**: panels with voice-over replace cutscenes, between and inside levels, re-readable (Wikipedia).

### Modes
- **Difficulty**: an easy and a default adaptive level; Hard-Boiled (more damage, tight health and ammo, Wikipedia); Dead on Arrival (seven saves per chapter, Wikipedia).
- **New York Minute**: each chapter must be done inside a time limit (Wikipedia).
- **The last challenge**: unlocked by beating the game on the hardest mode; a firefight with always-on bullet time against waves of suited killers (Wikipedia).

## 3. Themes and features

- Grim winter city, snow and rain, subway stations, nightclubs, warehouses, a hotel, an office tower; a revenge story told by a lone cop.
- Neo-noir narration, dark comic panels, heavy jazz-and-strings music.
- Dream chapters: nightmare corridors the hero walks while hallucinating (the plot mentions the nightmares, Wikipedia; their play rules from memory).
- Three-act structure, some levels end in a boss gunfight (Wikipedia).
- Replay modes unlocked by finishing the game.

## 4. Level layout and count

- Three parts, each a chain of chapters (about 20 chapters in all, memory; Wikipedia says three acts with a set of levels each). Mostly linear routes through connected rooms and corridors, one fight arena per room, some levels end in a boss (Wikipedia).
- Rules: a level is a string of 5-15 combat rooms joined by doors, stairwells, ledges and lifts; each room has 2-8 gunmen; ammo and pills sit in side nooks; checkpoint saves after each hard fight.
- Pacing: a quiet walk of story, a room of fire, a pick-up lull, a set-piece (roof, train, flooded corridor, tower), then the boss.
- Gate order: strictly chapter by chapter; no map or side areas. A chapter takes 15-30 minutes (memory); whole game 8-12 hours (memory).
- Our version: 3 parts of 4 chapters, each a generated room chain (data), no real map copied.

## 5. Everything with AI

All foes use scripted gun behaviour: notice, take cover, shoot, throw grenades, retreat when hurt (Wikipedia). Health and damage values are not published; the classes below are set by tier and use hero health of 100 for scale (memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Street thug with handgun or bat | Runs at the hero in the open, shoots from 8-12 m, no cover use; dies in 1-3 hits (memory) | `goblin` armed with a stick, a "gutter goblin" (`goblin`) |
| E2 | Gangster with pistol or shotgun | Shoots from cover, ducks and leans out; flees when low (memory) | `imp` with a bolt-thrower (`imp`) |
| E3 | Gunman with assault rifle | Bursts at long range, strafes, takes cover (memory) | `skeleton_warrior` with a bolt launcher (`skeleton_warrior`) |
| E4 | Grenade thrower | Lobs a grenade when the hero holds cover; grenade explodes after about 2 s in a small radius (memory) | `orc_brute` tossing a spark bomb (`orc_brute`), bomb is `bomb` pickup |
| E5 | Sniper | Holds a roof or window, red dot warning then one heavy shot (memory) | `gargoyle` perched, glowing-eye warning (`gargoyle`) |
| E6 | Armed brute (heavy) | Tank-health gunman who walks through fire, soaks 10+ hits (memory) | `armoured_ogre` (`armoured_ogre`) |
| E7 | Hit-squad killer in a suit | Fast, accurate, dodges and rolls; the late-game top tier, final challenge waves (Wikipedia names them) | `wraith` with twin blades, fast (`wraith`) |
| E8 | Mercenary squad | Group that flanks and covers each other, closes in after a flash (memory) | A "pack" of `shadow_hound` that spread and surround (`shadow_hound`) |
| E9 | Mid-chapter boss | Gunman with bigger health and a scripted arena trick (fire, falling, phases) (Wikipedia: some levels end with a boss) | `stone_golem` or `spider_queen` per boss (`stone_golem`, `spider_queen`) |
| E10 | Final boss | Long arena fight with a rain of fire, minion waves (memory) | `dragon_red`-class new model: "ashen warlord" |
| E11 | Dream-hallucination shapes | Phantom figures that do not hurt; walls and corridors that loop (memory) | `ghost` shapes that only block (`ghost`) |
| E12 | Friendly or neutral civilians and informants | Stand, talk in comic scenes; some trigger doors (memory) | `h_civilian`, `h_agent` standing still (`h_civilian`) |
| E13 | Adaptive difficulty director | Counts the hero's health and ammo each area; adds or removes foes and pickups (Wikipedia) | Same rule on spawn tables; no model |

Count: 13 rows, 11 foe/NPC kinds and 2 rules. Behaviour for foes keeps the original numbers where known; where memory, flagged in section 10.

## 6. Goals and achievements

Goal: fight through the three parts to the end of the revenge story. Lose by dying; reload the last save. Optional: unlock the replay modes by finishing hard.

Achievement kinds:
1. First kill in slow motion.
2. First shoot-dodge kill.
3. Kill five foes in one bullet-time burst.
4. Finish a room without being hit.
5. Finish a chapter without using a pill.
6. Use every weapon class in one chapter.
7. Wield two guns at once.
8. Blow up a barrel with three foes near it.
9. Finish a chapter in the fastest mode.
10. Defeat a boss.
11. Find every hidden bonus item (kind, not count) in a chapter.
12. Finish part one.
13. Finish part two.
14. Finish the game.
15. Finish the game on the hard mode.
16. Win the closing slow-motion challenge.
17. Finish a chapter with the meter never empty.
18. Read every comic panel.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Max Payne", the hero, his family, the gang, every named character | New hero (`h_hunter`), new revenge story, new names (record text) |
| The plot (conspiracy, drug, family murder) and dialogue | New plot of our own, not a copy |
| The comic-panel art style and voice-over | Our own panel art (picture wanted) and our own narration |
| Real levels and maps (named chapters, hotel, tower) | Generated room chains in our own style |
| Weapon names and models (named real guns) | Generic "stub gun", "double-barrel", "scatter gun" (new models, pickups `ammo_box`) |
| Painkillers pill design | `potion_bottle` as "tonic" |
| Music | New original loop |
| Bullet-time name and look | Our own "slow field", new effect |

Not-allowed list for a building agent: the title and hero name; the plot, dialogue and villains; any real level layout; the comic panels; exact weapon names; the soundtrack; the exact hourglass design.

## 8. Match against what we already have

Base: neither base runs this. The walking sim has a third-person follow camera but no combat; the block sandbox has combat, ranged bolts, health and saves but is first person only (WHAT_WE_HAVE section 0). The nearest base is the sandbox's combat with its camera switched; mixing is at most 50 for most rows.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person over-shoulder camera | Walking sim follow camera (fixed offset) | 40 | Add mouse-aim turning, wall push-in |
| M2 Free aim with crosshair | Sandbox crosshair and mouse look (first person) | 40 | Move to the third-person view |
| M3 Walk, strafe, jump | `game.cpp _move` | 70 | Add strafe-facing |
| M4 Crouch, climb | ladders in sandbox | 30 | New crouch |
| M5 Shoot-dodge dive | none (no dash) | 5 | New move and prone clip |
| M6 Bullet-time slow motion | none | 10 | Global time scale, meter |
| M7 Bullet-time meter refilled by kills | none | 5 | Meter, kill hook |
| M8 Guns (several classes) | bow only (`bow.cpp`) | 35 | Hitscan weapons, ammo per gun |
| M9 Dual wield | none | 0 | New |
| M10 Grenades and area blast | area attack in `creatures.cpp` | 55 | Player grenade throw |
| M11 Melee bat | sandbox melee | 60 | Retune |
| M12 Health and pills | 20 health, food heal | 55 | Pill item, pool |
| M13 Death and reload | death bundle, wake at bed | 40 | Reload last save instead |
| M14 Adaptive difficulty | none | 5 | Spawn table scaling |
| M15 Breakable scenery | block breaking (block world only) | 20 | Break props |
| M16 Explosive barrels | boomer blast | 45 | Barrel prop with area attack |
| M17 Saves, quick save | sandbox save (one slot) | 40 | Quick slot, chapter autosave |
| M18 HUD (health, meter, ammo) | sandbox HUD bars | 50 | New meter and ammo |
| M19 Comic-panel story | text label, pictures on 2D layer | 40 | Panel drawing, voice-over |
| M20 Difficulty modes | records and tune.json | 60 | Data |
| M21 Timed mode | none | 10 | Chapter timer |
| M22 Replay modes unlock | levels.json progress | 45 | Unlock flags |
| M23 Boss bars | sandbox boss bar | 80 | Reuse |
| M24 Dream-level rules | none | 10 | New |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Thug | `goblin` model, hostile AI | 55 | Add ranged attack, retune |
| E2 Cover gunman | ranged AI keeps range | 35 | New cover logic |
| E3 Rifle gunman | `skeleton_warrior` ranged | 50 | Burst fire |
| E4 Grenade thrower | data ranged attack | 35 | Lob arc |
| E5 Sniper | ranged attack | 30 | Warning dot |
| E6 Heavy brute | `armoured_ogre` model | 60 | Tune health |
| E7 Suit killer | `wraith` model | 40 | Roll and dodge |
| E8 Squad flanking | pets and packs data | 25 | Group behaviour |
| E9 Boss | boss code unused | 40 | Scripted phases |
| E10 Final boss | dragon code | 35 | New arena |
| E11 Dream shapes | `ghost` model | 50 | Non-hurting |
| E12 Civilians | villagers | 65 | Stationary |
| E13 Adaptive director | spawn pool code | 25 | Scaling rule |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Three parts of chapters | `next` chain | 50 | Data records |
| F2 Room chain levels | fixed level `items` | 40 | Interiors, doors |
| F3 Snowy city set | props (street lamp, car_sedan, dumpster) | 50 | Assemble |
| F4 Interiors with insides | none (worldgen has none) | 25 | Level pieces, fixed levels |
| F5 Door and key puzzles | none | 10 | Triggers |
| F6 Boss fights ends | sandbox dragon | 35 | Scripted |
| F7 Auto-player | bot knows no enemies | 10 | New bot |
| F8 Pause menu | both bases | 80 | Works |
| F9 TV picture fit | 276 x 191 | 75 | Check HUD |
| F10 Sound | shoot, hit, explosion, boss_roar | 70 | Reuse |
| F11 Achievements | `achievements.cpp` | 50 | Counters |

Counts: mechanics 24 + AI 13 + features 11 = 48 rows. At 80 or more: 2 of 48 (4%): M23 boss bar, F8 pause menu.

## 9. To build (everything under 80)

### Code
1. Third-person shooter base (aim camera, strafe, hitscan guns, ammo, pills, HUD): lifts M1-M4, M8, M12, M18, E1-E3.
2. Bullet time and dodge (time scale, meter, dive clip): M5-M7.
3. Cover AI and grenades: E2, E4, E5, E8, E13.
4. Interior level pieces, doors, triggers: F2, F4, F5.
5. Boss scripting: E9, E10, F6.
6. Adaptive director and difficulty modes: M14, M20, M21.
7. Comic-panel story screens: M19.
8. Save slot and reload: M13, M17, M22.
9. Shooter bot: F7.

### Model / art
- New models: guns and a bat, six interior wall and door pieces, ashen warlord.
- picture wanted: a mock of one panel page in our own comic style for the story screens (M19).
- Music: one original rain-and-strings loop.

## 10. Not verified

- Looked up: Wikipedia for platforms, release year, three acts, weapon classes, dual-wield, bullet-time and hourglass rule, health display and pill sources, adaptive AI, four difficulty and bonus modes, comic panels, boss-ending levels; a web-search summary for the roughly ten-second meter and "a dozen weapons".
- Still from memory: chapter count, weapon list, pill carry limit and heal amount, slowdown factor, enemy counts and health, dream chapter rules, save rules in normal mode, camera details, level length.
- Not verified: the "Dead Man Walking" mode (not found on the page read).
- A fan wiki was blocked; no wiki text was copied.
- Scores are from WHAT_WE_HAVE only; no project code opened.
- Flag for owner: slow-motion dodge-and-shoot is this game's trademark; mechanics kept, name and look changed.
