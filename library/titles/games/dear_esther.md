# Breakdown: Dear Esther (2012, single player; the commercial Source-engine release, with notes on the 2017 Landmark Edition)

Facts came from Wikipedia, the Steam store page and a web-search summary of GOG and review pages. Fandom, StrategyWiki and GameFAQs were not used. Numbers marked "(memory)" were not confirmed.
Edition: the 2012 commercial release (a full rebuild of the free 2008 mod). The 2017 Landmark Edition (Unity rebuild, directors' commentary mode) and the 2008 mod are noted where they differ; nothing from them is mixed into the rules.

## 1. Core idea

A first-person walk across an empty island with no enemies, no goals other than moving on, no inventory and no fail state. As you reach spots, a narrator reads fragments of letters, and which fragments play changes from one run to the next, so the story stays unclear and personal. What cannot go: the slow walking pace, the place-triggered voice, the lack of any puzzle or danger, and a world whose scenery (cliffs, a wreck, a cave, a tower) tells the mood.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| M1 | First-person view | Eye-height camera, mouse look (Steam page: first person). |
| M2 | Slow walk (new mechanic) | Walking only at a slow pace; reviews name the walking speed as the pacing device (search summary). |
| M3 | Sprint | None found in sources; later builds add a short hold-to-hurry key (memory). |
| M4 | Zoom | A held key narrows the view to look at far things (memory). |
| M5 | Limited jump and crouch | No jump needed; none in the 2012 build (memory). |
| M6 | Invisible walls (new mechanic) | Cliffs, water and rock keep you on the intended path; water is shallow or blocked (memory). |
| M7 | Location-triggered voice (scripted triggers) | Entering marked spots plays a narration fragment (Wikipedia: new letter pieces as you reach new locations). |
| M8 | Randomised fragments (new mechanic) | Which fragments play differs each run (Wikipedia: differ per playthrough; Steam: semi-randomised story). |
| M9 | Light and darkness (new mechanic) | Cave and dusk areas are dark; a handheld light is not part of the game (memory). |
| M10 | Weather and sky | Time of day moves from bright to dusk to night during the walk (memory). |
| M11 | Water and shore (swimming) | Walkable beach and shallows, a wreck in view, cave pools with glow (Wikipedia: shipwreck, cave system). |
| M12 | Distant figure (new mechanic) | A figure appears far away and is gone when you approach (Wikipedia). |
| M13 | Linear route with side branches (new mechanic) | One main path; short dead-end branches (cave side tunnels, buildings) hold only scenery (memory). |
| M14 | Four chapters (new mechanic) | The walk splits into four parts with a fade between (search summary: four chapters). |
| M15 | Music cues (music ambience) | Piano and strings fade in at set places; soundtrack nearly double the original's in the remake (Wikipedia). |
| M16 | Ambient sound (music ambience) | Wind, waves, gulls, cave drip, per area (memory). |
| M17 | Autosave (checkpoints) | Progress saved at chapter points; no menu save (memory). |
| M18 | Directors' commentary mode (Landmark only) (new mechanic) | Same island with a commentary track by place (Steam page). |
| M19 | Achievements | Steam list for visiting places and finishing (Steam page: has achievements; kinds from memory). |
| M20 | No HUD (new mechanic) | No bars or text, apart from subtitles (memory). |

The game is below the 25-mechanic floor on purpose: it is a small walking game; no combat, crafting or economy exists in the original.

## 3. Themes and features

- Start: a shore by a lighthouse and a small jetty, the island's landing place (the first chapter).
- Remote windswept island, ruined cottages, a beacon tower and a wreck (Wikipedia: derelict buildings, shipwreck, cave).
- Melancholy, grief and guilt as tone; no humour.
- Tide, dusk and darkness as the only pressure.
- Cave glow, the one place of colour, near the end.
- A "directors' commentary" layer (Landmark only).
- A mod origin: free in 2008, remade in 2012, rebuilt 2017.

## 4. Level layout and count

- **Style**: one outdoor island map, walked once from a shore to a high point and down into a cave then up to a final climb.
- **Count**: 1 map with 4 chapters (search summary); play length about 1.5 to 2.5 hours (reviews: 1.5, "two-hour", GOG 2.5 hours rushed; sources differ).
- **Pacing**: open shore, climb to heights, interiors, a cave, a vertical finish; slow to slow-and-awed.
- **Gates**: none; you cannot get lost because terrain narrows the route.
**Units in play order** (the original's own units; sources in section 10). Four chapters on one island:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Chapter 1: a shore by a lighthouse, cottages and a path inland | about 400 m of route (memory) | about 20-30 minutes (memory) | The slow walk, place-triggered voice, a ruined cottage to enter, the first view of the far tower |
| 2 | Chapter 2: hills, a beach with a wrecked ship and a hilltop | about 500 m of route (memory) | about 25-35 minutes (memory) | Longer climbs, the wreck, the distant figure, dusk falling |
| 3 | Chapter 3: a cave system with pools and glowing walls | about 300-400 m of tunnels (memory) | about 25-35 minutes (memory) | Darkness, a drop into water, the coloured cave glow |
| 4 | Chapter 4: night on the high ground, the climb to the beacon tower | about 400 m (memory) | about 20-30 minutes (memory) | Night, a lit path, the final climb and the ending |

**Unit 1 for our build**: unit 1, the lighthouse shore chapter, a shore route of about 400 m (memory) past cottages, about 20-30 minutes first time (memory).

- **Our layout rule**: one island of about 400 x 400 m, a single route of about 1.5 km with 4 chapter zones and 25 to 35 voice triggers, no copy of the original's terrain.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Distant figure | Appears at far range along the route, stands still, vanishes when the player gets near (Wikipedia). | **Pale watcher**: tall grey figure silhouette [`wraith` retinted and not hooded: new model, grey thin], vanishes at 20 m. |
| E2 | Seabirds | Fly and sit in the background, no interaction (memory). | `bird`. |
| E3 | Sheep | Stand on hills, move when approached (memory; the original has sheep). | `woolly` (renamed "island fleece"). |

No enemies, allies or merchants exist.

## 6. Goals and achievements

- **Goal**: hear the story by exploring.
- **Win**: reach the end of the walk.
- **Lose**: nothing; there is no fail state.

**Unit 1 must-complete** (each one a check can tell is done):
- Walk from the landing shore to the end of the first chapter's route (the exit zone).
- Hear at least 5 voice fragments (5 trigger zones entered).
- Enter one ruined cottage.
- Reach the lighthouse.

Achievement kinds (our words): 1. Reach each chapter start (four). 2. Enter the cave. 3. Reach the highest point. 4. Walk to the wreck. 5. Find each hidden side room. 6. Spot the distant figure. 7. Finish the walk. 8. Finish a second run and hear a different fragment. 9. Stay still for a minute at the shore. 10. Visit every cottage. 11. Hear all fragments in the list over several runs. 12. Finish at night. 13. Finish without turning back once. 14. Reach the lighthouse in the first chapter. 15. Open the door of a cottage on the first shore.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The island, its Hebridean setting and named features | An invented island "Gull Rock" in our own style |
| The narrator, the letters, their writer, "Esther", named characters | New narrator and a different loss, written fresh; no names from the original |
| The letter fragments and their order | New fragment pool of our own text |
| The soundtrack | New music, synthesized |
| The tower, cave and wreck as arranged | Our own set-piece placement |
| The title | A new title |

Not allowed for a building agent: the original's text, names, music, level arrangement and scripted sequences.

## 8. Match against what we already have

**Read first:** the base is the walking sim (`game.cpp`, `worldgen.cpp`): a fixed or endless ground sheet, a first-person option and a notable-place system. It has no voice, no triggers and no chapters, but nothing else is needed.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person view | `game.cpp` first person | 100 | As is |
| M2 Slow walk | `mover.speed` | 90 | Data change to about 2 m/s |
| M3 Sprint | stances base sprint | 80 | Data; optional |
| M4 Zoom | `camera_zoom` (extras_g) | 80 | Data |
| M5 Jump and crouch | jump exists | 85 | Disable jump in the record |
| M6 Invisible walls | solid boxes in fixed level | 70 | Place boxes with the editor |
| M7 Location-triggered voice | triggers base: `enter` zones run actions (text, flags) | 60 | Voice playback per zone still missing |
| M8 Randomised fragments | none | 20 | New pick-without-repeat list |
| M9 Light and darkness | omni lights, ambient | 60 | No light carried; cave tint |
| M10 Weather and sky | world clock (walking sim sky and sun fade), weather looks | 80 | Data: dusk to night over the walk |
| M11 Water and shore | swimming base `swim.water` boxes, wading | 70 | Shallow shore boxes |
| M12 Distant figure | triggers hide a .glb item on `enter` | 70 | One rule per sighting |
| M13 Linear route | fixed level, goal | 75 | Layout with the editor |
| M14 Four chapters | `next` chain, cutscene `fade` | 80 | Data |
| M15 Music cues | `music_walk` loop | 45 | Needs triggered cues |
| M16 Ambient sound | `ambience` sounds | 55 | Needs wind, wave tracks |
| M17 Autosave | checkpoints and save slots | 80 | Data |
| M18 Commentary mode | none | 5 | Skip |
| M19 Achievements | `achievements.cpp` | 90 | Data list |
| M20 No HUD | one text label | 100 | As is |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Distant figure | trigger hide rule; new model | 50 | New model |
| E2 Seabirds | `bird` wander | 70 | Creatures wander 1.5 m |
| E3 Sheep | `woolly` | 75 | Wander only |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Island map | endless world, fixed level | 60 | Needs a hand-made map; worldgen has beaches |
| F2 Cliffs and caves | ground sheet only | 15 | No caves or overhangs in the walking sim |
| F3 Ruined buildings | `cottage_round`, `mausoleum`, `mud_house` | 60 | Props with no insides |
| F4 Tower and wreck | `lighthouse`, `boat_small` | 75 | Place props |
| F5 Run length 1.5 to 2.5 h | fixed level | 70 | Length by route |
| F6 Soundtrack | two loops | 30 | New music |
| F7 Fade between chapters | cutscenes `fade`, loading screen | 80 | Reuse |
| F8 Unit 1 lighthouse shore | fixed level, `lighthouse` and cottage props, triggers | 70 | Lay the shore route |

Counts: mechanics 20 rows, AI 3, features 8, total 31. At 80 or more: 11 of 31 (35%) (M1-M5, M10, M14, M17, M19, M20, F7).

## 9. To build (everything under 80)

Code:
1. Voice playback on trigger zones, with a no-repeat random pick (M7, M8, M12, E1).
2. Cave and island ground: overhangs and tunnels (F2, M6, M11, F1, F8).
3. Music cue triggers and ambience layers (M15, M16, F6).

Model / art:
- Pale watcher model (E1): new, grey tall thin figure.
- Cave and cliff kit (F2); picture wanted: a lonely island coast at dusk for colours.
- Broken cottage with roof gaps (F3).

## 10. Not verified

- Looked up: Wikipedia (island, locations, fragment variation, editions, engines, 2008/2012/2016/2017 dates, review lengths), Steam store page (first person, semi-random story, commentary mode, achievements), a search summary of GOG and reviews (four chapters, 1.5 to 5 hours).
- From memory: sprint, zoom, jump, light, autosave, ambient sounds, sheep and the number of voice triggers.
- Not run: no code opened; match relies on the digest.
- Doubt: the original's lengths conflict; chapter count from a single review.
- Deepen pass (30 Nov 2026): looked up a web-search summary (four chapter names, a two-hour sitting) and Wikipedia's places (lighthouse, wreck, caves, beacon). From memory: which places fall in which chapter, route sizes and every chapter's minutes. Added the unit table, unit 1 line, a section 3 start line, Goal/Win/Lose, unit 1 must-complete, achievements 14-15, row F8; tagged 14 section 2 names (5 mapped, 9 new mechanic). Rescored 10 stale rows against WHAT_WE_HAVE (stances, camera zoom, triggers, world clock, swimming, cutscene fade, checkpoints): the file said 27% but its rows gave 5 of 30 (17%); now 35%.
