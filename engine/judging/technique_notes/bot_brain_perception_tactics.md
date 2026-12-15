# Bot brain: perception, cover, roles, objectives, skill (many agents)

Sources: n64decomp/perfect_dark (MIT), n64decomp/007 (no licence stated). Read only, nothing copied.
Feeds counter_strike.md rows A1-A16, A18, M48 and build item 3.

## 1. What it must do for the player
- Nine bodies that notice you fairly: they do not see behind them, take a moment to react, hear gunfire, and
  remember where you were after you duck out of sight.
- They use the map: run to hiding spots out of your line, flank, hold an angle, go for the objective.
- Difficulty you can feel: slow sloppy aim at the bottom, quick and tight at the top, never superhuman by accident.
- Ten bodies must cost little per step; no frame spikes when all of them think at once.

## 2. How shipped games do it
**Perfect Dark, multiplayer bots** (`src/game/bot.c`, `botact.c`, `botcmd.c`, `botinv.c`; MIT).
- *Round-robin sight.* Each step a bot looks at only ONE other body (an index that advances by one each step,
  wrapping). For that one it refreshes distance, "in sight" (a real line test) and the room it was in. Every body it
  currently sees gets "last seen = now". So with N bodies, each bot's view of the world is at most N steps stale,
  and the whole team does N line tests a step, not N squared.
- *Memory.* Per other body: last-seen frame, last-known room, distance. "About to attack" is true if the target is in
  sight, or (above the lowest skill) seen in the last 4 s or in the same room, or (middle and up) in a neighbouring
  room or the room it was last seen in, or a few path steps away. The lowest skills also need the target inside a
  cone (25 deg, then 90 deg) to turn to it.
- *Target choice.* Keep the current target while seen; otherwise the nearest enemy in sight (list kept sorted by
  distance); otherwise the nearest one not in sight (low skills pick the nearest regardless). Personality types veto:
  a "peace" type ignores unarmed bodies, a "coward" type refuses targets whose gun scores close to its own.
- *Reaction delay.* A shoot-delay timer counts up while the target is in sight and down while not; it resets to 0
  when the target changes. The bot may fire only when it passes a per-skill threshold AND the target is within a
  45 deg cone of its facing.
- *Aim error ("zeroing").* A zeroing timer also grows while the target is seen (shrinks when not, and shrinks while
  the bot turns fast, scaled per skill). Aim error is a slowly wandering offset added to the facing angle: a
  velocity that decays (x0.975 per tick) plus a random push, the push size between a min and max that shrink
  linearly as the zeroing timer reaches the skill's full-zero time. A fresh random seed every 20-40 s sets the push
  direction. Zeroing can never run ahead of the shoot delay. Result: first shots wide, then it settles on you.
- *Turning.* Body yaw turns toward the wanted angle at a fixed rate (about 3.5 deg a tick, ~210 deg/s), not snapped.
- *Commands and objectives.* A bot holds a command (attack, follow, protect, defend spot, hold spot, or a scenario
  goal). With no human giving orders, it picks scenario commands itself and reconsiders every 20-60 s. A "main loop"
  turns the command into one action (go fetch the token / protect the team-mate carrying it / attack the opponent
  carrying it / go defend the base); each step checks the action is still valid and drops back to the main loop if
  not. Fallbacks in order: attack target, follow a team-mate, go pick up guns and ammo. Team counts ("how many
  team-mates already do X") stop all bots doing the same thing.
- *Cheap mode.* A bot whose rooms are not on screen is flagged cheap and skips costly work (e.g. pickup tests).
- *Reload sense.* Reload when empty, or when under half a magazine and no enemy seen for 2 s.

**Perfect Dark, solo guards** (`src/game/chraction.c`, `chrai.c`, `chr.c`; MIT) and **GoldenEye 007** (same family,
`src/game/chraction.c`, `chr.c`, `chrai.c`; none stated).
- *Probabilistic sight = built-in reaction time.* Inside a 220 deg front arc and the guard's vision range (or always
  within 2 m), each tick the guard rolls 1-in-K where K = 1 + distance x 0.19 per metre, multiplied up again when you
  are more than 45 deg off its nose (about x5 at the edge of the arc), then scaled by the guard's reaction rating.
  Pass the roll AND a line test and it sees you. Near and in front: almost instant; far or at the side: seconds.
  007 skips the roll entirely if the guard saw you recently (re-acquire is instant); PD always rolls.
- *Hearing.* Each gun has a noise radius in metres that grows by a step per shot up to a max and shrinks back
  over time (both a fixed rate and a fraction of what is left). Every guard within radius x its own hearing scale
  is marked "heard target now". "Heard recently" = within 10 s. PD only tells guards already aimed at the player.
- *Alerting others.* A hit or killed guard tells others within 20 m who have a line to it ("saw a friend shot / die").
  This scan is budgeted: at most 7 bodies per tick, resuming from a saved index next tick.
- *Cover.* The level holds cover points (position, direction flags, rooms). To pick one: filter (not in use, not
  more than 1.7 m above me, room rules), sort by distance (to me / to target / random / furthest), then take the
  first one the target cannot see (a line test from the target, optionally "nearly in sight" with a 0.5 m margin).
  Mark it in use so two guards do not share it. A second picker runs "away from danger": among points within a
  min/max distance from the danger, choose the one most directly behind me as seen from the danger (dot product).
- *Flank.* Rotate my position around the target by an angle measured from the target's point of view, then sweep
  a body-sized cylinder there; if blocked, try the other side / closer.
- *Scripts.* Guard behaviour is a byte list of commands run by a small interpreter; a command returns "yield" to end
  the guard's turn. Special lists interrupt it: a "shot" list on taking damage, a "being aimed at" list chosen by a
  dodge chance that doubles each time it fails. Squadrons are just id lists for group commands.

## 3. The technique in our words
```
struct Seen { float last_t=-1e9, dist; glm::vec3 last_pos; bool now=false; };   // per other body
struct Brain { int team, skill, role; int scan=0; int target=-1;
  float react=0, zero=0, aim_v=0, aim_off=0, reseed_t=0, cmd_t=0;
  std::vector<Seen> seen; int cover=-1; Goal goal; };
struct Noise { glm::vec3 at; float radius; int who; float t; };     // pushed by shots, steps, blasts
struct Spot  { glm::vec3 p; float yaw; uint8_t flags; int used_by=-1; }; // hiding spot from level data
```
Per 60 Hz step, for each brain (order: perceive, decide, act):
1. **Scan one** body `scan = (scan+1)%N`: distance, then if in front arc (220 deg) and range, a roll
   `rng() % K == 0` with K as above (skip the roll if seen in the last 2 s), then one ray. Set `seen[i]`.
2. **Hear**: for each Noise this step (few), every brain within `radius * hear_scale` sets `last_pos = at`,
   `last_t = now` for the source (heard, not seen: no aim, just a place to go and look).
3. **Pick target** (keep if seen, else nearest seen enemy, else nearest remembered within 10 s).
4. **Timers**: `react += dt` if target seen else `react = max(0, react-dt)`; reset on target change.
   `zero` the same, minus turn speed x skill factor, clamped to `<= react`.
5. **Aim offset**: `frac = 1 - zero/zero_full`; `aim_v = aim_v*0.975 + rand(-1,1)*lerp(min,max)*frac`;
   `aim_off = aim_v * 0.025`. Turn yaw toward target + aim_off at the max turn rate.
6. **Decide** every 0.33 s (staggered: brain i thinks on steps where `(step+i)%20==0`): role + objective -> action
   (go to bomb, hold spot, rotate, follow leader, hunt last_pos, take cover). Keep the action until invalid.
7. **Fire** if target seen, `react >= react_need`, target within 45 deg, gun ready.
8. **Path**: request a path only on decide or when the goal cell changed; at most 2 path searches a step game-wide
   (a queue); others walk the old path.

Cover pick: candidates = free Spots within 25 m of me; sort by distance to me; first whose ray from each enemy
`last_pos` is blocked wins; mark `used_by`. Run as part of step 6, so it is already staggered.

## 4. Numbers that make it feel right
PD units are 1 cm. Frames are 60 a second.
| Skill | Shoot delay | Full-zero time | Zero push min-max (deg) | Turn-slows-zero x |
|---|---|---|---|---|
| lowest | 1.5 s | 10 s | 15-30 | 10 |
| easy | 1.0 s | 6 s | 7-14 | 10 |
| normal | 0.5 s | 3 s | 4-8 | 4 |
| hard | 0.25 s | 1.5 s | 1.5-4 | 2 |
| top | 0 s | 0.75 s | 0-2 | 1 |
| perfect | 0 s | 0 s | 0 | 0 |
(push angles are in the game's own angle units labelled degrees; scaled down by 0.025 into the offset, so treat
them as relative.) Front arc 220 deg; always-see radius 2 m; sight roll K = 1 + 0.19 x metres; side penalty
starts at 45 deg. Bot turn ~210 deg/s; fire cone 45 deg. Memory: 4 s "recently seen", 10 s "heard recently".
Noise radius per shot (metres max / per shot): silenced 3 / 1.4, quiet 9 / 2, normal 14 / 2, loud 18 / 2,
louder 22 / 3, loudest 25 / 15; falls back over about 1-6 s. Alert friends within 20 m, 7 checks a tick.
Cover no higher than 1.7 m above me; command rethink 20-60 s; reload when < half and 2 s quiet.

## 5. Edge cases and pitfalls
- Round-robin sight means a newly seen enemy can take N steps to notice: with 10 bodies that is 0.17 s, a free
  reaction delay; keep N small or scan two a step.
- Reset reaction on target switch, or bots snap from one kill straight onto the next.
- Clamp zero to react, else the bot is aimed perfectly but cannot fire yet (looks robotic).
- Hearing must not give a line of fire: it only updates last_pos.
- Two bots taking the same spot: mark in use, free it on death or leaving.
- Flank / cover points must be reachable on the path grid, not just out of sight.
- Do not trust "out of sight" for one enemy if another enemy sees the spot; test all remembered enemies.
- 007 bug-like behaviour: recent sight bypasses the roll, so peeking repeatedly is punished; that is a feature here.

## 6. How it sits in Ore Engine
- Extends `Mobs::_think` (creatures.cpp): today `dist < SENSE` + `_reach` = see. Replace with a `Brain` per body
  in a new `engine/game/brain.cpp/.h`, called from the 60 Hz rule step; `_reach` stays as the one ray (the box-level
  shooter needs its own ray against Solid boxes; same signature).
- Targets become any body (player or bot) with a team field; the player is just body 0.
- Noise events: push from gun fire (hitscan note), footsteps already counted in `Game::_move` (every 1.5 m),
  blasts. A per-step vector cleared after brains run.
- Paths: reuse `Game::_map` / `_point_path` A*, but behind a request queue (2 searches a step) and a grid covering
  the whole map, not the 96 m window. Hiding spots: marker boxes placed with the level editor, read at load.
- Skill table and role list as JSON data (like creature kinds), not code.
- Drawing only reads brain state (facing, mode for `motion.cpp` "alert"); nothing on the render thread.

## 7. Test idea
`--sim brain_checks` (new, beside `sandbox_checks.cpp`), seeded:
- Bot faces away, enemy 10 m behind: never sees in 5 s. Enemy 10 m in front: sees within 0.5 s; at 40 m in
  front: median detection time > at 10 m. PASS if ordering holds over 50 seeds.
- Gun fired 12 m away out of sight: bot's last_pos within 0.5 m of the shooter that step, target not "seen".
- Skill "hard" vs "easy", static target at 15 m: mean first-shot error easy > 2x hard; both errors shrink over 3 s.
- 10 brains for 60 s: ray tests per step <= 20, path searches per step <= 2, step time recorded.
- Two bots, one cover spot: never both assigned.
</content>
</invoke>
