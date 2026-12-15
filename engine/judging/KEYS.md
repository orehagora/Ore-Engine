# Keys

The one key table is `Game::key_actions()` in `engine/game/game.cpp`; this page writes it out (table copied from the code on 14 Dec 2026; the code wins when they differ).
Every base asks the table (`g.held("action")`, `g.press("action", i)` for a run of keys); a record's
`"keys": {"action": "E"}` or `{"action": "Shift+E"}` moves any of them.

## Play keys

- **Play keys** (`Game::normal_key`): Q W E R T, A S D F G, Z X C V B, 1 2 3 4 5, Left Shift, Left Alt, Left Ctrl.
  W A S D walk, so actions get Q E R T F G Z X C V B, 1-5 and the three modifiers.
- **Menu-only mouse use** adds U I O P, H J K L, N M, semicolon, comma and period. B is part of the standard set.
  Keyboard-only versus bouts get the extra keys automatically. Other records can set `"keyboard_only_play": true`
  when all gameplay uses keyboard controls. Mouse look, pointer aim, click-to-move and other mouse-driven modes
  use the standard set even if a record requests the extra keys. Menu clicks and the existing J shortcut for
  the achievements menu are available in either setup.
- **Kept as they were** (assumptions, not in his list; `Game::kept_key`): the mouse buttons and wheel, Space (jump, the
  board's trick), Escape (pause), Tab (the orbit camera's lock-on). The shell's F1 (debug line), F2 (editor), F3 (note) and
  F11 (full screen) and F12 (this key list) are not play keys and stay.
- **The auto-player presses no keys.** Every base runs its bot through `g.ai` and calls the action itself; no bot reads a
  binding (grep of `held(` / `pressed(` / `key(` outside the checks: each is `!g.ai && ...` or a hint text).

## Controller

An Xbox controller (the first one connected) presses the same keys, so every game works with it and no game has its own
pad code. The one table is `kPadKeys` in `engine/core/pad.h`; the shell (`read_pad`, `shell/main.cpp`) ORs the held
keys into the keyboard's (same focus rules) and sends a key press on each new button. Sticks and triggers count past
0.35. The auto-player presses nothing, so nothing changes for it.

| Button | Key | Usual action |
|---|---|---|
| Left stick, D-pad | W A S D | walk |
| Right stick | mouse movement | look (where the mouse looks) |
| A | Space | jump |
| B | Left Ctrl | crouch / slide |
| X | E | use, talk, get in |
| Y | Q | ability, kick, lean left |
| LB | Z | quest log, prone, order |
| RB | R | reload, heavy swing |
| LT | Left Alt | aim down sights, dodge, dash |
| RT | left mouse button | fire, hit, mine |
| Left stick click | Left Shift | run |
| Right stick click | F | hit, shot, vehicle gun |
| Menu (Start) | Esc | pause |
| View (Back) | Tab | lock on |

Not on the pad: T G X C V B, 1-5 and chords (use the keyboard for those). With a pad connected the key list (F12) and
the pause menu's controls page write the button after each key it covers, `E (X): TALK / GET IN`.

A record's `"input": "controller"` or `"keyboard"` (missing: keyboard) says what suits the game; the first time play
starts after a load, a human player sees for five seconds "Best played with a controller (keyboard also works)",
"Best played with a controller: connect an Xbox controller, or use the keyboard keys below" (no pad connected) or
"Best played with keyboard and mouse". `--sim checks` proves every button is on an allowed key and the three notices.

## How a game's actions fit

When a record loads, `Game::settle_keys` walks the actions live in that game. An ability's own key (the record's
`"character"`) and the record's own `"keys"` hold their keys first, then the table's order. An action whose key is held
where both can act moves, in this order:

1. **Context** (the Where column): actions in different contexts share keys. 4 in a vehicle, 8 the open map screen,
   16 a versus bout, 32 a card offer shown, 64 a reply list shown, 128 the MORE ACTIONS panel open. While a context is open
   (`Game::modal`) it takes its keys: the others on those keys do not fire (a card offer or reply list no longer also
   switches the gun slot).
2. **Another free play key** (Q E R T F G Z X C V B 1-5, followed by eligible right-side keys).
3. **A chord**: Left Shift, Left Alt or Left Ctrl held + a play key (the modifiers no live action holds first, the
   action's own key first). Under a bound chord the plain key does not fire. A modifier's own action (run on Shift, dodge
   on Alt, crouch on Ctrl) still fires when it is held for a chord.
4. **The MORE ACTIONS panel** (key `panel`, B): B opens it, B again turns the page and closes it; 1-5 or a click picks.
   The pick holds the action for two steps (one press): a "hold" action (rewind, ADS, bullet time) cannot be
   held from the panel.

Pickers go through the table and stop at 5: gun slots 1-5 (more guns: not reachable by number; no next/previous key yet),
card picks 1-3, replies 1-5 (more: the arrows), the sandbox hotbar 1-5 (the wheel reaches the rest).

The key list (F12) and the pause menu's CONTROLS page show where every live action ended: `E`, `LEFT SHIFT+Q`, `B 3`
(the panel, then 3; `B B 2` is the second page).

Relay campaigns with `quiet_controls` show bindings on **Pause → Keys**. Click a keyboard action
and press a free play key to change it. Movement, jump, interact, clear apertures, and reset chamber
can be rebound. Arrow keys remain alternate movement controls. Mouse look, mouse buttons, and Escape
keep their standard roles. The page detects duplicate assignments, offers **Restore default keys**,
and saves overrides across rooms and relaunches.

## What the check proves

`--sim checks`, join_checks "one key table":
- every default and every starter-kit ability key is a play key (or kept: Space, Tab, F12);
- each walking sim and block sandbox mechanic's own game (library/mechanics.json "record"): every live action on a play
  key or a chord, none on the panel, no two sharing a key where both act;
- all walking sim mechanics in one game: no clash, nothing outside the set; all block sandbox mechanics in one game;
- a chord fires only with its modifier and its plain key's action does not; a panel pick acts.

`OreEngine.exe --sim join_checks` prints the current counts (mechanics, live actions, actions on chords and on the panel)
and the lists of actions that land on chords and on the panel.

## Limits (known, not fixed)

- "One use key for every use-the-thing-in-front action" is not done: examine, gift, takedown, revive, decorate, serve, dig,
  approve/deny still have their own keys. Each base needs to call `g.use_mine(...)` with its distance and
  read `held("use")` (the vehicles, talk, residents and the rope swing already do).
- `settle_keys` runs once, when the record loads; an action that only becomes live later is kept apart by its Where
  context, not by moving.
- Other key sources outside the table: puzzles, rhythm and fishing read arrows, WASD, Space (and letters for the word
  puzzle) directly; extras B's letter feed reads every letter; a physics thing or the clock may name its own `"key"`; the
  map screen's zoom also reads PageUp/PageDown.

## The table (defaults)

| Action | Key | Says | Where | Live when |
|---|---|---|---|---|
| `keys` | F12 | KEY LIST | walking sim, block sandbox | `true` |
| `jump` | Space | JUMP | walking sim, block sandbox | `true` (fixed line) |
| `box_bag` | E | BAG + CRAFTING | block sandbox | `g.box != nullptr` (fixed line) |
| `hotbar` | 1-5 | HOTBAR | block sandbox | `g.box != nullptr` (fixed line) |
| `gun_slot` | 1-5 | GUN SLOTS | walking sim | `g.guns && !g.box` |
| `ability_1` | Q | ABILITY | walking sim | `g.tac && g.tac->ability_keys` |
| `ability_2` | E | SECOND ABILITY | walking sim | `g.tac && g.tac->ability_keys` |
| `signature` | C | THIRD ABILITY | walking sim | `g.tac && g.tac->ability_keys` |
| `ult` | X | ULTIMATE | walking sim | `g.tac && g.tac->ability_keys` |
| `order_go` | Z | ORDER: GO | walking sim | `g.tac && !g.tac->ability_keys` |
| `order_hold` | X | ORDER: HOLD | walking sim | `g.tac && !g.tac->ability_keys` |
| `order_save` | C | ORDER: SAVE | walking sim | `g.tac && !g.tac->ability_keys` |
| `last_weapon` | Q | LAST WEAPON | walking sim | `g.tac && !g.tac->ability_keys` |
| `charge` | V | HOLD TO PLANT / DEFUSE | walking sim | `g.match && g.match->spec.value("manual_charge", false)` |
| `drop_charge` | G | DROP THE SPIKE | walking sim | `g.match && g.match->uses_charge_item()` |
| `tactical_walk` | Left Shift | WALK | block sandbox | `g.tac && g.tac->spec.contains("walk_scale")` |
| `team_chat` | V | TEAM CHAT ORDERS | walking sim | `g.tac && g.tac->ability_keys && g.tac->spec.contains("chat")` |
| `drop_gun` | G | DROP THE GUN | walking sim | `g.tac && g.tac->spec.contains("drops")` |
| `ping` | Z | PING | walking sim | `g.ex && g.rec.contains("pings") && g.rec["pings"].is_object() && g.rec["pings"].value("key", false)` |
| `buy` | G | BUY MENU (BUY PHASE) | walking sim | `g.tac != nullptr` |
| `card_pick` | 1-3 | PICK A CARD | card offer shown | `g.xf && g.xf->has("card_draft")` |
| `reply` | 1-5 | PICK A REPLY | replies shown | `g.talk && g.talk->on` |
| `panel` | B | MORE ACTIONS | walking sim, block sandbox, in a vehicle | `!g.overflow.empty()` |
| `relay_forward` | W | MOVE FORWARD | walking sim | `g.relay && g.rec.value("quiet_controls", false)` |
| `relay_backward` | S | MOVE BACKWARD | walking sim | `g.relay && g.rec.value("quiet_controls", false)` |
| `relay_left` | A | MOVE LEFT | walking sim | `g.relay && g.rec.value("quiet_controls", false)` |
| `relay_right` | D | MOVE RIGHT | walking sim | `g.relay && g.rec.value("quiet_controls", false)` |
| `relay_use` | E | INTERACT / CARRY | walking sim | `g.relay && g.rec.value("quiet_controls", false)` |
| `relay_clear` | Q | CLEAR APERTURES | walking sim | `g.relay && g.rec.value("quiet_controls", false)` |
| `relay_reset` | R | RESET CHAMBER | walking sim | `g.relay && g.rec.value("quiet_controls", false)` |
| `relay_pause` | 1 | PAUSE | walking sim | `g.relay && g.rec.contains("keys") && g.rec["keys"].is_object() && g.rec["keys"].contains("relay_pause")` |
| `door_use` | E | OPERATE DOOR / LIFT | walking sim | `Pieces::manual_controls(g)` |
| `use` | E | TALK / GET IN | walking sim | `(g.talk && g.talk->on) \|\| g.rides \|\| g.life` |
| `hit` | F | HIT | walking sim | `g.arena != nullptr && !(g.tac && g.tac->spec.contains("drops"))` |
| `heavy` | R | HEAVY SWING | walking sim | `g.arena && g.arena->melee` |
| `block` | C | GUARD / PARRY | walking sim | `g.arena && g.arena->melee` |
| `dodge` | Left Alt | DODGE | walking sim | `g.arena && g.arena->melee` |
| `reload` | R | RELOAD | walking sim, block sandbox | `g.guns != nullptr` |
| `kick` | Q | KICK / THROW | walking sim, block sandbox | `g.phys != nullptr` |
| `carry` | G | PICK UP / PUT DOWN | walking sim, block sandbox | `g.phys != nullptr` |
| `shot` | F | SHOT (HOLD, LET GO) | walking sim, block sandbox | `g.shot != nullptr` |
| `loft` | R | SHOT ANGLE | walking sim, block sandbox | `g.shot != nullptr` |
| `trick` | Space | TRICK IN THE AIR (A, D SPIN) | in a vehicle | `g.board != nullptr` |
| `switch` | Q | SWITCH PLAYER | walking sim, block sandbox | `g.sport && g.sport->switching` |
| `pass` | E | PASS | walking sim, block sandbox | `g.sport != nullptr` |
| `pass_style` | G | PASS STYLE | walking sim, block sandbox | `g.sport && g.sport->pass_styles` |
| `pass_target` | 1-4 | PASS TO TEAMMATE | walking sim, block sandbox | `g.sport && g.sport->pass_icons && g.sport->pass_icon_count() > 0` |
| `sport_shoot` | F | SHOOT BALL | walking sim, block sandbox | `g.sport && g.sport->hoops` |
| `run` | Left Shift | RUN | walking sim | `g.plat \|\| (g.stance && !g.box && g.stance->cfg.value("sprint", json()).is_object()) \|\| GroundMove::run_on_hold(g.rec)` |
| `crouch` | Left Ctrl | CROUCH / SLIDE / POUND | walking sim | `g.plat \|\| (g.stance && !g.box)` |
| `prone` | Z | LIE DOWN | walking sim, block sandbox | `g.stance && g.rec.value("prone", json(true)) != false` |
| `lean_left` | Q | LEAN LEFT | walking sim | `g.stance && !g.box && g.rec.value("lean_peek", json(true)) != false` |
| `lean_right` | E | LEAN RIGHT | walking sim | `g.stance && !g.box && g.rec.value("lean_peek", json(true)) != false` |
| `sprint` | Left Ctrl | SPRINT | block sandbox | `g.stance && g.box` |
| `sneak` | Left Shift | SNEAK | block sandbox | `g.stance && g.box` |
| `dash` | Left Alt | DASH | walking sim | `g.plat != nullptr` |
| `grab` | Z | GRAB A WALL | walking sim | `g.plat && g.plat->on("grip")` |
| `character` | C | CHARACTER | walking sim, block sandbox | `g.cb != nullptr` |
| `time` | T | TIME SPEED | walking sim, block sandbox | `g.clk != nullptr` |
| `cockpit` | C | CHANGE VIEW | in a vehicle | `g.rides && g.rides->riding >= 0` |
| `camera_view` | C | CHANGE VIEW | walking sim, block sandbox | `g.orbit && !g.orbit->views.empty() && !(g.rides && g.rides->riding >= 0)` |
| `attack_order` | T | HOLD FOR ATTACK ORDER | walking sim, block sandbox | `Tactics::has_attack_order_view(g)` |
| `economy` | V | ECONOMY | walking sim, block sandbox | `g.econ != nullptr` |
| `lock` | Tab | LOCK ON | walking sim, block sandbox | `g.orbit && g.orbit->aims_through_camera()` |
| `bag` | X | BAG | walking sim | `g.pack != nullptr` |
| `log` | Z | TALK LOG | walking sim | `g.talk && g.talk->on` |
| `achievement_list` | J | ACHIEVEMENTS | walking sim, block sandbox | `Ach::has_list(g)` |
| `quest_log` | Z | QUEST LOG | walking sim, block sandbox | `g.quest && g.rec.value("quest_log", json(true)) != false` |
| `map` | V | MAP | walking sim, block sandbox | `g.map != nullptr` |
| `map_zoom_in` | E | MAP ZOOM IN | open map screen | `g.map && g.map->open` |
| `map_zoom_out` | Q | MAP ZOOM OUT | open map screen | `g.map && g.map->open` |
| `monitor` | C | MONITOR UP / DOWN | walking sim | `g.cams && !g.cams->bank.empty()` |
| `cam_prev` | Q | LAST CAMERA | walking sim | `g.cams && !g.cams->bank.empty()` |
| `cam_next` | E | NEXT CAMERA | walking sim | `g.cams && !g.cams->bank.empty()` |
| `turn_left` | Q | TURN LEFT | walking sim | `g.cursor != nullptr` |
| `turn_right` | E | TURN RIGHT | walking sim | `g.cursor != nullptr` |
| `order` | Z | SQUAD ORDER | walking sim, block sandbox | `g.squad != nullptr` |
| `revive` | G | REVIVE (HOLD) | walking sim, block sandbox | `g.squad != nullptr` |
| `examine` | R | EXAMINE | walking sim, block sandbox | `g.adv != nullptr` |
| `takedown` | Q | TAKEDOWN | walking sim, block sandbox | `g.stealth != nullptr` |
| `gift` | G | GIVE A GIFT | walking sim | `g.life != nullptr` |
| `travel` | T | FAST TRAVEL | walking sim | `g.xf && g.xf->has("fast_travel")` |
| `charge` | G | CHARGE TACKLE | walking sim | `g.xf && g.xf->has("charge_tackle")` |
| `torch` | Z | TORCH | walking sim | `g.xf && g.xf->has("torch")` |
| `hold_charge` | C | HOLD TO CHARGE | walking sim | `g.xf && g.xf->has("hold_charge")` |
| `hyperjump` | X | HYPERSPACE | walking sim | `g.xf && g.xf->has("hyperspace")` |
| `heal` | 5 | DRINK A POTION | walking sim | `g.sti && !g.tac && g.sti->has("healing_items")` |
| `grapple` | Q | GRAPPLE | walking sim | `g.sti && !g.tac && g.sti->has("grapple")` |
| `summon` | 3 | SUMMON HELPERS | walking sim | `g.sti && g.sti->has("summons")` |
| `reveal` | 4 | REVEAL THE GHOST | walking sim | `g.sti && !g.tac && g.sti->has("ghost_hunt")` |
| `kart_item` | F | USE THE ITEM | in a vehicle | `g.sti && g.sti->has("kart_items")` |
| `bail` | R | PAY BAIL | walking sim | `g.xd && g.rec.contains("jail")` |
| `emote` | G | EMOTE | walking sim | `g.xd && g.rec.contains("emotes")` |
| `boomerang` | Q | THROW BOOMERANG | walking sim | `g.xd && g.rec.contains("boomerang")` |
| `gel` | Z | THROW GEL | walking sim | `g.xd && g.rec.contains("gel")` |
| `rewind` | T | REWIND TIME (HOLD) | walking sim | `g.xh && g.xh->has("time_rewind")` |
| `ads` | Left Alt | AIM DOWN SIGHTS (HOLD) | walking sim | `g.xh && g.xh->has("ads")` |
| `decorate` | G | DECORATE | walking sim | `g.xi && g.xi->has("decorating")` |
| `parley` | T | PAY A FOE OFF | walking sim | `g.xi && g.xi->has("diplomacy")` |
| `level_next` | Q | NEXT LEVEL | walking sim | `g.xi && g.xi->has("level_select")` |
| `world_next` | T | NEXT MAP NODE | walking sim | `g.xi && g.xi->has("overworld_map")` |
| `vfire` | F | VEHICLE GUN | in a vehicle | `g.xi && g.xi->has("vehicle_combat")` |
| `atb` | R | STRIKE (GAUGE FULL) | walking sim | `g.xi && g.xi->has("active_time")` |
| `vbuild` | G | FIT A PART | in a vehicle | `g.xi && g.xi->has("vehicle_building")` |
| `tpause` | X | REAL-TIME PAUSE | walking sim | `g.xj && g.xj->has("real_time_pause")` |
| `slowmo` | V | BULLET TIME (HOLD) | walking sim | `g.xj && g.xj->has("bullet_time")` |
| `dig` | G | DIG AT THE MAP'S MARK | walking sim | `g.xj && g.xj->has("treasure_maps")` |
| `zone` | Z | ZONE A PLOT | walking sim | `g.xj && g.xj->has("city_zoning")` |
| `approve` | 1 | ALLOW THE VISITOR | walking sim | `g.xj && g.xj->has("document_checking")` |
| `deny` | 2 | DENY THE VISITOR | walking sim | `g.xj && g.xj->has("document_checking")` |
| `flip_gravity` | X | FLIP GRAVITY | walking sim | `g.xk && g.xk->has("gravity_flip")` |
| `photo` | C | TAKE A PHOTO | walking sim | `g.xk && g.xk->has("photography")` |
| `photo_mode` | V | PHOTO MODE | walking sim | `g.xk && g.xk->has("photo_mode")` |
| `serve` | E | SERVE ORDER | walking sim | `g.xk && g.xk->has("order_serving")` |
| `accuse` | R | ACCUSE | walking sim | `g.xk && g.xk->has("social_deduction")` |
| `settings` | C | SETTINGS | walking sim | `g.xg && g.xg->has("settings_menu")` |
| `taunt` | T | TAUNT | walking sim, block sandbox | `g.xb && g.xb->spec.contains("taunt")` |
| `spell` | R | CAST SPELL | walking sim | `g.xg && g.xg->has("magic")` |
| `spell_next` | Q | NEXT SPELL | walking sim | `g.xg && g.xg->has("magic")` |
| `zoom_in` | Z | ZOOM IN | walking sim | `g.xg && g.xg->has("camera_zoom")` |
| `zoom_out` | X | ZOOM OUT | walking sim | `g.xg && g.xg->has("camera_zoom")` |
| `scores` | X | SCOREBOARD | walking sim | `g.match && g.rec.value("scoreboard", json(true)) != false` |
| `cover` | C | TAKE / LEAVE COVER | walking sim | `g.arena && g.arena->mobs.cover` |
| `fight_lp` | R | LIGHT PUNCH | versus bout | `g.versus != nullptr` |
| `fight_hp` | T | HEAVY PUNCH | versus bout | `g.versus != nullptr` |
| `fight_lk` | F | LIGHT KICK | versus bout | `g.versus != nullptr` |
| `fight_hk` | G | HEAVY KICK | versus bout | `g.versus != nullptr` |
| `fight_throw` | E | THROW / BREAK | versus bout | `g.versus != nullptr` |
| `build_next` | E | NEXT BUILDING | walking sim | `g.build != nullptr` |
| `build_prev` | Q | LAST BUILDING | walking sim | `g.build != nullptr` |
| `build_rotate` | R | TURN BUILDING | walking sim | `g.build != nullptr` |
| `tower_kind` | T | NEXT TOWER KIND | walking sim | `g.towers != nullptr` |
| `train` | Z | TRAIN AT THE SELECTED | walking sim | `g.rts != nullptr` |
| `research` | X | RESEARCH | walking sim | `g.rts != nullptr` |
| `build` | F | PLACE / UPGRADE PIECE | walking sim | `g.snap != nullptr` |
| `break` | G | BREAK PIECE | walking sim | `g.snap != nullptr` |
| `piece` | R | NEXT PIECE KIND | walking sim | `g.snap != nullptr` |
| `actions` | V | ACTIONS (BREW, PET, SONG, SIT, BRIBE) | walking sim | `Xc::menu(g)` |
| `board_left` | A | MOVE LEFT | walking sim | `board_table(g)` |
| `board_right` | D | MOVE RIGHT | walking sim | `board_table(g)` |
| `board_soft` | S | SOFT DROP | walking sim | `board_table(g)` |
| `board_hard` | W | HARD DROP | walking sim | `board_on(g, "hard_drop", true)` |
| `board_turn_cw` | E | TURN RIGHT | walking sim | `board_table(g)` |
| `board_turn_ccw` | Q | TURN LEFT | walking sim | `board_table(g)` |
| `board_hold` | Z | HOLD | walking sim | `board_on(g, "hold", false)` |
| `board_flash` | R | FLASH FIRE | walking sim | `board_on(g, "flash", false)` |
| `board_next` | F | HIDE / SHOW NEXT | walking sim | `board_on(g, "next_toggle", false)` |
| `board_pause` | R | PAUSE | walking sim | `board_on(g, "pause_key", false)` |
