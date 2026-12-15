# Breakdown: Commando (1985, arcade, one player at a time with a two-player alternate mode)

Facts came from Wikipedia (game page and the web-search summaries of Capcom and arcade-history pages). Anything marked "(memory)" is not confirmed.
This is a small scrolling arcade game, so the file is shorter than the full-game depth floor; every enemy kind is still listed. Compared against `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A lone soldier walks up a vertically scrolling battlefield, firing a rifle in eight directions with unlimited ammo and throwing a limited stock of grenades straight up the screen. Waves of enemy infantry run and shoot from the top and sides. At the end of each area the scroll stops and a gate or fortress releases a final crowd of soldiers while a coward officer flees. Free prisoners on the way for points. Remove the always-moving forward scroll, the one-hit death and the grenade-over-walls rule and it stops being this game.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | Vertical scrolling top-down view | Camera looks straight down; the world scrolls up as the player advances; the player cannot walk back below the bottom edge of the screen. |
| 2 | Eight-direction walking | The player walks in 8 directions at one fixed speed; no run, jump or crouch. |
| 3 | Eight-direction rifle (shooting) | Unlimited ammo, fires in the facing direction (any of 8), bullets fly straight until they leave the screen or hit something. Rate of fire is set by presses (memory: fast tap). |
| 4 | Grenades (explosives) | Limited stock; thrown straight up the screen no matter which way you face; lands after an arc and bursts; clears cover and can hit several soldiers (Wikipedia). Starting count (memory: 4) and pick-up size (memory). |
| 5 | Grenade over walls (new mechanic) | Grenades fly over obstacles and rubble, so they hit enemies behind cover that bullets cannot reach (memory for exact rule). |
| 6 | One-hit death | One enemy bullet or blast kills the player; there is no health bar (memory). |
| 7 | Lives and extra lives | Extra life at 10,000 points, then every 50,000 up to 960,000, none after (Wikipedia). Start lives (memory: 3). |
| 8 | Cover and obstacles | Rocks, trees, sandbags and walls block walking and bullets; enemy fire is also blocked by them (memory). |
| 9 | Prisoner rescue (free the hostage) | Enemies march prisoners of war across the screen; shooting the guards or touching the prisoners frees them for bonus points (Wikipedia; amounts memory). |
| 10 | Area-end stop (new mechanic) | At the end of an area the scroll stops; a gate or fortress door pours out a final crowd; killing it ends the area (Wikipedia). |
| 11 | Fleeing officer (new mechanic) | A cowardly officer orders the soldiers out, then runs; shooting him in the back gives bonus points (Wikipedia; amount memory). |
| 12 | Area count (new mechanic) | Arcade: eight unique areas (Wikipedia). The NES port has 4 designs repeated for 16 levels (Wikipedia). The game ends at 140 levels or 35 loops (Wikipedia). |
| 13 | Scoring (score) | Points per kill, rescue and officer; no time bonus (memory). |
| 14 | Dying resets position (new mechanic) | After a death the player restarts at the screen's bottom edge or a short way back (memory). |
| 15 | Hidden bunkers (ports only) (new mechanic) | Home ports hide underground shelters opened only by grenades, holding prisoners; the NES port adds a better gun, endless grenades and glasses that show the bunkers; lost on death (Wikipedia). Not in the arcade original. |
| 16 | Two-player alternate play | The arcade supports 2 players taking turns (search summary). |

## 3. Themes and features

- Modern jungle and desert war, from the player's point of view: a one-man infiltration of an enemy base. Our theme: a lone scout cutting through a bandit-held wasteland (no soldiers, no real nations).
- Tone: fast and tense, no story; score chasing.
- Bonus rescue and hidden bunkers; port-only power-ups.

## 4. Level layout and count

- Style: each area is one long vertical strip, open ground broken by rocks, trees, ditches, bridges, sandbag lines, ending in one walled gate or fortress.
- Count: 8 areas in the arcade original, looping with higher difficulty up to 140 levels (Wikipedia). Pace: 1-2 minutes of walking, then the gate fight.
- Connection: straight line, no branches, no level select.
- Gates: none; you must clear the end crowd. Run length: until all lives are used.

**Units in play order** (the original's own units; eight areas in two runs of four, then a loop; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Area 1: a jungle-edge forest strip with rocks, trees and sandbag lines, ending at a walled fortress gate (memory for the look) | about 8-10 screens tall (memory) | about 2-3 minutes (memory; 1-2 minutes of walking, then the gate fight) | rifle infantry, grenade throwers, the first prisoners, the gate crowd and the fleeing officer |
| 2 | Areas 2-4: rocky ground, river crossings with bridges, trenches (memory) | 8-12 screens each (memory) | 2-4 minutes each (memory) | motorcycle riders, foxhole gunners, more grenade throwers, trucks |
| 3 | Areas 5-8, the second run of four: desert ground, ruins and a final fortress (memory) | 8-12 screens each (memory) | 3-4 minutes each (memory) | mortar gunners, denser crowds, longer gate fights |
| 4 | The loop: areas 1-8 again, harder each time, up to the game's end at 140 levels (Wikipedia) | as above | 20-30 minutes a loop (memory) | faster and more shots, bigger crowds |

**Unit 1 for our build**: the first area, a jungle-edge forest strip about 8-10 screens tall ending at a fortress gate, rifle and grenades, about 2-3 minutes.

## 5. Everything with AI

Health class: every enemy dies in 1 rifle hit unless noted (memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Rifle infantry | Run in from the top and sides in loose groups, stop and fire a straight bullet at the player (memory), die in one hit, give small points. | **Scrap raider** [`goblin`]: small hunched raider in a patched cloak, dull green. |
| E2 | Grenade throwers | Stand back and lob grenades that arc and burst after a delay, hit the area near the player; one hit kills them (memory). | **Pot flinger** [`imp`]: red-grey imp hurling clay pots that burst on the ground. |
| E3 | Motorcycle riders | Race down the screen in straight lines at high speed, fire as they pass; one hit kills the rider (memory). | **Dust-rider** [`go_kart` prop on a `goblin`]: goblin in a rattling go-kart with a flag, tan. |
| E4 | Soldiers in foxholes or behind sandbags | Stay fixed behind cover, pop up to shoot, only hit by grenades or a clear line (memory). | **Burrow mole** (new model): stubby mole with a leather cap, peeks from a dirt mound. |
| E5 | Bazooka or mortar gunners | Fixed, slow shots that land at the player's place after a delay (memory). | **Mud mortar** [`turret`]: stone cannon pot on a post, painted brown. |
| E6 | Gate crowd | At area end, soldiers stream out of the gate door in pairs until a quota is cleared (Wikipedia). | Gate spawner using **Scrap raider** until the quota is done. |
| E7 | Cowardly officer | Appears at the end gate, shouts, then runs off the top of the screen; a hit in the back scores bonus (Wikipedia). | **Fussy chief** [`s_gent` at a smaller size]: top-hatted chief in a purple coat that flees. |
| E8 | Prisoners and guards | A line of prisoners walks across the screen under guard; free them by killing the guards then touching them (Wikipedia). | **Villagers** [`h_farmer`] walked in a rope line by 1-2 Scrap raiders. |
| E9 | Trucks and vehicles (memory) | Heavy trucks cross the screen at a fixed speed and cannot be shot, only avoided or killed by grenade (memory). | [`cargo_container` on wheels, retinted] ox-cart style carrier. |

## 6. Goals and achievements

- **Goal**: reach the end of each area, rescue prisoners, shoot the officer, survive as long as possible.
- **Win**: an area is won when the gate crowd is cleared; the game has no ending (it loops up to 140 levels).
- **Lose**: the game ends when lives run out.

**Unit 1 must-complete** (each one a check can tell is done):
- walk the first area's strip from the bottom to the gate stop;
- kill at least 20 soldiers on the way;
- free one prisoner line;
- clear the gate crowd's quota so the area ends;
- lose no more than the starting lives.
Achievement kinds: clear area 1; clear area 4; clear area 8; first prisoner freed; 10 prisoners freed in one run; officer hit; 50 kills; 200 kills; grenade multi-kill (3 in one burst); earn the first extra life; win with no death; clear an area without throwing a grenade; clear an area without being hit; loop the game once; find a hidden bunker; reach 100,000 points; reach 500,000 points; all prisoners of one area freed; win with a score above 960,000; 10 officers hit.

## 7. What must be renamed or redesigned

| The original's own | Our replacement |
|---|---|
| Super Joe, the soldier hero, the title "Commando" | **Scout** (new hero model, a lone ranger in a wide hat); title "Wasteland Scout" |
| The specific enemy units' uniforms and the enemy nation | Scrap raiders and raider clans, brown and grey |
| Specific stage layouts, order of obstacles and gate designs | Our own strip layouts built from rules in section 4 |
| Music and sound effects | Our `music_walk` loop and shot sounds |
| Item and bonus lists (glasses, machine gun, grenade upgrade) | Our own kinds: lens charm, fast gun, endless pot-bombs |

Not-allowed list for a building agent: copy of any specific area, the specific title, hero, enemy faces and sprites, any tune.

## 8. Match against what we already have

Base: the walking sim is the base for scrolling and movement (top-down is possible via `cam.offset`; no record has used it); combat AI exists only in the block sandbox (first person). (30 Nov 2026: stale. The walking sim now has the top-down camera with eight-way moves, the forced-scroll stage's window mode, walking-sim combat, guns with thrown frags, enemy waves and HUD widgets; rows rescored.)

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Vertical scrolling top-down | top-down camera; forced-scroll "window" mode (back edge pushes) | 70 | Scroll that moves only as the player walks up new |
| 2 Eight-direction walking | top-down `"move": "eight"` | 90 | Tune speed |
| 3 Eight-direction rifle | guns (walking sim with combat), top-down `aim` | 70 | Snap to the 8 headings |
| 4 Grenades | guns `frag` thrown, 2.2 s fuse, blast | 70 | Always thrown up the screen |
| 5 Grenade over walls | guns projectile with gravity | 30 | Lob that passes over cover new |
| 6 One-hit death | walking-sim combat `health` 1 | 70 | Record data |
| 7 Lives and extra lives | HUD `icons` (lives row) | 50 | Extra lives by score new |
| 8 Cover and obstacles | fixed level boxes (walls stop bullets in guns) | 75 | Data |
| 9 Prisoner rescue | `escort-rescue` (extras_b: state only) | 30 | Walking line and free-on-touch |
| 10 Area-end stop | forced-scroll `length`; waves `win` | 50 | Stop the scroll and the gate quota |
| 11 Fleeing officer | passive flee 2.2x speed | 55 | Flee on spawn, bonus if hit |
| 12 Area count and loop | `next` chain; waves `endless` scaling | 45 | Chain of fixed levels with higher difficulty values |
| 13 Scoring | `score-counter` (HUD var raised by kills and pickups) | 75 | Rescue and officer points |
| 14 Death reset | forced-scroll fail (put back on the stage, `grace` 1 s) | 60 | Back a short way |
| 15 Hidden bunkers | none | 5 | Optional; skip |
| 16 Two-player turns | none | 0 | Skip; one bot or human |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Rifle infantry | walking-sim combat ranged creatures; guns `armed` | 70 | Groups run in from the top |
| E2 Grenade throwers | guns `armed` with a lobbed kind | 55 | Delay and area |
| E3 Motorcycle riders | none (no fast straight runner) | 10 | A run-line behaviour |
| E4 Foxhole gunners | static `turret` model, no cover logic | 20 | Fixed shooter with pop-up timing |
| E5 Mortar gunners | data attacks ranged | 45 | Delayed-landing shot |
| E6 Gate crowd | waves (`points` spawner, `list`, `win`) | 70 | Spawn from the gate door |
| E7 Officer | passive flee | 55 | Flee off the screen |
| E8 Prisoners and guards | villager | 20 | Walking line plus free-on-touch |
| E9 Trucks | none | 5 | Heavy crossing prop that kills on contact |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Forward scroll strip | forced-scroll window stage | 65 | One long strip; no back |
| F2 Eight areas | `next` chain | 40 | Eight records chained |
| F3 End gate | `goal_arch`, `gate_tower` models | 70 | Models exist; behaviour does not |
| F4 HUD (score, lives, grenades) | HUD widgets (`label`, `icons`, `counter`) | 75 | Data |
| F5 Desert and jungle ground | biomes dunes, forest textures | 70 | Reuse textures and biomes |
| F6 Sound | `shoot`, `explosion`, `hit`, `music_walk` | 85 | Reuse ids |
| F7 Auto-player | walking-sim auto-player hunts waves; forced-scroll bullet dodging | 55 | Up-screen run and rescues |
| F8 Achievements | achievements.cpp | 70 | New list, new counters (kills, prisoners) |

Counts: mechanics 16, AI 9, features 8 = 33. At 80 or more: 2 of 33 (6%: 2, F6).

## 9. To build (everything under 80)

Code:
1. Top-down scroll that advances as the player walks up, on the top-down camera and walking-sim combat (lifts 1 70, F1 65, E1-E9).
2. Eight-heading aim and the over-cover lob (lifts 3 70, 4 70, 5 30).
3. Lives with score extra lives (lifts 7 50, 13 75, F4 75).
4. Spawner with quota and stop-scroll gate fight (lifts 10, E6, F2, F3).
5. Run-line vehicles and prisoner lines (lifts E3, E8, E9).

Model / art: new Scout hero, Burrow mole, Fussy chief tint, retinted cargo cart; picture wanted: a top-down strip showing cover pieces and the gate.

## 10. Not verified

- Looked up: Wikipedia (controls, 8 levels, extra-life thresholds, 140 levels, port items, officer, prisoners) and web-search summaries (release, 2 players).
- Still from memory: grenade start count and pick-up size, start lives, one-hit death, enemy kinds and their timings (E1-E5, E9), rate of fire, bonus amounts, truck behaviour, cover blocking bullets.
- Doubt: Wikipedia text says eight areas for the arcade; I could not cross-check on a second site.
- Read in our project: only WHAT_WE_HAVE.
- Rule note: a Capcom game's soldier-versus-soldier setup is generic; the officer gag is flagged for the owner to decide.
- 30 Nov 2026 deepen pass: one web search (Wikipedia, arcade-history and Hardcore Gaming 101 summaries): eight stages in two runs of four, then a loop. Added the unit table, unit 1 line and must-complete list, Goal/Win/Lose lines, catalogue words on section 2 names. New (memory): each area's look (forest edge, rivers, desert, ruins), screen heights and minutes, which enemy kinds each group of areas brings, the loop length. Rescored against WHAT_WE_HAVE (top-down camera, eight-way moves, forced-scroll window, walking-sim combat, guns, waves, HUD widgets, score counter): 1 40 -> 70, 2 70 -> 90, 3 25 -> 70, 4 30 -> 70, 5 10 -> 30, 6 40 -> 70, 7 5 -> 50, 8 60 -> 75, 9 20 -> 30, 10 30 -> 50, 12 40 -> 45, 13 5 -> 75, 14 20 -> 60, E1 50 -> 70, E2 40 -> 55, E6 35 -> 70, F1 45 -> 65, F4 20 -> 75, F7 15 -> 55; share at 80+ 3% -> 6%. This small arcade game stays near 170 lines (TEMPLATE allows 120-200).
