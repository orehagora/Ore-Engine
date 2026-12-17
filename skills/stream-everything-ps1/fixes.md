# Fixes and lessons (newest first)

**COPYRIGHT STOP — ASK THE OWNER IMMEDIATELY.** If a copyright restriction blocks any part of a request, pause that part, report the exact issue and ask the owner how to proceed. Never independently rename, replace, redesign, reinterpret, retry through another worker or change the prompt to avoid the restriction. Keep the original brief intact. Wait for an explicit choice and any required source material. Apply only a permitted option. This overrides automatic fallback and minimal-change instructions for copyright cases, including in delegated and resumed work.


Add an entry in the same turn as the fix: what went wrong, the cause, the change, and the rule for next time.

## 8 Dec 2026 — a real judge for streamer and room models

- The court's verdict was the helper's exit code. Now `refresh_webcam.py` judges the Ore judging shot with Judge in a fresh context (`tools/local_ai/prop_review.py`) and writes `verdict.json` (approved / denied with score and wrong list / not assessed with reason); the shell reads only that. Exit 0 with no verdict is not assessed.
- Rule: a verdict has three values; "could not judge" is never approval and says why on screen and in requests.json.

## 8 Dec 2026 — court hand-in, one minute on screen, pending list

- The owner wanted the made model carried to Judge and destroyed or put on the webcam, a pending list, and at least a minute per streamer or room. The streamer/room route had no judge and no hand-in row, so `refresh_webcam.py` now writes `judging` when the matched model exists; the shell turns that into `court::Hand::In`, exit 0 into Approved and a later failure into Denied (remade up to twice). The swap waits for the court's landing (`Sim::landed`) and for `court::Lineup` (`min_show_s`).
- Rule: an animation that claims a verdict must be driven by the real outcome; with no outcome the sprite waits, it never guesses.

## 8 Dec 2026 — no close connections for unseen prompts

- An unseen prompt showed something at once: a keyword-composed streamer, the closest room, a genre-built game. The owner wants every unseen prompt made by the picture-then-model route instead. Play now calls `Lib::resolve(area, prompt, true)`: a saved record (aliases, retired, ambiguous as before) or status "new". "New" changes nothing on screen or in `current`, lists the prompt once (`Lib::queue_prompt`) and says "New prompt saved to the list ..."; the shell starts the Refresh route (streamer/room) or the Judge queue (game) in a real play and shows "New prompt: making ..." only while that helper runs.
- Rule: a status line that claims work is under way must be tied to the process that does it; when nothing runs, say the prompt is only listed.
- `--judge model "streamer:zorgle"` crashed (0xC0000409): an empty record went to `Actor::setup("")`, which failed, then the actor was posed anyway. An empty record is now "no streamer record for ..." with exit 1, and a body that does not load is not posed.

## 1 Dec 2026 — Ember Court HUD

- The ability strip showed keys and counts as text, and the minimap covered the coin counter. Draw the selected agent’s kit with sprites keyed by the live tactical record, keep bindings and counts live, and place coins above the map.
- Use the tactical simulator at 276 × 191 and 426 × 240 to check the HUD after a charge is spent and after the ultimate is charged or used.

## 1 Dec 2026 — blank matchmaking screen

- Publish the tactical shooter's loading, title, matchmaking, and agent selection screens directly from the HUD. These screens fill the game panel without depending on a 3D frame. Keep the game title and search status visible while the interactive panel is being set up. Once it opens, show elapsed time, rank, the round target, and Cancel.

## 1 Dec 2026 — mode-specific results screens

- Route race, sport, rhythm, match, and RTS summaries through the mode that owns their statistics. Keep remapped title aliases limited to starters that can produce their documented reports.
- Tactical match reports can show team elimination and death totals with an elimination medal. RTS reports use elapsed match time and surviving units and structures. Play Again rebuilds the RTS match.

## 1 Dec 2026 — vehicle speed instruments

- Read vehicle speed from live velocity. Ground speed uses horizontal velocity, airspeed uses the flight velocity, and each starter specifies its display units.
- The trucking profile resolves speed limits by position, the racing rev bar uses the current gear, and the flight overlay uses the existing instrument strip. Turning the speedometer off keeps the other flight instruments.

## 1 Dec 2026 — tactical move undo and phase reset

- An undo restores the selected unit's location, movement-induced effects, and action budget while the origin is available. Commit pending movement when that unit acts or the phase ends.
- Capture the player-phase checkpoint after turn-start effects. Restore the board, ability world and random stream, cards, run variables, flags, and allied actions. Buffer action events for observers until the phase is committed.

## 1 Dec 2026 — tactical player phase

- Initialize allied turns once per round and retain each unit's remaining actions and movement when the player switches units. End the shared phase explicitly before enemy turns.
- The confirmation switch adds a cancelable panel before forfeiting unused allied actions. The auto-player uses the same phase flow.

## 1 Dec 2026 — tactical pilot carryover

- After a defeat, offer surviving pilots and a fresh start. Seed only the selected pilot's experience before rebuilding the run so its skill thresholds are active at the start and other progress resets.

## 1 Dec 2026 — tactical crew and disables

- Apply pilot bonuses during unit setup and award XP only to the credited opposing-unit killer. Newly unlocked skills take effect immediately and rebuild from XP for the next battle.
- A disabled chassis leaves the turn order and can return at the next mission even when repairs are off. Pilot loss is independent of the chassis and persists through the run.

## 1 Dec 2026 — tactical loadouts, armour, and fixed targets

- Count weapons separately from support skills. A full loadout accepts a shop replacement only when the offer names a matching equipped weapon. Reactor replacements keep the same slot.
- Apply flat armour per resolved hit and show it on the board. Keep weapon targeting deterministic independently of the building resistance roll.

## 1 Dec 2026 — tactical reactor and between-mission repairs

- Spend unassigned cores on unit health, movement, or a named weapon replacement after a mission. Record installed tiers with the run and rebuild equipment and stats once when the next board loads.
- Keep between-mission healing independent of upgrades. With healing off, transfer each ally's current health after rebuilding its upgraded maximum and movement.

## 1 Dec 2026 — tactical reputation and island shops

- Award reputation once when a mission settles, and use configured mission indices as island boundaries. The shop opens only after securing an island and checks both funds and offer validity before changing the run.
- Store weapon purchases, cores, grid charge, and reputation in run variables. Re-equip purchased weapons on later missions. The reputation expiry switch clears only the balance at the next island.

## 1 Dec 2026 — tactical mission objectives and civilian counts

- Settle each mission once before presenting results. A failed mandatory goal makes the mission a defeat, optional goals keep their own check marks, and standing civilian buildings add residents to a running total on success.
- Keep per-mission hit and defeat counts on the board and preserve the cumulative civilian count across mission transitions.

## 1 Dec 2026 — civilian buildings and shared power

- Keep grid charge and the mission index in the run's UI variables. Mission transitions rebuild the board and unit roster while carrying grid damage and the attack random state forward. A fresh run starts at its configured charge.
- A successful building strike consumes one building light and one grid pip. A resisted strike consumes the action without changing either. A grid at zero ends the run before a victory can be awarded.

## 1 Dec 2026 — tactical shields, freezing, and webs

- Give shields and ice their own one-hit statuses in the shared damage interpreter. Freezing suppresses movement and actions and thaws without damage or a push on the breaking hit.
- Store the web source with the effect. Movement stays blocked while any source is alive, and actual forced movement frees the unit.
- Keep health pips and the direct weapon damage range as separate record options. Damage limits apply to positive base weapon values before damage modifiers.

## 1 Dec 2026 — tactical tile statuses

- Use the effect interpreter for per-turn burn and acid's weapon-only damage multiplier. Repair and water remove acid. Keep smoke on the tile so movement remains available and attacks resume after leaving it.
- Share tile entry across commanded moves, pushes, and enemy preparation. Weapon definitions opt in to fire and terrain impacts, and separate record options attach each terrain and status.

## 1 Dec 2026 — breakable tactical terrain

- Mountains block sight and routes through the first hit. Ice converts to water on its second hit and resolves the same water safety check for a unit standing there.
- An ability must opt in to terrain impact. Empty tiles use a separate target from untargeted actions so a terrain shot cannot fall back to an unrelated unit.

## 1 Dec 2026 — tactical push hazards

- Share tile safety across movement, push resolution, and AI push scoring. Flying units can stand on water and chasms, and heavy or swimming units can stand in water. Emit the standard defeat event for an unsafe landing so other battle rules see it.
- Water and chasm tiles attach independently. Reserve each marked tile on the original board before placing reinforcement and collision obstacle tiles.

## 1 Dec 2026 — attack order and tactical collisions

- Bind the attack-order overlay through the common action table. Use held input to draw queued strike numbers without advancing the battle.
- Run collision damage through the ability interpreter. A push stops on contact, damages both units when it hits another unit, and can destroy an obstacle when its configured health reaches zero.

## 1 Dec 2026 — grid reinforcements

- Schedule the warning one round before the spawn. Resolve blocked and due cells before building the next turn order so that newly emerged units take turns, and let a pending reinforcement keep the encounter open while the player's side survives.
- Use the shared ability interpreter for damage to a blocking unit. The auto-player can prefer a marked cell when it has enough health to pay the configured cost.

## 1 Dec 2026 — tactical enemy warnings

- Store enemy strikes as grid-cell intents at round start. The board indicators and enemy execution use the same tile calculation, so moving the attacker can shift the warning without retargeting the player.
- Ordered enemy turns, relative aim, and friendly fire are record switches. Player and auto-player abilities use the same grid push parameter. An empty or blocked target tile produces a miss.

## 1 Dec 2026 — tactical grid defeat and turn rules

- Use the turn-based grid owner for the Into the Breach starter. The board size, one move then one action, flyer routing, round limit, and tile-local defeat cue attach separately.
- Only unoccupied ground is a legal destination. Flyers can reach that ground across occupied tiles and terrain. Dropping the movement rule restores the ordinary path search.
- The defeat event records a short-lived effect at the dead unit's tile while removing the unit from movement and target selection immediately.

## 1 Dec 2026 — enemy defeat feedback

- Defeated hostile actors can play a configured burst, vanish or collapse cue, then expire after a short timer. The visual uses the existing actor and draw pipeline. Effects can set their own cue and appearance by enemy kind.
- Keep the death effect in the actor's saved state until its timer ends. Clearing the queued split must preserve that state so both behaviors can run on the same defeat.
- The Into the Breach entry remains pending until the tactical grid unit can own the effect.

## 1 Dec 2026 — street half-court rules

- A half-court sport can use one basket for both teams. Credit follows the shooting team. A separate option requires possession outside the arc after a turnover before either team can shoot.
- The untimed mode reflects the ball back into play at court edges while preserving possession. Target score and required winning margin attach separately.
- NBA Street selects the shared hoop, clearance rule, untimed boundaries, 21 points with a two-point margin, and a fixed ball-following sideline camera.

## 1 Dec 2026 — personal fouls and team bonus

- Personal fouls stay with the athlete across quarters. Team fouls reset when a new period starts. Shooting fouls use the attempt's point value, and other contact fouls can award bonus free throws at the configured team threshold.
- A disqualified athlete leaves the active lineup. A reserve takes their role when available, and inactive athletes are skipped by targeting, control selection, collision separation and drawing.
- The court scoreboard exposes team and controlled-player foul counts alongside the match and shot clocks.

## 1 Dec 2026 — hoop scoring and free throws

- The scoring overlay defines the inside, outside and free-throw values, including the drawn arc and corner line. Use the shooter's position at release for the point value.
- A shooting foul can stop play for uncontested attempts. The existing shoot input releases the ball against a timing marker, and the auto-player releases at the marker. Score each attempt only on a downward crossing of the rim.
- NBA 2K11 uses the shooting-foul overlay. NBA Jam uses the two- and three-point arc and the title's no-foul setup. NBA Street uses a one- and two-point arc.

## 1 Dec 2026 — teammate passing

- Directed passing, the three pass trajectories and receiver icons are separate sport overlays. Human movement aims a pass, receiver buttons choose a specific player, and AI chooses a trajectory based on the lane.
- The ball travels through the physics world. A release starts a pending pass, and the first reachable player to touch it can catch or intercept it. Announce a completed pass only when the intended receiver makes the catch.
- NBA 2K11 has receiver buttons and all three trajectories. NBA Jam has directed passing, and NBA Street uses directed and typed passes with an original three-on-three court.

## 1 Dec 2026 — sport timing, rosters and broadcast

- The shot clock, team switching, roster size, regulation periods, overtime, points result and high sideline camera have separate record keys. Older sport records retain their mode defaults.
- The sport keeps both match time and the active period's time. Stoppages freeze the clocks, a tie can start repeated overtime periods, and the shot-clock event identifies the violating team before possession changes.
- NBA Jam uses the original placeholder court and a two-player roster overlay, away from generic combat and match presets. The broadcast camera uses the ball position to pan along the court or pitch.

## 1 Dec 2026 — front and court cameras

- Front-facing foot views place the orbit camera in front of the avatar and look back. Movement, mining and attacks keep the avatar's forward direction.
- A sport can expose baseline and sideline views in the existing Settings panel. The camera follows the match within the court bounds. Save and restore the chosen view with the other UI values.
- The basketball starter uses original five-player teams and configurable hoops. Basketball shots arc over the rim and score on a downward crossing.

## 1 Dec 2026 — camera view cycling

- The camera overlay sets independent ordered lists for foot and mounted views. It reuses orbit collision and the vehicle and flight rigs, with configurable follow distance, framing and field of view.
- Foot and mounted view keys act in different contexts. Holding the key advances only once. Turning the overlay off preserves the starter's ride and restores the ordinary camera behavior.
- Keep board, aircraft, and race owners in the starter records outside the camera overlay. The farming starter uses a low-speed vehicle placeholder.

## 1 Dec 2026 — splitting enemies

- Creature deaths can queue offspring from configured archetypes. The next creature tick spawns them outside damage loops and inherits wave tracking and tower lane progress.
- Save the queued split on the corpse so loading between death and the next tick produces the same offspring. Check the active rule before spawning to respect disabled overlays.
- Keep conditional, turn-based, and lane-specific requirements in the title audit until their encounter rules are wired.

## 1 Dec 2026 — gameplay sound feedback

- A scenario can remap or mute an existing cue and attach sounds to gameplay events by name and detail. Legacy cues still reach the existing audio backend.
- Pinball starters use the existing physics-based bumper and flipper events. A bumper awards one score and cue on contact entry, including when the ball starts at its exact center.
- The cue checks validate sample IDs and exercise playback through the dummy audio device.

## 1 Dec 2026 — interactable doors

- Doors can toggle on use, open on approach, respond to drag, or wait for all required flags. The collider stays in place until the opening is wide enough, and closing waits for the opening to clear.
- Optional rooms use these doors without gating the exit. The door action and audible event feed the ordinary control and stealth systems.
- The authored canyon uses an optional turret beyond the traversal route. Auto-player threat selection drops fixed turrets outside their firing range or behind cover.

## 1 Dec 2026 — recoverable scenarios

- A scenario can separately suppress damage, terminal loss, and objective failure. A safe mode can still return the player to a checkpoint when a puzzle hazard triggers.
- Noncombat starter profiles use the new policy and omit health, lives, or other incompatible default overlays. Ordinary win and local setback behavior stay available as configured.

## 1 Dec 2026 — flying enemies

- A flyer can telegraph and commit to a dive, fire a burst while hovering, or follow without attacking. Dive targets lock at windup and a miss still returns to the perch.
- Flight uses existing collision and damage rules. Profiles tune flock size, height, notice distance, and effects on a connecting attack.

## 1 Dec 2026 — enemy walker patrols

- Walkers can traverse a route, pause or reverse at a waypoint, fire, or use the same pursuit and attack logic as other enemies. Stealth guards read the same waypoint data.
- Per-kind options cover rolling, hopping low obstacles, deliberate ledge drops, and dash vulnerability. Ordinary enemies keep their established movement.
- A hazard can damage selected enemy kinds on its own cadence, which lets players lure enemies into a trap.

## 1 Dec 2026 — enemy turrets

- Fixed mounts use the ranged projectile path and keep a separate tracking arc and burst cadence. Cover, range, and the disable flag are checked before each shot.
- Turrets can use placeholders, front armour, fixed cadence, raised mounts, and hovering positions. The hacking terminal sets the same disable flag that targeting and firing read.

## 1 Dec 2026 — enemy body contact

- A body-overlap rule resolves after player movement and stomps. It uses the existing health and immunity path and shares a cooldown across overlapping enemies.
- Per-kind and wave amounts tune the same mechanic across scenarios. Contact-only enemies close to collider reach instead of using the distance strike or ranged shot.

## 1 Dec 2026 — milestone autosaves

- A selected event and optional detail can queue a save after the simulation step. The snapshot includes state written by the rest of the step, such as the mission grade.
- A mission can save on completion or when leaving its results. The two starter missions use reachable objectives and each selects its own save event.

## 1 Dec 2026 — autosave history and save triggers

- Periodic snapshots can keep a bounded history with older entries available from the title menu. The current autosave key and manual slot data are preserved.
- A scenario can save on exit or suppress automatic writes while still keeping respawn checkpoints. A finished session uses its original record and save key when it leaves.

## 1 Dec 2026 — reload timing

- An optional reload timing rule adds a second press to the same magazine action used by human and AI player control. Use fractional windows, a quick finish, and an optional jam and damage boost. The boost applies only to rounds added by the perfect reload.
- The Alien Swarm and Gears of War profiles use their own tuning. The Division entry remains pending because its title notes describe the timing mechanic from memory.

## 1 Dec 2026 — unlimited spare ammo

- A weapon can refill its magazine without using inventory or arena reserve. Players and weapon-equipped bots use the same per-weapon setting, and the HUD distinguishes unlimited spare rounds from the current magazine.
- Standard magazine presets attach to the existing weapon owners. The DayZ loading procedure remains separate from a timed refill.

## 1 Dec 2026 — achievement list

- The achievements panel reads earned status and current progress from the existing tracker. Opening it holds gameplay and the UI time limit while the player reads it.
- Title profiles use achievable event and stat keys for their current scenarios. Goals keep their own persistent identifiers and show a generic label while hidden and locked.
- The auto-player holds its fire and stops auto-sprinting when sneaking near a guard. Firearms keep ticking and the auto-player can defend itself when spotted.

## 1 Dec 2026 — ground jump and run

- Ground jumps have an independent height and toggle in walking, platformer, block and fighting modes.
- The run overlay sets pace, optional held input and instant ground acceleration. Title profiles preserve the platformer's existing short-hop release rule and reuse the normal movement controls.

## 1 Dec 2026 — detailed results screens

- Stage results keep the original level progression. Match, bout, sport, rhythm, race and mission results read the mode's actual end state and use that mode's continue or replay action.
- Race medals and personal bests come from the course rules and finish time. Hiding a results screen leaves points, rewards, and personal best tracking active.
- The original default oval extended past the starter floor. Race starters now place the floor under the entire oval and leave room for the starting grid and recovering from wide turns. The simulation reads optional biome data without inserting an endless world into a fixed race.

## 1 Dec 2026 — currency and wallet display

- Compound title setups use the existing shared economy and pack wallet. Named event rewards, earnings, purchases and restored balances respect the same optional wallet cap.
- The currency HUD reads the selected wallet, economy resource or tower treasury. Removing the HUD leaves the source balance and transactions active.

## 1 Dec 2026 — independent timer HUD

- Timer displays are selectable separately from their source clock. The elapsed, limit, fight, match, race and world sources use the existing owner’s time. Hiding the display leaves timeout rules active.
- Countdown bars and labels can be anchored at the top of the play area. A timed UI rule can hide its original widget while the timer HUD presents its value.

## 1 Dec 2026 — optional magazine reload

- Shooting stays active with magazines disabled. Carried weapons draw each shot directly from reserve in that mode.
- The player, auto-player and armed match bots use the same per-weapon clip size and reload time. Keep title reload settings on the reload overlay so removing it leaves the weapon roster intact.

## 1 Dec 2026 — ladders and stance controls

- The ladder rule now works with walking climb volumes, side-view markers and block ladders. Speed and input behavior are adjustable. Walking starter ladders have a reachable upper shelf and can be removed with their overlay.
- Prone and lean can be selected independently. Configured prone lowers the shot origin and adjusts spread. First-person lean moves the shot origin with the collision-limited camera.

## 1 Dec 2026 — match scoreboards and ranged enemies

- Match scoreboards can be selected independently. Personal scores and captures come from match actions, and tactical credits come from the active seat. Older match snapshots still load without the new totals.
- Ranged creature presets supply their own kind and spawn settings. Spacing, sight, firing range, cooldown and bolt speed are tunable without replacing other placed foes. The placeholder keeps the same configured behavior when art is unavailable.

## 1 Dec 2026 — attach more title mechanics

- Boss health display is selectable separately from the boss encounter. The same HUD path supports a top or bottom bar and an encounter visibility rule.
- Walking, platformer and block movement share air acceleration and friction settings. Platformer wall-slide and jump-buffer settings can be removed individually. Disabling the jump buffer still allows an immediate jump.
- Quest logs can be disabled independently of progression. Selecting an active quest tracks it and preserves the selection in a save.
- Cutscene skip can be enabled independently from the scene and still respects each scene's skip rule.
- Periodic autosaves wait for a safe point and have a separate continue entry in walking and screen modes. The block world retains its dedicated world save. Cadence and event-based save requirements are checked separately.
- The title audit can compare against a previous JSONL file. Use the original audit as the baseline so rows that move to another pending state stay visible.

## 1 Dec 2026 — reusable landing and air-jump rules

- The title audit records exact source evidence alongside pending catalogue mappings. The starter generator and audit use the same reviewed aliases.
- Air jump settings work with ordinary walking and the block mover. Rebuilding mid-jump preserves the remaining charge. Landing damage shares a record configuration across both world types, with the legacy block-world default.
- Generated endless discovery goals omit the template's physical gate model.
- Terraria and Vintage Story exposed a failure when an overlay tuned a disabled rule from a boolean to an object. The shared merge now replaces values of unlike types and keeps array replacement for explicit tuning.

## 1 Dec 2026 — named title starter scenarios

- The named title index now resolves every title to an authored game or an original generated starter. Starter selections are checked for setup and individual configuration toggles. Their source data keeps pending adapters, settings, and conflicts visible for each title.

## 1 Dec 2026 — named title mechanic selections

- The first four saved titles declare independently selectable mechanics using their existing scenario tuning. Combined prompts read the active settings of any saved title they use.
- Missing actor art uses the cadet. Missing creature art uses the built-in humanoid and keeps the original kind's health, behavior, navigation and drops.

## 1 Dec 2026 — explicit mechanic overlays

- Scenario records can now select catalogue IDs, name a preset, tune nested settings, or omit the overlay on reload. This uses the regular game setup path and leaves existing prompt resolution in place. The complete catalogue inventory shows which mechanics have neutral presets, named presets, shared record fields, or missing configuration adapters.

## 1 Dec 2026 — level exits and air jumps

- Fixed exits inherited an arch from the level parts table, and generated goals supplied an arch and glow. Fixed exits now supply only a goal by default. A visible exit uses geometry supplied by the record. Generated goal locations still work and use an optional authored model.
- Platformer and traverse use the same air-jump budget rule. Both accept an optional top-level `air_jump` count and height. Traversal still reads its existing save format.

## 1 Dec 2026 — shared secret counter and live rebuild timing

- Fixed levels now declare secret flags in `secrets`. HUD values, mission results and existing level bonuses read the same flags. Screen actions can mark a discovery by ID. Block worlds can read the same counter when their gameplay sets a flag.
- The shell now keeps the reload overlay active until the replacement worker delivers its first frame and logs that interval. `--selftest reload` exercises a C++ rebuild during human-controlled movement, checks state restoration, and puts the original source back. The first run took 1.422 seconds from swap request to first frame and 1.515 seconds to confirmed playable status.

## 26 Nov 2026: loading rings, the Ask AI switch, the block-world save crash (building agent)

- **Loading ring (owner: "a loading circle ... how long until we can switch").** Beside each prompt box a small ring
  fills clockwise while that area is busy and is a quiet full ring when a prompt can go in (engine/shell/main.cpp
  `prompt_box` / `ring`; the minimum ring time is `RING_MIN`, 300 ms, in engine/core/worker.cpp). The game ring follows
  the loading screen and holds at 95% until the block world's first chunks are made (`progress`). A prompt entered
  while busy waits (the latest per area only) and goes in once; the placeholder says "Loading... 60%, then your prompt
  goes in". Builds run off the worker's render thread. Rule: do slow work after showing that it started, never in the
  frame of the key press.
- **Ask AI switch (owner: "a toggle whether or not its on ... never use the api key when you test").** A switch
  above the streamer prompt ("Ask AI: OFF / ON / ON, but no API key is set"), default OFF, remembered in
  `library/tune.json` `"ask_ai"` (engine/core/boxes.cpp `Boxes::ask_switch`). A real call (API or desk) needs the
  switch ON and a real play; `AI_ASK_FAKE` works as before. Only then does the engine set `STREAM_ASK_LIVE=1`, and
  `tools/ai_ask.py` `_create` (also used by `ai_talk.py`) refuses the API without it (exit 1, reason on
  stderr), except for a localhost `ANTHROPIC_BASE_URL` (the `tests/ai_mock.py` mock).
  Rule: anything that can spend money needs an explicit owner switch and a marker the paid path checks itself.
- **Crash leaving the block world.** Loading a new record set it before the old level was freed; the block world,
  saving on leave, read the NEW record: a crash when switching to a walking sim, and a save written under the wrong
  game. The fix frees the old level before the record changes (engine/game/game.cpp `Game::load_record`). Check:
  `engine/game/sim.cpp` mechanics_games plays a block world, switches to a walking sim and checks the save is the block
  world's own with its seed. Rule: anything a part does on leaving must still find its own data then.

## 26 Nov 2026: full screen

- F11 or Alt+Enter switches the window between full screen and windowed (engine/shell/main.cpp `input_event`).

## 26 Nov 2026: parts for the owner's ladylime, lord tequila, ctho / cthoht and pvstelblu
- **New library parts:** bodies `s_tee_f`, `s_tee_m` (plain short-sleeved tee, bare arms), `s_rollneck` (slim, tall
  ribbed roll neck); hair donors `p_longwavy`, `p_bigafro`, `p_flattop`, `p_bigspiky`; heads `p_goatee`, `p_calmface`,
  `p_lightstubble`; hat `p_headset` (no mic, angular cups); accessories `p_earphones`, `p_emblem` (ctho's own design).
  Paint by `tools/_paint_actor.py` (ps1cloth folds + paint_head + value-only hair styles) and
  `tools/_paint_face_marks.py` (ring eyes, chinstrap/goatee, angled brows); each build folder's `paint_texture.py` calls them.
- **Short sleeves over bare arms:** the sleeve is its own open tube `sleeve_L/R` under the upper arm; the arm parts are
  in sidecar `skin`. GROUPS "shirt" now reaches `sleeve` too (it already reached the tee's torso; d_child_*, t29, t30
  also have sleeve parts and now take a "shirt" colour on them).
- **Cords and emblems on the chest:** an accessory donor's `acc_*` parts parented to its TORSO are grafted onto the
  wearer's torso, fitted by the torso's box (engine/core/actor.cpp `Actor::graft_onto_head`). Head children swing with
  the head look and land on different chests; torso children stay put. Keep them 1.5 cm off the donor's chest: the box
  fit does not follow each chest's curve (the emblem sank into s_tee_m at 7 mm).
- **`K.hair` has no vertices until it is committed:** editing `K.parts['hair'].verts` right after `K.hair(...)` changes
  nothing (silently). Call `K._commit_hair()` first (p_longwavy's parting arch, p_flattop's flat top).
- **A spike rooted on the front of the head and pointed outwards from the head centre points at the camera** and reads
  as a stub in the bust shot. A front-view starburst sets each spike's direction in the front plane (p_bigspiky `fan`).
- **A chinstrap painted on the face island's outline is invisible from the front** (that edge is the side of the jaw).
  Paint it 2 px inside the outline (`beard_line(inset=2)`); 3.5 px reads as a smile line across the cheeks.
- **Afro lumps:** many small painted blobs read as polka dots; 40 blobs of 5-9 px read as curls.
- **Try 2 after the judge (ladylime 78, tequila 76, ctho 62, pvstelblu 70):**
  - Sleeve peaks on s_tee_m: the sleeve's first ring sat on a diagonal path (shoulder in, arm out), so its ring
    tilted 45 degrees and one corner stood up as a pad. Put the cap ring straight above the next ring (a level ring)
    and below the shoulder line, and shrink the arm's own first ring (it then peeked out as skin).
  - "As seen" colours: the bust shot shows some tints far from the target (cream tee and lilac jumper clip to white,
    the near-black afro reads maroon). The record stores paint(target) x target / as-seen per channel, measured from
    the shot (scratch helper `seen()`); colours already close (black tee) are left alone.
  - A blocky flat top is its own lofted rounded-square shell (`p_flattop`), not a reshaped `K.hair` shell (that kept
    its waves and parting). Its hairline ring is tucked 6 mm into the skull and its front stands 4 cm off, or rounder
    foreheads show through as a pale crescent.
  - Big anime eyes (ctho): paint them over the eye boxes at about a quarter of the face's width (`big_eyes`, rx 6 px on
    a 57 px head island); 4 px still read as small realistic eyes.
  - A fringe blade from the hairline down to the nose must bulge 4 cm in front of the forehead at its middle, or it
    sinks into the forehead and only its root shows.
- **Try 3 (ctho 72), the root cause of the pale forehead band under a hand-built hair shell:** a hair is fitted by the
  bare head's box, and every head that got `K.hair` has its skull cut away above the hairline (a shorter, shallower
  box). A donor whose hair is NOT `K.hair` keeps its full skull, so its box is bigger, the graft squashes the hair and
  the recipient's forehead shows through it. Standing the shell off (4 cm) or lining it changed nothing. Rule: a
  hand-built hair donor still calls `K.hair(...)` + `K._commit_hair()` first (so the kit cuts the skull the same way),
  then empties that part and lofts its own shell into it (p_flattop). The skull-fitted flat top is then 2-2.5 cm thick.

## 26 Nov 2026: Ore gets his own actor (o_ore)

- **Was:** the `ore` presets were the mascot painted black with pink sunglasses for eyes. Now `assets/actors/o_ore`
  (592 triangles, built from the owner's picture; `build_o_ore.py`, painted by `paint_o_ore.py` with no picture
  model: one flat shade per triangle from mesh.json, so the low-poly planes read under the dark tint).
- **A pink mouth on a near-black head clipped to dark.** Cause: make_actors divides each island by its mean, and the
  shader can only give back 4x the tint (lesson "dark glossy parts"). Fix: sidecar `"lift": [parts]` (make_actors,
  opt-in): the part's tint is raised to the brightest paint / 4 (mouth frames included for the head), the grey sheet
  holds the darkness. Rule: a bright painted detail on a near-black part = lift that part, not a separate mouth mesh.
- **Outline without geometry:** sidecar `"outline": {"colour", "width"}` gives every non-glow part a second pass
  (engine/core/actor.cpp reads it, engine/core/ps1.cpp draws it: inside out, pushed out along the smooth normals, at
  least 1.5 screen pixels). No triangles, nothing coplanar, so no flicker; only actors with the key change.
- **Eyes kept under hats:** `glow_eye_L/R` are head-own parts (engine/core/actor.cpp `head_own`), so a hat or hair swap
  never drops them as headwear.
- **Try 2 (judged 80 on try 1; all losses below the neck):** one smooth creature instead of a person in a roll-neck:
  thin neck stem, shoulders sloping straight into thick arms flared 20 degrees, mitts 1.3x ending at the crotch, a
  trunk widest at the armpits over a small hip, short tapering legs with a gap from the crotch, low wedge feet.
  **Smooth shading (owner):** rounder rings (head 14 sides, limbs 8, trunk 10; 794 triangles), the kit's smooth normals,
  and paint_o_ore.py now shades every texel from its interpolated smooth normal (soft dim magenta from the upper left
  into near-black; body tone 10/50/90% matches the picture), so no flat tone per triangle and no stair seams. The head
  became a 'tube' island (back and sides painted like the front); the kit finds the texture mouth only on 'face'
  heads, so the paint script finds it by 3D position and writes mouth_anim.json, merged after every build. All body
  parts are in `lift` (a lit plane is over 4x the part's mean). Right limbs got their own islands (light from one side).
  **Outline white (owner):** only the data changed, `outline.colour` "#ffffff"; one pass, colour and width are the
  only two numbers. A two-shell white+pink version was built and taken out again on the owner's word.
  **Seat lift:** sidecar `seat_lift` (metres, Ore 0.22) raised Ore on the room's seat. No C++ code reads `seat_lift`
  yet.
- **Try 3 (judged 87):** measured fixes in head widths: hand span 1.53 -> 1.22 HW (flare 17 degrees, hands nearer);
  the upper arm's first ring is now small and buried under the shoulder slope (the open ring at the slope's end was
  the notch); trunk widest at the armpits, straight taper to the hip, neck half as long; thighs no longer overlap at
  the crotch (overlapping thighs read thin), the trunk's lower edge is painted darker into the legs. Rule: measure the
  picture in head widths before building, and keep a limb's first ring hidden inside the part it joins.
- **Sidecar defaults look grey** (`#1a1919`): make_actors floors the mean at .01 linear; the purple lives in the grey
  sheet, so the render is right. Persona deadpan is on the three records (`persona` in the sidecar is kept but unread).

## 26 Nov 2026: the HANDOFF weak spots (furnace save, climbing pose, dark fist, pit night, pause everywhere)

- **Furnace progress was not saved.** Cause: the three slots live in `world.chests` (saved), but the smelt timer and
  the fuel still burning live in the crafting state, which the save never wrote. Fix: the block-world save keeps
  `burn` ({"x,y,z": [t, left]}) and restore puts it back (t clamped to SMELT_TIME) (engine/game/sandbox_world.cpp
  `save` / `restore`, engine/game/crafting.cpp). Check: `OreEngine.exe --sim sandbox_checks`.
- **Climbers stayed upright on walls.** Cause: nothing turned the model; the box physics only knew "go up".
  Fix: `Mobs::_move` (engine/game/creatures.cpp) collects the faces a climber presses on this tick (a ceiling counts
  only together with a wall); the update eases the model to put its feet on that face and shifts it to sit against it
  (the box stays upright). The body's own yaw (engine/game/motion.cpp) is in the model's frame, so it faces up the
  wall by itself. Check: `--sim sandbox_checks` climb.
- **The fist was very dark in the Hollow Steppe.** Cause: the hand is unshaded and scaled by `light_level`, whose
  sky part is the realm's `light` (0.15 -> 0.38 brightness), while the world there is lit by the realm's `ambient`
  (#8a9ab8, luminance 0.6). Fix: the hand (engine/game/hand.cpp) uses the realm's ambient luminance as the dark end
  instead of 0.22 (which is the surface night ambient); realm data and mood untouched. Rule: anything unshaded must
  take its light from what lights the world around it.
- **The auto-player spent the night in a torch-lit pit (windowed).** The bot's debug log showed 7,461 lines of
  "place (x+-2): no face seen" from one spot: `_place_station` (workbench / furnace / bed) tried only the cells two
  away from where it stood; in a stair tunnel none is in sight, it returned false, and the next plan picked the same
  job at the same spot, every tick, until dusk; no hut was built, so the night went to the pit (and nothing counted
  it as stuck). Fix (engine/game/sandbox_bot.cpp): `_place_station` walks a few steps on when it finds no face; `run`
  counts plans that fail without the player moving, and after 30 walks a few steps on and adds a stuck wait (so a test
  sees any such loop). Rule: a job that can fail where it stands must change where it stands, or the planner loops.
  Second cause, found once the first was gone: the hut went up on sand by the water (seed 23, about x 67 z -67):
  `_restock` digs only dirt, grass and stone faces in reach, the ground there is all sand, so it had 34 of 58 blocks
  for the walls and 4 for the roof; the roof failed, the unroofed hut does not count (`_roofed`), and the night went
  to the pit. Fix: a hut spot's wall ring may not stand on sand (`_hut`'s spot test). After: the night was spent in
  the hut, 0 deaths, 0 stuck. Check: `--sim sandbox_checks` (shut in a shaft with a workbench: walks on and puts it
  down, 0 stuck waits).
  Note: windowed runs can freeze at the frame-rate watchdog while other agents' Blender and Python jobs load the
  machine; not a game cause.
- **Pause menu only in the block sandbox.** Fix with the least code: one pause menu for the sandbox and every other
  game (engine/game/game.cpp `set_pause`, engine/game/hud.cpp `pause_menu` / `sandbox_pause`); Escape opens it while
  the human plays (engine/game/main.cpp).

## 26 Nov 2026: block sandbox bow, flowing water, stairs and slabs, burst arrows (gunpowder's use)

- **Collision was whole cells only** (landing at `floor(p.y) + 1`, for the player and for creatures): a half-height
  block would have been a full one, or the body would land 0.5 m in the air and jitter. Now `top_hit` tests a slab's
  or stair's own boxes (from blocks.json `form`, engine/game/voxel.cpp `form_boxes`) and landing uses `land_y` (the top
  of what is under the feet) for the player and creatures (engine/game/sandbox.cpp, engine/game/creatures.cpp). Rule:
  any code that snaps a body to `floor + 1` must use `land_y`.
- **Walking up a stair without a jump:** a horizontal hit tries the body 0.55 m higher; if that is free it steps up
  and gravity sets it down. A whole block still needs a jump (0.55 m up still overlaps it).
- **Slab and stair faces never flicker:** they are drawn as boxes with every face (like torches and doors), and the
  only faces that share a plane face opposite ways (back faces are culled), so two front faces never meet. Their
  sides keep the half-light under a roof that small boxes skip.
- **Flowing water stays cheap:** changes queue cells (at most 4096), 12 settled every 0.15 s; the strength rule
  (3 steps out, falls keep their strength, spreading only from a cell resting on something solid or on a spring) can
  only shrink from the springs, so drying always ends. A save keeps water as ordinary edits; a load queues those cells
  again so an unsettled flow carries on.
- **Generated ponds use their own random numbers** (engine/game/voxel.cpp `_pond`): drawing from the chunk's ore/tree
  generator would have moved every tree and changed seed 23's tested world. Rule: new world features take their own RNG.
- **Arrows live in their own file** (engine/game/bow.cpp): the bow only calls the creatures' `pick`, `hurt` and `_puff`.
- **The auto-player and the bow:** its job loop replans only between jobs, so the test forces a replan (as a
  hand-back does) after putting a dragon in front of it.

## 26 Nov 2026: block textures for lava, slag, wheat, door, ladder, glass

- Ladder and crops were solid painted panels: box blocks now carry vertex alpha 0.8 and the PS1 shader (engine/core/ps1.cpp) discards their black texels (cut-outs). Rule: a cut-out texture keeps every visible texel at 70 or more.
- Crops and ladders drew a flat line on top: the thin top face (and a crop panel's 8 cm ends) got the whole picture squashed into it. The voxel mesher (engine/game/voxel.cpp) skips those faces for `cross` and `climb` blocks.
- The door repeated the same picture on both halves: the half standing on another door half maps to the picture's top, so one 64 px door spans two blocks.
- Lava came out orange-yellow: a glowing block is tint x 2 with no shading, so its texture must stay dark (crust about 40-70, cracks under 230).
- Cut-outs had a dark speckle fringe at distance: a mip texel that is mostly hole is dark but passed the old 0.02 test. The shader discards below 0.08 (linear) and crop textures keep visible texels at 110 or more.
- Ladder and crop slot icons showed their holes black: `_block_icon` (engine/game/sandbox.cpp) leaves a box block's black texels clear.

## 26 Nov 2026: the game box builds from genre words (the mechanics registry wired in)

- Built: `Lib::resolve` (engine/core/library.cpp) calls `Mech::game` (engine/core/mechanics.cpp) after the
  exact-record check (game box only; the room box is untouched). Data: `genres.json` `"bases"` (what each base really
  plays, and the record values a kept mechanic sets). Code: one `fp` record value in `Game::load_record`
  (`"fp": false` = follow camera), `Lib::_closest` (with a genre filter), `_game_base`, and `Lib::understood("game")`
  true once a word is known.
- Rule: a mechanic goes into a base's `has` only after the auto-player plays it in that base.
- Rule: a keyword build never uses the current game as its base, so the same words always give the same game.
- Bug found on the way: with a word-built game current (current points at a key that is not saved), `_game_base`
  read the missing record as a walking sim and returned `{}`, so a later Claude/desk answer crashed in `from_ai`
  (`rec.world`). Fix: an empty current record is skipped. Rule: `current` may name an unsaved prompt (streamer and
  now game); never assume `lib[area][current]` exists.

## 26 Nov 2026: pause menu, held tools, start in control, creature data keys (owner)

- Built: Escape pause menu (engine/game/game.cpp, engine/game/hud.cpp), held tools from items.json `held` (one
  builder, engine/game/hand.cpp), start in control (`ORE_START_CONTROL`, engine/game/main.cpp: "player" in a real play,
  the auto-player in tests), creatures.json `model` (index or built-in `blocky_human`, engine/game/motion.cpp
  `blocky_model`), `tint` / `c`, `scale` [x, y, z], drop chance (4th value), `angered_by` / `calms_after`, the dusk
  beetle climbing, items `gun_powder` and `rotten_meat`.
- **Found on the way:** the owner's boomer (lethal, breaks blocks) joined the night spawn pool and blew a crater
  into the night test's floor, so a tamed wolf fell into it and the "drops sticks" check saw the player die with the
  drops still flying. The night test now spawns only our own creatures; the owner's are tested on their own.
  "None appear by day" became "none in any light by day" (dark caves may have some, as designed).
  Python `json.dumps` broke a hand-edited file's layout once (items.json): hand-edited json is now changed by
  inserting text, never by re-serialising the whole file.
- **Rule:** a test that needs a quiet world switches off spawning or names its creatures; never let a hand-made
  creature's effects leak into an unrelated check.

## 25 Nov 2026: the streamer cheered when the player died (owner's play)

- **Cause:** "died" played the "hit" clip for 0.6 s and then the **cheer** clip for 1.6 s (meant as "throws itself
  back", it reads as joy); a win, a boss felled or a level had no body reaction at all.
- **Fix, one table for every template:** `Stream::REACTS` (engine/core/stream.cpp): died -> rage, win / boss_down /
  level_up -> cheer, hurt -> flinch. The rage is made from the seated pose and the arm IK, as the other seated
  movements are (no rage clip exists; wanted: one): both fists slam the desk twice (the room camera jolts, the
  existing `hit_heavy` sound), the head drops to the desk, then the body leans back with both arms thrown up. Chat's
  death pool gained "L", "unlucky", "LMAO", "KEKW", "rip", "the desk felt that". Voice off is untouched.
- **Rule:** an event's body reaction is chosen in one table; never reuse a clip for a feeling it does not show.

## 25 Nov 2026: the pointer stayed visible after closing a screen (owner's play)

- **Cause:** the stream freed or took the mouse only by comparing whether a screen was open before and after passing
  one input event to the block world. Two routes broke that: Escape shut the screen inside the block world's input
  (the mouse was taken back), then the stream's own Escape branch saw the mouse captured and freed it again; and a
  screen shut outside an input event (a death, a hand-back, anything in a tick) was never noticed. Window focus coming
  back never took the mouse again either. The scripted tests opened screens directly and never went through the
  stream's input.
- **Fix, one place:** `Sandbox::_mouse_sync` (engine/game/sandbox.cpp), every tick: a screen opened or shut by any
  route since the last tick frees or takes the mouse; focus coming back takes it while the human plays with no screen
  open. Escape with no screen open, numpad + and the auto-player are unchanged. Checks: `--sim sandbox_checks` mouse
  (E and Escape on the bag, helper, workbench, furnace, chest and trade; sleep; a death with the bag open) and
  `OreEngine.exe --selftest` checks 13 and 19 (focus, numpad +, start in control).
- **Rule:** input tests for anything the stream window handles go through the real input path, and check the real
  mouse mode, not only the game's own flags.

## 25 Nov 2026: enemies by day (owner's play), the crafting grid, the hand

- **Enemies in daylight.** Cause: the day spawner's "dark cave" search took any floor under a column's top block, and
  the top block was often a tree's leaves or an overhang, so night creatures appeared in shade in full day (the old
  test "some appear under ground by day" passed only because of this); the surface spawner also ran whenever the
  sun was under 0.35 (dusk and dawn), "dark" meant only "no torch within 8 m", and a burner standing in shade neither
  burnt nor left. Fix: `Mobs::light_level` (engine/game/hand.cpp; sky light from cells open to the sky, spreading
  sideways one level a step through air and leaves; block light from every light block) and spawning only at 0; by
  day a night creature in any light for 30 s is removed. **Rule:** "dark" is a light level computed at the cell, never
  a time of day or a distance to torches alone; a spawn test checks the light at every spawned creature, not just a
  count.
- **Crafting grid (owner):** the recipe list is gone; recipes.json has `shape`/`keys`, `shapeless`, `smelt`, `fuel`,
  normalised at load into the old `from`/`at` form so the auto-player's craft pays exactly what the grid takes
  (engine/game/crafting.cpp). Ingredient counts kept; three recipes moved station (ember block and steppe sigil from
  the furnace to the grid; 2 x 2 recipes no longer need the workbench). The furnace's slots live in `world.chests`
  (3 slots), so they are saved and dropped like a chest's.
- **Hand (owner):** engine/game/hand.cpp, boxes on the camera, no depth test (never clipped by a wall), unshaded and
  scaled by `light_level` so it follows the cave and night darkness that the world's baked vertex shading shows.

## 25 Nov 2026: the ashwing is the dragon_red model

- The boss data moved from the gargoyle entry (a x3 stand-in, now removed: no gargoyle appears anywhere) to its own
  key `dragon_red` at x1.1, with a hit box from data (`h`, `r`: the index size is clamped for ordinary creatures), a
  landing offset of 4.5 m so its wings clear the bell, and the jaw opened for each breath. Saves that recorded the
  steppe's dragon as fallen still read as fallen (the save keeps the realm, not the creature's name).

## 25 Nov 2026: automated runs make no sound (owner)

- Tests and screenshot runs played the game's sounds and music through the speakers. Now every automated run uses
  SDL's dummy audio driver (engine/core/sfx.cpp `audio_driver`), and `--sim sandbox_checks` asserts it. The Python
  helpers only write files (ffmpeg spectrogram previews, voice to wav); none plays audio.
- **Rule:** every new automated run uses the dummy audio driver; sound only when the owner plays.

## 25 Nov 2026: creature abilities as data (all off), cube slot icons, no controls hint over the game

- **Built:** `attacks` entries (damage, lethal, target / area, radius, breaks_blocks, self_destruct, windup with a
  pulsing tell, ranged), `teleport`, `carry` with `takes_blocks`, `climb` in engine/game/creatures.cpp, every key
  documented in game.md "Creature abilities" and shown only on throwaway test creatures; isometric cube icons for box
  blocks (`_cube_icon`, engine/game/sandbox.cpp); the takeover controls hint removed (owner).
- **Found on the way:** a climber stopped on top of the wall: the "no step towards a drop over 3 blocks" rule held it
  there; climbers now climb down too. The lethal check first failed because the player was still being knocked away
  from the previous creature's hits: tests that chain attacks reset the player first.

## 25 Nov 2026: block sandbox stage 4: caves, experience, repair, village, realms, dragon

- **Found on the way:** (1) Day spawns of night creatures in caves came up to the test area and took the sword
  hits meant for a goat: checks that test one creature now stop spawning first. (2) Caves near the surface cut the
  auto-player's stairs: it fell into them and stood stuck in its own holes; caves now stay at y 12 and below, and its
  stairs stop at a cave's edge (a torch there). (3) Its hut roofs fell in: gravel and sand are building blocks it
  carried, and they fall; they are no longer used. (4) A night-only creature list let realm creatures spawn at home and
  the dragon count as a wild creature; spawning now takes the pool of the realm the player is in. (5) The first
  "boss: none" override switched off only behaviour boss, not the dragon.
- **Rule:** any block that obeys a world rule (falling, decaying, growing) must be checked before a builder uses it.

## 25 Nov 2026: block sandbox stage 3, world and building; a watchable night for the auto-player

- **Built:** engine/game/sandbox_world.cpp (saving per record, falling sand and gravel, leaf decay, growth, chests),
  doors, ladders, glass (the voxel shader's frame-only see-through), chests with their screen, farming to bread,
  saplings, the compass line; block shapes in engine/game/voxel.cpp (`box`, `off`, `cross`); the auto-player's roofed
  hut with a door, torch, bench, chest and window, and its night inside (owner's coordinator: a covered pit all night
  is a black screen on the stream).
- **Found on the way:** (1) The test suite wrote a real save (`user://sandbox_saves`) on its first run: every game
  freed in a test saved on leaving, and the next test game loaded it. Fix: `SandboxWorld::SAVE_DIR = ""` (off) in
  every check and screenshot run; the save test turns it on in its scratch folder. (2) A hut's roof cannot be placed
  from the floor: the wall tops are above eye height. A pillar under its own feet in the middle reaches them; the last
  block over the pillar goes in from below against its neighbours' side faces. (3) Placing from the middle failed for
  far cells: the crosshair met the nearer floor block's top at a grazing angle, and walls placed first hid the
  corners. `_place` now checks with a ray that the face it aims at is really the first thing it meets; corners go
  first; low ring columns are filled from the room cell beside them. (4) The bot walked through a window gap into its
  own half-built hut and stood stuck: the window is now a wall block swapped for glass at the end, and a new hut never
  overlaps anything it built before. (5) Walking to a cell centre within 0.25 m oscillated (the walker steps whole
  columns): 0.42 m. (6) Hut materials ran out on the pillar where nothing can be fetched: it counts blocks before
  going up and steps out to dig more. (7) The headless check and the windowed run differ (chunks arrive
  asynchronously in the window): the windowed night first ended in a dark pit (mean brightness 0.039); the fixes
  above and a torch at its feet in a pit gave 0.158 in the hut.
- **HUD (owner):** health, hunger and armour moved from the top left to the row over the hotbar (health left,
  hunger right filling from the right with a mirrored half mark, armour above health while worn). A check reads the
  marks' rects against the hotbar's.
- **Rule:** a builder must plan every block against a face the eyes can actually see from where it will stand, in
  an order where nothing placed earlier hides a later face; check it with the ray, not with geometry by hand.

## 25 Nov 2026: block sandbox stage 2, night (hostile / neutral / ranged creatures, light, sun, taming, bed, armour)

- **Built:** the shared creature AI's other behaviours and flags (engine/game/creatures.cpp, traits in
  `game/sandbox/creatures.json`, the record override `sandbox.creatures`), bolts, the bed (fibre -> cloth -> bed),
  armour with its plate row, the use button (`use_press`, engine/game/sandbox.cpp: feed / sleep / wear / place), and
  the auto-player's night.
- **Found on the way:** (1) The first night the auto-player died 4-6 times: it fought everything in the open, and an
  archer 11 m off was outside its 10 m "threat" radius, so it never answered the bolts. (2) Its first shelter, walls
  and a roof round where it stood, could never get a roof: a block can only be placed against a face the eyes can
  see, and the top of a two-high wall is above eye height (1.6 m). Digging three down and roofing against the hole's
  own walls works; morning steps are dug back up. (3) Long jobs (a 20-block staircase) ran on into the dark: a job now
  gives up at dusk or when something hostile is within 3 m. (4) Melee hit through walls (distance only); a hit now
  needs a clear ray from the creature's chest to the eyes. (5) Seen head-on from its target a bolt hides on the archer:
  the screenshot steps aside to show it. (6) Hunger ran low over the night: hungry with no food it now hunts out to
  40 m or picks fruit from leaves. Result: 10 minutes through a night, 0 deaths, hunger never under 9.
- **Rule:** a builder that places blocks needs a visible face for every block; plan shelters from what the eyes can
  reach, not from the shape wanted.

## 25 Nov 2026: block sandbox stage 1, survival (health, hunger, food, death, melee, wear, passive animals)

- **Built:** engine/game/survival.cpp (health, hunger, eating, fall damage, knock back, death bundle and waking at
  home, the hearts / pips / flash / death screen), engine/game/creatures.cpp (one data-driven creature AI; passive goat
  and boar from `game/sandbox/creatures.json`), swords, food, `uses` and `dmg` in items.json, the auto-player eating,
  hunting, cooking and fetching its bundle. Checks: `--sim sandbox_checks`.
- **Found on the way:** (1) the landing sound never played: the fall distance was reset to 0 on the landing tick
  before the "fell more than 1.2 m" check read it (now read first, which fall damage needs too). (2) A creature
  jumping a step chose a new direction in mid-air because its x move was blocked while rising; only a blocked move on
  the ground re-chooses now. (3) Group spawns overshot the passive cap (the cap was checked once per group). (4) The
  "sand-coloured block with a paving pattern" in game-only mode was cobble lit by a torch: the light took the torch's
  full orange-yellow tint at 1.6 energy and turned grey stone sand-yellow. The light colour is now the tint halfway to
  white at 1.3 (`_torchlight`, engine/game/sandbox.cpp); the cobblestone texture still reads as rough paving close up
  (a texture for the wanted list, not a mapping error). (5) A check spent 100 s re-meshing: with `vox.sync` every
  `set_block` re-meshed a chunk at once; clear areas with sync off, then turn it on (8 s).
- **Rule:** a gameplay value that is read on the same tick it is reset (fall distance, timers) must be read first.

## 25 Nov 2026: live commentary build stopped by the owner half-way; partial code removed; voice off by default

- **What happened:** an agent adding live AI commentary (The AI writing the streamer's lines in batches) was stopped
  half-way through the stream code; the code no longer ran and the test run died.
- **Change:** the stream code went back exactly as it was before that work (every live-commentary constant,
  variable, function, call and status text removed). `tools/ai_talk.py` and `library/trends.md` are kept on disk,
  unused, for when the owner resumes it.
- **Voice off (owner: "just have no voice for now"):** one switch, off by default. Off: no line is ever spoken, the
  voice server is not started, waiting lines are never played; so no story, reactions, answers or bridges, no
  captions, the mouth stays shut, no chat message is enlarged, and nothing waits on speech. Chat, sound effects,
  music, the streamer's sitting and hands, the prompt boxes, takeover and game-only work as before. Voices, when on,
  come from Voice Tool (tools/voice_say.py).
- **Rule:** an unfinished feature never stays half-wired in shared code: finish it to inert or take it out.

## 25 Nov 2026: owner lowered the pass bar from 9/10 to 8/10

- 8 out of 10 (80 or more out of 100) for models, parts and presets; Ore is judged at 9/10. Reusing an existing part
  still needs above 90. Scores already recorded were not changed.

## 25 Nov 2026: the keyword engine (base preset + describing words, no LLM); accessory slot; variant presets removed

- **Owner:** "pink astronaut", "blind bob ross" should not need presets: the game should understand the words and modify
  the existing character (a noun plus any describing words, Scribblenauts-like, our own word list).
- **Change:** `Lib::build` (engine/core/library.cpp, streamer box): base = longest saved preset in whole words
  (fillers do not count; colour words may sit inside it; never a piece of a longer part name), else a dictionary noun,
  else compose's body; every other word an effect from `library/words.json` (+ `words_learned.json`) or a word compose
  already acts on. `compose(key, base)` keeps the preset's swaps and tints unless a word replaces them. Results are
  rebuilt every time, never saved. Unknown words go to the status line and `requests.json`; the optional ask is about
  those words only and teaches the dictionary (`_clean_words`, `learn`), missing gear is requested once per slot +
  name (`tools/gear_requests.py`). Seeded 51 archetype nouns + 1 alias from existing parts
  (`library/pregen/answers/words.json`). `swap.acc` slot + `p_blindfold`; `swap.scale`, `swap.glow` in
  engine/core/actor.cpp (IK uses world limb lengths).
- **Variants:** 61 answers that base + words rebuild (same body, same swaps, at most 3 parts tinted differently) were
  deleted from `answers/streamer.json`, with their streamer records.
- **Found on the way:** a generic tag ("hat" of the captain) swapped a hat in for "a red hat" on a preset that wears one
  (now recolours it); "a cowboy" (an alias) out-ranked "skeleton" by counting the filler "a"; a build ran while
  `index.json` was being rewritten by another tool (JSON parse errors): re-run the build when that happens.
- **Then:** a scaled streamer's arms flew across the webcam (IK read the skewed global scale back each frame and it
  compounded). Fix: each body part's local basis is reset to pure rotation every frame and IK uses the model's stored
  size. Two nouns: the LAST is the base ("pirate skeleton" = a skeleton in a tricorn). Blindfold v2 (judged 7 at v1):
  thin dark band, fitted by the bare head (head + hair fit floated it 9 cm off an afro's face); only the knot and tails
  move back past long hair (`clear_hair`).
- **Rule:** never pre-generate a variant the keyword engine can make; a word gets an entry (or an alias `same_as`) in
  the dictionary, not a preset.

## 25 Nov 2026: "minecraft" gave a walking sim: new genre "Block sandbox"; loading screen; game-only mode (numpad -)

- **Owner:** "for the minecraft game template there is no mining and no crosshair and no crafting or anything. it
  should still have all the minecraft mechanics." Then: numpad - to play the game alone, and a short loading screen
  named after the prompt.
- **Cause:** every game record was a walking sim; the desk's "minecraft" answer could only pick forest biomes.
- **Change:** genre "Block sandbox" (game.md "Block sandbox"): engine/game/voxel.cpp, engine/game/sandbox.cpp,
  engine/game/sandbox_bot.cpp, data in `game/sandbox/*.json`; the game switches on the genre (`box`); the human's keys
  and buttons go to the block world (engine/game/main.cpp), with `made` / `night` chat reactions (personas.json lines
  too). `Lib::clean` / `from_ai` take `genre` and `blocks` (unknown block names dropped; `_game_base` builds a
  sandbox on a sandbox record, a walking sim on a walking sim, which also fixes an AI walking-sim answer arriving
  while a sandbox is current). `ai_ask.py` offers the genre choice, SANDBOX BIOMES and BLOCKS. Template record
  BLOCKWORKS; the desk's "minecraft" record is a block sandbox. Loading screen and game-only mode: game.md sections.
- **Found on the way:** (1) "forest types blend along a 400 m line" failed on `biomes.size() >= 5`, not the step: the
  current game was the 3-biome desk "minecraft" record. The test now pins the template walking sim (the check is
  about the template forest); the blend step itself is 0.176. (2) The auto-player's walker fought itself on a diagonal
  next to a wall (x step, then z step, each tick): keep the step chosen until the column changes. (3) It broke its own
  hut walking through it: what it builds is in `keep`; it goes round along the wall instead. (4) `int(1.0 / 60.0 * 60.0)`
  is 0: tick loops round. (5) The game's character mover ran during the sandbox's loading screen and dropped the body
  out of the world: the sandbox owns the body in every state. (6) Writing a file with Python text mode on Windows
  turns LF into CRLF: use `newline=''` or the Edit tool. (7) The hut's look target added the spot's own height twice
  (it looked at the sky): a cell built from feet keeps y; zero it for columns. (8) `fwidth` inside a branch is
  undefined in GLSL: take derivatives before the `if`.
- **Rule:** anything a test must step (a body, a world) avoids threads when `sync` is on. The auto-player uses the
  human's controls and must look at what it acts on (the crosshair is checked before every break and place).

## 25 Nov 2026: mechanics registry, genre words left to right, the owner's catalog

- **Owner:** "fps gta" = FPS controls in a GTA-like world, "gta fps" the other way round; read left to right, the
  earlier word wins a clash; the AI only for a mechanic nobody has defined; a directory of mechanics, textures, assets,
  characters and monsters with "(done)" / "(not done)" on every line.
- **Change:** `library/mechanics.json` (337 mechanics then; 711 now), `library/genres.json` (genre words and
  game-name aliases that carry only a genre), engine/core/mechanics.cpp (resolve / status_line / queue / learn),
  `tools/make_catalog.py` -> `library/catalog/*.md` + `wanted.json`, `tools/mechanic_requests.py`. The head-part
  judgings that existed only in the session notes were written down as data:
  `library/pregen/judge/p_parts_head_01.json`.
- **Rules:** a mechanic's status changes only in mechanics.json (with `where`), never in the catalog; the catalog's
  pass bar is the judge bar (8/10); a game name in genres.json is an alias to a genre word and nothing else;
  single common nouns (farm, mine, fish, cars, board, cozy) are never genre or mechanic words, or a "sunny farm" walk
  would turn into a farming game.

## 25 Nov 2026: shine parts for dark glossy creatures; soft blends on one part (goat, voidling_small, lamplight v4)

- **Gloss on a dark part is geometry, not paint.** The grey sheet stores brightness relative to the part's own tint, so a near-black part cannot carry bright highlights. Instead, make the main part near-black (`#1e1824`) and add thin separate light parts (`shine...`, tint `#8a7aa6`) 1-2 cm proud of the surface:
  - plate-edge arcs over the top and down the sides, slanted back at the top like overlapping plates;
  - broad flat sheen strips (about 5 x 0.6 cm in section) along the top of each plate or along a back, on the side the light comes from;
  - veins as a thin raised part (`veins`, r about 0.9 cm) in a lighter purple.

  Place them with a `ring_at(path, y)` / `on(path, y, angle, lift)` helper that reads the body's own tube path (`voidling_small.py`, `lamplight.py`). Full hoops all the way round read as a wire cage, so use arcs over the top only.
- **Soft blends on one part:** the sheet only has hard rects, so stack 6 thin rects of value/6, each wider (`soft_u` for a belly or a spine stripe across u) or starting further along (`soft_v` for pale lower legs or a muzzle), in `goat.py`. One hard pale rect on a small head read as a pale lump.
- **Teeth:** 12-16 spaced teeth, thick at the root (5 cm), slightly curved, off-white, read better than 24 needles, which tangle.

## 25 Nov 2026: third pass on goat (82), voidling_small (85), lamplight (72); none confirmed above 90 yet

- **The grey painter clips at 0.56-1.3 of the tint** (`_level_paint.py`: canvas x 188 clipped to 106..244) and pulls each island's mean 40% back towards the base grey. So a dark tint cannot show gloss: the highlights come out as dark as the tint. For glossy black-purple, use a mid tint (about `#4c4060`) over a dark base rect (-0.3) with bright rim lines (+0.9), or the result is flat lavender.
- **Two body parts read as one egg when one stripe pattern runs over both.** Shield and abdomen need a narrow waist, a different height, and a keel (`tube(..., mul=[...1.2 on the top corner])`).
- **A maw needs upper and lower jaws of the same length** hinged at the back, gums on both edges, a palate and floor in the gum tint, a dark throat disc at the back, and teeth 0.14-0.3 m long (3-4x a first guess). Then the tongue must leave the mouth past the jaw tips before it rises, or it pierces the snout.
- **Heredocs:** a long Python edit in a bash heredoc failed to parse (an unmatched quote error); write the code to a file with the Write tool and run that instead (the rule from 24 Nov, again).

## 25 Nov 2026: second pass on goat (78), voidling_small (83), lamplight (60) after the main session judged them

- **The `'fur'` paint material reads as fleece:** the goat was taken for a sheep. Short-coated animals get a plain `Sheet(grad, noise, round_)` coat with a pale belly drawn as rects, not `'fur'`.
- **Carapace segments need painted plate edges:** a bright line on each plate's edge with a dark line just behind it, not only dark bands.
- **Sharp insect knees:** add a swollen knuckle ring at the knee with thinner rings just before and after it, so the joint reads.
- **Hooked pincers should hang down and curl back towards the body,** not point forward.
- **A beast's mouth is not a board with nails.** Build head and jaw as two wedges hinged at the back, with gum ridges in their own part (a separate tint), a pink mouth floor inside the trough, and teeth of mixed lengths that curve (three-ring tubes with an offset middle; fixed pseudo-random lengths so rebuilds match).
- **8-corner rings on a big round body read as boxy:** use 10 corners for the body and the head dome, and 8 for thick legs.
- **The head stays the highest point when the reference's head is:** a "heavy shoulder mass" is width and depth behind the head, not a hump taller than the head.

## 25 Nov 2026: headwear, glasses and head parts (p_* donors) for presets that missed ONE part

- **Owner:** presets must pass against a reference picture; most failed for want of one hat or head.
- **Change:** 18 donors `assets/actors/p_*` (shared plain body `_p_body.py` + only the new part): wizhat, gremlin
  (also a body), peakcap, knighthelm + _open, catears, glasses / glasses_square / sunglasses, spacehelm, stubble,
  oldwoman, pirate, chubby, headphones, sealhelm, racehelm, maidband, bull (also a body). Proposals in answers
  `_proposed`.
- **Root changes:** glasses are their own swap slot (`swap.glasses` in engine/core/actor.cpp, sidecar `glasses_tags`,
  `make_index.py` part "glasses", `make_actors.py` keeps the key, `ai_ask.py` offers them with the hats);
  `"glasses"` left `FACE_WORDS` (it borrowed a whole face just for glasses and dropped the hat), and `"big beard"`,
  `"old woman"`, `"dark stubble"` joined it (a new face could never win against a body's own face tag).
- **Found on the way:** hats sat on the gremlin's spikes (they were named `hair`, and headwear fits head + hair);
  a badge under a flaring crown and a brim over the eyes vanished in the bust shot (it looks slightly up); a closed
  helmet let long hair hang out (a `hood_*` speck hides it).
- **Rule:** see streamer.md "Part donors". A part that replaces one a body already wears needs a longer first tag and
  the rewrites must say it; shoot every part on two other characters (short and long hair) before the sheet.
- **Then (judge):** every "beard" prompt (mrbeast, keanu reeves, john wick...) got the pirate head WITH its painted eye
  patch (7/10). Root fix: sidecar `face_needs` -> index `needs`; `compose` skips such a face unless the prompt names a
  need. Reference cells that copied a known character's signature look (the pirate pair, two sci-fi soldiers, two
  bounty hunters) were regenerated as original designs.

## 25 Nov 2026: goat, voidling_small, lamplight (creatures for a video)

- **Kind `critter` and `anim` are not written by `RProp.finish`** (its `FOLDER` has no critter; bird and snow_slider were patched by hand). `tools/blender/creatures/_refview.py` `sidecar(P, kind='critter', anim='quadruped')` sets them from the build script, so a rebuild keeps them.
- **Scoring against a picture from another angle:** `_refview.py` `ref_views(P, [(name, yaw, pitch)])` renders extra coloured views after `finish()`; a side picture is yaw 90 (head on the left), a front three-quarter with the head on the left is yaw 30-65. A silhouette IoU on a perspective three-quarter picture undercounts thin legs (voidling 0.55-0.59 while reading right); judge leg bends by eye and the body by the overlay.
- **A tube that runs straight up loses its frame** with `up=(0, 0, 1)` and twists (an S-shaped tongue kinked where it turned vertical). For a path in the YZ plane pass `up=(1, 0, 0)`; the first radius is then the in-plane thickness, the second the sideways width.
- **Insect legs bend fore and aft, not up:** knees between hip and foot height, offset forward (front legs) or back (rear legs), read as jointed legs; knees above the hips looked like straight sticks from a three-quarter view.
- **Glow joints hidden inside leg tops:** put the glow balls about 5 cm outside the hip and a little above it.

## 25 Nov 2026: presets are judged against a reference picture; the build merges, never overwrites

- **Owner:** a preset must pass the judge bar (9/10 then; 8/10 since the same day); anything lower is not a preset
  (remade later from `library/pregen/REMAKE.md`).
- **Cause:** the maker scored its own answers (7+ was saved). A strict re-judging against reference pictures
  (`library/pregen/judge/`) put most of them at 6-8. The old build also wrote the live `prompts.json` many times while
  building (and `requests.json`), and restored it from a backup: both race the desk, which saves into the same file
  while the game runs.
- **Change:** answers files carry the judged `_score` (`_maker_score`, `_why`; `_unjudged` for never-judged streamers,
  which count as under the bar). The build works in a private copy of the library, then reads the live file,
  removes/adds only `"by": "claude"` keys, writes once (merging again if the file changed meanwhile) and checks no
  desk/owner record was lost. A demoted record that `current` points at stays, flagged `"keep": "owner's current"`.
- **Rule:** a preset passes against a reference picture, never the maker's own score. Never copy a backup over
  `prompts.json`; any tool that changes it computes first, then read-merge-writes once.

## 25 Nov 2026: hair parts for the presets (p_* hair donors), the balding horseshoe no longer splays

- **Owner:** presets must pass against a reference picture; most failed for one missing hair shape.
- **Change:** hair donors p_spiky, p_crop, p_ponytail, p_braid, p_braids, p_longman, p_bedhead (`build_p_*.py` on
  `_p_hair_donor.py`; words in `tools/_p_hair_side.py`), then p_topbun, p_bob, p_buzz, p_herocurl, p_twists (with a
  'sports headband' headwear part), p_frizz; 73 preset rewrites switched to their words
  (`tools/_p_hair_answers.py`; proposals in `_proposed`, never `_score`). `build_s_balding.py`: the side locks now move
  in and back as they fall (same parts, paint kept). Sheets: judge/parts_hair_01-02.png, remade_hair_01-07.png.
- **Found too:** a hairline set high (front .83-.84) reads as BALD from the front bust view: the shot sees the forehead
  and only a sliver of the crown. Keep `front` at .75 or lower unless a high forehead is the point.
- **Found on the way:** the hat/head agent and this one both named helpers `_p_*` and overwrote each other's shot and
  sheet helpers; the hair helpers are now `_p_hair*`. Agents in the same folders need their own prefix, not just a
  shared one.
- **Old hairline showing through (root fix, judge's request):** every p_* donor gets `hair_scalp` (`_p_hair_donor.py`
  `scalp`): a close cap in the hair colour down to a standard low hairline (forehead .68, temples .58, nape .24),
  parented to the hair; and `Actor::tuck_skull` (engine/core/actor.cpp) pulls the recipient's own skull above the
  brows in (up to 14%) whenever hair is swapped, so its painted hairline and kit-cut skull stay inside the new hair.
  Limits: the cap is the donor's skull shape; it does not reach below the nape or over the ears.
- **Rule:** a new hair donor's first tag must be a word no other hair uses; never add a generic tag ("spiky hair",
  "long hair") that would steal other presets. Check `answers/streamer.json` for the words before choosing.

## 25 Nov 2026: clothes read: shirt and tie, colours not neon, camo, bib apron, dress, cleaner paint

- **What:** many presets failed on clothes, not heads: suit shirt fronts a noise smear tinted with the jacket, "green"
  neon, black jackets with blue denim panels, grey lapels on a pink suit, no camo, no apron, maid apron instead of a
  dress, noisy low-detail clothing paint.
- **Causes and changes (one each):**
  - Colour words were display colours stored as tints, but a tint is paint that the actor shading shows ~2.3x
    brighter (measured on the bust shots). `Lib::paint` (`PAINT_LIFT` 2.3, engine/core/library.cpp) in `compose`;
    red, green, yellow, pink toned down to the references; olive, khaki, maroon, beige added.
  - A recoloured island kept its own hue variation (denim panels on a black tee): the material's `plain` flag, set by
    `Actor::set_tints` (engine/core/actor.cpp) for every part a colour word reaches, except head and mouth.
  - Part names no noun reached (`lapels`, `tunic`, `cardi_hem`, `sleeves`, `duster`, `cloak`): added to GROUPS.
  - The suit shirt was paint on the jacket's torso: s_gent got `shirt_front` and `tie` plates (islands placed in free
    sheet space so the layout is kept; `shirt_tie_paint.py`), collar renamed `shirt_collar`; GROUPS `tie`.
  - Camo was painted too faint: `h_soldier/camo_texture.py` stretches the fatigue islands' colour (x2.6), `--grey`.
  - No bib: s_chef `apron_bib` plate sharing the apron island. No dress body: `b_dress` (s_maid build, collar renamed
    `frill_collar`, torso/skirt repainted without the apron); t28_student tag `dress` -> `jumpsuit` (it renders a zip
    jumpsuit). Clothing could not be grafted (grafts are head pieces only), so these are bodies/parts.
  - s_strong, s_gamer, s_cowboy, s_wizard, s_queen clothing islands repainted (seams, pockets, trims; no logo), every
    other island copied back from `texture_pre_repaint.png`, `--grey`.
- **Wording (answers):** olive for army/field greens, tie colours on the suits, beige/brown chef aprons, camo soldier
  without "green top", navy dress for the student.
- **Tried and dropped:** a body-choice penalty for accessories the prompt does not name (glasses, scarf, apron,
  overalls) picked worse bodies (valkyrae on the bunny, van gogh on the wizard). Those presets need a face without
  glasses / a body without the scarf, or a way to drop a body's accessory.
- **Rule:** colours on actors go through `Lib::paint`; a garment piece's name decides which colour words reach it; a
  repaint (now Picture Maker, the ore-picture agent) never touches anything but the listed islands (copy the rest
  back).

## 25 Nov 2026: creatures move by category; the walking sim is calm (no enemies)

- **Owner:** animations for monsters and creatures too, sorted into categories so similar creatures share one set and
  nothing has two slightly different versions of a motion; small ones (rats, spiders) get nothing; humanoids use the
  player's rig; reuse as much as possible. The walking sim has no enemies, just chill relaxing vibes.
- **Change:** creatures sorted into five categories (`"anim"` in each sidecar, carried by `make_index.py`): humanoid,
  blob, quadruped, flyer, static (table in motion-sound-voice.md). One file, engine/game/motion.cpp, drives them by
  part-name patterns (no creature named in it); humanoids become actors (engine/core/actor.cpp) and play the player's
  clips. Contact sheet: `library/pregen/sheets/creatures_anim.png`. bird, fish and snow_slider re-filed as kind
  `critter` (harmless; folder unchanged); a non-static critter wanders a slow 1.5 m round and stops while the camera
  is within 4 m.
  Calm: `Lib::calm` (engine/core/library.cpp) strips enemy-kind models from any walking-sim record in `from_ai`
  and on load; the template tool refuses them and updates its three records in prompts.json instead of overwriting
  the whole file (it used to wipe the 250+ saved games); `ai_ask.py` offers CRITTERS, not ENEMIES. Template
  creatures replaced by beehive, old signpost, hay bale, snow bird (critter), old statue, mossy bench, wildflowers.
  Pregen game answers lost every enemy; answers whose whole point was the monsters were re-judged under 7 and their
  saved records taken out of prompts.json (they no longer read as their prompt). Checks: `ore_tests.exe`
  creature_and_answer_checks, `--sim checks` creature_motion.
- **Rule:** a creature never gets motion of its own: give it a category and name its parts by the patterns. A genre's
  mood rule lives in one place (`calm`) and runs wherever a record enters (answer, load), not in each data file.

## 25 Nov 2026: the streamer turns from the story to chat and back like a person

- **Owner:** "have it transition better between telling stories to talking to chat."
- **Cause:** a chat reading started at whatever pause came next and the story restarted with a generic "where was I",
  so it sounded like two tracks being switched; big game moments cut in mid-sentence; several messages meant
  story-chat-story-chat.
- **Change (`Stream::_take_break`, `_talk` in engine/core/stream.cpp; `Sfx::pool`, `BRIDGES` in engine/core/sfx.cpp;
  data in personas.json and stories.json):** breaks only at a sentence end, preferring the end of a story beat, capped
  at 10 s (`CHAT_WAIT`); up to three messages per visit; a bridge out matched to the message, a link between messages,
  a bridge back with the recap of the beat it stopped in (or a "funny you say that" link when the message touched the
  story). Rules and numbers: personas.md "Breaks". Stories got `beats` (recaps) and `words`.
- **Found on the way:** `answer` matched rule words as prefixes, so "yo" answered "how long did you work there?"
  with a hello. Now whole words.
- **Rule:** after any change to how the streamer talks, read a sample of the talk the way a viewer would hear it.

## 25 Nov 2026: the desk, the AI answers without an API key

- **Owner:** a typed prompt should go straight to a coding agent session on this PC, so play can go on while it builds.
- **Change:** `tools/ai_ask.py` falls back to a file desk (`library/desk/in|out/<id>.json`) when there is no key
  and `desk/alive` is under 90 s old. It waits 240 s (`DESK_WAIT`), and the answer goes through the same checks.
  `tools/desk.py` is the answering agent's side. `Boxes::_can_ask` (engine/core/boxes.cpp) also counts a live desk,
  the status line says "Sent to the desk..." / "The desk answered...", and `Boxes::withdraw` withdraws the requests on
  exit. The library saves `"by": "desk"`. Tests: `tests/desk_test.py`.
- **Rule:** the desk is no more trusted than the API (same `clean`). A desk answer is never logged as a paid call.
  Tests point the desk at their scratch library (`STREAM_LIBRARY`), never at `library/desk`.

## 25 Nov 2026: tests never write real library data

- **Wrong:** three times in a day test records ("a man holding a parrot", an "ignore your rules" streamer, censored
  prompts) were left in `library/prompts.json` or became the `current` streamer, and had to be cleaned by hand.
- **Cause:** the test ran on the real files, backing them up at the start and writing the backup back at the end.
  Several agents run it at once; an overlapping or killed run put back another run's half-changed copy.
- **Change:** the library has one root for saved data; `Lib::set_root(dir)` (engine/core/library.cpp) moves every
  library read and write there (read-only data such as censor.json, personas.json, stories.json and tune.json stays
  shared) and sets `STREAM_LIBRARY` for the Python tools (`tools/ai_ask.py` reads prompts.json and writes
  ai_usage.json there); a worker started with `STREAM_LIBRARY` uses that root (engine/core/worker.cpp). No
  backup-and-restore any more.
- **Rule:** tests never write real library data. A test sets a scratch root before anything loads and writes only
  through the library's own write path, never a literal `library/` path. Tools meant to write real data leave the
  root alone.

## 25 Nov 2026 (system date; after the 26 Nov entries below): the walking sim is first person, with mouse look when the human takes over

- **Owner:** first person in the walking sim, the mouse turns the view, and pressing + again gives the mouse back.
- **Change (engine/game/game.cpp, no second player or camera):** `fp` = the record's genre is "Walking sim"
  (`cam.offset` stays in the records and is ignored there). Camera at eye height 1.6 m on the player, fov 70, body
  hidden. The auto-player's eyes (`_aim`) ease towards its walking direction or a thing worth a look within 7 m that
  is not behind it, capped at 2 rad/s; pitch follows the slope. + (numpad, or main-row +/= outside the prompt boxes)
  calls `set_ai` and captures the mouse; raw mouse movement goes to `look` (pitch +-80 degrees); Escape, window focus
  loss and a prompt box taking focus free it; a captured mouse never reaches the stream UI. Hand-back points the roam
  where the human looked.
- **Found on the way:** two test runs at once (another agent's and this one) could restore each other's backup of
  prompts.json and leave a test streamer as `current`: run one at a time.
- **Rule:** a camera change is checked from inside the stream window as well as in the test; a camera that can turn
  on its own has a rate cap the test measures.

## 25 Nov 2026: slurs are censored everywhere a person's text goes

- **Owner:** "censor the n word", then "make sure the bad ones are censored".
- **Change:** one list (`library/censor.json`: the n-word in both endings and the other well-known hate slurs, no
  ordinary swearing) and one rule (`Lib::censor` in engine/core/library.cpp, mirrored by `tools/censor.py`), applied
  at every entry and exit (SKILL.md "Censored words"): prompts before matching/saving/queueing/sending, the AI's
  answer, chat text and names, the voice queue, what is said and captioned, the AI helper's user block, the voice
  server. Checks: `ore_tests.exe` censor_checks.
- **Trade-off:** whole words only, seeing through case, repeated letters, leet, look-alike letters and in-word
  separators; spaced-out single letters are joined, but longer pieces split by spaces are not, so ordinary sentences
  never lose words. The n-word alone is also caught glued inside a longer run (`"anywhere"`), with an `"allow"` list
  of real words that contain its letters (snigger, niggard and forms). "chink" (as in armour) and "retard" (the verb) are censored too; "dyke" and "negro" are not listed.
- **Rule:** a new path that shows, speaks, saves or sends a person's text calls `Lib::censor` (or `censor.py`) first.
  Audio already rendered in `assets/voice/` is not re-checked; the saved library data held none of the words.

## 26 Nov 2026: the walking sim is an endless forest; noise biomes, blending and terrain height

- **Owner:** one endless forest whose biomes are forest types, Perlin-style noise instead of random scatter, slow
  transitions, and terrain height from noise too.
- **Change (extending engine/game/worldgen.cpp, no second generator):** temperature + moisture noise fields give
  every point normalised Gaussian weights to each biome's `"at"` spot (BLEND 0.14); colour, density, height and the
  biome each thing is drawn from follow the weights. A thicket field makes clearings/thickets; the trail is narrower
  (|n| < 0.035) and thins the forest along it. Jittered 3.2 m grid (density still means things per 16 m2), notables
  first with a 1 m yard, solid things 1.2 m apart and half that inside their own chunk. Height = hills 2 m/110 m +
  bumps 15 cm/10 m + biome `"lift"`; ponds flat under -1.7 m; ground corners, normals and collision come from the same
  function. Things sit at the lowest ground under their footprint - 4 cm. Template record: 7 forest types (game.md
  "Worlds"). `from_ai` takes a biome the current game lacks from any saved game.
- **Found on the way:** (1) small rocks sunk into the ground fell under the path-finder's 25 cm "floor" cut but the
  capsule cannot climb 25 cm: the cut is now 8 cm above the ground under the box. (2) In a denser forest the auto-player
  got shut in pockets where trunks stood closer than the body: solid things now keep a 1.2 m gap. (3) The follow
  camera sat inside tree crowns: tall solid things between camera and player are hidden while in the way.
- **Rule:** a world feature is a noise field with a scale, never an unseeded scatter; anything solid placed by the
  generator leaves a body-wide gap and stays inside its own chunk; anything that must stand on the ground asks
  `WorldGen::height`.

## 26 Nov 2026: five avatar defects repeating across the pregen sheets, and balding hair

- **Hood + swapped hair** (s_gamer: every "guy in a ... hoodie", nerd, xqc): the own fringe poked through the hood's
  crown; a hood asked for together with other hair was dropped (compose erased the body's own hat, then the actor
  took all headwear off for the new hair). Fix: the actor hides the hair whenever a `hood*` piece is on the head
  (engine/core/actor.cpp); `compose` keeps the body's own headwear (`swap.hat` = the body) when it was asked for by
  name and new hair comes in (also fixes "cowboy with long hair" losing the hat). Hair without "hood" still takes the
  hood off. "top" colours the hood too.
- **Grafted headsets floated** (tyler1, timthetatman, xqc, robot with headphones): headwear was fitted by the bare
  heads' boxes, so a headset made for thick hair hovered over thin hair. Fix: `Actor::graft_onto_head` fits headwear by
  head + hair above eye level (`_crown`), so the band lands on the hair top and the cups at its sides.
- **s_queen capelet kept maroon/white**: the part name `capelet` was in no colour group, and its island (two hues)
  was divided per channel, so any tint kept a red cast. Fix: `capelet` in `dress`/`top`/`robe`; sidecar
  `"neutral": [parts]` makes `make_actors.py` divide those islands by brightness only (capelet and bodice of s_queen;
  torso and sleeves of h_footballer, which fixes "white" coming out teal).
- **s_strong V yoke and dark chest triangle**: the torso island had skin painted above the tank's scoop (it took the
  top's colour: dark triangle), and `traps`/bare arms were not skin (flat orange V; "black top" blackened the arms).
  Fix: the painter (`assets/_build/actors/s_strong/paint_texture.py` `tank`) paints the whole torso as the tank;
  sidecar `"skin": [parts]` lists bare skin below the head (s_strong, s_gremlin, s_skeleton, t30_mech, h_footballer
  forearms): only a skin colour reaches them, never a top. This also fixes gremlin/skeleton skin colours.
- **Long straight hair hung as a flat sheet** (s_queen, s_rocker, s_biker): the kit's long-hair curtain is a single
  sheet extruded straight down from ear height. Fix: rebuilt the three with the shell cut at the jaw plus `hair_back`
  and `hair_lock_L/R` tapering 5-6-sided tubes behind the shoulders/capelet (`share='hair'`, layout kept, no
  repaint). Triangles: queen 886 -> 1003, rocker 806 -> 931, biker 958 -> 1017.
- **Hair pieces** (buns, tails, braids) now take the hair's colour (`set_tints`).
- **Balding** (owner: asmongold had a full mop): new `s_balding` (horseshoe band round the back, bare crown and
  forehead, shoulder-length tubes; painted; score 92). `compose` reads "bald on top" as "balding" (not the bald
  body).
- **Left:** mohawk spikes still keep green (the spikes share one island with the shaved scalp: needs its own part);
  s_wizard and the kit's long-haired t-characters (t27_courier, t23_instructor, t25_florist) keep the curtain.
- **Rule:** a part tinted as one garment must be one colour in its island, or be listed `neutral`; bare skin below
  the head must be listed `skin`. Long hair is tubes behind the shoulders, never the kit curtain.

## 25 Nov 2026: a square patch round every avatar's mouth

- **What:** on the pregen sheets most faces had a darker square round the mouth (clear on belle, cinderella, elsa,
  ed sheeran, eminem, hasanabi).
- **Cause (baked, in `tools/make_actors.py`), two parts:** (1) the grey sheet stored `island / island average x 0.5`
  in 8 bits, so anything brighter than twice its island's average clipped to white: 8% of all pixels, 15-25% of each
  head (the dark hair in the head island pulls the average down), so the skin round the mouth was flattened; (2) the
  mouth frames sit in their own `mouth` island, processed after the head, so they were divided by that island's
  lighter average, not the head's, then drawn with the head's tint: about half as bright as the face. Measured on all
  69 actors with mouth frames: frame/face skin 0.4-0.6 before, 1.00 after. A run-time gain (sidecar mouth/head colour)
  was tried first: it brought the frames to their true colour, which is now brighter than the clipped face, so the
  patch turned light. Clipping cannot be undone at run time.
- **Fix:** `make_actors.py` `SCALE = .25` (clips ~1%, highlights only) and the frames are divided by the head's
  average in a pass after all islands; the actor's gain is 4.0 for kit sheets (2.0 stays for grey paint in a glb).
  `make_actors.py --grey` redoes only the grey sheets from `assets/_build/actors` (no Blender). The PS1 shader
  (engine/core/ps1.cpp) samples with the unshifted uv's gradients (`textureGrad`): the uv jump at the mouth's edge
  picked the smallest mipmap and drew a dark 1-px outline round the frame.
- **Side effect:** highlights that clipped before now show, so faces have shading back and white or pale parts look
  a little brighter.
- **Rule:** a colour-neutral sheet must not clip: check `max(pixel / average)` before choosing the scale. A picture
  drawn by another part's material is made neutral by that part's colour.

## 25 Nov 2026: pre-generated prompts (no API) and three compose matching bugs

- **What:** ~880 records written as hand-made the AI-shaped answers and run through the real `from_ai` (no key,
  no network): descriptive streamers, original game archetypes, pop-culture lookalikes, rooms and games. Files in
  `library/pregen/` (SKILL.md "Pre-generated prompts"). Each judged out of 10 from the built record and a picture;
  only 7+ saved; the rest is the shopping list in `library/pregen/NOT_MADE.md`.
- **compose bug 1: a colour leaked across a comma.** "yellow coat, hair up" dyed the hair ("yellow coat hair" matched
  `colour (word)? noun`), "navy coat, beard" dyed the beard. Fix: colours are matched per phrase (`,.;:!?` split).
- **compose bug 2: a borrowed face ignored the body's sex.** "glasses" or "old" on a man took the librarian's or the
  granny's face (the first donor in index order). Fix: rank adds "same sex word as the body" after own-body.
- **compose bug 3: "no hat" counted as the body tag "hat"**, so cowboy and wizard bodies won ties ("man, suit, no hat"
  gave the cowboy). Fix: "no hat" is removed from the text used to pick the body.
- **Room answers may remove template furniture** (`remove`: names in the current room, or "posters"; never desk,
  chairs, keyboard, mouse, screens, webcam; `ROOM_KEEP` in engine/core/library.cpp). Rooms no longer all keep the
  bedroom's bed.
- **Kit limits found (not code):** the dreadlocks and the quiff do not graft well onto other heads; the sealed
  helmets look odd for film armour.
- **The game's trail colour** (`world.trail`) cannot be changed by an answer: snow and desert games keep a brown path.
- **Rule:** before trusting a rewrite, look at the body `compose` picks: generic words ("man", "jacket", "hat")
  decide ties by index order; add 2-3 tags only the wanted body has.

## 25 Nov 2026: asking the AI through the API key, as cheaply as possible

- **The SDK was not importable.** `pip install anthropic` on 3.9 installed `anthropic` 0.125.0 cleanly then (the "-ip"
  warnings are a stale folder in site-packages, harmless). The game finds a Python that imports it once (`python`,
  else `py -3.13`). The `claude` CLI backend was removed: every real call is metered and capped.
- **Words already seen cost nothing.** An AI record is final; a paid call with no usable answer is remembered in
  `prompts.json` `"no_answer"`; a local record is re-asked only when `ANTHROPIC_API_KEY` is set; and a prompt the
  library fully understands (`Lib::understood`) is never sent.
- **Tokens per request (estimate at 3.5 characters a token), before -> after:** streamer ~2860 -> ~1810, room ~4340 ->
  ~990, game ~9810 -> ~1700. Names only for models, one main name per hair/hat donor, only the face words that act,
  no words already in another list; schemas carry only what the game builds from (no `known`/`describe`, `missing`
  max 3), `max_tokens` 4000 -> 1024. All three prefixes are over AI model's 512-token cache minimum.
- **compose matching** (found by a simulated run): the longest tag said wins, then the body's own part, then the
  donor's main name; a borrowed face keeps the body's own hair and headwear; a colour word is never a hair shape;
  colours reach swapped-in parts; "robe", "dress" and "beard" take colours; compose reports the words it did not use
  (`missed`).
- **Spending guard:** `library/ai_usage.json`, 300 calls or $5.00 a day.
- **Rule:** never spend a call to check a fix: `tests/ai_mock.py` proves the request path against a local mock,
  and canned answers (`AI_ASK_FAKE`) prove what the game builds.

## 24 Nov 2026: "bob ross" gave a streamer that looked nothing like him

- **Cause:** `compose` only matches the literal words against tags, so a name matches nothing useful (it picked a random agent body and saved it, so it stuck).
- **Fix:** every prompt with no exact record now also asks AI model in the background (`tools/ai_ask.py`, SKILL.md "Asking the AI at run time"); the AI rewrites the name into library words (curly mop hair, beard, blue shirt) and the record is rebuilt with `compose`. The bad saved "bob ross" record was deleted so it is asked again.
- **Rule:** the AI's answer is data like the prompt: `Lib::clean` keeps only the expected keys, cuts strings, checks models against the index and clamps numbers before anything is built. Known people come out as generic traits only. Check the type of anything from outside before comparing it.

## 24 Nov 2026: growing the library while the owner is away

- **Do not import the older ps1kit characters** (`ps1kit/builds`, anything not already in `assets/actors/`): the owner says they all scored low. New characters are built from scratch.
- **The bar** was lowered from 95 to above 90 on 24 Nov 2026 (and to 8/10 on 25 Nov). Everything that scored under 95 at the time (80 props, creatures and pickups) was deleted first, to be rebuilt from scratch; the list is `assets/_build/_logs/retired.json`.
- **One mesh agent at a time** when the owner is using the PC for something else (gaming): the packs run one after another, not together.
- Anything still under the bar is moved to `assets/_build/_below_bar/`, never left in the library.
- **Agents score themselves generously on painted boxes and thin shells**: look at every review strip and send back by name; one message with exact shape changes fixed each in minutes.
- **Tests must not name donor characters** (hair, beanie): check the donor's sidecar tags, or every new character breaks the check.
- `tools/make_actors.py` takes this project's own builds first (`tools/blender/actors/build_<name>.py`), and a character's `hair_tags` / `hat_tags` / `face_tags` can live in its sidecar instead of the `PARTS` table.

## 24 Nov 2026: the launcher

- **Rule:** when the owner says "the launcher", find the shortcut he actually uses before building a fix.

## 24 Nov 2026: third play-test by the user

- **The player kept stopping and starting.** Cause: it walked to the NEAREST thing worth a look and stood for 2.5 seconds at each, so it pottered round one small patch. Fix: it explores along a heading and only pauses while something opens (game.md).
- **The voice felt delayed and bitty.** Cause: every line was a separate reaction, rendered when needed. Fix: one continuous story rendered six sentences ahead, with chat and game reactions as breaks in it (personas.md).
- **Nobody could tell which chat message was being read.** Fix: it is enlarged and highlighted while it is read out.
- **Captions were small.** Fix: one large word at a time.
- **Stories are scored by real chat** and the scores steer both the game's choice of the next story and what the AI writes next (personas.md).
- **After editing code, the first run is a short one with a timeout:** a broken script once hung a check for minutes.
- **Never kill every engine process to stop a test** (it would take the owner's running Ore too): stop the background task that started it.

## 24 Nov 2026: character customisation

- **Parts are swapped at run time, not rebuilt.** Kit characters are already separate pieces under the head, so hair and headwear are re-parented onto another head and fitted by the ratio of the two heads' bounding boxes. No Blender step.
- **A beard is part of the face,** not headwear: taking a hat must not bring the donor's beard or hair with it (`head_own`, engine/core/actor.cpp).

## 24 Nov 2026: second play-test by the user

- **Goal gates removed from the walking sim.** The user: a walking simulator has no goal; you walk around and the streamer reacts to what happens. The glow in the arch also still showed gaps. Rule: no gates, portals or level-clear in a walking sim; things worth a look and things to use instead (game.md "Worlds").
- **The voice must be able to say anything** (read chat, answer, react). The pre-rendered batch could not, and system text-to-speech was not wanted. Voices now come from Voice Tool (tools/voice_say.py).
- **Lingering looked like being stuck** to the stuck detector, and a big building's centre can never be reached. Fix: the detector is reset while standing to look; big things are met at their wall; a target not reached in 20 seconds is skipped.
- **State that outlives a level** (`_linger`) froze the next level. Rule: every per-level timer is cleared in `Game::_reset` (engine/game/game.cpp).
- **Fonts:** the default font did not suit the games. Fix: open-licence game fonts in `assets/fonts`, picked per game (motion-sound-voice.md "Fonts").
- **A shell clean-up deleted queued voice requests while the server was running.** Rule: never delete from `library/voice_queue/` while a voice server is alive.

## 24 Nov 2026: first play-test by the user

- **The player got stuck.** Cause: the auto-player walked a fixed list of waypoints, so after the human moved the player and handed back it walked straight at the next waypoint through whatever was in the way. Fix: no routes; a path is found from the player's current position three times a second (game.md). Rule: the auto-player's plan is always made from where the player is now.
- **The ground flickered.** Causes: the ground was one 26 x 42 m box, so the PS1 vertex wobble made the whole sheet swim; the noise texture had no mipmaps and sparkled in the distance; paths and the pond were flat boxes lying on the ground. Fix: ground is one sheet of 2 m cells with path and water as corner colours, mipmaps on every texture, tighter camera depth range (game.md "No flicker").
- **The gate's glow stuck out of the arch.** Cause: a 1.9 x 3 m rectangle in an opening that is 1.78 m wide and curves in above 2 m. Fix: measured the opening from the model's vertices and stepped the glow inside it with 15 cm to spare. Rule: measure the opening; never eyeball a glow.
- **The streamer's hands glitched everywhere.** Causes: each IK joint was rotated the shortest way from its previous pose, so any change underneath made the arm spin or flip; the key target jumped from key to key. Fix: joints are built outright from target and pole every frame, targets glide.
- **The streamer was hard to see** behind the back of a monitor and a microphone. Fix: the webcam is where the monitor is, front-on; held props are hidden while seated (room.md). Rooms now show no monitor at all (owner, 8 Dec 2026).
- **"Walking simulator" means an endless world** to the user, as do sandbox, open-world and similar words: an endlessly generated world with different environments, not a small level with an end. The template game is now that (game.md "Worlds").
- **Streamer personality:** more chat interaction, no dead air, focus and rage states, never beats a boss first try (unless over-levelled) (personas.md).

## 24 Nov 2026: Blender assets, actors, animation, sound, voice

- **Kit characters are already rigs.** Their `.glb` is a tree of rigid parts with pivots at the joints, so no armature or skinning is needed: export unposed (`PS1KIT_NOPOSE=1`) and rotate the part nodes. Rule: never pose a character that will be animated; pose is animation's job.
- **The kit only keeps a painted layout if both `texture.png` and `islands.json` are in the out folder.** Copying the texture alone rebuilds the layout and the paint no longer fits. `tools/make_actors.py` copies both and checks for the kit's "layout kept" line.
- **Never write into the kit's own `out` folder.** `tools/blender/export_actor.py` redirects `Kit(...)` to the project's `assets/_build/`.
- **Colour-neutral character textures:** divide each part's island by its average colour in linear light and store that colour as the part's default tint. Tint x texture gives the original back; another tint recolours the part and keeps shading, eyes and trim.
- **Uncapped frame rates break frame-count timeouts.** Time checks out on the clock.
- **Shell here-documents mangled backslashes and quotes in long scripts.** Rule: write files with the Write tool; keep shell for running things.
- **Mixamo sitting clips lower the hips themselves.** With the old hand-written sit the room lowered the streamer by 0.45 m; with the Mixamo sit that doubled. Rule: `seat` is the chair's position on the floor, never a height fudge.

## 24 Nov 2026: template built

- **Colours came out dark and muddy.** Cause: the grey tint texture is read as sRGB, so a 0.5 grey is 0.21 in the shader. Fix: grey textures for tinting sit around **0.735** (= 0.5 linear) and the material uses a gain. Rule: paint tintable greys around 0.735, not 0.5.
- **The game camera was outside the level wall at the start.** Fix: start moved in, offset shortened. Rule: `start` + `cam.offset` must be inside the walls; check the title-screen screenshot.
- **A frame-rate readout that updates once a second is stale early on.** Rule: time a block of frames.
- **Auto-player and the log:** run 1 waits out the stuck timer once, learns `jump` for that waypoint, run 2 clears it without stopping.

## Known gaps (honest state)

- **Nobody has listened to the sounds or the voice.** They are checked by measurement only (lengths, peaks, spectrograms).
- Props, level pieces, creatures and pickups were scored by the agents that built them, from reduced review sheets, against one reference contact sheet each. Level pieces 91-95, pickups and creatures 88-95, humanoid monsters 84-91 (goblin, orc and zombie read as grim humans with teeth; their faces need paint). Scores are in the sidecars.
- Mixamo clips were checked in the game on the walk only; the other nine converted without error but nobody has watched them.
- No foot IK on slopes yet.
- Four more personality archetypes are only described, not written.

## Ideas for the auto-player

- Learn a waypoint's `reach` and approach speed per game, not only the fix.
- Try fixes in the order that worked most often in other games of the same genre.
- For jumps over gaps: time the jump from the distance to the edge (a ray down ahead of the player) rather than on contact.

## 25 Nov 2026: desert pack (mud_house, tunnel_wall, knife, waterskin, peach)

- **`tube()` axes:** `rx` is sideways = path direction x `up`, `ry` is along `up`. A blade along X with `up=(0,-1,0)` has `rx` vertical (blade height) and `ry` the thickness; a strap whose broad side must face the camera needs `rx` = width. The first knife and strap came out edge-on because the two were swapped. Check the side render before scoring.
- **Recessed holes in a leaning wall:** cut the wall into a grid at every hole edge, skip the cells inside, then add the reveal quads and a back panel 15 cm in (`mud_house.py` `wall()`). Squeeze u with the lean so the wall ends still meet the rounded corners at every height.
- **An exact boolean can silently return almost nothing.** Jittering the slab's top row made the union and difference collapse to 4 triangles with no error. Only the `tile=` assert caught it. Rule: after a boolean, check the triangle count and the bounds; keep the slab's outer rows flat and add raggedness after the boolean.
- **Open tiling ends show the inside.** A cave cut into a solid slab with its ends and back removed shows the tunnel tubes from the side and from behind. Keep tunnels about 0.3 m clear of the tile ends and accept that the piece is seen from the front only.
- **Painted ramps look flat from the front.** `lit()` bands with the default lo/hi make a front-on rock face read as a flat plane. tunnel_wall stayed at 84 after three attempts. Next try: a thicker ledge jutting about 1.3 m, a ragged top added after the boolean, stronger lo/hi on the rock ramp, and rubble on the tunnel floors.
- **Rework after the main session judged them (25 Nov 2026):** mud_house 85, tunnel_wall 65, knife 84, waterskin 72, peach 88. All five were scored low on colour and surface, not shape. Rule: The judge sees the coloured render, so a single tint on one flat grey part reads as flat. Split regions that differ in colour into their own parts:
  - mud_house: brick panes 1.5 cm proud of the wall, and the reveals as their own darker part 28 cm deep;
  - peach: the blush as a patch of faces with its own tint;
  - knife: the steel as a gradient with one light line down the edge.
  Strap and loop curves need 8 or more segments (a quadratic curve through 9 points), never 3-4 straight bends.
- **Exact booleans in a chain, again:** unioning the mouth rims before cutting the tunnels made the first cut collapse the mesh to 2 faces, even though every operand was manifold. Clamping a rim's points to the tile edge had made overlapping faces. Rules:
  - apply each boolean on its own with `modifier_apply`, keep a copy of the mesh, and undo any step that loses over 20% of the faces (`tunnel_wall.py` `boolean()`);
  - cut first, then union the rims;
  - shrink a rim to fit the tile instead of clamping its points.
- **Stepped strata:** two vertex rows per layer, a recessed foot then a lip jutting out. Lips may only move down and feet only up, or the rows cross and the boolean fails.
- **Round 3 (judge: knife 86, waterskin 84, tunnel_wall 74):**
  - The knife's pale blue-white blade was the sidecar tint `#d8dde4`, which is bluish. Rule: steel takes a neutral mid-grey tint (`#a2a29e`), a darker band on the spine side and one bright line down the edge.
  - A small painted patch on a 64 px texture reads as a pixel square: raise the pickup texture to 128.
  - A tiling piece can have broken ends: give both ends the SAME jagged profile 6 m apart (x = -3 + e(z) and 3 + e(z)) so neighbours interlock. Pass no `tile=` (that assert needs straight ends), remove the end faces by testing points against e(z), and drop the slivers the boolean leaves on the ends (they render as long sticks).
  - A rim that will not union is rebuilt with fresh random breaks, up to 5 tries.
- **What blocks tunnel_wall:** a stack of jittered rock layers made from a grid, painted by facing, reads as planks or logs, not the reference's cracked, blocky rock. The reference's look is mostly painted detail (cracks, block edges, warm-grey mottling) on irregular blocks. To reach 90 it needs either a hand-sculpted block layout (separate rock chunks in different sizes, not grid rows) or a painted texture (Picture Maker, the ore-picture agent) made colour-neutral like the characters. Both are beyond the grid-and-boolean recipe.
- **A highlight can cover the whole view and look flat** (waterskin, 25 Nov 2026): the belly ellipse spanned the whole front, so every visible texel was equally bright and the render came out one flat brown, though the texture had strong contrast. Rule: sample the render, not the texture. Keep a highlight to about a third of the visible side, with the rest darker.
- **A lighter region on a tube without new geometry:** let `tube()` draw into a recorder object (any class with `face(pts, uvs)`). Send the chosen faces to their own lighter-tinted part, rescale their UVs to the new island, and redraw the parent's Sheet ops in the new island's coordinates so seams and patches carry across (`waterskin.py`).

## 30 Nov 2026: Mechanics refactor trace

The silent simulation can capture game hook order and per-tick state, plan, HUD and event changes. It uses fixed input, a pinned calendar and seeds, synchronous chunks, and scratch saves per case. Use the comparison command in README.md when moving hooks to the registry.

## 30 Nov 2026: The AI planning and live chat

Added opt-in stage-one draft generation to the Game prompt and rate-limited viewer replies to the in-game Chat box. Drafts add validated work to the existing queue. Chat sends one viewer message at a time to AI model and keeps a separate usage log. README.md lists both switches.

## 2 Dec 2026: Saltglass Station

- Motel wall coverings use a separate grey cloth texture and warm tint. A staged storm swaps in stained walls, dims the ambient fill and extinguishes the desk lamp before the physical shutter rises. Verify both lighting states and the first chamber at player eye height.
- The walking capsule steps over risers up to about 9 cm. Tall rises in this campaign are split into shallow steps. Route around the edge of placed ballast on a plate before testing the gate approach.
- A pressure lane uses its beam path to transport both the operator and loose ballast. Keep the marked launch and catch positions clear of cosmetic models. In authored auto-play input, use an inspect radius that the walking capsule can reach beside furniture.
- The `relay_route` and `relay_autoplay` sims follow all transitions and assert required events, achievements and the ending. See the Saltglass build guide for exact commands and evidence.
- Scrub volumes check cargo separately from players. Relay plates can use the optional `ballast_only` field to keep player weight from opening a bulkhead.
- Auto Generation of a never-built game (not Refresh): when Judge exits 0 and the title now has a saved record, the shell submits it as a game prompt so the television switches to it; with no saved record the status reads "Finished without a playable game (see log)" and nothing switches (engine/shell/main.cpp tick_generation).
- 5 Dec 2026, usage meter: an AI session on the coding agent sign-in (no `ANTHROPIC_API_KEY` in its environment) now records tokens only, no dollars (`tools/ore_usage.py` `UsageCall.subscription`, set in `tools/ore_judge_events.py` `run_session`); before, every AI call was priced at list rates, so the footer rose during subscription work. Rows written earlier keep their old dollar estimate. Check: `tests/ore_usage_test.py`.
- 5 Dec 2026, room background work: a judged answer that swaps a room part's glb renames the part (`_item_name`); `Lib::work_answer` now stores the score under the new name and drops the old key unless duplicates of the old model remain, so `plan()` no longer sees an unscored part and re-queues a finished room (check in `ore_tests` work_checks).
- 5 Dec 2026, `tools/make_index.py`: skips non-dict JSON (menus' prompts.json lists), reads and writes utf-8 (no PYTHONUTF8 needed), writes LF, and keeps existing index entries for sidecars deeper than `assets/<kind>/<name>/` (portal2 `*_prop`/`*_vfx`, `ry_*` pickups, added by hand) while their .glb exists; `make_catalog.py` writes LF so a run no longer churns every catalog line on Windows.
- 5 Dec 2026, Portal 2 collision (note game_portal2_collision_20261205): floor props were ghost placements, so the player walked through them. Builders now pass `solid=True` (build_solo `prop`, early_chambers `add_prop`, first_device/laser_chambers `prop`, late_solutions `part(..., solid=1)`); the placement keeps `ghost` plus a `solid` mark through the dress passes (they strip ghost dressing) and `build_solo.save` drops both, so it collides through its sidecar `solid` box. Solid now: vault furniture, planters, floor tripods, switch posts (sidecar box 1.05 m so line-of-sight use of the cap still reaches it), coop box displays, arched grilles, guide strips, the low instrument housing in sp_a1_intro3, the floodlight tower (its existing collider). Kept ghost with reason: finale target sentries (moved by scenes), stop_the_box hybrid tripods (route stands there), the bts1 ledge post (in the first shot line), the tb_wall_button post (breaks the timed funnel ride). Routes step around solid posts (intro2 press, catapult_intro plate drop). Probe: `work/portal2-collision-repair/class_probe.py`. Combined architecture meshes still have walk-through gaps (`gap_check.py`, `gap_probe.py`), not fixed.
- 6 Dec 2026, claim and complete marks, readable at start-up (nothing repeated or lost):
  - Unbuilt titles in the work queue: a game job with prio "new" in library/work/in is a whole unbuilt title. At engine start (not automated), `title_jobs(true)` in engine/shell/main.cpp puts each one whose prompt has no saved game on the generation queue through `queue_generation` (the same dedupe a typed title uses, so it never starts twice; notepad/wrench and the TV switch as for a typed title). Nothing retired such jobs before: now a built title's jobs move to library/work/done (at start, and in tick_generation right after a successful build), so they never restart. `ore_judge.py --parts` skips them (the generation session owns them). Check: `tests/planner_queue_test.py` (`--selftest title-jobs`).
  - Resuming a title: `ore_judge.py --game` for a title with `library/build_plans/games/<slug>_generation_plan.md` sends `resume_prompt` (continue, keep COMPLETE rows whose output exists, redo IN PROGRESS rows from an earlier run, retry BLOCKED rows whose blocker was a denied tool). The claim/complete rule is in docs/PLAN_FAST_GAMES.md#schedule-parallel-work-for-any-game, linked from ore-judge.md; the run id is in Judge's appended system prompt. Check: `tests/ore_refresh_test.py` ResumePlanTest.
  - Desk jobs: `desk.py take` writes `claim {pid: ORE_CLAIM_PID, at}` into taken/<id>.json; `ore_judge.py --parts` sets ORE_CLAIM_PID to its own pid and first runs `desk.recover()` (under the session lock): a claim whose owner is gone goes back to in/, one with made/<id>.json stays taken and is listed for judging only (not remade). The engine launches `--parts` for taken jobs too (count is in + taken). Check: `tests/desk_test.py`.
  - Note repairs: `.repair` (text being repaired) was both claim and completion, so a repair cut off (engine closed, crash, failure) was skipped forever. Now `start_repair` also writes `.repairing`; `ore_judge.py --fix-note` deletes it on exit 0; a note with `.repairing` is rerun (once per engine start after a failure, retried after a busy 75).
  - Start-up log lines: "Unfinished desk jobs: waiting [...], claimed [...], claimed-and-interrupted [...], made-awaiting-judging [...]", "Unfinished title build: '<title>' (<job>), queued for generation", "Unfinished note repairs: waiting [...], claimed-and-interrupted [...]".

## 7 Dec 2026: pvstelblu showed the old spiky sunburst hair
- Cause: the record took only `hair_spike_*` from `p_softfluff`; `hair`, `hair_scalp` and `hair_fringe_*` still came from `p_bigspiky`, so the soft hair never showed. Fix: every hair part in the swap now points at `p_softfluff`. Rule: when a hair donor replaces another, swap every `hair*` part name it has, not only the spikes.
- 7 Dec 2026 pvstelblu "no neck": the grafted head (p_slimsmile RAISE) sat on the roll neck. Fix at the cause: RAISE .045 and the s_rollneck neck tube extended to 1.63 so the gap is filled with skin, not air.
- 7 Dec 2026 pvstelblu: owner asked for the neck "a bit shorter": RAISE .045 -> .035 (the s_rollneck neck tube stays at 1.63, hidden inside the head).
- 7 Dec 2026 pvstelblu: owner asked for the neck shorter again: RAISE .035 -> .028.
- 7 Dec 2026 pvstelblu: owner asked for the neck shorter a third time: RAISE .028 -> .024.
- 7 Dec 2026 pvstelblu: owner set the head lift to 1.5 cm: RAISE .024 -> .015.
- 7 Dec 2026 pvstelblu: owner set the head lift to 0.1 cm: RAISE .015 -> .001.
  (the first .001 rebuild kept the old head: the render matched 1.5 cm pixel for pixel; re-running make_actors fixed it. Check the head accessor min in the .glb after a RAISE change.)
- 8 Dec 2026 rooms: twelve new room prompts built from reference pictures (records in `library/pregen/rooms/<slug>.json`, merged into `library/prompts.json`; brief `library/pregen/rooms/BRIEF.md`). Owner: rooms show no computer monitor, only keyboard, mouse and microphone (room.md and its reference prompt changed to match). New tool `tools/room_fit_camera.py` fits a room camera from reference points. Room lessons are in scoring-lessons.md (log, 8 Dec 2026).
- 8 Dec 2026 webcam refresh: "Refresh failed: Unknown collar donor" whenever the current streamer swapped a part that is not an indexed streamer part (pvstelblu: collar, hips, upper arms from `s_rollneck`). `tools/refresh_webcam.py` `appearance` now also accepts a donor that is an indexed body with a part of that name; a donor without the part is still refused. Check: last line of `tests/webcam_judge_test.py` (seen failing without the fix). Five saved streamers (ibai, man in a red jacket, middle aged man, zombie survivor and one more) still name a hat donor that has no hat: left for the owner.
