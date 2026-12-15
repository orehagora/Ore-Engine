# Breakdown: Ikaruga (2001 arcade; 2003 GameCube/console version, single player and co-op)

Facts looked up on Wikipedia (release, modes, chain, difficulty) and the Shmups Wiki (lives, extends, energy, chain values,
enemy and boss counts, prototype mode, revenge bullets). Our side comes from `library/titles/WHAT_WE_HAVE.md`. Numbers marked
"(memory)" were not confirmed.

## 1. Core idea

A vertically scrolling shooter with exactly two colours. Your ship is black or white and flips with one button. Bullets of
your own colour are absorbed (they charge a gauge); bullets of the other colour kill you in one touch. Your shots do double
damage to enemies of the opposite colour. Kills must be made in runs of three of one colour to build the chain score. Remove
the colour flip with absorb-and-chain and nothing of the game is left: it is a puzzle of reading colours in dense bullet
patterns, fixed stages, five chapters, no power-ups, no bombs.

## 2. Mechanics

**Camera and view**
- **M1 Fixed vertical view (top down)**: the screen scrolls on its own, ship stays inside the screen; about 25 minutes for the five chapters.
- **M2 Stage timeline (enemy waves)**: enemies arrive at set moments of the scroll; the scroll never waits for the player (memory: boss fights stop the scroll).

**Movement**
- **M3 Free 8-way ship movement (flight only)**: one speed, no acceleration worth noting, kept inside the screen; no jump, no dodge button.
- **M4 Tiny hit area (one hit)**: only the ship's core can be hit (size not given by the source); touching an enemy body is also death (memory).

**Combat**
- **M5 Rapid shot (shooting)**: hold the fire button; one shot does 2 HP to a same-colour enemy and 4 HP to an opposite-colour one.
- **M6 Polarity switch (new mechanic)**: one button flips black/white at once; flipping straight after absorbing is dangerous (memory: short lock on the sprite change).
- **M7 Bullet absorb (new mechanic)**: same-colour bullets vanish at your ship and fill the gauge; opposite-colour bullets kill; each absorbed bullet scores 100.
- **M8 Energy gauge (new mechanic)**: 12 blocks; 10 absorbed bullets fill one block.
- **M9 Homing release (new mechanic)**: second button fires up to 12 homing lasers (6 each side), each doing 10 HP to a same-colour enemy; no invulnerability, no screen clear.
- **M10 Laser sitting (new mechanic)**: staying inside a laser beam of your colour scores 100 a frame.
- **M11 Revenge bullets (bullet patterns)**: a dying enemy may throw bullets back at you. Easy: never. Normal: only if it matches the colour of your last hit; count rises with enemy size. Hard: every enemy; opposite-colour kills throw half as many, slower.
- **M12 No power-ups, no bombs**: nothing to pick up; the ship never changes.

**Scoring and lives**
- **M13 Chain (score)**: three same-colour kills in a row start a chain; the bonus doubles each time from 100 up to 25,600 (from the ninth); a wrong colour in the run breaks it; it also resets at each chapter start and on death.
- **M14 Damage score**: 10 points per HP removed from an enemy.
- **M15 Lives and extends**: start with 2 spare lives; first extend at 3,000,000 points, then every 5,000,000; each life left at the end is 500,000.
- **M16 Boss timer (time limit)**: a countdown that usually starts at 100 s; each second left scores 10,000.
- **M17 End-of-chapter rank (level clear)**: C up to S++ from fixed score cut-offs.

**Modes and difficulty**
- **M18 Three difficulties (difficulty)**: Easy, Normal, Hard (change revenge bullets and bullet counts).
- **M19 Prototype mode (ammo)**: no gauge; an ammo stock capped at 999, starting 500/300/100 by difficulty; 3 ammo per absorbed bullet, 2 per shot, 10 per release.
- **M20 Bullet-eater mode (new mechanic)**: you never fire; you progress only by absorbing bullets (memory for how the stage is cleared).
- **M21 Two-player co-op**: two ships on screen, each with its own colour state.
- **M22 Practice and slow practice (level select)**: replay one chapter, optionally at reduced speed.

**Saving and UI**
- **M23 Score and lives HUD**: score, chain count, gauge, rank screen, boss timer; high-score table (arcade).

## 3. Themes and features

- Tone: cool, abstract, grave; machine airships against a lone ship; black and white fleets.
- Plain colour graphics: only two bullet colours matter, so the picture must make the colour readable first.
- Short story told in a few screens between chapters (a rebel pilot, a ruling empire); we write our own.
- Skill-learning loop: the same chapter again and again for a better chain and rank; no unlocks to gain.
- Bosses that are mostly a set of moving parts with weak points, each phase a bullet "puzzle".

## 4. Level layout and count

- **F1 Chapters**: 5, played in a fixed order, no hub, no branches; about 25 min total (about 5 min each).
- **F2 Chapter shape**: a long run of wave formations, one or two mid-bosses in some chapters (3 mid-bosses in the game), then one boss.
- **F3 Final chapter**: runs a boss rush (the earlier bosses again, memory: shortened) before the final boss.
- **F4 Colour sections**: stretches where all enemies are one colour, others split in two colour rows so the player must flip in time.
- **F5 Gates between waves**: lanes of fixed turrets and walls along the scroll that set the lane the player must use.
- **F6 Difficulty tiers**: same chapters at three bullet densities.
- **F7 Ending**: the last boss, a short ending, then the score table.

**Units in play order** (the original's own units; sources in section 10). Settings from the Shmups Wiki; the scenery inside each is memory:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Chapter 1: the open sky after a launch from a military carrier base, flown over the land below (memory for the scenery) | five parts, the last a timed boss (search summary of a guide); no mid-boss | about 4-5 minutes (25 minutes for all five, Shmups Wiki) | Polarity switch, absorb, gauge, homing release, the chain of three, fodder formations, one boss with a 100 s timer |
| 2 | Chapter 2: an occupied country with a military facility built underground | waves and one boss, no mid-boss (Shmups Wiki) | about 5 minutes (memory) | Mixed-colour rows that force flips, a hard symmetrical bullet section (search summary), lane gates |
| 3 | Chapter 3: a fortified ravine with hazards on a border | wall cannons, a mid-boss, a bonus-enemy run and a boss (Shmups Wiki) | about 5 minutes (memory) | Moving walls and fast obstacle stretches, the first mid-boss |
| 4 | Chapter 4: a giant orbiting space station | three or more parts, two mid-boss stages of one boss and its core (Shmups Wiki) | about 5-6 minutes (memory) | Rail turrets, a boss fought in stages through the station |
| 5 | Chapter 5: the enemy's headquarters | a first section, a boss rush, a three-form boss, the final boss (Shmups Wiki) | about 5-6 minutes (memory) | The rush of earlier bosses and the last boss |

**Unit 1 for our build**: chapter 1 as one vertical scroll through the open sky after a launch from a military carrier base (kind of place: a military base at the start, then sky over land), five parts and a timed boss, about 4-5 minutes.

## 5. Everything with AI

Enemy health: fodder 1-5 HP, mid 20-200 HP, boss 500-2000+ HP (memory, not confirmed). 15 named enemy types and 5 bosses +
3 mid-bosses exist (Shmups Wiki). Rather than copy each, they are grouped by the pattern they follow. Bullets themselves are
AI things: every bullet has a colour and either flies straight or homes.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small fodder ships that fly in a line or arc | Enter from an edge in a formation of 3-8, colour fixed per ship, fire one aimed or straight bullet, leave off the opposite edge; die in 1-2 shots. | **Dartfly** [`wasp_swarm` set apart as one wasp each]: small amber flying insects with fast zig-zag; formations of 3-8 |
| E2 | Same fodder in colour pairs | Two colours alternate down a formation so the player must flip between kills to hold the chain. | **Dartfly pair**: same model, recoloured light/dark, alternating |
| E3 | Ships that sweep and fire spreads | Cross the screen sideways while firing a fan of 3-5 bullets; medium health. | **Gliderfin** [`jellyfish`]: drifting bell that fires a fan of spores |
| E4 | Ships that dive at the player | Rush straight down at your ship's column, then leave; touching them is lethal. | **Plunge fish** [`fish`]: deep-bodied flying fish that stoops on your column |
| E5 | Fixed turrets on the ground or walls | Do not move; scroll with the stage; fire aimed bullets in short bursts; some are one colour, some change colour. | **Pillar gun** [`turret`] |
| E6 | Rail-mounted and wall cannons | Slide along a fixed rail or wall edge, firing aimed lines of bullets as they pass; indestructible or high health. | **Rail snail** [`crab`]: flat crab on a track rail, claw-gun |
| E7 | Generators and boxes | Immobile, absorb many hits, score or stop lanes; some release bullets when destroyed. | **Husk pod** [`spore_puff`]: round warty pod that sheds spores when popped |
| E8 | Barricades and wall pieces | Block a lane until shot, high health, colour fixed; other colour shots do double. | **Rubble plug** [`rock_large`] as a floating block |
| E9 | Homing-shot enemies | Fire slow homing bullets worth 500-1000 when absorbed; bullets turn toward you for 1-2 s then fly straight (memory). | **Seeker hover** [`hover_mine`] |
| E10 | Heavy gunships | Large body, 100+ HP, thick bullet curtains (rings of 12-24 bullets), revenge bullets when killed; slow. | **Plate walker** [`mech_walker`] |
| E11 | Mid-boss | Own phase pattern, a few seconds of a bullet curtain, one weak point, 20-60 s fight. | **Hollow idol** [`stone_golem`] with a glowing core |
| E12 | Boss, chapters 1-4 | Multi-part body, 3-4 phases, each phase a distinct bullet pattern (aimed fans, rotating spirals, lane sweeps, homing), 100 s timer. | New boss set, one per chapter (see below) |
| E13 | Final boss | Longer, four or more phases; ends the game. | **The Stone Head** [`idol_head`, huge] |
| E14 | Boss rush | Re-plays earlier boss patterns in short slots. | Reuse E12 bosses with half health |
| E15 | Other player in co-op | Not needed; the second ship is AI: stays 3-5 m from the leader, flips colour to match nearest threat, fires continuously, absorbs bullets near it, releases lasers when gauge is full. | **Wingmate bot** (an own ship model, new) |

Boss replacements (E12), each keeping the pattern class and phase count of the original, with a different look:
**Ch1** a winged-seed machine (spread and aimed fans), **Ch2** a ring-shaped plant rig (rotating spirals), **Ch3** a
coiled serpent made of barges (lane sweeps), **Ch4** a split ship that opens into two halves (crossfire). Names are our own
(`Seedwing`, `Ringbloom`, `Coilbarge`, `Splitkeel`); modelling brief: "new model, mostly rigid hull parts with a visible core".

## 6. Goals and achievements

- **Goal**: clear five chapters with the highest score.
- **Win**: clear five chapters.
- **Lose**: out of lives (game over; continue costs the score).

**Unit 1 must-complete** (each one a check can tell is done):
- Reach the end of chapter 1's five parts.
- Beat chapter 1's boss before its 100 s timer runs out.
- Absorb 10 bullets to fill one gauge block.
- Make one chain of three same-colour kills.
- Fire one homing release.
- Real aim: a high score through long chains and boss time bonuses.
- Achievement kinds (our words): finish a chapter; finish with no death; finish with lives left; first chain of 3; a chain
  of 9; a chain at maximum value; absorb 100 bullets in one chapter; fire a full 12-laser release; boss killed under 60 s;
  boss killed with the timer above 80 s; finish a chapter at rank S; finish all chapters on Normal; on Hard; one-colour
  clear of a chapter (never flip); finish without a release; earn a life by score; finish in prototype mode; clear bullet-eater
  mode; co-op clear; reach the high-score table.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the ship name, "Ikaruga" | Our title and ship name, set in the record |
| Pilots, the empire and its leader, all story text | New story: own names and lines; none copied |
| The five boss designs and the final boss | Boss set in E12/E13; own shapes and patterns |
| The named enemy types (15) and their silhouettes | Replacements in section 5 |
| Each chapter's exact enemy wave order | Never copied; wave tables are written new (counts and classes only) |
| The music and sound effects | Ours: `music_walk`-style loops, new composed loops; no copied tune |
| Black-and-white colour theme art, logo, UI frames | Own palette (two clear colours) and own HUD art |
| Chapter and boss names | Own names |

Not-allowed list for a building agent: no original chapter layouts, wave timings or boss patterns copied move for move;
no original music; no ship or boss silhouettes; no original names or story. Generic rules (two colours, absorb, chain of
three, lives, rank) may stay.

## 8. Match against what we already have

Base (corrected 30 Nov 2026): the **walking sim with combat** on the **forced-scroll stage** in "window" mode with the **top-down** camera (the shmup case: the camera rides the stage point, the body moves inside a window; untested), its **bullet patterns** (aimed, fan, ring, spiral per creature kind) and waves held by distance, plus **guns**, **boss phases** and **HUD widgets**. Missing: the two-colour rule (switch, absorb, colour damage), a tiny hit point (bolts keep a 0.4 m box), homing lasers, and the flying ship (window stages stand on the ground; a flying body is the flight base's join).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed vertical view | forced-scroll window mode with the top-down camera | 70 | Vertical `dir`, bounds |
| M2 Stage timeline | waves held by the stage's distance | 70 | Wave tables as data |
| M3 Free 8-way movement | body moves freely inside the window (on the ground) | 50 | A flying body: the flight join |
| M4 Tiny hit area | bolts' 0.4 m box; one-hit death | 50 | Tiny core point new |
| M5 Rapid shot | guns base (repeater auto fire) | 70 | HP by colour new |
| M6 Polarity switch | none | 0 | Global flag + recolour ship/bullets |
| M7 Bullet absorb | none (bolts hurt the player only) | 5 | Same-colour bolt removed and counted |
| M8 Energy gauge | HUD bar widget | 40 | Gauge blocks from absorbs new |
| M9 Homing release | none | 0 | Homing projectiles; none exist |
| M10 Laser sitting | none | 0 | New beam hazard, score per frame |
| M11 Revenge bullets | bullet patterns per kind | 40 | Bullets on death by rule new |
| M12 No power-ups | genre rule | 80 | Nothing to build |
| M13 Chain | score counter (needs combat) | 40 | Chain rule new |
| M14 Damage score | score counter raised by kills | 50 | Points per HP new |
| M15 Lives and extends | HUD `icons` lives row | 50 | Lives and extends rule new |
| M16 Boss timer | HUD `timer` counting down then an action | 60 | Time bonus new |
| M17 Chapter rank | results panel with end values | 50 | Rank cut-offs new |
| M18 Three difficulties | `difficulty` levels (needs combat) | 75 | Bullet density per level as data |
| M19 Prototype mode | none | 0 | Optional ammo mode; low priority |
| M20 Bullet-eater mode | none | 0 | Skip or last |
| M21 Two-player co-op | seats (extra seats do not fight) | 10 | Replaced by the AI wingmate (E15) |
| M22 Practice | level select (a hop on one map) | 40 | Chapter select and slow speed |
| M23 Score HUD | HUD widgets: label, counter, bar, timer | 75 | Score, chain, gauge |
### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Fodder formations | waves sent from ahead of the stage; `wasp_swarm` | 50 | Formation paths new |
| E2 Colour pairs | recolour (model tint) | 25 | Tint data; alternation is new |
| E3 Sweepers | bullet patterns: fan; `jellyfish` | 55 | Sideways sweep path new |
| E4 Divers | `fish` model | 15 | Model; dive-on-column AI is new |
| E5 Turrets | `turret` ranged kind with an aimed pattern | 70 | Scrolls with the stage |
| E6 Rail cannons | `crab` model | 15 | Rail movement is new |
| E7 Generators | `spore_puff` model | 20 | Health sponge; new |
| E8 Barricades | `rock_large` model | 15 | Destructible blocker; new |
| E9 Homing shooters | bolts fly straight | 20 | Homing bolt new |
| E10 Gunships | bullet patterns: ring (12 round); `mech_walker` | 55 | Curtain density as data |
| E11 Mid-boss | boss phases base | 55 | Patterns per phase new |
| E12 Chapter bosses | boss phases base | 50 | Four new boss models |
| E13 Final boss | `idol_head` prop model | 15 | Needs animated parts |
| E14 Boss rush | boss phases and the chain | 40 | Rush with half health |
| E15 Wingmate bot | combat bot brain (untested); seats that do not fight | 30 | Wingmate shooter bot new |
### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Five chapters | `next` chain and level select | 60 | Five chapter records |
| F2 Wave runs and mid-boss | waves held by distance | 60 | Mid-boss as a wave |
| F3 Boss rush | none | 5 | Reuse |
| F4 Colour sections | none | 5 | Data on wave records |
| F5 Lane gates | segment boxes on the scroll | 40 | Scrolling wall lanes |
| F6 Difficulty tiers | `difficulty` levels | 75 | Data |
| F7 Ending and score table | results panel; high-score table | 55 | Score table screen |
| F8 Unit 1: chapter 1, five parts and a timed boss | forced-scroll window stage, waves, boss phases, timer widget | 45 | Polarity rule (M6-M8) missing |

Counts: mechanics 23, AI 15, features 8 = 46 rows. At 80 or more: 1 of 46 (2%). After the 30 Nov 2026 rescore the scroll, waves, patterns and HUD sit at 50-75; the colour core still does not exist.

## 9. To build (everything under 80)

**Code**
1. A flying ship on the forced-scroll window stage (the scroll, top-down camera and waves by distance exist): no gravity, screen bounds, a tiny hit point: lifts M1-M4, F2, F5.
2. Polarity system: ship colour, bullet colour, absorb, gauge, kill rule: lifts M6-M8, M11, M13, E1-E2.
3. Homing bullets, revenge bullets on death and patterns per boss phase (aimed, fan, ring and spiral exist): lifts E9-E14, M11.
4. Scoring: score, chain, boss timer, lives and extends, rank screen: lifts M13-M17, F7.
5. Homing laser release and laser-beam sit: M9, M10.
6. Wingmate bot, plus the auto-player for the new base: E15 (the project rule: not done until the bot can play it).
7. Optional: prototype and bullet-eater modes: M19, M20.

**Model / art**
- Boss set of four, plus final: picture wanted: four chapter bosses, each a multi-part rigid hull with a visible core.
- Ship (player and wingmate), two clear colour states: picture wanted: a small fighter in dark and light variants.
- Bullet sprites in two colours readable at 276 x 191: picture wanted: dark and light bullet shapes on the TV size.

## 10. Not verified

- Looked up: Wikipedia (release, five chapters, three difficulties, chain concept, modes); Shmups Wiki (lives, extends,
  gauge and laser numbers, chain doubling to 25,600, boss and mid-boss counts, prototype ammo, revenge-bullet rules, rank range).
- Still from memory: the "tiny hit area" detail, the boss-rush shortening, the bullet-eater clear rule, the homing bullet
  turn time, fodder and boss health ranges, the exact boss pattern classes; wave details are not recorded on purpose.
- Read in our project: only WHAT_WE_HAVE; no code opened.
- Owner decision: the colour-absorb mechanic is the trademark of the game; we keep it exactly (rules cannot be copied) but a
  different look and name. Flagged for the owner.
- Deepen pass (30 Nov 2026): looked up the Shmups Wiki game page (chapter settings: a launch carrier, an occupied country with an underground facility, a fortified ravine, an orbiting station, the headquarters; bosses and mid-bosses per chapter; about 25 minutes in all) and a web-search summary of a guide (chapter 1 has five parts, the last a timed boss). From memory: the scenery inside each chapter (what lies under the chapter 1 sky), per-chapter minutes. Added the unit table (5 chapters), the unit 1 line (a military carrier base at the start, then open sky), bold Goal/Win/Lose, unit 1 must-complete, row F8; tagged 18 section 2 names (12 mapped, 6 new mechanic). Rescored 30 stale rows against WHAT_WE_HAVE (forced-scroll window stage, top-down mode, bullet patterns, waves by distance, guns, boss phases, HUD widgets and timer, score counter, results panel, difficulty, level select, seats, combat bot brain): share at 80+ stays 2%; corrected the section 8 base line and section 9 items 1 and 3.
