# Swimming in deep water: surface, underwater, breath and drowning

## 1. What it must do for the player
- Walk into water and wade; past chest depth you swim: head above the surface, bobbing gently, slower than running.
- Dive under on purpose; underwater you steer in 3D (turn and pitch), the body floats back up when you stop.
- A breath limit you can read (a meter, a countdown, warning sounds) that refills at the surface; running out kills.
- Climb out where the bank is low, or jump out from the surface.
- The camera stays useful: above the water at the surface, behind and level with the player when deep.

## 2. How shipped games do it
**n64decomp/sm64 (CC0)** - `src/game/mario_actions_submerged.c` (all water actions, buoyancy, water step, stroke, drowning), `src/game/mario.c` (water entry, health drain and refill, water camera modes). About 100 units per metre, 30 Hz.
- No separate surface state: the swimmer is always "submerged", and the step clamps the body to 0.8 m below the surface line, so at the top the head is out. Entering: when the body is more than 1 m under the surface, forward speed is quartered, vertical speed halved, the body put at -1 m and a "plunge" action runs until it slows (or 20 frames). Leaving: if the clamp point is above the floor under you, you are walked out onto land.
- Movement is speed + yaw + pitch: stick left/right sets a target yaw RATE (turning has inertia, with a faster brake when reversing, and the body banks by the yaw rate); stick up/down sets a target pitch (dive or climb) approached at a fixed step. Velocity = forward speed along the pitched facing, plus a buoyancy term.
- Buoyancy by region: within 4 m of the surface a small upward push; deeper and not stroking a small sink; deeper and stroking zero.
- Propulsion is a stroke cycle, not a held throttle: each press starts a 14-frame stroke; speed is added in two pulses (early and late frames); pressing again during the early window restarts the cycle sooner (rhythm = speed). After the stroke a slower kick follows. Speed is capped and above a threshold decays every frame.
- Collisions in water are a full step (not quartered): floor hit pitches you up to the floor slope; ceiling hit pitches you down; wall hit with no vertical stick tips you along the wall.
- Breath IS the health meter: 8 segments; deeper than 1.4 m under the surface it drains 1 unit a frame (a segment every 8.5 s, full meter in about 68 s); within 1.4 m it refills fast (a segment in a third of a second). Below one segment the drowning action plays and the death warp fires. Under 3 segments a warning sound loops.
- Jump out: at the surface, pitched level or up, stick pulled back hard, button: a strong upward launch into an air jump.
- Camera: if more than 8 m below the surface switch to a behind-the-player underwater camera; back to the surface camera above 4 m (hysteresis). The normal camera clamps itself above the water surface.

**zeldaret/oot (none stated)** - `src/overlays/actors/ovl_player_actor/z_player.c` (water state, surface float, swim and dive actions), `src/code/z_player_lib.c` (hazard choice), `src/code/z_parameter.c` (hazard countdown HUD and damage). 20 Hz; OoT distance units, scale not verified here, so values below are relative.
- A real surface state: the swimmer is a flat mover on the surface. Depth in water is measured from the feet; swimming starts past a chest-depth threshold (56 for the adult) and ends below a lower one (36), so standing in shallow water is never mistaken for swimming. A spring keeps the body at a float depth (44.8): below it an upward push with damping proportional to rising speed, above it a downward one.
- Surface stroking: thrust is applied only on frames 10-20 of each stroke animation, so speed pulses with the arms; turning is a capped step (about 9 deg a frame); a stick more than 135 deg behind first brakes to a stop, then turns.
- Diving is its own action, started by a button: while the button stays held you sink at a fixed slow rate until a maximum depth that an upgrade raises in three tiers (120 / 240 / 360); the HUD shows how many "metres" remain. Release (or the limit, or the floor) and you float back up at 4 + 0.018 x depth, capped at 8 per frame (deeper dives rise faster).
- Breath is a separate timer: a frame counter runs while the head is under (depth beyond the swim threshold) and resets at the surface. The hazard only begins after 80 frames (4 s) when weighted down to the bottom, or 300 frames (15 s) free-swimming. Then a visible countdown starts at half the current health in seconds (8 s per heart), ticks once a second with beeps that speed up (every 10 s, then every 2 s under a minute, every second under 10 s); at zero health is set to 0. Surfacing cancels the countdown; a protective item cancels the hazard.

**open-goal/jak-project (ISC)** - only the mode tables read: `goal_src/jak1/engine/collide/surface-h.gc` (swim and dive rows), `engine/target/target-util.gc` (dive depth, swim jump).
- Swimming and diving are just two more rows in the generic movement table: swim 7 m/s, turn 270 deg/s, steering strong forward (0.75) but weak sideways/back (0.2), friction 0.05 (long glide); dive 5 m/s, turn 120 deg/s, all seeks 0.05 (heavy, slow to change). Diving needs at least 2 m of water; jumping out of water reaches 5 m.

Differences: SM64 merges breath into health and keeps one 3D swim state; OoT keeps a surface mover plus an explicit dive with depth tiers and a separate, generous breath timer; Jak shows the cheapest route (data rows on a generic mover).

## 3. The technique in our words
```
struct WaterProbe { bool any; float surface_y, floor_y; };      // water volume test at the body's x,z
struct Swim { enum { Dry, Wade, Surface, Under } st; float depth, breath, breath_max, stroke_t; float yaw_rate, pitch; };
each 60 Hz step:
  w = water_at(p.xz); depth = w.surface_y - p.y (feet)
  st transitions (hysteresis):  Dry/Wade -> Surface when depth > 1.25 m (chest); Surface -> Wade when depth < 0.85 m
                                 Surface -> Under on dive press;  Under -> Surface when head (p.y+1.6) > surface_y
                                 airborne & depth > 1.0 -> Surface with vel.xz *= 0.25, vel.y *= 0.5 (splash)
  Surface: planar mover, speed 0.55-0.8 of run; vel.y = spring toward float depth (k, damping); stroke pulses
  Under:   yaw_rate -> stick.x*max (accel), pitch -> stick.y*80deg (step), speed -> stroke pulses, drag,
           vel = dir(yaw,pitch)*speed + buoy; buoy = +0.4 m/s if near surface, -0.6 m/s if idle deep
  move: collide as normal (one capsule); floor hit -> pitch >= floor slope; ceiling -> pitch down
  breath: head under -> breath -= dt (after a grace), else breath = min(max, breath + refill*dt)
          breath <= 0 -> hp -= 1 every 1 s (or die at once, per game rule)
  exit: Surface at a bank whose top is < 0.6 m above the surface -> climb-out (reuse the ledge climb)
        Surface + jump + pitch >= 0 -> vel.y = jump speed (smaller than land jump)
camera: at Surface keep cam above surface_y + 0.3; Under for > 1 s or deeper than 4 m -> behind-and-level cam;
        back to normal when shallower than 2 m (hysteresis)
```

## 4. Numbers that make it feel right
SM64 (30 Hz, 100 units = 1 m, converted):
| What | Value |
|---|---|
| body clamp at the surface | 0.8 m below surface line (head out) |
| entry | when 1 m under; forward x0.25, vertical x0.5 |
| "near surface" band | 4 m |
| buoyancy | +0.38 m/s near surface; -0.6 m/s idle deep; 0 stroking deep |
| max swim speed | 8.4 m/s; decay 0.5 per frame (4.5 m/s^2) above 4.8 m/s |
| stroke | 14 frames (0.47 s); +0.15 m/s per frame early, +0.45 m/s per frame late |
| stop | forward speed falls 9 m/s^2 when idle |
| yaw rate | up to ~105 deg/s, with inertia; bank = 8x yaw rate |
| pitch | up to ~88 deg; changes 84 deg/s (42 when nose down) |
| jump out | 18.6 m/s up |
| drain / refill | refill band 1.4 m under the surface; drain 1 segment / 8.5 s (68 s full); refill 1 segment / 0.33 s |
| camera switch | deep cam below 8 m, surface cam above 4 m |
OoT (20 Hz, relative units): swim on 56 / off 36 / float 44.8 (feet depth); dive sink 2 per frame; dive limit 120/240/360; rise 4 + 0.018 x depth, max 8; breath grace 4 s weighted, 15 s free; countdown = half the health in seconds (8 s per heart).
Jak: swim 7 m/s, dive 5 m/s, dive needs 2 m, swim jump 5 m.
Ours today (`sandbox.cpp _move`): in water speed x0.55, fall capped at -2 m/s, jump swims up at 2.4 m/s, no breath; `game.cpp` has no water.

## 5. Edge cases and pitfalls
- Use hysteresis on every threshold (swim on/off, camera switch) or the state and the camera flicker at the boundary.
- Measure depth from the feet but breath from the head; a tall body standing on a shallow floor must not drown.
- Clamp at the surface by position (SM64) rather than by force alone, or fast rises overshoot into the air and the swimmer pops out and falls back.
- A ceiling inside water (a tunnel) with headroom smaller than the body must cancel the move, not push through (SM64 cancels the step).
- Fall damage must be zeroed on entering water (the sandbox already does `_fall = 0`).
- Breath refill must not be instant if the HUD shows it; refill fast but visibly. Do not reset the drowning countdown just by touching the surface for one step - require the head out for a short time (0.2 s).
- Water volumes and moving water: currents add to the step vector, not to the swimmer's own speed, or the stroke cap hides them.
- Drowning while held by a cutscene, dialogue or the death screen must pause.

## 6. How it sits in Ore Engine
- Fixed levels (`game.cpp`): add water as data, `"water": [{"centre","size","surface"}]` boxes in the record (like Solid), plus `gen` lakes later; `water_at(x,z)` returns the surface height. Extend `Game::_move` with the Swim struct (same state machine as the platformer note); `move_and_slide` stays the collider.
- Block sandbox (`sandbox.cpp _move`, `_wet`): `_wet` only checks the feet and chest blocks; add `_depth(p)` by scanning the water column above the feet (cheap voxel reads) so Surface vs Under is known; keep the existing slower speed and upward swim on jump as the Surface rules, add pitch steering only when Under.
- Breath belongs in `Survival` (`survival.cpp`): `breath`, `breath_max` (seconds), `_drown_t`; tick only when not `dead` and not sleeping; at 0 call `hurt(1)` once a second (direction-less, so no knock back) so the existing death, pile and wake code stays as it is. HUD: a bar beside hunger in `hud.cpp`, shown only when breath < max.
- Camera: the surface clamp and the deep switch live in the follow camera's step (60 Hz), interpolated at draw.
- The auto-player (`_bot`, `sandbox_bot.cpp`) must treat deep water as costly cells and surface when breath < 40 %.

## 7. Test idea
`--sim sandbox_checks` additions (or `--sim feel swim`):
- Drop the player into a 6 m deep pool: within 2 s the state is Surface, head (y+1.6) between 0.1 and 0.5 m above the surface, vertical speed |vy| < 0.2 m/s after 3 s. PASS.
- Hold dive 3 s: depth increases, then release: back to Surface within 4 s, no step above the surface by more than 0.3 m.
- Stay under with no input: breath reaches 0 at breath_max +/- 1 step, then hp falls 1 per second; surface: breath back to max within 3 s and hp loss stops.
- Stand on a floor 1.0 m deep: state stays Wade for 10 s (no flicker: zero state changes).
- Walk into a bank 0.4 m above the surface: on land within 2 s.
- Camera: never below the surface while state is Surface (every step).
