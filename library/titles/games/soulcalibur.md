# Breakdown: Soulcalibur (1998 arcade, 1999 Dreamcast; first game; one player against an AI opponent)

Facts came from Wikipedia (dates, roster, console modes), the English Dreamcast manual full text on archive.org (controls, modes, options, win rules, guard impact, run, throws, soul charge, mission battle), a Hackernoon review (8 arcade stages, mode details, unlocks) and search summaries (Inferno at stage 8, Edge Master). Fandom, StrategyWiki, Sega Retro (blocked by a bot wall) were not usable.
Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

Two weapon fighters on a raised stage, seen in 3D. Three attack buttons (horizontal swing, vertical swing, kick) and a guard button; you walk in eight directions, step round attacks, block, push the other fighter's weapon away with a timed guard, throw, and chain strings. A fighter can lose a round by being knocked off the stage, not only by losing health. You climb a ladder of AI fighters to a final boss. Cannot be removed: the ring-out edge, the three attack buttons plus guard, the 8-way movement, a movelist per fighter, and weapon reach that differs by fighter. Take any away and it is another fighting game.

## 2. Mechanics

### View and movement
- **3D arena camera**: follows the pair, fighters face each other (memory).
- **8-way run**: the fighter moves in eight directions; running at the opponent gives a dash that can knock attacks aside, and some moves exist only from a run (manual).
- **Rolls and side circles**: used to dodge (manual).
- **Air control**: the airborne fighter chooses a landing direction to avoid a ring-out or to extend a juggle (manual).
- **Jump and crouch**: up and down inputs; arc fixed (memory).

### Attacks and defence
- **Three attacks**: horizontal (X on the pad), vertical (Y), kick (B) (manual).
- **Guard**: its own button (manual); an option "neutral guard" exists (manual).
- **Throws**: guard plus attack; side and back throws by position; a few special throws; a throw escape breaks an incoming throw (manual).
- **Guard impact**: an input just before the hit knocks the attack away; both freeze briefly and the defender moves first; the attacker cannot attack or guard for a moment, but can answer with a guard impact of their own (manual).
- **Soul charge**: three buttons together start a green glow where attacks act like counters; guard cancels it; a golden glow follows in which certain moves cannot be blocked (manual).
- **Critical edge**: all three attack buttons with the right input (Hackernoon; not in the manual).
- **Ring-out**: leaving the stage loses the round; only an enemy can put you out (search summary); two fighters have a special move that can put them out themselves (search summary).
- **Win rules**: empty the opponent's bar, have more life when time runs out, or ring them out; equal life on time-up counts as a win for both; if both reach the win count together a sudden-death round follows, in Arcade and Time Attack only (manual).
- **Options**: difficulty, fight count (rounds per match), life-bar size for 1P and versus, round time, character change on continue, quick select, command display, help messages (manual). Default values (memory): best of 3 rounds, about 40 s a round.
- **Health**: one bar per fighter; damage by move (memory). **Hit boxes**: weapon swings with reach per weapon (memory). **Frame rate**: 60 frames a second (memory).

### Modes (manual lists nine: versus, arcade, team battle, time attack, survival, mission battle, museum, practice, options)
- **Arcade**: eight fights (Hackernoon); the final boss appears at stage 8 (search summary); a rival fight starts the stage before the last (Hackernoon).
- **Versus**: two humans.
- **Team battle**: one or two players, mini-tournament, up to eight fighters a side (Hackernoon).
- **Time attack**: best of 3 at a medium difficulty with a time limit (Hackernoon).
- **Survival**: one life against endless opponents; an extra survival with one-hit-point fighters is unlocked (Hackernoon).
- **Mission battle**: a map of missions; points buy art cards; new missions, costumes, fighters and stages unlock (manual, Hackernoon).
- **Edge master** (console): a role-playing story mode for the first ten fighters, where finding hidden weapons unlocks more (search summary; not in the manual).
- **Museum**: art, sound, movies, unlocked by play; **battle theatre**: computer against computer (manual).
- **Practice** (manual).

### Saving and UI
- **HUD**: two life bars, time, round marks (memory). **Save**: unlocks and records on the memory card (memory).

## 3. Themes and features

- A roster of 19 fighters on the console: nine from the earlier game plus ten new (Wikipedia, which counts the later phone port the same). The three-way split is: 10 available at once, others unlocked (memory).
- Weapon-based fantasy duels in many lands: a sunny harbour, a castle, a desert, a snowfield, a ruined temple, a floating stage (kinds only, memory).
- Tone: epic, serious, with dramatic art and swinging blades.
- Modes: ladder, versus, team, survival, missions, museum, role-playing story.
- Everything unlockable: costumes, stages, fighters, art, movies.

## 4. Level layout and count

- **Stage style**: each arena is a floor with an open edge (a ring-out line) of a different shape (square, round, narrow, with a wall on one side); no height changes during the fight (memory). Count is not found; assume 10-12 (memory) plus unlocked ones. No stage may be copied.
- **Rules**: a floor the fighters can be knocked off; a few stages have a wall edge that blocks ring-outs on that side (memory).
- **Ladder**: 8 fights, the last against a boss (Hackernoon, search summary). The rival fight is the seventh.
- **Gate**: the boss form and hidden fighters unlock from mission battle and from clearing the ladder (manual, Hackernoon).
- **Run length**: 8 fights at about 1-2 minutes: 10-15 minutes (memory).

## 5. Everything with AI

The opponent is always AI in single-player. One controller drives every fighter: approach at mid-range, poke with fast moves, guard, use a guard impact on a predictable move, throw when the player turtles, push toward the edge when it can ring out, punish after a whiffed swing, use soul charge when it has the lead (memory for all rules; the manual gives the moves, not the AI). Difficulty rises with the stage and the difficulty option in reaction time and impact use (memory). Fighters are grouped by weapon pattern; each keeps the movement and move mechanics, and becomes a new creature.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| S1 | Sword-and-shield fighter (a young woman) | Balanced; fast horizontals, shield-bash; strong guard; mid reach. | `goblin` retinted green: "small shield scrapper". |
| S2 | Long staff fighter (a young man) | Longest reach; sweeping low and high swings; slow recovery on whiffs; strong at range. | `skeleton_warrior`: tall bone-limbed pole fighter. |
| S3 | Katana swordsman | Fast mid-range slashes; strong run-in attacks; low health pool, high damage per hit (memory). | `knight_enemy` with a thin blade tint. |
| S4 | Tonfa or twin-rod fighter (a young woman) | Very fast short strings; mixes highs and lows; weak against guard impact; short reach. | `imp`. |
| S5 | Heavy axe giant | Slow, huge swings; armoured against light hits; throws; very high damage. | `armoured_ogre`. |
| S6 | Two-hand giant axe or hammer (second heavy) | Slow wide arcs; strong ring-out knockback; weak against a sidestep. | `orc_brute`. |
| S7 | Ninja with a short sword | Fast, close, low strikes; many multi-hit kicks; hard to hit when moving. | `bat` enlarged: swoop striker. |
| S8 | Strange twisted acrobat with bladed hand guards | Odd positions, crawl and flip stances; confusing angles; fragile (memory). | `spider`: low skittering fighter. |
| S9 | Oriental-style swordsman with a curved long blade | Wide sweeping slashes; strong run attacks; fast recovery. | `wolf` carrying a blade tint: lean sprinter. |
| S10 | Whip-sword woman | Long reach, whip arcs; wide coverage; weak close range. | `snake`: long lashing fighter. |
| S11 | Nunchaku or chain fighter | Chain swings; spins; hits from odd angles; fast. | `wraith`: tall drifting chain-bearer. |
| S12 | Dual-wielder (twin swords) | Alternating quick strikes; two hit strings; weak guard. | `crab`: twin-claw fighter. |
| S13 | Rival fight at stage 7 | Faster controller settings; uses guard impact more often. | `stone_golem`. |
| S14 | Final boss (a burning blade-body, Inferno, stage 8) | Several weapon forms; wide swings; fire and teleport; strong armour; very high damage; beats ring-out by teleporting. | `dragon_red` retinted dark teal (owner's call): a flying serpent with a spear tail. |
| S15 | Hidden second form of the boss | Faster string chains; invulnerable in run; same mechanics as S14. | `wyrm`. |
| S16 | Unlockable extra fighters (copies of other fighters' move sets) | Use another fighter's moves. | Same models as S1-S12, different tints. |
| S17 | Mission Battle opponents | Fighters with a fixed rule (one hit points, limited time, armed with a weaker weapon). | S1-S12 models. |
| S18 | Opponent controller | Rule engine: approach, poke, guard, impact, throw, ring-out push. | New code: reaction table. |

Count: 18 AI things (S16 and S17 cover repeats).

## 6. Goals and achievements

Goal: win each fight; clear the 8-stage ladder; unlock everything. Lose a fight by losing the set round count.

Achievement kinds (our words):
1. Win a first round.
2. Win a first fight.
3. Win by a ring-out.
4. Win by time-out.
5. Win without losing a round.
6. Win with a sliver of life.
7. Land a first guard impact.
8. Throw an opponent; break a throw.
9. Win while in a charged state.
10. Beat the ladder with a first fighter; with every fighter.
11. Defeat the boss; the second form.
12. Win a team battle.
13. Survive 20 opponents in survival mode.
14. Finish a mission map; buy every card.
15. Unlock a costume; a stage; a hidden fighter.
16. Clear the role-playing story mode.
17. Win a time attack.
18. Win with 100 rounds fought.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and logo "Soulcalibur" and the sword and its twin | New name such as "Edgebound Arena" (record); a nameless "the blade" |
| Fighter names, looks, weapons, histories, endings | Section 5 replacements; short original stories |
| Move names, button letters, "guard impact", "soul charge", "critical edge" | Our names: "turn-aside", "charge", "finisher" |
| Each stage backdrop | New arenas as style only |
| The story of the blade, the boss and the rival | Original short tale |
| Music, voices and shouts | New music and shouts |
| Edge master hidden-weapon list | Our own unlock list |
| Art cards and museum items | New 2D art cards |

Not-allowed list for a building agent:
- title, all fighter names, move names, weapon names and fighter looks;
- stage backdrops, ending movies, story, music and voice;
- the movelist of any fighter and the art card list.

## 8. Match against what we already have

Base: neither. The sandbox has melee, health and hostile AI, but only first person, one swing kind and no blocking (WHAT_WE_HAVE 0, 2, 3). The walking sim has fixed levels and a side camera but no combat. A 3D duel needs two bodies, per-limb attacks, guard, edge falls and a move table. Scores measure distance inside the sandbox.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 3D arena camera on a pair | `cam.offset`, third-person follow | 40 | Follow the midpoint |
| M2 Auto-facing | none | 10 | Face rule |
| M3 8-way run, roll, side circle | walk speed 4.3 m/s; no dash | 25 | Add run, roll and circle states |
| M4 Three attack buttons | one attack button | 10 | Three actions |
| M5 Guard button | armour only | 5 | Held guard |
| M6 Guard impact | none | 0 | Timed counter window |
| M7 Throws and escape | none | 0 | Grab state |
| M8 Ring-out | fall out of world resets you | 15 | Edge kill and round end |
| M9 Rounds, fight count, round time | none | 10 | Round counter and timer |
| M10 Draw and sudden death | none | 5 | Round rule |
| M11 Soul charge | none | 0 | State with data |
| M12 Critical finisher | none | 0 | Super move |
| M13 Air control and juggle | creature knockback 5 m/s up | 15 | Juggle gravity |
| M14 Life bars and bar size option | HUD bars, boss bar | 45 | Two bars |
| M15 Arcade 8-stage ladder | level chain `next` | 20 | Chain of fights |
| M16 Team battle (8 a side) | none | 0 | Queue of fighters |
| M17 Survival | none | 15 | Endless queue |
| M18 Time attack | none | 5 | Timer and record |
| M19 Mission battle | none | 5 | Missions list |
| M20 Museum and unlocks | none | 5 | Unlock file |
| M21 Pause and options | pause menu | 80 | As is |
| M22 Hit and swing sounds | hit light/heavy, block, swing | 75 | Reuse |
| M23 60-step timing | fixed 60 steps | 90 | Frame counts |
| M24 Versus (two humans) | one input | 0 | Two maps |
| M25 Role-playing story mode | none | 5 | Later |
| M26 Weapon reach by fighter | creature attack ranges | 20 | Per-move reach |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| S1 Sword-and-shield | `goblin`, hostile | 25 | Moves new |
| S2 Staff | `skeleton_warrior` | 25 | Moves |
| S3 Katana | `knight_enemy` | 25 | Moves |
| S4 Twin-rod | `imp` | 25 | Moves |
| S5 Heavy axe | `armoured_ogre` | 25 | Moves |
| S6 Hammer | `orc_brute` | 25 | Moves |
| S7 Ninja | `bat` | 20 | Moves |
| S8 Acrobat | `spider` | 20 | Stance moves |
| S9 Curved blade | `wolf` | 25 | Moves |
| S10 Whip-sword | `snake` | 20 | Moves |
| S11 Chain | `wraith` | 20 | Moves |
| S12 Dual blades | `crab` | 20 | Moves |
| S13 Rival | `stone_golem` | 25 | Faster controller |
| S14 Final boss | `dragon_red`; dragon code | 30 | Moves, fire, teleport |
| S15 Boss second form | `wyrm` | 25 | Phase switch |
| S16 Unlockable copies | tints | 40 | Data |
| S17 Mission opponents | S models | 20 | Rules |
| S18 Opponent rule table | `_think` logic | 20 | Reaction tables |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 10-12 edge arenas | fixed levels, level pieces | 40 | Flat boxes with backdrops |
| F2 Roster of 19 | creature models | 55 | Models plus moves |
| F3 Eight-fight ladder | level chain | 25 | Chain |
| F4 Unlocks (costumes, stages, fighters) | none | 5 | Unlock file |
| F5 Museum and art cards | none | 5 | 2D screens |
| F6 TV picture fit | 276 x 191 | 80 | Side view fits |
| F7 Achievements | data lists | 50 | New counters |
| F8 Auto-player | sandbox bot | 5 | New bot |
| F9 Music and shout set | music loops | 15 | New audio |

Counts: mechanics 26 + AI 18 + features 9 = 53 rows. At 80 or more: 3 of 53 (6%): M21 pause, M23 timing, F6 picture fit.

## 9. To build (everything under 80)

### Code
1. Fighting core: facing, run states, three attacks, guard, throws, hit boxes, hit-stun: lifts M2-M5, M7, M26 and every S row.
2. Edge falls and rounds: ring-out, round counter, timer, draw, sudden death: M8-M10.
3. Guard impact, charge and finisher states: M6, M11, M12; juggle: M13.
4. Opponent rule table with difficulty and stage scaling: S18, then S1-S15.
5. Bars, ladder, versus, team, survival, time attack: M14-M18, M24, F3.
6. Unlocks, missions, role-playing story: M19, M20, M25, F4, F5.
7. A bot using the same table: F8.

### Model / art
- Fighter clips: swings, kicks, guard, hit, launch, fall, get-up, throw, run, roll, win (none exist, WHAT_WE_HAVE 8).
- Eighteen weapon props; arenas with edges; 2D art cards.
- picture wanted: a duel on a raised stage with the edge visible, two bars, at 276 x 191.
- Original music and shouts.

## 10. Not verified

- Looked up: Wikipedia (dates, roster 9 returning plus 10 new, console modes, 8-way movement); Dreamcast manual full text on archive.org (controls, nine modes, options list, win rules, guard impact, run, throws, soul charge, mission battle, museum, nine profiled fighters); Hackernoon review (8 arcade stages, team of up to 8, time attack best of 3, survival, unlocks, critical edge); search summaries (ring-out rules, stage 8 boss, edge master).
- Fandom, StrategyWiki, Sega Retro (bot wall), speedrun.com not used.
- Still from memory: default round count and time, health, stage count and shapes, hit boxes, run speed, jump, all AI rules, save, the ten-and-nine roster split of unlocks.
- Conflict: Wikipedia says 19 on the phone port and 9 + 10 on the console; the manual profiles only 9 (plus the story's tenth). Edge Master is not in the manual; it is reported by a search summary only.
- Flag for owner: the final boss gimmick (many weapon forms and fire) is the game's trademark; mechanics kept, new look.
- Scores from WHAT_WE_HAVE only; side view with `mover.lock` untested.
