# Breakdown: Rivals of Aether (2017, 2D platform fighter; other fighters are AI in ours)

Facts came from Wikipedia, an unofficial frame-data glossary, the store listings and review result summaries (section 10). Our side comes from `library/titles/WHAT_WE_HAVE.md`. Covers the 2017 game and its Definitive Edition (the 16 main fighters; guests and Workshop fighters are named, not broken down).

## 1. Core idea

Two to four fighters on a floating stage hit each other with attacks that send the victim flying further the more damage they have taken; knock a fighter off the edge of the screen and they lose a life. There is no shield: you block with a short, timed parry that stuns the attacker, so reading the opponent matters more than holding a button. The elements (fire, water, air, earth) give each fighter a theme. What cannot be removed: damage that grows the knockback, the off-stage death, the timed parry instead of a shield, and the edge recovery game.

## 2. Mechanics

Numbers are the original's as checked in section 10. The game runs at 60 steps a second; frames below are 1/60 s. Pixels are the original's units.

### Camera and view
| # | Mechanic | How it works |
|---|---|---|
| 1 | Side view, fixed stage | One camera shows the whole stage from the side; it follows the action and zooms out when fighters are far apart (memory on zoom rules). |
| 2 | Native resolution | The game is drawn at 512 by 960 pixels (glossary), pixel art. |
| 3 | Damage readout | Each fighter has a percent number and a stock count on screen. |
| 4 | Blast zone | Beyond the stage border a fighter is KO'd (memory: sides and top and bottom differ). |

### Movement
| # | Mechanic | How it works |
|---|---|---|
| 5 | Walk, run, dash | Walk slowly on a light stick press; dash on a quick flick; speeds differ per fighter (memory). |
| 6 | Jump and double jump | A short hop and a full jump by hold; one extra jump in the air (memory: some fighters have more). |
| 7 | Fast fall | Holding down in the air makes the fall speed constant, 11-16 pixels a frame by fighter; normal max fall 8-11.5 (glossary). |
| 8 | Wall jump | Jump off a wall; vertical speed 7-10 pixels a frame, horizontal 4-7; can cancel a recovery fall (glossary). |
| 9 | Wall cling | A couple of fighters can hang on a wall for up to 60 frames (glossary: Maypul and Ori). |
| 10 | Platform drop | Pass down through a thin platform. |
| 11 | Ledge grab | Fighters can hold the stage edge; they cannot safely climb back (Wikipedia: cannot safely grab ledges when returning). |
| 12 | Ledge options | Climb, roll, attack or let go; turning at the edge slides you off backwards (search summary). |
| 13 | Crouch and drop-through | Crouch to avoid high hits. |

### Defence
| # | Mechanic | How it works |
|---|---|---|
| 14 | Parry | Press dodge while on the ground; starts in 2 frames, parry window frames 3-10, endlag 20, first actionable frame 31, cooldown 20; a successful parry gives 40 frames of invulnerability (glossary). |
| 15 | Parry stun | The parried attacker is stunned for 40 frames as standard; longer when far apart (60 to 100 frames); 10 frames extra when the attacker was not attacking (glossary). |
| 16 | Roll (directional dodge) | Dodge plus left or right: startup 3, intangible frames 4-17, endlag 12; speed 7-11 pixels a frame, distance 94-144 pixels (glossary). |
| 17 | Air dodge | Directional dodge in the air; startup 2, intangible 3-14, endlag 12, first actionable frame 27; once per air time; speed 7.5-8 pixels (glossary). Does not drop into special fall (search summary). |
| 18 | Tech | Press dodge within 20 frames before hitting a surface in hitstun or tumble; tech in place has 1-14 intangible frames, a tech roll 1-20; a failed press costs a 20-frame lockout (glossary). |
| 19 | Tumble | After hitpause a fighter is in tumble and can cancel by any action; holding dodge techs instead (search summary). |
| 20 | Directional influence (DI) | While being hit, the victim leans the stick to bend the flight path (mechanic exists; the numbers were not found). |
| 21 | ASDI | In hitpause the victim can move 10 pixels (glossary). |

### Attacks
| # | Mechanic | How it works |
|---|---|---|
| 22 | Jab and tilts | Quick ground attacks by direction (up, forward, down) (memory on frame data). |
| 23 | Strong (smash) attacks | Hold to charge, release to hit hard in a direction; different damage by charge (memory). |
| 24 | Aerial attacks | Neutral, forward, back, up, down while jumping (memory). |
| 25 | Special moves | Four to six per fighter by direction, each unique to the fighter's element (memory). |
| 26 | Ground and air versions | Same move differs in air (memory). |
| 27 | Hitpause | Both fighters freeze on impact; longer at high percent (glossary); locked at 20 frames when a hit KOs on every DI (glossary). |
| 28 | Hitstun and knockback | Knockback from the attack's base and scaling, the victim's weight and current percent; hitstun is derived and rounded up (glossary). |
| 29 | Percent | Damage taken; raises knockback, hitstun and hitpause (glossary). |
| 30 | Weight | Heavier fighters fly less; each has a "knockback adjust" (glossary). |
| 31 | Armour and super armour | Some moves ignore weak hits for a time (memory, e.g. the ice-armoured fighter). |
| 32 | Projectiles and traps | Fire balls, bombs, bubbles and ground hazards that live on stage (Wikipedia: stage interaction by abilities). |
| 33 | Stage alteration | Some specials create ice, water puddles, platforms, bubbles (Wikipedia). |
| 34 | Grabs and throws | Memory: only a few fighters have real grabs. |
| 35 | Edge guarding | A fighter at the ledge can be hit off by a hit from the stage. |

### Match rules and modes
| # | Mechanic | How it works |
|---|---|---|
| 36 | Stocks | Each fighter has a number of lives; default 3 (memory); the last standing wins. |
| 37 | Time limit and sudden death | Optional match clock (memory). |
| 38 | Teams and items | Team battles and an optional item set (memory: items exist). |
| 39 | Story / Arcade | A single-player run through fights with a short story per fighter (store listings say Story mode; "Arcade" not listed). |
| 40 | Abyss | Endless waves of shadowy fighters; versus and endless variants; online support added in the Definitive Edition (search summary). |
| 41 | Tetherball | A beach mini-game, best of three, using fighter skills (Definitive Edition). |
| 42 | Tutorial and practice | A guided lesson and a training area. |
| 43 | Local and online versus | Up to 4 players (memory); Definitive Edition improved netplay. |
| 44 | CPU level | A computer opponent with levels, more reactive when higher (memory on count). |
| 45 | Workshop | Custom fighters and stages added by players (the Steam Workshop; two such fighters). |
| 46 | Costumes, unlockables | Alternate colours and unlocks (Definitive Edition). |

## 3. Themes and features

- A world of four elements: fire, water, air and earth, each with four fighters.
- Animal and tribal fighters, a warm hand-drawn pixel look, bright stages.
- Floating stages drawn as small islands, temples, caves and sky ruins (style only).
- Fast, close, skill-based fights over a short match.
- Parry instead of shield: the game rewards timing and punishes holding.
- Guest fighters from other games (three) and two player-made fighters.
- Modes: story, abyss waves, tetherball, versus, tutorial.
- Strong community and tournament scene.

## 4. Level layout and count

- Stages are single-screen 2D arenas: one main floor plus 1-3 thin platforms, with open space above and below (memory on exact counts).
- Some stages have moving parts or hazards (memory: a few have moving platforms or a hazard).
- Count: the stage count was not found in any source I could read.
- Fight length: a 3-stock match of 2-5 minutes (memory).
- Order: no map; the player picks a stage and fighters; story mode strings fights in a fixed order per fighter.
- Unlock gates: fighters are open from the start in the Definitive Edition (Shacknews summary: all unlocked).
- Fighter count: 16 main (4 per element), 3 guest, 2 Workshop (Wikipedia).
- Layout for us: record as style, rules and counts only.

## 5. Everything with AI

Every opponent and teammate is an AI in our version. Each fighter keeps the original's behaviour mechanics exactly, but our fighters are different things. Archetypes are named below with the fighter groups they cover; signature specials are from memory unless marked.

### AI play rules
| # | Rule | How the AI plays |
|---|---|---|
| P1 | Opening | Stay near middle, watch the opponent's distance and state. |
| P2 | Neutral | Space attacks just outside reach, advance on openings. |
| P3 | Parry reading | Parry with a 3-10 frame window at a level-set accuracy; punish the 40-frame stun. |
| P4 | Combo and kill | Chain hits while hitstun lasts; use a strong attack when the target's percent passes a kill value. |
| P5 | Recovery | Use double jump, special and wall jump to return; air dodge only once. |
| P6 | Edge guard | Hit the returner at the ledge. |
| P7 | DI and tech | Lean away from the knockback; tech with a level-set chance. |
| P8 | Levels | Level 1 slow, no parry; top level quick parry and tech. |

### Fighters (grouped by pattern)
| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| F-A1 | Fire rushdown lion (the first fighter) | Fast dash, charged fire attacks, strong ground game, simple moves; good kill moves; mid weight. | **Cinder crab** [`crab`]: wide flat shelled crab that rushes sideways with claw strikes. |
| F-A2 | Fire trickster with smoke clones | Creates smoke decoys that explode; hit and run; teleports at the edge. | **Dusk sprite** [`fire_sprite`] retinted purple: small floating flame with decoys. |
| F-A3 | Fire blade swordswoman | Long-reach blade with tight timing; strong dashing attacks; low jump. | **Plate knight** [`knight_enemy`]: dark plated blade knight. |
| F-A4 | Fire bomber | Throws and detonates bombs; slow, area control. | **Pot imp** [`imp`] throwing glowing pots. |
| F-W1 | Water orca with puddle teleport | Fires a bubble puddle and moves between puddles; trap play; mid to heavy. | **Pond slug** [`slime`] sliding between jelly pools. |
| F-W2 | Water ice elephant (super armour) | Heavy, slow, armoured special; huge hits; weak recovery. | **Frost hulk** [`ice_elemental`]: faceted ice figure. |
| F-W3 | Water poison frog | Poison hits that add damage over time; hop jumps. | **Mire adder** [`snake`] with venom. |
| F-W4 | Water monkey ninja | Light and agile; boomerang-like throws; multi-hits. | **Rat runner** [`rat`]. |
| F-I1 | Air bird of wind | Gust projectiles, lightness; long hops; floats. | **Gust bat** [`bat`]. |
| F-I2 | Air storm fighter | Lightning bolts; combos; low weight. | **Sparklight** [`wraith`]: tall floating hooded figure. |
| F-I3 | Air mech pilot | Fast mech with strong air game; wide combos. | **Wheel guard** [`wheel_sentry`]. |
| F-I4 | Air hopper | Odd arcs, plant traps; very floaty. | **Puff walker** [`spore_puff`]. |
| F-E1 | Earth grappler | Raises rocks; heavy; strong grounded hits. | **Boulder golem** [`stone_golem`]. |
| F-E2 | Earth wall-clinger | Vine tentacle; wall cling; high jumps; fast combos. | **Cling spider** [`spider`]: can hang 60 frames on a wall. |
| F-E3 | Earth large plant | Slow, big, massive reach, root grabs. | **Bog plant** [`carnivorous_plant`]. |
| F-E4 | Earth fist fighter | Heavy punches; strong grab-like specials. | **Orc bruiser** [`orc_brute`]. |
| G1 | Guest fighters (3) | Platformer-style kits from other games. | None; not built. |
| G2 | Workshop fighters (2) | Custom kits. | None; not built. |
| W1 | Abyss shadow fighters | Dark copies of fighters in waves; basic attacks, no parry. | **Shade copies** (new model): grey tinted silhouettes of our own fighters, waves of 5-10 (memory). |
| W2 | Tetherball opponent | Hits a ball on a tether with skill moves. | **Beach crab** [`crab`] tinted blue. |
| W3 | Story opponents | A chosen fighter per fight with a fixed AI level. | Same fighters at set levels. |

Notes: 16 fighters group into 8 patterns (rushdown, trapper, swordfighter, zoner, armour tank, poison, evasive, grappler). The detailed signature moves were not looked up and are from memory.

## 6. Goals and achievements

- Goal: be the last fighter with a stock left; in modes: finish the story chain, survive abyss waves, win tetherball.
- Lose: lose all stocks.
- Achievement kinds:
1. win a match
2. win without losing a stock
3. parry an attack
4. parry a strong attack
5. tech an attack
6. land a first KO
7. KO from a ledge hit
8. win with each element
9. finish story with a fighter
10. clear an abyss wave count
11. win tetherball
12. a combo of a given length
13. win at top AI level
14. a 4-player win
15. wall jump back to the stage
16. use every special move
17. win at high damage
18. play online

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Rivals of Aether" | "Drift Islands" (record name) |
| Every fighter name, design and move set (all 16, the guests, Workshop) | Our creature roster in section 5 |
| The element world, story, dialogue | Our own world and short notes |
| Stage designs and names | Style rules and counts only |
| Music and sound | Ours |
| Tetherball and Abyss names | "Beach bounce", "Shadow waves" |
| Guest fighters from other games | None |

Not allowed for a building agent: fighter names, moves with their exact names, stage names, story text, music, guest content, any original sprite.

## 8. Match against what we already have

Base: the block sandbox has melee with a crosshair target, damage and knockback, but is first person. The walking sim can lock to a side view (`mover.lock`), but has no fights. No platform-fighter rules exist (WHAT_WE_HAVE sections 1, 2).

### Mechanics
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Side view fixed stage | `cam.offset` side with `mover.lock` | 45 | Add auto-zoom |
| 2 Native resolution | PS1 renderer, 276 by 191 | 40 | Pixel look differs |
| 3 Damage readout | HUD text and bars in sandbox | 40 | Percent counter |
| 4 Blast zone | fall out of world | 40 | KO zone and lose stock |
| 5 Walk, run, dash | mover speed | 30 | Add dash |
| 6 Jump and double jump | jump only | 30 | Add air jump |
| 7 Fast fall | gravity | 20 | Down in air |
| 8 Wall jump | none | 0 | New |
| 9 Wall cling | `climb` for creatures | 20 | Player version |
| 10 Platform drop | none | 5 | New |
| 11 Ledge grab | none | 0 | New |
| 12 Ledge options | none | 0 | New |
| 13 Crouch | none | 0 | New |
| 14 Parry | none | 0 | Timed window |
| 15 Parry stun | creature flinch | 15 | Stun state |
| 16 Roll | none | 0 | New |
| 17 Air dodge | none | 0 | New |
| 18 Tech | none | 0 | New |
| 19 Tumble | creature flinch | 15 | New |
| 20 DI | none | 0 | New |
| 21 ASDI | none | 0 | New |
| 22 Jab and tilts | `attack` one kind | 20 | Move set |
| 23 Strong attacks | none | 10 | Charge |
| 24 Aerials | none | 5 | New |
| 25 Special moves | data attacks | 25 | Per fighter |
| 26 Ground and air versions | none | 5 | New |
| 27 Hitpause | none | 0 | New |
| 28 Hitstun and knockback | knockback 5 m/s | 30 | Percent-based |
| 29 Percent | health | 25 | Replace health |
| 30 Weight | none | 5 | New |
| 31 Armour | armour | 25 | Move armour |
| 32 Projectiles | bolts | 50 | More shapes |
| 33 Stage alteration | block edits | 20 | New |
| 34 Grabs | none | 0 | New |
| 35 Edge guarding | none | 0 | New |
| 36 Stocks | no lives | 10 | New |
| 37 Match timer | none | 5 | New |
| 38 Teams and items | pickups | 20 | New |
| 39 Story chain | `next` chain | 40 | Fights per level |
| 40 Abyss waves | spawning | 30 | Wave spawn |
| 41 Tetherball | none | 0 | New |
| 42 Tutorial | none | 5 | New |
| 43 Local and online | one player | 5 | AI replaces |
| 44 CPU level | sandbox bot | 20 | Fighting AI |
| 45 Workshop | none | 0 | Skipped |
| 46 Costumes | actor kit | 55 | Tints |

### AI things
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| P1-P8 AI play rules | sandbox bot goal loop | 15 | New fighting AI |
| F-A1 Rushdown | hostile chaser | 40 | Fighter set |
| F-A2 Trickster | `teleport` | 45 | Decoys |
| F-A3 Sword fighter | melee creature | 35 | Reach |
| F-A4 Bomber | area attack | 40 | Throws |
| F-W1 Puddle | none | 20 | New |
| F-W2 Armour tank | none | 25 | New |
| F-W3 Poison | none | 10 | New |
| F-W4 Agile | none | 25 | New |
| F-I1 Gust | ranged | 35 | New |
| F-I2 Lightning | ranged | 35 | New |
| F-I3 Mech | none | 20 | New |
| F-I4 Hopper | none | 15 | New |
| F-E1 Grappler | none | 20 | New |
| F-E2 Clinger | `climb` | 40 | New |
| F-E3 Big plant | none | 20 | New |
| F-E4 Fist | none | 25 | New |
| G1 Guests | none | 0 | Skipped |
| G2 Workshop | none | 0 | Skipped |
| W1 Shades | none | 25 | Retint |
| W2 Tetherball | none | 0 | New |
| W3 Story fights | `boss` code | 30 | Level order |

### Features and layout
| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Single-screen arenas | fixed level | 45 | Flat arenas |
| F2 Thin platforms | boxes | 40 | Drop-through |
| F3 Moving hazards | none | 5 | New |
| F4 Stage count | none | 20 | Build several |
| F5 3-stock match length | none | 10 | Data |
| F6 Story order | `next` | 40 | Chain |
| F7 16 fighters | models list | 40 | Models exist; moves do not |
| F8 Hand-drawn pixel look | PS1 | 30 | Different style |
| F9 Music | `music_walk` | 35 | New |
| F10 Menus | main menu | 40 | Character select |

Counts: 46 mechanics + 22 AI + 10 features = 78 rows. At 80 or more: 0. Share 0%.

## 9. To build (everything under 80)

### Code
1. **Platform-fighter core**: percent, knockback, hitstun, hitpause, stocks and blast zones (rows 3, 4, 27-30, 36, 29).
2. **Side-view fighters**: movement with dash, double jump, fast fall, wall jump, ledges, platforms (5-13).
3. **Defence**: parry, roll, air dodge, tech, DI (14-21).
4. **Move sets** per fighter as data: jab, tilts, strong, aerials, specials (22-26, 31).
5. **Fighting AI**: spacing, parry reading, combo, recovery, edge guard (P1-P8, 44, F-A1 to F-E4).
6. **Mode logic**: story chain, abyss, tetherball, tutorial (39-43).
7. **Stage content**: arenas, platforms, hazards (F1-F4, 33).
8. **Interface**: percent and stock HUD, character select (3, F10).
9. **Auto-player for fights**: today's bot knows nothing of enemies on fixed levels (WHAT_WE_HAVE section 9).

### Model and art
1. New models: shade copies (W1) and any fighter not in the reuse list.
2. Fighter animation clips: idle, walk, dash, jump, parry, roll, attacks, hit, KO.
3. Effects: hit spark, parry flash, puddles, ice, stage props.
4. Arena kit: island floor, platform, background.
5. Music and hit sounds.

## 10. Not verified

- Looked up: Wikipedia (release dates, 16 main fighters by element, guests, Workshop, parry instead of shield, dodge, stage interaction); a frame-data glossary page (parry, roll, air dodge, tech, hitstun, hitpause, wall jump, fast fall numbers); search summaries (directional air dodge without special fall, Definitive Edition Abyss and Tetherball additions, modes on store listings, 60 steps per second).
- Still from memory: stocks (3), damage rules, DI numbers, blast zones, strong attacks, specials of every fighter, CPU levels, stage count and layouts, abyss wave sizes, match length, items, teams.
- Sites that did not open: the main wiki (refused), a second fighting wiki (access wall). Official patch notes not read.
- Edition: the first release had fewer fighters than the Definitive Edition; the table lists the 16 shown on Wikipedia as main roster.
- Our project: read only from WHAT_WE_HAVE; no code opened.
