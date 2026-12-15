# Path finding in 3D levels and block worlds, plus group steering

## 1. What it must do for the player
- A creature that wants the player walks round walls, up stairs/one-block steps and down small drops, instead of
  pressing into a wall or stopping at a ledge (ours today: straight line, hop one block, refuse drops deeper than 3).
- A pack does not merge into one blob: members queue, step aside for each other, spread round the target and keep
  following a leader or the player without overlap.
- No frame hitch when twelve creatures all decide to re-plan at once.

## 2. How shipped games do it (really read)
**OpenXcom** (GPL-3.0) - `src/Battlescape/Pathfinding.cpp/.h`, `PathfindingNode.cpp`, `PathfindingOpenSet.*`,
`UnitWalkBState.cpp`, `BattlescapeGame.cpp`.
- One node per tile of a 3D tile grid (x, y, level). Ten move directions per node: eight compass steps plus up and down.
- The one-step cost function is the heart of it: it starts from the compass step, then *rewrites the destination*:
  if the start tile is a high stair part and the tile above the destination has a floor, the step goes up a level;
  if the destination has no floor and the tile below is "high enough", the step goes down a level. So stairs and
  ledges are not special nodes, they are a re-aim of a normal step. Up/down directions only work on a lift tile or for
  flyers with no roof/floor in the way. A ground unit standing on air may only take the "down" step (falling).
- Step-height rule: a step that rises more than one third of a level in floor height is refused (that is what stops
  walking straight onto the top of stairs from the floor).
- Costs: floor cost + object cost of the destination tile, plus wall cost on the edge crossed (averaged when a
  diagonal crosses two walls), +1 for climbing a level, diagonal x1.5, +32 for a burning tile for AI units ("avoid
  but do not forbid"), doubled cost on tiles the enemy can see when the AI is sneaking. 255 = blocked.
- Diagonals are refused if either side edge is walled (no corner cutting). Big (2x2) units sum all four parts,
  average, then check the inner X between parts and refuse if only one part would change height.
- Other units: a tile with a unit blocks only if *this unit knows about it* (its own side, or spotted). Unknown enemies
  are walked into and the walk stops on discovery.
- Search: first tries a straight Bresenham line on one level and accepts it if every step is legal and costs the same
  (cheap fast path, also a natural "smooth" path). Otherwise plain A*, heuristic 4 x straight-line distance in tiles
  (4 = cheapest flat step), open set is a binary heap with lazy deletion (re-push with better cost, mark old entry dead).
  Optional max-cost cap stops the search early.
- `findReachable`: the same step function under Dijkstra (no heuristic) until a cost budget (time units, and half of
  energy) runs out; returns every reachable tile sorted by cost. That is the movement-range flood.
- Repath triggers (walk state): before each step re-check the next tile; if a unit is now in it, or a new enemy was
  spotted, or time units ran out, abort the path and hand control back (AI re-plans next think).

**OpenRA** (GPL-3.0) - `OpenRA.Mods.Common/Pathfinder/PathSearch.cs`, `DensePathGraph.cs`,
`HierarchicalPathFinder.cs`, `Activities/Move/Move.cs`, `Follow.cs`, `Nudge.cs`, `MoveCooldownHelper.cs`,
`Traits/World/Locomotor.cs`.
- Real-time, 2D cells plus "custom movement layers" (tunnels, bridges, jump-jet air) joined to the ground by
  entry/exit costs - their way of doing levels. A locomotor (per movement type) holds cost per terrain kind:
  cost = 10000 / speed%, so clear ground at 100% = 100 per cell.
- A* with an *octile* heuristic (straight x cost + (sqrt2 - 2) x diagonal steps) and a heuristic weight in percent
  (110% = paths at most 10% long but far fewer nodes). Diagonal cost x sqrt2. Search can be bidirectional.
- Neighbour pruning by incoming direction (only the 3 or 5 cells "ahead"); turned off across height changes.
- Lane bias: +1 cost (1% of a cell) when moving against the preferred direction of that row/column parity, so
  two crowds crossing in a corridor settle into opposite lanes instead of meeting head-on.
- Hierarchical heuristic: the map is cut into 10x10 grids; each grid's connected regions become abstract nodes.
  A quick A* on that small graph gives a route, and the fine search's heuristic is "distance to the next abstract
  node on that route" - guides it round lakes/dead ends. Region "domains" answer "is there any path at all" instantly.
  Grids touched by terrain changes are marked dirty and rebuilt.
- Searches reuse pooled per-cell layers (no clearing a whole map each time).
- Blocking is graded: first search treating all units as walls, then only stationary ones, then only immovable,
  then none - take the first that gives a path.
- Blocked by a unit mid-walk: if close enough to the goal and the blocker sits on the last cell, just stop there.
  If the blocker can never move, repath at once. Otherwise tell the blocker ("nudge": it steps to a free adjacent
  cell away from you), wait about 40 ticks, wait longer if it is already leaving, then repath treating units as
  walls; if still nothing and *you* block others, step aside yourself.
- After a failed/blocked move, a random cooldown of 20-30 ticks before retrying, jittered so a group does not all
  repath on the same tick. Follow = re-issue "move within [min, max] range of target" whenever out of the band.

**Difference**: OpenXcom is exact, turn-based, one unit at a time, full 3D steps with re-aimed destinations;
OpenRA is many units in real time, so it spends its effort on cheap searches, retries and unit-vs-unit etiquette.

## 3. The technique in our words
**Stand graph from voxels.** A cell (x, y, z) is a *stand cell* if block (x, y-1, z) is solid and (x, y, z),
(x, y+1, z) are air (two air for a 1.7 m body; one for short kinds with h <= 1). Edges from a stand cell, 8 compass
directions, each re-aimed like OpenXcom:
```
step(c, dir):
  n = c + dir (same y)
  if stand(n): ok, rise 0
  elif stand(n + up) and air(c + up*2): ok, rise +1   // hop; needs head room above us
  else for d in 1..DROP: if stand(n - up*d) and air column: ok, rise -d; break
  diagonal: both side cells must be passable at our y and y+1 (no corner cutting)
cost = 1 (or 1.41 diagonal) + 0.6 * max(rise,0) + 0.3 * drop + kind_penalty(block: lava, water, door)
```
Heuristic: octile distance in x/z + |dy| x 0.5 (admissible). Weighted 1.2 for creatures (speed over optimality).

**Search on a budget.** One `PathJob` per creature: open heap + node map (flat hash keyed by packed cell) +
`expanded` count. `Mobs::tick` gives the whole pool a budget of ~400 node expansions per 60 Hz step, round robin;
a job that is not done keeps its open set and continues next step. Cap each job at 2000 nodes or a radius of
SENSE + 8 = 24 m; past that, return the best partial (closest node by heuristic) and walk to it.

**Cache and repath.** Keep the path as a list of stand cells and an index. Repath when: the target moved more than
2 m from the goal used; a block changed in the path's box (voxel edit counter per chunk); the next cell is no longer
a stand cell; no progress for 1.0 s; or a 3 s refresh timer ends. Add a random 0-0.3 s to each timer (OpenRA's jitter).

**Smoothing.** Walk toward the furthest path cell up to 4 ahead that has a clear straight walk from here (same rule as
OpenXcom's Bresenham accept: every cell on the line is a stand cell at the same or one-step height). Our `_bot`
already aims 2 cells ahead; reuse that idea.

**Separation and crowd.** After `_think` sets `dir`, add a push away from each other creature within 1.2 x (r_a + r_b):
`push += (p - o) / dist * (1 - dist / range)`, weight 1.5, capped to length 1, then renormalise to speed.
Spreading round a target: each attacker takes a slot angle `a_i = base + i * 2pi/n` round the player at radius 1.4 m
(slot reserved in a small table, reassigned when someone dies); path to the slot, not the player. Leader follow: a
follower's goal is the leader's position 1.5 m behind its facing, offset sideways by its rank; path only when that goal
is out of line of sight or more than 6 m away, else steer straight (cheap).

**Blocked by another creature.** Do not treat creatures as walls in the search (they move). On the step: if the
next cell holds a creature, (1) if within 1 cell of goal, stop; (2) if it is idle, ask it to sidestep (set its
`dir` to a free side cell for 0.5 s); (3) wait up to 0.6 s; (4) then repath with occupied cells costing +4 (not
forbidden); (5) still stuck: sidestep yourself.

## 4. Numbers that make it feel right
- OpenXcom: cheapest flat step 4 time units, diagonal x1.5, fire +32 (8 steps' worth), level climb +1, step-rise
  limit 8 of 24 voxels per level (one third of a level), heuristic 4 x distance.
- OpenRA (25 ticks/s at normal speed): wait for blocker 40 ticks (~1.6 s; spread value 10), retry cooldown 20-30
  ticks (0.8-1.2 s), abstract grid 10x10 cells, lane bias 1 per 100 cell cost.
- Ours (proposed, at 60 Hz): wait for blocker 0.6 s, retry cooldown 0.5-0.8 s, 400 expansions per step pool budget,
  replan 3 s, goal-moved threshold 2 m, separation range 1.2 x radii.

## 5. Edge cases and pitfalls
- Goal not on a stand cell (player jumping, on a ledge, in water): snap goal to nearest stand cell within 3 cells
  below/around, like OpenXcom lowering the destination until there is floor and `_open_cell` rings.
- Unreachable goal makes A* flood everything: cap nodes, and cache "no path from this region" for 2 s.
- A partial path to "closest point" can lead into a pit; reject partials that end lower than start minus DROP.
- Climbers and flyers need their own step rules (climbers: any face is a stand; dragon: skip graph, already free).
- Doors: closed door = cost +2 and "open on arrival" only for kinds that open doors; otherwise a wall.
- Chunks not loaded: treat as solid; creatures already wait when their chunk is missing.
- Hop timing: our `_move` hops only when pressing a wall on the ground; the path must aim at the step cell, not past it.
- Separation must not push a creature off a cliff: run `_cliff` on the final `want`, as today.
- Parity: `--sim box_mobs` compares against Godot dumps; put paths behind a kind key so old kinds behave the same.

## 6. How it sits in Ore Engine
- New `engine/game/paths.cpp/.h`: `StandGraph` (reads `Voxel::get_block`/`solid`), `PathJob`, `PathPool::step(budget)`.
  Pure functions over voxels; no allocation per step after warm-up (pooled node maps like OpenRA's layer pool).
- `Mob` gains `path` (cells), `path_i`, `job` id, `repath_t`, `wait_t`, `slot`. `Mobs::_think` keeps choosing *what*
  it wants (player, flee point, pet follow spot); a new `_steer` between `_think` and `_move` turns that goal into
  `dir` via the path, then separation. `_move` stays the body (gravity, hop, AABB).
- Kind JSON: `"paths": true`, `"door_opener"`, `"crowd_slot": true`. Hostiles within SENSE use paths; wanderers keep
  the cheap random walk.
- The level bot (`Game::_map`/`_point_path`, 2D 96x96 grid) could later share the heap code but must keep its
  Godot-identical tie-breaking.
- Runs on the 60 Hz rule step only; the pool budget keeps the cost bounded; nothing on the render thread.

## 7. Test idea
`--sim box_paths <seed> <out.json>` in `sim_box.cpp`, a hand-built voxel arena:
1. U-shaped wall between a hostile and the player: PASS if it reaches 1.5 m of the player within 12 s and its path
   never crosses a solid voxel; FAIL if it stands still > 2 s.
2. Stairs of 1-block steps up 4 blocks: PASS if it ends on the top level; a 2-block step is never taken.
3. Ledge 3 deep vs 5 deep: PASS if it drops the 3 and paths round the 5.
4. Eight hostiles to the player in open ground: PASS if after 6 s no two centres are closer than 0.8 x (r_a + r_b)
   and at least 6 distinct slot angles are used.
5. Budget: max path expansions in any one step <= 400 (logged), and the run's slowest step < 2 ms.
