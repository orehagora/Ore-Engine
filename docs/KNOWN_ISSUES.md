# Known issues, build warnings and crash lessons

Read this before changing code near any of these. Workflow rules are in [AGENTS.md](../AGENTS.md) and [PLAN_FAST_GAMES.md](PLAN_FAST_GAMES.md); the check commands are in the [README](../README.md#tests-the-checks).

## Engine status

The engine is `engine/` (shell `OreEngine.exe` + `ore_game.exe` + `ore_room.exe`). It began as a Godot project; each old Godot file's C++ home is listed in `engine/judging/port_status.md`. Start it with `scripts/Start Ore Engine.cmd`; F2 opens Ore Studio, F3 a quick note.

Not yet tested on real hardware or a live stream: the Xbox controller map (`engine/core/pad.h`, `engine/judging/KEYS.md`) and the channel point redeem payload field names (`engine/core/tip.*`, each redeem is logged as `redeem: ...` in `engine/run/shell_log.txt`).

## Build warnings

- From Git Bash, `cmd //c build.cmd` prints "not recognized" and builds nothing, so tests run old exes. Build with `MSYS_NO_PATHCONV=1 cmake --build build --config RelWithDebInfo -- /m:6 /nodeReuse:false` from `engine/`, and check the exe times before trusting a test run.
- Two builds in one build tree at once (or an interrupted one) can leave `game/*.cpp` objects with an old `Game` / `Mob` layout that MSBuild thinks are up to date: crashes in `~Game` (C0000409) or `Nav::follow`, false sandbox check failures. After an interrupted or doubled build, delete `engine/build/ore_game.dir` (and `ore_tests.dir`, `OreEngine.dir`).
- `ore_game` builds in batches (unity build, option `ORE_UNITY`, on by default). At configure, `tools/unity_groups.py` groups the game files so no two files that share a private file-scope name land in one batch. A redefinition or ambiguous-call error naming two different game files means a new private helper collided with another file's: re-run configure (`cmake -S engine -B engine/build ...`) to regroup. `-DORE_UNITY=OFF` turns batching off.
- Only one `OreEngine.exe --selftest` runs on a machine at a time (take `engine/run/selftest.lock`), and never while engine source is being edited.

## Crash log

Reports land in `engine/crashes/open/` (not committed); when the cause is fixed, add a row here.

| Where | What happened | Cause | Avoid it by |
|---|---|---|---|
| `--sim tactical_checks` on an old release copy (`tactical_checks.cpp:290`) | Access violation 0xC0000005 part-way through | Old release binaries read current data that the old code does not handle | Use a release copy only on checks whose data has not changed since it was built |
| `--sim relay_early_checks` (`Game::_move`, `game.cpp:1705`) | Uncaught nlohmann json exception 0xE06D7363 | The check built a bare game record with no `"mover"` object and `_move` reads it with a throwing lookup | Start a check fixture from the template record, never from an empty one; `_move` should read `mover` with a default (not fixed yet) |
| `--judge model "streamer:<unknown>"` (`room/judge.cpp` `subject`) | Exit 0xC0000409, no picture | The keyword engine found no body and returned an empty record; `Actor::setup("")` failed and the actor was posed anyway | An empty record is "no streamer record for ..." (exit 1); a body that does not load is never posed |
| `--sim checks` (`engine/game/guns_checks.cpp:91`, `~unique_ptr<Run>`) | 0xC0000005 freeing a string vector | Ten `*_checks.cpp` files each defined a different file-scope `struct Run`; the linker kept one destructor for all | A helper struct in a check file gets a file-unique name (`GunsRun`, `SandboxRun` ...); an anonymous namespace does not work here (`game.h` has `friend struct Run`) |
| A channel-point prompt redeem with no text (shell `pump_tips`) | The engine closed with no crash report | A range-for over `json_get(...).items()` iterated a destroyed temporary | Never loop over `.items()` (or iterators) of a temporary JSON; keep the value in a named variable first |
| `--sim platform_fight_checks`, f79 special 3 (`platform_fight.cpp` f79/f80 motion, down special frame 12) | Segmentation fault in some runs (about 3 in 7) once the smash record held one more feature key; the pre-change binary crashed the same way | The down special swapped profiles with `f.profile=3-f.profile`, which is only right when f79 and f80 sit at indices 1 and 2; in the full roster it gave a negative profile index | Find a profile by its id, never by index arithmetic; fixed 15 Dec 2026 (FP-G2), 6 of 6 later runs finished |
| Leaving the block world for another game type | Crash | The old level was still used after `rec` changed to the new record | Free the old level before switching the record |
| `crashes/open/` after a killed `--selftest` | Looked like real crashes; were not | The self-test's deliberate crashes were never moved to `crashes/selftest/` | Check a report's last log lines: `debug crash requested` or a hang during a self-test is on purpose. Let self-tests finish |
| `--sim checks`, `extras_d_checks.cpp` (jamming checks) | Exit 139, no RESULT line, passes on a rerun | Const `[]` on a missing "attacks" (fixed) | A `--sim checks` run with no RESULT line is a failure, not a flake |
| `--sim checks`, `scroll_checks.cpp` | `ore_game` spun for 15 minutes inside a `step()` | Range-for over a temporary json (fixed) | Sim checks have a per-check time limit (`ORE_CHECK_LIMIT_S`, proven by `--sim spin_checks`) |
| Changing between two paused games | The game worker stopped | The renderer and sandbox defined incompatible global `Slot` types | Keep the renderer's `ReadbackSlot` private to `engine/core/worker.cpp` |
| Agent select screen | The match countdown stopped | The game watchdog paused simulation when the menu drew at 43 FPS | Menus and loading use a 30 FPS minimum for logging; only active gameplay can be paused by the watchdog |
| `--sim grid_board_checks` | C++ exception, no RESULT line | A check passed `{}` as a json argument: that is json null, and `merge_patch(null)` replaced the whole board spec | Pass `json::object()`, never `{}`, where an empty json object is meant |
| `--sim platform_fight_checks` on the smash record (`PlatformFight::State::step`, `platform_fight.cpp:14186`, called from `checks` 14829 during `f79 special 3`), 15 Dec 2026 | 0xC0000005, exit 139, no RESULT line; a rerun of the same exe (sha256 716f00bd...2ce0) finished with the 33 known FAIL lines | Not found yet; report `engine/crashes/open/sim_20261215_170301.txt` stays open. The only sources changed since the last clean run were c_ladylimee `.inc` files, which the f79 path does not reach | Treat a `platform_fight_checks` run with no RESULT line as a failure, rerun once, and keep the report open until the cause is found |
| `--sim tactical_pic`, `Ui::art_rect` (`engine/game/ui_kit.cpp`) | nlohmann type_error | `boxes.json` had `"write_area": null` and the box reader indexed it | Type-check any json read from a generated file before indexing it |

## Bases and mechanics

- `library/genres.json` `"bases"` lists the game bases; `library/mechanics.json` the mechanic ids. Open ones: `library/titles/MECHANICS_LEFT.md` (`python tools/mechanics_left.py`). Tree: `library/MECHANIC_TREE.md` (`python tools/mechanic_tree.py`, `--check`).
- Known limits of untested bases: squad allies take friendly fire; ranged and boss creatures target only the player; stealth: gunshots are not heard; bots: blasts ignore teams, bots are lost on a live rebuild; scroll: the platformer body is not driven by the stage; racing cars do not collide; roads: no bridges or lights; versus has its own hit system; grid build: straight rows only; life: residents walk through each other; seats, match and bots are three team notions side by side (sports is a fourth); grid tactics has its own path search; turn-based, cards, tactics, party are text panels only; tower models are HUD marks; factory machines cannot be placed by the player; extras A: character select, customiser and breeding are state only; extras C ids are events only; puzzles, rhythm and fishing read arrows, WASD and Space directly, bypassing the key table. The grid puzzle base is `gridboard.*` (record `"grid_board"`, `--sim grid_board_checks`); `board.*`/`"board"` is the board ride.

## Known weak spots

- Nothing in the block world has been played by hand: the bow, the pail, stairs, the pause menu in other games, a word-built game. Only planks and cobble have slabs and stairs; arrows cannot be picked up; the auto-player never uses water, pails, slabs or stairs.
- The third-person walking sim has no tree-crown hiding: trees may block the camera.
- The auto-player's hut night measured very dark in one windowed run; cause not found.
- Village beds have no stored turn (head end north). `ember_ore` still uses the old rock texture.
- `Lib.build` re-reads `prompts.json` on every call (about 0.5 s).
- `tools/ai_ask.py` has no mechanic contract: The AI is not asked about unknown game words.
- The rage reaction is assembled from the seated pose; a made rage clip is wanted.
- The room box has no keyword engine yet (the streamer and game boxes do).
