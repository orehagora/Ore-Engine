# Breakdown: Cut the Rope (2010, single player, the first game only)

Facts from: Wikipedia (Cut the Rope pages), our own `library/titles/WHAT_WE_HAVE.md`. Several numbers could not be confirmed and are marked "(memory)". Later games and spin-offs (new boxes, Magic, Time Travel, new characters, rope-pull and other tools) are NOT in this edition.

## 1. Core idea
A sweet hangs from one or more ropes. You swipe across a rope to cut it, so the sweet swings or falls, and you steer it into a hungry creature's mouth. Each stage has 3 stars to touch on the way. Cannot be removed: rope physics with a swinging weight, cutting by a swipe, the mouth as the goal, three stars per stage.
It needs real physics (swing, fall, bounce, float, flip gravity). We have none today.

## 2. Mechanics
**Camera and view**
- **Fixed side view (single screen)**: one screen per stage; 2D scene seen straight on.

**Input**
- **Swipe cut (new mechanic)**: drag a line across a rope; any rope the line crosses is cut. Ours: mouse or keys, a cursor line.
- **Tap tools (cursor picking)**: tap to pop a bubble; tap a button to use it.

**Physics and tools (first-box set)**
- **Rope (swinging)**: a chain of segments holding the sweet; swings like a pendulum; a rope can hold the sweet at a fixed length.
- **Candy fall (physics objects)**: gravity pulls it down once free.
- **Stars (3 per stage) (collect stars)**: touched by the sweet in flight; each star collected counts.
- **Bubble (new mechanic)**: lifts the sweet up when it enters; pops by touch; then the sweet falls again.
- **Blue air cushion (new mechanic)**: pushes things to the right (a bubble too); fixed spots.
- **Gravity button (red) (gravity flip)**: flips gravity when pressed.
- **Spider (enemy ai)**: climbs along a rope toward the sweet and steals it, making the stage fail.
- **Spikes (hazards)**: destroy the sweet on touch (counts: memory).
- **Auto-hook (new mechanic)**: a ringed pin that ties a new rope to the sweet when the sweet passes inside its circle (memory for which set first has it).
- **Movable hook (new mechanic)**: a rope pin you drag along a fixed track to change the swing (fan-wiki summary: third set).
- **Electric sparks (hazards)**: pairs of contacts that zap the sweet on touch, some switching on and off (fan-wiki summary: third set; timing (memory)).
- **Fail (instant retry)**: the sweet leaves the screen without reaching the mouth.

**Saving and progression**
- **Stages (level select)**: 25 stages per set of levels; stars gate later sets: some stages can be finished with less than 3 stars, but the next set needs enough stars.
- **Scoring (score)**: a 3-star count per stage; no money, no timer (memory).
- **Free version (new mechanic)**: a smaller release with fewer stages.

## 3. Themes and features
- Cute and cartoon: a hungry creature with a big mouth, simple coloured flat backgrounds.
- Short sessions: a stage is under a minute (memory).
- Casual, no enemies besides spiders; no story beyond a hungry creature (a story we must not copy).
- Touch device play (phone, tablet).

## 4. Level layout and count
- One screen per stage; ropes pinned to anchor points; creature fixed on the screen.
- Stages in sets of 25; at launch 4 sets, 100 stages (a fan-wiki summary says the third set came with the game and the fourth was then the last; not confirmed elsewhere); free updates added more sets of 25 later, and set order differs between phone systems.
- Introductions: one new tool is taught in a safe first stage, then mixed into later ones.
- Progression gate: collect enough stars to open the next set.
- Run length: each stage under a minute; the first release took a few hours to clear (memory).

**Units in play order** (the original's own units; sources in section 10). A screen game: each unit is a group of one-screen stages with a plain flat backdrop (no kind of place):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Set 1, stages 1-5: plain backdrop, abstract | 5 one-screen stages, 1-3 ropes each (memory) | about 5 minutes (memory) | swipe cut, swing, fall, the 3 stars, the mouth as goal |
| 2 | Set 1, stages 6-25 | 20 stages | 20-30 minutes (memory) | bubbles, spikes, auto-hooks, spiders (memory for the order) |
| 3 | Set 2 | 25 stages | 30-45 minutes (memory) | air cushions; more ropes per stage (memory) |
| 4 | Set 3 | 25 stages | 30-45 minutes (memory) | movable hooks and electric sparks |
| 5 | Set 4 | 25 stages | 30-45 minutes (memory) | gravity buttons and mixes of all tools (memory) |
| 6 | Later update sets | 25 stages each | 30-60 minutes each (memory) | one or two new tools per set |

Gate: each set needs a set number of stars from the earlier ones (counts (memory)).

**Unit 1 for our build**: set 1, stages 1-5: five one-screen stages on a flat backdrop (no kind of place), about 5 minutes.

## 5. Everything with AI
| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The hungry creature (goal) | Sits at a fixed place; opens mouth when the sweet is near (about 1 sweet-width, memory); chews and cheers on a catch; sulks on a fail | **Gulper** [`snow_slider`, retinted to tan]: round flightless bird that gulps a fruit; fixed on a ledge. |
| E2 | Spider thief | Hangs from a rope or ceiling; once the stage starts it walks along the rope towards the sweet at a steady speed (memory); steals it on contact so the stage fails; popped or cut off by dropping the rope it stands on | **Thread crab** [`crab`, scaled down]: a small crab that walks along a line toward the fruit; same steal rule. |
| E3 | The sweet | Passive thing with weight; carried by ropes | **Fruit** [`fruit_apple`] as our sweet. |

## 6. Goals and achievements
- **Goal**: all 3 stars on every stage.
- **Win**: a stage is won when the sweet reaches the mouth.
- **Lose**: the sweet falls off the screen, hits spikes or sparks, or is stolen; the stage restarts.

**Unit 1 must-complete** (each one a check can tell is done):
- clear stages 1 to 5 (the sweet reaches the mouth on each);
- collect at least 10 stars across those five stages;
- 3 stars on stage 1;
- cut two ropes in one stage.
- Achievement kinds (our own): clear a first stage; clear 10 / 25 / all; all 3 stars on a stage; on a set; on every stage; clear without cutting more than a given number of ropes; use a bubble; flip gravity; pop 10 bubbles; beat a spider; clear in one cut; finish a set with a perfect star score; lose 10 times and keep going; cut two ropes with one swipe; catch a fruit in mid-air; clear the free tutorial; try every tool.

## 7. What must be renamed or redesigned
| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Cut the Rope", the green creature, its name and look | Our own title; the Gulper (see section 5) |
| Specific stage layouts and set themes | Our own stages: generated from rules (anchors, ropes, stars, goal) |
| Candy look, rope and art | Our fruit and rope drawn plain |
| Music and sound | Our sounds |
| Set names (cardboard box, fabric box...) | Own set names |

Not-allowed list: no original creature, no copy of a stage layout, no art, no sound, no real stage names; generic words (rope, spike, bubble, star) may stay.

## 8. Match against what we already have
Base: walking sim (fixed levels, text label) at best. We have NO physics at all: no rigid bodies, no rolling, no swinging, no throwing. Every part of this game scores low. HUD only text. Input is keyboard and mouse look; no cursor drag play except sandbox screens.

### Mechanics
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed side camera | `cam.offset` plus `mover.lock` | 55 | Data record |
| M2 Swipe cut across a rope | sandbox screens use a cursor | 10 | Cursor line and segment crossing test |
| M3 Rope as a chain of segments | none | 0 | Verlet rope sim |
| M4 Pendulum swing of the sweet | none | 0 | Same sim |
| M5 Gravity fall of the sweet | sandbox bolts fall, arrows too (gravity 12) | 20 | A body with gravity and ground contact |
| M6 Stars touched in flight | pickups: coin, gem, star models; pickup code | 55 | Pickup test against a flying body |
| M7 Bubble lift | none | 5 | Upward force while inside a volume |
| M8 Air cushion push | none | 5 | A force zone |
| M9 Gravity button | none | 5 | Flip a gravity sign |
| M10 Spikes destroy the sweet | lava `harms` (damage zone) | 25 | A kill zone for the sweet |
| M11 Win/fail test (mouth / off-screen) | goal reach = LEVEL CLEAR | 55 | Goal volume test; off-screen check |
| M12 3-star scoring and gating | `next` chain; achievements counters | 35 | Per-stage stars and a star gate |
| M13 25 stages per set | `next` chain, no level select | 30 | Records; select screen |
| M14 Free tutorial introduction of tools | none | 10 | Stage order data |
| M15 Auto-hook (rope ties on in a circle) | none | 0 | Same rope sim, attach test |
| M16 Movable hook on a track | none | 5 | Cursor drag along a line |
| M17 Electric sparks | lava `harms` (damage zone) | 25 | Kill zone with an on/off timer |

### AI things
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Gulper (goal creature) | creature models; no goal animation | 35 | Static creature and open/chew clips |
| E2 Thread crab (thief) | creature walker; no walking on ropes | 10 | Move along rope points |
| E3 Fruit | `fruit_apple` pickup | 60 | Prop already built |

### Features and layout
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Flat cartoon look | PS1 renderer | 50 | Plain tinted backdrop |
| F2 Short-stage run | LEVEL CLEAR and 3 s next | 60 | Pacing data |
| F3 Rope anchors/pins | level items | 40 | New piece |
| F4 Touch/cursor play | cursor only in sandbox screens | 15 | New input path |
| F5 Auto-player | bot knows nothing of puzzles | 0 | Needs a solver or scripted cuts |
| F6 Achievements | `achievements.cpp` | 55 | List plus counters |
| F7 Units in play order (sets of 25, star gates) | `next` chain | 30 | Set records with a star count gate |

Counts: 17 + 3 + 7 = 27 rows. At 80 or more: 0 of 27 (0%).

## 9. To build (everything under 80)
**Code**
1. Rope and swing physics with gravity, cut by a swipe (lifts M2, M3, M4, M5, M7, M8, M9, M10, M15, M16, M17, E2).
2. A cursor-line input and a fixed-camera physics stage mode (M1, M2, F4).
3. Goal, stars and gating with a stage select (M6, M11, M12, M13, F6, F7).
4. A puzzle bot (F5).

**Model / art**
1. Gulper open, chew, sulk clips (E1).
2. Rope, hook, bubble, button, cushion, spike props (M3, M7, M8, M9, M10).
picture wanted: a one-screen stage with the rope, fruit, star dots and the Gulper, for layout.

## 10. Not verified
- Looked up: Wikipedia (goal, 3 stars, 25 stages per set, bubbles, air cushion, gravity button, spiders, star gate, free version).
- From memory: set count and total stage count, spike counts, whether a score or timer exists, stage length, mouth-open distance, spider speed.
- Deepen pass 30 Nov 2026: one web search (Wikipedia, fan-wiki and news summaries) for the set list: 25 stages a set, third set at launch with movable hooks and sparks, fourth set once the last, set order differs by platform. New (memory): the stage-to-tool order inside set 1, tools of sets 2 and 4, minutes per set, star gate counts, auto-hook's first set, spark timing.
- Project: only WHAT_WE_HAVE.
