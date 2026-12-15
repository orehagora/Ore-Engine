# Breakdown: Super Smash Bros. Melee (2001, versus platform fighting; every other fighter is AI)

Facts looked up on SmashWiki (ssbwiki.com) in November 2026; anything not found there is marked "(memory)". Our own project facts come from `library/titles/WHAT_WE_HAVE.md` only. Numbers are the NTSC release unless noted.

## 1. Core idea

Two to four fighters share one stage made of a main platform, a few thin floating platforms and open air. Nobody has a health bar. Every hit raises the victim's damage percentage, and the higher it is the farther the next hit throws them. You win by launching others past the invisible edge of the stage while you stay on it, with a set number of stocks (lives) or a timer and score. Each moment is an attack, a shield, a grab, a dodge or a jump, in real time, and the loser of an exchange must climb back with an air jump and a recovery move. It stops being this game without: percentage-scaled launching, edge KO, the attack / shield / grab triangle, and a roster of very different fighters. In our version every other fighter is a bot.

## 2. Mechanics

Camera and view
- **Side camera**: fixed side view that zooms and pans to keep every fighter in frame and tightens on a KO. The fight is on one 2D plane even though the models are 3D.
- **Off-screen marker**: a coloured bubble at the screen edge shows a fighter who has left the view.

Movement
- **Walk, dash, run**: a light tilt walks, a full tilt dashes and then runs; speed differs per fighter.
- **Jump and air jump**: tap for a short hop, hold for a full jump, then one more jump in the air (Kirby and Jigglypuff have five).
- **Fall speed and fast fall**: fixed per fighter (units per frame: Falco 3.1, Captain Falcon 2.9, Fox 2.8, Peach 1.5, Jigglypuff 1.3); pressing down in the air drops faster.
- **Weight**: heavier fighters fly less far; NTSC weights run 55 (lightest, Pichu) to 117 (heaviest, Bowser); Donkey Kong 114, Samus 110, Kirby 70, Jigglypuff and Mr. Game & Watch 60.
- **Thin platforms**: jump up through them, press down to drop through.
- **Ledge grab**: reach the stage edge to hang: 30 frames of intangibility plus a 7-frame grab (3 for Link); one fighter per ledge; no grab while facing away (a few moves excepted); hang limit 11 s under 100% damage, 8 s at 100% or more, then you drop and tumble. Options: climb, attack, roll, jump, drop; above 100% the get-ups are slower.
- **Air dodge**: one per airtime; 49 frames, intangible about frames 4-29 (26 frames; Peach and Zelda only 16); then helpless fall; not allowed while tumbling.

Combat
- **Damage percentage**: decimal damage added per hit; no death by damage.
- **Knockback**: grows with the victim's percentage and the move, shrinks with weight; launch speed = knockback x 0.03, decaying 0.051 per frame; crouching victim takes x0.667; charged smash interrupted gives x1.2; a wall bounce loses 20%.
- **Hitstun**: 0.4 frames per unit of knockback (100 = 40 frames); launched fast enough (launch speed above 0.5) landing gives a 4-frame landing instead.
- **Hitlag**: attacker and victim freeze a moment on a hit; lets the victim bend the flight; frames = floor(damage / 3) + 3, times 1.5 if electric (victim only), times 0.667 if the victim crouches, capped at 20.
- **Directional influence**: holding a direction while launched bends the flight by up to about 18 degrees, most when held perpendicular to the launch.
- **Normal attacks**: jab, three tilts, three smash attacks (chargeable), five aerials.
- **Special moves**: four per fighter (neutral, side, up, down); the up special is the recovery.
- **Grab and throws**: a grab beats a shield; four throw directions and a pummel.
- **Shield**: 60 shield points (about 85.7 effective); drains 0.28 a frame (16.8 a second), regrows 0.07 a frame (4.2 a second); bubble size = (points x 0.5 / 60) x 0.85 + 0.15; 8 frames to raise, 15 frames of drop lag; shield stun (damage x 0.45 + 2) x 200 / 201 frames; a light press shrinks drain and size.
- **Shield break**: at zero the bubble pops and the fighter is flung up and stunned; points reset to 30, then 50% after.
- **Powershield**: raising the shield exactly as a projectile lands reflects or blocks it with no stun (window: 2 frames against projectiles, 4 against physical attacks).
- **Roll and spot dodge**: brief intangible ground dodges (most fighters: roll 31 frames, intangible 4-19; spot dodge 22 frames, intangible 2-15).
- **L-cancel**: pressing shield up to 7 frames before landing an aerial halves its landing lag (down).
- **Tech**: shield pressed just before hitting ground or wall cancels the tumble (pressed up to 20 frames before landing).
- **Edge-guarding and recovery**: attacking a fighter that is off stage, and climbing back with air jump plus up special.
- **Stocks and timed score**: default lives; timed counts KOs minus falls; sudden death on a tie; tournament standard 4 stocks, 8 minutes.
- **Handicap and team attack**: handicap alters damage dealt and taken; teams with a friendly-fire switch.
- **Star KO and screen KO**: a launch through the top of the screen triggers a flash and sound.

Resources and items
- **Items**: 33 seen on the list read (it was cut off): containers (barrel, capsule, crate, party ball), throwing (green and red shell, flipper, freezie, planet-sized rock, screw, ball, barrel cannon), explosives (bomb, motion-sensor bomb), battering (beam sword, fan, home-run bat, stick, parasol), status (bunny hood, cloak, metal box, poison and super mushroom, super star), recovery (food, heart container, maxim tomato), shooting (fire flower, ray gun, super scope), hammer, star rod. Spawn rate is a setting; the tomato heals 50% of damage (reduced by damage taken while healing); the heart container removes 100 points.
- **Summon balls**: a thrown ball releases a random helper creature that fights by itself for a while (29 creatures in the Poke Ball list).

World rules
- **Stages**: 29 versus stages (18 from the start, 11 unlocked).
- **Blast lines**: invisible limits past the screen edge; crossing the side or lower line is a KO; the top only on a strong launch; Melee's are generally smaller than in the first game.
- **Respawn**: fall in on a hovering platform with brief invulnerability (bots exploit it).
- **Stage hazards**: moving parts, rising liquid, wind and transforming stages (memory for the list).

Saving and UI
- **Percent display**: big number per fighter with stock icons.
- **Modes and menus**: see section 3.
- **Unlocks**: fighters and stages unlock from play counts and challenges, including Home-Run Contest distances.
- **Collection**: trophy lottery and clears give collectibles (290 trophies by normal play).

## 3. Themes and features

- **Crossover arena brawl**: unrelated heroes on stages from many worlds; bright, loud, with a crowd and an announcer.
- **Classic ladder**: a fixed run of mixed battles ending at a giant-hands boss.
- **Adventure**: 12 fixed stages mixing platforming, races, team battles and bosses; timers of 7 min, 4 min, 40 s; one auto-scrolling climb.
- **All-Star**: every fighter in turn with limited healing.
- **Event matches**: special-rule matches (51).
- **Stadium**: Home-Run Contest, Target Test (25 layouts, 10 targets each); Home-Run Contest has a ten-second limit, Multi-Man Melee: 10-Man, 100-Man, 3-Minute, 15-Minute, Endless, Cruel.
- **Special Melee and Tournament**: rule variants; a bracket.
- **Training**: practice with a still target or a bot partner.
- **Trophies**: collection reward.
- **Debug display**: hit and blast-line view (not for us).

## 4. Level layout and count

- **Count**: 29 versus stages; 12 Adventure stages; 25 Target Test layouts (Zelda and Sheik share one); Multi-Man uses one flat stage.
- **Layout style**: a main platform with a lip, 0-3 thin platforms hovering above, open air below and to the sides, blast lines past the edges. Few walls.
- **Stage types by rule** (our recipe, not a copy): flat and symmetric; platform-heavy; moving platforms; hazard stage (rising liquid, falling blocks, wind); transforming stage that changes shape on a timer; walk-off stage with no edge; tiny stage; huge stage; stage with a solid roof or wall.
- **Pacing**: 2-4 fighters, 3-5 stocks or 2-8 minutes, a match is a few minutes; a 10-Man run is under 20 s for a beginner and 6-7 s as a record.
- **Progression and gates**: no map; unlock gates are modes cleared and counts reached; Giga-boss bonus needs the earlier boss beaten within 18 accumulated minutes at normal difficulty or higher.
- **Adventure shape (style only)**: 12 stages; each is a platform run, a clone-team battle, a timed race or escape, a boss; two optional bonus bosses.
- **Run length**: Adventure about an hour (memory); Classic 15-20 min (memory).

## 5. Everything with AI

The CPU level runs 1-9 (default 1). Level sets how readily and how fast it acts: level 1 waits long and uses weak attacks beside you, rarely shields or dodges, mashes slowly; level 9 acts almost at once, lands attacks perfectly at range, shields and dodges when free, uses aerials, smashes and grabs, and mashes frame-perfect. Known flaws to keep: recover with air jumps and up special, up-special aim fixed to one diagonal; edge-guard only with jab, grab, down tilt or down smash on a hanging foe; rarely shield or dodge non-projectiles; powershield projectiles but may keep shielding rapid fire until it breaks; ignore items in the air and only pick healing items, hammers, summon balls and the cloak; run to the far side when a hammer or invincibility star appears; attack others during their own respawn; cannot mind-game or learn. All original fighters are named characters, so each archetype below is replaced by new warriors with the same rules.

### Fighter archetypes (opponents and teammates)

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Fast-fall pilot blasters (two) | Fall speed 2.8-3.1, very quick ground speed; rapid blaster shots, a reflector, a shine-and-spike combo; long dash recovery; light (about 75-80, memory) so they die early; bot spams shots at range, rushes in with dash. | **Skiff rangers** [`s_biker`, `s_astro`] retinted sand and teal, with spring-guns. |
| A2 | Dashing flame-punch brawlers (two, one heavier) | Fall speed 2.9 for the fast one; one slow wind-up punch with huge knockback; fast dash; recovery cannot sweet-spot the ledge; the fast one goes offstage to edge-guard with an aerial; heavier twin slower. | **Cinder boxers** [`h_fighter`, `s_strong`] retinted ember and slate. |
| A3 | All-round plumber trio | Mid weight and speed; fireball, a cape that reflects, a jump-punch recovery; two of them edge-guard offstage with a forward aerial. | **Allrounder crew** [`h_builder`, `s_worker`, `s_cosy`] with spanner and tool belt. |
| A4 | Super heavies (turtle king, gorilla) | Weight 117 and 114; slow, big hitboxes, heavy throws, a charge with super armour (gorilla); spin recovery; die very late. | **Mudback troll** [`orc_brute`] and **Bog bear** [`yeti`] retinted marsh green and rust. |
| A5 | Floaters (princess with parasol float; balloon with many air jumps) | Fall speed 1.5 and 1.3, the slowest; long float or extra jumps; strong aerials; light (60 for the balloon); a sleep-sing; die early. | **Fluffer** [`jellyfish`, retinted peach] floating bell; **Parasol dame** [`s_queen`] floating on a skirt umbrella. |
| A6 | Swordfighters (four: two long-blade, a hero with boomerang and bombs, a boy clone) | Blade with range beyond the body; tip hits harder; down-air spike; spin or dash recovery; mid weight; bot pokes at range. | **Tideblade** [`s_swordsman`], **Redfang** [`h_adventurer`], **Quill** [`s_knight`], **Pip** [`s_pupil`]. |
| A7 | Zoners (armoured hunter with charge shot and tether; hero and boy with arrows and bombs) | Hold range, fire charged and quick projectiles; grapple tether recovery; hunter weight 110; bot powershields shots. | **Tincan sniper** [`s_robot`] with charge cannon; **Slingers** [`goblin`, `s_hero`]. |
| A8 | Small electric speedsters (two; the smaller hurts itself) | Fast, light (55 for the smallest, which takes self-damage from its zaps); thrown lightning, teleport recovery, thunder-drop. | **Spark sprites** [`fire_sprite` retinted blue, `bat`] with hop-teleport. |
| A9 | Gimmick oddities (flat black stickman with random hammer; psychic boy with bat and rocket; absorbing pink round) | Random-number hammer damage; rocket recovery that can hit its own user; swallow-and-copy takes a foe's special; light (60-70). | **Pocket clown** [`s_gamer`], **Scrap kid** [`h_trainer` retinted], **Gobbler** [`slime`]. |
| A10 | Casters (psychic cat; hooded princess with a fast shadow twin) | Teleport recovery; charged shadow ball; a transform between slow heavy and fast chain forms (about 1 s); light. | **Veil cat** [`s_catfolk`], **Hooded twin** [`h_mage`] with a swap move. |
| A11 | Partner duo (two bodies) | The second body follows the first and can be knocked off alone; chain throws can lock a victim; each has its own percent. | **Twin tinkers** [`s_pupil`, `h_trainer`]. |
| A12 | Heavy dark lord | Heavy, slow dash; big counter; strong aerials; poor recovery. | **Iron baron** [`haunted_armour`]. |
| A13 | Light starter-roster mascot | Light, quick, good air game and spike; one hop. | **Plushly**: new model, small stuffed-bear fighter with button eyes. |

### Non-roster AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | CPU level 1-9 | Level scales reaction delay, follow-through, shield and dodge rate, mash speed, attack choice; flaws above. | One skill dial (1-9) applied to every bot. |
| N2 | Fighting wire frames (purple wire humanoids, male and female) | Male homes in on the player; female passive, rarely attacks; very light, high jumps, no recovery; no smash charge; cannot be star KO'd in Adventure or Multi-Man; weigh like Mario (female like Zelda). | **Pale puppets**: new model, unpainted wooden mannequin fighter. |
| N3 | Multi-Man waves (10, 100, 3 min, 15 min, Endless, Cruel) | Enemies spawn in sequence as others die; foes harden as time or count rises; Cruel: high handicap, aggressive, high AI, no items. | Wave spawner with difficulty ramp. |
| N4 | Giant fighters (gorilla, pink puff, turtle king; transformed giga king) | Huge and slow; heavy hits; transformed weight about 140; bonus giants need a speed condition. | **Colossus** [`armoured_ogre`], **Huge Gobbler** [`slime`, x4], **Ashen baron** [`stone_golem`]. |
| N5 | Giant glove boss and its left-handed partner | One-facing hand; HP and power by difficulty; one-hit-KO moves at top difficulty; second hand joins for combos; ends with an explosion. | **Gloved titan**: new model, two stone mittens on a floating cuff (trademark: flag in section 10). |
| N6 | Adventure clone teams and metal fighters (10, 15 or 3 copies; metal-skinned plumbers) | Identical fighters on one team; metal ones heavy and knockback-resistant; a race with obstacles. | Clone squads of re-skinned A bots; **Tin crew** (metal-tinted). |
| N7 | Summon-ball helpers | Short-lived creature attacks the nearest fighter or heals; rare class appears seldom. | **Orb pals** [`fire_sprite`, `bat`, `imp`]. |
| N8 | Stage hazards | Scripted moving platforms, rising liquid, wind. | Scripted stage events (data). |
| N9 | Teammates in team mode | Same bot as an opponent; avoids friendly fire unless on. | A bots in team colours. |

## 6. Goals and achievements

Win: last stock standing, or top score at the timer. Lose: out of stocks. In ladders reach the end boss; in Adventure finish 12 stages; in Target Test break all ten; in the contest send the bag far.

Achievement kinds:
1. First stock taken from a bot.
2. Win a match against a level-9 bot.
3. Win without losing a stock.
4. Win once with a fighter of each archetype.
5. Launch a foe out through the top.
6. KO a recovering foe off stage.
7. Break a shield.
8. Reflect a projectile with a perfect shield.
9. Land a ten-hit chain.
10. Clear the ladder on every difficulty.
11. Finish all 12 adventure stages.
12. Clear a 10-wave run in under 20 seconds.
13. Survive the 15-minute wave.
14. Break all targets on a stage.
15. Unlock every fighter and stage.
16. Finish the cruel wave.
17. Win holding the hammer.
18. Win a sudden-death tie.
19. Win a four-player free-for-all against level-9 bots.
20. Beat the final boss on the hardest setting.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| All 26 fighters: names, looks, moves' names, themes | The A rows above (new names in a fighters data file) |
| Giant glove boss and its partner | Gloved titan (N5) |
| Stage names, backdrops, music (29 + 12) | Original stage names and art in `assets/` data |
| Item designs and names that are unique (summon ball, cloak, star-shaped items) | Own item names; generic names (hammer, fan, bomb) may stay |
| Summon creatures | Orb pals (N7) |
| Announcer, menu music, trophy list, event list | Own lines, music, collectible list, challenge list |
| Story and the Adventure's storyline | Own short premise for a series of fights |

Not-allowed list for a building agent: no original fighter name or look; no named stage or copy of a stage layout; no giant glove boss; no trophy or event list copy; no original audio.

## 8. Match against what we already have

**Read first:** no base fits. The walking sim could show a side camera (`cam.offset` + `mover.lock`; no record uses it) but has no combat; the block sandbox has melee, knockback, health, creatures, boss code and a bot, but it is first person and voxel. There is no percent damage, no stocks, no multi-fighter play. Scores are therefore low; the whole game needs a new fighting base (section 9).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side camera with zoom | `cam.offset` + `mover.lock` | 25 | Follow several targets, zoom |
| M2 Walk, dash, run | `game.cpp _move` | 40 | Add dash and run states |
| M3 Jump and air jump | jump exists | 30 | Count of air jumps |
| M4 Fall speed, fast fall | gravity constant | 25 | Per-fighter gravity |
| M5 Weight | none | 0 | Weight in knockback |
| M6 Thin platforms | none | 5 | One-way boxes |
| M7 Ledge grab | none | 0 | State and geometry |
| M8 Air dodge | none | 0 | Intangible timer |
| M9 Damage percentage | `survival.cpp` hp | 10 | Percent instead of hp |
| M10 Knockback formula | creature knockback 5 m/s fixed | 15 | Formula with percent and weight |
| M11 Hitstun and hitlag | creature flinch pose | 10 | Frame timers |
| M12 Directional influence | none | 0 | Steered flight |
| M13 Normal attacks | one swing (0.45 s) | 10 | Move table |
| M14 Special moves | data `attacks` | 15 | Per-fighter specials |
| M15 Grabs and throws | none | 0 | Grab state |
| M16 Shield and break | armour percent only | 5 | Meter with drain |
| M17 Powershield | none | 0 | Window |
| M18 Roll and spot dodge | none | 0 | States |
| M19 L-cancel | none | 0 | Lag halving |
| M20 Tech | none | 0 | Landing option |
| M21 Edge-guarding and recovery | none | 0 | Offstage geometry |
| M22 Stocks and timed score | none | 5 | Match rules |
| M23 Handicap and teams | none | 0 | Multipliers, teams |
| M24 Star and screen KO | none | 0 | Rule and effect |
| M25 Items | sandbox pickups and tools | 25 | Spawner, swing, throw, shoot |
| M26 Summon helpers | none | 0 | Spawn a helper bot |
| M27 Stage features | none in fixed levels | 5 | Scripted movers |
| M28 Blast lines | fall-out-of-world rule | 20 | Bounds KO |
| M29 Respawn with invulnerability | wake at bed | 15 | Hover platform |
| M30 Percent display | sandbox HUD bars | 30 | Big per-fighter number |
| M31 Menus and mode select | main menu | 20 | Select screens |
| M32 Unlock system | achievements counters | 30 | Unlock by counters |
| M33 Hit, shield and KO sounds | 54 sound ids (hit, block, explosion) | 70 | Few new sounds |
| M34 PS1 look | PS1 renderer | 95 | None |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Fast-fall blasters | ranged creature | 15 | Fighter bot |
| A2 Flame-punch brawlers | hostile melee creature | 15 | Same |
| A3 All-round trio | hostile melee | 15 | Same |
| A4 Super heavies | `orc_brute` and `yeti` models only | 15 | Model fits; behaviour new |
| A5 Floaters | flyer motion set | 10 | New |
| A6 Swordfighters | melee `attacks` | 15 | New |
| A7 Zoners | ranged bolts and bow | 25 | Range holding exists; tether new |
| A8 Electric speedsters | teleport trait | 15 | Teleport recovery |
| A9 Gimmick oddities | none | 5 | New |
| A10 Casters | teleport trait | 15 | Swap is new |
| A11 Duo | tamed pet follows | 20 | Partner bot |
| A12 Heavy lord | `haunted_armour` model | 15 | Behaviour new |
| A13 Mascot | none | 10 | New model and behaviour |
| N1 CPU dial 1-9 | sandbox bot goal loop | 15 | Reaction dial |
| N2 Wire frames | wandering creatures | 10 | Homing bot |
| N3 Waves | spawning (pool, caps) | 30 | Wave spawner |
| N4 Giant fighters | boss code (unused) | 25 | Scale models |
| N5 Hand boss | boss code | 20 | Two-body boss |
| N6 Clone squads | spawn groups | 25 | Team groups |
| N7 Summon helpers | tamed pets | 20 | Short-lived helper |
| N8 Hazards | lava `harms` | 20 | Moving hazards |
| N9 Teammates | tamed pet | 15 | Team logic |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 29 versus stages | level editor, fixed levels | 30 | Build with editor |
| F2 Main platform plus floaters | fixed-level boxes | 45 | Boxes plus one-way |
| F3 Blast lines | fall-out rule | 20 | Bounds |
| F4 12 Adventure stages | `next` chain | 25 | Mixed goals |
| F5 Event matches | none | 0 | Scripted rules |
| F6 Target Test | goal pickups | 20 | Targets |
| F7 Home-Run Contest | none | 0 | Launch physics |
| F8 Multi-Man modes | spawner | 30 | Wave rules |
| F9 Roster of 26 | people bodies and creatures | 60 | Retint |
| F10 Collection and lottery | achievements | 20 | Collectibles |
| F11 Unlock gates | achievements | 40 | Stat gates |
| F12 Tournament bracket | none | 0 | Menu |

Counts: mechanics 34, AI things 22, features 12 = 68 rows. At 80 or more: 1 of 68 (1%) (M34 at 95; M33 is 70).

## 9. To build (everything under 80)

Code
1. **Fighting base** (a third game type): side camera on a 2D plane, 2-4 fighters, percent, knockback formula, stocks, blast lines, ledge, shield, air dodge; lifts M1-M24, M28, M29, F2, F3.
2. **Bot brain with a skill dial**: reaction frames, shield, mash, items, recovery and the listed flaws; lifts N1, A1-A13, N9.
3. **Items and helpers**: spawn, swing, shoot, throw, summon; lifts M25, M26, N7.
4. **Modes**: ladder, adventure chain with timers, events, waves, targets, bag; lifts F4-F8, N3, N6.
5. **Menus and unlocks**: character and stage select, results; lifts M31, M32, F11, F12.
6. **Stage scripts**: movers, hazards, transformations; lifts M27, N8, F1.

Model / art
- 13 original fighters (A rows) mostly retinted from the people-body kit; picture wanted: a line-up of one fighter per archetype showing the weapon silhouette.
- Gloved titan (N5), Pale puppets (N2), Plushly (A13), scaled giants (N4).
- 5-10 stage dioramas; picture wanted: side view of a main platform with three floaters, to fix the layout.
- About 30 item icons; new sounds for shield pop and star KO.

## 10. Not verified

Looked up on SmashWiki (ssbwiki.com): the Melee overview (dates, fighter and stage counts, modes), Computer player, AI flaws (SSBM), Knockback, Hitstun, Shield, Weight, Falling speed, Item list (33 items read; page cut off), Adventure Mode (SSBM), Multi-Man Melee, Fighting Wire Frames, Edge, Air dodge, L-canceling, Blast zone, Master Hand, Break the Targets.
Confirmed on a later pass (Wikipedia Melee page; SmashWiki pages Event Match, Hitlag, Directional influence, Powershield, Tech, Spot dodge, Forward roll, Poke Ball, Jump, Trophy, Home-Run Contest): hitlag formula, DI (about 18 degrees), powershield (2 projectile / 4 physical), tech (20 frames), roll and spot-dodge frames, Kirby and Jigglypuff 5 air jumps, 51 events, 290 trophies, 29 Poke Ball creatures, 10-second contest, 10 targets.
Still from memory (marked): stage hazard list, light-fighter weights in A1, mid-range weights, ground speeds, Master Hand and Crazy Hand HP, giga-boss stats, Adventure and Classic run lengths.
Read in the project: only `library/titles/WHAT_WE_HAVE.md`; no code opened.
Flagged for the owner: the giant glove pair is the original's trademark boss; mechanics kept, look and name changed (Gloved titan).
Doubt: the original fighters' middle weights and speeds were not read, so bot rows are scored by behaviour shape. I did not touch `queue.json`.
