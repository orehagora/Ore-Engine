# Breakdown: Amnesia: The Dark Descent (2010, single-player campaign, base game)

Facts looked up on Wikipedia, a Game Developer deep dive on the sanity meter, and search-result summaries of fan wikis (Fandom pages refused automated reads, so their facts came only from search summaries). Anything unconfirmed is marked "(memory)".
Edition: the 2010 base game only; the "Justine" expansion, "A Machine for Pigs" and the later sequel are left out.

## 1. Core idea

A first-person horror game where you cannot fight. You explore a dark castle, solve physics-and-item puzzles, and survive by hiding, closing doors, blocking paths and running. Light is a limited resource and darkness is the real enemy: staying in the dark and looking at monsters wears down your sanity and draws danger. Cannot be removed: no weapons, limited light, a sanity meter, hands-on physics (doors, crates, levers), and monsters that you evade instead of kill.

## 2. Mechanics

**Camera and view**
- **First person**, mouse look, no body shown but hands appear when holding items (memory).
- **Lean / peek (new mechanic)**: none; look around corners by walking (memory).

**Movement**
- **Walk, run, crouch** on stamina-free run (memory); crouch to fit under objects; jump is limited (memory).
- **Slow when low sanity**: depletion causes a temporary loss of mobility, or death on higher difficulties [Wikipedia].

**Interaction (physics)**
- **Grab and move (physics objects)**: doors, drawers, levers and large objects are pulled or pushed with the mouse, not a button press [Wikipedia: inherited from the earlier series]. Small items go into an inventory [Wikipedia].
- **Throw (throwing)**: objects can be thrown to make noise or clear a path (memory).
- **Barricade (new mechanic)**: doors can be closed; barricades built from nearby objects; monsters break doors and knock objects over [Wikipedia].

**Combat**
- **None (hiding, chases)**. If a monster sees you it chases until you break its line of sight, so you hide, flee or block its path [Wikipedia]. Hiding in dark corners works but costs sanity [Wikipedia].
- **Health (hit points, healing items)**: Daniel survives only a few hits; laudanum restores health [Wikipedia]. Health regenerates slowly (memory).

**Resources**
- **Tinderboxes (torches and light)**: single-use, light candles, torches and fireplaces [Wikipedia]. Count is limited, fewer on higher difficulty [Wikipedia].
- **Lantern oil (limited light)**: refills the carried lantern; one canister adds 25% (search summary of a guide, memory otherwise).
- **Laudanum (healing items)**: heals (Wikipedia).

**Sanity**
- **Drains (sanity)** with long darkness, seeing monsters, horrific events and scripted moments such as a door swinging open [Game Developer].
- **Restores (sanity)** by standing in light; sanity potions were cut late [Game Developer]. Light sources help restore it [Wikipedia].
- **Shown (sanity)**: no number; a brain picture in the inventory, screen pulse and an audio cue that worsens [Game Developer].
- **Effects (sanity)**: hallucinations, more chance of attracting monsters, then mobility loss at zero; zero is lethal on higher difficulty [Wikipedia].

**World rules**
- **Lantern (torch)**: held light, burns oil; lighting candles with tinderboxes leaves permanent light.
- **Darkness as enemy (darkness hurts)**: the designer's stated aim that darkness itself is a threat [Wikipedia].
- **Water (new mechanic)**: flooded rooms with a hostile thing living there; some rooms drain only after a puzzle.

**Saving and UI**
- **Autosave (save and load)** on normal; Hard Mode: no autosave and manual saves cost 4 tinderboxes each [Wikipedia].
- **Hard Mode**: zero sanity kills, enemies faster and harder hitting, danger music removed [Wikipedia].
- **Journal and notes (examine)**: found notes and diaries explain the story (memory).
- **UI (inventory)**: minimal; items in inventory grid; sanity via brain picture [Game Developer].

## 3. Themes and features

- Gothic castle with dungeons, a cistern, archives, a prison and an inner sanctum; Wikipedia names the castle and its inner sanctum [Wikipedia]; exact area list from memory.
- Amnesia plot: the protagonist forgets what he did; flashback notes.
- Quiet ambience, creaks, breathing, a heartbeat when danger is near (memory).
- Three main endings plus a secret fourth earned by waiting in a cell after capture [Wikipedia].
- Difficulty settings: normal and hard.
- Physics puzzles: a lever, gear, pipe, keys, chemical and a machine part (kinds only, memory).

## 4. Level layout and count

- **Style**: a connected castle split into zones; each zone is a few rooms and corridors with one chokepoint, key item or gate to the next zone. Rooms have dark corners and doors that can be shut.
- **Counts**: about 4-6 main zones (memory) plus a prologue and a finale; a normal playthrough takes about 8 hours (memory). Hidden alcoves and side rooms hold oil and tinderboxes.
- **Pacing**: long quiet explore, a puzzle, then a monster scare; one chase per zone.
- **Gates**: key item or machine puzzle at the end of each zone; final area unlocked after three orb or mark puzzles (memory).
- Never copy: the castle's rooms, puzzle chains, and cell layouts. Record as "house of rooms joined by shut doors", "flooded hall with a loop", "one long corridor chase".
- **Run length (looked up)**: about 8-10 hours for the story, about 10.5 hours with every secret (How Long to Beat and Game Rant search summaries).

**Units in play order** (the original's own units; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | The castle's upper halls and archive rooms (a dark interior where the hero wakes) | 6-10 rooms and corridors (memory) | 20-30 minutes (memory) | Mouse-drag doors and drawers, the lantern and oil, tinderboxes and candles, the first notes, a sanity scare; no monster attacks yet (memory) |
| 2 | Archive tunnels and lower store rooms | 8-12 rooms (memory) | 30-45 minutes (memory) | The first walking monster, hiding in the dark, shut doors, the first chase |
| 3 | Three machine wings reached from one hall (a refinery, a lab, a wine cellar) | 3 branches of 5-8 rooms each (memory) | 1.5-2 hours (memory) | Item and physics puzzles to restart a lift: a chemical mix, cogs, a drill part; patrols |
| 4 | A flooded cistern | 2-3 flooded halls (memory) | 30-45 minutes (memory) | The water monster: crates as stepping stones, a thrown body or object as a lure |
| 5 | The morgue and back halls | 5-8 rooms (memory) | 30-45 minutes (memory) | Darker rooms, more monsters, the creeping dark (memory) |
| 6 | The castle prison | a cell block on 2 floors (memory) | 1-1.5 hours (memory) | Capture and escape, the heavy monster, the secret-ending cell |
| 7 | The choir and nave | 4-6 large halls (memory) | 45-60 minutes (memory) | Long dark halls, a long chase, few light sources |
| 8 | The inner sanctum and the final chamber | 3-4 rooms (memory) | 20-30 minutes (memory) | The finale and the choice of endings |

**Unit 1 for our build**: the castle's upper halls, a dark interior of 6-10 rooms and corridors (memory), 20-30 minutes (memory).

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Common walking monsters (weaker type; slow, low aggression on first sight; never more than 3 in one place per fan observation) | Patrol or idle; notices by sight and sound; searches where the sound was; chases until you break sight, then searches the last seen place; hits Daniel for a large share of health; breaks doors; flinches back if you fall out of view; counts per place small | **Pallid hauler** [`wrapped_shambler`]: tall bound figure that shuffles and hits |
| E2 | Rare heavy monster (one hit may kill, only one at a time per fan view) | Same senses but faster to anger; patrols corridors; breaks doors in one hit; kills in one hit | **Mossback** [`orc_brute`] |
| E3 | Water monster (called Water Lurker internally; distractible by thrown things) | Lives in flooded rooms; hears splashes and follows them; attacks if you wade; can be lured away by a thrown object into water; leaves a gap to cross; won't leave water | **Pondweir** (new model): long eel-like grey-green body with a flat head and tiny eyes |
| E4 | Invisible shadow-style threat (a creeping darkness that tracks in some rooms) | Grows if you stay in darkness; vanishes in light; no hit but sanity drain (memory) | **Gloom creep** (new model): dark floor patch that grows |
| E5 | Final boss-like heavy at the end | Fixed in a hall; must be avoided by puzzle; one place only (memory) | **Bellyguard** [`armoured_ogre`] |
| E6 | Scripted hallucination monsters | Appear, look away, drain sanity; never hurt | **Ghost** [`ghost`]: faint pale shapes; sanity drain |
| A1 | None (no allies or merchants) | – | – |

## 6. Goals and achievements

- **Win**: escape the castle (three endings plus one secret).
- **Lose**: health to zero reloads the last save; zero sanity on hard = death.
- **Goal**: go down through the castle zones, solving each zone's gate, to the inner sanctum, keeping light and sanity up.

**Unit 1 must-complete** (each one a check can tell is done):
- Pick up the lantern.
- Light at least 3 candles with tinderboxes.
- Read the first note.
- Find the zone's key item and open the gate to the next zone.
- Reach the zone's exit with sanity above zero.
- **Achievement kinds**: finish without using the lantern much; escape a chase by closing a door; survive N chases; hide in dark for N seconds; complete a physics puzzle with a thrown object; read N notes; fill the oil cap; finish at each of the endings; finish Hard Mode; finish with no deaths; never use laudanum; save N times; lure the water monster away; collect all hidden items; find the secret ending; break a door-barricade chase; survive a flooded room; look at no monster for a chapter; use fewer than N tinderboxes; pick up the lantern in the first zone; light a candle in the first area.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| "Amnesia", Daniel, Alexander, the castle, the orbs | Our own name and gloomy house setting |
| Monster names and looks (Gatherers, brute, water lurker) | Section 5 creatures |
| Story, notes, diaries, voices | New writing |
| Each puzzle (specific gears, machines, chemicals) | Our own puzzle building blocks |
| Music, sounds | Own ambience |

**Not allowed for a building agent**: castle map, any room layout, any puzzle chain, the notes' text, monster designs, the brain-picture UI as drawn, the secret ending's cell trick as such.

## 8. Match against what we already have

**Base** (rescored 30 Nov 2026): the walking sim in first person, a fixed level with `"combat"` for health and creatures but no player hit, `"stealth"` for sight, light, hearing, search and hide spots, `"stalker"` for the sanity bar and scares, `"stances"`, `"physics"`, level pieces and adventure hotspots. The old block-sandbox scores that still hold (inventory, doors, light) were kept.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person | walking sim first person | 90 | Hands holding items new |
| M2 Walk, run, crouch | stances sprint and crouch | 90 | Data |
| M3 Slow when low sanity | stalker sanity bar, status `slow` | 40 | Slow by the sanity value |
| M4 Physics grab and move | physics bodies push, G carry | 50 | Mouse-drag doors and drawers |
| M5 Throw objects | physics Q throw; stealth `make_noise` | 50 | Join the throw to the noise |
| M6 Doors shut and break | Placed doors keep creatures out; no break | 55 | Creature door break |
| M7 Barricades | Blocks | 40 | Place blocks as barricade; creatures need to break |
| M8 Hide in dark | stealth light `zones`, `dark`, hide spots | 80 | Data |
| M9 No combat | Creature hostile data only | 70 | Disable weapon use in record |
| M10 Health few hits | 20 hearts | 70 | Tune damage |
| M11 Tinderboxes | light pickups (`limited-light`) | 60 | Single-use lighting of a candle |
| M12 Lantern with oil | extras_e `torch` with a battery, light pickups | 75 | Oil as the battery |
| M13 Laudanum heal | standin `healing_items` | 85 | Data |
| M14 Sanity meter | stalker sanity bar | 60 | Drain by dark and by looking |
| M15 Hallucinations | stalker static, `screen_warp` | 40 | Hallucination shapes |
| M16 Autosave and hard save cost | save slots and rules | 60 | Tinderbox cost per save |
| M17 Inventory | 36 slots | 80 | Smaller grid |
| M18 Notes and journal | adventure hotspots (read) | 70 | Notes text |
| M19 Difficulty modes | extras `difficulty` | 75 | Record flag |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Walking monster | stealth guards (sight, hearing, search, patrol) | 75 | Door breaking new |
| E2 Heavy monster | stealth guard + heavy data attack | 70 | One-hit kill, door breaking |
| E3 Water monster | swimming `aquatic` kinds, stealth noise | 35 | Water-bound, lured by splashes |
| E4 Shadow | None | 5 | Light-driven threat |
| E5 Big guard | boss record standing at `at` | 50 | Fixed guard |
| E6 Hallucination | stalker freeze and jumpscare | 30 | Visual only |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Castle zones with gates | fixed level + level pieces keys and doors | 70 | Hand-built zones |
| F2 Darkness | Light level rules | 60 | Make night permanent inside |
| F3 Puzzle items | level pieces levers, hotspots use and combine | 70 | Our own puzzle blocks |
| F4 Gothic look | Dungeon prop kit, `stone_wall_segment`, `torch_wall`, `door_dungeon`, `prison_door` | 85 | Reuse |
| F5 Ambience, sounds | `ambience dungeon`, `hurt`, `door` | 60 | More heartbeat and breath |
| F6 Endings | Achievements and `win` event | 30 | Multiple endings flag |
| F7 HUD minimal | HUD widgets | 70 | Hide bars |

| F8 Unit 1: dark upper castle halls, 6-10 rooms, lantern, candles, first note, key gate | fixed level + stealth light zones + light pickups + hotspots + level pieces | 75 | One fixed level record |

Counts: mechanics 19, AI 6, features 8 = 33. At 80 or more: M1, M2, M8, M13, M17, F4 = 6 of 33 (18%) (was 3 of 32, 9%, before the 30 Nov rescore).

## 9. To build (everything under 80)

### Code
1. **Sanity drain rules on the stalker's bar** (dark, looking at monsters, scares; M3 40, M14 60, M15 40, E4 5, E6 30).
2. **Door breaking for the stealth guards** (sight and search are built; E1 75, E2 70, M6 55).
3. **Single-use tinderboxes on candles; oil as the torch battery** (M11 60, M12 75).
4. **Barricades that creatures must push or break** (M7 40; hiding by light is built, M8 80).
5. **Mouse-drag doors and drawers; a throw that makes noise** (M4 50, M5 50; lures E3 35).
6. **Water-bound lure AI** (E3 15).
7. **Notes reader and endings** (M18 10, F6 30).
8. **Difficulty flag** (M19 15).

### Model / art
1. New models: Pondweir (E3), Gloom creep (E4). picture wanted: the eel monster in a flooded hall.
2. Hand-with-lantern first-person model and a throw clip.
3. Castle pieces: arched hall, cistern pool, prison cell block (extend F4).

## 10. Not verified

- Looked up: Wikipedia for sanity effects, no combat, tinderbox/oil, hard mode save cost 4, three endings plus a secret, physics; Game Developer sanity deep dive for drains and cues; search summaries for the two monsters and fan counts.
- From memory: zone and map counts, play length, crouch/run/jump, throwing, lean, oil percentages beyond 25%, monster speeds and damage, the shadow monster's exact rules, the finale's fixed guard, journal details, hallucination kinds.
- Unsure: the fan claim about "no more than 3 in a place and one heavy at a time" is community opinion.
- In our code: (old note, now stale) the creature AI chased through walls; the stealth base now gives sight, light and search, and boss records make bosses.
- Deepen pass 30 Nov 2026: a web search (How Long to Beat, Game Rant summaries) gave 8-10 hours for the story and about 10.5 for every secret. No source for the zone order was read; every unit row (kinds, order, rooms, minutes) is (memory), as are the lift-machine wings and the creeping dark's zone. The lean line in section 2 is unsure: the earlier series had one (memory).
- Rescored 30 Nov 2026 against WHAT_WE_HAVE, base moved to the first-person walking sim with combat, stealth and stalker: 22 rows (M1-M5, M8, M11-M16, M18, M19, E1-E3, E5, E6, F1, F3, F7): 9% -> 18% (with the new F8 row).
- Owner decision: the invisible water monster's lure gimmick is the trademark; behaviour kept, look changed.
