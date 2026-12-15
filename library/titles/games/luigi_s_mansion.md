# Breakdown: Luigi's Mansion (2001, single player, the first game)

Facts looked up on Wikipedia and the Super Mario wiki (two pages, first 100,000 characters each). Edition: the 2001 GameCube game only; its Hidden Mansion mode is included, sequels and the 3DS remake are not. Numbers not found are marked "(memory)". Our project facts: `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A reluctant hero explores one haunted house room by room with a vacuum cleaner and a torch. Ghosts hide in dark rooms; you stun one with the light, then pull it in with suction while it fights back. Catching every ghost in a room lights it and makes its chests appear. Money, keys and hidden Boos are the collecting layer; four areas end in a boss. Cannot be removed: the vacuum-versus-struggling-ghost tug, the dark-room-to-lit-room reward, and the comic nervousness of the hero.

## 2. Mechanics

Camera and view
- **Camera**: third person, with fixed angles per room and a free look when aiming (memory).
- **Aim**: a second stick aims the vacuum and torch while moving (memory).

Movement
- **Walk and run**: slow cautious walk, no jump (memory); no sprint.
- **Doors and keys**: locked doors open with keys found in rooms (Wikipedia). Key count (not found; about 7-8, memory).
- **Floors**: three floors, an attic, a roof and a basement (Super Mario wiki); room count not stated, about 50 (memory).

The vacuum
- **Torch**: stuns a ghost; a stunned large ghost shows its heart, which must be sucked to take its hit points (Wikipedia, Super Mario wiki).
- **Suction**: the vacuum captures ghosts; ghosts with more hit points take longer and can escape while the hero is exposed (Wikipedia).
- **Small ghosts**: need no stun and no heart exposure (Super Mario wiki).
- **Large ghosts**: must be stunned first (Super Mario wiki).
- **Portrait ghosts**: non-boss ones have 100 hit points (Super Mario wiki).
- **Medals**: three elements, fire, water, ice; each lets the vacuum blow that element (Wikipedia, Super Mario wiki).
- **Element weaknesses**: three named ghosts need water, fire, ice (Super Mario wiki).
- **Masked ghosts**: their masks must be pulled off first (Super Mario wiki).
- **Vacuum as tool**: sucks money, opens curtains, pulls objects to find loot (memory).
- **Pull strength**: stronger when the aim is held against the ghost's pull and a charge button used (memory).

Health and loss
- **Health**: reduced by ghosts and hazards; zero ends the game; hearts restore it (Wikipedia, Super Mario wiki). Maximum 100 (memory).
- **Coins**: dropped coins must be picked up again (Wikipedia).

Rooms and darkness
- **Dark rooms**: rooms stay dark until their ghosts are caught (Wikipedia).
- **Speedy ghosts**: hide in dark rooms (Super Mario wiki).
- **Blackout**: the last area has a blackout with extra ghosts (Super Mario wiki).

Boos
- **Hidden Boos**: 50 Boos besides the final boss (35 named, 15 minis that form one boss) (Super Mario wiki).
- **Boo gates**: 20 caught before the third boss and 20 more before the last (Super Mario wiki). Hidden Mansion: 45 needed (Super Mario wiki).
- **All 50 caught**: a big reward (Super Mario wiki).

Treasure and score
- **Money**: coins, bills, gold bars, pearls, gems; 12 money item types (Super Mario wiki).
- **Rank**: A to H by money at the end; A is 100,000,000 (Super Mario wiki). Max 142,390,000 in the normal mansion.
- **Mice**: three types; the gold one gives a big treasure (Super Mario wiki).
- **Gallery**: portrait ghosts caught become gallery frames graded by health kept (60 and 90 limits, Super Mario wiki).

Hand device
- **Hand-held scanner**: shows the map of visited and locked rooms, which door a key opens, a scan mode, ghost info, treasure total, and helps find hidden Boos (Wikipedia).

Saving and modes
- **Save**: between rooms or at a save spot (memory).
- **Hidden Mansion**: unlocked after one clear; double damage taken and dealt in North America, mirrored layout, darker, more and tougher ghosts in the European version (Super Mario wiki).
- **Length**: about six hours (a review, via Wikipedia).

## 3. Themes and features

- Comic horror: soft, bright colours, a nervous hero who hums to cover fear.
- A mansion that is also a gallery of "portrait" characters, each a puzzle.
- A scientist ally who gives gadgets by radio.
- Rooms as small self-contained puzzles; no outdoor world except a garden.
- Rewards in money and a comedy rank at the end.

## 4. Level layout and count

- **Style**: one big manor of rooms off halls and stairs, locked by keys; moving up as areas open. The house grows between four areas (Super Mario wiki).
- **Areas**: 4, each ending in a boss; 3 portrait ghosts in the first, 6 in the second, 7 in the third, 7 in the fourth (Super Mario wiki). Total 23, of which 5 optional.
- **Bosses**: 4, the last a king ghost (Super Mario wiki).
- **Rooms**: not stated; our target 24 rooms.
- **Pacing**: each room: enter dark, find ghosts, catch, light up, loot; a key and a puzzle every few rooms; a boss at each area end.
- **Run length**: about 6 hours; ours 1-2 hours.

## 5. Everything with AI

Health class: small = 1 suck, large = 20-40 hit points (memory), portrait = 100 hit points (looked up), boss = long bar.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small ghosts in rooms (floaters, servants, drifters) | Appear when a room is entered, drift toward the hero, touch-hit for light damage; no stun needed; captured by suction (Super Mario wiki). | **Dust pups** [`fire_sprite`, retinted grey]: small floating lamp-lights. |
| E2 | Large ghosts | Need a torch stun to expose the heart, then suction; carry weapons or tools; hit harder; light is the tell (Super Mario wiki). | **Bulkbat** [`bat`]: large furry bat with a glowing heart patch. |
| E3 | Elemental ghosts (fire, water, ice) | Named vulnerabilities: fire ghost beaten by water, water by fire, ice by... (the list is three: one each) (Super Mario wiki); use their element to attack. | **Cinder, Dribble, Frost** (`fire_sprite`, `jellyfish`, `ice_elemental` retinted). |
| E4 | Masked ghosts | Hide behind masks; the mask must be sucked off first (Super Mario wiki). | **Mask moths** [`wasp_swarm`, retinted]. |
| E5 | Speedy ghosts in dark rooms | Fast, hide until the room is dark, flee; hard to stun (Super Mario wiki). | **Skitter bats** [`rat`]: fast low runners. |
| E6 | Portrait ghosts (23, 5 optional) | Appear only after a condition tied to a room puzzle (Wikipedia); 100 hit points each (Super Mario wiki); one attack pattern each, two or three signature moves (memory). | **Gallery guests**: 23 new people, grouped by condition (see below). |
| E7 | Boos (50 plus a king) | Hide in rooms until found; a hidden-room puzzle reveals them; flee when seen; fast ones; catching takes a short chase (Super Mario wiki). | **Puddle ghosts** [`ghost`]. |
| E8 | Mini Boos (15) that combine into a boss | Hide in one area and join into a giant on sight (Super Mario wiki). | **Gloom drops** [`slime`] forming one **Bulk blob** boss. |
| E9 | Bosses (4) | Each has a fixed arena, weak spot and a three-stage fight; final one needs the Boo count (Super Mario wiki). | 4 new bosses: **Pump keeper**, **Toad-sized moth**, **Bulk blob**, **Hollow lord** (new models). |
| E10 | Mice (3 kinds) | Run from the hero, drop treasure when sucked; gold one rare (Super Mario wiki). | **Kit mice** (new model), grey, blue, gold. |
| E11 | Possessed objects, spiders, bats (memory) | Small hazards in some rooms; bats flutter from ceiling (memory). | **Ceiling crawlers** [`spider`], **bat** [`bat`]. |
| E12 | Scientist ally | Radio voice; gives items (Wikipedia). | **Professor Gadder** is a voice only; no model needed. |

Portrait ghost conditions (kinds): a lever room, a held object, a lit lamp, sound, a door sequence, a time, a missing item (looked up as "specific conditions", Wikipedia; our groups are memory).

## 6. Goals and achievements

- Win: beat the last boss; the money total sets a rank (A to H). Lose: health at zero (Wikipedia).
- Achievements (our words): first ghost caught; first stun; first heart sucked; each element ghost; 5 / 10 / 25 / 50 Boos; all 3 portrait ghosts of an area; first coin pickup; gold mouse; every room lit; clear a boss each; clear a boss with no hit; end with rank A; no health lost in a room; find all keys; clear the Hidden mode.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The hero, brother, scientist, king ghost and all named ghosts | New cast (this file) |
| The vacuum 3000, the hand device, element medals | **Suck-lamp**, **pocket reader**, element charms |
| The mansion layout, rooms, the portrait gallery and their puzzles | New 24-room house from rules in section 4 |
| Every named portrait ghost and Boo | Our grouped replacements |
| Its music and voices | Our own sounds |

Not allowed for a building agent: copying a room, the 23 portraits or Boo hiding spots, the vacuum look, the green cap, the key order.

## 8. Match against what we already have

Base: **walking sim** (third person, fixed levels, pickups) with creature AI from the **sandbox** (`creatures.cpp`).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed room cameras | `cam.offset` follow | 30 | Per-room angle sets |
| M2 Aim stick | mouse look | 30 | Aim relative to the body |
| M3 Walk | `_move` | 85 | |
| M4 Doors and keys | `key` pickup, `door` model, no logic | 15 | Lock and key rule |
| M5 Torch stun | none | 0 | Light cone that stuns |
| M6 Suction | none | 0 | A pull and tug minigame |
| M7 Heart exposure | none | 0 | A stage after stun |
| M8 Small versus large ghosts | `creatures.json` health | 35 | Two classes |
| M9 Element charms | none | 0 | Three elements in the pull |
| M10 Mask pulling | none | 0 | |
| M11 Health and hearts | `survival.cpp` hp 20, hearts | 40 | Walking sim version, restore items |
| M12 Coin drop on hit | none | 5 | |
| M13 Dark rooms to lit | light level, `torch` | 15 | A room light state |
| M14 Boo counts and gates | `achievements.cpp` counters | 30 | Counter-gated door |
| M15 Money and rank A-H | none (no score) | 10 | Score and rank list |
| M16 Mice | creature wander | 25 | Run-away drop creature |
| M17 Gallery frames | none | 0 | |
| M18 Pocket reader map | none | 5 | Map screen |
| M19 Saving | walking sim stores only the level | 20 | Room-level save |
| M20 Hidden Mansion mode | `next` chain | 25 | A second record with harder tune |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Dust pups | `fire_sprite` (flyer) | 50 | Walking sim hostile drift |
| E2 Bulkbat | `bat` | 40 | Add stun state |
| E3 Elemental three | `fire_sprite`, `jellyfish`, `ice_elemental` | 40 | Weakness rule |
| E4 Mask moths | `wasp_swarm` | 30 | Mask part and pull |
| E5 Skitter bats | `rat` | 35 | Hide until dark |
| E6 Gallery guests | none | 10 | 23 new, per-condition |
| E7 Puddle ghosts | `ghost` | 45 | Hide and flee |
| E8 Gloom drops | `slime` | 35 | Combine |
| E9 Bosses | boss code, no entries | 15 | 4 new boss entries |
| E10 Kit mice | none | 15 | New model |
| E11 Crawlers and bats | `spider`, `bat` | 50 | Ceiling ambush |
| E12 Radio ally | none | 20 | Text lines on the label |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One manor | fixed level | 40 | Hand-built |
| F2 4 areas | `next` chain | 45 | |
| F3 Key and Boo gates | `gate_every` | 20 | |
| F4 Achievements | `achievements.cpp` | 85 | Data |
| F5 Room-lit reward | none | 5 | |
| F6 Money rank | none | 5 | |

Counts: mechanics 20 + AI 12 + features 6 = 38 rows. At 80 or more: M3, F4 = 2 of 38 (5%).

## 9. To build (everything under 80)

Code
1. **Vacuum loop**: torch stun, heart stage, suction tug, escape chance (lifts M5-M9, E2-E4, E6, E7).
2. **Walking sim creatures** that chase and hurt, plus a health bar (lifts M11, E1, E5, E7).
3. **Room states**: dark/lit, ghost counters, loot appear (M13, M14, F5).
4. **Keys and locks** (M4, F3), **score and rank** (M15, F6).
5. **Boss entries** (E9), **Boo and mice hiding** (E7, E8, E10).
6. **Map screen** (M18), **save** (M19).

Model / art
- **Portrait guests** (23), 4 bosses, kit mouse, mask moth, **suck-lamp** and **pocket reader** props; picture wanted: a squat grey suck-lamp with a hose.
- Manor pieces from `door_dungeon`, `bookshelf`, `bed`, `fountain`, `stairs_block`.

## 10. Not verified

Looked up: Wikipedia and the Super Mario wiki (areas, bosses, portrait counts by area, 100 hit points, Boos counts, ranks, mice, money types, Hidden Mansion). Page only partly read (first 100,000 characters). Not found: key count, room count, Luigi's maximum health, saves, some of the mechanics wording ("memory" where marked). Elemental ghost vulnerabilities were summarized from the wiki; the third element pairing is unverified. WHAT_WE_HAVE trusted; no code opened. Owner decision: a vacuum-the-ghost loop is the game's signature; kept mechanically, new look.
