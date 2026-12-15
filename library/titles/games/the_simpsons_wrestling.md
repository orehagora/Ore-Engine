# Breakdown: The Simpsons Wrestling (2001, PlayStation; tournament and two-player grudge match; every opponent is AI)

Facts from Wikipedia (article text: modes, 20 characters, 10 arenas, match rules, health, stamina, stun, power-ups, TAUNT letters) and web-search summaries of reviews and fan pages (power moves cost stamina, strikes outnumber grapples, belly-down pins). Our side from `library/titles/WHAT_WE_HAVE.md`.
Edition: the single PlayStation release (2001). No sequel or port is covered. Every character, name and location belongs to a TV show: all go on the redesign list in section 7; the mechanics stay.

## 1. Core idea

A cartoon cast of 20 brawls in a small 3D ring in one-on-one matches. Each fighter has its own strikes, grapples, gestures and a few big power moves that cost stamina. You wear down the opponent's health, they get stunned, then you pin them for a three count; first to win two rounds takes the match. Food in the ring heals, letters spell TAUNT to sap the rival, and gags (a speed boost, club-like props, a slowing goo) keep it silly. It stops being this game without: short rounds with a pin count, health plus a separate stamina meter that gates special moves, a stun meter, a power move per character, and a lively item and taunt layer. In our version the human fights **AI opponents** in a tournament, plus an AI partner for the grudge match.

## 2. Mechanics

**Camera and view**
- **Side-on arena camera**: a ring camera frames both fighters, zooming out as they split apart (memory; the game is a 3D brawler).
- **Cut-ins**: short intro and victory poses with voice lines (search summary: cast voices and taunts).
- **HUD**: a health bar and a stamina bar per fighter, a stun meter that shows over a knocked-down fighter, a round counter (Wikipedia).

**Movement**
- **Walking and running**: move across the ring in any direction; running drains stamina (Wikipedia).
- **Ring bounds**: ropes or arena edges stop you; arenas are small enclosed 3D spaces (Wikipedia: 10 locations).
- **Jumping**: a hop to dodge or to start an air attack (memory).
- **Facing**: both fighters face each other automatically (memory).

**Combat**
- **Strikes**: punch and kick buttons; far more strikes than grapples (review summary); each costs some stamina (Wikipedia: attacks drain stamina).
- **Grapples**: get close and press a grapple button; a throw or hold deals more damage; a few grapples per fighter (summary).
- **Character moves**: every fighter has exclusive moves, gestures and power moves (Wikipedia).
- **Power moves**: expensive, damaging, character-specific, some "supernatural" (summary); a move needing more stamina than you hold cannot be used (Wikipedia).
- **Cheap spam moves**: certain characters can win by repeating a hard-hitting, low-cost move (summary).
- **Blocking and dodging**: a block button reduces damage (memory); not confirmed.
- **Hit reactions**: a struck fighter flinches; harder hits knock down (memory).

**Health, stamina, stun**
- **Health**: drains from attacks; low health makes the stun meter fill higher, and zero health means a single hit stuns (Wikipedia).
- **Stamina**: used by running and attacks; returns when you stop pressing action buttons or pick up certain items; an empty bar locks out expensive moves (Wikipedia).
- **Stun meter**: appears when a fighter is knocked down; he cannot move until it empties; mashing action buttons empties it faster (Wikipedia).

**Pinning and rounds**
- **Pin**: a fighter who is down can be pinned; three count ends the round (Wikipedia).
- **Belly-down pins** work, unlike in real wrestling (search summary).
- **Escape**: the pinned fighter mashes buttons to break out (memory).
- **Rounds**: first to win two rounds wins the match (Wikipedia).
- **Healing between rounds**: one boss-like character heals at the end of both rounds, so he needs 4 hits to defeat instead of 2 (Wikipedia, about Ned Flanders-type fights).

**Items and power-ups**
- **Food**: appears at random in the ring; restores health (Wikipedia).
- **Speed item**: a donut-like treat that raises speed (Wikipedia).
- **Weapon prop**: bowling-pin-like clubs used as weapons (Wikipedia).
- **Slowing goo**: bubble-gum-like pickup that slows the player (Wikipedia).
- **TAUNT letters**: four letters A, U, N, T float round the ring; collecting all four spells TAUNT and lets you taunt, which drains the opponent's stamina so he cannot attack for a limited time (Wikipedia).
- **Invincibility**: collecting enough letters makes a fighter temporarily invincible (Wikipedia).
- **Stamina pick-ups** (Wikipedia: certain items refill stamina).

**World rules**
- **Arenas with props and cameos**: each arena has a theme, fixtures and background cameos from other cast members (Wikipedia mentions cameos); whether props can be used as weapons is memory.
- **Arena hazards**: some arenas have a hazard (memory, not confirmed).
- **Random item spawns**: food and letters appear on timers (memory for timers).

**Modes**
- **Tournament (single player)**: a ladder of matches against the roster (Wikipedia: tournament style).
- **Grudge match (two players)**: a head-to-head match (Wikipedia).
- **Unlockables**: extra fighters are unlocked by progress (memory).
- **Announcer**: a villain-style announcer introduces matches and calls the winner (summary: the boss character handles introductions and victory lines).

**Saving and UI**
- **Character select**: pick a fighter, then an arena in the grudge match (memory).
- **Memory card saves**: tournament progress and unlocks (memory).
- **Pause menu and move list** (memory).

## 3. Themes and features

- **Tone**: cartoon parody wrestling, loud, joke-heavy; voice lines and taunts are the draw.
- **Setting kinds**: ten small arenas inside everyday places of a cartoon town: homes, a shop, a pub, a power station, a school-like yard.
- **Mode**: single-player tournament and two-player versus on one console.
- **Review notes**: reviewers called it more a brawler than a wrestling game; strikes dominate.
- **Match length**: two rounds, each ended by one pin; about 2-4 minutes a match (memory).

## 4. Level layout and count

Style, not any one arena:
- **Arena**: one small enclosed 3D space, roughly 10-16 m across (memory), with a flat floor, a few props round the edge, a visible boundary (ropes, walls, fences) and a camera that keeps both fighters in view. No platforms.
- **Count**: 10 arenas (Wikipedia). Our plan: **6 arenas** first, each a themed room built from existing level pieces.
- Each arena has one **fixed hazard or fixture** and one **cameo prop**; pickups spawn in a ring pattern.
- **Progression**: the tournament orders matches by fighter; later fighters are tougher; a final fight is against the strongest; there is no map traversal.
- **Run length**: a tournament of about 10-19 matches (memory), about 30-60 minutes.
- Gating: unlockable fighters appear after the tournament is done (memory).
- Our arena themes: a cosy kitchen, a pub back room, a factory floor, a corner shop, a school gym, a funfair tent; each uses level pieces.

## 5. Everything with AI

All opponents are AI; the human may also have a partner in the grudge match. Every fighter shares one fighting framework and differs by tuning. Our replacement fighters keep the move timings and health/stamina classes of the original roster slots but are new creatures.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| W1 | **Balanced brawler** (the lead father figure type) | Mid health, mid stamina; strikes at mid pace; a gut-bump power move; walks forward and swings in combos of 2-3; blocks sometimes. | **Rumble-folk**: [`h_builder`] repainted (broad blocky) with a new head; kept as the human default. |
| W2 | **Quick light fighter** (a kid with a slingshot-like style) | Low health, high speed, cheap fast strikes, a jump kick power move; dodges and hits from the side. | [`goblin`] |
| W3 | **Speedster child** (a spiky-haired boy type) | Fast, low stamina cost, dive kick; stalls the opponent's stamina by evading. | [`imp`] |
| W4 | **Heavy fighter** (a big, slow type) | High health, big slow strikes and a body-slam power move; walks steadily forward; hard to knock down. | [`armoured_ogre`] retinted (not like any show character) |
| W5 | **Grappler** (a muscle-type) | Grapple-focused: seeks close range, throws; big stamina; one hold power move. | [`orc_brute`] |
| W6 | **Ranged gimmick fighter** | Throws a projectile (a thrown item) from distance; keeps distance; weaker up close. | [`skeleton_warrior`] with a thrown prop |
| W7 | **Fast kicker / dancer** | Combo of 4-5 quick kicks; low damage each; stamina pool large. | [`h_swordsman`] |
| W8 | **Trick fighter** | Uses a taunt early and often to sap stamina; collects letters first; tries to win by TAUNT. | [`ghost`] |
| W9 | **Tank / blocker** | Lots of blocking, counter-hits after blocks, slow offence. | [`stone_golem`] |
| W10 | **Self-healing boss-type** (the neighbour-like type, 4 hits needed) | Heals at the end of both rounds, so needs 4 hits instead of 2 (Wikipedia); otherwise a normal fighter; the toughest early opponent. | New model: a rounded cheerful tall lizard-like fighter |
| W11 | **Old rich announcer / final boss** | Introduces matches; as final opponent: tough, uses a unique cheap power move (memory); not playable at first. | [`gargoyle`] |
| W12 | **Comic relief fighter** (a clown-like type) | Slow, silly moves, a surprise power move; chaotic hits that miss often. | [`spore_puff`] |
| W13 | **Shopkeeper-type** | Medium fighter, strong thrown-item attack. | [`crab`] |
| W14 | **Tavern-type** | Big gut, a heavy kick, cheap bottle-throw attack. | [`boar`] |
| W15 | **Elder fighter** | Low health, wild flurry, cheap trick moves. | [`snow_slider`] |
| W16 | **Item-seeker AI behaviour** (common to all) | Heads for the closest food when health is under 50%, for letters when none held, for goo when the opponent is near it; avoids picking the speed item when at full stamina. | Rule layer. |
| W17 | **Stun-escape AI behaviour** | Mashes to clear the stun meter at a skill-based rate; faster at hard levels. | Rule layer. |
| W18 | **Pin and defence AI** | Attempts a pin when the opponent is down and stun meter is above a threshold; breaks out of a pin by a random mash rate. | Rule layer. |
| W19 | **Difficulty levels** | Tournament ladder scales opponent damage, reaction time (0.2-0.6 s memory) and combo length. | Data in `tune.json` style. |
| W20 | **Partner AI** (grudge match, memory) | A second AI fighter plays against the human or beside him; same framework. | Same bodies. |
| W21 | **Arena cameos** | Background figures that move a little but are not fighters. | [`bird`], [`rat`], [`goat`] as extras; they just wander. |
| W22 | **Announcer** | Voice only (memory), reads intro and victory lines. | Our own text line on the HUD. |

Playable roster: 20 in total (Wikipedia; one review says 12 and a user review 16, so counts conflict). We plan **12 fighters** at first built on the patterns above.

## 6. Goals and achievements

**Goals**: win each match by winning two rounds with three-count pins; win the tournament; unlock hidden fighters. Lose: lose two rounds.

**Achievement kinds (our words)**:
1. Win a match without being pinned.
2. Win a round in under 30 seconds.
3. Spell the full taunt word and use it.
4. Be invincible and win the round.
5. Use a power move to end a round.
6. Win a match with every health item left in the ring.
7. Win the tournament on every difficulty.
8. Win with every fighter.
9. Escape a pin with one breath of stun left.
10. Win a round without using a power move.
11. Pin an opponent belly-down.
12. Win a round at low health.
13. Beat the self-healing fighter in two rounds.
14. Beat the final opponent.
15. Win a grudge match against a friend.
16. Win in each arena.
17. Throw the club prop three times in one round.
18. Unlock every hidden fighter.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title "The Simpsons Wrestling" and the logo | Our title, e.g. "Rumble Row" (record data) |
| All 20 playable characters and their names: every one belongs to the TV show, for example the lead father figure, the mother, the two children, the baby, the grandfather, the neighbour, the shopkeeper, the school bully, the tavern owner, the school principal, the clown, and the rich old boss | Replacement fighters from section 5; no name, hair, outfit or voice kept |
| The announcer character and his lines | A voice-less announcer line, our own text |
| The 10 arenas as places (the family home, power plant, convenience store, tavern, and the rest) | Six new themed arenas from the style in section 4 |
| The cameo characters in the backgrounds | Our own creature extras |
| Each fighter's exclusive moves, gestures and power moves as drawn (the donut, the gut bump, the slingshot and so on) | Our own move names and looks with the same timings and costs |
| Item names and looks (a donut, bowling pins, bubble gum) | Our own pick-ups with the same effects (speed, club, slow) |
| The TAUNT word and letters device | A different word spelled by four letters (our word, our letters) |
| Voice lines, music, sound effects | Our own from `assets/sounds` |
| Developer, licence holder and show marks | Not shown |

**Not-allowed list for the building agent**: no TV character, name, face, costume or voice; no show location or catchphrase; no original arena layout; no original music; no original power move names; no show logo or brand.

## 8. Match against what we already have

**Base it would run on**: neither base has a one-on-one brawler. The Block sandbox has first-person melee (0.45 s hit, knockback 5 m/s), health, hunger, creatures and a HUD with bars, but no stamina bar, no third-person fighting, no moves or pins. The Walking sim has third-person walking and a fixed arena level but no health, no combat, no enemies. Combat items score at most 50 and moves such as combos, grapples, stun and pin score 0-10.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Arena camera framing two fighters | third person fixed follow camera | 25 | New: a camera that keeps both targets in frame |
| M2 Intro and victory cut-ins | cheer clip, `level_clear` sound | 25 | Clips exist; short voice lines absent |
| M3 HUD: health, stamina, stun, round counter | sandbox bars (hearts, hunger pips, boss bar) | 35 | Bars exist in drawing code; new stamina and stun bars |
| M4 Walk and run in all directions | walking sim `_move` | 55 | No sprint cost; run drains stamina is new |
| M5 Arena bounds | fixed level boxes (solid) | 70 | Walls are boxes; ropes are a model |
| M6 Jump | walking sim jump 1 m | 55 | Tune |
| M7 Auto-facing the opponent | looking head (actor) | 30 | New: a face-target rule |
| M8 Strikes (punch, kick) | sandbox melee (one swing kind) | 35 | One swing exists; no attack clips; new strike set |
| M9 Grapples and throws | none | 0 | New: a close-range lock and throw animation |
| M10 Exclusive moves per fighter | none | 0 | New move data table |
| M11 Power moves with stamina cost | none (no stamina) | 0 | New |
| M12 Block and dodge | none (no blocking) | 0 | New |
| M13 Hit reaction and knockdown | creature flinch, knockback 5 m/s | 40 | Reuse flinch and push; a knockdown state is new |
| M14 Health and damage | sandbox health 20 points | 45 | Port to a fighter; numbers are data |
| M15 Stamina meter | none | 0 | New |
| M16 Stun meter | none | 0 | New |
| M17 Pin and three count | none | 0 | New: a state machine with mash escape |
| M18 Round and match rules | none | 5 | New: best of three |
| M19 Healing between rounds (boss) | none | 5 | New data flag |
| M20 Food pick-ups | `food_drumstick`, `fruit_apple`, hunger refills | 55 | Models and pick-up exist; heal-to-health is new |
| M21 Speed item | `star`, `powerup` sound | 35 | Pick-up exists; a speed buff is new |
| M22 Weapon prop | `wooden_club`, `sword` and sandbox weapons | 45 | Items exist; a throw or swing pick-up is new |
| M23 Slowing goo | none (no status) | 5 | New |
| M24 Taunt letters and taunt effect | none | 0 | New: collectible letters and a stamina-drain |
| M25 Invincibility | `shield_orb` model | 20 | Model only |
| M26 Item spawn timers | sandbox spawn timers (creatures) | 25 | Reuse idea; pick-up spawns are new |
| M27 Arena props and cameos | level pieces, wandering creatures | 55 | Props exist; cameo wander is the walking-sim idea |
| M28 Tournament ladder | level chain `next` | 40 | Chain exists; opponents per step are new |
| M29 Two-player grudge match | none (no second player) | 0 | New: split input; or AI partner |
| M30 Unlockables | `levels.json` only | 15 | New |
| M31 Announcer | none | 5 | New text lines |
| M32 Character select | none | 0 | New menu |
| M33 Saving tournament | `levels.json` | 40 | Extend |
| M34 Pause and move list | pause menu | 40 | Add a move list page |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| W1 Balanced brawler | sandbox hostile (walks in, hits once a second) | 20 | New fighter AI with combos |
| W2 Quick light fighter | none | 10 | Data tuning on the new AI |
| W3 Speedster | none | 10 | Same |
| W4 Heavy fighter | `armoured_ogre` model, hostile | 25 | Model fine; moves new |
| W5 Grappler | `orc_brute` model | 20 | Model fine; grapple new |
| W6 Ranged fighter | sandbox ranged creature (bolts, 6-11 m) | 40 | Bolts exist; a thrown prop is data |
| W7 Kicker / dancer | none | 10 | New combos |
| W8 Taunt trickster | none | 5 | New |
| W9 Blocker | none | 5 | New |
| W10 Self-healing fighter | none | 10 | New data flag |
| W11 Final boss | sandbox boss (code only) | 30 | Boss code exists; no content |
| W12 Comic fighter | `spore_puff` model | 20 | Model fine |
| W13 Shopkeeper fighter | `crab` model | 20 | Model fine |
| W14 Tavern fighter | `boar` model | 20 | Model fine |
| W15 Elder fighter | `snow_slider` model | 20 | Model fine |
| W16 Item-seeker rule | walking-sim bot (heads for gates) | 30 | Goal-seeking exists |
| W17 Stun escape rule | none | 0 | New |
| W18 Pin and defence rule | none | 0 | New |
| W19 Difficulty levels | `tune.json` | 40 | Data |
| W20 Partner AI | sandbox pets (follow and fight) | 35 | Idea exists |
| W21 Cameo wanderers | walking-sim creatures wander 1.5 m | 85 | Already behaves; reuse |
| W22 Announcer | none | 5 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Six small enclosed arenas | fixed level with pieces (`bleachers_metal`, `locker_row`, `market_stall`, `tavern_front`, `tent_dome`, `barn`) | 65 | Pieces exist; ropes and ring are new models |
| F2 Fighter body variety | finished creature and person models | 85 | Use section 5 list |
| F3 Ring props (ropes, corner posts) | none | 10 | New models |
| F4 Fight sounds (swing, hit light/heavy, block) | `swing`, `hit`, `block`, `hurt` sound ids | 85 | Exist |
| F5 Voice lines | none (voice switch off) | 5 | Our own short sounds |
| F6 Music | two loops | 40 | Add a fight loop |
| F7 Achievements | `achievements.cpp` data list | 60 | New counters |
| F8 Round and match loop | menu NEW GAME | 15 | New |
| F9 Unlock screen | none | 5 | New |
| F10 Cartoon look | PS1 look, inverted-hull outlines | 70 | Fits |

**Counts**: mechanics 34 rows, AI 22 rows, features 10 rows = 66 rows. At 80 or more: W21, F2, F4 = **3 of 66 (about 5%)**.

## 9. To build (everything under 80)

**Code** (ordered by how much of the game each unblocks)
1. **Fighter core**: facing, strike set, grapple, block, hit reactions, knockdown (lifts M7-M13, W1-W15).
2. **Meters and match rules**: health, stamina, stun, pin and three count, rounds, healing flag (M14-M19, M3).
3. **Move data table with power moves** per fighter (M10, M11, W2-W15).
4. **Pick-ups**: food, speed, weapon, goo, taunt letters, invincibility (M20-M26).
5. **Fight bot** with combos, item seeking, stun escape, pin and difficulty (W1-W20).
6. **Two-fighter camera** (M1).
7. **Tournament, character select, unlocks, saving** (M28-M33).
8. **Voice-less announcer lines and result screens** (M31, F5, F9).

**Model / art**
- Ring ropes and corner posts, arena theme props (F1, F3).
- Fighter move clips: strikes, grapple, knockdown, pin, taunt (no combat clips exist).
- Pick-up models for goo, speed treat, club; four taunt letters (new models).
- Fighter replacements: the self-healing fighter (new model).
- picture wanted: two fighters in a small ring seen from the side, to test the camera and readability at 276 x 191.
- picture wanted: the HUD with health, stamina and stun bars.

## 10. Not verified

- **Looked up**: Wikipedia (release dates, tournament and two-player modes, 20 characters, 10 arenas, pin and two-round rules, belly-down pins, healing character needing 4 hits, health, stamina and stun rules, power-ups, TAUNT letters, invincibility, cameos); web-search summaries of reviews and fan pages (power moves drain stamina, strikes outnumber grapples, cheap spam moves, announcer and voice lines, roster counts of 12 and 16 in other sources). Roster count conflicts between sources.
- **Still from memory**: camera behaviour, block and jump, escape from pins, arena hazards, item timers, unlockables, memory card use, character-by-character move sets, ring size, match length, number of tournament matches, the final opponent's gimmick, AI reaction times (our own tuning). Marked "(memory)" in section 2.
- **Our project**: read only `WHAT_WE_HAVE.md`; no code opened. Scores trust its limits column.
- **Flag for owner**: the show's characters are the identity of this game; we kept mechanics and replaced all, which may leave little recognisable beyond the brawling rules.
- Page note: no instruction text aimed at me was seen.
