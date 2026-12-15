# Breakdown: Zone of the Enders (2001, single-player story mode plus the unlockable two-frame versus mode)

Facts came from Wikipedia (two pages), a PS2 fan review blog and web-search summaries; most game wikis refuse automated reads, so many numbers could not be checked and are marked "(memory)". This is the first game only (PS2, March 2001), not the 2003 sequel.

## 1. Core idea

You pilot a fast flying humanoid combat machine in full 3D around a colony ring. You lock onto one enemy machine at a time and mix a close sword, a long-range energy shot, quick dashes, a grab-and-throw and ammo-limited sub-weapons. Most enemies are unmanned drones; the bosses are piloted machines with a trick that must be worked out. A voice companion hands you tasks and hints; you fly between areas on an overworld map and do small missions (destroy things, fetch items, rescue civilians without wrecking buildings). Take away the free 3D flight with lock-on, or the sword/shot/dash/grab combat set, and it stops being this game. The whole story run is short (about 5 hours with cut-scenes, 2-3 without; looked up).

## 2. Mechanics

Numbers are the original's; "(memory)" means not confirmed.

| # | Mechanic | How it works |
|---|---|---|
| M1 | Third-person chase camera | Camera sits behind the machine; the left stick moves it and the camera swings back behind it when you stop; the right stick turns the camera (slow). |
| M2 | Single-target lock-on | The machine locks onto one enemy machine at a time; attacks and movement then face and circle it. Switching target is a button press (memory). |
| M3 | Free 3D flight and hover | The body moves in all three directions, flies and hovers; there is no ground rule. |
| M4 | Ascend and descend | Two buttons (triangle up, cross down) change height without a stick. |
| M5 | Close sword strike | At short range the attack button swings an energy blade. A string of swings (3-5, memory) ends in a heavier hit. |
| M6 | Long-range energy shot | At long range the same button fires an energy projectile; distance to the target picks sword or shot. |
| M7 | Dash attack | Attacking while moving makes a fast booster lunge at the target; what it does depends on distance. |
| M8 | Burst | Pressing the burst button while standing still releases a strong radial or aimed blast; distance changes its effect. Some bosses are stunned only by a well-timed burst shot. |
| M9 | Grab and throw | With no sub-weapon selected, or an enemy in close reach, the sub-weapon button grabs the enemy and throws it. |
| M10 | Teleport-behind grab | A grab variant makes the machine blink behind the enemy before throwing (Giant Bomb snippet, not confirmed in detail). |
| M11 | Booster dodge | A thrust burst to sidestep or back away from attacks. |
| M12 | Energy shield | The machine can raise a shield that blocks incoming fire (Wikipedia names it, numbers unknown). |
| M13 | Sub-weapons | Many sub-weapons, each with its own ammunition, chosen in the pause menu and fired with one button; descriptions are only in the menu. Named kinds include trajectory types (javelin, halberd, phalanx, bounder, geyser, comet as listed in a preview), a sniper shot, a decoy, and a health-restoring "mummy" type. |
| M14 | Sub-weapon unlocking | New sub-weapons come from programs found with a matching passcode, and from local servers in the world. |
| M15 | Decoy sub-weapon | Spawns a copy that draws an enemy's aim; needed for one boss. |
| M16 | Sniper sub-weapon | A precise long shot; needed for one mission. |
| M17 | Health pickups | A glowing ore (Metatron, our "glowstone") restores health; found in every area. |
| M18 | Health bar | One bar for the player; death restarts the area (memory). |
| M19 | Enemy level indicator | Normal enemies have no health bar: a small level marker turns from green to red as they take damage. |
| M20 | Boss health bar | Bosses show a bar; one boss does not die when it empties and needs more damage (second phase). |
| M21 | Experience and levels | Defeating enemies gives experience; at thresholds the machine levels up and most stats rise (which stats: unknown). |
| M22 | Overworld map | Between areas you fly across a colony map and choose where to go next; this reduces linearity. |
| M23 | Companion tasks | A companion voice gives each area's task and sometimes hints for bosses. |
| M24 | Fetch and backtrack missions | Some tasks need an item found elsewhere (example: a radiation field needs two generators and their dishes destroyed with equipment found in another area). |
| M25 | Hazard fields | An area hazard (the radiation field) blocks or hurts until its source is destroyed. |
| M26 | Rescue missions | Optional missions started from orange distress signals; graded on buildings and civilians left undamaged. |
| M27 | Buildings and civilians as things to protect | Stray shots and thrown enemies wreck buildings and hurt civilians; the count is scored. |
| M28 | Mission rank and ending rank | Rescue missions get a letter grade; overall performance is graded at the end, and the ranks change the ending. |
| M29 | Map and pause screen | Shows all enemies and items in the area. |
| M30 | Cut-scenes and story | Long cut-scenes between missions (the 2-3 hour versus 5 hour difference). |
| M31 | Versus mode | Unlocked after finishing: one-on-one fights with a choice of machines against a bot or a second player; (the 2001 wiki says the player controls two frames: unsure which). |
| M32 | Save | Saves to a memory card between areas (memory). |

## 3. Themes and features

- Setting: a ring-shaped space colony in orbit round a gas giant, with city districts, factory zones, shipyards and a power core.
- Tone: serious military anime story about a teenager thrown into war with a machine he did not choose.
- Features: story mode, versus mode, rescue side-missions, sub-weapon collection, an overworld map, ranks.
- Our version: a floating sea-city on a storm planet instead of a colony; the pilot is a delivery kid who finds the suit.

## 4. Level layout and count

- Layout style: a hub map of about 6-8 areas (memory) connected by free flight; each area is an open air zone above a small district of buildings, with a few hangar interiors (memory).
- Run length: about 5 hours with all scenes (looked up).
- Progression: the main story goes area by area in order; gates are the companion's tasks (destroy the generators, reach a server, defeat the piloted boss). Optional rescue missions branch off on the map.
- Rule: each area is a bounded 3D volume with a ceiling and floor; enemies are placed in groups of 3-8 (memory); a boss ends the story arc of an area.
- Count: 3 regular enemy kinds (looked up, GameSpot) plus about 6-8 boss fights (memory).

## 5. Everything with AI

Health class: light = a few sword strings, medium = 10-20 hits, boss = bar plus a trick. Enemy kinds follow the one source that counts them (three, besides bosses); their exact looks are from memory.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Light unmanned drone frames, the common fodder | Fly at the player in small groups, circle and shoot short bolts, swarm; die to a few sword hits or one dash; no health bar (level marker only); levels scale with area. | **Glint bug**: a fist-sized floating beetle bot, bronze, 2-4 in a flock. [`security_drone`] |
| E2 | Gunner drone frames | Hold distance (about 20-30 m, memory), fire aimed shots at intervals, back off when you close in; medium health. | **Rail wasp**: a wasp-shaped hovering turret with a long needle gun. [`wasp_swarm` single] |
| E3 | Heavy ground-crawling or slow frames | Slow, thick armour, a sweep or heavy shot; best answered with grab-and-throw or a burst; medium-heavy health. | **Bellows crab**: a big slow armoured crab-walker with a mortar. [`crab`] |
| E4 | Turrets and fixed cannons | Fixed positions on buildings; shoot when you are in range; destroyed for mission goals. | **Post-gun**: a lantern-shaped gun on a post. [`turret`] |
| E5 | Mission targets (generators, dishes, servers) | Stationary, high health, no attacks; must be destroyed to open the way. | **Pylons and dish stalks** [`antenna_dish`] |
| B1 | Rival piloted frames (about six bosses, memory): speed duelist | Fast dashes round you, dodges your shots, strikes from behind; stunned by a burst at the right frame. | **Needle runner**: a slim spear-bodied air-racer machine in orange. New model. |
| B2 | Rival: ranged barrage frame | Hangs far away; fires volleys that arc; you close in by dash while shielded; weak to a hit while it reloads. | **Hailer**: a floating bell machine that rains drops. [`jellyfish` x2] |
| B3 | Rival: heavy brawler frame | Big slow arm slams and charges; open after each; grab-and-throw works. | **Grindstone**: an armoured giant of stone plates. [`stone_golem`] |
| B4 | Rival that needs more damage after the bar empties (second life) | The first bar empties, the boss stands up with new armour and a new move set (looked up for one boss). | **Twice-Born Husk**: a hollow suit that refills from a hidden core. [`haunted_armour`] |
| B5 | Rival that summons or deploys (decoy-countering) | Sends decoys; the real one is found by the decoy sub-weapon (looked up that a decoy beats one boss). | **Mirror drone mother**: a lantern-bodied drone that spawns look-alikes. [`security_drone` retinted brass] |
| B6 | Rival twin of the player's frame (the final boss) | Same moves as the player (dash, sword, burst, shield), faster; mirrors your build; two phases (memory). | **Dusk Mirror**: a dark copy-suit with ash-black plates and orange glow. New model. |
| N1 | Companion voice | No body; prompts, hints, mission text; reacts to hits and ranks. | **Pip**: a tiny floating lamp that talks in text lines. [`lantern`, no walking] |
| N2 | Civilians | Stand or flee in districts; can be hurt by stray hits; count on the rescue grade. | **Townsfolk** [`h_farmer`, `h_civilian`]: stroll and flee from shots. |
| N3 | Versus-mode bot | Picks a machine, locks on, uses the same moves as the player; difficulty set (memory). | **Match bot**: same duelist rules as the player. |

## 6. Goals and achievements

- Win: finish all areas and defeat the last rival. Lose: health at 0 restarts the area.
- Side goals: every rescue mission graded well, every sub-weapon found, high end rank, level cap.

Achievement kinds (ours): first lock-on kill; 10 flock kills in one area; first boss down; boss down without damage; a stunned-by-burst boss; use every sub-weapon once; grab-throw 5 enemies into each other; rescue mission with no wrecked building; an "A" rank; rescue mission fail-free; collect all glowstone in an area; reach level 10; beat the story under 3 hours; beat versus mode once; win versus with no damage; destroy a mission target in one burst; fly the map end to end; find every server; finish the game with a perfect end rank; dodge 50 shots with the booster.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and the word "Zone", "Enders" | New title: "Skyriders" (`library/prompts.json` record name) |
| The player machine and the pilot | **Skylark** suit, **Wren** the pilot (new character text) |
| The companion AI | **Pip** |
| The colony, its areas and districts | A floating sea-city on a storm planet, our own district names |
| Rival pilots and their machines (all names) | B1-B6 above, own names |
| Story, dialogue, ending | Our own story: a courier finds a suit; written fresh |
| Metatron ore, the sub-weapon names, program names | glowstone; our sub-weapon names (darts, mines, a decoy, a heal cloud) |
| Music and voices | our own, none copied |

Not-allowed list: every proper noun above; the original's area layouts and boss arena shapes; the original's cut-scenes; its music; the pilot's name and design; the final-boss twin concept is mechanics only and may be kept, but with a different look.

## 8. Match against what we already have

Base: neither base fits. The block sandbox has creature AI (sensing, ranged, windups) but is first person on foot and has no flight; the walking sim has a third-person camera and fixed levels but no enemies. Flight, lock-on and a dash all do not exist. Scores are for the nearest relative.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 chase camera | third-person follow camera, fixed offset, no orbit (walking sim) | 40 | Add right-stick/mouse orbit and auto-swing-back; flight needs a pitch follow. |
| M2 lock-on | `Mobs::pick` nearest creature under crosshair (sandbox) | 20 | New: lock a target, face it, circle it; no lock exists. |
| M3 free 3D flight | none (gravity 22, no fly mover; only the dragon flies) | 10 | New flight mover with thrust and hover; creatures' flyer set is not for the player. |
| M4 ascend/descend | jump key only | 15 | Two height buttons on the new mover. |
| M5 sword strike | melee: one hit every 0.45 s within 3.5 m (sandbox) | 40 | Needs a string of swings and a hit arc; port melee to the third person. |
| M6 energy shot | bow arrows and creature bolts (`bow.cpp`, `_shoot`) | 45 | Bolts exist; the player needs a no-ammo one with homing on the lock target. |
| M7 dash attack | none | 0 | New: a lunge at a locked target. |
| M8 burst | creature `area` data attack (radius, damage) | 40 | Player-usable area blast with a stun flag; the shape code exists. |
| M9 grab and throw | none | 0 | New: carry an enemy and throw it as a hurt object. |
| M10 teleport-behind | creature teleport (hit, random) | 30 | Reuse the puff and jump, aim it behind a target. |
| M11 booster dodge | none | 0 | New: short velocity burst with a cooldown. |
| M12 shield | armour points only | 10 | New: timed block that stops bolts. |
| M13 sub-weapons | items with `dmg`, bow ammo use (`items.json`) | 35 | Several ammo-limited weapons as items; behaviours are new except bolt and burst arrows. |
| M14 unlocking sub-weapons | key items open gateways (`opens`) | 30 | Same record-driven key idea. |
| M15 decoy | none | 0 | New. |
| M16 sniper | bow full draw 12-38 m/s | 40 | A tuned long shot. |
| M17 health pickups | food heals hunger, health heals by hunger | 30 | New direct heal pickup; the pickups exist (hearts). |
| M18 health bar | 20 hearts, death bundle | 50 | Re-skin the bar; keep death. |
| M19 level marker over enemies | none (only a boss bar) | 20 | World-to-screen marker needs the projection the editor uses. |
| M20 boss bar | boss bar within 40 m | 80 | Works; add a second life. |
| M21 experience and levels | xp orbs and levels, but nothing spent | 55 | Add stats that rise per level. |
| M22 overworld map | `next` level chain, no map | 25 | New hub scene with area picks. |
| M23 companion hints | HUD short messages | 35 | Text lines from a script; no voice. |
| M24 fetch missions | gates and chests | 25 | New mission flags and pickups. |
| M25 hazard fields | lava `harms` block | 40 | Area hazard turned off by a destroyed target. |
| M26 rescue missions | none | 0 | New mission type with timers and grades. |
| M27 protect buildings | none | 5 | Count of destroyed props. |
| M28 ranks | achievements counters | 40 | A rank from stats; data. |
| M29 pause map | pause menu | 30 | Add an enemy list. |
| M30 cut-scenes | none | 0 | Still-image text scenes at best. |
| M31 versus mode | none | 0 | New bot and a menu. |
| M32 save | sandbox save only | 40 | Walking-sim progress save is `levels.json` only. |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 flock drones | `wasp_swarm` model, flyer set; AI cannot fly in 3D | 35 | Model done; needs 3D chase AI. |
| E2 gunner drones | ranged creature range 6-11 m | 50 | Data change plus a flyer mover. |
| E3 heavy crabs | `crab` model, hostile hit | 55 | Add the sweep attack. |
| E4 turrets | `turret` model; no fixed-gun AI | 40 | New immobile ranged AI. |
| E5 mission targets | none | 15 | Health-only props with a goal flag. |
| B1 speed duelist | none | 10 | New dodge-and-strike AI. |
| B2 barrage boss | dragon breath fan | 50 | Reuse the fan of bolts. |
| B3 brawler | boss slam and shove | 55 | Already coded, unused; model exists. |
| B4 second life | none | 10 | New phase code. |
| B5 decoy summoner | none | 5 | New. |
| B6 mirror twin | none | 5 | New. |
| N1 companion | HUD messages | 30 | Text lines. |
| N2 civilians | villager wander and flee | 55 | Add being hurt. |
| N3 versus bot | sandbox bot | 20 | New duelist bot. |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Hub map of areas | fixed levels with `next` | 25 | New picker. |
| Open 3D air volume | fixed level boxes, ceiling none | 30 | Level volume with a ceiling. |
| Destructible districts | block break | 25 | Voxel breaking exists, not for props. |
| Pause map and overworld UI | pause menu | 30 | New screen. |
| Ranked ending | achievements | 40 | Data plus a text ending. |

Counts: mechanics 32, AI 14, features 5 = 51 rows. At 80 or more: 1 of 51 (2%).

## 9. To build (everything under 80)

Code
1. Free 3D flight mover with hover, ascend/descend and a booster dodge (lifts M3, M4, M11, E1, E2).
2. Lock-on and an orbit camera that follows in 3D (lifts M1, M2, M7).
3. Player combat in third person: sword string, energy shot, dash, burst, grab-and-throw (M5-M9).
4. Player-usable sub-weapons with ammo, plus decoy and heal items (M13-M17).
5. Third-person enemy AI for flyers: chase, circle, keep range, boss second life and mirror twin (E1-E3, B1-B6).
6. Mission system: tasks from a companion, fetch targets, hazard fields, rescue grades and ranks (M23-M28).
7. Overworld hub and a versus mode with a bot (M22, M31, N3).

Model / art
- Player flying suit, mirror twin, needle runner (new models).
- Mission props: generators, dishes, servers (re-tints of `antenna_dish`).
- picture wanted: the colony map screen layout as our floating sea-city.
- picture wanted: the target-lock reticle and level markers.

## 10. Not verified

- Looked up: Wikipedia main page and game page (gameplay overview, release dates, versus mode, ranks); a PS2 blog review (controls, length, sub-weapon use, mission types); a web search summary of GameSpot (three enemy kinds, sub-weapon names).
- Still from memory: stick direction names beyond the blog, number of areas (6-8), number of bosses (6-8), string length of sword hits, shield duration, save method, the camera lock switch, the exact enemy kinds, versus bot difficulty, death result (all marked above).
- Our project: all scores from `library/titles/WHAT_WE_HAVE.md`; no code opened.
- For the owner to decide: the final boss is a twin of the player's own machine; I kept the mechanic and changed the look. One page contained text aimed at AI readers; ignored.
