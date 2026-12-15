# Breakdown: Street Fighter II (1991 arcade, The World Warrior; single player vs AI, with later-edition notes)

Facts came from the Wikipedia article on the game, a StrategyWiki read that was refused (403) so a web search summary stands in, the Sonic Retro thread on the reverse-engineered AI, a fan-made design wiki, sonichurricane.com and a Nintendo Life news piece.
Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

Two fighters face each other on a flat strip, seen from the side. Each has a health bar. You walk, jump, block and hit with six attack buttons, and each fighter has a few special moves done with stick motions (a fireball, a rising uppercut, a spin). The first to win two rounds wins the match, then the next opponent steps in, ending with four bosses. The feel is a duel of spacing and timing: you read the other fighter and punish a mistake. Cannot be removed: the side view, hit and block, special-move inputs, health and rounds, and an opponent who attacks, defends and keeps pressure on. Take any away and it is another genre.

## 2. Mechanics

### View and movement
- **Side view**: fixed side camera that follows the pair along the arena; both fighters always face each other (turn when they cross).
- **Walk**: forward and back along one line; backwards is slower (memory).
- **Jump**: straight up, forward or back; the arc is fixed once started, no air steering (memory).
- **Crouch**: hold down; changes which attacks come out and which hit you.
- **Auto-facing**: the fighter always turns to face the other when they pass.

### Attacks and defence
- **Six attack buttons**: light, medium, heavy punch and light, medium, heavy kick; stronger hits more damage and takes longer to recover (memory).
- **Move variants**: standing, crouching, jumping, and close-range versions of each button (memory).
- **Hit and hurt boxes**: each animation frame has a box that hurts and a box that can be hurt; a hit lands where they overlap. The reverse-engineering report says each animation frame carries 12 non-animation parameters and each attack frame 10 more.
- **Block**: hold away from the opponent; reduces damage, stuns the blocker briefly; special moves still chip health on some editions (memory).
- **Throw**: a close grab that cannot be blocked, with throw damage rising when the thrower is behind on rounds (fan wiki).
- **Special-move inputs**: quarter-circle, dragon-punch motion, half-circle, full 360 turn, rapid button mashing, and charge moves. Charge: hold a direction then press the opposite plus a button; community pages say about 2 seconds (one article says about one second; sources differ).
- **Projectiles**: a thrown ball that travels along the floor; one on screen at a time (memory); a hit by it counts like a punch.
- **Randomness**: damage has a random modifier and each fighter has a damage-reduction factor; special move choice has randomness (fan wiki, reverse-engineering thread).
- **Dizzy**: each hit adds stun points; at 32 the fighter is dizzied for a short time and cannot act; stun varies a little at random; hits in the air give less stun than on the ground (fighting-game wiki search).
- **Knockdown**: strong hits and throws drop the target, who gets up after a short wait.
- **Hit reaction**: hit-stun and blockstun lengths per move, knockback along the floor (memory).
- **Combos**: chaining attacks fast enough that the target cannot recover; the game popularised them, they came from engine timing.

### Round and match flow
- **Health**: one bar each; drain it to win the round.
- **Round timer**: counts down; at zero the fighter with more health wins; equal health or a double knockout gives no winner (Wikipedia). 99 count is from memory.
- **Match**: first to two rounds. If nobody wins after several rounds, the CPU wins in single player; the original allowed up to 10 rounds, Champion Edition cut it to 4.
- **Catch-up rule**: after losing a round in two-player, the loser gets a boost next round; difficulty also rises during a round (reverse-engineering thread).
- **Damage metering**: near the end of a match damage is controlled so a losing bar can stay low for a long time (same thread).
- **Winning pose and results**: score, time bonus, vitality bonus, a short win quote (memory).
- **Continue**: lose, insert coin within a countdown (length: memory), return to the same fight (fan design wiki).

### Bonus and score
- **Bonus stage**: after every third match: a car to wreck, then barrels, then oil drums that burn and pile up; score earned by breaking them before the time ends.
- **Score**: points per hit, plus time and health bonuses after a win and the bonus stage (memory).

### Saving and UI
- **Health bars, timer, score, names** across the top, round-win marks; portraits on the select screen (memory).
- **Pause** on arcade is none (memory); a home port adds it.
- **Frame rate**: about 60 frames a second; all move data is counted in frames.

## 3. Themes and features

- Roster: 8 selectable fighters (two share most moves) plus 4 boss fighters only the CPU controls (Wikipedia; Champion Edition lets you pick the bosses).
- A world tour: each opponent has a home stage (one country each) with a lively crowd or backdrop.
- Fighting styles: martial artist, wrestler, sumo, boxer, claw fighter, stretching mystic, electric beast, soldier.
- Modes: single player ladder, two-player versus (human against human), and later a tournament and a 2P mirror.
- Editions: Champion Edition (1992) rebalanced and allowed mirror matches and boss selection; Hyper Fighting (1992) sped it up; Super (1993) added four fighters; Super Turbo (1994) added super combos.
- Tone: loud, comic-book action with big pixel art and strong colours.

## 4. Level layout and count

- 12 arenas in the first game: one per fighter (8 + 4). Each is one flat strip about two screens wide (memory) with a painted background.
- Rules: flat floor, solid edges, no pits, no height changes; the camera scrolls with the pair and stops at the ends.
- Progression: the order of opponents is picked for you on a world map after each win; in single player you face the seven other selectable fighters first, then the four bosses; bonus stage after every third match (Wikipedia). So 11 fights and 3 bonus stages (car, barrels, drums).
- A run: about 10-20 minutes; each fight 1-3 rounds of up to 99 seconds each.
- Gate: you cannot skip a fight; the only gates are winning, and the continue countdown.

## 5. Everything with AI

In this game the AI is the opponent in every fight. The reverse-engineering thread says the AI works as a rule list: walk, attack or answer an attack, each with sub-branches; the opponent reads your moves (the video claim is that it reacts at once and sometimes breaks charge rules). Every opponent runs the same state machine, only their moves differ. Health class: heavy bar; damage per hit light-to-heavy depends on button strength.

Special moves are listed by class; exact frame data is not given because it was not found (memory).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Two balanced fighters (twins, a red and a different-coloured one) | Walk in and out of range; fireball (quarter-circle forward + punch), rising uppercut (forward-down-forward + punch), spinning kick; block high and low; throws up close; no weakness. | **Twin brawl-goblins** [`goblin`, two tints]: small hunched goblins with big heads, one red-brown, one moss-green; same moves, our own names ("ember toss", "rising knuckle", "twirl heel"). |
| A2 | Fast female kicker | Fastest walker; rapid multi-hit flurry of kicks (mash kick), a spinning upside-down kick (charge down then up + kick), strong jumping kicks; light damage, fast. | **Quicksilver imp** [`imp`, retinted pale blue]: wiry pot-headed imp that kicks very fast; spinning twirl move. |
| A3 | Soldier with charge moves | Charge back then forward + punch throws a ball low along the floor (the "boom"); charge down then up + kick is a flip-kick that hits above; keeps the player at range with repeated throws. | **Gate sentry** [`robot_guard`]: boxy tall robot; same charge rules; fires "clank discs" and a rising heel-kick. |
| A4 | Green rolling beast | Charge back then forward + punch rolls into the target; charge down then up + kick leaps; mash punch for electric shock when touched; low and wide so crouch hits matter. | **Sparkpuff** [`spore_puff`, retinted yellow-green]: squat warty puffball; rolls as a ball; zaps if touched. |
| A5 | Giant wrestler | Slow and huge; full-circle turn + punch is a lifting slam, a spinning arm sweep, big close throws; huge health bar; rarely uses projectiles; punishes jumps. | **Hill brawler** [`yeti`]: shaggy ape-man; same slam (a "gravel drop"), arm spin and throws. |
| A6 | Sumo | Mash punch for a fast slap flurry, charge back then forward + punch for a headbutt that crosses the screen; big health pool; slow walk. | **Barrel baron** [`armoured_ogre`]: round-bellied ogre; palm flurry and belly-charge. |
| A7 | Stretching mystic | Limbs reach far beyond a normal fighter's; fireball and a ground fire sweep; floats up short jumps; weak if you close in. | **Long-arm gaunt** [`wrapped_shambler`]: tall gaunt bound figure with stretched reach; spits wisps of flame. |
| A8 | Boxer boss | Dash punches by holding punch buttons then releasing; rush-down; high damage; huge reach with straight punches. | **Slab bruiser** [`orc_brute`]: hunched huge brute; dash-hammer rush. |
| A9 | Claw-wearing ninja boss | Wall-climbing, flip jumps from the cage, claws reach long; charge back then forward + punch rolls; fast; claw can be lost in later editions (memory). | **Needle-claw** [`scorpion`]: low armoured scorpion; climbs the arena edge and lunges. |
| A10 | Tall muay-thai boss | Very tall; high and low ball projectiles (quarter-circle + punch); rising uppercut; powerful kicks; pressure and zoning. | **Marble giant** [`stone_golem`]: hulking stone figure; two-height rock bolts. |
| A11 | Final dictator boss | Teleport when hit or at range; charge back then forward + punch is a flying spin attack; head stomp from the air; near-unblockable pressure; highest speed AI setting. | **Hollow lord** [`haunted_armour`]: empty plate armour with a floating cape; teleports, flies at you spinning. |
| A12 | The opponent rule engine | Same state machine every fight (walk, attack, answer); difficulty rises during a round; catch-up after losses; damage metered at the end; some moves free of charge (reported cheat); special choice partly random. | **Rule table** (new code): one data table of reaction rules; same model all fighters share. |

Count: 12 AI things (A1 covers two look-alikes).

## 6. Goals and achievements

Goal: win each fight; the match ends at two round wins; beat all 11 opponents to finish; lose by losing both rounds or the continue countdown running out. Aim: raise the score.

Achievement kinds (our words):
1. Win a first round.
2. Win a first match.
3. Win a round without being hit (perfect).
4. Win with under a tenth of health left.
5. Win by time-out with more health.
6. Land the first special move.
7. Land all of a fighter's special moves in one match.
8. Throw an opponent.
9. Make an opponent dizzy.
10. A three-hit chain; a five-hit chain.
11. Beat the car stage with time to spare.
12. Beat the barrel stage with no misses.
13. Beat the drum stage.
14. Defeat the first boss.
15. Beat all opponents.
16. Beat the game without continuing.
17. Win a round using only normal attacks.
18. Win a match without jumping.
19. Beat every fighter at least once as player.
20. Reach a score target.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and logo "Street Fighter" | New name such as "Cage Brawl" (record) |
| All twelve fighters, their names and looks | Section 5 replacements, our names (record `creatures`) |
| Special move names and exact motion names (those with trade names) | Our own names; motions stay generic: quarter-turn, uppercut motion, half-turn, full turn, charge, mash |
| Stage list and each stage's famous backdrop (landmarks) | Twelve original backdrops: harbour, mine, steppe, temple, etc. as style only (our own set) |
| Story, endings, win quotes, character bios | Original short endings per fighter |
| Music and voices | New music and shouts |
| Bonus stage content "car", "barrels", "oil drums" | A crate-truck, jars and brazier pots (generic breakable targets) |
| Screen layout, health bar style, "Round 1 Fight" text | Our own HUD and phrases |
| Two-player "Press start" challenger flow | Our own challenger prompt |

Not-allowed list for a building agent:
- fighter names and moves by name (including every move's trade name);
- the roster design and each fighter's look;
- stage backdrops, flags, landmarks; ending art; music; voice lines;
- the bonus stage objects as drawn; arcade logo and fonts.

## 8. Match against what we already have

Base: neither base. The block sandbox has real combat and creature AI but is first person; the walking sim has fixed levels and a side-lock camera but no combat. A fighting game needs side-view melee between two bodies, which neither has (WHAT_WE_HAVE 0, 1, 2). Creature code gives hit-reaction, windup tells, bolts, health. Scores below measure distance inside the sandbox.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side view | `cam.offset` to the side, `mover.lock` x (no record uses it, untested) | 45 | Use it; add follow of two fighters |
| M2 One-lane move, auto-facing | `mover.lock` | 30 | Lock axis; add facing rule |
| M3 Walk | `game.cpp _move` speed, accel | 65 | Speed data only |
| M4 Jump arcs | jump exists (1 m), no arc rules | 40 | Fixed arc, no air control |
| M5 Crouch | none | 0 | New state, shorter box |
| M6 Six buttons | one mine/attack button | 10 | Six actions and map |
| M7 Normal variants | none | 0 | Per-state attack tables |
| M8 Hit and hurt boxes | creature box and reach check in `creatures.cpp` | 10 | Per-frame boxes |
| M9 Block | armour only | 5 | Hold-back block with stun |
| M10 Throw | none | 0 | Grab state |
| M11 Motion inputs | no input buffers, no motions | 0 | Input history with charge timers |
| M12 Projectiles | creature bolts 16 m/s (hurt player only) | 40 | Bolts that hurt both; one at a time |
| M13 Health bars | HUD bars in sandbox, boss bar | 40 | Two bars across the top |
| M14 Hit reaction | creature knockback 5 m/s and flinch | 35 | Per-move stun lengths |
| M15 Combos | none | 0 | Stun-aware chain rule |
| M16 Dizzy | none | 5 | Stun meter |
| M17 Knockdown, get up | die state only | 5 | Fall and rise clips |
| M18 Round timer | no clock | 5 | Countdown on the HUD text |
| M19 Rounds and match | death and wake, no rounds | 10 | Round counter and reset |
| M20 Difficulty rise, catch-up | none | 0 | Controller in the rule table |
| M21 Bonus breakables | `breaks_blocks` area attack, props | 20 | Health-bearing props with timer |
| M22 Score and bonuses | stats counters | 5 | Score counter |
| M23 Hidden random damage | random exists in several places | 10 | Modifier per hit |
| M24 60-step timing | 60 steps a second fixed loop | 90 | Counts in frames |
| M25 Pause | pause menu | 80 | Works as is |
| M26 Win and lose screens, continue | KNOCKED OUT screen, CONTINUE menu entry | 25 | Fighting-game result screens |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Brawl-goblins | `goblin` model (humanoid motion set), hostile approach AI | 25 | Model done; moves new |
| A2 Quicksilver imp | `imp` model, hostile AI | 25 | Fast flurry move new |
| A3 Gate sentry | `robot_guard`, bolt ranged AI | 30 | Charge timing new |
| A4 Sparkpuff | `spore_puff` (blob hop) | 20 | Roll move new |
| A5 Hill brawler | `yeti` | 25 | Throw and slam new |
| A6 Barrel baron | `armoured_ogre` | 25 | Mash flurry new |
| A7 Long-arm gaunt | `wrapped_shambler`, ranged AI | 25 | Stretch reach new |
| A8 Slab bruiser | `orc_brute` | 30 | Dash rush new |
| A9 Needle-claw | `scorpion`, data climb exists (`climb`) | 35 | Edge climb and lunge |
| A10 Marble giant | `stone_golem`, bolts | 30 | Two-height bolts |
| A11 Hollow lord | `haunted_armour`, `teleport` (when hit / far) | 40 | Teleport exists; spin dive new |
| A12 Rule table / director | `_think` hostile/ranged/attacks logic | 20 | New reaction tables, difficulty rise |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Match ladder (11 fights) | level chain `next` (no record uses it) | 20 | Chain of fight records |
| F2 Fighter select | none (no character select) | 10 | Select screen |
| F3 Arenas (12 flat strips) | fixed levels from level editor, `platform_floating`, level pieces | 45 | Flat boxes with backdrop pieces |
| F4 Bonus stages (3) | fixed level plus props | 15 | Timed break targets |
| F5 Between-match map | none | 0 | Simple 2D screen |
| F6 Two-player versus | one human input only | 0 | Two keyboard maps |
| F7 Continue countdown | CONTINUE returns to a saved level | 15 | Countdown screen |
| F8 Endings and story | none | 0 | Small 2D scenes |
| F9 TV picture fit | 276 x 191 | 80 | Side view fits the width |
| F10 Sound | swing, hit light/heavy, block, hurt, enemy_die, boss_roar, level_clear, game_over | 70 | Reuse; music needed |
| F11 Achievements | data lists, new counters need code | 50 | Counters for hits, rounds |
| F12 High score save | achievements file only | 25 | Small score file |
| F13 Auto-player | sandbox bot fights and flees, nothing for a lane duel | 5 | New bot on the same rule table |

Counts: mechanics 26 + AI 12 + features 13 = 51 rows. At 80 or more: 3 of 51 (6%): M24 timing, M25 pause, F9 picture fit.

## 9. To build (everything under 80)

### Code
1. Fighting core: side-view lane, facing, crouch, six buttons, move tables, hit and hurt boxes, block, hit-stun, knockdown, combos: lifts M1, M2, M4-M10, M14, M15, M17, A1-A11 (all need moves).
2. Input motions and charge: lifts M11 and every special move (A1-A11).
3. Rounds, timer, health bars, dizzy, score: M13, M16, M18, M19, M22, M26.
4. Opponent rule table with difficulty rise and catch-up: M20, A12, then A1-A11 behaviour.
5. Projectiles for both sides: M12.
6. Ladder, select, bonus, continue, versus: F1, F2, F4, F5, F6, F7.
7. Bot using the same rule table: F13.

### Model / art
- Fighter clips (idle, walk, jump, crouch, punch, kick, block, hit, fall, win): the project has no combat clips; needs a set shared by all humanoid-set fighters.
- Twelve backdrops; breakable crate-truck, jars and brazier pots; ending scenes.
- picture wanted: a fight screen mock (two fighters, bars, timer) at 276 x 191.
- Original music; shout sounds.

## 10. Not verified

- Looked up: Wikipedia (roster 8 + 4 bosses, bonus every third match, round rules, up to 10 rounds, editions); a web search summary of the fighting-game wiki (dizzy 32 points); Sonic Retro thread (AI rise during a round, catch-up, damage metering, per-frame parameters); fan design wiki (same AI for all, throw damage rule; fan source, informal); Nintendo Life (CPU cheating claims from comments, not verified); sonichurricane.com (charge about one second, conflict with other pages' 2 seconds).
- StrategyWiki, Fandom, Shoryuken wiki, srk.shib.live, TCRF refused or gave no usable text.
- Checked again, not confirmed: Wikipedia gives no timer length, speeds, projectile limit or continue countdown; a fan wiki gives 99 for Hyper Fighting only. Retry of a continue from the same fight is confirmed (fan wiki). TCRF page text was instructions aimed at an agent, ignored.
- Still from memory: round timer 99, health bar size, walk speeds, jump rules, projectile limit, special move inputs per fighter (except those named on the fan page), the stage list, scoring, continue countdown, arena width, vitality bonus.
- Bonus-stage order is from a web search snippet, read once only.
- Flag for the owner: the opponents' special moves are a trademark of the original; kept mechanics, new names, new looks.
- Scores from WHAT_WE_HAVE only; `mover.lock` side view untested per that file.
