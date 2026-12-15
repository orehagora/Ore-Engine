# Boss phases and attack patterns

Sources read (licences): GensokyoClub/th06 (CC0), zeldaret/oot (none stated).
Feeds dark_souls.md section 9 code item 14 (B3, B4, B6, B9, B11, B13, mechanic 49) and the heavier sweeps in item 17.

## 1. What it must do for the player
A fight in acts: at set health shares the boss changes (moves, speed, adds, arena), with a short safe beat so
the change is seen. Big blows are announced long enough to react, then the boss is open (punish window). No same
move twice unless meant: weighted choices, cooldowns, short strings. Some bosses are hurt only at a weak point or
after a condition (stunned, landed, a sac broken); adds come and go with phases; a bottom bar shows the fight.

## 2. How shipped games do it
**Touhou: Embodiment of Scarlet Devil** (GensokyoClub/th06, CC0; 60 updates/s)
- Script interpreter (`src/EclManager.cpp`, run loop; `src/EclManager.hpp`, opcode list): each enemy owns a script
  context = current instruction, a local time counter, sub-script id, four int and four float variables, a call
  stack. Every instruction carries the tick it fires on. Each update the interpreter runs every instruction whose
  tick equals the context time, then advances time by one. A jump sets both the instruction and the time, so a
  loop is "jump back to tick 30" and a wait is just a gap in ticks. Loops count down a variable. Calls push the
  context (unless the script turned the stack off). Each instruction has a per-difficulty skip mask, so one
  script holds four difficulties. Random ints/floats go into variables, so patterns choose at run time.
  Movement instructions start an eased move over N ticks (linear, ease-out x^2 or x^4, ease-in) toward a point or
  along an angle; bullets come from pattern instructions (fan, ring, aimed or not, random spread, count and speed
  ranges) or from "fire every N ticks" so firing runs beside movement.
- Interrupts: each enemy has a table slot -> sub; the stage timeline or the script itself can request slot N, which
  saves the current context and jumps into that sub on the next run. The stage timeline uses this to cue a boss
  after dialogue, and a "wait while the boss lives" step halts the stage clock; ordinary spawns are skipped while
  a boss is present.
- Phases (`src/EnemyManager.cpp`, the life and timer callbacks, run before the script each update): the script
  sets a LIFE threshold + sub and a TIMER threshold + sub. When life drops below the life threshold, life is
  CLAMPED to the threshold (overkill never skips a phase), the phase sub starts, the timer sub resets to the death
  sub, and every non-boss enemy on screen dies (adds die with the phase). When the phase timer reaches its
  threshold, life is set to the life threshold (timing out also ends the phase), the timer sub runs, bullets clear,
  and the "captured without being hit" bonus is lost. A "skip phase" instruction does the same on demand.
  The spell-card phase cancels all bullets at start, shows a name and a countdown (threshold - timer) / 60 s, and
  cuts incoming damage to 1/7 (only a bomb used after the phase began does full / 3 damage).
- Invulnerable windows: a script flag "can take damage" (on/off at any tick; used during entrances and
  transitions), an invisible flag (no hits at all), and a death mode "keep 1 hp, become undamageable" for a final
  death animation. Damage per update is capped at 70. A hit flashes the sprite for 4 updates.
- Intensity ramps: one late-game pattern reads remaining life and maps it linearly (over 6000 life) to bullet
  speed and spawn interval, and after 7200 updates (2 min) in the phase it treats life as 0, i.e. maximum
  intensity: a soft enrage.

**Ocarina of Time first dungeon boss** (zeldaret/oot, none stated; `src/overlays/actors/ovl_Boss_Goma/
z_boss_goma.c`; 20 updates/s, ~40 units per metre)
- A state machine of action functions, each with its own setup that sets the animation, speeds and a countdown.
  Durations are random within bands: idle 20-30 updates (1-1.5 s), walking 70-110 (3.5-5.5 s), ceiling wait 30-60.
- "Patience" timer, not health, drives the macro pattern: on the floor it approaches while patience > 0 and starts
  an attack pose when within 150 units (~3.8 m); it turns toward the player only in a slice of the pose (anim
  frames ~19-30), then attacks only if the player is still within 250 units (~6 m), else goes back to walking. The
  blow lands on attack frame 10 with a quake. If the blow connected it recovers quickly; if it missed it rests
  30-60 updates (1.5-3 s): the punish window. When patience runs out it backs off, climbs the first wall it
  touches, crawls to the ceiling centre, glows red for 70 updates (3.5 s, interruptible), then lays three adds one
  after another (uninterruptible). It stays up until all three are dead, then drops with patience refilled to
  200 (10 s).
- Telegraph = a visual state (red during pose, attack and the egg-laying build-up; grey stunned; flashing on hit).
- Weak point: element 0 of its sphere set is the eye; hits only count while the eye is open and it is not laying.
  A projectile in the eye while it is active stuns it on the floor (90 updates, 40 for the weaker item), or drops it
  from the ceiling (stun 150 updates after landing). Only while stunned does sword damage reduce health; each
  hit plays a short hurt animation, keeps the remaining stun time, and gives 10 updates (0.5 s) of invulnerability.
  Health 0 starts the defeat sequence. There are no health phases at all: the loop itself is the pattern.
- Difference: th06 is data-first (a timed script per phase, phases cut by life/timer thresholds, clamp on cross);
  OOT is code-first (a hand state machine, a "can be hurt now" gate, random bands, an add wave that gates the next
  vulnerable moment). Ours should take th06's phase rules and OOT's gate/punish structure, as JSON.

## 3. The technique in our words
```
"boss": { "phases": [
  {"until": 0.66, "attacks": ["slam","volley"], "enter": {"invuln": 2.0, "roar": true}},
  {"until": 0.33, "attacks": ["slam","sweep","volley"], "speed": 1.2,
   "enter": {"invuln": 2.0, "roar": true, "adds": [["kiln_hound", 2]], "clear_bolts": true}},
  {"until": 0,    "attacks": ["sweep","leap","volley"], "speed": 1.35, "enrage_after": 120,
   "enter": {"invuln": 2.5, "adds": [["kiln_hound", 3]]}} ],
  "weak": {"part": "head", "mult": 2.0},            // optional
  "gate": "stunned" }                               // optional: hurt only while stunned/landed
"attacks": [ {"kind":"slam","weight":3,"every":4,"windup":0.9,"recover":1.5,"no_repeat":true,
              "range":[0,4],"damage":6,"parry":[0.25,0],"then":"sweep"} , ...]
```
Mob additions: `phase` (int), `invuln` (s), `recover` (s, punish window), `last_attack`, `phase_t`, `adds` (ids).
Per fixed step, inside `Mobs::_boss`:
1. `phase_t += dt`; `invuln -= dt`; cooldowns tick (as now, per kind).
2. If `recover > 0`: stand still, `recover -= dt`, return (taking x1.25 damage while here is optional).
3. If winding up: as now (`c.wind`), plus the tell (pulse scale like `_attacks`, colour, sfx at start).
4. Choose: candidates = phase attacks whose range fits and cooldown is over; drop `last_attack` if it has
   `no_repeat` and another candidate exists; if `pending.then` names one, take it (a string); otherwise weighted
   random by `weight` (seeded `rng`). Enrage: after `enrage_after` s in the last phase, windups x0.7, cooldowns x0.7.
5. After the blow lands (`_strike` or area): `recover = attack.recover`, `last_attack = kind`.
In `Mobs::hurt` for bosses (th06 order):
```
if (c.invuln > 0 || !gate_open(c)) { sfx("hit_block"); return; }   // no damage, still a reaction
dmg = min(dmg * weak_mult, cap);  float th = phase_floor(c) * max_hp;  // next threshold in hp
c.hp = max(c.hp - dmg, th);                                         // clamp: overkill never skips a phase
if (c.hp <= th && th > 0) enter_phase(c, c.phase + 1);              // invuln, cancel wind/pending, kill or
                                                                    // keep adds per data, roar, spawn new adds
```
`enter_phase` also resets `phase_t`, cooldowns (so the new move set opens fresh) and tells the stream
(`happened("boss_phase", ...)`). Adds are spawned through `Mobs::spawn` near the boss and tracked; at a
phase change `kill_adds` (th06 rule) or leave them (OOT rule) per data; a gate like "until the adds are dead"
is `"gate": "adds_dead"`. Linked weak points (B13) = a separate small mob whose death sets the gate open.

## 4. Numbers that make it feel right
- Phase change: invulnerable ~2 s (ours), adds cleared or spawned, cooldowns reset; clamp at the threshold.
- Telegraph >= 0.5 s for normal blows, ~0.9 s for heavy (our slam), 3.5 s for a set-piece (OOT egg build-up).
- Punish window after a miss: 1.5-3 s (OOT); after a hit: short (~0.5 s).
- Stun from a weak-point hit: 2-4.5 s (OOT 40/90 updates); struck from height: 7.5 s.
- Post-hit grace on the boss: 0.5 s (OOT 10 updates) so a multi-hit swing does not delete a phase.
- Random bands rather than fixed timers: idle 1-1.5 s, roam 3.5-5.5 s (OOT).
- Per-hit damage cap and a phase damage cut (th06: cap 70 per update; 1/7 during the special phase).
- Soft enrage after ~2 min in the last phase (th06: 7200 updates).
- Health-to-intensity ramp: speed or rate linear in remaining health within a phase (th06).

## 5. Edge cases and pitfalls
- Without the clamp, one burst/arrow volley skips a whole phase and its adds; clamp at the threshold first.
- A phase change must cancel the current `wind`/`pending`, or the old phase's slam lands during the invulnerable beat.
- Cooldowns keyed only by kind leak across phases; reset them on phase entry.
- `no_repeat` with a single candidate must still attack (fall back to the repeat), or the boss freezes.
- Weighted choice over an empty list (player out of every range): walk toward the player, as `_boss` does now.
- Adds count against the 12-creature cap; reserve room (`room_for`) before a phase spawns them, and spawn over a
  few steps, not 3 at once in one step (cost and pop-in).
- Save/load mid-fight: save `phase`, `hp`, `phase_t`, add ids (or respawn them); `Mobs::save/load` today keeps hp.
- Boss teleport/fly (`teleport`, dragon land_t) must still respect invuln and gates in `hurt`.
- Bolts in flight at a phase change: clear them (th06 cancels all bullets) or they kill the player in the safe beat.
- Determinism: all picks from the seeded `rng`, so `box_fight` replays the same fight.

## 6. How it sits in Ore Engine
- Extends `Mobs::_boss` (engine/game/creatures.cpp): today it walks to 3 m, ticks per-kind cooldowns, takes the
  FIRST attack in range (no weights, no phases), winds up a `slam` with a roar and fires `volley` fans. Keep its
  shape; replace the "first in range" loop with step 4's weighted pick, read attacks from the current phase, and
  share `_attacks`' tell (scale pulse) and `area`/`_strike` for the blow so sweeps and areas work for bosses too.
- `Mobs::hurt`: boss branch with invuln, gate, weak-point multiplier (needs a hit part; until then the hit height
  vs `kh` decides "head"), cap, clamp, `enter_phase`. The dragon's `air_damage` becomes one gate kind ("flying").
- `Mob` (sandbox.h): add `phase`, `invuln`, `recover`, `phase_t`, `last_attack`, `adds`; save/load them.
- Data: creatures.json kinds with `behaviour: boss` get `boss.phases`; old bosses without it run one phase with
  their `attacks` (back compatible). Health bar in `hud.cpp` shows phase ticks at the thresholds.
- Everything runs in the 60 Hz rule step; no searches, nothing on the render thread. Fog door (mechanic 49): a door
  that shuts when the boss bar appears and opens on `boss_down`, outside this note.

## 7. Test idea (`--sim box_fight` script, sim_box.cpp)
- Fight "phases": spawn a 3-phase boss with 90 hp (thresholds 60, 30), freeze its attacks (`every` huge).
  Step: hurt 45 -> hp == 60 exactly, phase == 1 (clamp, PASS if not 45); hurt 10 at once -> hp == 60 (invuln);
  after 2.1 s hurt 10 -> hp == 50. Phase 2 entry spawns 2 adds, phase 3 entry spawns 3 and (kill_adds) the 2 are dead.
- Fight "pick": 2000 picks with weights 3:1:1 and `no_repeat` on all -> no two equal kinds in a row; shares within
  +-4% of 0.6/0.2/0.2 after the no-repeat correction (measure, then fix the expected numbers once); a `then` string
  always follows its parent.
- Fight "tell": every damaging boss blow is preceded by >= its `windup` of strike mode with no damage.
- Fight "punish": after a slam misses, the boss stays still for `recover` +- 1 step.
- Fight "gate": with `gate: stunned`, sword hits do 0 until a weak-point hit stuns it; then damage counts for the
  stun time only. Same seed twice -> identical JSON (determinism).
