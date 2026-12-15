# Port status: Godot project -> Ore Engine

What this is: every function group of every `.gd` file under `game/`, `stream/` and `ps1/`, and every `check(...)` of
`tests/test_stream.gd`, `tests/mechanics_test.gd`, `tests/sandbox_test.gd`, `tests/sandbox_bot_test.gd` and
`tests/mouse_test.gd`, with its C++ counterpart in `engine/`. It was the gate for removing Godot.

Godot was removed on 28 Nov 2026 (stage 6, merge `aadc7510`); the old project is kept in git at commit `634d7a60`. This
page is now the record of where each Godot file went. C++ paths below are relative to `engine/` (`game/sim.cpp` is
`engine/game/sim.cpp`); `tools/*.py` paths are from the repo root.

Date: 2026-11-27, end of the hardening pass. Every check listed as ported was run in this pass and passes:
`ore_tests.exe`, `OreEngine.exe --sim checks` (which ends with `sandbox_checks`) and `OreEngine.exe --selftest`
(checks 1-19; stage 5a added checks 20-23, stage 5b checks 24-27 and stage 5c checks 28-31, see "Stage 5" below). "Source" lines below were checked by reading the code, as before.

## Still not ported, and why

Test checks (5, all Godot-only, nothing to port):
- test_stream.gd "no script error in the ring checks", mechanics_test.gd "no script error while the games ran",
  sandbox_test.gd "no script error during the run": Godot's Logger error count.
- test_stream.gd "all Claude checks finished", "all stages finished": the Godot harness's own stage counters.

Test checks ported with a difference (10): listed below as `[difference]`, each with what it leaves out.

Source (7 groups):
- game/sandbox_bot.gd `_on_side`: dead code (no caller).
- ps1/ps1_character.gd, the whole file (4 groups): the hand-modelled code character; see "Left out on purpose" at the
  end. Decided in stage 6: dropped.
- stream/sfx.gd `_heartbeat` and stream/stream.gd `_warm_voice`: the voice server's keep-alive and warm-up; Ore Engine
  never starts or asks the voice server (the voice switch is off in both).

Legend:
- `[ported]`: the C++ file and function.
- `[difference]`: ported, with the named difference.
- `[not ported]`: and why. "Godot-only" = belongs to the Godot editor or test harness, nothing to port.

Not covered (GDScript outside these folders, still Godot-only): `customiser/`, `film/`, `tools/*.gd`,
`tests/test_character.gd`, `tests/shot*.gd`, `tests/claude_sim/`. All of these, `engine/tools/godot_*.gd`,
`parity_dump.gd` and the one-off stage scripts were deleted in stage 6. `engine/tools/parity.py` and
`engine/tools/chat_parity.py` now compare the engine against the saved answers in `engine/judging/golden/`.

## Source files

### game/blocky.gd
- [ported] build (the six-box blocky_human model) -> game/motion.cpp blocky_model
- [ported] _ready, _process (an arm swings with the opposite leg) -> game/motion.cpp Motion::setup / Motion::process (quadruped arms)

### game/bow.gd
- [ported] _init, arrow, pull -> game/bow.cpp Bow::init / arrow / pull
- [ported] tick, shoot, _fly, _burst -> game/bow.cpp Bow::tick / shoot / _fly / _burst

### game/crafting.gd
- [ported] _init, all, result, _repair, take -> game/crafting.cpp Crafting::init / all / result / _repair / take
- [ported] click, _moved, _shift, close, _wear -> game/crafting.cpp Crafting::click / _moved / _shift / close / _wear
- [ported] furnace, smelt_of, tick, pay_fuel, has_fuel -> game/crafting.cpp Crafting::furnace / smelt_of / tick / pay_fuel / has_fuel
- [ported] known, show_ghost -> game/crafting.cpp Crafting::known / show_ghost
- [ported] build, show, follow, _press, _scroll (the screen's widgets) -> game/hud.cpp sandbox_ui (drawn from Crafting's state; help_first is the scroll)

### game/creature_ai.gd
- [ported] setup, apply_override, _drops, _size, _tints (traits from creatures.json) -> game/creatures.cpp Mobs::setup / apply_override / _drops / _size / _tints
- [ported] spawning: spawn, update, _try_spawn, room_for, _cave_spot, _cave_spot_ok, _villagers, _cleared, _remove -> game/creatures.cpp Mobs::same names
- [ported] behaviour: hostile, _provoked, _think, _reach, _sun, _open_sky, _pet, _villager, _boss -> game/creatures.cpp Mobs::same names
- [ported] movement: _move, _cliff, _shut_door, _take_block, hold -> game/creatures.cpp Mobs::same names
- [ported] attacks: _attacks, _strike, _hit_player, area, _teleport_when, teleport, valid_stand, _puff, _dragon, _shoot, _fly -> game/creatures.cpp Mobs::same names
- [ported] pick, hurt, feed, count, threat, _hides_sky -> game/creatures.cpp Mobs::same names
- [ported] light_level -> game/hand.cpp Mobs::light_level

### game/game.gd
- [ported] _ready, load_record, _reset -> game/game.cpp Game::ready / load_record / _reset (the level is made off the render thread by Game::prepare, then load_record)
- [ported] game_name, fit_size, _loading_screen -> game/game.cpp Game::game_name / _loading_screen, game/hud.cpp fit_size / hud_draw
- [ported] boss_may_fall, goal, _notice, _aim, _bot -> game/game.cpp Game::same names
- [ported] _map, _open_cell -> game/game.cpp Game::_map / _open_cell
- [ported] _physics_process -> game/game.cpp Game::physics (+ Game::process)
- [ported] look, set_ai, _human, _typing -> game/game.cpp Game::look / set_ai / _human, game/game.h typing
- [difference] _move -> game/game.cpp Game::_move + Game::move_and_slide: Godot's CharacterBody3D / physics engine replaced by own capsule-against-boxes-and-ground code (45 degree floors, 9 cm step, 10 cm snap)

### game/hand.gd
- [ported] setup, tick (the hand's moving values) -> game/sandbox.cpp Sandbox::setup / Hand::tick
- [ported] _part, _mat, shape_of, _hold (the held model) -> game/hand.cpp hand_part / hand_draw

### game/pause.gd
- [ported] _init, save_options, set_on -> game/game.cpp Game::ready (reads user sandbox_options.json) / save_options / set_pause
- [ported] apply -> game/game.cpp Game::apply_options + core/sfx.cpp Sfx::set_master (VOLUME: the game worker, and the room worker by its "volume" event)
- [ported] _build, _show_page, _button, _slider, _put_option -> game/hud.cpp pause_menu (other games) / sandbox_pause (block sandbox)
- [difference] _stream (scene-tree search for the stream) -> replaced by the Game::mouse callback (game/game.h)

### game/realms.gd
- [ported] _init, realms, middle, plan, _gate, _put, _arch, _plate -> game/realms.cpp Realms::same names
- [ported] activate, tick, travel, _dragon, ring, fallen -> game/realms.cpp Realms::same names

### game/sandbox.gd
- [ported] setup, spawn, ready_to_show, tick -> game/sandbox.cpp Sandbox::same names
- [ported] _exit_tree (save on leaving) -> game/game.cpp Game::load_record and game/main.cpp save() (saved when played over 1 s)
- [ported] _mouse_sync, _notification (focus back) -> game/sandbox.cpp Sandbox::_mouse_sync, called from game/main.cpp frame on focus in
- [difference] _stream (scene-tree search for the stream) -> replaced by the Game::mouse callback
- [ported] body: _move, _on_ladder, _hits, _wet, hits_box, top_hit, land_y, eye, aim, feet -> game/sandbox.cpp / sandbox.h Sandbox::same names
- [ported] mining and placing: look, held, mine_time, harvests, _dig, _break, drop, orb, attack, wear, _carry, place -> game/sandbox.cpp Sandbox::same names
- [ported] use_press, toggle_door, store, fetch, compass, tell, _inside -> game/sandbox.cpp Sandbox::same names
- [ported] bag: count, add, put, take, select, swap, near, lacks, listed, craft, _room, nice -> game/sandbox.cpp Sandbox::same names
- [ported] set_open, input -> game/sandbox.cpp Sandbox::set_open / input
- [ported] _day, night, daylight, _torchlight -> game/sandbox.cpp Sandbox::_day / daylight / _torchlight, sandbox.h night
- [ported] _block_icon, _cube_icon, _shape_icon, looked_at -> game/sandbox.cpp Sandbox::same names
- [ported] widgets: _hud, _first_row, _fill, _show, _slot, _box -> game/hud.cpp sandbox_ui / slot_view / flat

### game/sandbox_bot.gd
- [difference] _init, run, _release, _wait, _wait_s -> game/sandbox_bot.cpp Bot::init / run / resume / _release / _wait / _wait_s: a Windows fiber that switches back each tick instead of GDScript coroutines awaiting `ticked`
- [ported] planning: _plan, _tier, _wanted, _station, _make, _best, _armour, _has_bed, _needles, _in_reach -> game/sandbox_bot.cpp Bot::same names
- [ported] night and hut: _evening, _sleep, _enclosed, _shelter, _material, _climb_out, _night_in, _hut, _hut_ready, _hut_near, _in_hut, _door_shut, _restock, _pillar, _roofed, _furnish, _sort -> game/sandbox_bot.cpp Bot::same names
- [ported] food and animals: _pet, _tame, _food, _food_count, _eat, _prey, _hunt, _shoot_at -> game/sandbox_bot.cpp Bot::same names
- [ported] controls and work: _around, _dbg, _blocks, _to_hand, _tool_for, _look, _face, _mine, _place, _walk_to, _kept, _passable, _open, _face_walk, _tree, _chop, _dig, _ores, _place_station, _lit_near, _torch_here, _cave_beside, _wander -> game/sandbox_bot.cpp Bot::same names
- [ported] _ring_first_corners, _square, _ring -> game/sandbox_bot.cpp Bot::same names
- [not ported] _on_side: no caller in sandbox_bot.gd (dead code)

### game/sandbox_world.gd
- [ported] _init, changed, tick, wake -> game/sandbox_world.cpp SandboxWorld::init / changed / tick / wake
- [ported] water: _fall_step, _lv, _fed, _flow_step, pail -> game/sandbox_world.cpp SandboxWorld::same names
- [ported] leaves and growth: _decay_one, _log_near, _fall_leaf, _grow, _tree -> game/sandbox_world.cpp SandboxWorld::same names
- [ported] chest -> game/sandbox_world.cpp SandboxWorld::chest
- [ported] saving: path_for, _v, _vi, read, edits_of, restore, _slot, save -> game/sandbox_world.cpp SandboxWorld::same names (same file format, opens in both)

### game/survival.gd
- [ported] _init, tick, tire, hurt, _die, _wake, _take_pile, sleep, pile_near -> game/survival.cpp Survival::same names (init in sandbox.h)
- [ported] add_xp, level, level_part, spend_levels -> game/survival.cpp Survival::same names
- [ported] hud, _marks, _show (bars, flash, death screen) -> game/hud.cpp sandbox_ui / mark / fill_of

### game/village.gd
- [ported] plan, _hut, _put -> game/village.cpp Village::plan / _hut / _put

### game/voxel.gd
- [ported] setup, _textures, _ore, _cracks, _models -> game/voxel.cpp Voxel::same names
- [ported] world: form_boxes, chunk_of, weights, top, _top, _biome, realm_at, _realm_floor, _realm_chunk, generate, _pond, _caves -> game/voxel.cpp Voxel::same names
- [ported] mesh_arrays, _cell -> game/voxel.cpp Voxel::mesh_arrays / _cell
- [ported] get_block, solid, set_block, surface, ray -> game/voxel.cpp Voxel::same names
- [difference] streaming: update, _remesh, _cheb, _ready_around, _start_data, _start_mesh, _run, _finish -> game/voxel.cpp Voxel::same names: own std::threads (below-normal priority, MAX_JOBS) instead of WorkerThreadPool; GL uploads a few per frame on the render thread
- [ported] _exit_tree -> game/voxel.cpp Voxel::free_all

### game/worldgen.gd
- [ported] setup, chunk_of, update, _build -> game/worldgen.cpp WorldGen::setup / chunk_of / update / build
- [ported] next_notable, next_notable_ahead, node_at, has_gate, gate_at, next_gate -> game/worldgen.cpp WorldGen::same names
- [ported] weights, height, _raw_height, ground, thicket, _colour, _foot -> game/worldgen.cpp WorldGen::weights / height / raw_height / ground / thicket / colour / foot

### ps1/ps1_actor.gd
- [ported] load_clips, setup, _load, _adopt, _drop, _ancestors -> core/actor.cpp load_clips / Actor::setup / adopt / drop / children, core/world.cpp model_cached
- [ported] swaps: _head_extras, _graft_head, _graft_onto_head, _clear_hair, tuck_skull, _crown -> core/actor.cpp Actor::head_extras / graft_head / graft_onto_head / clear_hair / tuck_skull, _crown (static)
- [ported] set_tints -> core/actor.cpp Actor::set_tints
- [ported] play, _process, _reach, _aim -> core/actor.cpp Actor::play / update / reach / aim

### ps1/ps1_character.gd
- [not ported] default_look, _ready, set_look, self_check, OPTIONS: the hand-modelled code character; used only by customiser/customiser.gd and tests/test_character.gd, neither part of the port
- [not ported] painting: _v, _uv_rect, _paint, _px, _paint_face, _paint_eyes, _mouth_frame, _paint_front: same reason
- [not ported] mouth, blink, _process: same reason
- [not ported] modeller: _sw, ring, loft, _cap, _project, _tri, _mesh, _build, _short_hair_rings, _hair: same reason

### ps1/ps1_creature.gd
- [ported] dress, _ready, _free, _where -> game/motion.cpp Motion::setup (a humanoid becomes an Actor)
- [ported] set_state, set_velocity -> game/motion.cpp Motion::set_state, Motion::velocity set by the caller
- [ported] _process, _extras, _wander -> game/motion.cpp Motion::process

### ps1/ps1_world.gd
- [ported] v3, material, mipmapped -> core/world.cpp v3 / world_material, core/ps1.cpp texture_create (mipmaps)
- [difference] build, _box -> core/world.cpp world_build / box_add: collision is a list of solid boxes (turned about y only) read by the game's own mover, no physics bodies
- [ported] sky -> core/world.cpp world_build (View sky, ambient, sun, fog) drawn by core/ps1.cpp
- [ported] load_glb, _dress -> core/world.cpp load_glb (cgltf) with the part colours

### stream/library.gd
- [ported] paint, read, write, set_root, _at, norm -> core/library.cpp Lib::same names (core/gd.cpp: Godot's strings, JSON and hashes)
- [ported] censor -> core/library.cpp Lib::censor
- [ported] resolve, _closest, compose, parts_of, build -> core/library.cpp Lib::same names
- [ported] dictionary, _meanings, _tokens, _tag_phrases, _inside, _tag_part, _words, understood -> core/library.cpp Lib::same names
- [ported] clean, _clean_words, learn, _queue_gear, _queue_words, ask_text, from_claude, calm, _game_base, _room_now, _item_name -> core/library.cpp Lib::same names
- [ported] is_local, desk_alive, desk_withdraw, no_answer, mark_no_answer -> core/library.cpp Lib::same names
- [ported] _text, _num, _colour, _part_tints -> core/library.cpp Lib::same names
- [ported] font -> game/hud.cpp lib_font
- [ported] persona_for, voice_for, set_current -> core/library.cpp Lib::same names

### stream/mechanics.gd
- [ported] data, build, _tokens -> core/mechanics.cpp Mech::data / build / _tokens
- [ported] game, resolve, status_line -> core/mechanics.cpp Mech::game / resolve / status_line
- [ported] queue, learn -> core/mechanics.cpp Mech::queue / learn

### stream/sfx.gd
- [ported] _ready, _stream -> core/sfx.cpp Sfx::setup / _start / preload (SDL3 audio)
- [difference] set_voice, warm -> core/sfx.cpp Sfx::set_voice / warm: the voice shape and personality are set, but no line is warmed up (warm is empty)
- [not ported] _heartbeat: keeps tools/voice_server.py alive; Ore Engine never starts the voice server
- [difference] _request, prepare -> core/sfx.cpp: never asks the voice server to render; with the voice switch on only lines already in assets/voice play (the switch is off in both)
- [ported] _process, _file, _job, _play -> core/sfx.cpp Sfx::process / _file / _job / _play
- [ported] _pick, play, loop -> core/sfx.cpp Sfx::same names
- [ported] speak, say, answer, has_line, pool, line, word, talking, pending, hush, voice_level -> core/sfx.cpp / sfx.h Sfx::same names

### stream/stream.gd
- [ported] _ready -> room/main.cpp init, game/main.cpp init
- [not ported] _warm_voice: asks the voice server for this world's lines; Ore Engine never asks it (voice off in both)
- [ported] chat: _on_game, chat_in, _read, _kind, _related, _words, _now, _chat_line -> core/stream.cpp Stream::same names
- [ported] talk: _recap, _beat_in, _bridge, _back_line, _take_break, _talk, _asker, _next_story -> core/stream.cpp Stream::same names
- [ported] boxes: apply, _live, _can_ask, _ask_switch, _python, _ask_claude, _claude_answered -> core/boxes.cpp Boxes::apply / _live / _can_ask / ask_switch / _python / _ask_claude / _claude_answered
- [ported] _exit_tree -> core/boxes.cpp Boxes::withdraw
- [ported] _show -> room/main.cpp show / commit (room, streamer), game/main.cpp show / commit (game; only "Walking sim" and "Block sandbox", the only genres game.gd has)
- [ported] _input -> shell/main.cpp input_event (F11, Alt+Enter, keys to both workers), room/main.cpp event, game/main.cpp event (+, -, =, Escape, sandbox buttons)
- [ported] _notification, _mouse -> game/main.cpp frame (focus lost or a box typing frees the mouse) / mouse, shell/main.cpp feed_workers (relative mouse mode)
- [ported] set_game_only, _press -> core/stream.cpp Stream::set_game_only / _press, game/main.cpp "game_only" event
- [difference] _process -> core/worker.cpp watchdog (one per worker; perf_log has "worker" and no "nodes" count; a drop during a live rebuild is logged, the game not paused), start capture in game/main.cpp frame
- [ported] _puppet, _desk_rage, _room_shake -> core/stream.cpp Stream::same names (the auto-player's key presses come from game/main.cpp)
- [ported] _chat_show -> core/stream.cpp Stream::chat_text, shell/main.cpp draw_chat
- [ported] _frame, _view, _ui -> shell/main.cpp panel / draw_area / draw_ui (ImGui, at Godot's rects)
- [difference] _prompt_box, _submit, progress, _loading -> shell/main.cpp prompt_box / pump_prompts / ring, game/main.cpp progress: the latest waiting prompt per area is held by the shell; builds run off the worker's render thread instead of "on the frame after the ring shows"; the saved-prompt list arrow is new in Ore

## Test checks

### tests/test_stream.gd
_avatar_checks
- [ported] "a visor pane ('glass') is drawn see-through, glasses frames stay solid" -> tests/ore_tests.cpp avatar_checks
- [ported] "a hood asked for stays on new hair and hides it ..." -> tests/ore_tests.cpp avatar_checks
- [ported] "a grafted headset sits on the hair it lands on" -> tests/ore_tests.cpp avatar_checks
- [ported] "under swapped-in hair the head's own skull is tucked in" -> tests/ore_tests.cpp avatar_checks
- [ported] "a dress colour reaches the capelet" -> tests/ore_tests.cpp avatar_checks
- [ported] "a suit colour reaches the lapels, the tie takes its own colour ..." -> tests/ore_tests.cpp avatar_checks
- [ported] "parts marked neutral ... are colourless in the grey sheet" -> tests/ore_tests.cpp avatar_checks
- [ported] "bare skin parts below the head take the skin colour ..." -> tests/ore_tests.cpp avatar_checks
- [ported] "very long hair is a shell to the jaw plus pieces of its own ..." -> tests/ore_tests.cpp avatar_checks
- [ported] "pieces of the hair (buns, tails) take the hair colour" -> tests/ore_tests.cpp avatar_checks
- [ported] "a colour word recolours its whole part (paint hues drop out) ..." -> tests/ore_tests.cpp avatar_checks
- [ported] "\"balding\" and \"bald on top\" give balding hair ..." -> tests/ore_tests.cpp avatar_checks

_forest_checks
- [ported] "same seed twice: the same forest, thing for thing" -> game/sim.cpp checks()
- [ported] "forest types blend along a 400 m line" -> game/sim.cpp checks()
- [ported] "every thing's base sits on the ground under it ..." -> game/sim.cpp checks() (message drops "sunk a little on slopes"; the test still allows it)
- [ported] "no two solid things overlap; each pair leaves a 1.2 m gap" -> game/sim.cpp checks()
- [ported] "the steepest ground in 400 x 400 m ... under the 18 degree cap" -> game/sim.cpp checks()
- [ported] "an old saved game naming \"ruins\" still builds, on rolling ground" -> game/sim.cpp old_ruins (the ruins record written to the scratch prompts.json, as Godot does)
- [ported] "a Claude answer naming an old biome the forest lacks takes it from a saved game" -> game/sim.cpp old_ruins

_takeover_checks
- [ported] "numpad + hands control to the human and captures the mouse" -> shell/selftest.cpp check 9
- [ported] "the mouse turns the view right and up at once" -> shell/selftest.cpp check 9 (the captured mouse's move through the shell)
- [ported] "looking up stops at 80 degrees" -> shell/selftest.cpp check 9
- [difference] "+ again frees the mouse; the auto-player carries on the way the human looked" -> shell/selftest.cpp check 9: the heading carried on from the human's look is not checked
- [ported] "the main-row +/= key takes over too" -> shell/selftest.cpp check 9
- [ported] "Escape only frees the mouse, the human keeps playing" -> shell/selftest.cpp check 9 (on the title, where Escape is no pause, as in Godot at frame 6)
- [ported] "losing the window frees the mouse" -> shell/selftest.cpp check 9 (the shell's window-focus flag, set by the self-test: the window is hidden)
- [ported] "a prompt box taking the cursor frees the mouse" -> shell/selftest.cpp check 9 (the shell's typing flag, set by the self-test)
- [ported] "= typed in a prompt box does not hand back" -> shell/selftest.cpp check 9
- [ported] "numpad + hands back from anywhere" -> shell/selftest.cpp check 9
- [difference] "numpad - shows the game alone over the whole window ..." -> shell/selftest.cpp check 9 + tests/ore_tests.cpp "numpad - pauses chat and the streamer ...": hidden widgets, the window rect and the "Game only" HUD text are not asserted
- [ported] "+ still swaps control inside game-only" -> shell/selftest.cpp check 9
- [ported] "numpad - again restores the stream layout, frees the mouse, the auto-player plays" -> shell/selftest.cpp check 9

_censor_checks
- [ported] "%d listed-word variants become asterisks of the same length ..." -> tests/ore_tests.cpp censor_checks
- [ported] "%d ordinary words and sentences pass unchanged" -> tests/ore_tests.cpp censor_checks
- [ported] "tools/censor.py gives the same result, and the Claude helper's user block is censored" -> tests/ore_tests.cpp censor_checks
- [ported] "a game prompt with a listed word is queued" -> tests/ore_tests.cpp censor_checks
- [ported] "a prompt's listed word never reaches the saved key, the request queue or what is sent to Claude" -> tests/ore_tests.cpp censor_checks
- [ported] "Claude's answer is censored too (titles, missing parts)" -> tests/ore_tests.cpp censor_checks
- [ported] "a chat message and viewer name with listed words are displayed censored, also while read out" -> tests/ore_tests.cpp stream_room_checks
- [ported] "the text queued for the voice is censored ..." -> tests/ore_tests.cpp stream_room_checks

_creature_checks
- [ported] "every creature (%d) has exactly one animation category" -> tests/ore_tests.cpp creature_and_answer_checks
- [ported] "every small creature ... is static" -> tests/ore_tests.cpp creature_and_answer_checks
- [ported] "a quadruped's legs move in two diagonal pairs" -> game/sim.cpp creature_motion
- [ported] "a blob hops keeping its volume and never sinks into the ground" -> game/sim.cpp creature_motion
- [ported] "a humanoid creature is an actor playing the player's own walk clip ..." -> game/sim.cpp creature_motion
- [ported] "a static creature gets no motion node" -> game/sim.cpp creature_motion
- [ported] "the creature motion script names no creature" -> game/sim.cpp creature_motion (the script is game/motion.cpp)
- [ported] "no saved walking sim has an enemy in it" -> tests/ore_tests.cpp creature_and_answer_checks
- [ported] "a Claude answer adding an enemy to the walking sim loses it; a critter stays" -> tests/ore_tests.cpp creature_and_answer_checks
- [ported] "Claude's game vocabulary offers critters and no enemies" -> tests/ore_tests.cpp creature_and_answer_checks (runs tools/claude_ask.py, as Godot does)

_sandbox_checks
- [difference] "the owner's \"minecraft\" prompt is a block sandbox (still the desk's record)" -> tests/ore_tests.cpp "\"minecraft\" still loads the saved block sandbox unchanged": the "by": "desk" mark is not checked
- [difference] "a game opens on a loading screen named after its prompt, its title under it" -> game/sim.cpp "a game opens on its loading screen": the name and title texts are not checked
- [difference] "the loading screen stays at least 1.2 s, then fades into the game" -> game/sim.cpp "after 1.6 s the title ..." / "the loading screen has faded out by 0.3 s" (walking sim, not the sandbox)
- [ported] "a 150-character name shrinks to fit three lines" -> game/sandbox_checks.cpp stream_sandbox (game/hud.cpp hud_fit)
- [ported] "a record with no prompt shows its title; a listed word in the prompt shows censored" -> game/sandbox_checks.cpp stream_sandbox (the censored half too)
- [ported] "a chunk is made the same from the same seed (and differently from another)" -> game/sandbox_checks.cpp stream_sandbox
- [ported] "hidden faces are left out" -> game/sandbox_checks.cpp stream_sandbox
- [ported] "the ray finds the block under the crosshair, and it is outlined" -> game/sandbox_checks.cpp stream_sandbox (the outline: Voxel::target)
- [ported] "holding the button breaks the block over time ... by hand, with the axe ..." -> game/sandbox_checks.cpp stream_sandbox (by hand, the axe on key 2, the cracks, each log picked up)
- [ported] "stone gives nothing without a pick, iron ore needs a copper pick ..." -> game/sandbox_checks.cpp stream_sandbox
- [ported] "placing puts the held block against the face looked at ...; placing into the player is refused" -> game/sandbox_checks.cpp stream_sandbox (placing into the player refused too)
- [ported] "crafting: logs -> planks -> sticks -> a workbench; the pick is refused until a workbench stands near ..." -> game/sandbox_checks.cpp stream_sandbox
- [ported] "E opens the bag and the recipe list" -> game/sandbox_checks.cpp stream_sandbox (the list: Sandbox::listed; the panel is drawn from the same state)
- [ported] "E again closes it" -> game/sandbox_checks.cpp mouse "%s: open frees the mouse, E shuts it ..."
- [ported] "what was placed survives its chunk being dropped and made again" -> game/sandbox_checks.cpp stream_sandbox
- [ported] "in its first minute the auto-player chopped %d logs and made %d planks" -> game/sandbox_checks.cpp stream_sandbox
- [ported] "after five minutes it has a pick, dug stone, placed blocks ..." -> game/sandbox_checks.cpp stream_sandbox
- [ported] "a game answer's genre and block colours are cleaned; unknown block names are dropped" -> tests/ore_tests.cpp creature_and_answer_checks
- [ported] "a Claude answer choosing the block sandbox builds one ..." -> tests/ore_tests.cpp creature_and_answer_checks
- [ported] "Claude is offered the genre choice, the sandbox biomes and the block names" -> tests/ore_tests.cpp creature_and_answer_checks (runs tools/claude_ask.py)

_talk_checks
- [ported] "a chat message typed mid-sentence is read only after that sentence ends" -> tests/ore_tests.cpp talk_checks
- [ported] "story -> bridge out -> name, message and reply -> bridge back with the recap ..." -> tests/ore_tests.cpp talk_checks
- [ported] "three waiting messages are read in one visit, linked, with the \"lots of you\" bridge" -> tests/ore_tests.cpp talk_checks
- [ported] "no bridge twice in a row over 30 visits" -> tests/ore_tests.cpp talk_checks
- [ported] "no message waits longer than %.1f s ..." -> tests/ore_tests.cpp talk_checks
- [ported] "an urgent game moment cuts in at the next sentence end, not mid-sentence" -> tests/ore_tests.cpp talk_checks
- [ported] "a death makes the streamer rage ...; a boss felled is a cheer; a hit a flinch" -> tests/ore_tests.cpp reaction_checks
- [ported] "after every break the story goes on from the next unspoken sentence ..." -> tests/ore_tests.cpp talk_checks
- [ported] "every personality has 2+ short bridges per pool; one without gets the neutral pool" -> tests/ore_tests.cpp talk_checks

_voice_off_checks
- [ported] "voice off: nothing is queued or said, not even a rendered line" -> tests/ore_tests.cpp "voice off: nothing is queued or said" and "voice off (the owner's switch) ..."
- [ported] "voice off: no caption, the mouth stays shut, no message enlarged over 10 s; chat still scrolls" -> tests/ore_tests.cpp stream_room_checks

_keyword_checks
- [ported] "enough one-word presets to test on" -> tests/ore_tests.cpp keyword_checks
- [ported] "\"pink %s\": the preset's body, hair, hat and face, the outfit pink ..." -> tests/ore_tests.cpp keyword_checks
- [ported] "\"blind %s\": the blindfold goes on, everything else stays" -> tests/ore_tests.cpp keyword_checks
- [ported] "\"%s with sunglasses and a red hat\": both applied" -> tests/ore_tests.cpp keyword_checks
- [ported] "an unknown word goes to the ask path, which carries only the base and that word" -> tests/ore_tests.cpp keyword_checks
- [ported] "a preset's word glued inside a longer word ... is never the base" -> tests/ore_tests.cpp keyword_checks
- [ported] "an exact saved record still wins" -> tests/ore_tests.cpp keyword_checks
- [ported] "size words scale the streamer within the limits" -> tests/ore_tests.cpp keyword_checks
- [difference] "a material word lights every part" -> tests/ore_tests.cpp "a material word asks for the glow look ...": checks the record's glow flag, not the lit parts
- [ported] "one word, a meaning for each box: \"blind\" ..." -> tests/ore_tests.cpp keyword_checks
- [ported] "a word with a thing meaning and a describing meaning picks by its place" -> tests/ore_tests.cpp keyword_checks
- [ported] "a mapping onto a part nothing has is rejected" -> tests/ore_tests.cpp keyword_checks
- [ported] "a learned word works at once and on any base, with no call" -> tests/ore_tests.cpp keyword_checks
- [ported] "a gear request lands once however many words wait on it" -> tests/ore_tests.cpp keyword_checks
- [ported] "a word whose gear is not built yet builds without it and says so" -> tests/ore_tests.cpp keyword_checks
- [ported] "the waiting word starts using the part once it is indexed" -> tests/ore_tests.cpp keyword_checks
- [ported] "20 mixed keyword prompts: deterministic, no ask, no saved preset" -> tests/ore_tests.cpp keyword_checks

_ask_checks
- [ported] "the Ask Claude switch is OFF by default" -> tests/ore_tests.cpp claude_checks
- [ported] "OFF: no call, even with the stream as the current scene" -> tests/ore_tests.cpp "OFF: no call, even in a real play"
- [difference] "ON is remembered in tune.json and says plainly when no key is set" -> tests/ore_tests.cpp "ON is remembered in tune.json": the no-key text (drawn by shell/main.cpp) is not checked
- [ported] "ON, but not a real play ...: no call, no live marker for the helper" -> tests/ore_tests.cpp claude_checks
- [ported] "OFF again, remembered" -> tests/ore_tests.cpp claude_checks

_ring_checks
- [ported] "game: busy from Enter, a prompt entered meanwhile waits" -> shell/selftest.cpp check 18 (through box_enter, the shell's Enter path)
- [ported] "game: the ring fills with the real loading ..., then only the latest waiting prompt went in" -> shell/selftest.cpp check 18 (found and fixed: the ring went back from the build's time ring to the loading screen's own; it now shows 0 while the build runs; and the worker's ring is now written once a frame)
- [ported] "game: free again, the ring is quiet, the box says what it is for" -> shell/selftest.cpp check 18
- [ported] "streamer: nothing built in the frame of Enter, built %d frames later ..." -> shell/selftest.cpp check 18 (found and fixed: the waiting prompt went in as soon as the first build was on screen; core/worker.cpp now holds it until the ring has run RING_MIN)
- [ported] "room: what is typed while it loads stays in the box" -> shell/selftest.cpp check 18 (the shell's box text, g_box_text)
- [ported] "hammering Enter 90 times in all three boxes: each area ends on its latest prompt" -> shell/selftest.cpp check 18 (90 Enters through box_enter in one shell frame)
- [not ported] "no script error in the ring checks": Godot-only (Logger error count)

_process (stages)
- [ported] "<area> prompt reloads the same record" -> tests/ore_tests.cpp stream_checks
- [ported] "streamer built from what exists" -> tests/ore_tests.cpp stream_checks
- [ported] "captain picked, coat turned red" -> tests/ore_tests.cpp stream_checks
- [ported] "a keyword build is not saved; an old locally composed record ... still counts as local ..." -> tests/ore_tests.cpp stream_checks
- [ported] "long hair is taken from a long-haired character" -> tests/ore_tests.cpp stream_checks
- [ported] "the beanie comes from a character who wears one" -> tests/ore_tests.cpp stream_checks
- [ported] "the beard brings a bearded face" -> tests/ore_tests.cpp stream_checks
- [ported] "a face with painted extras (an eye patch) is borrowed only when the prompt names them" -> tests/ore_tests.cpp stream_checks
- [ported] "glasses are their own piece, worn with a hat, no face borrowed for them" -> tests/ore_tests.cpp stream_checks
- [ported] "a borrowed face keeps the body's sex; a colour stays inside its own phrase" -> tests/ore_tests.cpp stream_checks
- [ported] "\"no hat\" does not pick a body that has a hat" -> tests/ore_tests.cpp stream_checks
- [ported] "a mixed streamer loads: doctor body, ponytail, captain's hat" -> tests/ore_tests.cpp avatar_checks (the actor built, not only the record)
- [ported] "actor is rigged: named parts and shared clips" -> tests/ore_tests.cpp avatar_checks
- [difference] "streamer box did not touch the game" -> separate worker processes; shell/selftest.cpp check 7 checks the game worker does not restart on a streamer prompt
- [ported] "a game with no known word is queued, not invented" -> tests/ore_tests.cpp stream_checks
- [ported] "prompts are cut to 150 characters" -> tests/ore_tests.cpp stream_checks
- [ported] "auto-player cannot beat a boss first try, can on the second, or when over-levelled" -> game/sim.cpp checks()
- [ported] "personality and voice pitch follow the character" -> tests/ore_tests.cpp stream_checks
- [ported] "mouth frames match the face skin, no square patch" -> tests/ore_tests.cpp avatar_checks
- [ported] "endless world: 7 x 7 chunks around the player" -> game/sim.cpp checks()
- [ported] "same seed, same world; a walking sim has no goal gates" -> game/sim.cpp checks()
- [ported] "a typed chat message is shown, queued to be read out and answered by name, never obeyed" -> tests/ore_tests.cpp stream_room_checks
- [ported] "a story is being told and real chat is counted towards its score" -> tests/ore_tests.cpp stream_room_checks
- [ported] "a room answer may take out only furniture that is in the room, never the desk or chair" -> tests/ore_tests.cpp claude_checks
- [ported] "the room is built without the removed furniture" -> tests/ore_tests.cpp claude_checks
- [ported] "a desk answer is cleaned like any other and saved as \"by\": \"desk\"" -> tests/ore_tests.cpp claude_checks
- [ported] "an injected Claude answer is cleaned" -> tests/ore_tests.cpp claude_checks
- [ported] "a headless run with no canned answer never starts a call" -> tests/ore_tests.cpp "a run with no canned answer never starts a call"
- [ported] "a prompt is understood only when the library acts on every word (synonyms count)" -> tests/ore_tests.cpp claude_checks
- [ported] "an understood prompt and a template record make no call, and the understood one is final" -> tests/ore_tests.cpp claude_checks
- [ported] "a prompt with no saved record asks Claude in the background, once for two quick submissions" -> tests/ore_tests.cpp claude_checks
- [ported] "the answer teaches the words (a noun, an unknown part dropped), nothing is saved as a preset" -> tests/ore_tests.cpp claude_checks
- [ported] "bearded face from the learned gear" -> tests/ore_tests.cpp claude_checks
- [ported] "the answer is shown in the streamer area" -> tests/ore_tests.cpp claude_checks
- [ported] "the gear it lacks is requested once, with the word waiting on it" -> tests/ore_tests.cpp claude_checks
- [ported] "the learned words never call again, on any wording" -> tests/ore_tests.cpp claude_checks
- [ported] "a prompt with a word the library lacks (parrot) is sent" -> tests/ore_tests.cpp claude_checks
- [ported] "no usable answer: remembered, the keyword streamer stays" -> tests/ore_tests.cpp claude_checks
- [ported] "a prompt that already cost a call with no answer is never asked again" -> tests/ore_tests.cpp claude_checks
- [ported] "an answer that builds nothing is remembered too; no canned answer, no calls" -> tests/ore_tests.cpp claude_checks
- [ported] "walking sim is first person: the camera is at eye height on the player, level, and the body is hidden" -> game/sim.cpp checks()
- [ported] "a walking sim: Escape pauses (the menu, the mouse freed, the world still) and Escape again resumes with mouse look" -> shell/selftest.cpp check 9 (and game/sim.cpp without the mouse)
- [ported] "auto-player wandered %.0f m over rolling ground to %d things worth a look ..." -> game/sim.cpp checks()
- [ported] "it never stood stuck" -> game/sim.cpp checks()
- [ported] "its first-person view never turned faster than %.1f rad/s" -> game/sim.cpp checks()
- [ported] "the game told the streamer what came into view and where it is" -> game/sim.cpp checks()
- [ported] "old chunks are dropped behind the player" -> game/sim.cpp checks()
- [ported] "a fixed level with a goal still works: reached round a wall, no stuck waits" -> game/sim.cpp checks()
- [ported] "voice off: a game load still completes and plays (the fixed level ... was won)" -> game/sim.cpp checks() (after the fixed level)
- [not ported] "all Claude checks finished": Godot-only (the harness's stage counter)
- [not ported] "all stages finished": Godot-only (the harness's stage counter)
- [ported] "a static creature's parts have not moved since the creature checks" -> game/sim.cpp checks() (at the end)
- [ported] "the real %s is byte for byte as it was at the start" -> tests/ore_tests.cpp checks()

### tests/mechanics_test.gd
- [ported] "gta fps -> %s" -> tests/ore_tests.cpp mechanics_checks
- [ported] "gta fps drops first person for third person (camera)" -> tests/ore_tests.cpp mechanics_checks
- [ported] "fps gta -> %s" -> tests/ore_tests.cpp mechanics_checks
- [ported] "fps gta drops third person" -> tests/ore_tests.cpp mechanics_checks
- [ported] "a long game name is one word" -> tests/ore_tests.cpp mechanics_checks
- [ported] "no-group mechanic added once" -> tests/ore_tests.cpp mechanics_checks
- [ported] "three genre words, fillers skipped" -> tests/ore_tests.cpp mechanics_checks
- [ported] "racing after a block world keeps the block world, walking and first person" -> tests/ore_tests.cpp mechanics_checks
- [ported] "an unknown word is reported" -> tests/ore_tests.cpp mechanics_checks
- [ported] "block sandbox is built (day and night partial)" -> tests/ore_tests.cpp mechanics_checks
- [ported] "gta fps split" -> tests/ore_tests.cpp mechanics_checks
- [ported] "status line: ..." -> tests/ore_tests.cpp mechanics_checks
- [ported] "private table" -> tests/ore_tests.cpp mechanics_checks
- [ported] "genres.json is consistent" -> tests/ore_tests.cpp mechanics_checks
- [ported] "missing mechanics queued once" -> tests/ore_tests.cpp mechanics_checks
- [ported] "the queue keeps words and prompts" -> tests/ore_tests.cpp mechanics_checks
- [ported] "a learned word means a genre" -> tests/ore_tests.cpp mechanics_checks
- [ported] "a bad answer is refused" -> tests/ore_tests.cpp mechanics_checks
- [ported] "a new mechanic is added as not done" -> tests/ore_tests.cpp mechanics_checks
- [not ported] "no script error while the games ran": Godot-only (Logger error count)
- [ported] "real %s untouched" -> tests/ore_tests.cpp "the real library/%s is byte for byte as it was at the start"
- [ported] "leaving a block world for a walking sim: no script error, the save is the block world's own with its seed" -> game/sim.cpp mechanics_games (message without "no script error": Godot-only)
- [ported] "\"minecraft\" still loads the saved block sandbox unchanged" -> tests/ore_tests.cpp game_box_checks
- [ported] "an exact record wins over its genre words" -> tests/ore_tests.cpp game_box_checks
- [ported] "gta fps plays in third person, fps gta in first person" -> tests/ore_tests.cpp game_box_checks
- [ported] "the status line names what was built and what is not; the title stays the base's own" -> tests/ore_tests.cpp game_box_checks
- [ported] "a game name with another word gives that game's genre, a world of its own" -> tests/ore_tests.cpp game_box_checks
- [ported] "a game built from words is not saved" -> tests/ore_tests.cpp game_box_checks
- [ported] "an unknown word is named and queued once, a not-built mechanic once" -> tests/ore_tests.cpp game_box_checks
- [ported] "a prompt with no known word is queued as before" -> tests/ore_tests.cpp game_box_checks
- [ported] "known words with nothing built load the closest and say what is missing" -> tests/ore_tests.cpp game_box_checks
- [ported] "a Claude or desk answer builds while a word-built game is current" -> tests/ore_tests.cpp game_box_checks
- [ported] "genre words build three kinds of game, each named after its prompt" -> tests/ore_tests.cpp game_box_checks
- [ported] "%s (%d words, e.g. %s): loads, the auto-player walks %.1f m in 4 s, %d stuck waits" -> game/sim.cpp mechanics_games

### tests/sandbox_test.gd
_run
- [difference] "the Master bus is muted for the whole run (automated runs make no sound)" -> game/sandbox_checks.cpp: checks SDL's dummy audio driver instead
- [not ported] "no script error during the run": Godot-only (Logger error count)
- [ported] "the real %s is unchanged" -> game/sandbox_checks.cpp sandbox_checks

_survival
- [ported] "a new game starts with 20 health and 20 hunger, shown as 10 hearts and 10 pips on the TV" -> game/sandbox_checks.cpp
- [ported] "the bars sit on the hotbar: health from its left edge, hunger to its right edge ..." -> game/sandbox_checks.cpp
- [ported] "a hit takes health: 15 shows as 7 and a half hearts, with a red flash" -> game/sandbox_checks.cpp
- [ported] "a hit from the east knocks the player west and up" -> game/sandbox_checks.cpp
- [ported] "a 2-block fall does nothing, a 9-block fall costs %d health" -> game/sandbox_checks.cpp
- [ported] "holding the use button with food in hand eats one after 1.2 s ..." -> game/sandbox_checks.cpp
- [ported] "hunger drains 1 a minute standing and faster walking" -> game/sandbox_checks.cpp
- [ported] "a full stomach heals 1 health every 3 s ...; at hunger 12 nothing heals" -> game/sandbox_checks.cpp
- [ported] "starving costs 1 health every 5 s but never the last point" -> game/sandbox_checks.cpp
- [ported] "broken leaves sometimes give fruit" -> game/sandbox_checks.cpp
- [ported] "raw meat and a stick make cooked meat, only at a furnace" -> game/sandbox_checks.cpp
- [ported] "a new wood pick has 60 uses; ... at 0 it breaks and is gone" -> game/sandbox_checks.cpp
- [ported] "at 0 health: a death screen for 3 s, everything left where it fell, then awake at home ..." -> game/sandbox_checks.cpp
- [ported] "walking back to the spot takes everything back (the worn pick keeps its wear)" -> game/sandbox_checks.cpp

_creatures
- [ported] "the creature traits come from game/sandbox/creatures.json, the models from the index" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "in daylight passive animals appear round the player ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "at night no passive animals appear" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a creature hops up a one-block step and sees a 6-block drop as a cliff" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "the mine button hits a creature under the crosshair ... and a passive one runs off" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a wood sword hits for 4: two hits fell a goat, it drops raw meat ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a fallen creature is gone a moment later" -> game/sandbox_checks.cpp (stage 4b-2 groups)

_hand
- [ported] "the hand: a fist on the camera, lit by day; held, the mine button jabs it forward ..." -> game/sandbox_checks.cpp
- [ported] "the hotbar switches what the hand holds ...; hidden while the bag is open; dark at night" -> game/sandbox_checks.cpp
- [ported] "every one of the %d tools and the torch has a held model with a grip ..." -> game/sandbox_checks.cpp

_owner_bits
- [ported] "the owner's boomer: built-in blocky_human (six boxes, 1.8 m), tinted, walks ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "scale [1, 1.5, 1]: 1.5 times as tall, the same width" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "the owner's tallerman loads ... and spawns at night in the dark" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a drop's optional chance: 0 never, 1 always, no fourth value as before" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a fallen boomer drops gunpowder, a zombie rotten meat; eating rotten meat gives 2 hunger" -> game/sandbox_checks.cpp (stage 4b-2 groups)

_woolly_and_bed
- [ported] "the fleeceback (woolly model, four legs that walk) spawns by day on grass and drops wool and meat" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "3 wool + 3 planks make a bed; a placed bed is drawn by its model ..." -> game/sandbox_checks.cpp (the wool from a felled fleeceback, topped up by hand if short)
- [ported] "a saved bed comes back turned the way it was placed" -> game/sandbox_checks.cpp

_bow_water_shapes
- [ported] "the bow: held 1 s it is fully drawn ..., the arrow flies 12 m on its arc and hurts the creature ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a tap shoots nothing; an arrow into the ground sticks in it and the block stays" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a burst arrow ... hurts all three creatures round it, breaks no block, and not the player" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a slab sits in the lower half of its cell ...; a slab placed on a slab of its kind makes the whole block" -> game/sandbox_checks.cpp
- [ported] "a stair placed looking east rises to the east ...; walking east with no jump climbs it ..." -> game/sandbox_checks.cpp
- [ported] "looking north it rises north; mined, a stair drops itself; slot icons are drawn in 3D ..." -> game/sandbox_checks.cpp
- [ported] "a pail of water poured makes a spring; its rills run 3 out ..." -> game/sandbox_checks.cpp
- [ported] "saved and loaded: the spring and its rills, the slab (still half high) and the east-facing stair" -> game/sandbox_checks.cpp
- [ported] "the pail scoops the spring back up and every rill it fed dries away; the east stair mined drops a plain stair" -> game/sandbox_checks.cpp
- [ported] "a 12 m fall into deep water costs nothing; the jump swims up ...; swimming is slow" -> game/sandbox_checks.cpp
- [ported] "the auto-player shoots arrows at a dragon on the wing ... and goes on with its day" -> game/sandbox_checks.cpp (stage 4b-2 groups)

_grid
- [ported] "shaped recipes match anywhere in the grid ... and mirrored ...; shapeless in any cell ..." -> game/sandbox_checks.cpp
- [ported] "the bag's grid is 2 x 2 (4 cobble: stone bricks); a pick needs 3 x 3: only at a workbench ..." -> game/sandbox_checks.cpp
- [ported] "the result: a click takes one making onto the cursor; shift+click makes all the grid allows ..." -> game/sandbox_checks.cpp
- [ported] "right click picks up half (10 -> 5) and puts down one; shift+click moves a stack ..." -> game/sandbox_checks.cpp
- [ported] "closing the screen puts the grid and the cursor stack back in the bag; with the bag full they drop at the feet" -> game/sandbox_checks.cpp
- [ported] "the use button on a furnace opens it: ore in, cobble refused as fuel, a stick burns for one smelt ..." -> game/sandbox_checks.cpp
- [ported] "the helper lists only what seen items make and a click shows its pattern faintly in the grid" -> game/sandbox_checks.cpp
- [ported] "every item is still made: each of the %d recipes from its own pattern, each smelt in the furnace" -> game/sandbox_checks.cpp

_darkness
- [ported] "by day: open ground light %d, under a roof %d, under leaves %d, a shut room %d; the spawner's search finds dark floor ..." -> game/sandbox_checks.cpp
- [ported] "a torch lights the shut room and ground 4 m off; open ground at night is dark" -> game/sandbox_checks.cpp
- [ported] "five daytime minutes (150 tries): no night creature on the surface, none in any light ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "%d of 12 night creatures left on the surface 35 s after dawn ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)

_night
- [ported] "each creature's traits default from creatures.json (dusk walker hostile and burns, ...)" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "at night hostile creatures appear in the dark" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "torches everywhere keep night creatures away ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a dusk walker smoulders under the open sky by day ...; under a roof it does not" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a dusk walker walks up and hits for %d; in iron armour the same hit takes %d and the suit wears" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a wolf (neutral) leaves the player alone, and turns on them when hit" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a bone archer keeps %.1f m or more away and shoots bolts you can see ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "it drops sticks when it falls" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "three pieces of meat tame the wolf; a goat will not take fruit" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "the tamed wolf follows and fights a dusk walker that comes for the player" -> game/sandbox_checks.cpp (stage 4b-2 groups)

_override
- [ported] "\"tameable\": \"all\" makes every creature tameable; ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "\"hostile\": \"none\" is a peaceful world ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)

_bed_and_armour
- [ported] "fibre (from pine needles) -> cloth -> a bed at the workbench, placed like a block" -> game/sandbox_checks.cpp
- [ported] "the use button on a bed by day makes it home; at night it sleeps till morning, but not with a dusk walker near" -> game/sandbox_checks.cpp
- [ported] "after a death you wake at the bed" -> game/sandbox_checks.cpp
- [ported] "6 hide make hide armour; the use button puts it on and 2.5 plates show under the pips" -> game/sandbox_checks.cpp

_building
- [ported] "a door goes in two high and shut (solid); the use button opens it ... and shuts it again" -> game/sandbox_checks.cpp
- [ported] "a creature walking at a shut door stays behind it" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "breaking either half takes the whole door back as one" -> game/sandbox_checks.cpp
- [ported] "walking into a ladder climbs it and letting go holds you on it" -> game/sandbox_checks.cpp
- [ported] "glass is solid and targetable, hides nothing behind it, and is marked for the shader's see-through frame" -> game/sandbox_checks.cpp
- [ported] "the use button on a chest opens it beside the bag; ...; a broken chest gives back what it held" -> game/sandbox_checks.cpp
- [ported] "sand and gravel fall when the block under them goes, and stack where they land" -> game/sandbox_checks.cpp
- [ported] "leaves with no log within 4 blocks decay after their trunk is cut" -> game/sandbox_checks.cpp
- [ported] "a hoe makes farmland; seeds grow there only, in stages; ripe wheat gives wheat and seeds back" -> game/sandbox_checks.cpp
- [ported] "3 wheat make bread at the workbench" -> game/sandbox_checks.cpp
- [ported] "a sapling planted on grass grows into a tree" -> game/sandbox_checks.cpp
- [ported] "the compass line reads %s; picking a slot shows its item's name" -> game/sandbox_checks.cpp

_stage4
- [ported] "caves are carved under ground ...; none with \"caves\": false" -> game/sandbox_checks.cpp
- [ported] "by day night creatures appear only in complete darkness" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "experience from ore (%d), a kill (%d) and smelting (%d); 12 points = level 1 ..." -> game/sandbox_checks.cpp
- [ported] "half the experience is lost at a death" -> game/sandbox_checks.cpp
- [ported] "repair in the grid: two worn stone picks ... show one with 103 ... 1 level ..." -> game/sandbox_checks.cpp
- [ported] "closing the screen puts the cursor stack back in the bag" -> game/sandbox_checks.cpp
- [ported] "a village of %d huts is planned near the start huts" -> game/sandbox_checks.cpp (message ends "near the start")
- [ported] "the huts have open doors and roofs; the chest holds loot the first time; one villager per hut" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "at night a villager goes into its hut" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "the use button on a villager opens its trades; 3 raw meat swap for 2 bread" -> game/sandbox_checks.cpp (stage 4b-2 groups)

_realms
- [ported] "an arch of copper blocks round a 1 x 3 opening wakes with a kiln lamp ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "through the veil: the Kilnlands, a cavern under a rock ceiling with still lava and ember ore ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "only the Kilnlands' own creatures appear there, even by day" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "standing in lava burns; the way home at the middle brings you back beside the gateway" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "the steppe sigil is made with ember shards (only from the Kilnlands' ore)" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a 3 x 3 plate of ember blocks wakes with the sigil: a veil stands on its middle" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "the Hollow Steppe: the ashwing circles high over the middle, its bar across the top" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "in the air a hit does 3 of 10; ringing a bell brings it down beside the bell ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "when it falls it drops %d wingscales and a way home opens by the middle ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "\"realms\": false keeps every gateway shut; \"boss\": \"none\" leaves the steppe without its dragon ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)

_abilities
- [ported] "no creature of ours has teleport, carry or data attacks switched on; only the dusk beetle climbs" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a data attack hits for its damage (3); \"lethal\": true ends it in one hit even in iron armour" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "an area attack winds up with a pulsing tell, then hurts the player and a goat beside it ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "\"teleport\" when hit: it reappears %.1f m off on a valid standing cell, a puff at each end" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "\"carry\" with takes_blocks: it lifts exactly one dirt block, shows it held, and drops it when it falls" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "\"climb\": it goes up a 4-high wall and over to the player; without it the same creature stays behind" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "a climber turns its feet to the wall it climbs and stands upright again on the ground" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "\"angered_by\": [\"looked_at\"]: the crosshair on it 0.3 s turns it on the player ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "every box block has a 16 x 16 cube icon (top and two sides, clear corners); a torch keeps its flat picture" -> game/sandbox_checks.cpp

_saving
- [ported] "a saved game (%d bytes) loads back: the glass placed, the bag with a worn pick, the chest, ..." -> game/sandbox_checks.cpp
- [ported] "a furnace loads back mid-smelt: its input and fuel slots ..." -> game/sandbox_checks.cpp
- [ported] "each record has its own save" -> game/sandbox_checks.cpp

_auto_bed, _auto_shaft, _auto_player (_auto_bed and _auto_player are the checks tests/sandbox_bot_test.gd runs)
- [ported] "with a bed the auto-player puts it down at dusk and sleeps through the night" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "shut in a shaft, the auto-player walks on and puts its workbench down" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "ten minutes of auto-play through a night with up to %d night creatures: 0 stuck waits, %d deaths ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "it eats when hungry" -> game/sandbox_checks.cpp (stage 4b-2 groups)
- [ported] "the night is spent in its torch-lit hut: a light within 6 m of its eyes ..." -> game/sandbox_checks.cpp (stage 4b-2 groups)

### tests/sandbox_bot_test.gd
No check of its own: it extends tests/sandbox_test.gd and runs `_auto_player` and `_auto_bed` (listed above, ported).

### tests/mouse_test.gd
- [ported] "%s: open frees the mouse, %s shuts it and takes the mouse back" -> game/sandbox_checks.cpp mouse
- [ported] "start_control \"player\": the human plays from the start, the mouse captured once the view is ready, the label says so" -> shell/selftest.cpp check 19 (ORE_START_CONTROL=player for the restarted worker, as stream.gd start_control; the window focus through the shell's flag)
- [ported] "the furnace screen is gone after closing" -> game/sandbox_checks.cpp mouse
- [ported] "sleeping in a bed and waking: the mouse stays captured" -> game/sandbox_checks.cpp mouse
- [ported] "a death shuts the bag and takes the mouse back; still captured after the respawn" -> game/sandbox_checks.cpp mouse
- [ported] "the window losing focus frees the mouse; coming back takes it again" -> shell/selftest.cpp check 13 (the shell's window-focus flag)
- [ported] "Escape with no screen open pauses: panel shown, mouse freed; time, hunger and a creature stand still ..." -> game/sandbox_checks.cpp mouse
- [ported] "RESUME closes the pause menu and takes the mouse back; Escape with the bag open shuts the bag ..." -> game/sandbox_checks.cpp mouse
- [ported] "numpad + hands back to the auto-player (mouse freed) and takes over again (captured)" -> shell/selftest.cpp check 13
- [difference] "in a window: switch ON in a run that is not a real play, or a real play with it OFF, never asks Claude" -> tests/ore_tests.cpp "OFF: no call, even in a real play" + "ON, but not a real play ...": checked headless, not in a window

## Totals

| File | ported | difference | not ported |
|---|---|---|---|
| game/blocky.gd | 2 | 0 | 0 |
| game/bow.gd | 2 | 0 | 0 |
| game/crafting.gd | 5 | 0 | 0 |
| game/creature_ai.gd | 7 | 0 | 0 |
| game/game.gd | 6 | 1 | 0 |
| game/hand.gd | 2 | 0 | 0 |
| game/pause.gd | 3 | 1 | 0 |
| game/realms.gd | 2 | 0 | 0 |
| game/sandbox.gd | 11 | 1 | 0 |
| game/sandbox_bot.gd | 5 | 1 | 1 |
| game/sandbox_world.gd | 5 | 0 | 0 |
| game/survival.gd | 3 | 0 | 0 |
| game/village.gd | 1 | 0 | 0 |
| game/voxel.gd | 5 | 1 | 0 |
| game/worldgen.gd | 3 | 0 | 0 |
| ps1/ps1_actor.gd | 4 | 0 | 0 |
| ps1/ps1_character.gd | 0 | 0 | 4 |
| ps1/ps1_creature.gd | 3 | 0 | 0 |
| ps1/ps1_world.gd | 3 | 1 | 0 |
| stream/library.gd | 9 | 0 | 0 |
| stream/mechanics.gd | 3 | 0 | 0 |
| stream/sfx.gd | 4 | 2 | 1 |
| stream/stream.gd | 12 | 2 | 1 |
| **source files** | **100** | **10** | **7** |
| tests/test_stream.gd (163 checks) | 152 | 8 | 3 |
| tests/mechanics_test.gd (34 checks) | 33 | 0 | 1 |
| tests/sandbox_test.gd (123 checks) | 121 | 1 | 1 |
| tests/sandbox_bot_test.gd (no own checks) | 0 | 0 | 0 |
| tests/mouse_test.gd (10 checks) | 9 | 1 | 0 |
| **test checks (330)** | **315** | **10** | **5** |

The 5 test checks not ported are all Godot-only. This pass ported 55 checks that were listed as not ported and turned
7 differences into full ports. Porting the ring checks showed two engine differences from Godot (found by reading
core/worker.cpp against the Godot checks, fixed before the ported checks first ran, so no failing run of the old code
was recorded): the game's loading ring went back to near empty when its build ended, and a streamer or room prompt
waiting behind another went in before the first ring had run RING_MIN. The game ring check then failed in a few
self-test runs: its 50 ms samples caught the next prompt's build (0) just after the hand-over; it now samples only
until the waiting prompt is sent (Godot's frames up to the one it went in). Looking into it, the worker wrote the ring
value twice a frame, so the shell could read the first for a moment: now one write. One ported check failed on its first run and
found an engine bug, fixed: start_control "player" (self-test check 19) - a game worker started with the human in
control left the room's label on "AUTO-PLAYER" until the next 2-second sync; game/main.cpp now tells the room at
start. No other ported check failed, so no Godot reference run was needed.

## Stage 5 (new in Ore, no Godot counterpart)

Not part of the port count above: these pieces have no Godot code to compare with. Stage 5a (2026-11-27): the editor
frame, bug notes and the code editor, all in the shell (`shell/editor.cpp`), so the workers never stop for them.

- [new] Editor frame -> shell/editor.cpp editor_draw / toolbar; shell/main.cpp input_event (F2), the main loop (window
  1880 x 1000 in the editor, 1280 x 720 on the play screen), draw_ui (the stream screen keeps its 1280 x 720 at the top
  left). ImGui docked panels: Editor (the Play button, both workers' state) and Code on the right; Bug notes, Files and
  Build below. Starts on the play screen, as before. Checked: shell/selftest.cpp check 20.
- [new] Bug notes -> shell/editor.cpp note_start / note_set_text / note_fixed / notes_list / quick_note / notes_panel /
  quick_box. Saved to engine/notes/open/<area>_<time>.json + .png (area, text, time, the area's prompt, the room's
  streamer prompt, the worker's build, state and status line, the picture from shared memory), written again on every
  change (written beside and moved over, so a crash never leaves half a file); Fixed moves both to engine/notes/fixed/.
  F3 on the play screen or in the editor: a quick note of the area under the pointer (the webcam: room; anywhere else:
  game). A test run writes its notes into its scratch library, never engine/notes. Checked: self-test check 21.
- [new] Code editor -> shell/editor.cpp code_allowed / code_open / code_save / code_jump / files_panel / code_panel /
  editor_build_done / build_panel; shell/main.cpp poll_build calls editor_build_done. Only .cpp/.h files under
  engine/core, engine/game and engine/room open or save (paths resolved first, so `..` and links cannot escape). Save
  writes the file and the existing live rebuild picks it up; the Build panel shows ok, or each compiler error as
  file:line (click: the file opens at that line, marked red) while the old build keeps running. Checked: self-test
  checks 22 and 23.
- `OreEngine.exe --selftest editor` runs only the editor checks 20-31 (a few minutes); the plain `--selftest` runs 1-31.

Stage 5b (2026-11-27): the prompt lists, the record editor and the prompt simulator, as two more tabs beside Code
(Prompts, Simulator). The rules stay the library's own: the simulator calls `Lib::resolve`, the box's very call.

- [new] Dry run -> core/library.cpp `Lib::dry` (while set, `Lib::write` writes nothing); `Lib::build` also returns
  `found` (each dictionary phrase and the meaning it took); `Lib::_closest` can return its score (`hits`). Nothing else
  in their results changed (ore_tests and parity unchanged).
- [new] Shared with the box -> core/explain.cpp `Lib::status_text` / `Lib::would_ask`, now what core/boxes.cpp
  `Boxes::apply` calls (the status line and the ask-Claude test were inline there; same text, same rule).
- [new] Prompt simulator -> core/explain.cpp `Lib::explain(area, prompt)`: `resolve` run dry, then why: exact record or
  not; streamer: the base, the body, each word (its phrase and meaning, "not understood", filler, colour, a part word),
  a word with several meanings and the one chosen, parts swapped in and colours per part; game: each genre word and its
  mechanics, each clash (the mechanic left out, the one that came first and won), the base game; closest: the record and
  its reuse score; queued; whether Claude would be asked. Runs in the shell (main thread, under g_lock): in-memory JSON
  work, measured 31 ms for a composed streamer (resolve, build and understood each build it once), only when the prompt
  or area changes; an exception is shown in the panel, not a crash. Not moved into a worker: the workers' build thread
  owns their library state while a prompt builds, and the shell already holds the parsed files.
- [new] Owner edits -> core/explain.cpp `Lib::save_record` (prompts.json read again right before writing, written by
  `Lib::write`: Godot's tab style, beside and moved over; the key must be a prompt as the box reads it) and
  `Lib::save_word`: a streamer word is one line of words.json `words` (replaced, or put in alphabetical order; every
  other line kept byte for byte, CRLF kept) or, when the word is a learned one, its entry in words_learned.json (a
  learned word wins over words.json); a game word is one alias line of genres.json `aliases` (`{"word": w, "means":
  genre}`; a genre's own name or `also` spelling is refused). Room prompts have no word list (records match by prompt and
  tags: edit a record's tags). core/mechanics.cpp `Mech::data` is made again when genres.json, mechanics.json or
  words_learned.json changes (it was kept until `Mech::learn`), so the game worker reads a word saved in the editor.
- [new] Panels -> shell/editor.cpp prompt_list / prompt_load / record_open / record_save / prompts_panel /
  record_editor (Prompts tab: streamer, room or game; search; Prev / Next step through and load; a click loads the
  record into its area as if typed in the box; Edit opens the record: a form for its top-level fields and the whole
  record as JSON, kept in step; Save record) and sim_set / sim_try / sim_save_record / sim_save_word / simulator_panel /
  word_editor (Simulator tab: type a prompt, nothing applied; Try it puts it into the live box, for a streamer the
  webcam is the preview; Save as record saves the result under that prompt with `"by": "owner"`; each word has Change:
  a colour picker (tint), a part list (attach), base body tags, or for a game word the genre; Save word writes it and the
  simulation updates). shell/main.cpp: `Lib::set_root` on the library the workers use (a test's scratch copy).
- Checked: ore_tests "simulator" / "word edit" / "record edit" lines (five prompts explained with nothing written, each
  the same status, status line and record as `resolve`; word and record edits on the scratch library, line by line;
  words.json and genres.json added to the real-library byte checks); self-test checks 24-27 (list counts per box
  against prompts.json, search, click-to-load, record save; the simulator's status line against the real box for an
  exact record, a composed streamer with an unknown word, a multi-word genre game and a camera clash; a word remapped
  in the simulator and saved to the scratch words.json; Save as record; Try it for a game word mapped to a genre and for
  a streamer). Pictures: engine/judging/stage5b/.

Stage 5c (2026-11-27): the level editor, a "Level" tab beside Code, Prompts and Simulator, for the room on the webcam,
a room-style game level (the walking sims: their fixed things and start point) and the block world. Crash safety sets
the layout: the edit view runs inside the worker that owns that world, the shell only shows panels and sends commands.

- [new] Record side, shared -> core/level_edit.cpp `ed_objects` (a record's items, then its points: every top-level
  [x, y, z] such as seat, start, keyboard, mouse, look_chat, look_screen, goal, plus cam.p and cam.look), `ed_set_pos` /
  `ed_move` / `ed_turn` (a model's yaw; a box has none, a quarter turn swaps its x and z size) / `ed_scale` / `ed_delete` /
  `ed_duplicate` / `ed_add` (a palette model written as the rooms write theirs: glb, p, scale 1.0, yaw 0.0), numbers kept to
  1 mm and 0.1 degree; `EdHistory` (whole-record steps, 100 kept); `ed_merge` (the save: only the fields the editor
  changed go into the record as prompts.json holds it at that moment, so what a worker changed at load time, such as a
  walking sim's enemies left out by `calm`, is never written back).
- [new] Edit view, in the worker -> core/level_edit.cpp `EdView` (free camera: right button held looks, WASD flies, Q/E
  down/up, Shift fast; `pick`: the nearest thing's box along the ray through a pixel, a box round the camera never picked;
  `frame`; `draw`: the points as small glowing cubes, the selected thing's outline, both drawn over the walls).
  room/main.cpp `ed_event` / `ed_cam` and the edit branch of `frame` (640 x 360 in edit mode, 120 x 82 again after);
  game/main.cpp `ed_event` / `ed_frame` / `ed_cam` (level: the fixed level built again by `Game::edit_level`, the endless
  world's chunks round the camera by `Game::edit_chunks`; the game stands still: no physics, no keys, no HUD, a cross in
  the middle). Messages: the shell's events ring (`ed_on`, `ed_off` [play], `ed_rec` <file>, `ed_sel`, `ed_frame`,
  `ed_click`, `ed_camset`, and for the block world `ed_tool`, `ed_box`, `ed_fill`, `ed_undo`, `ed_spawn`, `ed_wsave`,
  `ed_reload`, `ed_regen`); answers `ed_ready`, `ed_pick`, `ed_cam`, `ed_world`, which shell/main.cpp `route_events` keeps
  for the editor instead of passing them to the other worker. The record travels as a file in engine/run
  (edit_<worker>_in.json, edit_<worker>_rec.json), written beside and moved over.
- [new] Block world -> game/main.cpp `ed_set` (one change, one undo step, 100 kept), the place / remove / corner tools on
  the block under the pointer (`Voxel::ray`, 96 m), a box fill or clear (at most 65536 blocks), the spawn point
  (`Survival::home`, saved in the world save as "home"), a new seed (the record built again off the render thread by
  core/worker.cpp `worker_show`, which a prompt arriving meanwhile now waits for). Saved only by the existing
  `SandboxWorld::save` (the same file under sandbox_saves, the same format): game/sandbox.h `Sandbox::hold_save` keeps every
  other save (the 60 s autosave, a world going away, the worker closing or a live rebuild) from writing the editor's unsaved
  blocks; the editor's "Save world..." asks first (a confirm naming the file), and with a new seed saves the seed into the
  game's record too (a save is only read back under its record's seed). A live rebuild keeps the hold (`ed_hold` in the
  state file). "Throw away block changes" makes the world again from its save.
- [new] Panels -> shell/editor.cpp `level_panel` (Edit the room / Edit the game; Save, Undo, Redo, Leave, Play from here;
  the list of things; position, turn, scale, size and colour or part colours of the selected thing; the palette, models from
  assets/index.json by kind and search, added where the view looks; the record's sky, ambient and sun), `lvl_world_panel`,
  `lvl_keys` (arrows / PgUp PgDn move along the axis nearest the camera's view, Shift x10, Alt x0.1; [ ] turn; - = scale;
  Del; Ctrl+D; Ctrl+Z / Ctrl+Y; Ctrl+S; F looks at the selected thing; Esc), `lvl_enter` / `lvl_leave` / `lvl_change` /
  `lvl_undo` / `lvl_redo` / `lvl_save` (Lib::save_record after `ed_merge`) / `lvl_discard` / `lvl_world_save` /
  `lvl_regen` / `editor_event` / `lvl_tick` (a restarted worker is sent into edit mode again and shown the shell's unsaved
  record). shell/main.cpp: the edited area's picture over the whole screen, a click there goes to the worker, its keys and
  pointer go to it, no stream key reaches either worker meanwhile, its prompts wait until edit mode ends, F2 and Play ask to
  leave the level editor first.
- Checked: ore_tests "level edit" lines (the room record's things, each change, 60 undo steps and redo, Save into the
  scratch prompts.json keeping a field changed meanwhile and every other record); self-test checks 28-31 (room: edit mode
  with no restart, the record as prompts.json holds it, a click in the view picks, six changes shown by the worker, Save,
  undo to the start and Save again gives the original record, Leave; level: a rock added and the start moved in 'beach',
  saved with its world as stored, Play from here; block world: place, remove, fill, undo, Save refused without the confirm,
  saved into the scratch sandbox_saves and made again from it, a new seed leaves the save and the record untouched, the
  spawn point; a crash in edit mode: back in edit mode with the unsaved edit, a second crash leaves the wrench over the edit
  view while the game plays on, a new build brings it back). `--selftest editor` runs checks 20-31. Pictures:
  engine/judging/stage5c/.

## Frame times (the 60 fps rule): what the hardening pass measured and changed

Every worker frame over 20 ms is logged in `engine/run/<game|room>_log.txt` as one line: the wall time, the render
thread's CPU time (QueryThreadCycleTime), and where the time went (events, sim, mobs, bot, chunks, upload, draw, hud,
read, audio, files, sleep, other), with "a prompt is building" / "a compile runs" when so; a single call over 5 ms is
named on a "slow call" line. Measured over a self-test before the changes (251 frames over 20 ms): 178 were the
walking sim's draw in the first ~100 frames of a new worker process (GL calls dear in a fresh process: every draw
looked its uniforms up by name), 48 were a live-rebuild compile taking the cores and the disk (the thread's CPU time far
under the wall time), 5 were glReadPixels waiting on the GPU, and 20 were stalls of both workers at once with no
compile running (other programs). Changed: uniform locations cached and repeated glUseProgram skipped (core/ps1.cpp:
that draw 16 ms -> 2.6 ms), the compile started at below-normal CPU and very low I/O priority (shell/main.cpp; its
children inherit both), the read-back through a ring of pixel-buffer objects with fences (core/worker.cpp), the log
written out by a thread of its own (core/log.cpp: a log flush under a live rebuild's link held both workers 28 ms), and,
because the frames still over 20 ms afterwards were waits woken late with the thread's CPU time near zero, each
worker's render thread at above-normal priority. The self-test's frame checks count frames over 33 ms as real overruns
(the thread's own CPU time over 16.7 ms) or "long in wall time, short in CPU time", and fail only on real overruns;
their lowest one-second rate is printed as measured and as the worker's own work (a short-in-CPU frame counted as
one frame period), and the second one is checked.

Before the 90 fps pass (kept for the record): the frames long in wall time but short in CPU time were the render thread
blocked inside the GL driver (glReadPixels into a pixel buffer, or mapping one, up to 50 ms) or woken late from its
frame wait; and the walking sim's chunks were made on the render thread (WorldGen::update, 1.5-4 ms, up to 13 ms loaded).

### The 90 fps pass (28 Nov 2026): the owner's rule "90 in play, never under 60"
Changed:
- core/worker.cpp: the workers' beat is 90 a second (was 60). The game's rules keep their 60 fixed steps
  (game/main.cpp's accumulator, unchanged), so the sims and the parity tools give the same answers; game/main.cpp
  draws the player and its camera between its last two steps (`stepped_from` .. `stepped`, by `g_acc * 60`; not across
  a jump of 5 m or more) and puts it back before anything else reads it. Creatures still move on the 60 steps.
- core/worker.cpp `reader_start` / `read_back`: the read-back is on a thread of its own with a GL context shared with
  the render thread's. The render thread copies the picture into a free texture of a ring of three
  (glCopyTexSubImage2D) behind a fence; the read thread waits on the fence and does a plain glReadPixels. The HUD
  (post) and the copy into shared memory stay on the render thread, from the newest picture read.
- game/worldgen.*: the walking sim's one chunk a frame is made on a thread (`WorldGen::Job`, below-normal priority, as
  Voxel's jobs) and goes in once made and its GL objects exist (gl_upload); on only in the game worker
  (`WorldGen::threads`), so tests and --sim still make chunks in place; a budget over 1 (setup, restore) still does.
- shell/main.cpp: the self-test's hidden window waits 7 ms a frame (about 120 a second, was 10 ms: just under 100). A
  visible shell uses vsync (this PC's monitor: 143 Hz), so it is not capped at 60.
- core/log.cpp: a frame over 16.7 ms (was 20) gets its log line.
- shell/selftest.cpp: each frame check prints, per worker, the average and lowest one-second rate against the 90
  target, the longest frame, and the frames over 16.7 ms (under 60 fps) and over 12.5 ms (under 80 fps: a 90 fps
  frame late by more than the beat's own jitter), each split into real overruns (the render thread's own CPU time
  11.1 ms or more) and long in wall time but short in CPU time. Checks 10 and 13 (play) fail on any real frame under
  60 fps in either worker; check 7 (loading screens) fails on real frames over 33 ms.

Measured, full --selftest, the same tree with the beat at 60 ("before") and at 90 ("after"), game worker:

| | Walking sim, 60 s auto-play (check 10) | Block sandbox, 60 s by hand (check 13) |
|---|---|---|
| Before (60) | 3602 frames, average 60.0 fps, lowest second 59.9 (own work 60.0), longest 17.9 ms; over 16.7 ms 0 real + 318 short in CPU (the 16.67 ms beat itself); over 12.5 ms: all 3602 | 3724 frames, average 60.0, lowest 59.9 (60.0), longest 18.3 ms; over 16.7 ms 0 + 209; over 12.5 ms all 3724 |
| After (90) | 5389 frames, average 89.7 fps, lowest second 77.8 (own work 89.6), longest 65.2 ms; over 16.7 ms 0 real + 9 short in CPU; over 12.5 ms 0 + 15 | 5582 frames, average 90.0, lowest 88.1 (89.4), longest 31.8 ms; over 16.7 ms 0 + 4; over 12.5 ms 0 + 9 |

Room worker after: walking sim 90.0 average, lowest 88.2, longest 31.7 ms, over 16.7 ms 0 + 4; sandbox 89.9, lowest
87.5, longest 36.0 ms, over 16.7 ms 0 + 5. While prompts built (check 7, after): game 90.3 / lowest 89.9 / longest
14.7 ms, room 90.1 / 89.9 / 12.7 ms, nothing over 16.7 ms.

Still open: no frame in play was a real overrun, but 9 + 4 game frames (and 9 room frames) went under 60 fps with the
render thread's CPU time at 0.3-3 ms: woken late from the frame wait ("sleep" 19-48 ms) or not running inside the
read-back step ("read" 22-64 ms with no named call in it over 5 ms: the ring's lock, not the copy or the read), several in both
workers in the same second (17:23:38, 17:25:10), so the PC took the cores from both processes. One such cluster made
the walking sim's lowest second 77.8 fps. They are outside the process's own work; finding what holds them needs an
ETW / GPUView trace.

### Why frames still went under 60, found and fixed (R5, 28 Nov 2026)
No ETW trace (wpr needs an elevated shell, this one is not). Measured instead with timing lines in the workers (each
step of the read-back on both threads, the read thread's state when the render thread was held, every frame wait woken
over 3 ms late, every thread of the worker with its priority and start module) and `typeperf` once a second (CPU, DPC,
interrupts, ready queue, paging). The PC: Ryzen 5 3600 (12 threads), RTX 3060, 32 GB; other agents' builds, Godot,
parity runs and their own OreEngine runs were on and off throughout (CPU 46-100 %, ready queue up to 90).
- The ring's lock: never (0.0 ms in every slow read-back logged). The copy into shared memory and the shell reading it:
  never named (no lock between them; the shm copy never logged over 5 ms).
- The read step (most of the frames under 60): the render thread's `glFenceSync` waiting inside the NVIDIA driver while
  the read thread was inside `glReadPixels` (2554 of 2562 read-backs over 15 ms in a heavily loaded run, 193 of 197 in
  the first baseline; up to 100 ms). A `glReadPixels` into memory waits for the GPU while holding the driver's lock for
  the shared contexts. Fixed: the read thread reads into a pixel buffer, waits on a fence of its own and maps it
  (core/worker.cpp `reader_start`); the render thread is unchanged.
- The frame wait (the rest): `SDL_DelayPrecise` already sleeps on a high-resolution waitable timer in 1 ms steps then
  spins, so another timer would not help; the late wakes (10-44 ms) came in seconds with a long ready queue, and the
  driver's threads (nvoglv64.dll) run at normal priority while the render thread was above normal. Fixed: each worker
  process runs in the above-normal priority class (`worker_main`; never realtime, the shell and its compiles unchanged).

Full --selftest, game / room worker (B = before, the unchanged tree with the timing lines; A = after both fixes):

| Run | Check 10 walking sim: avg, lowest s, longest, >16.7 ms real+short, >12.5 ms | Check 13 sandbox: same |
|---|---|---|
| B1 (CPU 70 %) | game 89.9, 84.5, 71.5 ms, 1+3, 1+17; room 89.9, 85.8, 49.6 ms, 0+3, 0+14 | game 89.5, 80.4, 77.2 ms, 0+22, 0+42; room 89.5, 73.5, 72.4 ms, 0+25, 0+44 |
| B2 (CPU 62 %) | game 89.9, 85.0, 66.5 ms, 1+2, 1+4; room 90.0, 89.8, 13.0 ms, 0+0, 0+3 | game 90.0, 88.8, 24.3 ms, 0+2, 0+7; room 90.0, 89.3, 18.8 ms, 0+1, 0+11 |
| A1 (CPU 50 %, a build running at the start) | game 90.0, 89.9, 12.3 ms, 0+0, 0+0; room 90.0, 89.9, 12.6 ms, 0+0, 0+1 | game 90.0, 89.9, 12.5 ms, 0+0, 0+2; room 90.0, 89.9, 12.5 ms, 0+0, 0+0 |
| A2 (CPU 50 %) | game 90.0, 89.9, 12.5 ms, 0+0, 0+1; room 90.0, 89.9, 12.6 ms, 0+0, 0+1 | game 90.0, 89.9, 12.3 ms, 0+0, 0+0; room 90.0, 89.9, 12.5 ms, 0+0, 0+2 |

The one "real" overrun in B1/B2 check 10 (and check 7) was the thread listing itself (a 70 ms snapshot at frame 600,
in the measuring build only). A run with the pixel-buffer fix alone (CPU 46 %) left 1 read frame and 25 late-wake
frames under 60 fps (58 wakes over 3 ms late); with the priority class too, 0 late wakes over 3 ms in both runs.
Not proven under a full-core load after the fix (the PC was lighter by then); a program that takes every core can still
hold a frame, and the checks still count it.

Check 28's flake (same pass): the shell's editor.cpp has its own `write_atomic` that tried the move once; when the room
worker was reading `run/edit_room_rec.json` for the previous change, the move of the last change failed silently (its
`.ore_tmp` left behind), the event still went, and the worker showed the record one change behind (30 items, not 31).
Now it retries as core's does (20 x 5 ms), and `lvl_send` sends again next frame if it still fails. Check 28 looped 15
times at a 60 beat: 15 passes.

## Left out on purpose: the hand-modelled character and its customiser

- `ps1/ps1_character.gd` (502 lines): a PS1-style person modelled entirely in code (every part lofted from outlines
  written in the script, no ready-made shapes; the recipe is `$VIDEOHUB_WORK\PS1-CHARACTERS.md`),
  with a painted 64 px atlas (face, eyes, shirt front, five mouth frames, a blink), and `OPTIONS` to choose from: build,
  height, skin, hair style (bald, short, spiky, long, afro, mohawk) and colour, eyes and eye colour, facial hair, top
  (T-shirt, shirt, hoodie, jacket) and colour, bottoms and colour, shoes. `set_look(look)` rebuilds it from a look
  (each option's index); `mouth()` and `blink` animate it.
- `customiser/customiser.tscn` + `customiser.gd` (176 lines): a stand-alone scene that shows that character on a dark
  stage, one row of arrows per option to step through the choices, and drag to turn the character. It saves nothing.
- Who uses them: only each other, `tests/test_character.gd` (every option builds, no ready-made shapes, the mouth
  swaps) and `tests/shot.gd` (screenshots of the customiser). The stream (`stream/stream.tscn`, the project's main
  scene) never loads them: its streamer is a ps1kit actor (`ps1/ps1_actor.gd`, ported as core/actor.cpp).
- Porting them would mean the code modeller and painter (core, about 500 lines of C++) plus a customiser screen in the
  shell; nothing in the port needs them. Decided in stage 6: dropped. They were deleted with the Godot project and
  remain in commit `634d7a60`.

### Stage 5c follow-ups (28 Nov 2026)
- Drag handle (gizmo): core/level_edit.cpp EdView::gizmo_hit / grab / drag, ed_drag_apply, EdHistory::drag; wired in room/main.cpp and game/main.cpp (level mode); checks in tests/ore_tests.cpp gizmo_checks.
- Block-world redo (Ctrl+Y, Redo button) and unsaved block edits kept through a game crash in engine/run/game_block_edits.json: game/main.cpp ed_history / ed_put / ed_scratch_*; checks in game/sandbox_checks.cpp editor_blocks.
