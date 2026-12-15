# Plug-and-play mechanics: the design

30 Nov 2026. From a planning agent's read of the code, with the owner's decisions applied by the main session
(Judge). Target, in the owner's words: "all the mechanics should be toggleable in any game and have no overlap with
other mechanics ... the plug in plug out style of play ... the code as simple and as little overlap as possible."
Decisions: clean first (old prompts' results may change where intended and explained); a mechanic works in every
mode where it makes sense, else "does not apply"; agents on the Judge's model write the core, Modeller agents move
mechanics onto it; all other code work is frozen until the core lands.

## What the code is today (corrections to earlier summaries)

- Hand-written lists in `engine/game/game.cpp`: about TWENTY, not six: prepare (with a nested fill chain of 7),
  load_record setup (~70 lines), `free_all`, `_reset`, delta scaling, the step before the block-world return (~25),
  the steer chain (~30), the after-move list (~20), the `_move` speed product (9 factors) and gravity factors,
  `trav->air`, the `_bot` aim chain, the `goal()` aim chain, `process`, `draw` (~35), `save` (~36), `load` (~36,
  order matters: sections before race), `plan` (~50), `Watch::frame` notes (13), `key_actions` live lambdas (~110
  rows), `modal()`. `hud.cpp` and `sandbox.cpp` also call into mechanics themselves.
- 69 `shared_ptr` lines in `game.h`. Ten of those members have 2,142 direct `g.<member>` uses in 117 files (mostly checks).
- The unit in code is a MODULE, not a mechanic: about 70 modules carry the 456 ids; `extras_a` .. `extras_k`,
  `standin` and `xd` each bundle 7-15 mechanics behind `has(key)`.
- The block world: about 25 ticks run before `if (box) {...return;}` (`game.cpp` about line 984) and do run there;
  the steer chain, the after-move list, extras e-k, standin, xd, pack, life, talk, versus, build, cursor never do.
  The block world has no `want` (its body is driven by `Sandbox::_move` and its own bot's tasks).
- Already shared: health (`Survival` serves both worlds), guns (one file with `g.box ?` branches), drops
  (`Mobs::_drop`), shop row shape and `bag_*`. `NavWorld` is a real interface (`VoxNav`, `ArenaNav`).
- No gate watches game step order. `parity.py` and `chat_parity.py` test prompt-to-record and chat rows only
  (`ore_tests` links no game code). Step order is guarded only by hand-written assertions in `--sim checks` and
  `--selftest`. A TRACE GATE must exist before any list is touched.

## The core (written first, serially, by Judge-model agents)

### 1. Trace gate
`engine/game/trace.h`: `ORE_HOOK("name")` marks (a runtime flag, same binary). `--sim trace <dir>`: for every saved
game record and every mechanic's minimal record, a fixed seed, 900 auto-player steps + 300 scripted steps; per step
the hook order and a hash of `save()` + `plan()` + hud + events. Pin what is not deterministic (`tune.json` re-reads,
worker_busy, frame time). Two runs must be byte-identical. The baseline is the proof for every pure-refactor step.

### 2. Registry
```cpp
enum Phase { FILL, PREPARE, SETUP, START, FREE, DELTA_EARLY, DELTA, TICK_BOTH, TICK_WALK, STEER, SPEED, GRAVITY,
             AIR, AFTER, BOT_AIM, GOAL_AIM, FRAME, DRAW, HUD, SAVE, LOAD, PLAN, NOTE, KEYS };
struct Hook { Phase ph; int at; const char* name; /* one std::function variant per phase */ };
struct Mod  { const char* name; std::vector<const char*> keys; int worlds; const char* save_key;
              std::vector<const char*> needs, excludes; std::vector<Hook> hooks; };
const std::vector<const Mod*>& mods();            // game/mods.cpp: the one list
const std::vector<const Hook*>& phase(Phase p);   // sorted once
```
- Each hand-written list in `game.cpp` becomes `for (auto* h : phase(X)) ...`. Core lines that sit inside a list
  become `core.*` rows so their place is explicit.
- Order never comes from registration order (static-init order is undefined). STAGE 1 (pure refactor): `at` = today's
  position x 10, guards copied verbatim, trace byte-identical. STAGE 2 (clean): order comes from declared `needs`
  and a small set of named phases; rows whose order was an accident lose their `at`; each change that moves the
  trace is listed with why.
- State: a new mechanic adds NO member to `Game`: it lives in a store keyed by module (`g.get<Foo>()`). The 19
  `friend` declarations go to zero: they reach for six things, which become public core calls: `win()`,
  `linger(s)`, `remap()`, `want_level(rec)`, `path()`, `human()`. Existing members move into the store module by
  module as each is cleaned (a mechanical rename per module, done by the batch agents, checks included).
- Adding a mechanic afterwards: one file, one line in `mods.cpp`, one line in `CMakeLists.txt`, its catalogue entry
  and its check. No edit to `game.cpp` or `game.h`.
- Stays hand-written (it is the core, where order is logic): the state machine (loading, title, win, menu), the
  input source choice, `_bot` / path / stuck net, the win check, `_move`'s own physics and `move_and_slide`, the
  fall-out-of-world rule, key settling, save/load of core fields, `prepare`'s Level fields.

### 3. World interface (`game/host.h`, `host.cpp`)
Free functions that branch on the world, the way `Mobs` already does; not a new class hierarchy. Shared state lives
here, never in a mechanic.

| Function | Walking sim backed by | Block world backed by | Missing today |
|---|---|---|---|
| `ground(g, p)`, `solid(g, p, r, h)` | `floor_y` + level box tops, `Arena::hits` | `Sandbox::land_y`, `hits_box` | walking sim needs them WITHOUT an arena: move the floor and solid grid to `Game` |
| `sight(g, a, b)` | `Arena::clear` | voxel ray | a two-point voxel ray |
| `vel`, `on_floor`, `eye`, `aim` | `g.player`, yaw/pitch, orbit | the box's own | none |
| `mobs`, `spawn`, `remove` | `arena->mobs` | `box->mobs` | none |
| `life`: hurt, heal, dead, max | `arena->life` | `box->life` | walking sim without combat has none: give every game a `Survival` |
| `give`, `take`, `count`, `money` | `Pack` | `Sandbox::add/take/count` | block world has no money; walking sim without pack has no bag: one bag for every game |
| `drop(g, item, n, at)` | `Mobs::_drop` | `Sandbox::drop` | none |
| `event`, `flag`, `use_mine` | `Game` | `Game` | none |
| `add_solid`, `remove_solid` | level solids + remap | place or clear blocks | block world: whole blocks only |
| `win`, `linger`, `remap`, `want_level` | new public core calls | box equivalents | none |
| HUD slot | a HUD phase row | the box's HUD | missing in both: `hud.cpp` lays out per mechanic |

The block world gets a seat for steer-chain mechanics: an AFTER call from `Sandbox::tick` after its move, and an
input vector the box mover reads, so a mechanic written against `host` runs there without its own copy.

## The doubles (merge once the core is in; clean-first rules)

| Double | One implementation | Old keys |
|---|---|---|
| Air jump: platformer and traverse movers | one `jump-air` mechanic both movers call (count, refill on floor, event, sound) | migrated by the converter |
| Checkpoints: `progress` and traverse | `progress` owns the store and event; "teleport on fall" is one option of it | traverse's keys migrated |
| Climbing: tactical ropes and stance climb boxes | one climb level piece read by stances; tactical maps place it | tactical `ropes` migrated |
| Doors: pieces and tactical | the level piece door, with hit points and "shut each round" | tactical `doors` migrated |
| Breakables: crate and tactical door-break | one hit-points rule in pieces + physics; the head-bump prize block is a different mechanic and stays | none |
| Melee: `melee.cpp` and the block world's bare attack | `melee.cpp` through `host`; the bare attack becomes its simplest preset | block records migrated |
| Loot rarity, shops in the block world | lift the block-world refusal; give through `host`; shops use the one bag | none |

Old record keys are migrated ONCE by a converter over `library/prompts.json` and the level files (clean first), not
kept as permanent aliases. Live-rebuild save keys keep reading their old names for one release.

## Proof per mode
Eight mode templates as data (`library/test_modes/<mode>.json`: fixed level, walking world, tactical, top-down, side
view, forced scroll, screen, block world). `--sim prove <id> <mode>`: build template + the mechanic's record patch,
check it switched on, 120 s with the auto-player, then a scripted stretch pressing every live key action. Result:
proven (its proof event fired), built (live, no error), broken, no, or n/a (by hand). Results go in a `modes` field
per mechanic and `library/catalog/MECHANIC_WORLDS.md`. About 2,000 runs after n/a marks (guess), nightly, in
parallel; the normal gates run only pairs whose file changed plus a fixed smoke set. The planner (`runs_in`) reads
`modes` once it is filled.

## Order of work

Serial, one branch, `game.cpp` / `game.h` / `hud.cpp` / sandbox hook sites frozen for everyone else:
S1 trace gate. S2 registry skeleton + FREE / SAVE / LOAD / DRAW / FRAME / NOTE. S3 FILL / PREPARE / SETUP / START
(setup order feeds the random numbers: the riskiest step). S4 DELTA / TICK_BOTH / TICK_WALK (the block-world return
made explicit). S5 STEER / SPEED / GRAVITY / AIR / AFTER. S6 BOT_AIM / GOAL_AIM / PLAN / HUD rows. S7 friends to
public core calls, the module store, appended key rows. Guess: about 19 agent-hours.

Parallel after S7, each agent owning its own module files: `host` API; `--sim prove`; mode templates; the matrix
tool; then one batch per module file (about 25 files: split each bundle `extras_a`..`k`, `standin`, `xd` into one
mechanic per file against the atom catalogue, move its state into the store, route world access through `host`,
prove it per mode), and the doubles above. Guess: about 85 agent-hours in parallel.

Inputs for the batches: `library/mechanic_needs/games/*.json` (what every game needs, atom by atom) and
`library/mechanic_needs/asbuilt/*.json` (what each file implements, its keys, hooks, modes, overlaps), merged into
one atom catalogue with no overlaps (`library/mechanic_needs/CATALOGUE.json`, phase B).

Risks: setup order and the random numbers (S3); float order in the speed product (keep it a left-to-right loop;
check the compiler's floating-point flag); live rebuild across an exe change (unknown save keys ignored, missing
ones default); the block world's lack of a steer seat; every hour above is a guess.

## Decision (main session, 30 Nov 2026): the target, and the path to it

The planning agent sent a second design after the owner's "clean first" decision. Both are used: the SECOND is the
target; the FIRST is the safe way to get there. Where the sections above disagree with this one, this one wins.

**Target.**
- One UNIT = one atom-sized mechanic = one record key = one file (`engine/game/units/<key>.cpp`, ending in
  `ORE_UNIT(<key>)`). A unit owns only its own state, inside its file. It never reads another unit's state.
- All shared state lives in the WORLD and is reached only through it: the body and mover, health, one bag with money
  as a bag entry, creatures, flags and events, solids and line of sight, the camera, HUD slots, navigation.
  `struct World` with implementations `LevelWorld`, `GenWorld` (shared base), `BlockWorld`, `ScreenWorld` (no body:
  body and solid calls answer "does not apply"). Side view, top-down, forced scroll and tactical are units on top of
  a world, not worlds.
- A unit declares: its key, the modes where it makes sense, the world CHANNELS it reads and writes ("want",
  "body.velocity", "move.params", "health", "bag", "solids", "camera" ...), extra `after` edges where channels do not
  settle order, its key actions, and a `make(cfg, world)` that returns its state (hooks: setup, start, step, steer,
  move_mod, after, frame, draw, hud, plan, save, load).
- Order inside a phase comes from the channels (a writer runs before its readers), then `after`, then key name; no
  cycles allowed; `--sim order` prints it and a change to that print is reviewed like code.
- Steering: "want" is a channel with priority classes input < goal < fight < safety < hold, replacing the if-chain.
  Movement: `MoveParams` (speed, gravity, jump, air jumps) that MOVE_MOD units multiply into, replacing the speed
  product; one mover per world, so a unit like `jump_double` works on any mover.
- The block world's bot becomes a steer source and its mover consumes "want" like the walking mover; the early
  return in the step goes.
- Old keys are migrated ONCE by `tools/migrate_records.py` (prompts.json, the level files, user saves, with a save
  version) with one rule file per unit under `tools/migrations/`; the code reads only the new key.
- `Game` ends with no mechanic members and no friends: the state machine, the world pointer, the registry.

**Path.**
1. Trace gate (S1). 2. Registry as a pure refactor, trace byte-identical (S2-S6), friends and store (S7): the game
keeps running and every step is checkable. 3. Then the clean steps, each with its trace differences listed and
explained: the `World` struct over today's code with health and the bag moved into it; the `Unit` interface with
today's modules wrapped as large legacy units; order switched from copied positions to declared channels;
`MoveParams` and steer classes; `BlockWorld` (the riskiest step: block-world check numbers will move and each must
be explained); `ScreenWorld` and HUD slots; the converter frame; `--sim prove` and the matrix. 4. Batches, one agent
per legacy file: split it into atom units against the catalogue, add its migration rule, prove each unit in every
mode, delete the legacy unit. Files two batches would both need go to one agent as a pair (pieces + tactical;
platformer + traverse). 5. The golden is re-saved once at the end of the core and once per batch wave, each time
with a difference report grouped by unit.

**Files the core owns (batch agents never edit them):** `game.h`, `game.cpp`, `registry.*` / `mods.*`, `world*.{h,cpp}`,
`host.*`, `hud.cpp`, `sim.cpp` (dispatch), `sandbox.h` / `sandbox.cpp`, `survival.cpp`, `creatures.cpp`, `paths.*`,
the bag functions of `pack.cpp`, `tools/migrate_records.py`, `CMakeLists.txt` (use a glob over `units/`).

**Parked branches come back after the core, in this order:** island goal options; menus; walls and textures, sky,
window (renderer and data); card-game art; the rest.
