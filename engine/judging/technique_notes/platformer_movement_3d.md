# 3D platformer movement and its follow camera

## 1. What it must do for the player
- Analog stick: a light push walks, a full push runs; speed builds up over about a second and the body turns quickly but not instantly, so a 180 flick reads as a skid, not a snap.
- A jump whose height is chosen by how long the button is held; a short chain of bigger jumps rewarded for timing (single, double, triple); special jumps from special states (long jump from a crouch-slide, back-flip from a crouch).
- Walls and ledges help: kick off a wall you hit in the air, catch a ledge you just miss and pull up.
- Platforms that move or spin carry the player exactly; jumping off one keeps its speed.
- Slopes slow you uphill, push you downhill, and very steep or slippery ones make you slide.
- A camera that trails behind without being driven, never shows the inside of a wall and never loses the player.

## 2. How shipped games do it
**n64decomp/sm64 (CC0)** - `src/game/mario.c` (jump launch table, landing-to-jump chain), `mario_step.c` (gravity, 4 quarter steps, ledge test), `mario_actions_moving.c` (ground speed, turning, slopes, slides), `mario_actions_airborne.c` (air control, wall hit and kick), `mario_actions_automatic.c` (hanging on a ledge), `platform_displacement.c`, `camera.c` (default free-roam camera). Units: Mario's hitbox and headroom are 160 units, so about 100 units per metre; logic runs at 30 frames a second.
- Everything is one state machine of "actions"; each action owns its physics routine. The player keeps a scalar forward speed plus a facing yaw, not a free velocity vector: on the ground velocity = forward speed along facing. Turning rotates facing toward the stick's camera-relative direction by a capped step per frame.
- Ground speed: if below the stick's target, add a constant minus a speed-proportional term (so acceleration fades near the top); if above target on flat ground, lose a constant. Slope adds a constant times the floor's horizontal normal length, sign by whether facing downhill; the constant depends on the floor's slipperiness class.
- Jumps are a table of launch vertical speeds, some adding a fraction of forward speed. The chain: each landing action stores a short timer; pressing jump while it runs promotes single to double, double to triple (only if running fast enough). Long jump = jump during the first second of a crouch-slide when moving; it has lower gravity and boosts forward speed by half, capped.
- Variable height: while rising fast and the button is up, vertical speed is cut to a quarter each frame (a hard cut, not extra gravity).
- Air: forward speed drags toward zero, the stick adds along facing and turns facing slowly; above a soft cap an extra drag applies.
- Air step is done as 4 quarter steps per frame, each one resolving walls with two rings (low and high on the body), floor and ceiling. If the low ring hits a wall, the high ring does not, the player is falling and the wall pushed against the motion, a floor is probed a little inside the wall from above head height; if it is more than about a metre above the feet the player snaps onto that ledge, faces the wall and enters the hanging action (climb by button or by holding toward the wall after a short pause; drop by the crouch button or stick away).
- Wall kick: hitting a wall fast enough while facing into it reverses facing and enters a 2-frame "touching wall" action; jump within it, or within a 5-frame grace after the bounce, launches the kick.
- Moving platforms: the floor triangle under the feet remembers its owning object. If the feet are within 4 units of that floor, before the player's own step the object's per-frame translation (x/z) and its rotation delta about its own pivot are applied to the player's position, and its yaw rate to the facing. Height is carried by the normal floor snap. Leaving the platform keeps no momentum.
- Camera ("Lakitu"): it is a leash. The camera keeps its own position; each frame the distance to the player is pulled to the zoom distance, so when the player runs away the camera is dragged behind and naturally swings round. Only when standing still does yaw drift toward behind the player. Too close (under 2.5 m) pushes it straight out. Wall avoidance rotates yaw around blocking walls; a final sphere push keeps it out of walls. Height follows the highest floor sampled along the camera-to-player line, and stays above water.

**open-goal/jak-project (ISC)** - `goal_src/jak1/engine/target/target-util.gc` (tuning bank), `logic-target.gc` (thrust/acceleration, edge-grab gating), `target.gc` (jump launch), `engine/collide/surface-h.gc` (per-mode movement tables), `collide-edge-grab*.gc`, `collide-shape-rider.gc` (platform riders), `engine/physics/gravity-h.gc`, `engine/camera/camera-h.gc` and `cam-states.gc` (string camera). Units are already metres (4096 per metre), angles 65536 per turn, 60 Hz.
- Instead of hand-written per-action physics, every mode (run, jump, double jump, swim, dive, slide...) is a data row: turn rate and turn acceleration, max speed, target speed, three "seek" factors (how fast velocity steers toward the wanted velocity when the wish is ahead, sideways, or behind), friction, slope factors. The mover blends seek0/seek90/seek180 by the angle between current and wanted velocity, then moves velocity toward the wish by at most rate x dt.
- Jumps are given as HEIGHTS, min and max (hold), and the launch speed is solved: v = sqrt(2 g h) plus half a step of gravity to cancel the discrete integration loss. While the button stays held during the first moments, the target height is lerped from min to max and vertical speed re-solved for the remaining height.
- Edge grab uses real mesh edges: only while falling and at least 2.3 m above the ground below, triangles in a reach box are filtered to grabbable ones, their edges searched in the stick direction (else the heading), the best edge within 1.5 m of an outward point and a direction tolerance (cos 0.6) is taken, and a set of "hanging pose" spheres must fit.
- Platforms carry riders actively: a platform keeps a list of riders with their position in the platform's bone space; after the platform moves it moves each rider to the new world point (with collision) and sends the yaw change. The rider records that move as a velocity. Jumping within 0.05 s of a carry adds the platform's horizontal velocity and raises the jump by half its upward speed; walking off within the 0.2 s coyote time also inherits it.
- Camera: a "string" camera, a flat leash 5-12.5 m long at 1-3 m height. Each frame the flat offset is reduced by the player's own motion (the camera stays put while the player walks away), then clamped between min and max length. Line of sight blocked: rotate around the blocker by a small capped angle per frame. Moving the camera is a swept sphere with up to 4 slide iterations; if blocked, the string is shortened to where it stopped.
- Differences: SM64 is per-action code with speed+yaw (feels exact, many special cases); Jak is a generic seek mover driven by tables (easy to add modes). Both use a leash camera; Jak carries platform momentum, SM64 does not.

## 3. The technique in our words
```
struct MoveMode { float speed, turn, turn_acc, seek_fwd, seek_side, seek_back, air_drag, gravity; };
struct Mover {
  enum State { Ground, Air, Ledge, Slide, Swim } st;
  float fwd_speed, face_yaw, coyote_t, chain_t; int chain;      // chain: 0 single 1 double 2 triple
  bool rising_cut; int ride_id = -1; vec3 ride_local, ride_vel; float ride_t;
};
each 60 Hz step:
  1 platforms move first (Solid::motion); for each mover with ride_id: p = platform.to_world(ride_local); yaw += d_yaw
  2 read wish = stick turned into camera space (length 0..1)
  3 by state: Ground -> turn face_yaw toward wish (cap turn*dt); fwd_speed += a(v)*dt toward wish_len*speed;
      slope: fwd_speed += k_slip * sin(slope) * dt * (downhill ? 1 : -1); steep/slippery -> Slide
    Air -> drag fwd_speed toward 0; add stick component along facing; turn slowly; gravity; if !held && vy>6: vy*=0.25
    Ledge -> hold; climb when jump or (stick toward wall after 0.33 s); drop on crouch / stick away
  4 jump pressed and (Ground or coyote_t<0.2): pick by chain_t/chain and speed; vy = sqrt(2 g h) + g*dt/2; add ride_vel
  5 move_and_slide in 2-4 sub-steps; get floor id, wall normal
  6 Air + wall hit at speed, facing within 45 deg of the wall: wall_t = 0.17 (kick if jump while > 0)
  7 Air + falling + low probe hits a box side, high probe does not: ledge = box top, must be 1.0-1.7 m above feet,
    room for the body on top -> snap to Ledge
  8 Ground landing: chain_t = 0.17; ride_id = floor solid if it moves; ride_local = platform.to_local(p)
```
Camera (rules on the step, drawing interpolates between the last two camera poses):
```
cam_flat = cam_pos.xz - player.xz; cam_flat -= 0 (no follow term: the leash IS the follow)
len = clamp(|cam_flat|, 5, 8); if standing still: yaw drift toward behind at ~30 deg/s
blocked = ray(player_head, cam) hits solid -> rotate cam_flat round the player by <= 2 deg/step toward free side
cam = sphere-sweep(player_head + cam_flat, r=0.4) ; height = max(floor along line)+1.25..2.5 ; never under water surface
```

## 4. Numbers that make it feel right
SM64 values converted (100 units = 1 m, x30 per second for speed, x900 for acceleration); Jak values are native metres.
| What | SM64 | Jak 1 |
|---|---|---|
| run target / hard cap | 9.6 m/s / 14.4 m/s | 10 m/s |
| ground accel | 9.9 - 0.7 v m/s^2 (reaches 9.6 m/s in ~1.6 s); over-speed -9 m/s^2 | seek, ~40 m/s^2 near target |
| ground turn | 337 deg/s | 720 deg/s, turn accel 2880 deg/s^2 |
| gravity / terminal | 36 m/s^2 / 22.5 m/s | 60 m/s^2 / 40 m/s |
| single jump | 12.6 m/s + 0.25 fwd (2.2 m) | 1.0-3.5 m by hold |
| double / triple | 15.6 m/s (3.4 m) / 20.7 m/s (5.9 m), triple needs > 6 m/s run | double 1-2.5 m |
| back-flip | 18.6 m/s up (4.8 m), 4.8 m/s backwards | flip 5-7 m |
| long jump | 9 m/s up, gravity halved, forward x1.5 cap 14.4 m/s; needs > 3 m/s within 1 s of crouch-slide | - |
| hold-cut | if released and vy > 6 m/s, vy /= 4 each frame | min/max height lerp |
| jump chain window | 5 frames = 0.17 s after landing | coyote 0.2 s |
| air control | drag 3.2 m/s^2, stick 13.5 m/s^2, turn 84 deg/s, extra drag above 9.6 m/s | seek x0.3, friction x0.2 |
| wall kick | hit at > 4.8 m/s, facing within 45 deg; 0.067 s window + 0.17 s grace; 18.6 m/s up, >= 7.2 m/s away | +50 m/s^2 steer 0.2 s after leaving a wall |
| ledge | low ring 0.3 m, high ring 1.5 m, probe 0.6 m in from 1.6 m up; ledge > 1 m above feet; top <= 25 deg; 1.6 m headroom | only falling, >= 2.3 m above ground, edge within 1.5 m |
| slopes | walkable classes 5/10/15/20 deg by slipperiness; slope push 15 m/s^2 x sin(angle) (normal); slide accel 63 m/s^2 x sin, 0.92 kept per 30 Hz frame (0.959 per 60 Hz step), cap 30 m/s | slope factors per mode |
| platform | ride when within 4 cm of an object floor | inherit velocity if jump within 0.05 s |
| camera | 8 m (12 m zoomed out), focus 1.25 m up, min 2.5 m, closes 15 m/s, sphere 0.8 m | string 5-12.5 m, 1-3 m high, tilt -6.5 deg, sphere 0.4 m |
Our current mover: speed 4, accel 30, gravity 22, jump 1 m (`game.cpp _move`); sandbox speed 4.3, gravity 26, jump 1.25 m.

## 5. Edge cases and pitfalls
- 30 to 60 Hz: per-frame multipliers become their square root per step (0.92 -> 0.959), per-frame adds halve for speeds and quarter for accelerations; timers in frames double. Re-check jump peaks after converting, discrete integration loses about half a step of gravity (Jak adds it back).
- SM64's facing-plus-scalar model makes backwards speed special (long-jump backwards gets uncapped speed): cap the absolute value.
- Ledge grab from a quarter-step that started inside a wall grabs the wrong ledge; only grab when the wall pushed AGAINST the motion.
- Ledges on a thin box: the probe point 0.6 m in may fall off the far side; require the probe floor to belong to the same box top.
- Platform carry must run BEFORE the player's step and use the platform's motion this step, else the player lags a step and slides. Rotating platforms: carry the position about the platform's pivot, add the yaw delta to facing.
- Camera wall-avoid and auto-behind fight each other: SM64 disables yaw drift for a while after a wall contact; keep that hysteresis.
- Camera leash plus a teleport (respawn) must reset the camera, or it flies across the level.

## 6. How it sits in Ore Engine
- Extend `Game::_move` (game.cpp) into a small state machine; keep `move_and_slide` as the collision core but split the step into 2-4 sub-steps when speed x dt > R, and make it return the floor's Solid index and the wall's normal (it already sets `on_wall`).
- `Solid` (level boxes) gets an optional motion (path points or spin rate in the record JSON, e.g. `"move": {"path":[...],"speed":2}`); a new `platforms.cpp` advances them first in `Game::physics`, and stores each one's last delta so riders are carried and jump momentum is known.
- Ledges come cheaply from the box world: a box side the low probe touches and whose top is 1.0-1.7 m above the feet is a ledge; no mesh edge search needed. Height-field ground ledges can be skipped at first.
- A `Mover` struct and a `MoveMode` table from `rec["mover"]` (data, like today's speed/accel/gravity/jump) so each game prompt can pick tuning; jump heights given in metres as min/max.
- Camera: a `FollowCam` updated on the 60 Hz step (previous and current pose stored, the 90 Hz draw interpolates); its sphere-sweep reuses the Solid box tests. Nothing heavy; one ray and one sweep a step.
- The bot (`Game::_bot`) needs to know jump reach: export max jump height and long-jump distance so the grid A* can mark gaps.

## 7. Test idea
`--sim feel platformer` (in `sim.cpp`, using `test_ground` and a small Solid list):
- Hold forward 3 s on flat: speed at 1.0 s within 70-95 % of target, never above the cap. PASS if both.
- Tap jump (1 step) vs hold (0.5 s): peak heights within 5 % of the record's min and max heights.
- Jump, land, jump within 0.1 s, land, jump at full run: third peak > second > first; the same with 0.3 s gaps: all equal.
- Run at a 1.2 m-high box side and jump short: the mover ends in Ledge within 1 s, then climbs on top (y = box top) after jump.
- Stand on a platform moving 2 m/s for 5 s: horizontal error to the platform point < 2 cm; jump off: horizontal speed >= 2 m/s at launch.
- Camera: walk past a wall between player and camera: the ray from head to camera is clear on at least 95 % of steps, camera never inside a Solid.
