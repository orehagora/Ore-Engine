# Breakdown: PowerWash Simulator (2022, single player career; online co-op noted, not scored as a mode)

Facts came from Wikipedia and the Bloxodes PowerWash Simulator wiki (overview, equipment, career jobs pages), plus a web
search summary for extension and ladder details. Our side comes from `library/titles/WHAT_WE_HAVE.md`. This is the 2022
first game; the 2025 sequel is left out. Numbers marked "(memory)" were not confirmed.

## 1. Core idea

A calm first-person cleaning job. You hold a pressure washer and blast a dirty object or place until every speck of
grime is gone, one spray at a time. There is no fail state, no enemy and no clock: the pull is the satisfying visible
change as a clean stripe appears, plus a progress bar, a "show me what I missed" highlight, and a slow climb to bigger
jobs and better tools. Money from jobs buys stronger washers, nozzles and extensions, and stars earned open more jobs.
What cannot be removed: dirt that is wiped away only where the spray lands, per-surface grime you can see, a progress
reading per object and per job, nozzles that trade width for force, and a long ladder of finished jobs.

## 2. Mechanics

### Camera and view
- **First-person view**: eye height of a standing worker, mouse or stick look; a washer wand in view held two-handed.
- **Zoomed spray view**: the lance points where you look; the spray fan is drawn as a visible cone of water.
- **Highlight key**: one press shows leftover dirt as bright marks through everything, to find missed spots.
- **Free-orbit work area**: you walk round the job; there is no fixed camera path.

### Movement
- **Walk and sprint-less pace**: slow steady walking, no jump needed for most jobs (memory).
- **Crouch**: lowers eye height to reach low dirt (memory).
- **Ladder and step-up**: ladders, step ladders and scaffolding are placed by you to reach high parts; you climb them with the move keys (memory for climb rule; the sequel's added stool and step ladder are not counted).
- **Placing and moving the ladder or scaffold**: the work platform can be dragged to any spot by the player.
- **Vehicle jobs**: most jobs let you walk fully round a parked vehicle or place; some jobs need you to climb onto roofs or step into a cab.

### The cleaning core
- **Dirt on surfaces**: each surface carries a dirt layer you can see; spray removes dirt where the stream lands.
- **Dirt kinds**: surface grime, moss and algae, rust, graffiti, mud, thick layers and stains; some need narrow high-force jets (rust is called the most annoying kind by guides).
- **Dirt removal rate**: depends on nozzle force and distance; narrow jets clean fast on a small spot, wide fans clean a swath slowly (confirmed in kind, exact rate not found).
- **Surface texture crevices**: brick, stone and carved parts hold dirt in grooves that need a narrow nozzle to finish.
- **Per-object progress**: each part of a job (a wheel, a window, a wall) has its own percent of clean; the job's total is the sum.
- **Job completion**: a job is done when all dirt is gone; a fully cleaned job earns five stars.
- **Missed-spot detection**: the highlight key and a tiny-dirt rule that the last few percent are the slow part (memory).
- **Cleaning liquids**: soap with the matching liquid loosens dirt so any nozzle washes it off; liquids for glass, metal, plastic, stone, wood and a multi-purpose one; supply is limited in career and refills as jobs unlock.
- **Soap nozzle**: a separate nozzle that sprays the liquid; bought per washer.
- **Water and hose limits**: the original has no water limit in career (memory); there is a limited-water rule only in the challenge mode.

### Tools and upgrades
- **Four washers**: Prime Vista 1500 (light duty, free), Urban X U2 (medium, $900, 15 stars), Prime Vista 3000 (heavy, $2,000, 40 stars), Prime Vista PRO (professional, $5,000, 90 stars).
- **Standard nozzles**: white 40 degrees, green 25, yellow 15 and red 0 (a straight jet), included with every washer.
- **Bought nozzles**: turbo (0 degree rotating; $15, $75, $120, $180 by washer), soap ($75, $375, $600, $900), triple tip (0 degree three jets, $2,400, PRO only, at 165 total stars).
- **Extensions**: longer wands give reach (an extra-long one exists; about $500 to $600 on the medium washer by two sources); each step up costs about double.
- **Shop**: money buys washers, nozzles, extensions, liquids and cosmetic items.
- **Cosmetics**: purchasable looks for the tools and the worker (memory for list).

### Progression and economy
- **Stars**: five a job; total stars unlock jobs (1, 3 or 5 stars on a prior job) and unlock washers.
- **Money**: paid when a job is finished and per job detail; free-play replays pay 25% of the job's detail value.
- **Career list**: 38 jobs in total (12 land vehicles, 2 water vehicles, 4 air vehicles, 20 locations); jobs run about 15 to 30 minutes early and 1 to 3 hours late (guide estimate).
- **Bonus jobs**: 17 optional extra jobs outside the story, added by free updates.
- **Free play**: any finished job can be replayed with all tools.
- **Challenge mode**: a single-player ranking mode with limited water or time.
- **Story beats**: a small framing story and short messages from the town's people (memory); no combat, no quest chain.
- **Co-op**: two players online in career, up to six in free play.

### UI, save and sound
- **Progress bars and percent**: per object and per job, always on the screen's side.
- **Job screen and map select**: choose from unlocked jobs.
- **Save**: progress per job saved automatically; leave and resume dirt state (memory: resume keeps the exact dirt).
- **Sound**: water hiss changes with nozzle; satisfying scrub tone; light looping music (memory).
- **Settings**: sensitivity, invert, volume; controller and keyboard play both supported.

## 3. Themes and features

- A tidy little town of everyday and odd things to clean, from vans and garden furniture to castles and boats, tone cosy and relaxing.
- No fail, no timer, no violence: a meditative game.
- A mix of vehicle, building, park, ship and aircraft jobs, with a few oddball sets in the free updates.
- Licensed crossover packs exist as paid add-ons (not recorded; they are other companies' brands).
- Our version: our own town, own objects, same loop.

## 4. Level layout and count

- Career jobs: 38 (12 land vehicles, 2 water, 4 air, 20 places); bonus jobs: 17; free play replays all of them.
- Each job is one compact outdoor or indoor set, small enough to cover on foot, with one clean-up target set (a vehicle or a site).
- Sizes grow with progress: a single van early, a castle, fire station or space craft late.
- Pacing: the order opens by stars; each job unlocks after 1, 3 or 5 stars on an earlier job; washers open at 15, 40, 90 and 165 stars.
- Run length: 15 to 30 minutes early, 1 to 3 hours late; a full career is dozens of hours (guide estimate).
- Our layout rule: each job is one fixed set of objects with a dirt layer, a start point and a "clean" total; no copied job or object.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Co-op partner (the other player; up to 2 in career, up to 6 in free play) | Walks the job, sprays dirt, shares the same dirt state and progress; works from their own washer | AI helper: a bot that picks the nearest unclean surface, uses a fitting nozzle and keeps 2 m from the player; new model (reuse `h_builder` body, new tint) |
| E2 | Town quest givers and voices | Text messages after jobs, no movement | None; text label only |
| E3 | Wildlife and small animals in some places (memory) | Idle ambience, no behaviour that affects play | **Bird** [`bird`] and **fish** [`fish`] as set dressing |
| E4 | Dirt itself | Does not move or grow; only removed | None |
| E5 | Merchants | The shop is a menu | menu |
| E6 | Enemies and bosses | None exist | None |

Behaviour patterns: there are fewer than 12 because the game has almost none; the only active AI is the co-op partner.
The Depth floor does not apply to the AI list, but it applies to the mechanics (30 listed above).

## 6. Goals and achievements

- Goal: finish every career job to 5 stars, then bonus jobs. No win or lose state; the career ends after the last job.
- Soft goals: clean thoroughly, raise money, unlock all washers and nozzles, buy cosmetics.

Achievement kinds in our words: 1. Finish a first job. 2. Finish a number of jobs. 3. Earn five stars on a job.
4. Finish all jobs of one type (vehicle, place). 5. Finish a bonus job. 6. Buy the second washer. 7. Buy all four washers.
8. Buy a bought nozzle. 9. Use every nozzle once. 10. Finish a job with only one nozzle kind. 11. Reach a total star count.
12. Finish a job in a set time. 13. Use the highlight key to find all misses. 14. Clean a high place from a ladder.
15. Complete a job with a friend. 16. Replay a job in free play. 17. Finish a challenge rank. 18. Collect all cosmetics.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "PowerWash Simulator", the town name and its people | New town, new names, an own worker character |
| The 38 career jobs and 17 bonus jobs (every named object and place) | Our own list of objects by kind: van-like, shed-like, boat-like and so on, kept as kinds only |
| Washer names, nozzle colours and the specific price table | Our own tools and prices tuned freely |
| Crossover licensed packs | Not made |
| Art style, music, sound, UI icons | Our PS1 style and our `assets/sounds` |
| Story and dialogue | Our own, or none |

Not-allowed list for a building agent: no copied job, object, character, washer name, price table or message line; no real
brand (no crossover set); no copied music.

## 8. Match against what we already have

Base: the walking sim (first-person look exists in `game.cpp`, fixed level records, `goal`, one text label, no combat).
The block sandbox has no cleaning idea. Nothing washes or removes a surface layer today.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person view | `game.cpp look`, eye 1.6 m | 85 | Already there |
| M2 Wand and hand view | `hand.cpp` hand in the sandbox only | 30 | New wand model |
| M3 Aim ray and spray cone | `Mobs::pick` ray | 15 | New cone test on surfaces |
| M4 Highlight key for missed dirt | none | 5 | New overlay |
| M5 Walk | walking sim `_move` | 85 | Already there |
| M6 Crouch | none | 0 | New |
| M7 Ladder placing and climbing | `climb` blocks only in the sandbox | 20 | New placeable prop with climb |
| M8 Vehicle and object geometry | `.glb` props and models | 60 | Use prop models; each needs a dirt texture |
| M9 Dirt layer on surfaces | none | 0 | New per-surface mask |
| M10 Dirt kinds | none | 0 | Data plus a texture tint |
| M11 Removal rate by nozzle and distance | none | 0 | New |
| M12 Crevice detail | none | 0 | Needs high-resolution mask |
| M13 Per-object and job progress | none | 0 | Sum of masks |
| M14 Job complete and stars | `goal` LEVEL CLEAR | 40 | Fires on a clean percent |
| M15 Soap liquid by surface | none | 0 | Data |
| M16 Soap nozzle | none | 0 | Data |
| M17 Washers and nozzles | none; tool items exist | 15 | New tool data |
| M18 Shop and money | trade list, no money | 15 | New currency and shop screen |
| M19 Extensions | none | 0 | Data |
| M20 Cosmetics | head/hair/hat swaps on actors | 40 | Reuse swaps for the worker |
| M21 Stars and unlocks | `achievements.json` | 40 | Map tallies to unlocks |
| M22 Level chain | record `next` | 60 | Unlock by stars needed |
| M23 Free play | NEW GAME and CONTINUE | 40 | Level select needed |
| M24 Challenge mode | none | 0 | Timer and water cap |
| M25 Co-op | none | 0 | Replaced by a bot |
| M26 Save of dirt state | walking sim saves only level reached | 10 | New save format |
| M27 Progress bars | one text label | 15 | Add bars |
| M28 Water spray sound | `swim_splash` and other sounds | 35 | New loop |
| M29 Settings | pause options mouse, volume | 70 | Add sensitivity |
| M30 Bonus job list | records in `prompts.json` | 60 | Add records |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Co-op partner bot | walking-sim bot `_bot` | 30 | New cleaning target choice |
| E2 Quest voices | one text label | 50 | Text lines |
| E3 Wildlife dressing | wandering creatures in the walking sim | 80 | Place `bird` and `fish` |
| E4 Dirt | none | 0 | See M9 |
| E5 Shop as menu | trade screen | 45 | |
| E6 No enemies | not needed | 100 | Nothing |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Fixed compact job sets | fixed level of items | 80 | Same record type |
| F2 38 plus 17 jobs | records | 40 | Make many small records |
| F3 Many objects to clean | prop and level piece models | 70 | Many exist |
| F4 Job pick screen | menu | 20 | New list |
| F5 Auto-player | walking-sim bot | 10 | Needs a dirt-seeking goal |
| F6 Calm no-fail tone | genre fits | 90 | Matches |
| F7 Unlock ladder by stars | `next` chain, achievements | 45 | |

Counts: mechanics 30, AI things 6, features 7, total 43. Rows at 80 or more: 6 of 43 (about 14%): M1, M5, E3, E6, F1, F6.

## 9. To build (everything under 80)

Code, in order:
1. **Dirt surface system**: per-surface dirt mask, spray cone, removal rate by nozzle and distance, crevice detail, percent per object and job; lifts M3, M9-M13 (0-15 to 80).
2. **Cleaning tools and shop**: washers, nozzles, extensions, liquids, money, shop screen; lifts M15-M19, M24, M18.
3. **Job flow**: percent complete, stars, unlocks, job list screen, free play; lifts M14, M21-M23, F2, F4, F7.
4. **Highlight overlay and progress bars**; lifts M4, M27.
5. **Ladder and crouch**; lifts M6, M7.
6. **Save of dirt state**; lifts M26.
7. **Helper bot and an auto-player that seeks dirt**; lifts E1, M25, F5.
8. **Challenge mode**; lifts M24.

Model and art: a cleaning wand and a first-person hand pose; a spray cone effect; 38+ job props (many already exist as props: car sedan, van, cart, boat small, barn, well and others); dirt textures (grime, moss, rust, mud, stain) as tints or masks; a worker body (reuse `h_builder`).
picture wanted: one frame of a half-cleaned object with the highlight overlay, to set the mask resolution.

## 10. Not verified

- Looked up: Wikipedia (release, platforms, job and mode counts, co-op counts, DLC kinds), Bloxodes wiki (washers, nozzles, prices, unlocks, job type counts, bonus jobs, free-play rate), a web-search summary (extensions, ladder and scaffolding, soap role, rust).
- Still from memory: walking pace, crouch, ladder climbing rules, dirt removal rate and the exact dirt kinds list, water supply rules in career, cosmetic list, save behaviour for partial jobs, music, wildlife, story beats.
- Not found: a complete job list (kept as counts only), liquid prices, extension lengths.
- Fandom and similar blocked sites were not tried.
- Our project: `WHAT_WE_HAVE.md` only; scores are conservative because no cleaning mechanic exists.
- Edition: first game only; the 2025 sequel's tools (stool, step ladder, free soap) were excluded.
- Owner flag: the paid crossover packs use other companies' brands and are deliberately not recorded.
