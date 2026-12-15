# Breakdown: Ace Combat 04: Shattered Skies (2001, single player campaign plus 2-player split-screen versus)

Facts looked up on Wikipedia (release, 18 missions, 21 aircraft, difficulty note) and the Ace Combat wiki on wiki.gg
(structure, ranks, weapons, trial missions, aces, superweapons, Return Line). Our side from `WHAT_WE_HAVE.md`.
"(memory)" = not confirmed.

## 1. Core idea

An arcade flight-combat game: you fly a jet through air-to-air and ground-attack missions on a rolling map, lock missiles
on to enemies shown on a radar, and shoot with a machine gun. Planes are bought with mission credits, each with its own
speed, turning, armament and one chosen special weapon. A mission is a short objective chain with a timer and a score;
a rank follows. Remove the lock-on-and-missile dogfight, the buy-and-choose plane loop or the time-limited objective and it
is another game.

## 2. Mechanics

**Camera and view**
- **M1 Chase camera behind the plane**: follows with a little lag, switchable to a cockpit view; a free look button (memory).
- **M2 Target camera**: the view pulls toward the locked target when a button is held (memory).
- **M3 Radar**: round display of nearby air, ground and sea units; hidden aces show only when close.
- **M4 Cutscene studio interludes**: animated parallel story between missions.

**Flight**
- **M5 Arcade flight model**: pitch, roll, yaw, throttle, with an afterburner and a brake (memory for exact buttons).
- **M6 Infinite fuel**: no fuel; the source states infinite fuel.
- **M7 Stall**: speed too low for the plane causes it to sink and not turn (memory for exact rule).
- **M8 Return Line**: crossing the southern map edge repairs and rearms the plane (not on the top difficulty) and the mission timer stops.
- **M9 Fly-through areas**: tunnels and canyons can be flown through (stated).
- **M10 Easy and normal controller setups**: two control schemes.

**Combat**
- **M11 Machine gun**: unlimited-ish ammo (far more than a real plane); short range.
- **M12 All-purpose missiles**: lock on to air, ground or sea; standard ammo.
- **M13 Special weapon (SPW)**: one chosen before takeoff, air or ground type; each plane has one plus 1-2 more to buy; rockets, bombs, air-to-air and air-to-surface missiles.
- **M14 Lock-on**: the target cursor locks within a cone and range; held-fire to track (memory).
- **M15 Damage and health**: a health bar that drains; difficulty sets how many hits you take: on the easiest several missile hits, on the hardest one missile.
- **M16 Enemy missile warning**: a tone and a screen warning when locked on; flares or evasive roll avoids (memory).
- **M17 Wingman help**: allied squadrons fly and fight but cannot be commanded.

**Resources and progression**
- **M18 Credits**: earned by kills and score; buy aircraft and weapons.
- **M19 Aircraft shop**: 21 planes in classes (fighter, attacker, interceptor, multirole, air superiority); each with up to 3 paint schemes.
- **M20 Paint unlocks**: 2nd skin from A/S rank on Normal or higher; 3rd skin by shooting down that plane's hidden ace.
- **M21 Secret plane**: unlocked by S rank on all Normal missions plus a second playthrough.

**World and mission rules**
- **M22 Mission structure**: 18 linear missions; some update their objective midway and reset the timer.
- **M23 Score and timer**: reach a score threshold in the time; keep scoring until time ends.
- **M24 Mission rank**: C to S, based only on score.
- **M25 Mission types**: air-to-air, ground attack, escort of friendly units, naval, base destroy.
- **M26 Hidden aces**: 18 in-mission enemy aces, only after clearing the campaign once, on Normal or higher; not on radar until close.
- **M27 Difficulty**: six levels (the wiki.gg page: very easy to ace; Wikipedia says four): enemy count, skill, damage threshold.
- **M28 Free mission and trial missions**: 5 trials (3 score attacks, 2 time trials: a ring race and a fight vs a squadron); each unlocks the next on rank B.
- **M29 Split-screen versus**: two players, dogfight or points on air, sea and ground targets.

**Saving and UI**
- **M30 HUD**: target cursor, distance, missile counts, radar, score and timer, speed and altitude, aircraft name.
- **M31 Save credits, ranks, aces after each mission.**

## 3. Themes and features

- Tone: serious war story told from the pilot seat; a nameless pilot with a call sign; a coalition against an invading state.
- A fictional world, with the real-world look of jets and cities.
- Radio chatter: allies and enemies talk during the mission; orchestral music.
- Missions with scale: a huge railgun site, a fleet at sea, a giant fortress.
- Four-seasons weather and time of day vary (memory).

## 4. Level layout and count

- **F1 Missions**: 18 in a line; each a single large map (about 100+ km square, memory) with markers.
- **F2 Mission length**: 5-15 minutes (memory); a score threshold in a timer.
- **F3 Map style**: open terrain with a few fixed bases, a coastline, mountains; the player starts at a runway or in the air.
- **F4 Mission updates**: some missions switch objective midway.
- **F5 Superweapon stages**: a long-range railgun array (8 gun mounts; 7 stay active) and a huge final fortress that fires missiles and drops rubble; two stages are built around them.
- **F6 Trial missions**: 5 small tests separate from the campaign.
- **F7 Order**: first learn air combat, then ground, naval, escort, then the two superweapon missions and the end.
- **F8 Replay loop**: higher difficulty and hidden aces after the first clear.

## 5. Everything with AI

Health: light = 1 missile or about 2 s of gun, medium = 3-4 missiles, heavy = 6+, boss = a long bar. Every aircraft in
the original is a **real aircraft** or a fictional jet in a real style; ours are new models: see section 7.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Basic enemy fighters | Fly in pairs or flights of 2-4, turn onto the player, fire a missile at range, dodge a missile by roll; light health. | **Dartwing** (new model: slim jet-like flyer with swept fins, a fictional shape, olive) |
| E2 | Better-equipped fighters | Same plus flares; two missiles at once; medium health. | **Dartwing mk2** (same, recoloured with a grey stripe) |
| E3 | Bombers | Slow big flyers on a route; drop bombs on ground targets; gun turrets (memory); heavy health. | **Whalekite** [`jellyfish` scaled up, new: broad flying wing with belly pods] |
| E4 | Attack aircraft | Dive onto ground targets and rocket them; medium health. | **Hornfin** (new model: stubby twin-tailed attacker) |
| E5 | Helicopters | Hover and strafe; slow; light health. | **Reedhopper** [`wasp_swarm` one wasp, enlarged: rotor insect] |
| E6 | Enemy aces (18) | Hidden until close; fly an aircraft type suited to the mission; higher skill: tight turns, missile dodge, flares; heavy health; killing one unlocks a paint scheme. | **Marked flyer**: same Dartwing/Hornfin with a coloured tail band; behaviour set high |
| E7 | Yellow-squadron-like named elite squad (trial mission) | Four fast fighters in tight formation, attack in turn. | **Banded four**: four Dartwing with a yellow-ish band |
| E8 | Anti-air guns and missile sites | Fixed; shoot aimed bursts or lock-and-fire at the player; light-medium health. | **Pillar gun** [`turret`] and **spike post** [`hover_mine` fixed] |
| E9 | Ground vehicles (tanks, trucks, convoys) | Drive routes at 40-80 km/h (memory); fire at low planes; light health. | **Haul carts** [`truck_pickup`, `cart`] and **walker** [`mech_walker`] |
| E10 | Ships and fleet | Slow; fire missiles and flak; heavy; one big flagship with high health. | **Barge line** [`boat_small` scaled up; flagship new: wide flat gun barge] |
| E11 | Ground bases and buildings (hangars, radar, fuel) | Destroyable targets with a health bar; some are mission-critical. | **Depot pieces** [`silo`, `fuel_tank`, `antenna_dish`, `barn`] |
| E12 | Railgun array (superweapon, 8 mounts) | Fixed giant guns fire long shells on a long timer at air targets in range; shells have a warning; must be destroyed one by one. | **Long guns** (new model: eight long barrels on a rotating ring) |
| E13 | Final fortress superweapon | Huge; fires missiles in salvos; rains debris; weak points on a timer. | **The Hollow Wall** (new model: floating fortress, see `idol_head` for face parts only) |
| E14 | Allied flights and wingmen | Fly on the player's wing, attack targets of their choice, call out, can be shot down in escort missions; not commandable. | **Friendly flights**: own jet model, new |
| E15 | Escorted ground and air units | Move on a route; die to enemy fire; mission fails if lost. | **Convoy carts** [`van_delivery`, `cart`] |
| E16 | Other player in split-screen | The versus mode needs a bot: flies a random pursuit, locks and fires at range, evades by roll when locked, repairs at the map edge. | **Rival bot** (Dartwing) |

## 6. Goals and achievements

- Win: complete each mission's objectives; finish all 18 missions. Lose: plane destroyed, protected unit lost, timer out.
- Achievement kinds: first kill; 10 kills in one mission; 100 kills total; first S rank; S rank on three in a row; all
  missions cleared; first ace down; all aces; hidden plane unlocked; buy a plane; buy a special weapon; clear without
  taking a hit; clear a mission without missiles (gun only); clear on top difficulty; use the Return Line; escort without
  loss; bomb-site cleared in under 5 minutes; finish a trial; all five trials; finish versus.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, nameless pilot's call sign, squadrons, villains, all character and unit names | New names in record text |
| Every real aircraft in the game (fighters, attackers, interceptors, multirole planes, the secret plane) and every real weapon name and plane designation | Fictional jets: own names, own shape set (table below) |
| The fictional world, its countries and map names | Our own world and place names |
| Each mission, its layout, objective chain and order | Mission kinds only; written new |
| The railgun array and the fortress | E12/E13: own designs |
| Music, radio lines, cutscenes | New composed music; our lines |
| Real brand names on planes (makers) | None; fictional makers |

Aircraft replacement list (all real aircraft in the game must go): each class gets 3-4 new fictional jets, e.g. a light
**fighter** (slim, twin fin), a heavy **interceptor** (long nose, high speed), an **attacker** (two thick engines, low speed),
a **multirole** (balanced), an **air-superiority** jet (large, twin-boom) and a **secret experimental** (forward-swept
wings). No real designation, real nose-art or real roundel. Each needs a "new model, flying" and a stat row of speed, turn,
armament, price. 21 in total.

Not-allowed list: no real aircraft names or silhouettes; no original missions; no story; no music; no original unit names;
no original superweapon shapes. Generic words (afterburner, missile, flare, radar) stay.

## 8. Match against what we already have

Base: neither. A flight game is not a walking sim or a block sandbox. All aircraft, flight physics, lock-on, missiles and
a mission timer must be built on a new base. Combat AI is first person only in the sandbox.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Chase camera | Third-person follow camera | 25 | Fixed offset; needs a flight rig with lag |
| M2 Target camera | none | 5 | New |
| M3 Radar | none (compass only) | 5 | New 2D HUD, positions of units |
| M4 Cutscene interludes | none | 0 | Film side; skip |
| M5 Flight model | none (no vehicles) | 5 | New plane physics |
| M6 Infinite fuel | genre rule | 80 | No fuel |
| M7 Stall | none | 0 | New |
| M8 Return Line | fall out of world respawn | 10 | Boundary rule new |
| M9 Fly-through areas | none | 5 | Collision |
| M10 Two control schemes | none | 0 | Options |
| M11 Machine gun | bow arrows | 15 | Needs a hold-fire stream |
| M12 Missiles with lock-on | `Mobs::pick`, bolts | 15 | Homing and lock are new |
| M13 Special weapons | `attacks` shapes | 15 | Data rows; effects new |
| M14 Lock-on cone | `looked_at` | 10 | New cone and range |
| M15 Damage and health | player health 20 points | 40 | Re-tune; hit threshold per difficulty |
| M16 Missile warning | boss windup alert sound | 15 | New warning tone and HUD |
| M17 Wingman help | pet follow | 10 | AI planes; new |
| M18 Credits | none | 5 | New currency |
| M19 Aircraft shop | `items.json` crafting | 15 | New shop screen |
| M20 Paint unlocks | `achievements.cpp` | 40 | Data plus skin switch |
| M21 Secret plane | achievements | 35 | Unlock rule |
| M22 Mission structure | `next` chain | 30 | Objective chains new |
| M23 Score and timer | none | 5 | New |
| M24 Mission rank | LEVEL CLEAR text | 15 | New |
| M25 Mission types | none | 10 | New objective types |
| M26 Hidden aces | none | 15 | Hidden spawn on condition |
| M27 Difficulty | `tune.json` | 50 | Data |
| M28 Free and trial missions | none | 5 | Menu |
| M29 Split-screen versus | none | 0 | Bot replaces second player |
| M30 HUD | sandbox HUD | 20 | New flight HUD |
| M31 Save | sandbox save | 25 | New save rows |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Basic fighters | `flyer` motion set | 10 | New flight AI |
| E2 Better fighters | same | 10 | New |
| E3 Bombers | none | 5 | New |
| E4 Attackers | none | 5 | New |
| E5 Helicopters | `wasp_swarm` model (no flying AI) | 10 | New |
| E6 Aces | none | 5 | New |
| E7 Elite squad | none | 5 | New |
| E8 Anti-air | `turret`, `ranged` AI | 40 | Fixed shooter exists in sandbox |
| E9 Ground vehicles | `truck_pickup` model, no vehicle movement | 10 | Route-follow |
| E10 Ships | `boat_small` prop | 5 | Moving ship; new |
| E11 Base buildings | props `silo` etc. | 35 | Destroyable targets are new |
| E12 Railgun array | `dragon` breath volley | 20 | Fixed long gun; new model |
| E13 Final fortress | `_boss`, `dragon` | 15 | Big boss |
| E14 Allied flights | pet | 10 | New |
| E15 Escorted units | none | 5 | New |
| E16 Rival bot | sandbox bot loop | 5 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Eighteen missions | `next` chain | 25 | Content |
| F2 Mission length | n/a | 30 | Data |
| F3 Map style | endless smooth world | 30 | Terrain exists but no height |
| F4 Mission updates | none | 5 | New |
| F5 Superweapon stages | none | 10 | New |
| F6 Trial missions | none | 5 | New |
| F7 Order | `next` chain | 30 | Data |
| F8 Replay loop | `levels.json` | 15 | New |

Counts: mechanics 31, AI 16, features 8 = 55 rows. At 80 or more: 1 of 55 (2%): M6.

## 9. To build (everything under 80)

**Code**
1. A flight base: plane physics, chase camera, speed, afterburner, bounds, Return Line, tunnels: M1, M2, M5-M10, F3.
2. Weapons: gun stream, lock-on cone, homing missile, special weapons, warning: M11-M16, E8.
3. Flying and ground AI: fighters, bombers, attackers, ground and sea routes, flares and evasion: E1-E10, E14-E16.
4. Mission engine: objective chain, timer, score threshold, update midway, rank, mission rank screen: M22-M25, F1, F2, F4.
5. Credits and shop, paint unlocks, hidden aces, difficulty, saves: M18-M21, M26-M28, M31.
6. Radar and flight HUD: M3, M30.
7. Superweapon bosses: E12, E13, F5.
8. Bot for the base and versus rival: E16, M29.

**Model / art**
- Twenty-one fictional jets (six classes), and enemy jets; picture wanted: front, side, top for one jet per class.
- Bomber, attacker, helicopter, fleet barges, flagship, long-gun array, fortress; picture wanted: the fortress, with a
  scale reference.
- Terrain kit: coast, mountain, runway, base; some pieces exist (`Level pieces`).

## 10. Not verified

- Looked up: Wikipedia (release dates, 18 missions, 21 aircraft, mission types, four difficulty levels, infinite fuel);
  Ace Combat wiki (six difficulty levels, ranks from score, 5 trial missions, 18 aces, special weapons, credits, skins,
  Return Line, Stonehenge 8 railguns with 7 working, Megalith). Sources disagree on difficulty count (4 vs 6); the wiki.gg
  value is used and the other noted.
- Still from memory: the flight controls and stall, lock-on cone, radar details, map sizes and mission lengths, weather and
  time of day, enemy health and speed numbers, the flares rule, free-look.
- Read in our project: only WHAT_WE_HAVE; no code opened.
- Owner decision flagged: the real-aircraft look is the game's draw; we keep the arcade behaviour and use fictional jets.
