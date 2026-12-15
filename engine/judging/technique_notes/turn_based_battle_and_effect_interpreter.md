# Turn-based battle loop, card/ability effect interpreter, cursor-only play

Target: the Deepwell deckbuilder (`library/titles/review/slay_the_spire.md` sections 7 and 9: turn loop, piles,
one effect interpreter over the building blocks, cursor play, statuses, enemy move picker with intents).

## 1. What it must do for the player
- Clear turns: my turn (draw, play cards with energy, End Turn), then each enemy acts on the intent it showed, then
  end-of-turn ticks (poison, block falls off), then my next turn.
- Every card does exactly what its text says, one visible step at a time (hit, number pops, bar drops), never all
  at once and never out of order. The same seed gives the same fight.
- Mouse only: hover a card, click it, click a target (or the stage for untargeted), right-click to cancel.

## 2. How shipped games do it (really read)
**pret/pokeemerald** (none stated) - `src/battle_main.c`, `src/battle_script_commands.c`, `data/battle_scripts_1.s`,
`src/battle_util.c`.
- The whole battle is one "current main function" pointer called once per frame: action selection -> order the
  actions -> pre-turn checks -> run actions one by one -> end-of-turn -> back to selection. Each phase sets the next.
- Turn order: item use and switching go first; the rest are sorted pairwise by move priority, then by effective
  speed (stat x stage ratio, halved/quartered by statuses and items), ties broken by a coin flip; a "go first" item
  wins on a per-turn random roll taken once at the start of the turn. Running away is put first.
- Each action is a table entry (use move, use item, switch, run, run a script, finished...). Using a move looks up
  the move's *effect id* in a table of script addresses: the effect is a **bytecode script** in assembly data.
- The interpreter: a current-instruction pointer; each frame, if no presentation is busy (a flag word that says
  "controllers still animating/printing"), it runs the one command at the pointer via a 256-entry handler table.
  Commands advance the pointer by their own length. Kinds: compute (accuracy roll, crit roll, damage, type factor),
  present (play animation, wait for it, print text, wait N frames, update a health bar), mutate state (apply HP,
  set status with a % chance), control flow (goto, jump-if byte/halfword/word/status compare, call/return on a small
  stack, end). Many effects are tiny scripts that set one byte and `goto` the shared "plain hit" script.
- Long post-move checks are a resumable state machine inside one command: a tracker index walks a fixed list of
  checks; any check that fires pushes a sub-script and returns, and the next frame resumes at the next check.
- End of turn: two more trackers walk field timers (screens, weather) then per-battler effects in turn order
  (healing, held items, damage over time, counters ticking down). Same "fire one, return, resume" pattern, so every
  tick gets its own message and animation. Then faint handling, then the turn counter, then a fresh random value.
- RNG: one global 32-bit linear congruential generator, 16-bit outputs; link battles share the seed.

**OpenXcom** (GPL-3.0) - `src/Battlescape/BattlescapeGame.cpp`, `BattleState.h`, `BattlescapeState.cpp`,
`UnitWalkBState.cpp`, `ProjectileFlyBState.cpp`.
- A queue of *battle states* (walk, turn, fly projectile, explosion, fall, psi attack). Only the front one thinks
  each timer tick (100 ms default animation interval); it pops itself when done. `popState` does the aftermath:
  spend the action's time units, reset the cursor, pick the next AI unit, start the next state.
- Ordering tools: push front (do now: a falling unit), push next (right after this one: an explosion caused by
  this shot), push back (later). A null entry means "end turn here"; if more work is queued after it, the null is
  moved to the back so the turn ends only when everything has resolved (grenades going off, terrain exploding).
- Busy = queue not empty; clicks on the map are ignored while busy. When idle on the AI side, `think` runs the AI
  for the selected unit (up to three actions per unit), then the next unit, then pushes the end-turn marker.
- Time units: every action has a cost; checks happen before committing; a reserve rule keeps enough for a chosen
  shot (AI reserves 33/40/50% of its maximum by mode). Failed checks show a warning instead of acting.
- Cursor: the current action carries a `targeting` flag. Left click: if targeting, the click becomes the target
  (or a waypoint, for guided weapons, up to a limit) and the action is queued; otherwise select/walk. Right click
  cancels targeting or aborts walking. Clicks over the HUD icons never reach the map.

**Difference**: pokeemerald is data (scripts) driving a tiny VM with presentation waits built in; OpenXcom is code
objects queued and resolved front first. For cards we want both: card effects as data steps, executed through a
queue
that supports "now / next / later" insertion and waits for presentation.

## 3. The technique in our words
```
struct Step { std::string op; Json args; int src, tgt; };     // one effect building block
struct Fight { Phase phase; std::deque<Step> q; Rng rng; Piles piles; std::vector<Fighter> f; float wait; ... };
enum Phase { START_FIGHT, TURN_START, PLAYER, PLAYER_END, ENEMY_ACT, TURN_END, WON, LOST };
```
Fixed 60 Hz step:
```
fight_step(dt):
  if wait > 0: wait -= dt; return              // presentation lock (number pop, bar slide): 0.15-0.4 s per step
  if !q.empty(): run(q.pop_front()); check_deaths(); return   // at most ONE step per tick that set wait
  switch phase:                                 // queue drained: advance the phase machine
    TURN_START: fire("turn_start"); energy=3; block=0 unless keep; draw 5; pick enemy intents (shown); -> PLAYER
    PLAYER:     wait for input (click card / End Turn) or the card bot
    PLAYER_END: fire("turn_end", player); discard hand except "keep"; burn "fleeting"; -> ENEMY_ACT(i=0)
    ENEMY_ACT:  enemy i: push its intent's steps; i++; when all done -> TURN_END
    TURN_END:   tick statuses (poison, countdowns, -1 duration) per fighter in order -> TURN_START
```
`run(step)`: a switch on `op` (`damage`, `block`, `draw`, `apply`, `gain_energy`, `add_card`, `exhaust`, `repeat`,
`if`, ...). Damage goes through one function: base + strength, x0.75 if shaky, x1.5 if target cracked, floor, minus
block. Each `run` that changes something visible sets `wait`. A `repeat` / `if` expands into new steps pushed at the
FRONT (so "hit 3 times" is three damage steps in order, with checks between). Death checks run after every step;
dead targets make later steps aimed at them fizzle (or retarget for "random enemy").

**Triggers/hooks**: statuses, powers and trinkets register `{event, filter, steps}`. `fire(event, ctx)` collects
matching hooks in a fixed order (player trinkets, player powers, then enemies left to right) and pushes their steps at
the FRONT in that order (OpenXcom's "push next"). Events: fight_start, turn_start, turn_end, card_played(type),
attacked, damaged, block_gained, status_applied, card_exhausted, card_drawn, died, hp_below_half.
Guard: a hook cannot fire from its own steps more than 16 deep; stop and log.

**Intents**: at TURN_START each enemy's move picker (data: fixed cycle, or weighted table with "not 3 in a row")
picks the move *now* using the fight RNG, then the intent icon shows the move's damage already put through the
damage function (live numbers). If statuses change before its turn, the number is recomputed for display only.

**Seeded RNG**: separate streams so one feature cannot shift another: `rng_shuffle`, `rng_ai`, `rng_cards`
(random targets, random card generation), `rng_loot`. All seeded from the run seed + floor number. Shuffle with
Fisher-Yates on `rng_shuffle` only when the draw pile is empty.

**Cursor play with `hud.cpp`**: keep the pause-menu pattern - one layout function that both draws (canvas given)
and hit-tests (canvas null), so the rects can never drift apart. Hand layout: N cards fanned along the bottom; hover =
topmost card whose rect contains the pointer (test right to left, last drawn wins), lifted 12 px. Click card:
if it needs a target, enter `targeting` (card follows pointer, line to cursor); enemy rects come from projecting their
model's box to screen each frame. Click enemy = queue `play(card, target)`; click elsewhere/right click = cancel. End
Turn button rect. Ignore all clicks while `wait > 0` or `q` is non-empty (OpenXcom's busy rule). The card bot calls
the same `play()`; it never clicks.

## 4. Numbers that make it feel right
- Deepwell (review sections 2 and 7): 3 energy, draw 5, hand limit 10, cracked +50% taken, shaky -25% dealt,
  brittle -25% block; start 80 health.
- pokeemerald runs at about 60 frames a second; after printing, a message waits a fixed frame count given in the
  script (most use one shared "long" wait, over 300 uses; its value sits in a header we did not open); speed ties
  are a 50% coin; a speed-cutting status quarters speed.
- OpenXcom: 100 ms per battle state tick by default; AI acts up to 3 times per unit before passing.
- Ours: step lock 0.25 s for hits, 0.1 s for draws, 0.4 s for an enemy wind-up; 0.6 s pause between enemies; let
  the human hold a "fast" key that sets all locks to 0.05 s.

## 5. Edge cases and pitfalls
- Re-entrancy: never resolve an effect inside another's function call; always push steps. Otherwise "on damaged:
  deal damage" recursion and order bugs appear.
- Card that kills its target mid-repeat; enemy that dies to thorns during its own attack; player dying mid-hook:
  check outcome after each step and jump to WON/LOST, clearing the queue.
- Snapshot vs live values: "damage equal to block" reads block when the step RUNS (live), not when queued. Decide per op
  and test it.
- Draw from empty piles: shuffle discard into draw; if both are empty, the draw does nothing (no infinite loop).
- RNG drift: any random call during drawing (hover, particles) must use a non-fight RNG, or saves/replays drift.
- Clicks during animation and double clicks: busy gate + one queued play at a time.
- `main.cpp` only forwards mouse buttons while paused, in a bag or on the title (review section 8): the fight
  screen needs its own route to `hud_click`, and the pointer passed to `hud_draw` for hover.

## 6. How it sits in Ore Engine
- New `engine/game/fight.cpp/.h`: `Fight` (phases, queue, piles, fighters, hooks, RNG streams) as a pure rule object;
  `Game::physics` calls `fight.step(1/60)` when the record's base is the card game. Interpolated drawing reads
  `Fight` state only (bar values eased toward the real number at 90 Hz).
- Card, status, trinket and enemy move data as JSON beside `creatures.json` (ops + args), read once.
- `hud.cpp`: `fight_ui(g, cv, at)` in the draw-and-hit-test style of the pause menu; `hud_click` routes to it.
- Creature models stand on a fixed stage; `motion.cpp` states map: intent wind-up -> "alert", hit -> "hit", death -> "die".
- `happened()` events for streamer reactions and achievements: fight_won, big_hit, card_played.

## 7. Test idea
`--sim fight <seed> <script> <out.json>` in a new block of `sim.cpp`:
1. Determinism: two runs with seed 7 and the auto card bot produce byte-identical logs of steps; seed 8 differs.
2. Order: a test card "hit 2 x3" on an enemy with 5 health and 0 block logs exactly 3 damage steps, the death after the
   3rd, and no step after the death aimed at it.
3. Hooks: a power "when a card is played gain 1 block" plus 3 cards played = 3 block steps, each right after its card.
4. Status maths: 6 damage into a cracked target = 9; from a shaky attacker = 4 (floor 4.5); recomputed intent shows it.
5. Cursor: simulated clicks (card rect, then enemy rect) queue one play; a click while busy changes nothing; right
   click in targeting returns the card to hand with energy unchanged.
PASS = all five; JSON records step logs and the expected vs actual numbers.
