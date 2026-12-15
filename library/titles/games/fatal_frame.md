# Breakdown: Fatal Frame (2001, the first game, single player)

Facts from: Wikipedia (Fatal Frame video game article: camera, film, chapters, save points), web-search summaries (Giant Bomb, TV Tropes, a walkthrough site, a ghost-list page title).
Fandom and StrategyWiki refused. Anything marked (memory) was not confirmed. Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A survival-horror game set in one big old house at night. You explore slowly in third person with a flashlight, read
documents, solve small lock and key puzzles, and when a ghost shows up you raise a special camera and fight through
its viewfinder: the view switches to first person, you hold the ghost in frame, and the longer and closer you hold it,
the harder the shot hits. The only weapon is the camera; film is limited; ghosts drain your health on touch and fade
in and out as they close in. Take away the camera as the only weapon, the limited film and the close-range risk (you
must wait for the ghost to be near to hit hardest) and it stops being this game. The feel is quiet dread and sudden
fear, not action.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| M1 | Fixed-angle and follow third-person camera | Exploring uses a third-person view from a set of camera angles that change by room (memory); the player cannot orbit. |
| M2 | Walk and run | Tank-like controls; walking and a faster run (memory). |
| M3 | Flashlight | A hand light with a limited cone lights the way; ghosts are often dark unless close (memory for battery rule: it is not limited). |
| M4 | Doors, locks and keys | Rooms open with found keys and items; locked doors give a short line. |
| M5 | Documents and recordings | Pick up notes and cassette recordings that explain the story (confirmed). |
| M6 | Item pickup and inventory | Pick up health items, film and key items; a menu screen holds them (confirmed items). |
| M7 | Camera raised | Pressing the camera button switches to first person through the viewfinder (confirmed). |
| M8 | Viewfinder movement | The left stick turns the view and the right stick moves the character while keeping the ghost framed (confirmed). |
| M9 | Focus charge | Keeping a ghost in the frame fills a charge and enlarges the shot (confirmed that holding in frame deals more); a number shows the charge level (memory). |
| M10 | Distance damage | The closer the ghost, the more damage it takes (confirmed). |
| M11 | Shutter and reload | Each shot needs a reload time before the next; upgrades shorten it (confirmed upgrade). |
| M12 | Film types | Several grades: Type-14, Type-37, Type-74, Type-90 (confirmed names); stronger types do more damage and are rarer (confirmed). |
| M13 | Film is limited | In the first game every film grade is finite (confirmed by a summary); film is found and restocked at save points (confirmed). |
| M14 | Ghost fade in and out | Hostile ghosts fade in and out of sight as they approach (confirmed). |
| M15 | Ghost touch drains health | Contact drains health (confirmed); numbers memory. |
| M16 | Health items | Pickups restore health (confirmed); rest stock (memory). |
| M17 | Points from damage | Damage dealt gives points to spend on the camera (confirmed). |
| M18 | Camera upgrades | Spend points on faster reload, more damage, or special abilities such as stagger (confirmed). |
| M19 | Photographing harmless ghosts | At set spots, taking a photo of a gentle ghost earns points (confirmed). |
| M20 | Special lenses | Lenses with different effects like slow, stagger or wide (memory; names not used). |
| M21 | Fatal-moment shot | Shooting at the instant a ghost lunges does extra damage and may stun (memory: the series' signature, details not checked in this game). |
| M22 | Ghost recovery | After being hit, a ghost may retreat or teleport briefly (memory). |
| M23 | Ghost kinds that cannot be hit when hidden | Some ghosts are visible only through the viewfinder (memory). |
| M24 | Save points | Found in the house and at chapter ends (confirmed). |
| M25 | Chapters | A tutorial prologue plus four chapters, one more night each (confirmed). |
| M26 | Switch of playable characters | Prologue has a different character; the rest is one main hero (confirmed). |
| M27 | Puzzle solving | Some areas need puzzles to progress (confirmed). |
| M28 | Boss ghosts | Each chapter ends with a major ghost fight with special rules (memory). |
| M29 | Difficulty | A higher "Fatal" difficulty unlocks a gallery (confirmed for the expanded Xbox edition only; excluded here). |
| M30 | Fear sounds | Whispers, doors and a heartbeat-like beat give warnings; ghost nearness changes the sound (memory). |
| M31 | Spirit radar | A device shows ghost direction (memory; may be in later games). |
| M32 | Menu gallery | Unlocked extras after clearing (memory). |

Edition check: spirit radar and some lens types may be from sequels; marked (memory) and kept only as optional.

## 3. Themes and features

- A single huge old estate, deserted, with many rooms, a garden, a well and a cellar.
- Tone: quiet, slow, dread; no combat music except when a ghost appears.
- Ghosts are memory echoes of people who died here in rituals (kinds only; our redo is a wrecked seaside hotel).
- Documents tell the story in pieces.
- A magic camera that sees what eyes cannot.
- Four nights and a prologue.
- Slow movement and limited items keep fear up.
- Photograph-gentle-ghost side collecting.

## 4. Level layout and count

- One large building and its grounds, opened bit by bit over 4 chapters plus a prologue (confirmed).
- About 4 wings or floors with several rooms each (memory); rooms connect by corridors and doors with locks; some shortcuts open later.
- Save points about one per wing (memory).
- Progress order: prologue tutorial, then each chapter adds a new set of rooms and a main ghost; the final chapter returns to a deep cellar.
- Gates are keys and story items; some doors lock behind you.
- Run length about 8-12 hours (memory).

## 5. Everything with AI

Replacement: our setting is a flooded seaside hotel and its drowned ghost guests. Each ghost keeps the original's behaviour (fade in and out, touch drain, hit-by-photo only) with a different look. Health class: light = 1-2 good shots, medium = 3-6, heavy = many.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Wandering ghosts in corridors | Float along a short path, turn to the player when noticed within about 6 m (memory), drift in, drain health on touch; fade in and out as they approach (confirmed); light-medium | **Drowned guest** [`ghost_pirate`] |
| E2 | Crawling ghosts | Low body, crawls on the floor; slow; grabs ankles; medium | **Mud crawler** [`alien_crawler`] |
| E3 | Ghosts that appear behind you | Fade in behind, whisper first; drain; light | **Mist whisper** [`wraith`] |
| E4 | Ghosts in windows or walls | Pop out of a surface, touch, leave; light | **Hall shade** [`ghost`] |
| E5 | Teleporting ghosts | Disappear after a hit and reappear elsewhere; medium | **Tide flicker** [`fire_sprite`] retinted blue |
| E6 | Hanging ghosts | Hang from above, swing, drop on touch; medium | **Chandelier ghost** [`spider`] hanging by a thread |
| E7 | Ghosts that attack in groups | 2-3 together, surrounding; medium | **Lantern trio** [`wasp_swarm`] recoloured |
| E8 | Ghosts bound to one room | Never leave; strong; appear when you enter; heavy | **Room keeper** [`haunted_armour`] |
| E9 | Ghosts visible only in the viewfinder | Invisible by eye, shown in the frame; medium | **Glass guest** [`floating_eye`] |
| E10 | Ghosts that scream/stun | A scream that freezes controls briefly; medium | **Bell wail** [`bat`] |
| E11 | Harmless photographable ghosts | Do not attack; appear at set spots; only photo points | **Quiet child** [`ghost`] small |
| E12 | Chapter bosses (4) | Each has its own pattern: one fades in and out, one rushes, one casts, one multiplies; heavy; fight in a closed room | Four bosses: **Wet bride** [`wyrm`], **Brass captain** [`knight_enemy`], **Drowned singer** [`wraith`], **Hotel master** [`stone_golem`], each retinted |
| E13 | Final boss | Large, two phases, fights in the deep cellar | **Under-tide giant** [`sand_worm`] |
| E14 | The player's partner (a character who joins or is saved) | Walks near the player in scripted scenes only | **Partner** [`h_explorer`] |

## 6. Goals and achievements

Win: survive all four nights and defeat the final ghost. Lose: health reaches 0, then load at the last save. 

Achievement kinds:
1. Finish the prologue.
2. Finish each chapter.
3. Finish the game.
4. Take a photo of a gentle ghost.
5. Photograph every gentle ghost.
6. Defeat every boss.
7. Win a fight without being hit.
8. Reach full charge with a shot.
9. Use all four film types.
10. Spend points on every upgrade.
11. Read every document.
12. Hear every cassette.
13. Find every key item.
14. Beat a chapter with no health item used.
15. Finish a chapter with the best film unused.
16. Land 10 shots at close range.
17. Defeat a ghost in one shot.
18. Finish with minimum saves.
19. Finish under a set time.
20. Unlock the gallery.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, heroine, brother, partner and all character names | Our own cast; names in `library/prompts.json` |
| The mansion, its rooms, rituals and story | A flooded seaside hotel; new story beats |
| The ghosts and their individual identities | Drowned guests; list above |
| The camera's name and look | A "glass lantern" camera prop with a new look |
| The chapter bosses and their gimmicks' identity | Four new bosses, same behaviour kinds |
| Film type names (Type-14 etc.) | Plate grades: Grey, Blue, Red, Gold (data) |
| Documents and cassette text | New text, none copied |
| Specific puzzle chains and key locations | New keys and doors built from the rules |

Not-allowed list: copy the house layout, any puzzle chain, ghost story, cassette text, music or the named film types.

## 8. Match against what we already have

**Base:** the walking sim (`game.cpp`) gives third-person walking and fixed levels with doors and levers, but no enemies, no health, no first-person switch. The sandbox gives health, hostile creatures, hunger-style meters, item use, a first-person view, but only in a block world. Neither has a photo-weapon, film, or ghosts.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person fixed camera | `main.cpp camera` follow | 60 | Per-room angles need new code |
| M2 Walk and run | `game.cpp _move` | 80 | Data change |
| M3 Flashlight | Torch omni lights (sandbox) | 40 | Cone light on the player |
| M4 Doors and keys | `door`, record `items` (no keys) | 30 | Key items open doors |
| M5 Documents | None (no text boxes) | 10 | Text reader screen |
| M6 Inventory | Sandbox bag | 30 | Smaller list in walking sim |
| M7 Camera raised | None | 15 | Switch to first person with zoom |
| M8 Viewfinder movement | Mouse look first person | 40 | Add strafe while aiming |
| M9 Focus charge | Bow draw | 35 | Charge by holding on target |
| M10 Distance damage | Bow damage by draw | 35 | Damage by distance |
| M11 Shutter and reload | Bow reload | 40 | Timer |
| M12 Film types | Arrow item | 40 | Item grades as data |
| M13 Film limited | Ammo (bow arrows) | 60 | Items |
| M14 Ghost fade | None | 10 | Alpha fade by distance |
| M15 Touch drain | Creature hits | 55 | Walking sim health needed |
| M16 Health items | Food | 60 | Items |
| M17 Points from damage | `xp` | 40 | Points from hits |
| M18 Camera upgrades | None (no skill spend) | 10 | Upgrade screen |
| M19 Gentle ghost photos | None | 5 | Target list |
| M20 Lenses | None | 5 | Effects |
| M21 Fatal shot | None | 5 | Timing window on lunge |
| M22 Ghost retreat | Teleport | 55 | Data trigger |
| M23 View-only ghosts | None | 5 | Visible only in aim |
| M24 Save points | Sandbox save only | 25 | Save at points |
| M25 Chapters | `next` chain | 45 | Records |
| M26 Characters | h_* | 60 | Models exist |
| M27 Puzzles | levers | 25 | Chains |
| M28 Boss ghosts | `_boss` | 20 | New |
| M29 Difficulty | None | 10 | Setting |
| M30 Fear sounds | Ambience loop | 30 | Nearness mixing |
| M31 Radar | None | 5 | Optional |
| M32 Gallery | None | 5 | Extra |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Wandering ghosts | `zombie` AI | 40 | Fade and path in walking sim |
| E2 Crawling | `giant_beetle` | 40 | Low model, data |
| E3 Behind you | None | 10 | Spawn behind |
| E4 Wall pop | None | 10 | Spawn on surface |
| E5 Teleporters | Teleport trait | 60 | Data |
| E6 Hangers | None | 10 | Ceiling drop |
| E7 Groups | Pack spawns | 45 | Data |
| E8 Room-bound | None | 20 | Leash |
| E9 View-only | None | 5 | New |
| E10 Screamers | Windup tell | 20 | Stun effect |
| E11 Harmless | Passive | 50 | Passive + photo |
| E12 Bosses | `_boss` | 20 | Four |
| E13 Final | None | 10 | New |
| E14 Partner | Pet follow | 35 | Scripted partner |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One big building | Fixed levels | 40 | Hand-built interior |
| F2 Locked doors | `door` | 35 | Keys |
| F3 Dread tone | Fog, ambience | 35 | Fog and dark |
| F4 Four chapters | `next` | 45 | Records |
| F5 Save points | None | 20 | Marker |
| F6 Story texts | None | 5 | Text |

Counts: mechanics 32, AI 14, features 6 = 52 rows. At 80 or more: M2 only = 1 of 52 (2%).

## 9. To build (everything under 80)

Code:
1. Health, hostile creatures and a hit result in the third-person walking sim (lifts M15, M16, E1-E10).
2. The camera weapon: first-person switch, framing, charge, distance damage, reload, film grades, ammo (M7-M13, M17, M18, M20-M23).
3. Ghost behaviours: fade by distance, spawn behind, from surfaces, ceiling drop, leash, view-only (E1-E10, M14).
4. Boss framework with four chapter bosses and a final (M28, E12, E13).
5. Interior level with keys, doors, puzzles, documents, save points (M4-M6, M24, M27, F1, F2, F5, F6).
6. Camera angles per room and a cone flashlight (M1, M3).
7. Fear audio by nearness (M30).

Model / art:
- Drowned guests in 6-8 variants; hotel interior pieces: corridor, ballroom, flooded cellar (E1-E14).
- Picture wanted: the glass lantern camera; one boss concept each.

## 10. Not verified

Looked up: Wikipedia (Fatal Frame video game); web-search summaries from Giant Bomb, TV Tropes, a walkthrough site; Fandom and StrategyWiki refused.
Still from memory: camera angle system, flashlight rule, run speed, health numbers, damage numbers, ghost behaviours and ranges, fatal-moment shot, lens kinds, boss patterns, run length, building size, spirit radar.
Read in our project: `WHAT_WE_HAVE.md` only.
Doubts: film types Type-14/37/74/90 came from the Wikipedia summary; one summary said the series' infinite weakest film starts in the second game, so in the first all film is finite. Trademark behaviour (photo as weapon, fatal-moment bonus) kept for the owner to decide. Edition: the original only; Xbox extras excluded.
A search result carried text addressed to an AI; ignored.
