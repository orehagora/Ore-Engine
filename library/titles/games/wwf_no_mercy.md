# Breakdown: WWF No Mercy (2000, single-player and up to 4 players; Nintendo 64)

Facts came from Wikipedia (the game's page) and web-search summaries of fan guides (GameFAQs-type pages cannot be read directly).
Numbers not found are marked "(memory)" and listed in section 10. Opponents and partners are AI.

## 1. Core idea

Two or more wrestlers fight in a ring: strike, grapple, build a momentum meter, hit the finishing move, and pin or
force a submission. Outside the ring a story mode strings matches into a title chase with branching results. What cannot
go: the grapple-and-counter loop, the meter that unlocks the finisher, the pin count, and a roster to choose from.

## 2. Mechanics

- **Camera and view (third person)**: Fixed broadcast-style camera following the ring action, third person from the side (memory).
- **Movement (new mechanic)**: Walk and run in and out of the ring; climb turnbuckles and ropes; leave the ring and use the area outside (memory).
- **Strikes (new mechanic)**: Strike button gives punches and kicks; a direction plus the button changes the move (looked up: button plus direction gives different moves).
- **Grapples**: A tap gives a quick grapple, a held button a strong grapple; front and back grapples exist; each gives a set of moves by direction (looked up: strong grapple needed for a special; memory for the rest of the set).
- **Reversal (new mechanic)**: One button (L) reverses an opponent's grapple and switches front to back (looked up). Computer opponents tend to reverse everything (looked up).
- **Attitude meter (new mechanic)**: Building it by attacking raises pinfall and submission chances; a full meter allows the finisher (looked up). A flashing "Special" shows when it is ready (looked up).
- **Finisher (new mechanic)**: A strong grapple while the meter flashes, then a stick tap (looked up). Stealing the opponent's finisher with a second button pair (looked up).
- **Damage and body parts (new mechanic)**: Damage lands on body areas; weakened limbs make submissions easier (memory).
- **Pin and submission (new mechanic)**: Pin count to three; kick-out chance falls with damage; submissions are a tap-out meter fight (memory).
- **Weapons and backstage (new mechanic)**: Weapons and environment objects can be used; backstage areas allow brawls (looked up).
- **Match types (new mechanic)**: Singles, tag, multi-person, handicap, ladder (new in this game, looked up), table, cage, last-man, Royal-Rumble-style, hardcore and a few others (memory for all but ladder).
- **Players (local multiplayer)**: Up to four players in a match (looked up).
- **Create-a-wrestler (character customiser)**: Up to 18 created wrestlers (looked up); more moves, body options, entrances, allies, rivals, ring attire (looked up).
- **Roster (character select)**: Over 60 playable characters (looked up).
- **Championship Mode (new mechanic)**: Single player, seven paths, one per title; branching by choices and by winning or losing certain matches (looked up).
- **Survival Mode (new mechanic)**: Beat as many opponents as possible without losing; earns currency (looked up).
- **Mall (shop) (new mechanic)**: Spend earned currency to unlock extra characters, arenas, create-a-wrestler moves and costumes (looked up).
- **Saving and UI (new mechanic)**: Cartridge save (memory); HUD shows health bars (memory), the meter under each name (looked up), a pin count.

## 3. Themes and features

- Over-the-top pro wrestling show style: entrances, crowd, ring announcer (memory).
- Backstage areas, an arena shell, a ring with ropes and turnbuckles.
- Story chase for championship belts with rivalries and betrayals (looked up in general terms).
- Four-player party fights.
- Large create-a-wrestler tool.

## 4. Level layout and count

- **Rings and arenas**: A set of arena looks (count not found, memory: about 10-15) and a few backstage rooms; all use one ring size (memory). Unlockable arenas in the mall (looked up).
- **Championship Mode**: Seven title paths (looked up). Each path is a chain of matches with branching on results; a typical path is 10-20 matches (memory).
- **Progression**: Win to advance the chain; losing branches to a different story rather than ending it (looked up).
- **Run length**: A title path takes a few hours (memory); exhibition matches 5-15 minutes.

**Units in play order** (the original's own units; sources in section 10). Every unit is a match in a wrestling ring inside an arena, with backstage rooms behind; the units are the modes and title paths in the order a new player meets them:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | First exhibition singles match (wrestling ring in an arena) | 1 match, 1 opponent | 5-15 minutes | strikes, grapples, reversals, the meter and finisher, pin and submission |
| 2 | First title path, a lower belt (same rings, story scenes between) | a chain of 10-20 matches (memory) | 2-4 hours (memory) | branching on wins and losses, run-ins, outside-the-ring and backstage brawls |
| 3 | Tag title path (same rings) | a chain of matches (memory) | 2-4 hours (memory) | AI partner, tags, saves on a pin |
| 4 | The other title paths, the top belt last (same rings) | 7 paths in all | 10-20 hours for the set (memory) | ladder, table, cage, multi-person and rumble matches; tougher champions |
| 5 | Survival mode and the shop | as many opponents as you last | 15-60 minutes a run (memory) | currency, unlocks of characters, arenas, moves and costumes |

**Unit 1 for our build**: one singles match in one wrestling ring inside one arena against one AI brawler, about 5-15 minutes.

## 5. Everything with AI

Replacement rule: every wrestler is an invented fantasy brawler keeping the behaviour mechanics.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Opponent singles wrestler, rookie to star (60+ roster, many with their own stat lines) | Approaches, circles, strikes with 1-3 hit strings, grapples when close, uses signature moves, builds meter and uses its finisher when full, reverses nearly every move at high level (looked up), goes for pins when you are low | **Brawlers** by body type: heavy [`orc_brute`], lean [`skeleton_warrior`], tall [`yeti`], small fast [`goblin`], armoured [`knight_enemy`] |
| E2 | Tag partner (AI) | Stays outside until tagged, runs in to break pins, fights the nearest opponent | Same bodies in the player's colour |
| E3 | Opponent tag team | One fights while the other waits at the apron, tags on damage, interferes on a pin | Pair of **Brawlers** |
| E4 | Multi-person match opponents (triple, four-way, rumble) | Each fights the nearest, one pins when another is down, throws others out in rumble | **Brawlers** x3-4 |
| E5 | Referee | Counts pins and submissions to three, can be bumped, rarely sees ring-out cheating (memory) | **Ledge goblin** [`goblin`] in a striped tint |
| E6 | Bosses of story paths (champions) | Same as E1 with higher health, shorter reversal window for you, more finishers | **Stone giant** [`stone_golem`] |
| E7 | Backstage interferers (managers, run-ins) | Appear at story beats, hit you or your opponent (memory) | **Ember imp** [`imp`] |
| E8 | Crowd | Static cheering | none, ambience only |
| E9 | Created wrestlers' AI | Same AI by their move set | Same models |

## 6. Goals and achievements

- **Goal**: win the title at the end of each of the seven paths.
- **Win**: pin or submit the opponent.
- **Lose**: pinned or submitted, ring-out or disqualified in match types that use it (memory).

**Unit 1 must-complete** (each one a check can tell is done):
- Land a strong grapple and reverse one of the opponent's grapples.
- Fill the meter until the finisher is ready, then land the finisher.
- Pin the opponent for a three count, or make them tap out.
- See the winner shown at the end of the match.


Achievement kinds:
1. Win a first match.
2. Win a title in each of seven paths.
3. Use a finisher.
4. Steal an opponent's finisher.
5. Reverse 10 grapples in one match.
6. Win by submission.
7. Win a ladder match.
8. Win a four-person match.
9. Survive 10 opponents in survival mode.
10. Earn enough currency to buy the first unlock.
11. Unlock every arena.
12. Create a wrestler and win with them.
13. Win a backstage brawl.
14. Win a match without taking a finisher.
15. Win with a pin after a table or ladder drop.
16. Win a tag match without being tagged out.
17. Branch a story path by losing on purpose.
18. Finish a match under 2 minutes.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| All real wrestlers (60+), their names, looks, entrances, finishers and theme music | Invented brawlers with invented names and looks (record + models in section 5) |
| The league's name, logo, belts' names and designs, show names | An invented fighting league, "Iron Ring League", with invented belts |
| Real people (managers, announcers, referees) | Invented stand-in characters |
| The seven specific story paths and their scripted plots | Seven new stories written in the record |
| Arena and ring looks that copy a real show | Invented arena shapes |
| Licensed and original music, voices, announcer lines | Our own tracks, no voice |
| Move names tied to a real wrestler | Generic move names |

Not-allowed list: any real wrestler, the league's name and logo, real manager or announcer, the original roster list, the original story paths, any licensed music.

## 8. Match against what we already have

Base: **neither**. The walking sim has no enemies; the sandbox has first-person melee against single creatures. A grappling ring game needs a new third-person fighting base with two (or more) bodies and a ring. No multi-body contact exists, no grapples, no ragdoll.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Broadcast camera | walking sim follow camera | 35 | Side camera that tracks two bodies |
| 2 Movement and ropes | `game.cpp _move`, ladders (`climb` blocks) | 30 | Ropes/turnbuckles climb |
| 3 Strikes | `sandbox.cpp attack` | 25 | Directional strikes |
| 4 Grapples (quick/strong, front/back) | none | 0 | New: two bodies lock |
| 5 Reversal | none | 0 | Timed counter |
| 6 Attitude meter | `survival.cpp` meters | 25 | New bar |
| 7 Finisher | none | 0 | Scripted two-body clip |
| 8 Body-part damage | none | 0 | Per-limb health |
| 9 Pin and submission | none | 0 | Count and mash |
| 10 Weapons and backstage | held items, level pieces | 20 | Item use on a body |
| 11 Match types | none | 0 | Rules per match |
| 12 Four players | none | 0 | Bots fill all four |
| 13 Create-a-wrestler | streamer part swaps (head/hair/hat) | 35 | Body and move editor missing |
| 14 Roster of 60+ | `h_*` and `s_*` bodies (53) | 45 | Move sets are the cost |
| 15 Championship Mode | `next` chain | 30 | Branching needs data |
| 16 Survival Mode | spawning | 10 | Endless opponents |
| 17 Mall | trading list | 15 | Currency and unlocks missing |
| 18 Saving and UI | sandbox save, HUD bars | 35 | Bars and menus for two sides |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Opponent wrestler | hostile creature with data attacks | 20 | No grapple or counter |
| E2 Tag partner | pets | 15 | Tag rules missing |
| E3 Tag team | none | 5 | Waiting-at-apron AI |
| E4 Multi-person opponents | groups spawn | 15 | Target-nearest-body logic |
| E5 Referee | none | 5 | Count logic |
| E6 Champions | `boss` code | 20 | Higher stats |
| E7 Interferers | spawn timing | 10 | Scripted entry |
| E8 Crowd | ambience sounds | 60 | Ambience only |
| E9 Created wrestler AI | none | 5 | Data-driven moves |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Ring arena | fixed level boxes | 40 | Ropes and apron pieces |
| F2 Arenas count | records | 35 | New environments |
| F3 Seven paths | chain of records | 30 | Branches |
| F4 Entrances | none | 5 | Walk-in sequence |
| F5 Auto-player | `sandbox_bot` | 5 | Fight bot |
| F6 Modes and title paths in play order (exhibition, paths, survival) | `next` chain, title menu | 25 | Menu rows plus the path chain of F3 |

Counts: 18 mechanics, 9 AI, 6 features = 33. At 80 or more: 0 of 33 (0%).

## 9. To build (everything under 80)

### Code
1. **Two-body grapple system** (quick/strong, front/back, move sets) (4 0, 5 0, 7 0, 9 0, E1 20).
2. **Wrestling AI**: approach, strike, grapple, reverse, finisher, pin (E1-E4, 5 0).
3. **Ring and rope rules**: ring-out, ropes, corner, apron (2 30, F1 40).
4. **Attitude meter and finisher** (6 25, 7 0).
5. **Match types as data** (11 0, 12 0).
6. **Create-a-wrestler editor** (13 35).
7. **Championship branching and mall** (15 30, 16 10, 17 15, F6 25).
8. **Body-part damage** (8 0).

### Model / art
- Eight invented brawler bodies with fight clips (grapple, climb, finisher): new clips, existing bodies reused.
- Ring with ropes and corner posts, `picture wanted: the ring with arena lights, for the model`.

## 10. Not verified

- Looked up: Wikipedia (platform, release, 4 players, 60+ roster, 18 create-a-wrestler slots, ladder match, Attitude meter, Championship seven paths, Survival, Mall, AI reversals), web-search summaries of fan guides (grapple types, L-button reversal, finisher flow, copying finishers).
- From memory: camera, body-part damage, pin and submission rules, full list of match types, arena count, path length, referee behaviour, HUD, saving.
- WHAT_WE_HAVE only; no code opened.
- Edition: the N64 game only; the PS2 successors' features were not used.
- Owner decision: the real wrestlers and the league go on the redesign list (section 7); the steal-a-finisher mechanic is a series signature, kept under another name.
- Deepen pass (30 Nov 2026): one web search (summaries of Wikipedia, Wikiwand, TV Tropes): seven paths, one per belt, branching on results and in a few matches on how big the win or loss was; no match count per path found. New (memory): path lengths and every minute range in the unit table except the exhibition match, the order of the paths.
