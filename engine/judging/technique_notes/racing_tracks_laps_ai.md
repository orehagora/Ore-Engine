# Racing: track path, laps, positions and AI drivers

## 1. What it must do for the player
- Know at every moment how far round the lap each racer is, so the HUD shows "3rd / lap 2 of 3" correctly, even on overlapping or crossing track.
- Count a lap only for a real lap: no lap for reversing over the line, for cutting across the infield, or for crossing the line backwards and forwards.
- Warn "wrong way" quickly but not on a short spin.
- AI drivers that follow sensible lines, slow for bends, recover when knocked off, and stay close enough to the player to keep the race exciting without obviously cheating.

## 2. How shipped games do it
**n64decomp/mk64 (none stated)** - `src/cpu_vehicles_camera_path.c` (laps, positions, wrong way, CPU driving), `src/cpu_vehicles_camera_path/path_utils.inc.c` (nearest point, side-of-track factor, target point), `.../cpu_speed_control.inc.c` (target speed and rubber band), `src/player_controller.c` (CPU turn).
- Track = a closed list of path points (x, y, z, track-section id) plus matching left-edge and right-edge lists and per-point data: expected heading, section type (straight / left / right curve) and a "how many curve points follow" count. Up to 4 alternative paths exist for split sections.
- Progress: each racer keeps its nearest path point. It is re-found every tick by searching only a small window (3 points behind to 6 ahead) and within a distance limit; for humans the search also requires the same track-section id as the floor they are on (read from the collision mesh), which stops a racer on a bridge snapping to the road underneath. If nothing is found: full search within that section, then any section; a lost CPU is teleported onto its point.
- Score = laps x points_per_lap + nearest index; completion = laps + index / count. Positions = a simple sort of completion, every tick. Once racers finish, they are ordered by their finish time instead.
- Lap counting: the line is a plane (z = start z). A lap is added only when the racer crosses it forwards AND its nearest path point is within the first or last 20 points (so a cross elsewhere on the plane does not count). Crossing it backwards takes the lap away again. Finish time is interpolated within the tick by how far before and after the line the racer was.
- Wrong way: if the score went down since last tick AND the heading is far from the path's expected heading, a counter grows; past a frame limit the warning shows. Facing the right way clears it at once.
- CPU line: a target point is taken some points ahead (6 by default, 8 on straights, 20 in long bends, fewer when hugging the inside of a leaning bend), placed between the left and right edges by a "lane factor" from -1 (left) to 1 (right), and smoothed by averaging with last tick's target. Heading error to the target is clamped to +/-1.5 degrees, scaled by a per-course sensitivity (wider on the outside of a bend, tighter on the inside), averaged with the previous steer value, and fed to a turn routine that limits how fast the steer may change. If the kart is far off the target (more than 80 units), it just points straight at it.
- Side-of-track factor = projection of the kart onto the left-to-right edge segment, mapped to -1..1; beyond +/-0.9 counts as off-track and uses a slower target speed; beyond +/-1.1 is "far from path".
- Target speed per course and engine class: normal, curve (when the curve count says a bend is coming) and off-track values. CPUs only re-steer every other tick (odd/even by id), reusing the last steer and target speed in between.
- Rubber band: each CPU is allowed a lead over the best human measured in path points, from a per-course table indexed by its place, blended between a lap-start and lap-end row by lap completion, multiplied by (class + 1). Under the allowance it accelerates (a "fast" flag raises its top speed); over it, it coasts down. A CPU behind the human always gets the fast flag. A special case keeps a runaway leader from being pulled back when the human is near last.

**OpenDriver2/REDRIVER2 (MIT)** - `src_rebuild/Game/C/civ_ai.c` (route following, steer angle), `handling.c` (thrust and the chase rubber band in the pad routine).
- Traffic cars keep a small ring buffer (13 entries) of route nodes made lazily from the road network a few at a time, so no long path search ever runs in one frame.
- "Station" = projection of the car onto the current node-to-node segment; when it passes the end of a segment the car steps to the next one and old nodes are freed.
- Look-ahead point = station + speed x 20 frames + car length, walked along the nodes. Steer = the angle from the car's heading to that point, clamped to +/-45 degrees. Speed-scaled look-ahead is what keeps fast cars smooth and slow cars accurate.
- Rubber band for the player chasing a target: thrust is multiplied by about 1.14 when far behind, 1.06 at middle range and 0.96 when close; a free-roaming rival instead gets more thrust the closer you are (it pulls away), in four distance bands.
- Cop / lead cars use the same rigid-body car as the player; their AI only produces pad input (steer and thrust), it never moves the car directly.

Differences: mk64 drives everything off one authored path with edge lists and per-point hints (ideal for a closed track); REDRIVER2 builds the path on the fly from a road graph and uses distance-ahead rather than points-ahead. mk64's rubber band is a lead allowance per place; REDRIVER2's is a thrust multiplier by distance bands.

## 3. The technique in our words
```
struct TrackPoint { vec3 centre; vec3 left, right; float s; float heading; int section; int bend_ahead; };
struct Track { vector<TrackPoint> pts; float length; int line_index = 0; };
struct RaceState { int nearest; int lap; float s_total; bool wrong_way; float wrong_t;
                   float finish_time; int place; float lane; float steer; vec3 aim; };
```
Per fixed 60 Hz step, for every racer:
1. `nearest = search(nearest - 3 .. nearest + 6)` keeping the closest point whose `section` matches the floor's section; fallback full search inside that section (spread one racer per step if needed).
2. Exact progress: project the racer onto segment (nearest, nearest + 1): `t = clamp(dot(p - a, b - a) / |b - a|^2, 0, 1)`; `s = pts[nearest].s + t * seg_len`.
3. Line crossing: if previous `s` was in the last 10% of the lap and the new `s` in the first 10% -> `lap++`, finish time = t_prev + dt * frac (frac from the signed distances to the line plane). If the reverse -> `lap--`. Only this wrap counts; teleports by more than 25% of the lap are ignored.
4. Anti-shortcut (optional, stronger): sectors = 4 checkpoints; a lap needs every sector visited in order since the last lap.
5. `s_total = lap * length + s`. Wrong way: if `s_total` fell and the heading is > 100 deg from `pts[nearest].heading`, `wrong_t += dt`; show after 1 s; clear when within 80 deg.
6. Places: sort racers by (finished first by finish_time, then s_total descending). 8 racers, a sort per step is nothing.

AI driver (rules step, every second step per racer, alternating):
```
look = clamp(speed * 0.6 s, 6 m, 30 m) + (bend_ahead > long ? 10 m : 0)
aim_pt = point_at(s + look) placed at lane between left/right       // lane from AI style / avoidance
aim = (aim + aim_pt) / 2                                               // smoothing
err = angle(heading, aim - pos); steer_target = clamp(err * gain, -1, 1)
steer = (steer + steer_target) / 2
target_speed = bend_ahead ? v_bend : v_straight; if |side| > 0.9: v_off
lead = s_total - s_total(best_human)
allow = lerp(table_start[place], table_end[place], lap_frac) * difficulty
throttle = (speed < target_speed && lead < allow) ? 1 : (lead > allow ? 0 : 0.5)
boost_top = lead < 0 ? 1.06 : 1.0                                      // catch-up
```
Recovery: if the racer is more than a set distance from the nearest point for 2 s (or upside down), respawn on `pts[nearest]` facing `heading`.

## 4. Numbers that make it feel right
- mk64 (N64 units, roughly 100 per metre, unsure; ticks unsure 30/60 Hz): search window 3 back / 6 ahead; search radius 400 units (500 with section check); lap valid only within 20 points of the line; target 6 points ahead (8 straights, 20 long bends, 7 when hugging a leaning bend); head-for-target fallback above 80 units off; side factor off-track at 0.9, lost at 1.1; steer error clamp 1.5 deg; bend sensitivity 20 inside vs 53 outside; lead allowance x (class + 1); slow-zone target speed 1.67, minimum crawl 2.5-3.75 by class (internal speed units).
- REDRIVER2 (game frames, 4096 = 1.0, angles 4096 per turn): look-ahead = speed x 20 frames + body length; steer clamp 512 (45 deg); route ring 13 nodes; chase thrust x 8000/7000, 7400/7000, 6700/7000 by distance band.
- Our start values: look-ahead 0.6 s of travel, min 6 m; place sort every step; wrong-way 1 s; respawn after 2 s lost; catch-up top speed +6% when behind, coast when > 40 m ahead of the human on easy, 120 m on hard.

## 5. Edge cases and pitfalls
- Nearest-point snap across overlaps (bridges, figure-eights, hairpins next to each other): the small search window plus section id is what prevents it. Never use a global nearest search every step.
- Start grid sits behind the line: start every racer at `lap = 0` with `s` just under `length` counted as lap -1, or the first crossing gives a free lap.
- The line plane test alone is exploitable (reverse over, drive forward = lap); always pair it with the progress wrap or checkpoint order.
- Finish order on the same tick needs the sub-step interpolated time, not the tick number.
- Rubber band that is visible feels like cheating: cap the boost (a few percent), never teleport AI forward, and keep the allowance larger in the last lap so a well-driven lead holds.
- AI aiming at a point inside a wall on tight bends: clamp the lane factor to +/-0.8 and shorten look-ahead when `bend_ahead` is high.
- Steering only every other step must reuse the last steer, not zero it.
- Authored path spacing must be even (or `s` per point stored) or progress jumps make positions flicker.

## 6. How it sits in Ore Engine
- New `engine/game/race.cpp/.h`: `Track` built at level load from record data (a list of centre points + width, or left/right edge pairs; section id per point from the level's road pieces), `RaceState` per racer, `race_step()` called from `Game::physics` after movement in the fixed 60 Hz step. HUD text through `hud.cpp`; "lap" / "place" / "finish" events through `happened()` for the streamer.
- AI drivers produce the same want vector as `Game::_bot` for the vehicle mover (see `vehicle_physics_and_ball.md`); the auto-player's own racer uses this driver instead of grid A* (`_point_path` stays for off-track recovery only).
- Full nearest-point searches (respawn, start) are budgeted: at most one racer per step.
- Nothing on the render thread; at 90 Hz the HUD reads the last step's places.

## 7. Test idea
`ore_game.exe --sim race_checks` (new, beside `checks` in `sim.cpp`), on a scripted oval plus a figure-eight with a bridge:
1. A racer moved point by point round the oval 3 times: `lap` goes 0 -> 3 exactly, `s_total` never decreases.
2. Reverse over the line then forward again: net laps 0.
3. Teleport across the infield to just before the line, cross it: no lap.
4. Figure-eight: racer on the bridge keeps `section` of the bridge; nearest index never jumps by more than 6.
5. Spin 180 for 0.5 s: no wrong-way; drive backwards 2 s: wrong-way shown within 1.2 s, clears within 0.2 s of turning round.
6. Eight AI drivers, 3 laps, no human input: all finish, none respawned more than once, each lap time within 15% of the best; with a human bot driving half speed, the leading AI stays within its allowance + 10%.
7. Two racers crossing the finish on the same step: the one closer past the line places first.
