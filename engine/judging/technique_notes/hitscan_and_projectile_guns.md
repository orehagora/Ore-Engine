# Hitscan and projectile guns

Sources: n64decomp/perfect_dark (MIT), n64decomp/007 (no licence stated). Read only, nothing copied.
Feeds counter_strike.md rows M12-M17, M19, M20, M28 and build items 2 and 8.

## 1. What it must do for the player
- Pull the trigger: the shot lands at once along the crosshair (hitscan), with a fire rate, a magazine, a reload.
- Being careful pays: first shot or crouched is accurate, holding the trigger or running sprays.
- A head hit is worth much more than a leg hit; a thin crate or a body does not always stop a bullet.
- Thrown / launched things fly on an arc, bounce, settle, and blow up with damage that falls off with distance.

## 2. How shipped games do it
**Perfect Dark** (`src/game/invitems.c` weapon data, `bondgun.c` firing and spread, `prop.c` shot tracing,
`chraction.c` damage by body part, `explosions.c`, `propobj.c` projectile flight; MIT).
- *Weapons are data.* Each gun has up to two fire modes. A shoot mode holds: damage, spread, recovery time between
  single shots (frames), recoil look values, impact force, a noise setting (see the bot-brain note) and a
  penetration count. Automatic modes add a start and max rounds-per-minute (it can spin up). Projectile modes add
  launch speed, a slowdown, a travel distance, a fuse timer and a bounce keep-fraction. Ammo types hold the
  magazine size (30 default) and the reload animation; the reload time is the animation's length.
- *Spread.* Shots leave from the crosshair point plus a random offset on the screen. Each axis gets
  `(r1 - 0.5) * r2` with two uniform randoms: zero-centred, peaked, never over half the spread. The size is the gun's
  spread x 120 / vertical fov (so zooming tightens it in world terms), x0.25 for the first shot of a burst on guns
  flagged for it, x0.5 when fully crouched, x1.5 when dual-wielding. There is NO bloom from moving or sustained fire
  in either game; recoil is visual (the gun model kicks by a random amount on the frame it fires) plus a small
  aim slide on some guns.
- *Tracing.* The shot collects up to 10 hits along the ray, sorted by distance, each flagged "slows the bullet"
  (bodies, most objects) or "bulletproof" (stops it), glass slowing nothing. Penetration N means the bullet passes
  through N-1 slowing things: when an Nth is found, the furthest slowing hit is dropped and the shot length cut to
  it. Level walls always stop it. Every kept hit gets damage.
- *Body parts.* Bodies have hit boxes per part (feet, shins, thighs, pelvis, torso, head, hands, forearms, upper
  arms, plus "gun" and "hat"). Multipliers: head x4 (and a per-mode headshot scale), torso x2, everything else x1,
  gun and hat x0 (shooting a hat off is a reaction, not damage). Generic damage (blasts) is counted as torso at
  half, so x1. A head hit flinches the head; part sets the hurt / death animation.
- *Explosions.* A type table: start size, growth rate, inner size, blast radius, damage radius, duration, damage.
  The damage radius grows from the blast radius to the damage radius over the duration. Falloff is per axis: for
  dx, dy, dz take `1 - |d|/R`, use the smallest, square it, x damage x 8. Full damage plus a sideways shove on the
  first frame; afterwards 5% of that per frame while you stay inside. Objects use a gentler `0.3 + 0.7 x frac`.
  I saw no wall test between blast and victim in that code (boxes overlap only).
- *Projectile flight.* Unpowered things fall at about 10 m/s^2 (half for light ones), position stepped with the
  average of old and new vertical speed. On a hit: reflect, `v -= (1 + e) (v . n) n` with keep-fraction e
  (0.05 default, 0.3 for the bouncy launcher grenade); after 6 bounces, or when the upward speed after a ground hit
  is under ~1.3 m/s, it settles. A fuse timer (20 s on the launcher example) or contact sets it off.
- *Bots firing* (`bot.c`): an automatic gun fires when a per-hand next-bullet timer is <= 0; single-shot when ready.
**GoldenEye 007** (`src/game/gunfire.c`, `chraction.c`; none stated): the same spread formula and 120/fov scale
with the first-shot x0.25 rule, but no crouch or dual factor; the same head x4 / torso x2 / gun-hat x0 table.
Extra: punches and pistol-whips do x0.125 from the front, x0.25 from the side, x0.5 from behind unless the target
is standing idle (back-stab rule ready-made for the knife).

## 3. The technique in our words
```
struct GunData { float dmg, rpm, spread_deg, move_add, air_add, crouch_mul=0.5f, bloom_per_shot, bloom_max,
  bloom_back /*deg/s*/, first_mul=0.25f, head=4, body=1.5f, limb=1, range=80; int mag, pierce=1;
  float reload_s, noise_max, noise_step; std::vector<glm::vec2> recoil; /* pitch,yaw deg per shot */ };
struct GunState { int in_mag; float next_t=0, reload_t=0, bloom=0; int burst=0; };
```
Per 60 Hz step, per body holding a gun:
1. `bloom = max(0, bloom - bloom_back*dt)`; if `!trigger`, `burst = 0` (recoil pattern restarts).
2. Reloading: `reload_t -= dt`; at 0 move rounds from the bag (`box->take`) into the magazine.
3. If trigger and `now >= next_t` and `in_mag > 0`: `next_t += 60/rpm` (keep remainder so 900 rpm is exact at
   60 Hz: 15 a second = one every 4 steps), `in_mag--`, then fire:
   - `cone = spread_deg + bloom + move_add*speed/run_speed + (air ? air_add : 0)`, x crouch_mul, x first_mul if
     `burst == 0`. Offset: yaw and pitch each `(u1-0.5)*u2*cone*2` (PD's peaked shape).
   - Aim = view + `recoil[min(burst, size-1)]` (camera also kicks by it, then eases back) + offset.
   - `bloom = min(bloom_max, bloom + bloom_per_shot)`, `burst++`, push a Noise event.
4. Trace: walk the ray, collect every body hit and every wall hit up to `range` (walls from voxels / Solid boxes),
   sort by distance. `left = pierce`; for each hit in order: body -> damage x zone, `left--`; thin wall
   (thickness <= wall_pierce) -> `dmg *= 0.5`, `left--`; thick wall -> stop. Stop when `left == 0`.
5. Zone: in the body's local height `h01 = (hit.y - feet) / height`: `> 0.82` head, `> 0.45` body, else limb.

Projectiles reuse the arrow path: `v.y -= g*dt; p += v*dt`, segment test with `pick` and the world; on a wall,
reflect with e and damp tangential speed x0.8; settle after 6 bounces or `|v| < 1.3`. Blast: for each body,
`f = 1 - dist/R` (sphere, simpler than PD's box), `dmg = max_dmg * f*f`, skip if a ray from blast to the body's
chest hits a solid (our choice; PD did not), shove along the line.

## 4. Numbers that make it feel right
PD units are 1 cm, 60 frames a second. Spread S on a 240-line screen at 60 deg fov reaches about S x 0.28 deg at
most (worked out from the formula; treat as approximate): pistol S=1 (0.3 deg), sub-machine gun S=9 (2.5 deg),
shotgun S=30 (8 deg, many pellets at 0.6 damage each). Single-shot pistol recovery 16 frames (0.27 s). Automatic
900 rpm (15/s). Magazine 30 default. Head x4, torso x2, limbs x1 (PD and 007). Gravity ~10 m/s^2 (5 for light).
Bounce keep 0.05-0.3, settle under ~1.3 m/s or 6 bounces. Blast example (mid type): blast radius 1.0 m growing
to a 2.0 m damage radius over 0.75 s; big types 1.5-2 m to 2.8-4 m. Damage falloff squared.
For the counter_strike target add our own (not from these sources): bloom 0.4-1 deg/shot, recovery 6-10 deg/s,
run penalty 2-6 deg, air penalty 10 deg; head x4, body x1, legs x0.75 (that game's rule, owner to confirm).

## 5. Edge cases and pitfalls
- Fire timer: accumulate `next_t += period` (not `= now + period`), else high rpm drifts at 60 Hz.
- Cap shots per step at 2 so a lag spike cannot dump a magazine in one step.
- Ray starts at the eye: the gun muzzle is drawn elsewhere; trace from the eye, draw the tracer from the muzzle.
- Never hit yourself: skip the shooter's own box (PD sorts hits; we skip by id).
- Zone by height fails for crouched or fallen bodies: use the body's current height, not the kind's `h`.
- Penetration must never pass a thick level wall; only marked thin pieces (crates, doors, plates).
- Bounce reflection on a voxel corner can push inside; nudge out along the normal by 0.02 m after reflecting.
- Blast through walls: PD had no occlusion; we want one ray, or grenades kill through walls.
- Reload cancelled by switching guns: keep `in_mag`, drop `reload_t`.

## 6. How it sits in Ore Engine
- `Mobs::pick(from, dir, reach)` (creatures.cpp) is already a hitscan against creature boxes. Extend it to return
  every hit (`std::vector<Foe>` sorted, plus the hit point) and add the hit height so the zone can be worked out;
  keep the old nearest-only call for the bow (`Bow::_fly` uses it per step).
- `Mobs::hurt(c, dmg, from, knock)` takes the final damage; the zone multiplier is applied before the call.
- The player as a target: today bolts test the player by hand in `Mobs::_fly`; give the player a body box in the
  same list so bot shots and player shots run through one trace.
- Walls: `box->vox.ray` in the sandbox; the box-level shooter needs a ray against Solid boxes (centre, size, yaw)
  with a per-box `thin` flag from level data.
- New `engine/game/gun.cpp/.h` beside `bow.cpp`, same shape as `Bow`: `init` reads gun data from items JSON
  (`rpm`, `mag`, `spread`, `recoil` list ...), `tick` on the 60 Hz step, ammo from `box->take` like `Bow::arrow`.
- Grenades: `Bow::_fly` / `Mobs::_fly` arcs plus bounce; `Bow::_burst` grows a falloff and a wall ray and also hurts
  the player and team (today it never hurts the player).
- Crosshair gap and tracers are drawn at 90 Hz from `GunState` (read only).

## 7. Test idea
`--sim gun_checks` (new, beside `sandbox_checks.cpp`), seeded, one standing target box at 20 m:
- 900 rpm held 2 s at 60 Hz: exactly 30 shots (+-0), magazine empties at shot 30, reload takes `reload_s` +-1 step.
- 200 first shots: 95% within `cone*first_mul`; 200 shots while moving at run speed: mean error > 2x standing.
- Aim at head height: damage = 4x a body hit; at shin height = limb value.
- Target behind a thin crate with pierce 2: hit for half damage; behind a thick wall: no hit.
- Grenade thrown at a wall 5 m away: comes back (vx changes sign), settles within 4 s, never ends inside a solid;
  blast at 0.5 R gives 25% of max damage, a body behind a wall gets 0.
</content>
</invoke>
