# Breakdown: Punch-Out!! (1987 NES, single player; the home game titled for a real heavyweight champion)

Facts came from Wikipedia (the NES game page and the 1987 game page) and web-search summaries of a Nintendo-guide site and StrategyWiki (that site refuses automated reads). Our side comes from `library/titles/WHAT_WE_HAVE.md` only.
Numbers marked "(memory)" could not be found. No page text addressed me.

## 1. Core idea

A fixed-camera boxing game seen from behind a small boxer. You face one opponent per bout in a ring. Each opponent has a fixed, learnable attack pattern with a visible tell; you dodge left or right, duck or block, then counter-punch in the opening. Landing a counter at the right moment earns a star that lets you throw an uppercut. Punches cost a stamina counter of hearts, so button mashing runs you dry. Bouts last up to three rounds and end by knockout, technical knockout or decision. Cannot be removed: one-on-one fixed view, pattern-learning opponents with tells, dodge/duck/block, hearts that drain, stars for counters, knockdown counts, and a ladder of ranked opponents.

## 2. Mechanics

### View and controls
- **Fixed behind-the-back view**: you are a small see-through-ish figure at the bottom, the opponent fills the screen (Wikipedia gives the view; the see-through detail is memory).
- **No walking**: you stand in place; the only movement is dodge left, dodge right, duck, and block (Wikipedia).
- **Controls**: d-pad plus two punch buttons plus start (memory); start throws the uppercut when a star is held (memory).

### Combat
- **Basic punches**: four: left and right jab to the head, left and right body blow (Wikipedia).
- **Uppercut**: only usable with at least one star (Wikipedia). It is the big damage punch (memory for the exact damage).
- **Stars**: up to 3. Earned by countering an opponent just before or just after certain attacks. One star is lost when you are hit; all are lost when you are knocked down (Wikipedia, guide site).
- **Hearts (stamina)**: drop when you are hit (a guide says 3 hearts a hit), when you block (1 heart), and when your punch is dodged or blocked (1 heart, guide site). At zero you turn pink, cannot punch, but can still dodge, duck and block. You refill only by avoiding the opponent's punches (Wikipedia). A knockdown drains all hearts; getting up restores some (Wikipedia). Starting hearts differ per opponent (guide site); the numbers are memory.
- **Opponent damage**: opponents have a health that your hits chip (memory); the screen shows a meter (memory). No numbers found.
- **Knockdown and the count**: the ref counts to 10. Fail to rise in 10 seconds = knockout (Wikipedia). Three knockdowns of one fighter in one round = TKO (Wikipedia).
- **Your lives in a bout**: you can get up 3 times per bout; the 4th knockdown is a loss (Wikipedia). Getting up uses a quick button press (memory).
- **Decision**: if 3 full rounds pass with no clear winner, points decide. Points come from landed hits; knockout punches and star-making punches score most (guide site). A few opponents cannot be beaten on points (Wikipedia: automatic loss unless knocked out).
- **Round length**: 3 minutes in the game clock (memory); about 1 real minute (memory). Not found.
- **Opponent attack patterns**: fixed, memorised; each has tells (flash, wind-up, pose) before it strikes (Wikipedia: fixed pattern; the tell detail is memory). Some have a special move; three returning opponents in the last circuit have new attacks (Wikipedia).
- **Counter windows**: tens of frames at 60 per second (memory).

### Progress, ranking and flow
- **Circuits**: three, Minor, Major, World, each ending in a title bout, then a final Dream Fight (Wikipedia).
- **Opponent count**: 14 (3 Minor, 4 Major, 6 World, plus the final boss) (Wikipedia).
- **Rank**: you start at the bottom of the Minor Circuit and climb by winning. A title-bout loss drops you 1 place in Minor or Major, 2 in World. A first loss to a ranked opponent gives a rematch; a lost rematch drops you 1 place. A third loss, or a loss in the Dream Fight, ends the game (Wikipedia).
- **Passwords**: the game gives a code to resume (memory).
- **Cutscenes and trainer**: a trainer speaks between rounds with a hint (memory).

### Presentation
- **HUD**: heart counter, star count, round clock, both fighters' points and the ref's count shown as text and bars (memory for layout).
- **Sounds**: bell, hits, crowd (memory).

## 3. Themes and features

- Cartoonish boxing circuit: each opponent is an exaggerated caricature of a nationality or type with a gimmick, big and small bodies, comic taunts.
- Tone: light, arcade, fast, comic, with serious tension in the knockdown count.
- Modes: single player, circuit mode, an exhibition-like password resume (memory). No two-player.
- A hidden last boss unlocked by clearing the circuits (Wikipedia).

## 4. Level layout and count

- One ring. There are no levels: 14 bouts, each a flat ring with ropes and a crowd backdrop; only the opponent, the crowd tint and the ring colour change (memory).
- Order: Minor 3 opponents, Major 4, World 6, then the Dream Fight. Rematches reuse the same opponent (Wikipedia).
- Gate: you must win the title bout of a circuit to enter the next. A second chance exists through rematch; the game ends at the third loss.
- Length: a full run is about 20-30 minutes for an expert, an hour or more for a learner (memory).

## 5. Everything with AI

Every opponent shares one rule: stands in the ring, runs a fixed loop of attacks with a tell before each, can be hit only in the windows between, flinches on a clean counter, goes down when his health is gone or a star-uppercut lands at the right time. Per-opponent numbers: (memory). Real boxers: the final boss in the 1987 game is a real person (Wikipedia); he and his likeness go on the redesign list.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Minor circuit opponent 1 (slow, easy) | Few attacks, long tells, one jab pattern, small health; teaches dodge and counter (memory) | **Cave goblin** [`goblin`] |
| E2 | Minor circuit opponent 2 | Two patterns, taunts that leave an opening, medium health (memory) | **Pot imp** [`imp`] |
| E3 | Minor title opponent | Fast jabs and a big body blow, first real test (memory) | **Moss ogre** [`orc_brute`] |
| E4 | Major circuit opponent 1 | Faster pattern, a block that must be broken with a body blow (memory) | **Rust guard** [`robot_guard`] |
| E5 | Major circuit opponent 2 | A dash or lunge special, then a long recovery (memory) | **Snow ape** [`yeti`] |
| E6 | Major circuit opponent 3 | A guard that turns your punches back; counters work only after his swing (memory) | **Plate ghost** [`haunted_armour`] |
| E7 | Major title opponent | Two-step pattern with a feint, high health (memory) | **Slab golem** [`stone_golem`] |
| E8 | World circuit opponent 1 (returner of E1 with new attacks) | Same opponent, three new attacks, higher health (Wikipedia says three return) | **Cave goblin, new moves** [`goblin`, red tint] |
| E9 | World circuit opponent 2 (returner of E2 or E3) | New pattern and a faster tell (Wikipedia) | **Pot imp, new moves** [`imp`, blue tint] |
| E10 | World circuit opponent 3 (returner of E4 to E7) | New attacks (Wikipedia) | **Rust guard, new moves** [`robot_guard`, gold tint] |
| E11 | World circuit opponents 4-5 | Fast dancer with sweeping body blows; a heavy with a slow knockout swing (memory) | **Bone fencer** [`skeleton_warrior`]; **Cactus bruiser** [`cactus_creature`] |
| E12 | World title opponent | Longest pattern, high health, a special that needs a perfect dodge (memory) | **Gargoyle champion** [`gargoyle`] |
| E13 | Final dream-fight boss (a real person in the 1987 game, flagged) | Very fast pattern, a knockout combo, high health; reached only after all circuits (Wikipedia) | **The Dream Warden** (new model: tall hooded wraith with gloves) |
| E14 | Referee, trainer and ring announcer | Ref counts to 10 and stops the fight on TKO; trainer gives a hint text between rounds; announcer reads names (memory) | Ref [`s_worker`], trainer [`h_healer`], announcer none (text only) |
| E15 | The player's boxer | Small, fast, three stars, hearts, up to 3 get-ups (Wikipedia) | **Our boxer** [`h_mascot`], new name and look (flagged) |

Count: 15 rows. Behaviour groups (fewer than 20 roster entries, so no more grouping needed): slow teacher (E1), taunter (E2), jabber (E3), guard (E4, E6), lunger (E5), feinter (E7), returner with new patterns (E8-E10), dancer (E11), heavy (E11), counter-needed special (E12), final boss (E13).

## 6. Goals and achievements

Goal: climb the three circuits and beat the final boss. Lose: a third loss, or any loss in the final bout.

Achievement kinds (our words):
1. Win your first bout.
2. Win by knockout.
3. Win by decision.
4. Win without being hit.
5. Win a bout using only dodges and counters (no blocks).
6. Get three stars at once.
7. Land an uppercut that knocks down.
8. Stand up from a knockdown.
9. Win after being knocked down twice.
10. Win a round with no heart left (pink the whole time).
11. Win the minor title.
12. Win the major title.
13. Win the world title.
14. Beat the final boss.
15. Win a rematch.
16. Beat a returner on his second meeting.
17. Win a bout in the first round.
18. Beat the game without a loss.
19. Win by TKO.
20. Win every bout with fewer than 5 hits taken.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, "Mike Tyson's" naming | New name such as "Cinder Ring Champion" (record) |
| The real heavyweight champion and his likeness, name and fight | The Dream Warden, a new creature (record); no real boxer anywhere |
| Every named opponent, nationality caricature, gimmick and taunt | Section 5 names; a new gimmick each (record) |
| The little hero boxer, his name and look | New name and `h_mascot` body (record) |
| The trainer, his name and lines | Our trainer [`h_healer`], new lines (record) |
| The 14 opponents, their order and attack patterns | New patterns with the same mechanics: tell, window, special (data) |
| Music, ring bell, crowd and announcer voice | New music; our sound ids (hit light/heavy, block, hurt, enemy_die) |
| The circuit names and ranking ladder labels | Our own: Pit, Arena, Grand Ring (record) |
| Password format and hint text | Our own (record) |

Not-allowed list for a building agent:
- any real boxer, champion, name or likeness;
- opponent names, looks, taunts and pattern order;
- the hero's name and look, the trainer;
- music, voices, jingles;
- circuit names and ranking text;
- the exact attack patterns as the original sets them.

## 8. Match against what we already have

Base: walking sim for a fixed third-person camera (`cam.offset`), because the block sandbox is first person only and its combat does not fit a fixed boxing view. Neither base has a boxing ring, dodge, block, heart counter, star, knockdown count or round clock, so scores are low. The bout would be a new small game mode on the walking-sim base with `mover.lock` pinning the boxer.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed behind-the-back view | third-person `cam.offset` | 55 | Fixed offset, no follow, no walk |
| M2 Dodge left, right, duck | none (sandbox has jump only) | 5 | New dodge states |
| M3 Block | none | 0 | Guard state |
| M4 Four punches (jab, body, both sides) | melee, one swing kind | 15 | Four attack states |
| M5 Uppercut with a star | none | 0 | Star-gated move |
| M6 Stars from counters | none | 0 | Counter window check |
| M7 Hearts stamina | hunger pips, no stamina | 15 | New counter and rules |
| M8 Opponent health and hit damage | creature health and `damage` | 50 | Per-opponent health data |
| M9 Knockdown and 10-count | KNOCKED OUT screen with countdown | 35 | Ref count and get-up press |
| M10 Three knockdowns TKO, four-loss | none | 0 | Counters per bout |
| M11 Rounds (3) and clock | none | 0 | Round timer |
| M12 Decision by points | none | 0 | Point tally |
| M13 Telegraphed pattern with a window | data attacks with `windup` and size tell | 55 | Fixed sequence data per opponent |
| M14 Circuit ladder and rank | level chain `next` (unused) | 30 | Ladder records |
| M15 Rematch and loss drops | none | 0 | Rank bookkeeping |
| M16 Game over after third loss | none (no game over) | 10 | Loss counter |
| M17 Resume code | CONTINUE entry and `levels.json` | 40 | Short code |
| M18 HUD hearts, stars, clock, points | sandbox HUD bars | 40 | New layout |
| M19 Pause | pause menu | 80 | Works |
| M20 Bout cutscenes and trainer hints | text label only | 20 | Text panels |
| M21 Sounds (bell, hits, crowd) | swing, hit light/heavy, hurt, block, enemy_die | 60 | Bell and crowd missing |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Cave goblin | `goblin` model; hostile AI | 35 | Pattern runner replaces chase AI |
| E2 Pot imp | `imp` | 35 | Same |
| E3 Moss ogre | `orc_brute` | 35 | Same |
| E4 Rust guard | `robot_guard` | 35 | Guard break rule is new |
| E5 Snow ape | `yeti` | 35 | Lunge special |
| E6 Plate ghost | `haunted_armour` | 30 | Reflect-guard rule |
| E7 Slab golem | `stone_golem` | 35 | Feint |
| E8 Goblin, new moves | `goblin` | 30 | Data change plus new pattern |
| E9 Imp, new moves | `imp` | 30 | Same |
| E10 Guard, new moves | `robot_guard` | 30 | Same |
| E11 Bone fencer, cactus bruiser | `skeleton_warrior`, `cactus_creature` | 35 | Dancer and heavy patterns |
| E12 Gargoyle champion | `gargoyle` | 35 | Long pattern |
| E13 The Dream Warden | new model | 15 | Model plus boss pattern |
| E14 Ref, trainer, announcer | `s_worker`, `h_healer` bodies | 30 | Ref count logic is new |
| E15 Player boxer | `h_mascot` | 40 | Boxing clips are new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One ring | fixed level of `items`, boxes and models | 45 | Ring from boxes and `fence_segment` ropes |
| F2 14 bouts in three circuits | level chain `next` | 30 | 15 records chained |
| F3 Crowd backdrop | props only | 25 | Crowd props or flat sprites |
| F4 TV picture fit | 276 x 191 | 90 | Fits |
| F5 Achievements | data lists, new counters in code | 45 | New counters |
| F6 Auto-player | walking-sim bot knows nothing of enemies | 5 | New pattern-reading bot |
| F7 Story and ending | none | 0 | Text cards |
| F8 Saving and rank | `levels.json` only | 25 | Rank code |

Counts: mechanics 21 + AI 15 + features 8 = 44 rows. At 80 or more: 2 of 44 (5%): M19 pause, F4 picture fit.

## 9. To build (everything under 80)

### Code
1. Bout core: fixed ring mode, dodge, duck, block, four punches, uppercut, star gate, hearts, round clock, knockdown count, TKO and decision: lifts M1-M13, M18, E1-E15.
2. Pattern runner: opponent attack lists with tell, hit window and recovery, per-opponent data, returners with new patterns: lifts E1-E12, M13.
3. Ladder, rank, rematch, loss counter, resume code: lifts M14-M17, F2, F8.
4. Boxing bot that reads tells: lifts F6.
5. Achievement counters (stars, knockdowns, hits taken): F5.

### Model / art
- Boxing clips: four punches, uppercut, dodge, duck, block, hurt, fall, rise (none exist).
- The Dream Warden model; trainer and ref poses.
- Ring from boxes, ropes, crowd props.
- Bell and crowd sounds; music.
- picture wanted: a bout frame at 276 x 191 with the boxer's back, an opponent, heart counter, star count and clock.

## 10. Not verified

- Looked up: Wikipedia (two pages: 14 opponents and the 3/4/6/1 split, three circuits, four punches, uppercut and star rules, hearts rules, knockdown, TKO, three get-ups, decision, rank drops, game over, returners, the real person as final boss); a Nintendo-guide site via search summary (heart costs: 3 for a hit, 1 for a block or a blocked punch; points ranking).
- Still from memory: round length and the clock, starting hearts per opponent, health numbers, counter window frames, uppercut damage, decision point totals, per-opponent patterns (all rows E1-E13 behaviour detail), password format, trainer lines, run length, controls, HUD layout, sounds.
- Not read: StrategyWiki, Fandom, GameFAQs (refuse).
- Flag for the owner: the opponent behaviours are fixed patterns from the original; I kept their classes (teacher, guard, lunger, feinter) but not specifics. The final boss is a real person in the 1987 game; he and the title are replaced.
- Scores from WHAT_WE_HAVE only; `mover.lock` and a fixed `cam.offset` are untested per that file.
