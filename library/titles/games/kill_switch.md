# Breakdown: Kill Switch (2003, single-player campaign, PS2/Xbox/PC)

Facts looked up: Wikipedia (Kill.switch page), a contemporary PS2 review (WorthPlaying), a search summary of previews. Everything marked "(memory)" is unconfirmed.
Our project facts: `library/titles/WHAT_WE_HAVE.md` only. The game is single player; no multiplayer mode exists.

## 1. Core idea

A third-person shooter where you spend most of the time pressed against cover. One button glues the soldier to a wall, crate or corner; from there you peek out to aim, or poke the gun round the edge and fire blind without exposing yourself. Enemies outnumber you (a reviewer said about five to one), shoot back with suppressive fire, dive behind their own cover and flush you out with grenades. Ammo is scarce, so you pick up what the dead drop. Health is a bar that refills a little if you hide, and medkits fill it. Cannot be removed: the stick-to-cover button, blind fire, peek-to-aim, scarce ammo taken from enemies, and AI that uses cover and pins you down.

## 2. Mechanics

Numbers marked (memory) are unconfirmed. Counts from the review: 14 weapons listed there (another summary says 16), six missions, two difficulties.

| # | Mechanic | How it works |
|---|---|---|
| 1 | Third-person shoulder camera | Camera behind and above the soldier; swings to the side of the shoulder that is exposed when aiming. |
| 2 | Free look and turn | Right stick/mouse turns the camera; the body follows when moving. |
| 3 | Walk and run | Run by default (memory); no stamina. |
| 4 | Crouch | Lowers the body; some low cover only works crouched (memory). |
| 5 | Stick to cover | One press near a wall, crate, pillar or corner puts the body flat against it; moving slides it along the cover's edge. |
| 6 | Cover hold and release | Release to step away; a fast tap rolls out sideways (memory). |
| 7 | Peek to aim | From cover, aim button leans the body out to show the torso and shoot; letting go snaps back. |
| 8 | Blind fire | From cover, fire button without aiming pokes only the gun out and shoots in the camera direction; spread is large, you take almost no hits. First of the genre to do it. |
| 9 | Cover that breaks | Light cover (wood, glass, thin metal) is shot apart over time (memory). |
| 10 | Aim assist | A reticle snaps to nearby enemies on a console pad (memory). |
| 11 | Headshots | Headshot does extra damage; turret shields can only be beaten with headshots (review). |
| 12 | Hit points as a bar | One life bar; no one-hit death from ordinary guns (review). |
| 13 | Partial regeneration | Waiting in safety refills part of the bar, the part depending on damage taken (review). |
| 14 | Medkits | Placed in easy-to-miss spots; fill the bar completely (review). |
| 15 | Weapon pickup | Walk over a dropped gun to take it; ammo from enemies matters because supplies run out fast (review). |
| 16 | Weapon carrying | Two main guns plus grenades (memory). |
| 17 | Ammo counts | Most guns carry about 150 rounds at most; one heavy gun only 25 (review). |
| 18 | Reload | A reload delay; reloading in cover is safe (memory). |
| 19 | Assault rifles | Several rifles with different rate, damage and sound (review lists seven rifle/SMG types). |
| 20 | Shotgun | Short-range spread; one is listed (review). |
| 21 | Machine gun | Heavy automatic gun, large magazine (review lists one). |
| 22 | Grenade launcher attachment | An under-barrel launcher on one rifle (review: M203). |
| 23 | Grenades, four kinds | Frag, mini, sticky, flash (review). Frag can throw enemies into the air. |
| 24 | Flash grenade | Blinds enemies so they point guns at the ceiling; can blind you at close range (review). |
| 25 | Rocket launcher | One-hit kill, appears only in the last stages, cannot be picked up (review). |
| 26 | Weapon sounds as information | Each gun has its own sound so you can tell what is firing at you (review). |
| 27 | Mission objectives | Assassinate a target, destroy things with explosives, reach a point; objectives differ per mission (review). |
| 28 | Timed stages | Two stages have a countdown (review). |
| 29 | Placing explosives | Walk to a marked target and plant a charge (memory). |
| 30 | Training mission | The first mission is a simulator that teaches cover, aim and weapons (review). |
| 31 | Difficulty | Normal and Hard (review). |
| 32 | Saving | Progress is saved only when a stage is finished; unlimited continues restart the stage (review). |
| 33 | Indoor/outdoor alternation | Stages alternate between interiors and open areas (review). |
| 34 | Vehicles as hazards | A gunship cannot be destroyed; you must stay out of its sight (review). |
| 35 | Turrets | Fixed guns with shields, sniper-accurate (review). |
| 36 | Scripted ambush | Enemies rush in at set points (memory). |
| 37 | HUD | Health bar, ammo count, reticle (memory). |

## 3. Themes and features

- Modern-war thriller tone; mission names show places: a desert city, a sea, a cold northern land, ruined temples, an underground base (review).
- A training simulator opens the game (review).
- Comic accents on enemy voices (a 1UP review quote relayed by Wikipedia).
- A story links the missions with cut-scenes (memory; not recorded here, see section 7).
- Two difficulty levels; no multiplayer; no co-op.

## 4. Level layout and count

- Six missions, each made of several stages (review); the Wikipedia-sourced summary says 15 scenarios (search summary).
- Style: linear route through rooms and yards. Each room has several pieces of cover facing the enemy's firing positions, a handful of enemies, then a door or gap to the next room.
- Stages alternate inside and outside; some are timed, some end on a destroy-or-assassinate target.
- Pacing: a cover room, then a scripted rush, then a short breather with a medkit, repeated. A harder final stage indoors.
- Progression is gated only by finishing the stage in order; the weapon set widens as missions go on, and the rocket launcher appears only at the end.
- Run length: about 8 to 10 hours at most (memory); a full run is short and replay on Hard.
- Never copied: the level maps, enemy placements, route and the final battle.

## 5. Everything with AI

All enemies share one cover-using AI. Our replacement model is a different kind of creature (not human soldiers) so the original look is not kept.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Rifleman | Fires bursts from cover, ducks behind it when hit, leans out to shoot at intervals of 2-4 s (memory); shouts warnings to others | `goblin` raider with a short crossbow (new colours) |
| E2 | Suppressor | Holds fire on your cover so you cannot peek; keeps firing until you are out of sight 3 s (memory) | `orc_brute` with a drum gun (new model: ring-fed gun) |
| E3 | Shotgunner | Runs close to flush you out; high damage under 6 m (memory) | `wolf` jaws-in-armour, charges (reuse `wolf`) |
| E4 | Grenadier | Throws a grenade at your cover after a pause; forces you to leave cover (review: grenades blast you) | `imp` throwing a bomb (reuse `bomb` pickup) |
| E5 | Sniper | Waits, one accurate shot, long reload (memory) | `bat` perched with a longbow (new model) |
| E6 | Shielded turret | Fixed gun, shield blocks front, only headshots kill; accurate (review) | `turret` plus a plate (reuse `turret`; plate added) |
| E7 | Heavy gunner | Slow, more health, big magazine (memory) | `stone_golem` with a cannon arm |
| E8 | Rocket trooper | Final stages only, one-hit kill rocket, fires from cover (review) | `armoured_ogre` with a launcher (new part) |
| E9 | Helicopter gunship | Cannot be destroyed, patrols and fires; you must avoid its sight (review) | `hover_mine` giant, sweeping light (reuse `security_drone`) |
| E10 | Target to assassinate | Stationary or slow chief, guarded; dies from several hits (memory) | `s_gent` chief (people body) |
| E11 | Allies in the story | Scripted friends on radio, not fighters (memory) | none; radio text only |

AI rules to keep: enemies take cover when hit or reloading, call out to each other, move to better cover when flanked (memory), stay at their post otherwise, throw grenades at your cover, and fight five to one.

## 6. Goals and achievements

Win: finish all stages of all six missions. Lose: health reaches zero; the stage restarts with unlimited continues. Timed stages fail on the clock.
Achievement kinds: finish the training; first blind-fire kill; first headshot; first headshot on a shielded turret; kill with a grenade; survive a gunship pass without being shot; use every weapon; finish a mission without a medkit; finish a mission on Hard; finish a timed stage with time left; destroy all explosive targets; pick up enemy weapons ten times; kill from cover without leaving it; finish a stage without being hit; use a flash grenade; finish the game.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, the "Offensive Cover System" name | Our name: "hug cover" (section 8 build) |
| The story, characters, soldiers, cut-scenes | New story about a thief crew in a toy fortress; new people bodies (`s_*`/`h_*`) |
| The six missions' maps and their order | New rooms from style rules in section 4 |
| Real gun names (M4, AK47, HK, M203) and real brands | Made-up gun names (`kiln rifle`, `stub gun`, `chain gun`) |
| Enemy soldiers and voices | Creature replacements in section 5 |
| Music and voice lines | Our music loops and new lines |

Not-allowed list for the builder: no real weapon names, no copy of any mission map, no enemy placements, no story, no cut-scene text, no original sounds.

## 8. Match against what we already have

Base: block sandbox (`sandbox.cpp`, `creatures.cpp`, `survival.cpp`): the only base with combat, health, enemies. First person only. No third person there, no cover.

Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Third-person shoulder camera | Walking-sim follow camera | 20 | Fixed offset only; sandbox is first person. Needs shoulder offset and aiming in sandbox. |
| 2 Free look | First person mouse look | 40 | Orbit camera needed. |
| 3 Walk and run | Sandbox walk 4.3 m/s | 70 | Add run speed in data. |
| 4 Crouch | None | 0 | Write it. |
| 5 Stick to cover | None | 0 | Write it: snap to wall, slide along edge. |
| 6 Cover hold and release | None | 0 | With row 5. |
| 7 Peek to aim | None | 0 | Camera lean. |
| 8 Blind fire | Bow aiming | 10 | Write it. |
| 9 Cover that breaks | Block breaking by area attack | 30 | Damage to blocks from bolts. |
| 10 Aim assist | `Mobs::pick` ray | 20 | Add snap. |
| 11 Headshots | Hit box 0.8 x 1.8 m, no zones | 10 | Add head zone. |
| 12 Hit points | Player health 20 | 70 | Rescale. |
| 13 Partial regeneration | Heal at hunger 18+ every 3 s | 40 | Replace by damage-based refill. |
| 14 Medkits | `medkit` model, food heals | 60 | Pickup that sets health. |
| 15 Weapon pickup | Pickups exist, drops exist | 55 | Dropped guns on death. |
| 16 Weapon carrying | 36 slots, hotbar | 70 | Limit to two. |
| 17 Ammo counts | Arrow stack 1 per shot | 50 | Per-gun ammo and HUD counter (no ammo counter now). |
| 18 Reload | None | 0 | Write. |
| 19 Assault rifles | Bow only ranged | 30 | Auto fire gun on bolt code. |
| 20 Shotgun | None | 20 | Fan of bolts like boss volley. |
| 21 Machine gun | None | 20 | Rate-of-fire gun. |
| 22 Grenade launcher attachment | Burst arrow 6 dmg r 3 m | 50 | Arc projectile. |
| 23 Grenades | `bomb` model; boomer blast | 50 | Thrown arc item. |
| 24 Flash grenade | None | 0 | Needs screen flash and enemy blind state. |
| 25 Rocket launcher | Area attack | 40 | Projectile plus area. |
| 26 Weapon sounds | 54 sound ids (shoot etc.) | 70 | New sound variants. |
| 27 Mission objectives | Goal and achievements | 30 | Sandbox has none; walking sim has goal only. |
| 28 Timed stages | None | 0 | No clock. |
| 29 Placing explosives | Block place | 30 | Interact target. |
| 30 Training mission | None | 10 | Level data. |
| 31 Difficulty | None | 10 | tune data. |
| 32 Saving | Sandbox save | 50 | Save at stage end. |
| 33 Indoor/outdoor | Fixed level items | 40 | Build in editor. |
| 34 Vehicles as hazards | Dragon flyer | 40 | Reuse flyer. |
| 35 Turrets | `turret` model, ranged | 70 | Fixed ranged creature. |
| 36 Scripted ambush | Spawning only | 15 | Triggers needed. |
| 37 HUD | Sandbox HUD hearts | 60 | Bar and ammo. |

AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Rifleman | Ranged creature 6-11 m, bolt per 2.4 s | 55 | No cover seeking; add. |
| E2 Suppressor | Ranged | 30 | Needs fire-at-cover. |
| E3 Shotgunner | Hostile melee | 60 | Tune. |
| E4 Grenadier | Boomer area attack | 40 | Thrown arc. |
| E5 Sniper | Ranged | 50 | Long range and slow reload data. |
| E6 Shielded turret | `turret` | 65 | Front block, head zone missing. |
| E7 Heavy gunner | Zombie data | 70 | Data. |
| E8 Rocket trooper | Data attack | 55 | Projectile area. |
| E9 Gunship | Dragon | 45 | No invulnerable flyer; tune. |
| E10 Target to kill | Boss bar | 60 | Data. |
| E11 Allies | Pets | 20 | Scripted radio only. |

Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Six missions of rooms | Fixed level of items | 30 | Level chain `next` exists unused. |
| F2 Room, rush, breather pacing | None | 10 | Design only. |
| F3 Saves at stage end | `levels.json` | 40 | |
| F4 Two difficulties | None | 10 | |
| F5 Achievements | achievements.cpp | 70 | Data. |
| F6 Auto-player | Sandbox bot fights | 30 | Must learn cover. |

Counts: 37 mechanics + 11 AI + 6 features = 54 rows. At 80 or more: 0 of 54 (0%). Honest, since no row reaches 80 on a first-person block base.

## 9. To build (everything under 80)

Code
1. Third-person aim camera and cover system: stick, slide, peek, blind fire (lifts 1, 2, 5, 6, 7, 8, 10).
2. Gun framework: per-gun ammo, reload, auto fire, shotgun fan, headshot zones, HUD ammo counter (lifts 11, 17-21, 37).
3. Cover-using AI: take cover, suppress, flank, throw grenades (lifts E1, E2, E4, E5).
4. Thrown arcs: grenades, launcher, flash (lifts 22-25).
5. Mission frame: objectives, timers, triggers, ambush, stage save (lifts 27, 28, 29, 36, 32, F1-F3).
6. Damage-based regeneration, medkits, dropped guns (lifts 13-15).
7. Shield front and invulnerable flyer variants (lifts E6, E9).

Model / art
- Armed enemy set: new raider models with guns (`orc_brute` plus drum gun, `bat` sniper).
- Gun models: rifle, stub gun, chain gun, shotgun, launcher (picture wanted: gun models, held in hand).
- Cover props: low walls, crates (reuse `crate_stack`, `road_barrier`).
- Shield plate for `turret`.

## 10. Not verified

- Looked up: Wikipedia (mode, cover and blind fire, single player), WorthPlaying review (weapon list, six missions, difficulty, turrets, gunship, health, saving, enemy ratio, timers), a search summary (16 weapons, 15 scenarios).
- From memory: run length, crouch, reload, carried weapons, enemy timings, aim assist, sniper, grenadier, rocket trooper stage, ally radio, breakable cover, planted charges, HUD, cut-scene story.
- Conflict: review lists 14 weapons, another summary says 16.
- Nothing read in our code; scores come from `WHAT_WE_HAVE.md`.
- Trademark behaviour: blind fire and cover are the genre's identity; kept, renamed. Owner decides.
- Page text addressing the reader: none seen.
