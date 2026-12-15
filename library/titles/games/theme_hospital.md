# Breakdown: Theme Hospital (1997, the single-player campaign)

Facts looked up on Wikipedia (Theme Hospital article), the CorsixTH project wiki on GitHub (room list, disease list,
campaign guide), and web-search summaries (StrategyWiki, MobyGames; those sites refused direct reads). Our side comes
from `library/titles/WHAT_WE_HAVE.md`. Anything marked "(memory)" is not confirmed.

## 1. Core idea

A management game seen from above. You build a hospital from room blueprints, hire staff, and keep a stream of sick
patients moving: reception, diagnosis, treatment, cure. Money, reputation and queue length push against each other.
Each hospital has goals (money, reputation, cures, value) and fail limits (too many deaths, no money, reputation
too low). It is played with the cursor on a pause-able live simulation. The comedy is in the ailments and the
cartoon staff. What cannot be removed: patients with illnesses that must be diagnosed then cured in the right
room by the right staff, a budget, and the wait-queue pressure. Without them it is just a building toy.

## 2. Mechanics

**Camera and view**
- **Fixed isometric view**: a scrolling top-down-at-an-angle view of the hospital floor plan; the player never controls a body (memory: zoom levels, scroll with edge or keys).
- **Pause and speed**: the game can be paused, and speed changed; building works while paused (memory).

**Building**
- **Blueprint rooms**: place a blueprint, set doors and windows, then add required and optional furniture (Wikipedia). There are 23 unique rooms (CorsixTH room list).
- **Build time at the start**: each level gives time to build before patients arrive (Wikipedia).
- **Room unlocks**: most rooms must be researched before use (Wikipedia).
- **Room kinds**: reception and GP's office, diagnosis rooms (several), psychiatric, ward, operating theatre, pharmacy, clinics for special cures (hair, tongue, bones, DNA), staff room, toilets, research, training (CorsixTH).

**Staff**
- **Four staff kinds**: doctors, nurses, receptionists and handymen (Wikipedia). Each has statistics; doctors can be trained to raise them (Wikipedia).
- **Doctor specialties**: a doctor can qualify as researcher, surgeon or psychiatrist; rooms need the matching one (search summary).
- **Wages and tiredness**: staff cost wages, tire, and rest in a staff room (memory).
- **Handymen**: water plants, clean and repair machines (memory; plants confirmed in search summary).

**Patients and illness**
- **34 diseases** in the CorsixTH list (so 34 or close; some versions count fewer); each is diagnosed in some rooms, then cured in one treatment room; some cures need two surgeons (CorsixTH).
- **Diagnosis then cure**: the patient visits diagnosis rooms until the illness is known; then goes to the cure room (CorsixTH).
- **Queues and patience**: patients wait in a queue and may leave or die if kept waiting (memory); death count is a fail condition (Wikipedia).
- **Prices**: each cure has a price you can change (memory).

**Events**
- **Epidemic**: a disease spreads fast; you can cure all affected before an inspector arrives; failure is a fine and a lost reputation (Wikipedia).
- **Emergencies**: a batch of patients that must be cured within a time limit or they die (Wikipedia).
- **Other random events**: earthquakes, VIP visits (memory).

**Economy**
- **Money**: building costs, wages, cure income; a loan can be taken (memory).
- **Hospital value and reputation**: reputation steers how many patients come (Wikipedia).
- **Research**: a research room and researcher raise new rooms, cures and improvements (Wikipedia).

**UI and saving**
- **Mouse-driven screens**: build menu, staff list, town map, finances, policies, charts (memory).
- **Save**: save anywhere (memory).

## 3. Themes and features

- Tone: absurd comedy medicine, cheerful jingles and a deadpan announcer voice.
- Setting: a cartoon hospital with silly diseases such as a swollen head or a floppy tongue (search summaries); ghosts and pests (memory).
- Modes: campaign hospitals, custom maps (memory), difficulty levels Junior and Doctor/Consultant (CorsixTH).

## 4. Level layout and count

- **Count**: 12 levels in the campaign (CorsixTH campaign guide); the original DOS game may list more hospitals (search summary counted 12 to 13 named hospitals on StrategyWiki).
- **Layout style**: a plot of floor, partly built on, with a fixed reception door and some walled-off land you can buy later (memory). Every level is a hospital, no wide map.
- **Pacing**: later levels add more diseases, tougher goals and more events (Wikipedia).
- **Goals**: each level has 3 to 5 win criteria, from bank balance, hospital value, cure count, cure percentage, reputation (CorsixTH; every level has bank and value goals; 11 have a cure count; 9 a cure percentage; 8 a reputation goal).
- **Fail**: each level has 2 or 3 lose conditions, from a reputation floor, a negative bank floor, and a maximum share of deaths; they are stricter on the harder difficulty (CorsixTH).
- **Run length**: 30 to 60 minutes a level (memory).
- **Progression**: finish a level to unlock the next, harder one (Wikipedia).

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Patients (the sick; roughly 34 disease variants) | Enter at the door, queue at reception, are sent between rooms, wait with patience that falls; leave or die if kept waiting; pay on cure | `mushroom_walker` "spore clients" in many tints, each with a different silly swelling (new head/cap swap only) |
| E2 | Special patients (VIP visitor, emergency batch) | VIP: a visitor who rates the hospital; emergency: a batch that must be treated in a time (Wikipedia) | `goblin` "tall hat guest" for VIP; emergency batch reuses `mushroom_walker` in red |
| E3 | Doctors | Walk to the room they are assigned, treat a patient there, tire, take rest, can be trained (Wikipedia) | `s_robot` style "clockwork tenders" in bodies from `h_*` people kit, not the original's white coats |
| E4 | Nurses | Staff the pharmacy and ward (search summary) | `h_healer` hooded orderly figures |
| E5 | Receptionists | Send arriving patients to the right place; at least one needed (search summary) | `s_granny` "desk clerk" |
| E6 | Handymen | Water plants, clean litter, repair machines (memory) | `s_worker` figures with a hard hat |
| E7 | Inspector | Arrives during an epidemic; fines or rewards (Wikipedia) | `s_gent` figure in a top hat |
| E8 | Ghosts of dead patients (memory) | Float round the hospital and scare patients | `ghost` (finished model), already unlike the original |
| E9 | Pests, vermin (memory) | Wander; handymen clear them | `rat` and `bird` |

Behaviour a bot needs (the player is a manager, not a body): The AI "manager" must place a room set in a good order
(reception, GP's office, diagnosis, cure rooms), hire the needed staff, pause on events, research next rooms, and keep
queues short. There are no other players.

## 6. Goals and achievements

- Win a hospital by meeting every criterion for the level; lose when a fail limit is hit (CorsixTH, Wikipedia). Win the game by clearing the last level.
- Achievement kinds (our words): finish level one; cure 100 patients; cure 500; cure every disease once; clear an emergency in time; beat an epidemic before the inspector; reach top reputation; build every room type; train a doctor to full skill; make a profit three months in a row; run a hospital with no deaths; complete a level on the harder difficulty; research every room; hire a full-time handyman team; clear a level with the first build unchanged; pay off the loan early; cure 20 patients in a day; keep every queue under five; win with the fewest rooms; finish the campaign.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Theme Hospital", logo, mascots | Our own title |
| Disease names and their comic ailments (all 34) and the exact cure-room pairing | A fresh list of ailments for our patients, sorted by kind of cure, written by us |
| Room names and the exact 23-room list and their furniture | Rooms rebuilt as kinds: diagnosis, cure, rest, research, with our names |
| Hospital names and the exact level list | Ours, in section 4 style |
| Staff looks, announcer voice, jingles, jokes | New voice-less announcer text and our own sounds |
| Scenarios of events (epidemic, emergency, earthquake) | Generic words may stay; look and name must differ |

Not-allowed list for a building agent: the original's disease names, room names, hospital names, announcer lines,
patient and staff looks, music and sound effects.

## 8. Match against what we already have

Base: neither base fits. The walking sim has one body and no building; the block sandbox has a voxel world and
creature AI but no roster of staff or patients. WHAT_WE_HAVE section 6 says "card, board, strategy, puzzle and
point-and-click games score low everywhere" and that cursor play exists only in the sandbox screens.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Isometric top-down camera | `cam.offset` straight above (no record uses it) | 25 | Add pan, zoom and edge scroll |
| M2 Pause and game speed | `hud.cpp pause_menu` pauses; no speed | 40 | Add speed levels |
| M3 Blueprint room building | level editor block mode (fill a box) | 20 | Place a room plan with doors, windows; needs cursor in-game |
| M4 Furniture placement | level editor adds models | 25 | Same, in play |
| M5 Research and unlocks | `achievements.cpp` unlocks list | 15 | Research room and unlock tree |
| M6 Staff hire, wages, tiredness | `survival.cpp` hunger pips | 10 | Staff records with energy |
| M7 Staff specialties and training | none | 0 | Skill numbers and a training room |
| M8 Disease diagnose then cure chain | none | 0 | Patient state machine through rooms |
| M9 Patient queues and patience | none | 0 | Queue per room, patience meter |
| M10 Epidemic event | none | 0 | Event with a deadline |
| M11 Emergency event | none | 0 | Timed batch |
| M12 Money, prices, loan | none | 0 | Ledger and price setting |
| M13 Reputation and hospital value | none | 0 | Two scores |
| M14 Win and lose criteria per level | `genres.json`, records, LEVEL CLEAR | 30 | Goal list with several criteria |
| M15 Difficulty levels | none | 0 | Two threshold sets |
| M16 Mouse-driven menus | sandbox screens (cursor stack) | 35 | Build, staff, finance screens |
| M17 Save anywhere | sandbox save JSON | 40 | Save the hospital |
| M18 Sound and jingles | 54 sound ids | 40 | New sounds |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Patients | `creatures.cpp` passive wander, `mushroom_walker` | 20 | Wander exists; room-to-room routing does not |
| E2 Special patients | none | 0 | Event-driven arrivals |
| E3 Doctors | `villager` day schedule | 15 | Assigned to a room and patient |
| E4 Nurses | `h_healer` villager | 15 | Same as doctors |
| E5 Receptionists | `villager` | 15 | Stand at a desk, route patients |
| E6 Handymen | none | 5 | Task choosing |
| E7 Inspector | none | 5 | Event actor |
| E8 Ghosts | `ghost` model, flyer set | 40 | Behaviour must scare patients |
| E9 Pests | `rat`, `bird` wander | 55 | Wander plus handyman clean |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 12 levels | `next` chain in records | 25 | Level data and chain |
| F2 34 ailments | none | 0 | Data table, new content |
| F3 23 rooms | props: `hospital_bed`, `desk`, `door`, `ceiling_light` | 25 | Props help; room logic does not |
| F4 Level goals 3 to 5 each | `achievements.cpp` | 30 | Per-level criteria |
| F5 Fail rules | `survival.cpp` death only | 10 | New limits |
| F6 Comic tone | none | 20 | Writing |

Counts: mechanics 18 rows, AI 9 rows, features 6 rows, total 33. At 80 or more: 0 of 33 (0%).

## 9. To build (everything under 80)

**Code**
1. A manager base: top-down camera, pan and zoom, cursor placement in play (M1, M3, M4, M16, M2).
2. Patient routing: diagnose-then-cure state machine, queues and patience (M8, M9, E1, F2).
3. Staff system: roles, skills, wages, rest, training, assigned rooms (M6, M7, E3 to E6).
4. Economy and scores: money, prices, loan, reputation, value, goals and fail limits (M12, M13, M14, M15, F4, F5).
5. Events: epidemic, emergency, inspector, ghosts (M10, M11, E7, E8).
6. Research and unlock tree (M5, F3).

**Model / art**
- Room furniture pieces beyond `hospital_bed` and `desk` (scanner, pill bench, operating table): new models.
- A set of silly-swelling cap variations for patients (new head swaps). picture wanted: five patient heads.
- Staff bodies from the kit.

## 10. Not verified

- Looked up: building flow, staff kinds, epidemics, emergencies, win and lose rule shape (Wikipedia); 23 rooms, 34 diseases, 12 levels and goal counts (CorsixTH GitHub wiki); 12 to 13 hospitals (search summary of StrategyWiki).
- The original DOS campaign may have more hospitals than CorsixTH's 12; unresolved.
- Still from memory: camera details, wages and tiredness, loan, prices, other events, ghosts, pests, save, run length, sound.
- Our project facts come from WHAT_WE_HAVE only.
- Strategy and simulation play is outside both bases; the match is bleak by design.
