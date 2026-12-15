# Vehicle physics and a bouncing ball

## 1. What it must do for the player
- A vehicle that answers the stick at once: throttle, brake, reverse; steering that is quick when slow and calmer when fast.
- Tyres that grip until pushed, then slide sideways in a readable way; a handbrake / powerslide button that lets the back step out on purpose and a small reward for holding a drift well.
- Air time that looks right (pitch and roll carry on, landing settles without a bounce-fest), self-righting when upside down, and (car football) driving up curved walls and across the ceiling with the vehicle's own "up".
- A ball that bounces believably off flat boxes and curved joins, loses a little speed each hit, spins, never exceeds a cap and never passes through a wall however fast it is hit.

## 2. How shipped games do it
**OpenDriver2/REDRIVER2 (MIT)** - `src_rebuild/Game/C/wheelforces.c` (per-car force step), `handling.c` (integration, sub-frames, car-to-car impulses, pad to steering/thrust).
- Full rigid body: position, orientation quaternion, linear and angular velocity. Each frame the car's forces are summed, then velocity and orientation are integrated once; only cars flagged as "may be colliding" are re-stepped through 4 sub-frames x 2 half-steps (a midpoint / RK2 step) while impulses are applied. Cheap path for the common case, careful path only near contact.
- Four wheel points are transformed to world space and dropped onto the road surface. Each wheel is a spring: force = k_new * compression - k_old * previous compression (a spring with built-in damping from the change), compression clamped to a small maximum.
- Lateral grip: for each wheel, take the contact point's velocity (linear + angular x lever), project it on the wheel's sideways axis (front wheels use heading + steer angle, rears use heading), scale by a speed-dependent factor that falls as speed rises, clamp, and push back against it. Front and rear get separate "friction scale" numbers that always sum to a constant: braking moves grip to the front, throttle-on keeps it balanced, handbrake LOCKS the rears (they then resist along their sliding direction, not sideways) - that is the whole powerslide.
- Overall grip is multiplied by surface (grass ~half, wet roads less) and starts to fade once the car is tipped past 60 degrees from upright (to 3/4 there) and is zero on its side; steep surfaces cut it too. Water adds a big drag term.
- Body corner points (4 upright, 12 when tipped) are tested against the ground; the deepest one gives an impulse along the normal with clamped tangential friction, plus a positional push out. That one rule handles landing, scraping and rolling over.
- Angular velocity is clamped per axis; tiny speeds snap to rest (sleep) so parked cars do not jitter.
- Steering: digital stick moves the wheel angle a fixed step per frame toward a max (about 31 degrees, 45 with a "fast steer" modifier); released, it recentres 64 steps per frame. Analogue uses a cubic curve of the stick. Holding a turn raises an "auto-brake" counter that adds front grip.

**n64decomp/mk64 (none stated)** - `src/player_controller.c` (acceleration bands, steering, hop, drift states, mini-turbo).
- Not a rigid body: a kart has a scalar speed along its heading plus a separate sideways-slide value; the heading turns by a yaw rate built from the stick.
- Acceleration comes from a 10-entry table per character: the gain depends on which tenth of top speed you are in (strong low down, weaker near the top), so every character reaches top speed with a distinct curve.
- The stick cannot jump: the steer value moves toward the stick through a ladder of thresholds - big changes move fast, small corrections slowly - and "steer resistance" is higher when you keep turning the same way (holds a line) than when you flick across.
- Yaw rate = steer / (8 + speed/50) times a speed-indexed table (0.5-0.8), so turning tightens at low speed and calms at high speed. Braking adds turn.
- Drift: hop button gives a short jump (its own jerk/accel/velocity curve, capped), and if speed > ~20 display-km/h and stick is held, the kart enters drifting. Steering in a drift is remapped so even "straight" keeps you turning into the drift (range 40..53 one way); counter-steer widens it. Each time the stick swings from "into" to "out of" the drift after holding for 18+ ticks, a drift stage counts up (max 3); releasing at stage 2+ fires a mini-turbo for 31 ticks. Drift cancels below ~20 km/h, on a hard bump, or if the stick returns near centre without the button.
- A very sudden full stick flick at high speed (not drifting) triggers a spin-out - a deliberate punishment.

**k4zmu2a/SpaceCadetPinball (MIT)** - `SpaceCadetPinball/pb.cpp` (step loop), `maths.cpp` (ray tests, rebound), `TBall.cpp`, `TEdgeManager.cpp` (grid), `TEdgeSegment.cpp`, `TFlipperEdge.cpp`, `control.cpp` (unstick).
- The ball is a POINT; every wall is inflated by the ball radius when loaded (line segments moved outward, circles grown). Collision is a ray from the ball centre against lines and circles - the curved surfaces are just circles.
- Movement is split into chunks of half a ball radius; in each chunk the ray runs through a coarse 10x15 grid of edge lists (a line walk across cells) and takes the nearest hit. The ball moves to the hit, the edge's response runs, and the leftover distance continues in the new direction. This is why it never tunnels.
- Rebound: split velocity into the part along the normal and the rest. New direction = (tangential part) x smoothness + (normal part reflected) x elasticity; speed loses (1 - elasticity) of the normal speed. Per-edge numbers, so rubber, metal and plastic feel different. A threshold + boost lets bumpers and kickers ADD speed only when hit hard enough.
- Edges just hit go into a short "already hit" list so the ball is not re-hit by the same edge at the contact point.
- Speed cap: 200 ball radii per second. Slow balls get a 10 ms max step. A stuck watchdog: if the ball moves less than half a radius in 0.5 s outside the flippers, it is nudged with a random throw; after 20 tries it is removed and relaunched.
- Flippers are moving edges: the flipper's angular step is split into the same sub-steps as the ball, and a hit adds boost proportional to the flipper's surface speed at the contact point (farther from the pivot = harder shot).
- Ball-ball: equal-mass exchange of the velocity components along the line between centres.

Differences: REDRIVER2 is "real" physics with tuned fudges (grip shares, auto-brake); mk64 is pure arcade state machine with tables; the pinball code is the cleanest model for a ball we can trust not to tunnel.

## 3. The technique in our words
```
struct Vehicle { vec3 pos, vel, angvel; quat rot; float steer, throttle, boost;
                 bool handbrake, on_ground; int drift_stage; float drift_t; vec3 up; Wheel w[4]; };
struct Wheel { vec3 local; float comp, comp_prev; bool locked; int surface; };
struct Ball  { vec3 pos, vel, spin; float r; };
struct Collider { kind box|sphere|capsule|quarter_pipe; ...; float bounce, slip; };
```
Per fixed 60 Hz step, vehicles:
1. Input -> steer target. `steer += clamp(target - steer, -rate, rate)`, rate higher for large changes; max angle = lerp(35 deg, 12 deg, speed / top). Recentre fast when released.
2. Surface probe: ray each wheel along -up (the vehicle's own up, not world up) against colliders. Contacts give compression and normal.
3. Suspension: `F = k * comp + c * (comp - comp_prev) / dt` along the contact normal, at the wheel point (adds torque).
4. Grip: v_pt = vel + cross(angvel, lever). side = wheel sideways axis. `slip = dot(v_pt, side)`. `F_side = -clamp(slip * grip_share * mu, -F_max, F_max)`. front/rear shares sum to 1; brake moves share forward; handbrake sets rear share low and treats rears as locked (resist along v_pt). mu *= surface factor * upright factor.
5. Drive: rear (or all) wheels push along forward * throttle * accel_curve(speed / top) (banded table like mk64).
6. Drift reward (optional, mk64 style): while handbrake + steer held above min speed, drift_t accumulates; each swing in/out after 0.3 s raises drift_stage (max 3); release at stage >= 2 -> boost impulse for 0.5-1 s.
7. Wall/ceiling driving: when >= 3 wheels touch, slerp `up` toward the average contact normal (fast, ~10/s) and apply "sticky" gravity along -up of about world gravity; when < 2 wheels touch for 0.2 s, gravity returns to world -y and `up` follows the body.
8. Air: no grip; angvel damped lightly; player pitch/yaw/roll torques if wanted.
9. Self-right: if upside down and nearly still for 1 s, apply a roll torque (or a small hop + roll) toward world up.
10. Integrate (semi-implicit Euler), clamp angvel, sleep below tiny speeds.

Ball (sub-stepped, swept):
```
vel.y -= g*dt; vel = clamp_length(vel, BALL_MAX)
left = |vel|*dt
while left > 0 and iterations < 8:
    step = min(left, ball.r * 0.5)
    hit = sweep_sphere(pos, dir, step, colliders)   // = ray against colliders inflated by r
    if !hit: pos += dir*step; left -= step; continue
    pos = hit.point + hit.n * 0.001
    vn = dot(vel, n) * n; vt = vel - vn
    vel = vt * (1 - slip) - vn * bounce              // + spin coupling below
    spin += cross(n, vt) / r * spin_gain; vt -= cross(spin, n*r) * roll_mix
    left -= hit.dist
```
Box = rotated box inflated by r (do it as closest-point on box, test distance < r along the sweep); curved joins = quarter-pipes stored as inner cylinders/spheres - test against the circle like pinball does. Vehicle hits ball: impulse along (ball - contact) normal using relative point velocity, with ball mass much smaller, plus a small extra "hit boost" so touches feel lively.

## 4. Numbers that make it feel right
- REDRIVER2 (fixed point, 4096 = 1.0, angle 4096 per turn, per game frame, likely 30 Hz): wheel angle step 32/frame up to 352 (about 31 deg), fast 64 up to 511 (45 deg); recentre 64/frame; grip front+rear share constant 0x780 (front ~820 throttle-on, ~937 coasting, ~1453 braking); handbrake +656 to front share with rears locked; grass halves grip; grip fades from 60 deg tilt (x0.75) to 0 at 90 deg; 4 collision sub-frames per frame.
- mk64 (display km/h = speed / 18 * 216): drift needs > 20 km/h; spin-out flick only above 40 km/h; drift stage needs 18 ticks held; mini-turbo 31 ticks; hop velocity capped at 15, hop accel +/-9 (N64 units, roughly 100 per metre, unsure); yaw divisor 8 + speed/50.
- SpaceCadetPinball (table units): substep 0.5 r; speed cap 200 r/s; slow-ball max step 10 ms below 0.8 units/s; unstick after 0.5 s within 0.5 r; give up after 20 tries; position nudge 0.0005 off the surface after a hit.
- Our starting values (metres, seconds): ball r 0.9, g 13, bounce 0.6, slip 0.05, cap 60 m/s; vehicle top 23 m/s, boost top 41; steer max 35 deg at rest -> 12 deg at top; rear share 0.5 normal, 0.15 handbrake.

## 5. Edge cases and pitfalls
- Sideways grip without a speed fade makes cars twitch at rest; REDRIVER2 scales the lateral factor by speed and snaps tiny motion to zero.
- Clamp suspension compression; one deep penetration (teleport, spawn in floor) otherwise launches the car.
- The "up" for wall driving must come from wheel contacts averaged over several steps, or seams between the quarter-pipe and wall flip it.
- Swept ball: keep a short "just hit" list or a minimum ray distance so the ball does not re-hit the same face at t=0 and stick.
- Cap iterations per step (8) and keep leftover distance; a ball wedged in a corner otherwise spins the loop.
- Stuck ball watchdog (pinball style) - a ball at rest on a car roof or in a corner must be nudged.
- Integrating the ball at 60 Hz without sub-steps tunnels at 60 m/s (1 m per step vs a 0.9 m radius). Sub-steps are mandatory.
- Spin adds to rebound only when meaningful; too much spin coupling makes bounces look random.

## 6. How it sits in Ore Engine
- `Game::move_and_slide` (`engine/game/game.cpp`) is a capsule mover with world up, 45 deg floors and y-only rotated boxes; a vehicle cannot reuse it. Add `engine/game/vehicle.cpp/.h` (Vehicle, Wheel, step) and `engine/game/ball.cpp/.h` (Ball, sweep) with a shared `Collider` list built from the level's `Solid`s plus new curved pieces (quarter-pipe strips) from record data.
- Both step inside `Game::physics` (fixed 60 Hz), replacing `_move` when the record's mover says `"vehicle"`; the bot `_bot` returns a want vector that the vehicle maps to steer/throttle. Rendering at 90 Hz interpolates position and rotation (slerp) between the last two steps.
- Tuning in the record's `mover` / `ball` JSON (like `speed`, `accel`, `gravity` today) and live through `library/tune.json`.
- Cost: 6 vehicles x 4 wheel rays + 1 ball x up to 8 sweeps per step is tiny; no work goes to the render thread.

## 7. Test idea
`ore_game.exe --sim vehicle_checks` (new, beside `checks` in `sim.cpp`), each case PASS/FAIL into JSON:
1. Ball dropped from 5 m on flat floor (bounce 0.6): first rebound peak 1.6-2.0 m; at rest (speed < 0.05) within 6 s; never below floor - r - 0.01.
2. Tunnelling: ball fired at 60 m/s at a 0.2 m thick wall from 10 m, 200 trials at random angles: 0 pass through.
3. Ball into a quarter-pipe at 15 m/s: leaves the curve going up, energy after < before.
4. Vehicle full throttle 6 s on flat: reaches 95-100% of top speed, heading change < 1 deg.
5. Steady full-lock turn at 20 m/s: turning radius larger than at 8 m/s; with handbrake, yaw rate > 1.3 x without and side slip angle > 15 deg.
6. Drive at a 90 deg quarter-pipe at 20 m/s: after 3 s the vehicle up vector is within 10 deg of the wall normal and all 4 wheels touch.
7. Flip vehicle onto its roof, zero input: upright (up.y > 0.8) within 3 s.
