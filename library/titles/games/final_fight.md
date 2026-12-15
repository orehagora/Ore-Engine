# Breakdown: Final Fight (1989 arcade, one or two players; a second player would be AI)

Facts came from Wikipedia (the Final Fight game page and the series page) and web-search summaries of Giant Bomb, a Capcom fan wiki and a few retro-site pages (those sites mostly refuse automated reads; Hardcore Gaming 101 was down). Our side comes from `library/titles/WHAT_WE_HAVE.md` only.
Numbers marked "(memory)" could not be found. TCRF was not read. No page text addressed me.

## 1. Core idea

A side-scrolling street brawl in the same family as other city beat-em-ups. One or two fighters walk right through six rounds on a shallow strip. Waves of thugs enter from the edges and surround you; you punch combos, jump-kick, grab and throw, and spend health on a spinning move when surrounded. Barrels, bins and drums hold weapons, food and points. Each round ends with a boss; the clock and lives limit you. Cannot be removed: shallow-strip side view, enemies crowding from both edges, a health bar that is also your panic-move cost, breakables with pick-ups, weapons that wear off, a boss at each round end, a partner at your side, a round timer, and the continue countdown.

## 2. Mechanics

### View and movement
- **Side view, shallow strip**: eight-way joystick and two buttons, attack and jump (Wikipedia). Walk on the strip in four directions plus the diagonals.
- **Scrolling and locks**: the screen scrolls right in blocks; the screen holds until its enemies are beaten, then a "go" arrow shows (memory).
- **Jump**: forward and straight up; no double jump (memory).
- **Facing**: left or right only.

### Combat
- **Standing combo**: a short chain of punches ending in a knockdown hit (Wikipedia names a standing combo; chain length is memory, three to four hits).
- **Forward jump kick**: a jump with a forward kick (Wikipedia).
- **Downward jump attack**: a drop-in strike that can stun (Wikipedia).
- **Grab and throw**: walk into an enemy to grab; hits on a held enemy, then a throw (Wikipedia names grab; details are memory).
- **Spinning attack**: hits everything around you, costs a bit of health (Wikipedia); the exact cost is memory. Haggar's version is a spinning piledriver and is his strongest move without a weapon (search summary).
- **Hero differences**: three fighters: a strong slow mayor, a balanced martial artist, a fast ninja (search summary: Haggar strongest, Cody balanced, Guy fast). Move sets differ in range and speed (memory).
- **Hurt and knockdown**: a hit knocks back or down; you rise with a short guard time (memory).
- **Friendly fire**: in co-op, a player can hit the partner (memory).

### Weapons and pick-ups
- **Held weapons**: pipe, sword, knife (Wikipedia), each found by breaking barrels, bins or drums. The knife suits Cody, the sword Guy, the pipe Haggar (search summary, as a tip not a rule).
- **Weapon limits**: a weapon is lost when you are disarmed too often or when you move to a new area (Wikipedia). The exact use count is memory.
- **Health food and bonus items**: from the same breakables (Wikipedia). A roast chicken restores a large part of the bar (search summary). Other amounts and scores are memory.
- **Extra lives**: at score thresholds (memory).

### Flow and score
- **Rounds**: 6 rounds plus 2 bonus rounds (Wikipedia). A boss at the end of each round (Wikipedia).
- **Round timer**: each round has a time limit (Wikipedia); length (memory, about 99 seconds a stretch).
- **Lives**: you lose a life when health or time runs out (Wikipedia). Starting lives and health bar size are memory.
- **Continue**: a 10-second countdown to add a credit; continuing lets you pick a different fighter (Wikipedia). One source says the heroes struggle against bonds in a bomb story setup during the countdown.
- **Bonus rounds**: two, each with a time limit; one smashes a thug's car at a gas stop between rounds two and three, the other smashes glass panes in a factory (search summaries; the car one appeared in early Street Fighter II builds, Wikipedia).
- **Score and HUD**: score, lives, health bar, the enemy name and bar and the timer along the top (memory).
- **Enemy density**: the arcade game puts up to 9 or 10 enemies on screen; the SNES port only 2 or 3 (Wikipedia).
- **Version differences**: the SNES port drops the second player, drops Guy, and drops one stage (the industrial one); a later Japanese SNES edition swaps Cody for Guy and adds four difficulty levels and two power-ups (Wikipedia). This breakdown covers the arcade original.
- **Saving and UI**: none; arcade credits.

## 3. Themes and features

- A crime-ridden city, a mayor, a kidnapped daughter, a street gang takeover; the story is a rescue (Wikipedia names the mayor and the kidnapping setting).
- Round settings from a first-three list: a slum, a subway, a west side; the rest follow a bar, a park-like area, an industrial plant and a mansion-top finish (memory).
- Tone: loud, gritty, comic; breakable scenery and a final castle-like confrontation (memory).
- Modes: story for 1 or 2 players at once (Wikipedia: up to 2 simultaneous players).

## 4. Level layout and count

- 6 rounds and 2 bonus rounds (Wikipedia). Each round is a left-to-right corridor about one screen tall, scrolling in screen-sized blocks, with 3 to 5 stops each (memory) and a boss at the end.
- Hazards and set pieces as building blocks: breakable crates, drums and bins; lifts or conveyors (memory); a caged room; a moving train or subway car (memory); a boss arena. One round is a hand-made maze-like industrial area (memory).
- Pacing: the first round is easy; length per round is 3 to 5 minutes (memory); the last round is a climb to a final boss.
- Progression: rounds one after another, no round choice; each ends with a boss; bonus rounds slot between rounds (two and three, and a later one) (memory).
- Run length: about 25 minutes (memory).
- Gate: lives and continues; the boss at each round end.
- Never copied: the specific stage maps, their set pieces and order. Record only the style above.

## 5. Everything with AI

Every enemy shares one rule: walks to the hero's strip row, stops at close range, attacks on a cooldown, some wait offscreen, some come from above, several carry weapons or throw things. Per-enemy health: classes only (memory). Names of every enemy and boss go on the redesign list.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Basic street punks (several palettes, many names) | Walk in from either edge; light punches; low health; hit and retreat; groups of 2-4 (memory) | **Alley goblins** [`goblin`, three tints] |
| E2 | Knife-wielding thugs | Run across the strip at a line, slash, back off; drop the knife when killed (memory) | **Skitter rats** [`rat`] |
| E3 | Bottle or fire-bottle throwers | Stand at range and throw, move away when you close in (memory) | **Spore lobbers** [`spore_puff`] |
| E4 | Women thugs with a whip or kicks | Quick, evasive; medium health; long reach lash or fast kicks (memory) | **Whip-tail imps** [`imp`] |
| E5 | Wrestler-type bruisers (a family of them) | High health; slow; grab and slam, big knockback; ignore light hits (memory) | **Ogre brutes** [`armoured_ogre`, `orc_brute`] |
| E6 | Fast knife dancer with spin slashes (named in the search summaries) | Fast, leaps, shows a pattern of slashes; medium-high health (memory) | **Shadow hounds** [`shadow_hound`] |
| E7 | Gunmen or grenade soldiers on ledges (later rounds) | Fire or throw from range; stay out of reach (memory) | **Spike turrets** [`turret`] |
| E8 | Big thrown-weapon boss with a chain (an early round boss) | Large health; a charge and a big swing; calls minions (memory) | **Mech walker** [`mech_walker`] |
| E9 | Sword boss (a ninja or samurai) | Fast dashes and leaps; high health; dodges your grabs (memory) | **Bone fencer** [`skeleton_warrior`, large] |
| E10 | Corrupt official with a pistol (a mid-game boss) | Shoots a few shots, then fights up close; medium-high health (memory) | **Knight sentinel** [`robot_guard`] |
| E11 | Grenade-throwing mobster with explosive bursts (a boss) | Throws timed bombs; retreats; large health bar (memory) | **Bomb gargoyle** [`gargoyle`] |
| E12 | Huge mutant brute (a boss) | Very high health; slow; ground slam; fills a room (memory) | **Armoured colossus** [`stone_golem`, large] |
| E13 | Final boss (a wheelchair-bound crime lord with a gun and a body-built form) | Two bars: a ranged attack then a close brawl; high health (memory) | **The Lamp Warden** [`lamplight`, new horns and cloak] |
| E14 | Second player partner (co-op) | Needs an AI hero: stays within one screen of you, targets the nearest enemy, uses combos, jump kick and spin when three or more are around and health is above half, grabs weapons it passes, never hits you | **Partner bot** (new code), model [`h_fighter`] |
| E15 | Hero fighters (three, named) | Strong slow / balanced / fast | Three new fighters [`h_fighter`, `h_swordsman`, `h_hunter`], new names |
| E16 | Wave spawner | Enemies enter from the screen edges when a block locks; counts per block 4 to 10 (memory); some drop in from above (memory) | **Wave script** (new code, per-block table) |
| E17 | Barrels, bins, drums and crates | Break in 1-3 hits; hold weapons, food or points | **Barrels** [`barrel`], **crates** [`crate`], **bins** [`trash_bin`], **drums** [`oil_drum`] |
| E18 | Bonus-round car and glass panes | Hit points as a timed target | **Delivery van** [`van_delivery`], **window frames** [`window_frame`] |

Count: 18 rows. Behaviour-pattern groups: brawler (E1), charger (E2), thrower (E3, E11), reach (E4), slow heavy (E5, E12), dasher (E6, E9), ranged (E7, E10), boss with minions (E8), two-bar final boss (E13), partner (E14), spawner (E16).

## 6. Goals and achievements

Goal: beat all 6 rounds, rescue the kidnapped person, finish with the best score. Lose: all lives and continues used up.

Achievement kinds (our words):
1. Break your first barrel.
2. Win the first round.
3. Win a round without being hit.
4. Pick up a sword.
5. Beat five enemies with one weapon.
6. Use the spin only when surrounded and win the fight.
7. Throw an enemy into another.
8. Eat a roast.
9. Earn an extra life.
10. Beat a boss without losing health.
11. Finish the car bonus round in time.
12. Finish the glass bonus round in time.
13. Beat a round without a weapon.
14. Reach a score target.
15. Beat the game on one credit.
16. Beat the game with each fighter.
17. Win with a partner at your side throughout.
18. Defeat a wave of eight without a hit.
19. Beat the final boss.
20. Beat the game on the highest difficulty.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and logo | New name such as "Cinder Lane Rescue" (record) |
| The three heroes, names, looks, the mayor and the kidnapped daughter | Three new fighters [`h_fighter`, `h_swordsman`, `h_hunter`] and our own story (record) |
| Every enemy and boss name and look, palette variants and their jokes | Section 5 names and models |
| The city name and the gang's name and leader | Our own city and gang (record) |
| The 6 rounds, their order, maps and set pieces; the two bonus rounds | Six new rounds in the same style; new bonus rounds (a van, glass panes) with own layouts |
| Story, ending and cut scenes, the bomb on a continue screen | New short story |
| Music, sounds, voices | New music; our sound ids |
| Special move names (the piledriver) | Our own names; keep mechanics |
| Weapon and food item lists | Generic: pipe, blade, club; roast |

Not-allowed list for a building agent:
- hero, enemy, boss and city names, designs, palette swaps;
- round layouts, set pieces and order, bonus rounds as the original has them;
- music, voices, jingles;
- story, ending, the kidnap premise as written;
- the exact weapon and item lists.

## 8. Match against what we already have

Base: the walking sim for a side camera (`cam.offset` to the side, `mover.lock`); combat code from the block sandbox, which is first person only. Neither base has a side-scrolling brawler. Scores stay low, like other brawlers of this kind.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side view that scrolls | `cam.offset` to the side, `mover.lock` (unused) | 35 | Side camera plus a screen lock |
| M2 Shallow strip movement, 4 directions | walking sim movement | 45 | Depth range |
| M3 Jump and jump kick | jump 1 m | 30 | Attack states in the air |
| M4 Downward jump attack and stun | none | 0 | Air state |
| M5 Standing combo | one melee swing | 20 | Chain of three or four |
| M6 Grab, hit and throw | none | 0 | Hold and throw states |
| M7 Spin attack costing health | area attack `shape: area` | 40 | Hero-owned area with a health cost |
| M8 Hero move differences | creature traits per model | 35 | Per-hero data |
| M9 Knockdown and rise | flinch and die states | 25 | Fall and rise clips |
| M10 Held weapons that wear off | tool wear bar, `dmg` per item | 45 | Pick-ups with uses and loss on a move |
| M11 Breakables with loot | block breaking, `drops` | 50 | Prop breaks with tables |
| M12 Food pick-up | food use | 50 | Instant-heal pick-up |
| M13 Extra lives and lives counter | none (death bundle) | 5 | Lives and continue screen |
| M14 Score and thresholds | stats counters | 10 | HUD score |
| M15 Round timer | none in the walking sim | 10 | Clock |
| M16 Continue countdown (10 s) | CONTINUE menu entry; KNOCKED OUT countdown | 30 | Countdown with a credit |
| M17 Screen lock and go arrow | gates found, goal | 20 | Locked arena rule |
| M18 Enemy density up to 10 | spawn caps 8 hostile | 40 | Raise cap in a record |
| M19 Hurt and rise guard frames | hurt flash | 40 | Frame counter |
| M20 HUD: health, lives, enemy bar, timer | sandbox HUD bars, boss bar | 40 | Side-game layout |
| M21 Pause | pause menu | 80 | Works |
| M22 Co-op friendly fire | none | 0 | Two-body damage rules |
| M23 Bonus rounds (timed smash) | none | 10 | Timed goal |
| M24 Difficulty | none | 10 | Data multiplier |
| M25 Sound set | swing, hit light/heavy, hurt, enemy_die, boss_roar | 65 | Music needed |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Alley goblins | `goblin`; hostile walk and hit | 40 | Strip-row alignment is new |
| E2 Skitter rats | `rat` | 35 | Charge move |
| E3 Spore lobbers | `spore_puff`; ranged AI | 40 | Timed lob |
| E4 Whip-tail imps | `imp`; data attacks | 40 | Long reach lash |
| E5 Ogre brutes | `armoured_ogre`, `orc_brute` | 45 | Grab slam |
| E6 Shadow hounds | `shadow_hound`; packs | 40 | Dash, leap |
| E7 Spike turrets | `turret`; ranged | 45 | Ledge placement |
| E8 Mech walker | `mech_walker` | 35 | Charge and call minions |
| E9 Bone fencer | `skeleton_warrior` | 35 | Dash and dodge |
| E10 Knight sentinel | `robot_guard`; ranged | 40 | Shoot then close |
| E11 Bomb gargoyle | `gargoyle`; flyer | 35 | Timed bombs |
| E12 Armoured colossus | `stone_golem` | 40 | Slam |
| E13 The Lamp Warden | `lamplight`; boss code | 35 | Two bars, shots |
| E14 Partner bot | sandbox bot structure | 20 | New bot for a strip fight |
| E15 Three fighters | people bodies | 30 | Move sets are new |
| E16 Wave spawner | edge spawn pool in the sandbox | 30 | Placed waves with counts |
| E17 Breakables | `barrel`, `crate`, `trash_bin`, `oil_drum` | 70 | Break and drop rules |
| E18 Bonus props | `van_delivery`, `window_frame` | 45 | Timed break |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 6 rounds, linear | level chain `next` (unused) | 35 | Six records chained |
| F2 Locked-block layout | fixed level of `items` | 35 | Locked blocks, set pieces |
| F3 Three fighters, select screen | people bodies; no select | 25 | Select menu |
| F4 Two-player co-op | one human only | 5 | Second input or bot |
| F5 Round set pieces | `harms` blocks only | 15 | Moving traps |
| F6 Bonus rounds | none | 10 | Timed goal |
| F7 TV picture fit | 276 x 191 | 85 | Side view fits |
| F8 Achievements | data lists, new counters in code | 50 | Combo, barrel counters |
| F9 Auto-player | sandbox bot only | 5 | New bot |
| F10 Story and ending | none | 0 | Small cards |

Counts: mechanics 25 + AI 18 + features 10 = 53 rows. At 80 or more: 2 of 53 (4%): M21 pause, F7 picture fit.

## 9. To build (everything under 80)

### Code
1. Side-strip brawler core: strip movement, locked blocks and go arrow, hit boxes, combo, jump kick, grab, throw, knockdown, hurt frames, spin attack: lifts M1-M9, M17, M19, E1-E6, E16.
2. Held weapons, breakables, food, lives, score, timer, continues: M10-M16, E17.
3. Boss patterns (ranged then brawl, charge, slam, two bars): E7-E13.
4. Partner bot and two-player: E14, F4, M22.
5. Hero select and chained round records: F1, F3, E15.
6. Round hazards, bonus rounds and difficulty: F5, F6, M23, M24, E18.
7. Raise the enemy cap to 10: M18.

### Model / art
- Hero combat clips (punch, kick, jump kick, grab, throw, spin, hurt, fall, rise).
- Six round backdrops with breakables.
- The Lamp Warden horns and cloak.
- Music and sounds.
- picture wanted: a side-view round mock at 276 x 191 with one fighter, four enemies, bars and a timer.

## 10. Not verified

- Looked up: Wikipedia (release 25 Nov 1989, Capcom, 1 or 2 players, three fighters, controls, five attack kinds, weapons and breakables, 6 rounds plus 2 bonus rounds, a boss per round, round timer exists, continue 10 seconds, enemy density 9-10 in the arcade, SNES differences); web-search summaries (fighter traits, roast chicken, bonus round settings, enemy and boss name lists, which weapon suits which fighter). Giant Bomb, a Capcom fan wiki and others were reached only through search snippets.
- Still from memory: health values, starting lives, exact timer length, combo length, spin cost, weapon use counts, food amounts, extra-life thresholds, enemy behaviour detail in E1-E13, stops per round, run length, round settings after the third, the screen-lock rule, boss details.
- Not read: TCRF (skipped by rule), StrategyWiki, GameFAQs.
- Flag for the owner: the hero's spin attack costing health is kept as a mechanic; the unique boss gimmicks are kept as classes only and replaced in look and name.
- Scores from WHAT_WE_HAVE only; `mover.lock` side view is untested per that file.
