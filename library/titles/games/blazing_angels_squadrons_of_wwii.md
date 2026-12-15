# Breakdown: Blazing Angels: Squadrons of WWII (2006, single player campaign plus online multiplayer, Xbox 360/PC edition)

Facts looked up on Wikipedia (developer, platforms and dates, 46 aircraft with star ratings, 16-player online, the later
PS3/Wii extras) and a web-search result summary of reviews (18 campaign missions, wingmen ordered with the d-pad, squad
of 2-3 AI wingmen; reviewers disagree). Our side from `WHAT_WE_HAVE.md`. "(memory)" = not confirmed. Only the 2006 first
game is covered: the PS3 and Wii versions added missions and motion controls; the sequel is a different game.

## 1. Core idea

An arcade fighter-plane game set in a large air war: you lead a small squad, fly through a chain of missions, dogfight,
shoot ground and sea targets and escort friendly units. The feel is easy and cinematic, not a simulator: plane flies
by pitch, roll and throttle, with a chase camera, a lock-on ring, and wingmen that you can order to attack a target or
cover you. Remove the squad orders, the arcade dogfight or the big battle set pieces and it is another game.

## 2. Mechanics

**Camera and view**
- **M1 Chase camera**: behind the plane, following with a little lag (memory).
- **M2 Cockpit and nose views**: first-person from the cockpit (memory).
- **M3 Target camera**: camera pulls toward a locked enemy while held (memory).
- **M4 Slow-motion kill mode**: a special view that slows time to pick an enemy off (memory; named "Ace" something).
- **M5 Radar**: round display of enemies, wingmen and targets (memory).
- **M6 Replay and cutscene interludes** (memory).

**Flight**
- **M7 Arcade flight model**: pitch, roll, yaw, throttle, with a boost and a brake (memory).
- **M8 Plane stall and spin**: at low speed the plane drops its nose (memory).
- **M9 No fuel**: fuel is not tracked (memory).
- **M10 Stay inside the map**: flying out of the area ends or warns, turn back countdown (memory).
- **M11 Terrain and water crash**: hitting the ground or the water destroys the plane (memory).
- **M12 Flying under bridges and through narrow gaps**: set trick sections (memory).

**Combat**
- **M13 Machine guns**: held fire, unlimited or very large ammo, tracer spread (memory).
- **M14 Special weapon(s)**: rockets or bombs, limited count; ground and sea targets (memory).
- **M15 Lock-on and aim assist**: ring on the nearest enemy; leads the target (memory).
- **M16 Plane health and repair**: health bar; a repair pickup or a wingman who is a mechanic repairs you (a review states an air mechanic wingman).
- **M17 Enemy aircraft behaviours** (see section 5).
- **M18 Wingman orders**: attack my target, cover me, break off (stated: orders from the d-pad; exact list memory).
- **M19 Wingman specialities**: each wingman has a role, such as repair or heavy attack (a review says special abilities).
- **M20 Fail if a protected unit dies**: escort missions (memory).
- **M21 Mission timer** (memory).

**Planes and progress**
- **M22 Aircraft roster**: 46 aircraft, each with star ratings for firepower, speed and hitpoints (stated).
- **M23 Unlock by progress**: new planes unlocked during the campaign (memory).
- **M24 Upgrades or paint**: unlocks of skins and weapon upgrades (memory).
- **M25 Choosing a plane**: the Wii version lets you; the 360 version does not (stated). We keep it as: per mission fixed plane.
- **M26 Score and medals**: ranking at the end of the mission (memory).
- **M27 Difficulty levels** (memory).

**Multiplayer (all other players must be AI)**
- **M28 Online head to head**: up to 16 players (stated).
- **M29 Online co-op**: players versus AI (stated).
- **M30 Team dogfights and objective modes** (memory).
- **M31 HUD**: reticle, lock marker, ammo, health, radar, objective text (memory).
- **M32 Save of progress per mission** (memory).

## 3. Themes and features

- Tone: heroic and cinematic war story told as a small unit's journey through famous theatres.
- Settings by kind: a coast with a fleet at anchor, a desert, an island chain, a city by a river, an icy north, a mountain valley, open sea convoys.
- Weather and time of day vary by mission (memory).
- Real people and battles appear in the original (all replaced).
- Chatter between wingmen and base during missions; orchestral music.
- Extras in other ports (not this edition): new missions, motion control.

## 4. Level layout and count

- **F1 Missions**: 18 (review summary).
- **F2 Map style**: a large open air space with a few fixed zones (a fleet, a base, a city); no walls except terrain and water.
- **F3 Mission length**: 5-12 minutes (memory).
- **F4 Mission kinds**: dogfight cleanup, ground strike, convoy escort, ship attack, bomber escort, defend a base, tail an enemy, a special chase.
- **F5 Order**: early missions teach flight, guns and lock; midway adds wingmen orders and bigger fleets; the last missions are largest set pieces.
- **F6 Set pieces**: big battles with many planes at once, some with a ship or tower to destroy.
- **F7 Gates**: missions in order; unlock planes on completion (memory).
- **F8 Replay**: replay any finished mission (memory).

## 5. Everything with AI

Health classes: light = 2-3 s of fire, medium = 6 s, heavy = 12 s or more, boss = very large. All aircraft in the
original are real WWII aircraft and are all replaced by fictional ones.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Enemy fighters (many kinds, one behaviour set) | Fly in pairs or groups, climb to turn onto the player, fire guns in bursts at range, break on a close lock; light-medium health. | **Dartwing** (new: slim fictional fighter, olive, swept fins) |
| E2 | Ace enemy fighters | Tighter turns, dodge the first lock, return fire; heavy health; marked by a colour. | **Dartwing, banded tail** |
| E3 | Enemy bombers | Slow, steady route, defensive gun turrets in an arc, drop bombs on a target; heavy health. | **Whalekite** [`jellyfish` large, plus belly pods] |
| E4 | Enemy dive bombers / ground attackers | Dive on a target, release, climb away; medium health. | **Hornfin** (new: stubby twin-tail) |
| E5 | Fighter escorts around a bomber | Stay near the bomber; peel off to attack when the player closes. | **Dartwing** pairs, shadow mode |
| E6 | Anti-air guns | Fixed; bursts at close planes, flak puffs at range; light health. | **Pillar gun** [`turret`] |
| E7 | Ships (small boats to large warships) | Slow; fire guns and flak; the large ones have many parts to destroy; heavy health. | **Barge line** [`boat_small` large; flagship new: wide flat gun barge] |
| E8 | Ground vehicles and convoys | Drive set routes; light health; some fire back. | **Haul carts** [`truck_pickup`, `cart`] |
| E9 | Ground bases and buildings | Destroyable targets with health; some have turrets. | **Depot pieces** [`silo`, `fuel_tank`, `barn`] |
| E10 | Wingmen (player's squad, 2-3, one a mechanic) | Follow in formation; attack the player's target on order; cover on order; the mechanic repairs when near; killed only in set missions. | **Friendly flights**: new model, three coloured sleeves |
| E11 | Friendly escort targets | Fly or sail a set route; die if hit enough. | **Convoy carts** [`van_delivery`, `cart`] |
| E12 | Friendly bombers to protect | Slow route, turret fire; fail if lost. | **Whalekite**, friendly paint |
| E13 | Fixed boss weapon or giant vehicle in the last missions | Big, with parts; slow fire patterns; weak points. | **The Hollow Wall** (new: floating fortress) |
| E14 | Online rivals | AI bots: pick a nearest rival and chase; evade a lock with a roll; use a special weapon when close; avoid map edge; in team modes protect the objective. | **Rival bots** (Dartwing, bright bands) |
| E15 | Online co-op teammates | AI wingman: follows the player, attacks the player's target, covers. | **Friendly flights** |
| E16 | Friendly base chatter / air traffic | Non-combat; voice lines only. | Voice lines, ours |

## 6. Goals and achievements

- Win: complete each mission's goals, finish all 18. Lose: your plane destroyed, a protected unit lost, map exit, time out.
- Achievement kinds: first kill; 10 kills in a mission; 100 kills total; first ship sunk; first bomber down; clear a
  mission without being hit; clear without wingmen losses; use each wingman order once; use the slow-motion mode ten
  times; clear all escort missions; destroy a base with bombs in one pass; gold rank on one mission; gold on all;
  unlock a new plane; unlock every plane; win an online round; win with a team; fly through every narrow gap; finish the campaign.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the squad, the characters, wingmen names and voices | New names; **Friendly flights** |
| Every real aircraft (46) and real weapon names | Fictional jets (list below) |
| The real nations, battles, sites and people | Our invented world and places |
| Each mission, its layout and objective chain | Mission kinds only |
| Ships and tanks with real names | **Barge line**, **Haul carts** |
| Music, radio, cutscenes | New |

Aircraft replacement list: 46 real aircraft become 46 fictional jets grouped in 6 classes (light fighter, heavy fighter,
bomber, attacker, interceptor, experimental), each with star ratings for firepower, speed and hitpoints. No real
silhouette, roundel, tail code or designation.

Not-allowed list: no real aircraft names or silhouettes; no real nations or battles; no original missions; no story; no
music. Generic words (rocket, bomb, flak, radar, squad) stay.

## 8. Match against what we already have

Base: neither. A flight game is not a walking sim or a block sandbox. Flight, lock-on, missiles and AI planes are all new.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Chase camera | follow camera in walking sim | 25 | Add flight lag |
| M2 Cockpit view | first person eye | 30 | Re-place the eye |
| M3 Target camera | none | 5 | New |
| M4 Slow-motion kill mode | none | 0 | Time scale |
| M5 Radar | compass only | 5 | New HUD |
| M6 Cutscenes | none | 0 | Skip |
| M7 Arcade flight model | none | 5 | New |
| M8 Stall | none | 0 | New |
| M9 No fuel | genre rule | 80 | Skip fuel |
| M10 Map edge rule | fall out of world respawn | 15 | New |
| M11 Crash rule | none | 10 | New |
| M12 Narrow gap tricks | none | 5 | Level pieces |
| M13 Machine guns | bow arrows | 15 | Held stream new |
| M14 Special weapons | `attacks` data | 15 | Data, effect new |
| M15 Lock-on and assist | `Mobs::pick` | 10 | Cone new |
| M16 Health and repair | player health, healing | 45 | Retune |
| M17 Enemy behaviours | none | 5 | See AI rows |
| M18 Wingman orders | pet follow | 10 | Orders new |
| M19 Wingman roles | villager types | 10 | Data |
| M20 Protect fail | none | 5 | New |
| M21 Mission timer | none | 5 | New |
| M22 Roster of 46 | `items.json` | 15 | Stat rows plus models |
| M23 Unlock by progress | achievements | 40 | Rule |
| M24 Upgrades or paint | actor tints | 35 | Data |
| M25 Fixed plane | none needed | 80 | Config |
| M26 Score and medals | achievements | 30 | New |
| M27 Difficulty | `tune.json` | 50 | Data |
| M28 Head to head | none | 0 | AI replaces |
| M29 Co-op | pet | 10 | AI wing |
| M30 Team modes | none | 0 | New |
| M31 HUD | sandbox HUD | 20 | New |
| M32 Save | sandbox save | 25 | Rows |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Enemy fighters | `flyer` set | 10 | Flight AI |
| E2 Aces | none | 5 | Data |
| E3 Bombers | `jellyfish` | 10 | Turrets new |
| E4 Dive bombers | none | 5 | New |
| E5 Escorts | none | 5 | New |
| E6 Anti-air | `turret`, `ranged` | 40 | Fixed shooter exists |
| E7 Ships | `boat_small` prop | 5 | Moving ship |
| E8 Convoys | `truck_pickup` | 10 | Routes |
| E9 Bases | props | 35 | Destroyable |
| E10 Wingmen | pet | 10 | Plane AI |
| E11 Escort targets | none | 5 | New |
| E12 Friendly bombers | none | 5 | New |
| E13 Boss | `_boss`, `dragon` | 15 | Giant |
| E14 Rival bots | sandbox bot | 5 | New |
| E15 Co-op wings | pet | 10 | New |
| E16 Chatter | sounds | 20 | Lines |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Eighteen missions | `next` chain | 25 | Content |
| F2 Open air map | endless world, no height | 30 | Air space |
| F3 Mission length | n/a | 30 | Data |
| F4 Mission kinds | none | 10 | New |
| F5 Order | `next` | 30 | Data |
| F6 Set pieces | none | 10 | New |
| F7 Gates | `next` | 35 | Data |
| F8 Replay | levels.json | 15 | Menu |

Counts: mechanics 32, AI 16, features 8 = 56 rows. At 80 or more: 2 of 56 (4%): M9, M25.

## 9. To build (everything under 80)

**Code**
1. Flight base: plane physics, chase camera, speed, stall, bounds, crash: M1-M3, M7, M8, M10-M12.
2. Weapons and lock-on, slow-motion mode, radar, flight HUD: M4, M5, M13-M15, M31.
3. Enemy plane AI: fighters, aces, bombers, dive bombers, escorts, rival bots: E1-E5, E14.
4. Wingman AI and orders (attack, cover, repair): M18, M19, E10, E15.
5. Ground and sea AI: E6-E9, E11, E12, boss E13.
6. Mission engine: objectives, timers, ranks, unlocks, save: M20, M21, M23, M26, M32, F1-F8.
7. Bot that flies and fights: for the auto-player.

**Model / art**
- Fortyish fictional jets in six classes; bomber, dive bomber, ships, convoy, fortress.
- picture wanted: one jet per class, front/side/top.

## 10. Not verified

- Looked up: Wikipedia (developer, platforms and dates, 46 aircraft with star ratings, 16-player online, later versions
  adding missions and motion control); search summaries of reviews (18 missions, d-pad orders, 2-3 wingmen with a
  mechanic, plane counts differ between 38 and 46).
- Still from memory: all flight controls, camera views, the slow-motion mode, health numbers, mission length, upgrades,
  radar, difficulty, scoring, narrow-gap sections, the map-edge rule.
- Sites that refused: GamesRadar page text came back empty; Gamerevolution and Softpedia refused (403).
- Read in our project: only WHAT_WE_HAVE; no code opened.
- Owner decision flagged: real WWII planes are the game's draw; we keep the arcade behaviour with fictional jets.
