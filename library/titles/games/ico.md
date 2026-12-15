# Breakdown: ICO (2001, single player; the companion is AI)

Facts looked up on Wikipedia and a web-search summary of Giant Bomb and a fan wiki (page text itself not read). Numbers not found are marked "(memory)". Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A quiet third-person escape through one huge empty castle. A boy leads a frail girl from room to room by hand: he can climb, jump, push and pull, she can only follow, wait, make short jumps and open doors only she can open. Every puzzle is "how do both of us cross this?". Black creatures rise from the floor to drag her into a vortex; the boy cannot be hurt by them, only she can be lost. No HUD, no health, no score. Cannot be removed: the companion who needs you, the hand-hold, the castle that is one connected place, and the calm that breaks only when she is grabbed.

## 2. Mechanics

Camera and view
- **Camera**: third person, fixed per area but swivels to follow the pair; the player can pan a little to look around (Wikipedia).
- **No HUD**: no bars, no counters; the only feedback is sound, the companion's pose and the screen (memory).

Movement
- **Walk and run**: stick moves the boy; run speed about 5 m/s (memory).
- **Jump**: short jump; a longer running jump over gaps (memory).
- **Climb**: the boy climbs chains, ladders and ledges, hangs and shimmies; only he can climb tall barriers (Wikipedia).
- **Push and pull**: crates, blocks, levers and wheels move by pushing or pulling; used to build stairs, open gates and lower bridges (Wikipedia: push and pull objects).
- **Fall**: a drop from a great height sends you back to a save point (Wikipedia). The exact height is (memory), about 5-6 m.
- **Grip limits**: hanging by hands has no stamina meter (memory).

The companion
- **Follow or wait**: the player calls her to follow or sends her to wait at a spot (Wikipedia).
- **Hold hand**: while held she moves faster and is pulled along; both stay together (Wikipedia).
- **Lift**: the boy lifts her onto higher ledges; she jumps only short gaps (Wikipedia).
- **Her doors**: certain doors open only when she comes up to them; progress waits for her (Wikipedia).
- **Calls**: the player calls out and she answers; she walks to the voice (memory).
- **Her own nervousness**: she wanders to look at things and sits when idle (memory).
- **Two player extra**: after the game a local mode lets a second player control her with the same limits (Wikipedia). We skip it.

Combat
- **Weapon stick**: swung at the shadows; first a plank-like stick, later a magic sword that dispels them (Wikipedia, search summary). Mace and other pickups exist (search summary, details memory).
- **Combos**: simple strings of two or three swings (search summary).
- **The boy cannot be harmed by shadows** (Wikipedia). Falls and a lost companion are the only failures.

World rules
- **Shadow abduction**: shadows try to drag her into black vortexes when she is left alone long or stands in certain areas; the boy beats them off and pulls her out of the vortex (Wikipedia).
- **Game over**: fully swallowed vortex = restart from the last save point (Wikipedia).
- **Save benches**: stone benches; sitting on one saves and restores the screen (Wikipedia). Count (memory) about 10.
- **Moving world parts**: bridges lowered by levers, wheel-lifted gates, a mill, a tower of chains (memory).

Saving and UI
- **Save**: only at benches (Wikipedia).
- **Length**: one run takes seven to ten hours (Wikipedia).
- **Ending**: the escape runs past a collapsing bridge and a final chase; the boy must keep her hand (memory).

## 3. Themes and features

- A lonely, oversized, silent stone place that is both a prison and a puzzle.
- A soft, bright bloom in the light; no music while exploring, a few notes at benches and fights (memory).
- Two characters who cannot speak each other's language; no text is needed.
- Sparse rules, no collectibles beyond weapons; no side quests.
- Time of day fixed by the room; no clock (memory).
- Dread is only about losing the companion.

## 4. Level layout and count

- **Style**: one connected castle built as vertical towers, bridges, cisterns, a courtyard and an outer wall; rooms open back onto earlier rooms as shortcuts, so the same place is crossed from a new side (memory).
- **Count**: the number of areas is not stated by the sources I read; about 10-12 big rooms or sections (memory). Our target: 8 areas.
- **Pacing**: calm exploration, one gate or switch puzzle at a time, then a short shadow fight when the companion is left in the open or enters certain rooms.
- **Order and gates**: each area has one way on, locked by a switch, a lever, a bridge, or a door only she opens; weapons are picked up on the route (stick first, sword later).
- **Final chase**: the last area is a run back to the exit with the companion in hand.
- **Run length**: 7-10 hours in the original; ours 1-2 hours.

## 5. Everything with AI

Health/damage class: shadows die in 1-3 hits (light). They cannot hurt the boy, only abduct her.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The companion girl (ally, follows, waits, opens her doors, jumps short gaps, is lifted, held by hand, calls back) | Follows within about 2-3 m while "follow"; stays put while "wait"; moves faster when her hand is held; jumps only short gaps (about 1.5 m); needs lifting to ledges; opens her own door types by walking up to them; a short wait after a call, then she walks to him (memory on exact distances); idles by looking around; cowers when a shadow is near. | **Lantern sprite**: a slim, hooded seed-pod child with a green lamp-glow, new model. |
| E2 | Shadow creatures (humanoid, mostly walking) | Rise from a black pool in the floor in groups of 2-4 in certain rooms, run at her not at him, grab her and carry her to a vortex; he beats them off with a swing; light health; fade when hit; cannot damage the boy; keep trying until all are dispelled (memory on counts per wave). | **Mudlings** [`slime`]: grey-green jelly lumps that squelch up from mud pits and drag her into a mud pit. |
| E3 | Shadow creatures that fly or leap (a small share, memory) | Appear later; fly or leap across gaps to reach her; same grab; slightly higher health (memory). | **Wisp pods** [`spore_puff`]: squat puffballs that bound across gaps, same grab. |
| E4 | The vortex | A black pool in the floor that appears at the abduction spot; she sinks in if the boy does not pull her out in time (about 5-10 s, memory). | **Mud pit**: a round pit that opens in the floor (a drawing, no model). |
| E5 | The final boss (queen) | Hunts the pair in the throne room; ranged magic; uses the dark vortex; needs the magic sword; the companion helps by activating a mechanism (memory, details of the fight unverified). | **Bog witch** (new model): a tall wet-reed figure with a seaweed crown, boss. |
| E6 | The final-chamber guardian shadows (39 shadows, Giant Bomb summary) | A large number of shadows around the petrified girl; killed with the sword; each takes one or two hits. | **39 Mudlings** [`slime`] in the final room. |

Replacement note: the sword, stick and mace become **plank, brass rod and iron bar** (generic items).

## 6. Goals and achievements

- Goal: both reach the exit; lose: she is fully swallowed, or the boy falls from a great height.
- Achievements (our words): first call and answer; first hand-hold; lift her to a ledge; open her first door; first lever pull; first push of a crate; first sword swing; beat a wave of mudlings; pull her out of a pit; finish without a pit loss; reach each of the 8 areas; use every bench; run across the last bridge; finish in under 1 hour; finish with no falls; hold her hand through a whole area; finish without using the call button.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The boy, the girl, the queen, the castle and their names | A hand-held companion sprite, a bog witch, a moss keep (this file; new models) |
| The horns on the boy | None: our player is any streamer body |
| The specific castle layout, rooms, puzzle chains and the exact bench places | Eight new areas built from rules in section 4 |
| The shadow-creature look, the black vortex | Mudlings and mud pits |
| The ending sequence | New ending: the last bridge and the exit, ours |
| Its music and sound | Our own sounds (`assets/sounds`) |

Not allowed for a building agent: copying any room, puzzle order, name, horns, the black-smoke look, the girl's white dress, or the exact opening scene.

## 8. Match against what we already have

Base: **walking sim** (`game.cpp`: third person, fixed levels, goal, pickups, levers) with the companion logic moved from the **sandbox pet** (`creatures.cpp _pet`).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed swivelling camera | walking sim follow camera at `cam.offset` | 40 | Needs smoothing, room-set angles, wall push-in |
| M2 Camera pan | mouse look | 40 | Orbit a bit round the boy |
| M3 No HUD | text label only | 90 | Hide the label |
| M4 Walk and run | `game.cpp _move` | 85 | Tuning only |
| M5 Jump | `_move` jump | 80 | Tune height |
| M6 Climb | sandbox ladder only | 30 | Climb points, hang and shimmy |
| M7 Push and pull objects | none | 0 | Movable blocks with physics-lite |
| M8 Fall return | fall-out-of-world respawn | 55 | A drop-height rule |
| M9 Call and follow | sandbox pet follow beyond 3.5 m | 45 | Walking sim version, plus a wait mode |
| M10 Hold hand | none | 0 | Link two bodies, speed share |
| M11 Lift onto ledge | none | 0 | A lift move |
| M12 Her-only doors | `lever`, `door_dungeon` models; no triggers | 5 | A door that opens only for the companion |
| M13 Short-jump limit | none | 10 | Companion jump height rule |
| M14 Stick and sword melee | sandbox melee, one swing 0.45 s | 40 | Move to walking sim |
| M15 Shadow abduction | none | 0 | Creature steals the companion |
| M16 Vortex timer and game over | sandbox death bundle | 15 | Timer, pull-out, restart |
| M17 Save benches | sandbox save | 35 | Bench trigger in a fixed level |
| M18 Levers, bridges, wheels | `lever` model, no triggers | 10 | Triggers and moving parts |
| M19 Sparse sound | sound ids | 80 | Pick ids |
| M20 Boy invulnerable | none | 70 | Skip health, flag only |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Companion | sandbox pet (`_pet`): follows, fights | 45 | Needs wait, hand, door and jump rules |
| E2 Mudlings | `slime` neutral hop | 40 | New abduct-and-carry action |
| E3 Wisp pods | `spore_puff` | 35 | Add a gap jump |
| E4 Mud pit | none | 0 | A floor trap object |
| E5 Bog witch | none (boss code unused) | 10 | Boss ranged and magic |
| E6 Final 39 | spawning | 40 | Placed spawn of 39 |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Connected castle | fixed level `items` | 40 | Hand-built from models |
| F2 8 areas | `next` chain | 45 | A chain of fixed levels |
| F3 Gates, bridges | `goal`, no triggers | 10 | Trigger system |
| F4 Weapons pickup | pickup models | 35 | Equip item |
| F5 Final chase | none | 5 | Scripted pursuit |
| F6 Achievements | `achievements.cpp` | 85 | Data only |
| F7 Length 1-2 h | | 70 | Build content |

Counts: mechanics 20 + AI 6 + features 7 = 33 rows. At 80 or more: M3, M4, M5, M19, F6 = 5 of 33 (15%).

## 9. To build (everything under 80)

Code
1. **Companion AI** (lifts E1, M9, M10, M11, M12, M13): follow, wait, hold hand, lift, short jump, doors.
2. **Movable blocks and triggers** (lifts M7, M12, M18, F3): push, pull, levers, bridges, her-only doors.
3. **Abduction loop** (lifts E2, E3, E4, M15, M16): creature carries companion to a pit; pull-out.
4. **Climb and hang** (M6), **third-person camera rules** (M1, M2).
5. **Bench saves** in fixed levels (M17), **fixed-level chain** (F2).
6. **Boss and final chase** (E5, F5).

Model / art
- **Lantern sprite** (new). picture wanted: slim green-lamp seed-pod child, hooded.
- **Bog witch** (new). picture wanted: tall reed figure with seaweed crown.
- **Mud pit**, **mudling** art; **bench** (`well`-style stone seat).
- Castle pieces from existing level pieces (`pillar`, `bridge_segment`, `rope_bridge`, `lever`, `stone_arch_gate`).

## 10. Not verified

Looked up: Wikipedia (camera, companion rules, shadows, vortex, saves, length); Giant Bomb and a fan-wiki summary through web search (weapons, 39 shadows). Not reachable or not found: number of areas, bench count, fall height, boss fight detail, flying shadow variant, run speed, call distance (all "(memory)"). WHAT_WE_HAVE trusted; no code opened. Owner decision: the companion-held-hand idea is the signature; we keep the mechanic and change the look, which is flagged here.
