# Status effects over time (poison, burn, slow, buffs) as one system

## 1. What it must do for the player
- Hits, puffs, potions, food, sunlight and boss attacks can put a lasting condition on the player or a creature:
  damage over time (poison, burn, wither), healing over time, slow / haste, stronger / weaker hits, can't act.
- The player sees each one (HUD icon with time left, a tint or flame on the creature), knows how it ends (timer,
  water puts fire out, milk/cure clears all) and can't be stun-locked or killed by a stacking bug.
- The same rules serve real-time games (60 Hz steps) and turn games (one tick per turn, e.g. the card game).

## 2. How shipped games do it
**OpenMW** (Morrowind engine reimplementation, GPL-3.0). Read `apps/openmw/mwmechanics/activespells.cpp/.hpp`,
`spelleffects.cpp` (the per-effect apply step and removal), `magiceffects.hpp`, `spellresistance.cpp`.
- Each actor owns a list of *active sources* (one per spell / potion / enchanted item cast on it). A source holds who
  cast it, which item, flags (temporary, from equipment, stackable, permanent ability) and a list of *effect
  instances*: effect kind, optional argument (which stat), min/max magnitude, duration, time left, applied/remove flags.
- Separately each actor has an *aggregate table*: effect kind (+argument) -> summed magnitude. Gameplay code never walks
  the source list; it asks the table "how much slow / fire resistance / fortify strength do I have now".
- Per update: (1) drop expired instances and give back what they added to the table; (2) move *queued* new sources into
  the list (new casts are queued, never inserted while the list is being walked; a guard flag blocks re-entry);
  (3) for each instance, roll its magnitude, apply it, and write `new - old` magnitude into the table, so the table
  is always the sum of what is live; then time left -= dt.
- Two kinds of effect fall out of one rule: *rate* effects (damage health, restore health) multiply the magnitude by
  `min(time_left, dt)` each update, so the total dealt is exactly magnitude x duration however the frames fall;
  *state* effects (fortify, slow, resist) set a level that holds until removal. "Applied once" effects (a one-shot
  heal) fire on the first update and then only count down.
- Stacking: a non-stackable source cast again by the same caster from the same spell refreshes: the old instances get
  time left 0 (expire next update) and the new one is added; effects from different casters stack.
- Resistance: a resist/weakness effect in the table (plus a shield effect for elements) gives a percentage; for
  magnitude effects a random roll scales the magnitude down, for on/off effects it is all-or-nothing. Purges (cure
  poison, dispel) are queued predicates run between instances so removal mid-walk is safe.

**pokeemerald** (Pokemon Emerald decompilation, no licence stated). Read `src/battle_util.c` (end-of-turn trackers,
the "can this battler act" canceller chain), `src/battle_main.c` (turn order uses paralysis speed cut).
- Two tiers: one *major* status per creature, mutually exclusive, packed in one field (sleep with a turn counter,
  poison, burn, freeze, paralysis, bad poison with an escalating counter); and many *minor* flags/counters that can
  coexist (confusion, bound, seeded, taunted ...), most cleared when the creature leaves the field.
- Ticks happen at fixed points of the turn, in a fixed order, one creature after another in speed order: end of turn
  runs heal-roots, abilities, items, drain, poison, bad poison, burn, curses, binding, then counters (disable, taunt,
  drowsy). Each step that fires runs a small effect script (message, health bar) and the tracker resumes after it.
- "Before acting" checks run as a chain: asleep (count down, maybe wake), frozen (80% stays frozen per turn), ...,
  paralysed (1 in 4 loses the turn). Some checks are in the action, not the tick.

What differs: OpenMW is continuous time and generic (any effect x any stat, data-driven, summed table); pokeemerald is
discrete, hand-ordered, and uses exclusivity (one major status) as a design tool so effects stay readable.

## 3. The technique in our words
```
struct EffectKind {          // data: game/effects.json
  id; mode: rate | level | once | flag;   // rate = per second (or per turn), level = held modifier
  stat;                        // "hp", "speed_mul", "damage_mul", "can_act", "fire_resist"...
  stacking: refresh | add | max | independent;  max_stacks;
  group;                       // "major" -> only one of this group at a time
  tick;                        // 0 = continuous; else seconds (or 1 turn) between pulses
  cured_by: ["water", "milk"]; resist_stat; icon; tint;
}
struct EffectInst { kind; source_id; magnitude; time_left; pulse_t; stacks; applied_level; }
struct Effects {               // one per Mob and one on the player's Survival
  vector<EffectInst> live; vector<EffectInst> queued;
  map<stat, float> sum;        // aggregate: what the rest of the code reads
}

apply(target, kind, magnitude, duration, source):
  if target.immune(kind) return
  magnitude *= 1 - clamp(target.sum[kind.resist_stat], 0, 1)
  queued.push(...)                         // never mutate live while ticking

tick(dt):                                  // fixed 60 Hz step, or once per turn with dt = 1
  merge queued into live using kind.stacking (refresh: time_left = max(old, new);
     add: stacks = min(stacks+1, max_stacks); major group: replace or refuse)
  for e in live:
    if kind.mode == rate:
       if kind.tick == 0: amount = magnitude * min(e.time_left, dt); deal(amount) with fractional carry
       else: e.pulse_t -= dt; while e.pulse_t <= 0: deal(magnitude); e.pulse_t += kind.tick
    if kind.mode == level: new = magnitude * stacks; sum[stat] += new - e.applied_level; e.applied_level = new
    e.time_left -= dt
  remove expired (time_left <= 0) or cured: sum[stat] -= e.applied_level
```
- Readers: `speed *= 1 + sum["speed_mul"]`, `damage *= 1 + sum["damage_mul"]`, `if sum["can_act"] < 0 skip`. Clamp
  speed multipliers to [0.1, 3] so stacks of slow never freeze or reverse a creature.
- Damage over time goes through the normal hurt path with a flag "no knockback, no hit-stun, no armour" and a
  source id so kill credit and the stream's event ("poisoned by ...") still work.
- Environment cures: each step, standing in water calls `cure("water")` (puts burn out), rain on open sky likewise.

## 4. Numbers that make it feel right
- Pulsed DoT reads better than continuous: a hit and a red flash each pulse. Minecraft-like: poison 1 hp per 1.25 s,
  burn 1 hp per 1 s, wither 1 hp per 2 s for 10 s (our review's row). Poison never kills (stops at 1 hp); wither does.
- Turn games (pokeemerald): poison and burn take 1/8 of max health per turn (never less than 1); bad poison takes
  n/16 with n rising 1..15 each turn; sleep lasts 2-5 turns (rolled on apply); frozen thaws 1 in 5 per turn;
  paralysis loses 1 turn in 4 and cuts speed for turn order.
- Keep percent-of-max damage for turn games (scales with level); flat amounts for real-time (readable).
- Slow: 15% per stack, max 4 stacks. Refresh on re-apply instead of adding duration, or chains become permanent.

## 5. Edge cases and pitfalls
- Adding/removing while iterating (an effect that applies another, a death that clears all): queue both, as OpenMW does.
- Always remove by subtracting the stored applied amount, never by recomputing it; if a multiplier changed in between,
  recomputing leaves drift in the sum. On load, rebuild `sum` from `live` rather than saving it.
- Rate effects at variable dt: clamp the last slice to time left or the total overshoots; carry fractions of hp.
- Death during a tick: stop ticking that target the moment hp hits 0; don't fire further pulses or "cured" events.
- Order matters in turn games: fix it in data (list order) so a heal before poison is stable and testable.
- Exclusive major statuses avoid unreadable combinations; minor ones need a clear-on-leave rule (a pet leaves, the
  realm changes, the player dies -> clear all, except "curses" marked persistent).
- Immunity per kind (fire creatures vs burn, undead heal from harm) belongs in kind data, not code branches.

## 6. How it sits in Ore Engine
- New `engine/game/effects.cpp/.h`: the structs above plus `Effects::tick(double dt, Hooks&)`; hooks call back into
  `Survival::hurt` / `Mobs::hurt` with a no-knockback flag. Data in `game/effects.json` (our own names).
- `Mob` (sandbox.h) gains an `Effects fx;` replacing the ad-hoc `burn` timer: `Mobs::_sun` becomes
  `apply("burn", ...)` while lit; `Mobs::update` calls `c->fx.tick(delta)` right after `_think` and before `_move`;
  `_move` multiplies `speed` by the speed sum. Data attacks (`_attacks`, `_strike`, `area`, bolts) gain an optional
  `"effect": {"kind": "poison", "mag": 1, "secs": 6}` entry.
- `Survival` gains `Effects fx` ticked in `Survival::tick`; the HUD (`hud.cpp`) draws a row of icons with seconds left
  and tints the screen edge for burn / poison. `motion.cpp` can show the flame boxes the burn already uses.
- Turn games (card game) call `tick(1)` at fixed turn points; `kind.tick` in turns. Same struct, no second system.
- All on the 60 Hz rule step; cost is a few instances per actor, nothing on the render thread. Save `live` in
  `Mobs::save` / `Sandbox` save JSON; rebuild sums on load.

## 7. Test idea
`--sim box_fight` script additions (sim_box.cpp):
- Apply poison mag 1, period 1.25 s, 10 s to a 20 hp creature: after 10.0 s at 60 steps it has exactly 12 hp
  (8 pulses), never fewer than 1 hp for "poison never kills".
- Apply slow 15% three times from the same source with refresh stacking: speed sum = -0.45, and 0 again within one
  step of expiry; `sum` equals the value rebuilt from `live` after every step (invariant check each tick).
- Burn then stand in water: burn gone the same step; save mid-effect and load: hp after a further 5 s matches the
  unsaved run to the hp.
- Turn mode: bad poison on 160 max hp deals 10, 20, 30 ... over successive turns.

Sources: OpenMW (GPL-3.0), sparse clone of `apps/openmw/mwmechanics` and `components/esm3`, 11 MB; pokeemerald (no
licence stated), clone shared with the turn-based note. Read for technique only; nothing copied.
