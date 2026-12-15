# Breakdown: Robotron: 2084 (1982, arcade, single player)

Facts looked up on Wikipedia (enemy roles, controls, lives) and web-search summaries of StrategyWiki-derived and fan pages (points, family bonus). Our side comes from `library/titles/WHAT_WE_HAVE.md`.
Anything marked "(memory)" was not confirmed.

## 1. Core idea
A twin-stick arena shooter on one fixed screen: the left stick moves, the right stick fires in 8 directions, at the same time. Each wave fills the arena with robots that swarm you, plus a few family members to rescue by walking into them. You clear a wave by destroying every killable robot; some things cannot be killed and must be dodged. Remove the two independent sticks, the crowd pressure or the rescue-for-points pull and it is a different game.

## 2. Mechanics
**Camera and view**
- **Fixed arena**: one screen, top-down, no scroll; a border wall around the playfield.
**Movement**
- **Move (twin stick aim)**: 8-direction, constant speed (no acceleration), player fast but not faster than a charging crowd late on (memory).
**Combat**
- **Aimed fire (twin stick aim)**: right stick fires in 8 directions; shots fly straight to the edge; a fast repeat, with a cap on shots alive at once (memory).
- **Contact death (new mechanic)**: any enemy touch, bullet, missile or electrode kills at once.
- **Hulk shove (knockback)**: shots only slow an indestructible Hulk and push it back.
**Resources**
- **Lives**: start count set by machine (memory: 3); extra life every 25,000 points (looked up).
- **Family (escort rescue)**: family members wander; touching one rescues it for a bonus that grows for each in a wave (1,000, 2,000, 3,000, 4,000, then 5,000 each), resetting on death or a new wave.
**World rules**
- **Waves (enemy waves)**: each wave is one screen of enemies and obstacles; enemies are grouped by kind within a wave to give it a theme (Wikipedia); clear all killable robots to go on; endless with rising counts. One source says waves 21-40 repeat after wave 40 (web-search summary; unconfirmed).
- **Wave pattern (enemy waves)**: most waves have Hulks (memory); every fifth wave is a Brain wave (web-search summary of a 1982 guide); Tanks first come in wave 7 and return in a loop of five wave types (web-search summary of a fan analysis).
**Scoring**
- Grunt 100, Prog 100, Brain 500, Cruise missile 25, Spheroid and Quark 1,000 (looked up); Enforcer 150 or 200 and Tank 200 or 300 (sources differ); Electrode and Hulk values from memory.
**UI**
- Score, hi-score, lives, wave number across the top.

## 3. Themes and features
- Human-extinction robot revolt; frantic, loud, relentless tone.
- Rescue-the-last-people subplot as a scoring pull.
- Single endless arcade mode.
- Twin-stick control as a signature feel.
- Attract mode and initials hi-score.

## 4. Level layout and count
- One arena, a wide rectangle on one screen with a black background (Wikipedia) and a coloured border (memory); same walls every wave.
- Waves differ only in what is placed and how many: a start wave of Grunts, then waves add Electrodes, Hulks, Brains, Spheroids, Quarks, Tanks in rising numbers (order and counts (memory)).
- A cycle of waves repeats with higher counts; no goals or gates besides "clear".
- Run length: from a minute per wave; runs last as long as lives.

**Units in play order** (the original's own units; sources in section 10). The arena is an abstract black field, not a kind of place, so no place word is used for any unit:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Wave 1 (abstract black arena) | about 15 chasers, 5 static hazards, 3 family (memory) | about 1 minute (memory) | twin-stick move and fire, crowd chase, static hazards, rescue bonus |
| 2 | Waves 2-4 | more chasers and hazards (memory) | about 1 minute each (memory) | unkillable shovers that kill family; spawner pods and floating shooters (memory) |
| 3 | Wave 5 | first converter wave | about 1-2 minutes (memory) | converters that turn family into chasers; wobbling homing missiles |
| 4 | Waves 6-9 | mixed themes | about 1-2 minutes each (memory) | tank-makers and bouncing-shot tanks from wave 7 |
| 5 | Waves 10-40 | five wave themes in a loop, counts rising | about 1-2 minutes each (memory) | a converter wave every fifth wave; nothing new, only more |
| 6 | After wave 40 | waves 21-40 again (one source, unconfirmed) | about 1-2 minutes each (memory) | endless |

**Unit 1 for our build**: wave 1, the single abstract arena with chasers, static hazards and three family members, about 1 minute.

## 5. Everything with AI
Health: light = one shot kills; heavy = unkillable.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| 1 | Grunts (large groups) | Chase the player by the shortest route, constantly, fast; one shot kills; crowd grows each wave; speed rises with wave (memory) | **Scrabblers** [`rat`]: small pear-bodied rats swarming |
| 2 | Hulks | Indestructible; slowed by shots only; wander and kill family on touch; do not target the player first (memory) | **Boulder oxen** [`stone_golem`]: slow stone golems |
| 3 | Brains | Hunt family members and turn them into Progs by touch; fire zigzagging homing missiles at the player; killable, 500 points | **Mind-bloom** [`floating_eye`]: floating eye ball; fires wobbling seekers |
| 4 | Cruise missiles | Wiggling path that seeks the player, die to a shot, 25 points | **Wobble darts** [`wasp_swarm` single]: small stingers |
| 5 | Progs | Former family, chase the player like Grunts, kill on touch, 100 points | **Hollowed** [`wrapped_shambler`] (the converted family look) |
| 6 | Spheroids | Roam the arena and spawn Enforcers, then vanish; 1,000 points | **Spore pods** [`spore_puff`]: round puffballs that burst into drones |
| 7 | Enforcers | Float, fire bullets at a random point about 10 pixels around the player on random curving paths; 150 or 200 points (sources differ) | **Drone motes** [`security_drone`] retinted |
| 8 | Quarks | Produce Tanks as they cross; 1,000 points; from wave 7 | **Hatch crates** [`treasure_mimic`]: wooden crates that open to release rollers |
| 9 | Tanks | Fire bouncing shots that ricochet around the arena; 200 or 300 points (sources differ) | **Rolling turrets** [`turret`] fixed-wheel; bouncing shots |
| 10 | Electrodes | Stationary, lethal on touch, killable for points; scattered at wave start | **Spike orbs** [`hover_mine`] stationary |
| 11 | Family members (3 kinds) | Wander at random; rescue by touch for bonus; die to Hulks or turn via Brains | **Villagers** [`h_farmer`, `h_builder`, `h_critter`] |

## 6. Goals and achievements
- **Goal**: survive and score as high as possible, rescuing family.
- **Win**: no ending; each cleared wave is a round won.
- **Lose**: lives run out.

**Unit 1 must-complete** (each one a check can tell is done):
- Destroy every killable robot in wave 1.
- Rescue at least one family member in wave 1.
- Keep at least one life to the end of wave 1.

Achievement kinds:
1. Clear wave 1. 2. Clear wave 5, 10, 20. 3. Rescue a family member. 4. Rescue 5 in one wave. 5. Earn the top rescue bonus. 6. Destroy 100 grunt-types in a run. 7. Kill a Brain. 8. Stop a conversion (kill a Brain before it reaches a family member). 9. Destroy every Spheroid before it spawns. 10. Clear a wave untouched. 11. Earn a bonus life. 12. Reach 100,000 points. 13. Survive 60 seconds in one wave. 14. Dodge a missile chain. 15. Clear a wave without firing at electrodes.

## 7. What must be renamed or redesigned
| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Robotron" and "2084" | Own title; section 5 |
| Robot enemy names and designs | Section 5 table |
| The human last family (mother, father, child) | Villagers (row 11) |
| Exact wave table, sounds, speech-style samples | Our own wave table; sounds from `sounds.json` |
| Sprite look | New PS1 models |

Not allowed for a builder: the title, the robot designs, the wave order, the original sound set.

## 8. Match against what we already have
Base: block sandbox for creatures and bolts; walking sim for the open ground. Neither has twin stick fire or crowds.

**Mechanics**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Fixed top-down arena | `cam.offset` above, solid walls | 50 | Fixed camera, boundary items |
| 8-direction move | WASD walking | 70 | Tune speed; make camera-independent |
| Aim and fire with a second input | Bow, first person | 20 | New mouse or arrow-key aim and rapid fire |
| Shots limited on screen | Bow arrows | 20 | New cap rule |
| One-hit death | Player health 20 | 20 | New instant-kill hit |
| Slow-only invulnerable Hulk | None | 0 | New |
| Lives | Death bundle | 10 | New |
| Family rescue by touch | Pickups | 50 | Touch-to-collect on a moving actor |
| Rescue bonus chain | None | 0 | Counter |
| Wave spawn and clear | Spawn pool | 30 | Fixed-count wave spawner |
| Extra life at points | None | 0 | Counter |
| HUD with score and lives | Hearts in sandbox | 20 | New HUD |

**AI things**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| Grunts (crowd chase) | `hostile` chase 16 m | 60 | Raise count; speed data |
| Hulks | `zombie`-like walker | 30 | Add invulnerable flag |
| Brains | `ranged` | 20 | Add conversion and homing |
| Cruise missiles | Bolts | 40 | Add wobble and homing |
| Progs | Hostile chase | 50 | Spawn from family |
| Spheroids | Spawner | 10 | New spawner creature |
| Enforcers | Ranged bolts | 40 | Random aim offset |
| Quarks | None | 0 | New |
| Tanks | Bolts | 20 | Bounce off walls |
| Electrodes | Hazard blocks | 30 | Static killer |
| Family members | Villager | 40 | Wander, rescue |

**Features and layout**
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| One arena | Fixed level | 60 | Arena items |
| Endless wave cycle | `next` chain | 20 | Wave counter and scaling |
| Wave themes (converter every fifth wave, tanks from wave 7) | none | 10 | Data table in the wave spawner |
| Achievements | Data lists | 70 | New counters |
| Sound | `shoot`, `hit`, `explosion` | 80 | Data |
| Look | PS1 | 80 | Data |
| Hi-score | None | 0 | New |

Counts: 12 + 11 + 7 = 30. At 80 or more: 2 of 30 (7%).

## 9. To build (everything under 80)
**Code**
1. Twin-input shooter: 8-direction aim and rapid fire with shot cap (mechanics 2, 3, 4, 5).
2. Wave spawner with scaling counts, wave themes and clear condition (mechanics 10; features 2, 3; AI 1, 6, 8).
3. Rescue and conversion system (mechanics 8, 9; AI 3, 5, 11).
4. Invulnerable and bouncing-shot enemy traits (AI 2, 7, 9, 10).
5. Score, lives, extra life HUD (mechanics 7, 11, 12).
**Model / art**
- All creatures reuse finished models (section 5).
- picture wanted: arena mock for wall and floor look.

## 10. Not verified
- Looked up: Wikipedia (enemy roles, controls, lives, extra life), search summaries of fan pages (grunt 100, brain 500, missile 25, prog 100, bonus chain, 25,000 life).
- From memory: Hulk behaviour detail, starting lives, speeds, shot cap, Electrode and Hulk point values.
- Deepen pass 30 Nov 2026: looked up Wikipedia (black background, enemies grouped by kind per wave) and web-search summaries of a 1982 magazine guide and a fan analysis (Brain wave every fifth wave, Tanks from wave 7 in a five-type loop, Spheroid and Quark 1,000, Enforcer and Tank values differ between sources, 40 waves then 21-40 repeat from one source only). Corrected the old every-fifth-wave line (it is a Brain wave, not a bonus wave). New (memory): wave 1 counts, what waves 2-4 add, minutes per wave, the border colour.
- Our side from WHAT_WE_HAVE only; no code read.
- Flag for owner: Hulk and Brain-conversion are signature mechanics; kept, look and names changed.
