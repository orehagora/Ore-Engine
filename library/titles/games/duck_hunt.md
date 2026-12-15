# Breakdown: Duck Hunt (1984 home console version; single player, light gun; a second player may steer the targets in Game A)

Facts: Wikipedia ("Duck Hunt"), nindb.net Duck Hunt guides (Game A, B, C: points, bonus, pass line, speed tiers); web-search summaries; the rest marked "(memory)".
Our side: `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A fixed outdoor scene. Flying targets burst out of the grass; you aim a light gun (in our version the mouse) and fire before they escape. You have three shots per target (or per pair). Ten targets make a round. You must hit a minimum number, which grows with the round number, or the game ends. A walking animal companion announces each result: it holds up what you hit and laughs when you miss. Cannot be removed: the aim-and-fire pointer, the 3-shot limit, the 10-target round with a pass line, the three speed/value tiers, the companion's reactions.

## 2. Mechanics

**Camera and view**
- **Fixed side view (single screen)**: one screen, no scroll; sky, treeline, tall grass in front (memory). Our TV picture is 276 x 191, so the scene must read at that size.
- **Pointer (cursor only)**: the light gun becomes the mouse; a crosshair follows it. The original had no on-screen cursor, so ours is a deliberate change.

**Movement**
- **Target flight (new mechanic)**: a target launches from the grass, flies in changing diagonal arcs, bounces off the screen sides and top, and after a few seconds flies away upward (memory for timings).
- **Speed tiers (new mechanic)**: slow, medium, fast by colour; every five rounds the targets are faster (nindb.net).
- **Two at once (new mechanic)** (Game B): both fly independently (Wikipedia).
- **Clay discs (new mechanic)** (Game C): launched away from the player into the distance, shrinking as they go (Wikipedia: "launched into the distance").

**Combat**
- **Shot (shoot)**: three shots per target in Game A; three shots per pair in Game B; three shots per pair of clays in Game C (nindb.net).
- **Hit test (new mechanic)**: in the original the screen flashes the targets white for one frame and the gun senses the light. Ours: a plain pointer-over-target test at the click (memory for the original's method).
- **Miss (new mechanic)**: out of shots with a target still up means it escapes; the companion laughs (nindb.net, Wikipedia).

**Resources and scoring** (Game A and B, per target, nindb.net)
- **Points, rounds 1-5 (points counter)**: slow 500, medium 1,000, fast 1,500.
- **Points, rounds 6-10 (points counter)**: 800 / 1,600 / 2,400.
- **Points, round 11 and later (points counter)**: 1,000 / 2,000 / 3,000.
- **Clay points (points counter)** (Game C): 1,000 rounds 1-5; 1,500 rounds 6-10; 2,000 from round 11 (nindb.net).
- **Perfect bonus (level bonus)** (no missed target in the round): 10,000 rounds 1-10; 15,000 rounds 11-15; 20,000 rounds 16-20; 30,000 from round 21 (nindb.net).
- **Pass line (new mechanic)** (targets to hit out of 10): 6 for rounds 1-10; 7 for 11-12; 8 for 13-14; 9 for 15-19; 10 from round 20 (nindb.net).
- **Life rule (new mechanic)**: none; falling under the pass line is game over (Wikipedia, nindb.net).
- **High score**: kept for the session (Wikipedia).

**World rules**
- **Round (new mechanic)**: 10 targets, then a result check, then the next round (Wikipedia).
- **Milestone message (new mechanic)**: a short cheer after round 10 and every 10 rounds (nindb.net).
- **Kill screen (new mechanic)**: finishing round 99 in Game A leads to a "round 0" where the targets behave erratically and progress stops (Wikipedia).
- **Second player (local multiplayer)** (Game A): a second person with a controller steers the target while the first shoots (Wikipedia).

**Saving and UI**
- **HUD (score display)**: round number, score, high score, remaining shots, a row of ten target marks that fill as you hit, and a marked pass line (nindb.net for the pass line; layout memory).
- **Sound (new mechanic)**: gun shot, quack, wing flap, the companion's laugh, a short jingle on a cleared round, a different one on game over (memory).

## 3. Themes and features

- Tone: cheerful, tiny, quick-fire; a calm field that turns tense as speeds rise.
- Modes: one target at a time (A); two at a time (B); discs (C) (Wikipedia).
- No story.

## 4. Level layout and count

- One scene reused for every round; nothing scrolls. Layout as rules: a horizon band, a few trees, a grass strip where targets launch and the companion walks.
- Rounds: 99 in Game A before the kill screen (Wikipedia); the other two modes: count not looked up (memory: also 99).
- A round is 10 targets; time about 30-60 seconds (memory).
- Progression gates: pass line rising as listed in section 2; speed step every five rounds.
- Run length: until you miss the pass line; a good run is 20-30 rounds (memory).

**Units in play order** (the original's own units; sources in section 10). The unit is the round; every round uses the same open field at the edge of a wood, so the rows are bands of rounds:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Rounds 1-5 (open field, one screen) | 10 targets per round | about 1 minute per round, 5-6 minutes for the band (memory) | the slow, medium and fast tiers at their base points; pass line 6 of 10 |
| 2 | Rounds 6-10 (same field) | 10 targets per round | about 5 minutes (memory) | faster flight, points 800 / 1,600 / 2,400; first milestone cheer after round 10 |
| 3 | Rounds 11-14 (same field) | 10 targets per round | about 4 minutes (memory) | top points 1,000 / 2,000 / 3,000; pass line 7, then 8; perfect bonus 15,000 |
| 4 | Rounds 15-19 (same field) | 10 targets per round | about 5 minutes (memory) | pass line 9; faster again; perfect bonus 20,000 from round 16 |
| 5 | Rounds 20-99 (same field) | 10 targets per round | 1-2 hours to reach round 99 (memory) | pass line 10: every target must fall; perfect bonus 30,000 from round 21 |
| 6 | Round "0" after 99 (Game A only) | 10 targets | under 1 minute (memory) | erratic targets; no further progress |

Game B (pairs) and Game C (discs) run the same round bands with their own targets and points.

**Unit 1 for our build**: rounds 1-5 of the one-target mode on one open-field screen, 50 targets, about 5-6 minutes.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Slow targets (first tier) | Launch from grass; wander in arcs; bounce off edges; flee upward after a few seconds; die in one hit; 500 / 800 / 1,000 by round band | **Night bat** [`bat`]: small furry flyer, dark tint |
| E2 | Medium targets | Same, faster; 1,000 / 1,600 / 2,000 | **Saucer scout** [`tiny_ufo`]: small flying saucer |
| E3 | Fast targets | Same, fastest, sharper turns; 1,500 / 2,400 / 3,000 | **Ember sprite** [`fire_sprite`]: small flying flame |
| E4 | Clay discs (Game C) | Launched in pairs away from the player; straight arc, shrinking; die in one hit; 1,000 / 1,500 / 2,000 | **Spin discs**: new model, flat glowing discs |
| E5 | The companion dog | Walks in at round start; sniffs, jumps into the grass to flush targets; after the shots, pops up holding the hit targets or laughs at a miss; can be shot at in the arcade version only (memory) | **Marsh goat** [`goat`]: rounded barrel-bodied walker; same beats |
| E6 | Second player controlling a target (Game A) | A person steers the one target; the shooter cannot pick which | **Wild-flyer bot**: an AI that flies the target like a person would: darts, reverses near the crosshair, speed from the tier table |

Ally: the companion (E5) is a reactor only. The shooter is the player. In Game A the second player is replaced by the bot in E6; there is no other multiplayer.

## 6. Goals and achievements

- **Goal**: reach the highest round and score.
- **Win**: there is no end; a round is won by hitting at least the pass line (6 of 10 in rounds 1-10).
- **Lose**: hit fewer targets than the pass line in a round; the game ends at once.

**Unit 1 must-complete** (each one a check can tell is done):
- Hit at least 6 of 10 targets in each of rounds 1, 2, 3, 4 and 5.
- Reach round 6 (the round counter shows 6).
- Score at least 30,000 points by the end of round 5.
- See each of the three target tiers launch at least once.
- The companion shows a hit and a miss reaction at least once each.

- Achievements (our words): first hit; first perfect round; clear round 5; clear round 10; clear round 20; reach round 30; hit all 10 in a round of speed tier three; hit two targets with one shot (Game B, only if the rules allow it: memory); finish a round with no shot spent on a miss; clear a round using only first shots; score 100,000; score 500,000; score one million; hit three fast targets in a row; hit a disc pair with two shots; clear a round on the pass line exactly; fail round 1; see the companion laugh ten times; clear a round of Game B perfectly; reach the kill screen.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Duck Hunt" | The typed prompt's title |
| The ducks (black, blue, red, with the flap animation) | Night bat, saucer scout, ember sprite (section 5) |
| The dog and its laugh and its sniffing pose | Marsh goat with our own bleat sounds |
| The clay pigeons | Spin discs |
| The light-gun "Zapper" and its flash method | Mouse pointer |
| The scenery (tree, bush, grass layout), HUD frame | Our own horizon, trees and HUD |
| Title jingle and result jingles | Our own notes from `music_title`, `level_clear`, `game_over` |

Not allowed: the name; any duck or dog silhouette; the dog's laugh; the exact scenery; pasted pixel art; the original jingles; the gun's look.

## 8. Match against what we already have

Base it would run on: walking sim as a fixed level with a locked camera and a 2D overlay; the mouse cursor exists only in sandbox screens; the sandbox bow gives first-person projectile aiming only.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed shooting screen | fixed level, `cam.offset`, TV picture | 45 | Locked camera, backdrop pieces |
| M2 Mouse pointer crosshair | mouse look; cursor only in sandbox screens | 30 | Free pointer in 2D layer |
| M3 Click-to-hit test | `Mobs::pick` ray, bow arrow hit | 40 | Pointer ray vs target box |
| M4 Three shots counter | bow arrow count only | 10 | New counter and HUD |
| M5 Flight arcs and bounce | creature wander | 5 | Path code |
| M6 Three speed tiers, step every 5 rounds | creature `speed` data | 25 | Data once flyers exist |
| M7 Points by tier and round | stat counters | 25 | Data table |
| M8 Pass line | none | 5 | Rule |
| M9 Perfect bonus | none | 10 | Rule |
| M10 Round loop and difficulty | `next` chain | 15 | Endless loop |
| M11 Game over on missed pass | `game_over` sound, no rule | 10 | Rule |
| M12 Companion beats | none | 5 | New |
| M13 Clay mode | none | 5 | Disc launcher |
| M14 Two-target mode | none | 5 | Extra spawn |
| M15 Escape upward timeout | none | 5 | Rule |
| M16 HUD (round, score, hit row, shots) | one text label | 25 | 2D drawing exists |
| M17 Sound | `shoot`, `hit`, `enemy_die`, `level_clear`, `game_over`, music | 65 | Quack/laugh new |
| M18 Kill screen | none | 5 | Optional |
| M19 Session high score | `user://achievements.json` | 30 | New field |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Slow flyer | `bat`, `flyer` motion set (dragon only flyer in AI) | 30 | Target AI new |
| E2 Medium flyer | `tiny_ufo` | 30 | Same |
| E3 Fast flyer | `fire_sprite` | 30 | Same |
| E4 Clay disc | none | 5 | New model and launcher |
| E5 Companion | `goat` model, quadruped motion | 25 | Scripted beats |
| E6 Wild-flyer bot | none | 0 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Single scene reused | fixed level | 60 | Backdrop |
| F2 Mode choice A / B / C at the menu | `game.cpp _menu` (NEW GAME only) | 35 | Extra menu rows |
| F3 Rounds of 10 | none | 5 | Rule |
| F4 Main menu and loading | `game.cpp _menu` | 85 | Title only |
| F5 Achievements | `achievements.cpp` | 45 | New counters |
| F6 Pause and options | `hud.cpp pause_menu` | 85 | Reuse |
| F7 Auto-player | walking-sim bot | 5 | Aim-and-fire brain |
| F8 Round bands in play order (pass line and points step by band) | `next` chain | 10 | One table of band rules read by the round loop |

Counts: mechanics 19 + AI 6 + features 8 = 33 rows. At 80 or more: 2 of 33 (6%) (F4, F6).

## 9. To build (everything under 80)

**Code**
1. Shooting-gallery rules: 2D pointer, 3-shot counter, hit test, 10-target round, pass line, perfect bonus, rising tables, game over (lifts M2, M3, M4, M7, M8, M9, M10, M11, M16, M18, F3, F8).
2. Target flight AI with tiers, bounce, escape timer, pairs, discs (lifts M5, M6, M13, M14, M15, E1-E4).
3. Companion beats and bot flyer (lifts M12, E5, E6).
4. Menu mode rows, high score, new counters (lifts F2, F5, M19).
5. Aim-and-fire auto-player (lifts F7).

**Model / art**
- Spin discs; a grass-and-trees backdrop; a crosshair. Bat, saucer, sprite and goat exist. picture wanted: the scene at 276 x 191 with a bat and a crosshair, to check the targets stay visible.

## 10. Not verified

- Looked up: Wikipedia "Duck Hunt" (modes, 10 targets, 3 attempts, round 99 kill screen, second player steering the target, arcade variant facts not used here); nindb.net Game A, B, C pages (all points, perfect bonus, pass line, 3 shots per target or pair, speed tiers and speed step every five rounds); search summaries.
- From memory: flight timings, escape time, scenery, sounds, whether Game B/C also stop at round 99, light-gun flash method, HUD layout, typical run length, whether the dog can be shot in the home version.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: the dog's reactions (hold up kills, laugh at a miss) are the trademark behaviour; kept for a goat with a different look and sound. Also: the original has no cursor; ours does.
- Deepen pass (30 Nov 2026): one web search (search summaries only: three shots per target or pair, faster and shorter on screen each round, no measured timer found). Unit table built from the nindb.net bands already in section 2. New (memory): about 1 minute per round, band minutes, 1-2 hours to round 99, the round 0 length.
