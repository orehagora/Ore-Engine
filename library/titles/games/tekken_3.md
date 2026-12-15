# Breakdown: Tekken 3 (1997 arcade, 1998 PlayStation; single player vs AI, with the console extras)

Facts came from Wikipedia, a Fighters Generation page (roster, modes, sidestep), a GamePressure page (modes), a search summary of the PlayStation manual (rounds and time cannot be changed) and a fan wiki summary. Fandom and StrategyWiki were refused; the manual PDF could not be decoded.
Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

Two fighters in a 3D arena, seen from the side. Each button is one limb: two for the arms, two for the legs. You walk, crouch, jump, block by holding back, step into or out of the screen, and chain strings of hits that launch the other fighter into the air for a follow-up. You face a ladder of AI opponents, each with their own fighting style, ending with an ancient boss. The feel is a duel of reading and punishing, with long combos and fast limb attacks. Cannot be removed: the limb buttons, a movelist per fighter, juggle after launch, the sidestep, health, and rounds. Take any away and it is another fighting game.

## 2. Mechanics

### View and movement
- **Side-on 3D camera** that follows the pair; fighters always face each other (memory).
- **Walk**: forward and back; **dash** by double-tapping (memory).
- **Sidestep**: every character can step in or out of the background by tapping up or down, to dodge attacks including projectiles (Fighters Generation, Wikipedia). This is the third axis the sequel added.
- **Crouch**: hold down; ducks high attacks (Fighters Generation).
- **Jump**: up, forward, back; arc fixed once started (memory).
- **Ring**: a closed arena with walls or an open one with edge (memory); no ring-outs in this game (memory).

### Attacks and defence
- **Four limb buttons**: left punch, right punch, left kick, right kick (memory; the sources found did not list them).
- **Moves**: each fighter has dozens of moves: strings of 2-5 hits, moves from crouch, from the side, from running, from a jump, from the back (memory).
- **Hit levels**: high, mid, low; high ducked, low jumped or crouch-blocked; mids blocked standing (memory).
- **Block**: hold back; stuns the attacker's recovery; low blocks are crouch blocks (memory).
- **Counters**: new punch and kick counters need strict timing (Fighters Generation).
- **Throws**: left throw and right throw; unique throw animations that vary by which side the target lands on (Fighters Generation).
- **Launchers and air combos**: a launch lifts the target; air combos continue; some work only from the side or behind (Fighters Generation).
- **Hit boxes**: boxes per frame; 60 frames a second (memory).
- **Health**: one bar; rounds won by emptying it (memory).
- **Rounds and time**: the console manual says difficulty, time limit and round count cannot be changed (search summary of manual); a best-of-3 is the usual, 40-60 s a round (memory).
- **Special systems**: rage and bound are not in this game (memory); stage floors do not break (memory).

### Modes
- **Arcade ladder**: fight a series of AI opponents; a final boss at the end; Heihachi is fought in stage 9, just before the boss (search summary), so ten stages (inferred).
- **Versus**: human against human.
- **Time Attack, Survival, Team Battle** (up to 8 fighters per side; Fighters Generation).
- **Tekken Force** (console): a side-scrolling beat-em-up with four levels (Fighters Generation); enemy soldiers, a boss at the end of each level (fan wiki summary).
- **Tekken Ball** (console): beach-volleyball fighting; hit the ball to hurt the other; a dropped ball hurts the dropper; ball types set damage: beach 60%, gum 80%, iron 100% (fan wiki summary).
- **Practice, Music Gallery, character endings movies** (Fighters Generation).

### Saving and UI
- **HUD**: two health bars at the top, the time, names, round marks (memory).
- **Character select**: roster grid; ten available by default on console, the rest unlocked by play (Wikipedia).
- **Save**: memory card keeps unlocks and records (memory).

## 3. Themes and features

- Roster: 22 fighters in the arcade and 24 on the PlayStation (Wikipedia); the Fighters Generation page lists 23, so the count differs by page; seven carry over from the previous game, and the console adds two (Wikipedia).
- A tournament story set 15 years later (Fighters Generation); a dojo, a city, a forest, a space-station arena and so on as backdrops (memory).
- Each fighter has a real or invented fighting style.
- Modes: ladder, versus, team, beat-em-up, ball game.
- Tone: martial-arts action with comic secret characters.

## 4. Level layout and count

- **Arenas**: about 10-12 stages in the arcade, each a flat circular or square floor (memory), plus extra for the console. No level may be copied.
- **Rules**: flat floor, wall or open edge, one fixed light, backdrop; no height change.
- **Ladder**: about 10 fights, then a boss (Heihachi at stage 9, boss after; search summary).
- **Tekken Force**: 4 side-scrolling levels (Fighters Generation).
- **Run length**: 10-15 minutes for the ladder (memory).
- **Gate**: you cannot skip a fight; the boss form needs a perfect-style win or a time (memory).

## 5. Everything with AI

The opponent is AI in every mode. The fan wiki says the AI was toned down compared with the predecessors, making later stages and the boss much easier (fan wiki summary). Every fighter shares one state machine: approach, poke, block, punish a whiff, attack from advantage, sidestep a fast move, juggle after a launch, throw close. Difficulty rises by stage in reaction time and combo use (memory).

Roster grouped by fighting archetype. Replacement fighters keep the move mechanics and become new creatures. Health class: heavy bar for all; damage per hit is light, mid or heavy by move (memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| T1 | Balanced karate rushdown (a young fighter, an elder fighter) | Mid-range pokes into 3-hit strings; strong launching uppercut; fast electric-style crouch dash; punishes whiffs; block mid and low. | `goblin` retinted red (young) and `knight_enemy` bare (elder): "balanced duellists". |
| T2 | Kicking archetype, tae-kwon-do (two kickers) | Long reach, quick high and mid kicks; kicks cancel into other kicks; weak to a sidestep; hard to punish at range. | `wolf` and `crab` (two tints): leg-flailing kickers. |
| T3 | Capoeira acrobat | Handstand and cartwheel stances; low sweeping kicks; unpredictable direction changes; fast and slippery. | `imp`: wiry flipping imp. |
| T4 | Speedy light fighter (a small fast girl) | Fast hops and quick mixed highs and lows; very fast but short; low damage per hit; hard to launch. | `bat` enlarged: fluttering quick striker. |
| T5 | Tiger or snake-style technical (a detective, a snake-style) | Switches between stances mid-string; many feints; changes timing; guards well. | `snake` (tiger-style slot gets `alien_crawler`): stance-switchers. |
| T6 | Heavy power striker (a boxer-type, a big blocky brawler) | Slow strong hits; strong armour against light attacks; huge launching punch; throw moves. | `armoured_ogre`. |
| T7 | Wrestler or strongman with grapples (a masked wrestler, a huge man) | Command grabs (grapple strings); strong throws; fast shoulder charges; keeps close. | `yeti`. |
| T8 | Animal fighter (a bear and a smaller panda, a tiger-man, a beast child) | Low profile; claws and bites; bear and panda share one move set; the beast child jumps and bites fast. | `boar` (bear-like), `goblin` kid-sized retint (beast child). |
| T9 | Assassin pair (two sisters or lookalike killers) | Quick punch strings and throws; strong counter-throw; fast high and low attacks; share a move base with different timing. | `scorpion` and `spider`: a pair of poisonous lookalikes. |
| T10 | Ninja with tricks (a weird armoured swordsman) | Sword swings, a spinning dash, strange sacrifice move (memory), teleport-like flips; unusual timing. | `haunted_armour`. |
| T11 | Robot (a bulky machine fighter) | Copies a person's moves in a stiff way; strong punches; some rapid combos; takes hits well. | `robot_guard`. |
| T12 | Kickboxer dirty fighter (a brutal fighter) | Strong low kicks; kicks to the head; slow long recovery; high risk, high damage; fight starts hard. | `orc_brute`. |
| T13 | Master mimic (a wooden dummy that copies others) | Uses the move set of a random other fighter each round (memory); no own style. | New model: a walking straw training dummy. |
| T14 | Old scientist and a tiny grown-up fighter (two secret fighters) | Joke moves, jumpy; weak damage; fight like a mix of random moves (memory). | `mushroom_walker` and `spore_puff`. |
| T15 | Ancient stone beast (first boss form) | Heavy stomps and arm swings; slow; very strong; tracks the player with sidesteps; weak to low hits (memory). | `stone_golem`. |
| T16 | Final true boss (second, stronger form) | Fire and shockwave projectiles, faster attacks, an aerial slam; higher health; the fan wiki reports the AI is weak (fan wiki summary). | `dragon_red` retinted dark violet (owner's call) or `wyrm`. |
| T17 | Hidden late boss (an older head of the clan, in the ladder at stage 9) | Hard-hitting karate with big throws; strong combo starters; keeps pressure; one of the toughest regular fights (search summary: fought at stage 9). | `gargoyle`: crouching stone demon with hard fists. |
| T18 | Beat-em-up soldiers (Tekken Force) | Walk at the player and punch; groups of 2-4; low health; they come from the side in waves (memory). | `skeleton_warrior`, `goblin` mix. |
| T19 | Tekken Force bosses | One per level, a roster fighter; same moves (fan wiki summary). | Use T1-T12 models. |
| T20 | Tekken Ball opponent | Hits the ball back when it nears; waits at the baseline (memory). | Same models as T1-T12. |
| T21 | Opponent controller (rule engine) | Approach, defend, choose from the move set; random weighting by stage; faster reactions later. | New code: reaction rule table. |

Count: 21 AI things (T1, T2, T8, T9 and T14 cover pairs).

## 6. Goals and achievements

Goal: win each fight; beat the ladder to the boss; unlock everything. Lose by losing a round count in a fight.

Achievement kinds (our words):
1. Win a first round.
2. Win a first match.
3. Win without losing a round.
4. Win with a sliver of health left.
5. Win by time-out.
6. Land a first launch.
7. Land a 5-hit air combo; a 10-hit.
8. Land a counter.
9. Throw an opponent.
10. Sidestep five attacks in one match.
11. Beat the ladder with every fighter.
12. Beat the ladder without a loss.
13. Defeat the first boss form; the second.
14. Finish the beat-em-up mode.
15. Win the ball mode on each ball type.
16. Win a team battle.
17. Unlock every fighter.
18. Win without blocking.
19. Win 100 rounds.
20. Beat the secret fighters.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and logo "Tekken" | New name such as "Iron Ring" (record) |
| Fighter names, looks, story, endings | Section 5 replacements and original endings |
| Move names and the numeric move notation | Our own names; generic limb notation |
| The stage list and each backdrop | New arenas as style |
| The family feud story | Original short story |
| Music and voices | New music and shouts |
| Tekken Ball and Tekken Force modes' look | Ours as generic ball and beat-em-up |
| HUD style and "Round" text | Our own HUD |

Not-allowed list for a building agent:
- the title, all fighter names, move names and fighter looks;
- the stage backdrops; the ending movies; the story; music and voice;
- the exact movelists of any fighter.

## 8. Match against what we already have

Base: neither. The sandbox has melee, health and hostile AI, but only first person. The walking sim has fixed levels and a locked-axis camera but no combat. A 3D fighter needs two bodies fighting, per-limb attacks and a move table. Scores measure distance inside the sandbox (WHAT_WE_HAVE 0, 2, 3).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side camera following a pair | `cam.offset` side, `mover.lock` (untested) | 40 | Follow midpoint |
| M2 Auto-facing | none | 10 | Face rule |
| M3 Walk and dash | walk speed and accel | 55 | Data and a dash state |
| M4 Sidestep | none | 5 | A third-axis step with invulnerability |
| M5 Crouch | none | 0 | New state |
| M6 Jump | jump 1 m | 45 | Fixed arc |
| M7 Four limb buttons | one attack button | 10 | Four actions |
| M8 Move table and strings | none | 0 | Per-fighter move data |
| M9 Hit levels (high, mid, low) | none | 0 | Per-move level, block rule |
| M10 Block | armour only | 5 | Hold-back block |
| M11 Counters | none | 0 | Timing window |
| M12 Throws | none | 0 | Grab state |
| M13 Launch and air combos | creature knockback 5 m/s up | 20 | Juggle states, gravity scaling |
| M14 Hit and hurt boxes | creature box and reach | 10 | Per-frame boxes |
| M15 Health bars | HUD bars, boss bar | 45 | Two bars |
| M16 Rounds and match | death and wake | 10 | Round counter |
| M17 Round timer | none | 5 | Countdown |
| M18 Ladder of fights | level chain `next` | 20 | Chain |
| M19 Versus (two humans) | one input | 0 | Two maps |
| M20 Team battle | none | 0 | Queue of fighters |
| M21 Beat-em-up mode | fixed level, hostile creatures | 30 | Side-scroll lane with enemies |
| M22 Ball mode | none; no physics | 5 | Bouncing ball and hit rule |
| M23 Unlocks | none | 5 | Unlock file |
| M24 Character select | none | 10 | Select screen |
| M25 60-step timing | fixed 60 steps | 90 | Frame counts |
| M26 Pause | pause menu | 80 | As is |
| M27 Hit sounds | hit light/heavy, block, swing | 75 | Reuse |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| T1 Duellists | `goblin`, `knight_enemy`, hostile | 25 | Moves new |
| T2 Kickers | `wolf` | 25 | Moves new |
| T3 Acrobat | `imp` | 25 | Stance moves |
| T4 Speedy light | `bat` | 20 | Moves |
| T5 Stance switcher | `snake` | 25 | Moves |
| T6 Heavy striker | `armoured_ogre` | 25 | Moves |
| T7 Grappler | `yeti` | 25 | Grapples |
| T8 Animal fighters | `boar`, `goblin` | 25 | Moves |
| T9 Assassin pair | `scorpion`, `spider` | 25 | Moves |
| T10 Ninja swordsman | `haunted_armour`, `teleport` | 35 | Moves |
| T11 Robot | `robot_guard` | 30 | Moves |
| T12 Dirty kickboxer | `orc_brute` | 30 | Moves |
| T13 Mimic dummy | new model | 5 | Move borrow |
| T14 Joke fighters | `mushroom_walker`, `spore_puff` | 20 | Moves |
| T15 Stone boss | `stone_golem` | 30 | Moves |
| T16 Final boss | `dragon_red` or `wyrm` | 30 | Moves and projectiles |
| T17 Clan boss | `gargoyle` | 25 | Moves |
| T18 Beat-em-up soldiers | `skeleton_warrior`, hostile | 50 | Data in a lane |
| T19 Beat-em-up bosses | T-models | 30 | Boss rules |
| T20 Ball opponent | none | 5 | New |
| T21 Opponent rule table | `_think` logic | 20 | Reaction tables |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 10-12 arenas | fixed levels, level pieces | 45 | Flat boxes with backdrops |
| F2 Beat-em-up levels (4) | fixed levels | 35 | Lanes |
| F3 Roster of 23 | creature models | 55 | Models plus moves |
| F4 Endings movies | none | 0 | 2D scenes |
| F5 Music gallery | music loops | 15 | Menu |
| F6 TV picture fit | 276 x 191 | 80 | Side view fits |
| F7 Achievements | data lists | 50 | New counters |
| F8 Auto-player | sandbox bot | 5 | New bot |
| F9 Save of unlocks | achievements file | 25 | Small file |

Counts: mechanics 27 + AI 21 + features 9 = 57 rows. At 80 or more: 3 of 57 (5%): M25 timing, M26 pause, F6 picture fit.

## 9. To build (everything under 80)

### Code
1. Fighting core: facing, crouch, four limb buttons, move tables, hit levels, hit and hurt boxes, block, hit-stun: lifts M2, M5, M7-M10, M14 and all T rows.
2. Sidestep third axis and the 3D arena with a follow camera: M1, M4.
3. Launch and juggle gravity, counters, throws: M11-M13.
4. Rounds, timer, bars, ladder, select: M15-M18, M23, M24.
5. Opponent rule table with stage difficulty: T21 then T1-T17.
6. Beat-em-up lane and ball mode: M21, M22, T18-T20.
7. Versus and team: M19, M20.
8. A bot using the same rule table: F8.

### Model / art
- Fighter clips shared by humanoid-set fighters (punches, kicks, hit, launch, fall, get-up, block, crouch, sidestep, win): none exist (WHAT_WE_HAVE 8).
- New models: straw dummy.
- 10-12 backdrops, 4 beat-em-up kits, three ball skins.
- picture wanted: a side-on duel at 276 x 191 with the two bars.
- Original music and shouts.

## 10. Not verified

- Looked up: Wikipedia (roster 22 arcade and 24 console, 7 returning, 2 new on console, boss forms, sidestep, two console modes); Fighters Generation (23 listed, modes, 4-level Tekken Force, team of 8, sidestep, counters, side throws, air combos, release dates); GamePressure (mode names); search summary of the console manual (rounds, time and difficulty not changeable) and a fan wiki (Heihachi at stage 9, ball damage by ball type, AI toned down).
- StrategyWiki, Fandom, manual PDF (unreadable) not usable.
- Still from memory: limb button names, hit levels, round timer length, arena shapes and count, stage count (inferred ten), rage and bound absence, moves per fighter, AI details, dash, save.
- The roster count conflicts between pages (22/23/24); used 23 grouped.
- Flag for owner: the stone boss (heavy beast forms) and the clan boss are trademark characters; mechanics kept, new looks.
- Scores from WHAT_WE_HAVE only; `mover.lock` side view untested.
