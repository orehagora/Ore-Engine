# Breakdown: Mortal Kombat (1992 arcade; single player vs AI, two-player notes)

Facts came from the Wikipedia article on the 1992 game and a web search summary (tcrf.net, arcade-history, TV Tropes and a retrospective article appeared only as search snippets). A tcrf.net page read returned nothing usable. StrategyWiki and Giant Bomb were not tried.
Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

Two fighters face each other on a flat strip seen from the side. Each has a health bar and a dedicated block button. You walk, jump, crouch, punch, kick and block, and each fighter has a few special moves done with short stick taps. A launched opponent can be hit again in the air. When the last round is won, a finishing move can be done on the beaten fighter. First to win two rounds takes the match; the single-player run is a ladder ending in a sub-boss and a final boss. Cannot be removed: side view, hit and block, special moves, health and rounds, an opponent who reads and answers you, and the post-match finisher (the game's trademark).

## 2. Mechanics

### View and movement
- **Side view**: fixed side camera on a flat strip; both fighters turn to face each other (memory for the exact rule).
- **Walk**: forward and back on one line (memory for speeds).
- **Jump**: straight, forward or back; arc fixed once started (memory).
- **Crouch**: hold down; different attacks come out and different ones hit you (memory).

### Attacks and defence
- **Controls**: 8-way stick, 2 punch and 2 kick buttons (high and low) plus a block button (Wikipedia).
- **Normal attacks**: range depends on the gap; standing, crouching and jumping versions (memory).
- **Shared moves**: leg sweep and a launching uppercut that deals heavy damage (Wikipedia).
- **Juggling**: a launched opponent can be hit again while helpless (Wikipedia).
- **Block**: reduces damage but a little still gets through; the blocker slides back very little so counters are easy (Wikipedia).
- **Throws**: close grab; the big sub-boss cannot be thrown (Wikipedia). Throw damage (memory).
- **Special moves**: mostly a stick tap or two plus a button, few circular motions (Wikipedia). Fireball, teleport, spear, flying kick, spin classes (memory per fighter).
- **Projectiles**: travel along the floor or the air; one at a time (memory).
- **Hit reaction**: hit-stun, block-stun and knockback lengths per move (memory).
- **Finisher**: after the last round the winner gets a short window to enter a stage-specific input for a unique ending move per fighter (Wikipedia); window length (memory).
- **Sub-boss extras**: extra arms, much bigger health, cannot be thrown (Wikipedia for throws, memory for the rest).

### Round and match flow
- **Match**: best of three rounds; first to two wins (Wikipedia).
- **Round timer**: counts down; at zero more health wins (Wikipedia). Starting value 99 (memory).
- **Health**: one drainable bar; does not refill between endurance opponents; timer resets for each new opponent (Wikipedia).
- **Second player**: can join mid-game and fight the current player; winner continues alone (Wikipedia).
- **Endurance matches**: after the first fights, three matches each against two opponents back to back (Wikipedia).
- **Bonus stage "break test"**: between certain matches (every third, per a search summary) fill a meter by tapping buttons to break a stack of material: wood, stone, steel, then ruby and diamond (last two two-player only) (Wikipedia). Harder material gives more points.
- **CPU difficulty**: a later arcade revision improved the AI; the AI can read your inputs and answer faster than a person; it sometimes blocks a sweep standing, which players cannot (search summaries from tcrf and TV Tropes).
- **Secret opponent**: a hidden palette-swap fighter appears on one stage when special conditions are met (Wikipedia); the exact conditions are not copied here.
- **Score**: points per hit and bonuses (memory).

### UI
- Two health bars, round-win marks, timer, names, score (memory).
- Fighter select screen; ladder screen between fights (memory).
- Continue countdown (memory).

## 3. Themes and features

- Roster: 7 playable fighters; 3 CPU-only (a sub-boss, a final boss and the hidden one) (Wikipedia).
- Setting: a tournament on a sorcerer's island, grim, bloody, martial-arts-movie tone; digitised actor sprites.
- Modes: single-player ladder; two-player versus; drop-in challenger.
- Ports differ in how bloody they are (Wikipedia); we pick one tone, a darker comic fantasy without gore.
- 7 stage locations (Wikipedia).

## 4. Level layout and count

- 7 arenas, each one flat strip about two screens wide (memory) with a painted background and some background activity.
- Rules: flat floor, solid ends, no pits, no height changes.
- Progression (Wikipedia): face each of the 7 fighters in turn; a mirror match against your own fighter; three endurance matches of two opponents each; the sub-boss; the final boss. A search summary adds a break-test bonus stage every third match.
- A run: about 15 matches and 3-5 bonus stages (count from memory); 10-20 minutes.
- Gates: only winning (or a continue).

## 5. Everything with AI

The AI is the opponent in every fight. Every fighter shares one rule set (approach, attack, answer, block, special at range); fighters differ in move list. Described behaviour: reads the player's inputs and reacts fast; sometimes blocks a sweep standing; later revisions tuned it harder (search summaries). Health, damage and speeds per fighter not found (memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Ninja with a thrown spear that pulls you in | Spear tossed along the floor; on a hit the target is dragged to the thrower and uppercut; teleport-style move; mid speed (memory). | **Hook-scorpion** [`scorpion`]: low armoured scorpion; "tail hook" pulls you in. |
| A2 | Ninja in blue with ice shots | Freeze projectile that holds the target in place; slide kick; ground freeze (memory). | **Frost drifter** [`ice_elemental`]: floating faceted ice figure; "chill orb" freezes for a moment. |
| A3 | Lightning god | Teleport near the target; flying shoulder shove; low lightning bolt (memory). | **Storm lamp** [`fire_sprite`, retinted white-blue]: floating flame sprite; zaps and blinks. |
| A4 | Actor-hero with a split-kick | Fast green fireball; low and high punches; split-stance low hit; flash kick (memory). | **Showboat imp** [`imp`]: pot-headed imp; flashy kicks and a green spit. |
| A5 | Street thug with a knife | Thrown blade; rolling ball attack; close-range chokes (memory). | **Knife goblin** [`goblin`, red-brown]: goblin with a throwing knife and a tumble roll. |
| A6 | Soldier who punches through | Fireball low and high; flying kick; heavy punches (memory). | **Plate marcher** [`knight_enemy`]: dark knight; slow heavy swings and a thrown plate. |
| A7 | Veteran in white (a rival of the first) | Mirror of the fireball and teleport style with a sword-less moveset (memory). | **Pale warden** [`wraith`]: tall hooded floating figure; same moves, own names. |
| A8 | Mirror match | The AI uses the same fighter you chose, same moves (Wikipedia). | **Shadow double**: the player's own model, darkened, same move list (reuse). |
| A9 | Four-armed sub-boss | Cannot be thrown; much larger health; heavy punches that cause big knockback; stomp (Wikipedia for throw immunity, rest memory). | **Quarry giant** [`stone_golem`]: huge four-armed stone figure (needs new arms); same rules. |
| A10 | Final sorcerer boss | Transforms into other fighters during the fight and uses their moves; fireballs and a skull-throw (memory). | **Mask-changer** [`haunted_armour`]: empty plate armour with a floating cape; borrows shapes of the roster. |
| A11 | Hidden palette-swap fighter | Appears on one stage on special conditions (Wikipedia); invisible spawn, acid spit, speed bursts (memory). | **Moss lizard** [`snake`]: coiled serpent; hidden ladder entrance. |
| A12 | Endurance pairs | Two opponents in a row, no refill between, timer resets per opponent (Wikipedia). | Ladder rule only. |
| A13 | Opponent AI director | Same rules for all fighters; reacts fast; sometimes blocks sweeps standing; harder revisions raise aggression (search summaries). | **Rule table** (new code): reaction rules plus an aggression setting. |
| A14 | Second human joining | Fills a slot mid-game and fights the current player (Wikipedia). | AI bot takes the second slot: attacks, blocks, specials at range, throws when close, aims to win a match like any CPU fighter. |

Count: 14 AI things.

## 6. Goals and achievements

Goal: win every match on the ladder to finish; lose by losing the match without continuing.

Achievement kinds:
1. Win a first round.
2. Win a first match.
3. Win a round without being hit.
4. Win with a sliver of health left.
5. Win a round by time-out.
6. Land a first special move.
7. Land a juggle chain of four hits.
8. Block ten hits in one match.
9. Use the launching uppercut.
10. Throw an opponent.
11. Beat the mirror match.
12. Finish an endurance round with full health left on one opponent.
13. Break the first stack in the bonus stage.
14. Break the hardest stack in the bonus stage.
15. Beat the sub-boss.
16. Beat the final boss.
17. Find the hidden opponent.
18. Finish a run without a continue.
19. Win a match using only punches.
20. Win with every fighter.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and dragon logo, "Kombat" spelling | New name such as "Cinder Tournament" (record) |
| All ten fighters, names, looks, moves by name | Section 5 replacements with our names (record `creatures`) |
| The finishing-move system and its gore, its name | A "closing flourish" with no gore, own name and own inputs |
| Island, tournament story, endings, bios | Original short framing |
| Stage list and backdrops | 7 original backdrops (style only) |
| Bonus-stage "test" and materials list | A smash-the-stack bonus with own materials |
| Music, announcer voice, "Fight!" text, HUD look | Our own |
| Digitised-actor look | Our PS1-style models |

Not-allowed list for a building agent:
- fighter and move names, stories, bios;
- stage backdrops, logo, announcer lines, music;
- gore and finisher inputs as in the original;
- the secret opponent's unlock recipe.

## 8. Match against what we already have

Base: neither base. The block sandbox has creature combat and AI but is first person; the walking sim has a side-lock camera but no combat (WHAT_WE_HAVE 0, 1, 2).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side view | `cam.offset` to side, `mover.lock` (untested) | 45 | Use it; add pair follow |
| M2 One-lane move, auto facing | `mover.lock` | 30 | Add facing rule |
| M3 Walk | `game.cpp _move` | 65 | Speed data only |
| M4 Jump | 1 m jump exists | 40 | Fixed arc, no air control |
| M5 Crouch | none | 0 | New state |
| M6 Four attack buttons and block button | one mine button | 10 | New action map |
| M7 Hit and hurt boxes | creature box and reach check | 10 | Per-frame boxes |
| M8 Block | armour only | 5 | Held block with chip |
| M9 Throws | none | 0 | Grab state |
| M10 Uppercut launch and juggle | creature knockback 5 m/s | 15 | Launch state, air hits |
| M11 Special moves by tap input | none, no input history | 0 | Short input buffer |
| M12 Projectiles | creature bolts 16 m/s (hurt player only) | 40 | Bolts that hurt both |
| M13 Hit reaction | creature flinch | 35 | Per-move stun |
| M14 Health bars | sandbox bars, boss bar | 40 | Two bars top |
| M15 Round timer | none | 5 | Countdown on HUD |
| M16 Rounds and match | death and wake | 10 | Round counter |
| M17 Endurance (no refill) | none | 5 | Carry health |
| M18 Finisher | none | 0 | Post-match window |
| M19 Bonus stack-break | `breaks_blocks`, props | 15 | Tap-meter mini game |
| M20 Score | stats | 5 | Counter |
| M21 Join mid-game | none | 0 | Bot takes a slot |
| M22 Pause | pause menu | 80 | As is |
| M23 Continue | CONTINUE | 25 | Countdown |
| M24 60-step timing | 60 steps a second | 90 | Frame counts |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Hook-scorpion | `scorpion`, `climb` | 25 | Pull move new |
| A2 Frost drifter | `ice_elemental` (flyer) | 25 | Freeze new |
| A3 Storm lamp | `fire_sprite`, `teleport` | 35 | Teleport exists |
| A4 Showboat imp | `imp` | 25 | Moves new |
| A5 Knife goblin | `goblin`, ranged bolts | 25 | Roll new |
| A6 Plate marcher | `knight_enemy` | 25 | Moves new |
| A7 Pale warden | `wraith` | 25 | Moves new |
| A8 Shadow double | player kit actors | 20 | Same move list |
| A9 Quarry giant | `stone_golem`, `slam` boss | 30 | Four arms new |
| A10 Mask-changer | `haunted_armour`, `teleport` | 30 | Shape swap new |
| A11 Moss lizard | `snake` (static) | 15 | Hidden entry |
| A12 Endurance pairs | none | 5 | Ladder rule |
| A13 Rule table | `_think`, `_attacks` | 20 | Reaction tables |
| A14 Second-slot bot | sandbox bot (not for lanes) | 5 | New bot |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Ladder of about 15 fights | `next` chain | 20 | Chain of records |
| F2 Fighter select | none | 10 | Select screen |
| F3 Seven flat arenas | fixed levels, level pieces | 45 | Flat boxes with backdrops |
| F4 Bonus stages | fixed level plus props | 15 | Timed targets |
| F5 Two-player versus | one input only | 0 | Two key maps |
| F6 Picture fit | 276 x 191 | 80 | Side view fits |
| F7 Sound | swing, hit light/heavy, block, hurt, game_over | 70 | Reuse; music needed |
| F8 Achievements | data lists | 50 | New counters |
| F9 Auto-player | none for lane duels | 5 | New bot |
| F10 Combat clips | none | 0 | New clip set |

Counts: mechanics 24 + AI 14 + features 10 = 48 rows. At 80 or more: 3 of 48 (6%): M22, M24, F6.

## 9. To build (everything under 80)

### Code
1. Fighting core: lane, facing, crouch, buttons, hit and hurt boxes, block, throws, hit-stun, launch and juggle: lifts M1-M10, M13, A1-A11.
2. Tap-input specials and projectiles for both sides: M11, M12.
3. Rounds, timer, bars, endurance, score, continue: M14-M17, M20, M23.
4. Opponent rule table with aggression setting: A13, then A1-A12.
5. Finisher window (own flourish), bonus stack-break, ladder, select, versus: M18, M19, F1, F2, F4, F5.
6. Bot for lane duels: F9, A14, M21.

### Model / art
- Combat clip set for humanoid models (idle, walk, jump, crouch, punch, kick, block, hit, launch, fall, win): F10.
- Seven backdrops; stack-break props; four-armed giant (new model: four-armed stone figure).
- picture wanted: fight screen mock with two bars and timer at 276 x 191.
- Original music and shouts.

## 10. Not verified

- Looked up: Wikipedia (roster 7 + 3, ladder order, endurance, best of three, block and juggle notes, break-test materials, arena count, versions); web search summaries from tcrf.net, TV Tropes, arcade-history and a retrospective (AI notes, later AI revision, bonus every third match).
- A tcrf.net page read held text aimed at AI agents (money, files, shutdown); ignored.
- Still from memory: round timer value 99, health size, damage, speeds, special-move inputs and effects per fighter, throw damage, finisher window, score, stage width, continue length, exact bonus-stage count, the secret opponent's moves.
- Flag for the owner: the finisher is the game's trademark; kept as a gore-free flourish, own name, to decide.
- Scores from WHAT_WE_HAVE only; `mover.lock` untested.
