# Breakdown: Puzzle Bobble (1994 arcade; one or two players, bubble-shooter puzzle)

Facts came from the Wikipedia article and the HandWiki copy of it, plus web-search summaries (arcade history and museum listings). Fandom and TCRF were not read. Numbers marked "(memory)" could not be confirmed. Our side comes from `library/titles/WHAT_WE_HAVE.md` only. Edition: the first game (1994 arcade), not the sequels.

## 1. Core idea

A coloured bubble sits in a launcher at the bottom of a boxed arena. You aim it left or right and fire; it flies straight, may bounce off the side walls, and sticks where it touches the cluster or the top. Three or more of one colour touching pop, and anything left hanging from them falls. After a few shots the ceiling lowers, pushing the whole cluster down toward a bottom line; if a bubble crosses it, the game ends. Cannot be removed: aiming with wall bounces, three-match popping with dropping of hanging bubbles, the ceiling that comes down, and rounds cleared by emptying the arena.

## 2. Mechanics

### View and input
- **Fixed single-screen arena**: a boxed field with a launcher at the bottom (Wikipedia).
- **Aim and fire**: a pointer turns left and right; one button fires (Wikipedia: aim a pointer, fire up). Turn speed and angle range (memory: about 80 degrees each side).
- **Idle auto-fire**: if you wait, the bubble fires by itself (Wikipedia).

### Play rules
- **Flight**: straight line, bounces off the side walls, stops on touching a bubble or the top (Wikipedia).
- **Colour of the next bubble**: picked at random from colours still on the field (Wikipedia). A preview of the next bubble is shown (memory).
- **Match rule**: three or more touching of one colour are removed and scored (Wikipedia).
- **Hanging bubbles**: anything no longer joined to the top through other bubbles drops with the group (Wikipedia).
- **Ceiling descent**: after every few shots the ceiling lowers a little, with the cluster; the number of shots between drops depends on how many colours remain (Wikipedia). Exact counts (memory).
- **Hex-style packing**: rows are offset by half a bubble (memory).
- **Colours**: about 8 (memory); the number present per round varies (Wikipedia: colours remaining).
- **Win a round**: empty the arena (Wikipedia). **Lose**: a bubble crosses the bottom line (Wikipedia).
- **Rounds**: 30 in the arcade (Wikipedia, HandWiki); another source says 32 (web result); I use 30.
- **Round start pattern**: a preset pattern of bubbles per round (Wikipedia).
- **Score**: points per pop with larger values for dropped bubbles (memory; Wikipedia gives no values).
- **Music speeds up** as the cluster nears the bottom (Wikipedia).
- **Time pressure**: no time limit in the rules found; the idle auto-fire is the pressure.

### Two-player mode
- **Side-by-side arenas**: each player has an arena, both shown, with the same arrangement of bubbles in each; the first to clear wins (web-search summary). Whether popped bubbles are sent to the opponent: not confirmed (memory: dropped bubbles add to the opponent's ceiling pressure).
- **Match length**: short; reviewers said matches end quickly (Wikipedia).

### UI and saving
- **No save**; high score table (memory).
- **Characters**: two small dragon-like mascots operate the launcher (memory).

## 3. Themes and features

- Bright, cheerful, round bubbles; a cartoon background per round (memory).
- Modes: one player rounds; two player versus (Wikipedia).
- Tone: light, quick pick-up-and-play.

## 4. Level layout and count

- Layout style: one fixed arena per round filled with a preset pattern; no connection between rounds except score (Wikipedia).
- Counts: 30 rounds (Wikipedia). Arena width about 8 bubbles (memory).
- Pacing: patterns get larger and more colours appear; later rounds are denser (memory).
- Order and gates: strictly linear; one life, game over on loss (memory: continue by coin in the arcade).
- Run length: about 30-60 minutes (memory).

## 5. Everything with AI

The single-player game has no enemy. The only other player is the opponent in two-player mode, which an AI must replace.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Second player (versus mode, same pattern in both arenas) | A bot plays its own arena at human speed: for each shot choose the angle that makes a match of three or more, prefer shots that drop big hanging groups, use one wall bounce when a direct line is blocked, clear the ceiling-pinned bubbles first when the ceiling is close, fire within a second or two so it does not idle-fire; skill levels by mistake rate. Does not look at the opponent's arena. | AI opponent shown as a little mascot [`h_mascot` or `s_robot`] at the other launcher |
| E2 | The mascots at the launcher | Animation only; they turn the launcher and cheer or sigh (memory). | **Mascots** [`h_critter`, `s_gremlin`] |
| E3 | Round background characters | Decoration (memory). | None needed |

Count: 3 AI things.

## 6. Goals and achievements

Goal: clear every round without a bubble crossing the line; in two-player mode clear your arena first. Lose: a bubble crosses the line (Wikipedia).

Achievement kinds:
1. Pop a first group.
2. Drop a hanging group of five or more.
3. Make a bank shot off a wall.
4. Clear a first round.
5. Clear round 10, round 20, round 30.
6. Clear a round without letting the ceiling drop more than once.
7. Clear a round using the fewest shots.
8. Pop ten or more bubbles in one shot.
9. Win a versus match; win by a large margin.
10. Clear a round with only one colour left.
11. Win a round in a very short time.
12. Reach a score milestone.
13. Win without any idle auto-fire.
14. Finish the whole game.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo, the dragon mascots | New name and new mascots (record) |
| The thirty preset round patterns | Our own patterns generated as rules and counts (record) |
| Music, jingles, backgrounds | New music and backgrounds |
| The exact scoring table | Our own scoring |

Not-allowed list for a building agent:
- the mascot characters and the game's name;
- the exact round patterns and background art;
- music.

## 8. Match against what we already have

Base: neither base. Both are 3D worlds with a camera and a body. This game is a flat grid puzzle with a launcher: nothing there is a grid, a bubble grid, a cluster or a fixed one-screen puzzle arena. We can draw flat boxes and shapes on the 2D layer (WHAT_WE_HAVE 6), but with no puzzle base, no physics and no real-time mini-game base (section 0, section 1: physics none).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed single-screen arena | 2D layer rectangles in `hud.cpp` | 25 | Draw the arena as 2D shapes |
| M2 Aim pointer left and right | mouse look | 25 | Map keys to a pointer angle |
| M3 Fire one bubble | bow shot in sandbox (flight) | 20 | New flight along a 2D line |
| M4 Wall bounce | none | 0 | Reflect angle |
| M5 Stick to cluster or top | none | 0 | Grid snap |
| M6 Three-match pop | none | 0 | Flood fill on a hex grid |
| M7 Drop hanging bubbles | none | 0 | Connectivity to top |
| M8 Random next colour from the field | none | 0 | Colour pick |
| M9 Ceiling descent | none | 0 | Row shift counter |
| M10 Win by clearing, lose by crossing the line | LEVEL CLEAR text | 15 | New rule |
| M11 30 rounds | `next` chain | 25 | Thirty records |
| M12 Idle auto-fire | none | 0 | Timer |
| M13 Score | none (no score) | 0 | Counter text |
| M14 Music speeds up | two loops | 5 | Tempo change |
| M15 Two arenas side by side | 2D rectangles | 20 | Two draws |
| M16 Pause | pause menu | 85 | As is |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 AI opponent | walking-sim bot plans a path (A*) | 5 | New shot planner |
| E2 Mascots | `h_critter`, `h_mascot` bodies | 55 | Reuse; animation exists (cheer) |
| E3 Backgrounds | level pieces | 30 | Not needed |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Preset round patterns | fixed levels | 10 | Pattern data |
| F2 Two-player versus | none | 0 | Two states |
| F3 Achievements | `achievements.cpp` | 75 | Needs new stat counters |
| F4 TV picture fit | 276 x 191 | 85 | Fits well, flat 2D |
| F5 Sound | pickups, hit, level_clear | 70 | Reuse |
| F6 Auto-player | none | 0 | New bot |

Counts: mechanics 16 + AI 3 + features 6 = 25 rows. At 80 or more: 2 of 25 (8%): M16, F4.

## 9. To build (everything under 80)

### Code
1. A flat puzzle mode: grid of bubbles, aim, fire, bounce, stick, three-match pop, drop, ceiling descent, win and lose: lifts M1-M10, M12, M13, F1.
2. Thirty round patterns as data, round chain, score: M11, F1.
3. A shot planner bot (for the auto-player and the AI opponent), two-arena versus: E1, F2, F6, M15.
4. Stat counters for the achievement list: F3.

### Model / art
- Bubble sprites in eight colours (2D layer shapes), mascots from `h_mascot`.
- picture wanted: the arena with launcher at 276 x 191.
- New music with a faster variant.

## 10. Not verified

- Looked up: Wikipedia and HandWiki copy (pointer aim, bounce, stick, three-match rule, hanging drop, random colour among remaining ones, ceiling rule, 30 rounds, game over at bottom, music speeds up, idle auto-fire, two-player praised and short); web-search summaries (two arenas with the same pattern, first to clear wins, one source says 32 rounds).
- Still from memory: colour count, shots between ceiling drops, angle range, arena width, score values, whether popped bubbles are sent to the opponent, continue rules, mascots, run length.
- Flag for the owner: none; the mechanics are generic. The mascot and name must change.
- Scores from WHAT_WE_HAVE only; no code opened.
