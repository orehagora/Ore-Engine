# Third-person action combat (lock-on, stamina, roll, swings, guard, parry, poise, hit-stop)

Sources read (licences): zeldaret/oot (none stated), zeldaret/tww (CC0), zeldaret/ss (CC0, stamina gauge only).
Feeds dark_souls.md section 9 code items 2-6, 12, 13 (mechanics 3, 5, 7, 8, 9, 13, 15, 18, 20).

## 1. What it must do for the player
One button locks onto the best foe in front (camera frames both; press again for the next foe). Swings, rolls,
blocks and sprint cost stamina; an empty bar briefly stops you. A roll is safe for a short, learnable slice. Swings
hit only where the blade passes, in a window of their animation. Guard = chip damage plus stamina loss; a timed
parry staggers the foe; big foes ignore small hits until poise breaks. Each hit freezes the world a few frames.

## 2. How shipped games do it
**Ocarina of Time** (zeldaret/oot, none stated; logic runs 20 updates/s, roughly 40 units per metre, adult hero ~68 units tall)
- Target search (`src/code/z_actor.c`, the attention search and range table): each update it walks actor lists in a
  fixed category order, bosses then enemies then props, and only looks at the rest if no boss/enemy qualified.
  A candidate must be alive, flagged targetable, inside its per-kind range (a table of ten range classes, each with
  a search radius and a larger leash radius), roughly on screen (with a margin), and not hidden behind level geometry
  (one line test from the player's focus point to the target's focus point; surfaces projectiles pass through do
  not block). Not yet locked: only foes within about 60 degrees of the player's facing count, nearest wins.
  Already locked: candidates within 90 degrees count, and their distance is scaled down by up to 40% the more
  straight ahead they are, so "next target" prefers what you face. A per-actor priority number is a fallback
  used only when no plain-nearest candidate exists; the current target is given a fixed priority so it stays sticky.
- Lock state (`ovl_player_actor/z_player.c`, the lock-on update): pressing lock with a candidate starts a short
  timer (15 updates counting down to 5). While above 5 the leash is ignored, so the lock settles even if you are
  moving away (0.5 s). Afterwards the lock drops when the target leaves its leash range or stops being targetable.
  Pressing again while locked jumps to the "next" candidate (the best one that is not the current); holding the
  stick backwards hides the next-target arrow so you can escape a loop. Two styles: hold-to-lock and toggle.
  No candidate: the press just snaps the camera behind the player ("parallel" mode) and strafing still works.
- Lock camera (`src/code/z_camera.c`, the battle camera; values in `z_camera_data.inc.c`): look-at point moves
  between the player's head and the target; eye distance 180 units (~4.5 m), field of view 50; the camera swings
  sideways from 10 degrees (target far) up to 80 degrees (target close) so both stay framed; pitch blends 0->10
  degrees by distance. On a target change it restarts its blend-in rather than snapping.
- Roll and dodges (`z_player.c`, the roll action and sidestep set-up): the roll animation plays at 1.25x; on its
  8th animation frame the player gets a 10-update invulnerable timer (~0.5 s, starting ~0.32 s in); other actions
  may cancel it from frame 15; it ends at frame 20 (~0.8 s). Speed is 1.5x the stick's walking speed, minimum
  3 units/update; into a wall within 45 deg at speed >= 7 it bonks back. Side-hop 8.5 (up 3.5), back-flip 6 (5.8).
- One timer, two meanings: negative = "invulnerable" (dodge: hits register, damage and knock-back skipped),
  positive = "intangible" (after a hurt, 20 updates = 1 s, the body is not in the hit test). A hurt never
  shortens a dodge window.
- Sword volume (`src/code/z_player_lib.c`, weapon info update): blade base/tip from the hand bone; two quads span
  LAST update's base/tip to THIS update's (a swept ribbon); the first live update only records. Armed only in each
  swing's [first, last] frame pair from a table (e.g. 1..4); "nearest only" keeps the closest body per update.
  Three same-direction swings in a row make the third the combo finisher.
- Hit test (`src/code/z_collision_check.c`): attackers and bodies register into separate lists each update; every
  attacker is tested against every body that shares a side (player/enemy/other) and at least one damage flag. A
  body marked "hard" makes the hit bounce: both are flagged and the attacker recoils (speed -18) instead of dealing
  damage; that is how the raised shield works (a quad on the arm registered as both attacker and hard body).
  A blade tip that meets level geometry gives sparks and a smaller recoil (-14).
- Hit-stop: a sword hit sets a global one-update freeze; while it counts, the play loop skips collision and
  every actor update (the frame still draws). Freeze magic sets a per-actor freeze timer equal to its damage.

**The Wind Waker** (zeldaret/tww, CC0; 30 updates/s; ~100 units per metre: fall checks use metres x 100)
- Parry (`src/d/actor/d_a_player_battle.inc`): each enemy exposes a small "counter window": attack kind (0 = none,
  1-4), start frame, end frame, its current animation frame, and a max distance. When locked on, sword drawn, not
  guarding, within that distance and the enemy frame is in [start - 1.5, end), the action button shows a parry
  prompt. Pressing it once the enemy frame reaches start launches a counter chosen by the attack kind: leap over
  and strike from behind (jump arc solved from height and gravity), roll in an arc to the foe's side and spin-cut
  (circle around the midpoint between player and a point one body radius behind the foe), a vertical jump strike,
  or a free combo finisher. Counters are full moves with their own hit params, not a damage multiplier.
- Swings (`src/d/actor/d_a_player_sword.inc`, values in `d_a_player_HIO_data.inc`): a counter rises with each
  chained swing; the stick direction relative to the locked target picks the swing (forward stab, left, right);
  the 4th swing is a finisher, 5th-6th special extras. Normal swing damage 1 (2 with the strong sword), finishers
  2 (4); hit capsule radius 20 units normal, 50 for finishers. Basic swing: animation rate 1.2, plays frames
  4->19 (~0.42 s), blade live on frames 5-11 (~0.03-0.19 s after the press), may chain into the next swing after
  frame 16 (~0.33 s), forward lunge at frame 6 of 10 + 0.2 x current speed. Holding attack during a swing queues
  the next; a hit on a shield-type collider plays a recoil animation instead.
- Difference: OOT times windows on the player's own animation; TWW also reads the ENEMY's frame to open a window.

**Skyward Sword** (zeldaret/ss, CC0): only the stamina gauge screen is decompiled (`src/d/lyt/meter/
d_lyt_meter_ganbari_gauge.cpp`; no drain rates). Warn <= 30%, critical <= 10% (3x pulse); at 0 an exhausted state
lasts until 100% (hard lockout); the gauge hides 30 updates (0.5 s) after full.

## 3. The technique in our words
```
struct Fighter {            // the player now; later humanoid creatures too
  float stamina, stamina_max = 100, regen_wait = 0; bool exhausted = false;
  float dodge_t = 0, hurt_t = 0;     // dodge = damage ignored; hurt = not tested at all
  float guard_t = -1;                // seconds since guard raised (<0 = down)
  MobId lock = NONE; float lock_settle = 0;
  Move* move = nullptr; float move_t = 0; int chain = 0; bool queued = false;
  glm::vec3 blade_a_prev, blade_b_prev; bool blade_live = false;
  std::vector<MobId> hit_this_move;  // one hit per target per move
};
struct Move { name; stamina; dmg; poise_dmg; t_end; t_live0, t_live1; t_chain; t_iframe0, t_iframe1;
              lunge; blade_len; radius; parryable; }      // data in a moves table per weapon class
```
Fixed 60 Hz step, in order:
1. `freeze_steps > 0`: decrement, skip rules 2-8 (draw keeps the held pose; interpolation alpha stays 1).
2. Lock: on press, `best_target(cone=60, weight=none)`; when locked, press = `best_target(cone=90,
   weight=0.6..1 by angle, exclude=lock)`. Score = dist^2 x weight; reject if out of range, behind a solid box
   or voxel (one ray eye->target chest), or off screen. Drop if `dist > leash` after `lock_settle` (0.5 s) ends.
3. Start actions: a move starts only if `stamina > 0 && !exhausted` (allow going negative on the last action,
   the souls rule: you can always finish one swing) and the current move is past `t_chain` or idle; queue one press.
4. Advance `move_t`; inside [t_iframe0, t_iframe1] set `dodge_t`; root motion/lunge into the mover.
5. Blade sweep when `t_live0 <= move_t <= t_live1`: blade base/tip from the hand bone (or a fixed arc for
   bodies without bones: yaw sweeps from -a to +a across the window); test the quad (prev base, prev tip, tip,
   base) as two triangles against every mob capsule (`kr`, `kh`); keep the nearest new hit per step.
6. Resolve each hit, defender side first: parry window? guard cone (front 120 degrees)? hurt_t? dodge_t? Then
   damage, poise, knock-back, `freeze_steps = heavy ? 6 : 3`, sfx, motion "hit".
7. Mob poise: `poise -= poise_dmg`; at <= 0 cancel `wind`, mode "stagger" for 1.0 s, refill poise.
8. Stamina: after any spend `regen_wait = 0.6`; then `+= regen * dt` (guarding regen x0.3); at 0 set
   `exhausted` until it refills to 100% (SS rule) or to 30% (gentler; pick one, ours to tune).
Parry: player's parry move has live frames [0.05, 0.20] s. A creature's telegraphed attack exposes
`{kind, open = windup - 0.25, close = windup}` against its `wind` timer (TWW rule: the defender reads the
attacker's clock). If the blow lands while the parry is live and the attack is parryable: no damage, attacker
staggered 2 s and flagged `riposte` (next hit x3).

## 4. Numbers that make it feel right
- Lock search half-angle 60 deg, switch cone 90 deg, ahead-weight down to 0.6; settle 0.5 s; leash ~1.5x range.
- Lock camera: ~4.5 m back, FOV ~50, sideways swing 10->80 deg as the target gets close, pitch 0-10 deg.
- Roll ~0.8 s; i-frames ~0.32-0.82 s into it (~0.5 s long), cancel after ~0.6 s; 1.5x walk speed (min ~1.5 m/s).
- Post-hurt intangible 1.0 s (OOT); boss post-hit grace 0.5 s (see boss note).
- Light swing ~0.42 s total, live ~0.03-0.19 s after the press, chain after ~0.33 s; heavy = ours: ~2x time,
  2x damage, 2x stamina. Finisher on the 4th chained swing, 2x damage. Swing radius ~0.2 m (normal), ~0.5 m (finisher).
- Parry prompt opens ~1.5 attacker frames (~0.05 s) before the attacker's window; window tied to the windup end.
- Hit-stop: OOT 1 update (= 3 of our steps); we use 3 steps light, 6 heavy, 10 on a parry or kill.
- Stamina (ours, no source gives drain rates): 100 max, light 15, heavy 30, roll 20, block hit 10 + dmg x2,
  sprint 12/s, regen 45/s after 0.6 s; warn at 30%, critical at 10%.

## 5. Edge cases and pitfalls
- Point-sampling the blade misses foes; sweep prev->now, and reset prev on the first live step (else the sweep
  starts from the last swing's pose). One hit per target per move, else a slow swing hits 6 times.
- Keep dodge (hit registers, no damage) apart from hurt grace (not tested at all); a hit never shortens a dodge.
- Lock search must ignore the current target when switching, or it re-picks itself (OOT's arrow-hover split).
- Release the lock when the target dies or teleports (`Mobs::teleport`); OOT only hides the reticle off screen.
- Hit-stop must freeze timers too (cooldowns, `wind`, i-frames) or windows shrink by the freeze length.
- A swing hitting a solid box/voxel first should recoil and not reach a foe behind the wall (OOT tip line test).
- Stamina at exactly 0 with a queued press: decide once (allow one action into negative) and test it.

## 6. How it sits in Ore Engine
- New `engine/game/combat.h/.cpp` (`Fighter`, JSON moves table, `best_target`, `sweep_hits`, `resolve_hit`), run
  in the fixed step: `Game::physics` beside `_move` (walking sim) or `Sandbox::tick` before `Mobs::update`.
- `Survival::hurt`: return early on `dodge_t > 0 || hurt_t > 0`, guard/parry before damage, set `hurt_t = 1.0`.
- `Mobs::hurt`: poise, stagger (cancel `c.wind`/`c.pending`), riposte multiplier. `Mobs::_attacks`/`_boss`: when
  `c.wind` starts, publish the attack's `"parry": [0.25, 0]` window; `_strike` asks combat about parry/guard.
- `best_target` reuses `Mobs::pick`'s capsule test plus `Voxel::ray` / box rays for sight.
- Camera: lock mode on the `game.cpp` follow camera (look-at between head and target, swing as above, wall push-in).
- Hit-stop: `Game::freeze_steps`, `Game::physics` returns early; the 90 Hz draw repeats the pose. HUD: stamina
  bar under health, reticle, warn/critical pulse (`hud.cpp`).

## 7. Test idea (`--sim combat_checks`, new section in `sandbox_checks.cpp` or `sim_box.cpp`)
- Lock: foes at 30 deg/5 m, 70 deg/3 m, 10 deg/9 m behind a wall -> lock picks the 30 deg one; switch picks the
  70 deg one (inside 90); the walled one never; walking 1.6x range away drops the lock after 0.5 s, not before.
- Roll: strike at 0.45 s into a roll -> hp unchanged; at 0.15 s -> drops. 2nd hit at +0.5 s ignored, +1.1 s counts.
- Sweep: foe radius 0.3 m placed between two consecutive blade poses 40 deg apart -> exactly 1 hit; same swing
  over 3 overlapping foes -> each hit once; a swing whose live window has passed -> 0 hits.
- Stamina: at 10 a 15-cost swing runs once (-5), the next is refused; after 0, `exhausted` holds until 100%.
- Parry 0.1 s before a parryable slam -> hp unchanged, mob "stagger" >= 1.9 s, next hit 3x; 0.5 s early -> hurt.
- Hit-stop: on a hit `freeze_steps` = 3 and mob `wind`, cooldowns and `move_t` stay unchanged for those steps.
