# Breakdown: Sega Bass Fishing (1997 arcade; the 1999 Dreamcast version is the one covered, single player against AI rivals)

Facts came from Wikipedia, a retro-games review of the Dreamcast game, a Dreamcast-era feature summary and a search summary of Sega's own listings; our own side comes from `library/titles/WHAT_WE_HAVE.md`.
Numbers not confirmed are marked "(memory)" and listed in section 10. The Wii remake has other counts (15 stages, motion controls) and is not covered.

## 1. Core idea

A short, arcade fishing game. You choose a lure, aim a cast at a likely spot, and work the lure through the water until a
bass bites. Then it is a tug-of-war: reel in while watching the line's tension so the line neither snaps nor goes slack.
Each stage is a race: catch enough total weight before a short clock runs out. Fish are smart: they judge how the lure
is worked, big ones ignore a bad presentation, small ones steal strikes. Time of day, weather and water depth change
which lure works. Without the cast, the lure retrieve and the tension fight the game is not this game.

## 2. Mechanics

### Camera and view
- **Behind-the-angler view**: the camera looks over the angler's shoulder across the water at the cast spot. (memory)
- **Lure-follow view**: after the cast, the camera watches the lure's path and the water around it; the review says angles sometimes give a poor view of the lake.
- **Fight view**: when a fish is hooked the camera shows the fish thrashing and jumping on the line. (memory)

### Casting and presenting the lure
- **Cast**: aim with the stick, then throw; the arcade uses a stick to aim and a rod to cast (Wikipedia). (memory: how far a cast can go)
- **Cast spot choice**: where the lure lands matters (near cover, over deeper water, near fish); experts get better results (review).
- **Lure choice**: a list of lures of several families: cranks, jigs, spinners, buzzbaits, rubber worms and poppers (review); the listings give 14 lures (memory: the exact 14).
- **Lure depth**: each lure works at its own depth, and lake depth varies; deeper lures reach bigger fish (review of the Wii game; Original mode review says depth varies with lure).
- **Retrieve speed**: reeling faster or slower changes lure action and depth. (memory: exact curve)
- **Rod twitch**: pulling the rod makes a jerk that gives the lure a darting action; the lure families need different rhythms (review: each lure plays like its own mini-game).
- **Sink time**: lures such as jigs and worms sink before they are worked. (memory)

### Fish and the bite
- **Fish notice**: a bass sees the lure within some range and may follow it, circle, or turn away. (memory: ranges)
- **Bite**: a fish takes the lure with a visible strike when the presentation suits it; the player sets the hook with a pull. (review summaries)
- **Fish judgement**: bass can tell a lure being worked wrongly and will not take it (review).
- **Big-fish pickiness**: big fish can ignore a lure completely (review).
- **Thief fish**: small fish sometimes steal the strike meant for a bigger one (review).
- **Conditions**: weather, time of day and season change fish behaviour; matching the lure to water temperature and time of day helps (review). (memory: the exact effects)
- **Uncatchable swimmers**: crawfish and turtles swim around the lake and cannot be caught (review).

### The fight
- **Reel**: the player reels with a button or the reel controller; the rod turns with fish pulls. A reel controller is supported on Dreamcast and is hard to find (review).
- **Line tension**: the line tightens and slackens with the fish's movements and the player's actions (Wikipedia); too much tension snaps the line and loses the fish, too little lets the fish shake the lure free. (memory: the gauge picture and thresholds)
- **Fish pull and run**: the hooked fish runs, turns and jumps; a larger fish pulls harder and longer.
- **Landing**: once close, the fish is lifted; the catch is shown with a weight class.
- **Weight classes**: Small One, Average, Big One and Huge (Wikipedia).
- **Weight values**: typical catches are 10-12 lb with 19 lb possible (review). (memory: weights per class)

### Scoring and structure
- **Arcade mode**: four stages at different times of day; a required weight within a time limit to continue; rounds last about 1-2 minutes (Wikipedia, review). (memory: weight goal per stage)
- **Final stage**: only one catch is allowed and the fish there are among the biggest and hardest (Wikipedia).
- **Time limit**: the clock runs down and ends the stage; there is a game over if the weight goal is not met.
- **Original mode (Dreamcast)**: a career of four tournaments against computer rivals; the aim is the heaviest total weight over 3-5 sessions; lakes differ from the arcade ones; no skill settings (review). You create a male or female angler and compete with about 30 rivals (feature summary).
- **Rankings**: weight totals move the angler up in ranking tiers named Amateur, Challenge, Professional and Masters Classic (a store listing).
- **Practice mode**: choose the conditions and practise (Wikipedia, review).
- **Lure unlocks**: more lures unlock through tournament play; a tackle box explains how each is used (Wikipedia, feature summary).
- **Saving**: Original mode supports save and load (review).
- **Results screen**: weight total, biggest fish and rank. (memory)

## 3. Themes and features

- A sunny outdoor fishing hobby feel, calm lakes with docks, bays, bridges and intake structures (feature summary).
- Stages change by season, weather and time of day (Wikipedia).
- A loud arcade sports tone: shouting announcer, flashing bonus text. (memory)
- Eight places in the Dreamcast game: the arcade's four plus four more (Wikipedia, listings).
- A lure tackle box as a collection.
- Optional fishing-rod controller with a reel.
- Scored by weight, not by count of fish.
- Two kinds of wildlife (crawfish, turtles) as background life.

## 4. Level layout and count

- **Stages**: arcade four; Dreamcast adds four, so eight in all (Wikipedia, listings).
- **Stage design**: a lake with a visible shoreline, a few cover structures (dock, bridge, bay edge, rocks), open deep water and shallow areas; the angler stands at a fixed bank spot or boat spot and casts out. (memory)
- **Conditions**: each stage has its own season, weather and time of day (Wikipedia).
- **Progress**: arcade runs in order through four stages; Original runs four tournaments with several sessions each (3-5).
- **Run length**: an arcade run is about 30 minutes or less; Original takes much longer (review summaries).
- **Pacing**: short stage, small weight quota, a harder final stage with one catch.

## 5. Everything with AI

The AI is the fish, the wildlife and the rival anglers. All are replaced; the fish behaviour stays exactly.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| F1 | Small bass ("Small One" class) | Lots of them; chase any lure quickly, bite hard, steal strikes from bigger fish; low pull on the line; little weight. | **Pebble minnow-bass** [`fish`] retinted silver-blue. |
| F2 | Average bass | Follow a lure, strike when it is worked properly; medium pull. | **Reedcheek** [`fish`] retinted olive. |
| F3 | Big bass ("Big One") | Picky; ignore lures that are worked wrongly or not at their depth; strong pull and a run. | **Deepbelly** (new model): long dark-green fish, tall body, orange gills. |
| F4 | Huge bass | Rare; wary; often ignore lures; strongest pull and longest fight, found in the final stage. | **Old Moss** (new model): huge, mossy-backed, pale underside. |
| F5 | Crawfish | Wander along the bottom; cannot be caught; background only. | **Ember crab** [`crab`] retinted rust, small. |
| F6 | Turtles | Swim near the surface; cannot be caught. | **Shell paddler** [`snapping_clam`] kept shut as a drifting ball, or new model. |
| F7 | Computer rival anglers in Original mode (about 30) | Each catches an amount of weight per session drawn around its skill level; their totals form the ranking. | Roster of 30 names with random-draw scores; faces from `s_*` and `h_*` (for example `s_farmer`, `s_cowboy`, `s_pirate`, `s_granny`). |

AI rules a bot needs: a fish decides whether to chase by lure depth match, lure action and conditions; strikes with a chance
that rises when the lure is worked well; fights with a pull strength by class. The player bot picks a lure by depth and
time of day, casts at cover, retrieves with a twitch every few turns, sets the hook after a bite and keeps tension in the
middle of the gauge. (memory: the original's exact numbers)

## 6. Goals and achievements

- **Goal**: meet the weight quota in every arcade stage and survive the last stage's single catch; in Original, win
  the tournaments and rise through the ranking tiers.
- **Win**: finish all arcade stages; heaviest total in a tournament; top ranking.
- **Lose**: time out below quota; a rival's weight beats yours in a tournament.
- **Achievement kinds**: first fish landed; first Big One; first Huge; weight quota met under half the time;
  line never snapped in a stage; all lures tried; every lure family unlocked; arcade run complete; first tournament
  won; every tournament won; top ranking tier reached; a stage cleared in each time of day; a stage cleared in each
  weather; a catch on a popper; a catch on a worm; practice mode with each condition; a fish lost on purpose to teach tension;
  all stages unlocked.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title "Sega Bass Fishing", the publisher's name and its lure and association brand names | Our own prompt's title in the genre font |
| The real lake and stage layouts | Our stages generated from rules in section 4 |
| The named lures in the original's tackle box (14 of them) | Our own set of 14, by family, in `items.json`-style data |
| The "Sega Bass Fishing Association" and ranking-tier names (Amateur, Challenge, Professional, Masters Classic) | Our own club name and tiers: "Pond", "Creek", "Lake", "Open" |
| The fishing-rod controller design | None: keyboard and mouse |
| Announcer voice, arcade jingle and music | Our own sounds (`goal`, `coin`, `level_clear`) and `music_walk` |
| The rival anglers' names and portraits | Our 30 invented names with `s_*` and `h_*` faces |

Not-allowed list for a building agent: no real lake or stage; no original lure name; no association or brand name; no
voice line; no tune; no rival name.

## 8. Match against what we already have

**Read first:** there is no water volume, no swimming, no depth and no fishing anywhere in the project (WHAT_WE_HAVE
sections 1 and 4: flowing water only, no depth, no diving, no boats). Creatures only wander or chase on solid ground
(section 3). The nearest base is the walking sim (fixed level, third person, text label only); drawn rectangles can make a
tension gauge.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Behind-the-angler view | Third-person follow camera | 55 | Fixed offset; the angler stands still. |
| M2 Lure-follow camera | None | 15 | Camera tracks a point. |
| M3 Fight camera | None | 10 | Shows the fish on its line. |
| M4 Cast aim and throw | Bow draw and arrow arc (`bow.cpp`) | 35 | Reuse the arc, drop sticking. |
| M5 Cast spot choice | `Mobs::pick` ray (sandbox) | 20 | Aim marker on the water. |
| M6 Lure choice (14 lures) | Hotbar items | 30 | Lure data rows; a picker menu. |
| M7 Lure depth | None | 5 | A lure's y inside a water volume. |
| M8 Retrieve speed | None | 5 | Pull the lure along its path at a speed. |
| M9 Rod twitch | None | 5 | A timed button giving a darting kick to the lure. |
| M10 Sink time | None | 5 | Lure y falls at a rate. |
| M11 Fish notice | `creatures.cpp _think` notices within 16 m | 35 | Per-lure notice range and depth test. |
| M12 Bite and hook set | Hostile hit window | 15 | A bite event then a timed press. |
| M13 Fish judgement of lure action | None | 5 | Score of lure action versus fish choice. |
| M14 Big-fish pickiness | Neutral creature traits | 20 | Per-class pickiness number. |
| M15 Thief fish | None | 5 | A race between small and big fish for the strike. |
| M16 Conditions effect | `sandbox.day` clock; none in walking sim | 20 | Time-of-day and weather values in a record. |
| M17 Uncatchable swimmers | Wandering creatures | 40 | Wandering models in the water. |
| M18 Reeling | None | 5 | Hold button pulls the fish. |
| M19 Line tension | None | 5 | A tension number from pull minus reel. |
| M20 Line break and fish escape | Health and death in sandbox | 10 | Tension thresholds. |
| M21 Fish pull and run | Creature movement with speed | 20 | Fish moves on a leash around a point. |
| M22 Landing | None | 10 | A catch event. |
| M23 Weight classes | Item stacks | 25 | Four classes with weight ranges. |
| M24 Arcade stage quota | Goal reached = LEVEL CLEAR | 40 | Goal becomes total weight. |
| M25 Time limit | None | 30 | A countdown in the text label. |
| M26 Final one-catch stage | None | 25 | Special rule in the record. |
| M27 Original career | `levels.json` chain | 25 | Four tournaments. |
| M28 Rankings tiers | Achievements and stats | 30 | Tier names by total weight. |
| M29 Practice mode with conditions | Pause menu options | 30 | Condition selector. |
| M30 Lure unlocks | `levels.json` unlocks | 35 | Saved unlock list. |
| M31 Save and load | `levels.json` only | 35 | Extend. |
| M32 Results screen | Text label | 40 | Totals as text. |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Small bass | `fish` model [static] | 50 | Model exists; swimming behaviour does not. |
| F2 Average bass | `fish` retinted | 50 | Same. |
| F3 Big bass | New model | 20 | Model and behaviour new. |
| F4 Huge bass | New model | 15 | Same. |
| F5 Crawfish | `crab` model [static] | 55 | Model exists. |
| F6 Turtles | `snapping_clam` [static] | 40 | Model exists as a shell. |
| F7 Rival anglers | `s_*` and `h_*` bodies | 50 | Random-draw weights, no simulation. |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 Eight lake stages | Fixed level | 25 | Lake needs a water volume. |
| L2 Dock, bridge, rocks | `fishing_dock`, `bridge_segment`, `rock_small` models | 80 | Place as is. |
| L3 Seasons, weather, day time | `sandbox.day`; none for walking sim | 20 | Record values and tints. |
| L4 Tackle box | Item list | 30 | Screen. |
| L5 Arcade jingles and ambience | `ambience garden`, `music_walk` | 55 | Pick ids. |
| L6 Splash and water sounds | `swim_splash` | 70 | Reuse. |

Counts: mechanics 32 rows, AI 7, features 6 = 45 rows. At 80 or more: 1 of 45 (2%).

## 9. To build (everything under 80)

Code:
1. **Water volume with depth**: a lake with a surface, a floor and per-point depth. Lifts M7, M8, M10, M16, L1.
2. **Lure and fish simulation**: lure moving through water, fish notice, chase, bite, judgement, thief and big-fish rules. Lifts M7-M15, F1-F4.
3. **Fight**: reel, tension number, line break, landing, weight classes. Lifts M18-M23.
4. **Stage rules**: quota, clock, final one-catch rule, results. Lifts M24-M26, M32.
5. **Career and ranking**: four tournaments, rival draw, tiers, unlocks and saving. Lifts M27-M31, F7.
6. **Cast and camera**: arc cast, aim marker, lure-follow and fight cameras. Lifts M2-M5.

Model / art:
- **Big fish** and **huge fish** (new models); a pole and angler holding the rod; lure models (14, tiny); water surface tint; bubbles/ripple ring.
- picture wanted: a rod and line tension gauge in our own style, for the HUD.
- picture wanted: a side view of the 14 lure families sorted by depth.

## 10. Not verified

- Looked up: Wikipedia (versions, structure, weight classes, final stage, practice and tournament), a retro-games review of the Dreamcast version (modes, lures, round length, Original mode), a Dreamcast-era feature summary (rivals, fish behaviour, crawfish and turtles), search summaries of store listings (14 lures, eight locations, ranking tiers) and a Wii review (used only for line-tension idea, not for counts).
- The Dreamcast manual PDF on Internet Archive returned only page images; nothing could be read from it.
- Still from memory: casting distance, the lure list, retrieve curve, notice ranges, tension thresholds, weights per class, weight goal per stage, the time limit per stage, announcer and camera details.
- Refused or skipped: Sega Retro (a bot-protection page), Fandom, GameFAQs.
- Read in our project: only `library/titles/WHAT_WE_HAVE.md`.
- Owner decision: the tug-of-war tension gauge is the game's trademark; kept as a mechanic, redrawn.
