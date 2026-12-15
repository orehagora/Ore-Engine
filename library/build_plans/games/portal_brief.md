# portal: Ore build brief (job A4, Planning)

> 14 Dec 2026 cleanup: the `*_research.md` files named below were removed (the Research phase no longer exists; git history keeps them), and the `work/` backups named below were moved to a local backup folder outside the repository (listed in `_moved.tsv`).

Title exactly "portal". Concept (N12.1): think in doorways; place two portals, carry a crate, fling across pits, burn four bulbs before the gas ends. Sources: R = portal_research.md (S1-S7 inside), F = portal_fun.md (F1-F15), M = library/matching/out/portal.json, X = work/portal/relay_inventory.md (sections 1-7). 60 steps a second; seconds x 60 = frames, frames given for the key timings (C01.1). Every value not sourced is "(generated)". Tuning values live in the record data, not in code (K). Single player; no second seat. Metres, 1 unit = 1 m. All names are the output's own; every line of dialogue is ours. Audience (B17.1): casual to competent puzzle players on keyboard and mouse; walk 4.5 m/s, no fall damage, 2.0 s retry and health regeneration are set for them. Competition, chance, imitation, vertigo (B20.1): competition = best time per chamber in chamber select; chance = none (ball and Turrat timings are fixed; only the 60 % bullet roll); imitation = none (one actor, nothing copies the player); vertigo = pits 4 to 8.5 m wide, shafts 12 to 22 m high (08, 12, 19) and the rising gas (boss). Concept risk (N07.1): risk the pit, win the lift. Genre note (N04.6): unlike shooters, no weapon fires; the pair opens routes and doors. Loop (C01.2, D10.1): logic fixed 60 Hz, render may skip frames, never logic. Stride (D07.2, N09.1): 4.5 m/s = one 2.25 m step per 0.5 s, set for the audience; 2.0 s retry (N01.2) keeps a death under 3 s for casual players.

Where the decisions were fixed by the lead: 22 stage ids in order `chamber_00`..`chamber_19`, `getaway`, `boss`, then the ending. 34 substages in total (section 3). Relay limit: one cube, one plate, one door, one launcher plus one catcher per stage; more = consecutive substages of one chamber (no loading, door slides 0.6 s).

## 1. Rules

### 1.1 Fixed numbers
| Item | Value | Source |
|---|---|---|
| Portal oval | 1.1 x 2 m; opens within 0.1 s (6 f) of the click; rim glow 0 to full 0.15 s (9 f); re-fire of same colour moves it, old oval closes 0.1 s (6 f) | F1 (generated) |
| Fire rate | max 1 shot per 0.25 s (15 f) | F1 (generated) |
| Refused surface | fizzle + 12 sparks 0.3 s within 0.1 s; crosshair grey 0.2 s (12 f); no oval | F2 (generated) |
| Surfaces | light panels `relay_surface` accept; dark bronze, wood, glass, moving parts, water, platforms refuse | R s3 (S7 snippet), M |
| Portal view | live twin view, recursion depth 2, 30 fps or better, own body drawn | F3 (generated) |
| Walk / run | walk 4.5 m/s (no run key) | generated |
| Jump (Left Shift) | v0 6.0 m/s, gravity 18 m/s2, apex 1.0 m, flat range 3.0 m at 4.5 m/s, air control 30 % | generated (D, jump values fresh) |
| Crouch (Left Ctrl) | eye 1.62 m standing, 1.0 m crouched, body 1.8 / 1.1 m; crouch speed 2.0 m/s | generated |
| Player body | capsule r 0.35 m, h 1.8 m (hit box for Turrat and ball) | generated |
| Fling | exit speed = entry speed within 5 %, direction rotated by the pair within 2 degrees; flat landing range R = 2 x sqrt(H x dh), H = drop to the floor portal, dh = 1.0 m (exit portal centre above the landing top); every designed gap leaves 0.6 to 1.0 m spare | F4 (generated), R s3 (momentum kept) |
| Fall damage | none at any speed; kill height by room (pits 4 to 6 m below the floor) | R s3 key, F4 |
| Cube | 1 m; pickup reach 2.0 m; carry distance 1.5 m; snap to plate within 0.5 m; drop on second E within 0.1 s (6 f) | F8 (generated) |
| Plate | 1 m disc; sinks 0.04 m within 0.1 s; lamp amber; holds only while loaded; door opens 0.6 s (36 f), closes 0.3 s (18 f) | F8 (generated) |
| Energy ball | speed 6 m/s; kills in one hit (100 damage); life 8 s; through a portal life set to at least 6 s; respawn 2 s after loss; catcher lamp full in 0.2 s, door open 0.5 s | R s3 (one hit; +6 s rule, S7 snippet; read as "at least 6 s"), F13 (generated numbers) |
| Toxic water | lethal on touch (death, restart); splash cue; surface 1.0 m below the deck | lead decision; R s3 effect Unknown |
| Emancipatian field | 4 m high violet curtain across a passage; closes both portals when the player crosses; destroys a carried or thrown cube (respawns at its dispenser within 2 s); 0.3 s violet flash | R s3 (grill destroys objects; portals closing unknown), F15 |
| Exit lift | every chamber exit passes a field in the lift doorway; lift leaves within 1.0 s of stepping in | F12 (generated) |
| Death and restart | death restarts the current stage at its start (the stage start is the autosave, `relay.retry_start`); back in control within 2.0 s (120 f): 0.3 s red, 0.7 s fade, 1.0 s reload; device tier kept; no game over screen | F15; R s7 death Unknown |
| Fall, ledges, jump | max fall speed 30 m/s; ledges are walked off deliberately, no auto-stop, no rail at pits (as the original); jump arc re-tuned after the capture pass (D03.2, wanted list) | generated |
| Sizes | Turrat 1.4 m high x 0.6 m wide; Rocket Sentri drum 1.2 m; energy ball 0.4 m; cube 1 m | generated |
| Actor animation (N12.3) | Chel1: idle 1 pose f0; walk 4 poses f0 f8 f15 f23 looping 30 f; crouch f0 stand to f12 crouched; fall 2 poses (f0 reach, f10 tuck). Turrat: lean 12 f, fire 3 shots, fall 3 s. Rocket Sentri: swivel, fire. GLaD0S: lens turn, 2 s stagger, fall 4 s | generated |
| Labels (C24.2) | one-word caption the first time each is seen, 3 s: GUARD (Turrat), ROCKET (Sentri), BALL, OVERSEER (GLaD0S) | generated |

### 1.2 New C++ (each its own record switch, default off; entry added to library/mechanics.json with `toggle` and `needs`; tree regenerated with tools/mechanic_tree.py)
| Switch | Needs | Numbers (all generated unless noted) |
|---|---|---|
| `relay.health` | relay | max 100; regen 50 per s after 1.0 s (60 f) without damage; red edge flash 24 px border, alpha = (1 - hp/max) x 0.7, pulse 0.4 s per hit; hurt cue per hit, heal cue when regen starts; hp 0 = death above. A player out of fire 2 s regains at least 50 hp. Replaces instant `respawn` for Turrat bullets and rockets. Energy ball and toxic water still kill outright (damage 100). Source: R s3 (regenerates quickly, numbers Unknown) |
| `relay.turrat` [{id,p,facing,range,cone_deg,spot_delay,burst,damage,hit_chance,required}] | relay.health | range 14 m; cone half-angle 30 degrees; line of sight needed; spot 0.8 s (48 f) then spot cue; burst 3 shots 0.12 s apart, 8 damage each, 60 % hit, one burst per 1.0 s while seen (about 14 hp/s: dead in 7 s of sight); knocked over by: cube impact at 2 m/s or more, player E at 1.5 m (push), a portal opening under it; down = 3 s fall animation, then off for good (`disabled_<id>`); `required` false: never gates the exit. Source: R s3 (cone, knocked over by portals; numbers Unknown), F10 |
| `relay.rockets` [{id,p,aim,speed,period,spot_delay,radius,damage,target}] | relay.health, relay.energy_ball | aims at the player when in sight; spot 1.0 s; fire every 4.0 s while seen; speed 8 m/s straight (not homing); life 10 s; passes portals with momentum kept; explodes on a solid or the player (radius 2.5 m, 60 damage); breaks `relay.glass` panes; entering `boss_hit` zone (radius 3 m) sets flag. Source: F11 speed and period |
| `relay.glass` [{id,p,s,flag}] | relay.rockets | a pane refusing portals; rocket explosion breaks it and sets its flag; pane stays gone |
| `relay.incinerator.parts` [{p,model,color}] | relay.incinerator | the single `cube` becomes 4 parts: part n spawns on the boss cue; burn sets `incinerated_n`; stage done when `incinerated_4`; part lost in the field respawns at its landing spot in 2 s |
| `ui.hud[].on_zero` = "death" (timer with `after`) | ui timer `after` | 360 s from the first burn (R s4, S3 six minutes); zero = gas floods, 1.5 s red haze, death, stage restart. R s4 timer-at-zero Unknown; lead decision |
| `relay.scaffold.ping_pong` | relay.scaffold | platform travels end to end and back at 2.0 m/s while enabled; on disable it finishes its leg and stops at an end; never stops mid-pool |
| `relay.chamber_switches[].seconds` | relay.chamber_switches | pedestal press sets the flag for 12 s then clears it; plate and pedestal lamp count down in 4 steps |
| `relay.zones[].mode:"hazard"` | relay | lethal flat zone (toxic water): touch = death; no pulse hack |
| `chamber_select` | relay_campaign | front page 22 cells; reached list saved at each `campaign_clear` (user levels.json per chain) |
| `relay.result` {title, buttons} | relay | on the last stage's end: banner + PLAY AGAIN + MENU (reuse `result_panel`) |
| `relay_look` = "portal" | relay | replaces the 11 `== "portal2"` literals (X section 2 item 4): 4:3 640x480, cached HUD, continuing rooms, no loading plates, our lift ride |
| `relay.hud` {name,status,hint,plan_line} | relay | each false for "portal" (X: no switch today) |
| `relay.hint` | relay | after 150 s without a progress event or 3 deaths in one stage, the next unsolved panel flashes white 1 s every 10 s; off by default |
| `relay.key_hints` | relay | default off, on for "portal"; one caption-style line, 240 f (4 s), the first time each verb is needed, never again once the verb was used: `E  USE` at the pedestal in 00, `LEFT SHIFT  JUMP` at the step in 01, `LEFT CTRL  CROUCH` at the passage in 02; Q and R lines live in the pause KEYS page (generated) |
| guide `flag` timeout | auto-player | `action.value("timeout", 8.f)` (X section 5), ball chambers use 14 s |

### 1.3 Controls (fixed set QWERT ASDFG ZXCVB 1-5, left Shift / Alt / Ctrl, mouse)
| Action | Input | Note |
|---|---|---|
| Move | W A S D | existing relay_forward / backward / left / right |
| Look | mouse | |
| Blue / orange portal | left / right mouse | channel 0 / 1 |
| Use / carry / drop | E | existing `relay_use`; also skips a lift ride after 1.0 s |
| Jump | Left Shift | Relay default is Space (not allowed): record `keys` {"jump":"Left Shift"}; coder proves the binding in the KEYS page |
| Crouch | Left Ctrl | existing `crouch` default |
| Clear portals | Q | existing `relay_clear` |
| Restart stage | R | existing `relay_reset` (same as death restart) |
| Pause | 1 | as puyo puyo; portal 2 records bind no allowed key to pause |
`quiet_controls` stays on (KEYS page, `relay_keys.json`); rebinding is limited to the allowed set. The auto-player uses logic (the `relay.guide` list), no key presses. Control classes (C06.1): tap = E, Left Shift, Q, R, 1, mouse clicks; hold = W A S D, Left Ctrl (crouch while held); E is tap to carry, tap to drop. First-use hints: `relay.key_hints` (1.2).

### 1.4 Player verbs: risk and reward (B01.1), smart and naive ways (B01.2), curve (B13.1)
| Verb | Risk | Reward |
|---|---|---|
| Place a portal | exposed while aiming near a Turrat or ball line | opens a route, a fling or a delivery |
| Carry the cube | one hand busy, no jump over 0.9 m, field destroys it | plate held, door opens, incinerator burns |
| Fall into a floor portal | lands where the exit portal points; pit or water if misplaced | speed for a long gap, no damage |
| Ride a platform | water below, timer on the pedestal (13, 18) | skips an unreachable gap |
| Stand in a rocket's sight (boss, G3) | 60 damage if the rocket is not redirected | the rocket breaks glass or drops a bulb |
| Smart / naive: Turrat | smart: tip it with a portal under it from cover (0 damage); naive: run past, about 14 hp/s | |
| Smart / naive: ball | smart: stand in the alcove M0 while portals are placed; naive: stand on the line, dies | |
| Smart / naive: water | smart: portal across; naive: jump, dies | |
| Smart / naive: boss rocket | smart: place the floor portal under the boss, lure from mark M1; naive: dodge, no reward | |
Difficulty curve (1-10): 00:1 01:1 02:2 03:3 04:2 05:3 06:4 07:3 08:4 09:4 10:5 11:4 12:5 13:5 14:6 15:6 16:5 17:7 18:8 19:9 getaway:7 boss:8. Dips at 04, 07, 11, 16; hardest 17-19. Stress then release: each chamber ends in the lift (release) with the exit line; the stressor is the pit, ball, Turrat or timer. Reward table: lift ding and next chamber cell unlocked (each clear), device pickups (00, 01), 6 achievements (section 10), best time per chamber in chamber select (F14). Stuck help (B): `relay.hint`; chamber select lets a player replay any reached chamber; no skip ahead (see exceptions).
Exploits kept (B06.1): nothing is patched out; chained flings may skip the designed route in 06, 08, 12 (F14) and no extra surface rule is added beyond the refusing surfaces. Optional tight passages (B07.2): the expert chained fling in 06, 08, 12 reaches the exit in 15 s against 45 s designed; spare 0.6 to 1.0 m, a miss = pit and restart. Push and pull, every rule checked (B10.2): fling pulls (speed) and spare 0.6 to 1.0 m pushes back; cube pulls (door) and pushes (field destroys it, one hand busy); ball pulls (door) and pushes (one hit kills); Turrat pushes (14 hp/s) and pulls (tip it from cover); gas pushes (360 s) and pulls (four bulbs, slack 140 s); water pushes (death) and pulls (platform skip); regeneration pulls (50 hp in 1 s); hint pulls (help after 150 s); refused surfaces push and white panels pull.
Beginner / expert rating (B17.3, 1-10, generated): 00-04 2/1, 05-09 4/2, 10-14 6/3, 15-16 7/4, 17-19 9/6, getaway 8/5, boss 9/6 (beginner = first run, no hint; expert = knows the route).
Ours versus the original (C22.1): ours adds result screen, chamber select with best times, health regeneration, hint flash, first-use key hints, 2.0 s retry; everything else follows the matcher list. Second route (N06.2): chained fling in 06, 08, 12 (above). Threat foreshadow (C28.2): the observation window in 00 shows a dark Turrat lamp behind glass; it never fires. Interim polish set (N05.1), built before the capture pass: shot flash, oval rim glow, plate sink, lift ding, hit stop, shake (1.6).

### 1.5 First three minutes (C04.1) and non-control moments (C05.1, D)
0:00 PLAY; 0:03 wake-up in the cell (skippable with E); 0:10 control, door open; 0:20 pedestal, device in hand (C: core mechanic by 3:00); 0:30 first portal placed; 1:00 through to the ledge; 1:30 exit field, lift; 3:00 chamber 01 begins, second colour at 3:20.
| Moment | Length | Skip |
|---|---|---|
| Title to chamber 00 control | wake 6.0 s + fade 1.0 s; returning player (reached list not empty) wake 3.0 s (C02.2, C28.1) | E after 1.0 s |
| Lift ride between chambers | 5.0 s: 0.5 fade in, 4.0 ride, 0.5 doors; exit line starts 0.5 s after the lift moves, entry line 1.0 s after doors open (F6) | E after 1.0 s |
| Door between substages | 0.6 s slide, no loading | none needed |
| Death restart | 2.0 s total (section 1.1) | none |
| Chamber select open / close | 0.3 s fade | back |
| Boss entry lift | 5.0 s | E |
| Ending | 36 s (section 5) | E after 10 s goes to the result screen |
| Result screen | until a button is chosen | none |
Camera (D): FOV 90 degrees horizontal, eye 1.62 m; head bob off, footstep shake off, landing dip 0.1 m over 8 f on (`fp.camera_fx` {bob:false, land_dip:true}, each with a switch); nothing permanent in the centre of the screen except the crosshair.

### 1.6 Impact and feedback timing (frames at 60 fps; "peak" = sound loudest sample; all generated)
| Event | Frames | Sound | Shake / hit stop |
|---|---|---|---|
| Portal shot | click f0: muzzle flash 6 f; oval opens f6; rim glow f6-f15 | portal_shot peak f0-f2; portal_open peak within 2 f of f6 | none |
| Cube lands on plate | contact f0; plate sinks f0-f6; lamp amber f0; door starts f6 | cube_buzz starts within 2 f of f0; switch_press peak within 2 f of f0 | none |
| Ball caught | catcher lamp full f0-f12 (0.2 s) | energy_catch peak within 2 f of f0; ball pulse 2 Hz, size +/-10 % (D18.3) | none |
| Turrat spot (anticipation) | lean and lamp turns amber f0-f12; spot f48 (0.8 s); first shot f54, then f61, f68 (3 shots 7 f apart) | turrat_spot peak within 2 f of the lamp turning red at f48; camera_swivel while leaning | none |
| Turrat burst and hit | muzzle flash 2 f per shot; on a hit: edge flash on the hit side (24 px, alpha per 1.2) f0-f24 | gunshot under 100 ms (6 f), three distinct shots, peak within 2 f of each flash; bullet_impact and hurt peak within 2 f of the flash | hit stop 4 f on any damage; shake 0.03 m 6 f |
| Turrat down | tip f0, fall f0-f180 | turrat_down peak within 2 f of tip | none |
| Rocket | launch flash 6 f; flight 4 degree sine wobble 1 Hz, spin 1 turn/s, smoke trail 1 m (D18.1, N11.2) | rocket_launch peak within 2 f of the flash | none |
| Rocket explosion | flash f0-f8, debris to f30 | explosion peak within 2 f of f0 | shake 0.15 m 20 f; hit stop 6 f when the boss is hit, 4 f when the player is hit |
| Burn (each bulb) | contact f0; orange flash f0-f6; bulb gone f12 | incinerator_roar starts within 2 f of f0 | shake 0.05 m 12 f |
| Death flash | red f0-f18 (0.3 s), fade to f60, reload to f120 | death (or acid_splash) peak within 2 f of f0 | none |
| Lift arrival | doors open f0 | elevator_ding as a 2 s jingle (N01.3), peak within 2 f of f0 | none |
Ending hall shake 1.5 s, 0.1 m, and every shake above obey the `fp.camera_fx` switch (C15.1). Tipped state beats spot; spot beats burst (C26.3). A Turrat that finished a 3-shot burst without a hit waits 2 s (120 f) before the next spot (C26.4). Footstep level -12 dB under voice (I02.4).

## 2. Feature switch table (Relay features X section 1, plus every new mechanic)
ON rows are proven by one check line `portal on <slug>`; OFF rows by `portal off <slug>` = record key absent from all 22 stage records and their substage records + nothing drawn/reachable + the scan string. The scan pattern (X section 4, case-insensitive, run over the published "portal" records, level files, route files and capture OCR) must find nothing:
`portal ?2|portal2|p2_|GLaDOS|Wheatley|Cave( Johnson)?|Announcer|Aperture|Chell\b|Atlas|P-?body|SINGLE PLAYER|CO-OPERATIVE|MOTION:|SURFACE ACCESS|COURSE COMPLETE|Courtesy Call|Cold Boot|The Return|The Surprise|The Escape|The Fall|The Reunion|The Itch|Team Building|Mass and Velocity|Hard-Light|Excursion Funnel|Mobility Gel|Art Therapy|Part Where He Kills|sp_a[1-4]|mp_coop|portal2-transitions|assets/props/portal2|assets/actors/portal2|traversal tool|second-channel module|Station checkpoint|flow sampler|Valve offline`
Exception to the pattern: the reused model PATHS `assets/props/portal2/<name>` appear in records. Resolve by copying the 14 reused models to `assets/props/portal/<name>/` (same glb, no code) and pointing records there; the scan then stays clean. Also `GLaDOS` vs our `GLaD0S`: the scan is case-insensitive and the pattern `GLaDOS` does not match `GLaD0S` (zero, not O).
| Feature | Key / switch | portal | Absence proof (slug; extra scan string) |
|---|---|---|---|
| Fired pair, light panels | `relay` + `relay_surface` items | ON | `pair` |
| Device tiers | `relay.projector_channels` 0/1/2 | ON | `tiers` |
| Device pickup tier 1, 2 | `relay.projector_pickup` | ON (00, 01) | `pickup`; `check_solo_projector` stage list moves into the campaign dict (00, 01) |
| Fixed portals | `relay.anchors` | ON (00: [null,"far"]) | `anchors` |
| Portal pedestals (aim a gate) | `relay.pedestals` | OFF | `off pedestals`; "pedestal" only as the gun pickup |
| Momentum | `relay.keep_momentum` | ON | `momentum` |
| Required crossings / flings | `relay.required_crossings/flings` | ON | `crossings` |
| Clearing + exit field | `relay.zones` scrub, `exit_field`, `require_exit_field` | ON | `field` |
| Speed / bounce zones | `relay.zones` speed, bounce | OFF | `off zones_gel`; `bounce|speed` |
| Pulse zone | `relay.zones` pulse | OFF (hazard mode used) | `off pulse`; `pulse_hot` |
| Kill height | `relay.kill_y` | ON | `killy` |
| Ballast cube | `relay.cube` | ON | `cube` |
| Cube spring / launch dispenser | `relay.cube_spring`, `control.launch_cube` | OFF | `off spring`; `cube_spring` |
| Floor plate | `relay.plate` | ON | `plate` |
| Door, flags | `relay.door`, `required_flags`, `exit_flag` | ON | `door` |
| Latch door | `relay.latch_door` | OFF (door follows the plate, F8) | `off latch` |
| Chamber switches | `relay.chamber_switches` | ON (07, 13, 18) | `switches` |
| Timed stop panel | `relay.timed_stop` | OFF (new `seconds` used) | `off timedstop` |
| Valve / control | `relay.control`, `require_control` | OFF | `off valve`; `Valve offline` |
| Energy ball + catcher | `relay.energy_ball` | ON | `ball` |
| Incinerator | `relay.incinerator` | ON (16, boss) | `incinerator` |
| Lasers, receivers | `relay.emitter` beam, `receiver` | OFF | `off laser` |
| Optics | `relay.optics` | OFF (sentry role replaced by `relay.turrat`) | `off optics` |
| Laser curtain | `relay.laser_curtain` | OFF | `off curtain` |
| Light bridge | `emitter` bridge, `require_bridge` | OFF | `off bridge` |
| Funnel | `emitter` flow, `ballast_delivery` | OFF | `off funnel`; `flow sampler` |
| Gels | `coated_surface`, `gel_dropper` | OFF | `off gel`; `Mobility Gel` |
| Catapult | `relay.launch`, `return_launch` | OFF | `off catapult` |
| Optics sentry | `optics.objects role sentry` | OFF | covered by `off optics` |
| Moving platform | `relay.scaffold` | ON (+ ping_pong) | `scaffold` |
| Generic lifts / platforms | items with `path` | OFF | `off lifts` |
| Exit lift cabin | level items + `exit_field_crossed` trigger | ON | `cabin` |
| Toxic floor | `relay.zones` hazard + `kill_y` | ON | `hazard` |
| Co-op seat + handoff | `seats`, `relay.partner_handoff` | OFF | `off coop`; `Atlas|P-?body|CO-OPERATIVE` |
| Co-op / motion routes | `campaign_routes` | OFF | `off routes`; `MOTION:|SINGLE PLAYER` |
| Cutscenes, triggers | level `scenes`, `triggers` | ON (wake, lifts, ending) | `scenes` |
| Captions | `dialogue_captions`, step `say` + `subtitle` | ON (our lines, speaker "GLaD0S") | `captions` |
| Portal 2 captions / speakers | dialogue.tsv, `p2_voice_*` | OFF | `off p2voice`; `GLaDOS|Wheatley|Cave|Announcer|p2_` |
| Loading plates | portal2 literal | OFF via `relay_look` | `off plates`; `portal2-transitions` |
| 4:3 640x480, cached HUD | portal2 literal | ON via `relay_look` | `look` |
| Continuing rooms | portal2 literal | ON via `relay_look` | `continue` |
| Title menu choices + CONTINUE | `campaign_routes`, levels.json | PLAY resumes the last reached stage; no CONTINUE label | `off continue`; `CONTINUE` |
| Win text / return | `win_text`, `win_return_title` | OFF (replaced by `relay.result`) | `off wintext`; `SURFACE ACCESS|COURSE COMPLETE` |
| Chapter achievements | portal 2 milestones | OFF | `off chapters`; `Complete$` names in the scan |
| Achievements | `achievements` (6, own) | ON | `achievements` |
| HUD name / status / hint line | `relay.hud` | OFF | `off hudtext`; `Recover the|Link the charge|Drop the ballast` |
| Plan line | `relay.hud.plan_line` | OFF | `off planline`; `TAKE CONTROL` |
| Crosshair marks | hud.cpp:1239 | ON | `crosshair` |
| Held device + lenses | `relay.appearance` | ON | `appearance` |
| Portal views | always | ON | `views` |
| Quiet controls, rebinding | `quiet_controls`, `relay_keys.json` | ON | `keys` |
| Retry start | `relay.retry_start` | ON | `retry` |
| Intro flag | `relay.intro_flag` | OFF | `off introflag` |
| Auto-player guide | `relay.guide` | ON | `guide` |
| Gas countdown | `ui.hud` timer `after` | ON (boss only) | `gas` |
| Live save | always | ON | existing `relay save` |
| `relay.health` | new | ON (15-19, getaway, boss) | `health`; absent in 00-14 records |
| `relay.turrat` | new | ON (15-19, getaway) | `turrat`; absent in 00-14 |
| `relay.rockets`, `relay.glass` | new | ON (getaway G3, boss) | `rockets`; absent elsewhere |
| `relay.incinerator.parts` | new | ON (boss only) | `parts` |
| `ui.hud[].on_zero` | new | ON (boss only) | `onzero` |
| `scaffold.ping_pong` | new | ON (09, 13, 18, G4) | `pingpong` |
| `chamber_switches[].seconds` | new | ON (13, 18) | `timedswitch` |
| `zones` hazard | new | ON (04, 09, 13, 19, G2, G4) | `hazard` |
| `chamber_select`, `relay.result` | new | ON | `select`, `result` |
| `relay_look`, `relay.hud`, `relay.hint`, `relay.key_hints` | new | ON (hint and key_hints per 1.2) | `look`, `hud`, `hint`, `keyhints` |
Switches that are OFF in a given record are keys left out, never empty stand-ins (AGENTS rule 6). Features with no `library/mechanics.json` entry today (bridges, funnels, gels, lasers, catapults, scaffold, pedestals, partner handoff) get an entry with `toggle` before Stitching.

## 3. Chamber table
Legend: p pair, g fixed gate, d device pickup, k cube, l plate, o door, w water, b ball, j fling, t Turrat, i incinerator, m platform, q timed pedestal, e field, r rocket, y glass, c crouch. M1.. = named marks, P1.. = named panels (light), A = fixed gate panel. Steps use the guide vocabulary: w walk to, s0/s1 shoot blue/orange at, u use on, f wait flag, c n wait crossings, x n wait flings, t s wait. Stage line = `id | kind | kind` for `tools/portal2/portal_chambers.txt`; kinds: portal, fling, ballast, ball, burn, platform, glass (new kinds get `apparatus.json` profiles). Later substage ids: `id__kind`, `id__kind2` when repeated.
Carry-over rule: each chamber uses its predecessor's idea plus the pair; the full set meets in 17-19. Controls taught in context: E in 00 (pedestal), Left Shift in 01 (0.8 m step to the near deck), Left Ctrl in 02 (3 m long 1.2 m high passage to the dispenser).

### 3.1 Facts
| Stage | Name | Band | New idea | Uses | Room (L x W x H, levels, pits) | S to E | Substages (exit gate) | Min |
|---|---|---|---|---|---|---|---|---|
| chamber_00 | Test Chambar 00 | teal | the tool; blue only, orange fixed | d g p e | 20x14x6; floor 0, east deck +2.5 (6x14) | S west cell 3x3, E lift on deck | 1: `chamber_00`; crossings >= 1 | 3 |
| chamber_01 | Test Chambar 01 | teal | two colours | d p w | 20x14x6; decks 0; pit 5x14 deep 4; step 0.8 m | S near deck 6x14, E far platform 9x14 | 1: `chamber_01`; crossings >= 1 | 4 |
| chamber_02 | Test Chambar 02 | teal | cube, plate, door | p k l o c | 22x14x6; decks 0; pit 5x14 deep 4; crouch passage 3 m x 1.2 m | S near deck 7x14, dispenser CB behind passage, plate PL on far deck 10x14, door D 3 m past PL | 1: `chamber_02`; plate holds D | 4 |
| chamber_03 | Test Chambar 03 | teal | re-aim mid route (two hops) | p w | 28x14x9; decks 0; pit 6 wide; island 5x6; pit 5 wide; ledge +4 (6x14) | S near deck 5x14, E on ledge | 1: `chamber_03`; crossings >= 2 | 5 |
| chamber_04 | Test Chambar 04 | teal | toxic water | p w | 24x14x6; decks 5x14 each end at 0; pool 14x14, surface -1.0 | S west deck, E east deck | 1: `chamber_04`; crossings >= 1 | 5 |
| chamber_05 | Test Chambar 05 | teal | energy ball and catcher | p b | 24x14x6; floor 0; blocking wall W1 4 m high at x=12 | S west, launcher L north wall x=2, catcher K east wall x=22, alcove M0 | 1: `chamber_05`; ball_caught opens D | 5 |
| chamber_06 | Test Chambar 06 | teal | fling | j w | 28x14x12; start balcony +9 (4x14) over floor strip 6x14; pit 5x14 deep 4; far deck 8x14 | S on balcony, E far deck | 1: `chamber_06`; flings >= 1 | 6 |
| chamber_07 | Test Chambar 07 | teal | emancipatian field | p k l o e | 26x14x8; lower hall 0; gallery +3.5 (10x14, north half); field F at x=16 | S lower west, CB lower, plate PL on gallery, D east beyond F | 1: `chamber_07`; plate holds D | 6 |
| chamber_08 | Test Chambar 08 | teal | fall-fling from a tall shaft | j w | 14x14x16; start ledge +12 (4x14); shaft floor 0; mid ledge +6 (3x14) with stub wall; pit 6x14 deep 6; exit ledge +6 (4x14) | S on +12, E on exit ledge | 1: `chamber_08`; flings >= 1 | 6 |
| chamber_09 | Test Chambar 09 | teal | moving platform | p k l m w | 26x14x6; decks 6x14 each end; pool 14x14 lethal; platform 3x3 travel 14 m; dispenser behind 2.4 m dark wall | S west deck, E east deck | 1: `chamber_09`; platform at far end flag `platform_far` | 7 |
| chamber_10 | Test Chambar 10 | brick | two catchers | p b | 24x14x6; two rooms 12x14, wall + door D1 between | S room 1; launcher + catcher per room | 2: `chamber_10 | ball | ball`; A K1 opens D1; B K2 opens exit | 7 |
| chamber_11 | Test Chambar 11 | brick | ball and cube in one chamber | p b k l o | 22x14x6; room 1 flat; room 2 pit 4x14 deep 4 | S room 1, E room 2 far deck | 2: `chamber_11 | ball | ballast`; A K opens D1; B plate holds exit door | 7 |
| chamber_12 | Test Chambar 12 | brick | long fling | j w | 26x14x18; start balcony +16 (4x14); floor strip 6x14; pit 7x14 deep 4; far deck 8x14 | S balcony, E far deck | 1: `chamber_12`; flings >= 1 | 6 |
| chamber_13 | Test Chambar 13 | brick | timed pedestal button | p q m w | 24x14x8; deck 5x14; pool 10x14 lethal; platform 3x3 travel 10 m; ledge L 4x14; exit ledge +4 (6x14) | S west deck, E on exit ledge | 1: `chamber_13`; crossings >= 1 | 7 |
| chamber_14 | Test Chambar 14 | brick | ball from above | p b | 16x14x14; start balcony +8 (5x14); pit 8x14 deep 4; east deck 0 (3x14); launcher L +9 west wall; catcher K +1 east wall | S balcony, E east deck | 1: `chamber_14`; ball_caught | 7 |
| chamber_15 | Test Chambar 15 | brick | Turrat | p k l j t | 28x14x14; start balcony +12 (4x14); strip 6x14; pit 6x14 deep 4; far deck 10x14 | S balcony, plate PL and Turrat T1 on far deck, E beyond D | 1: `chamber_15`; plate holds D | 7 |
| chamber_16 | Test Chambar 16 | brick | Companion Cuba to the incinerator | p k l i t | A 20x14x6 pit 4x14 deep 4; B 12x14x6 hatch on 2.5 m shelf | S room A, E room B | 2: `chamber_16 | ballast | burn`; A plate holds D1; B `incinerated` opens exit | 8 |
| chamber_17 | Test Chambar 17 | brick | chained fling (hop then fling) | p k l j b t | 30x14x12; three zones, see 3.2 | S zone A | 3: `chamber_17 | ballast | fling | ball`; A plate (cube flung) opens D1; B crossings 1 + flings 2 opens D2; C ball_caught | 9 |
| chamber_18 | Test Chambar 18 | brick | none (stacked ledges, combines) | p k l b q m t | 16x14x18; ledges 0, +4, +8, +12 (each 4x14); pool floor 14x14 | S ledge 0, E on +12 | 3: `chamber_18 | ballast | platform | ball`; A plate opens D1; B pedestal timed platform to +8, flag `platform_far`; C ball_caught | 9 |
| chamber_19 | Test Chambar 19 | brick | none (final combination) | p k l j w t e | 34x14x26; see 3.2 | S ledge, E exit lift | 3: `chamber_19 | ballast | ballast | fling`; A plate opens D1; B plate opens D2; C flings >= 1 | 10 |
| getaway | Escepe | ruined | not a test: Turrats, crawl, rocket, tunnel | t b p c k l r y m w | section 6 | S corridor, E tunnel top door | 4: `getaway | ballast | ball | glass | ballast`; ids `getaway`, `getaway__ball`, `getaway__glass`, `getaway__ballast` | 4 |
| boss | GLaD0S Chambar | brass hall | four bulbs under gas | i r p y e | section 5 | S platform | 1: `boss | burn`; `incinerated_4` | 10 |
Minutes total 142 (00-09 = 51, 10-19 = 77, getaway 4, boss 10); the 21 non-boss rows sum to 132, the lead's "22 x 6 + 10" with the boss counted once. Ending 36 s and result are not counted. Hand-played target 142 min (the Pre plan's 3 hours is unverified, R has no times).

### 3.2 Puzzles, recovery and gaps
| Stage | Solved puzzle (ordered steps) | Recovery | Gaps and landings |
|---|---|---|---|
| 00 | w PED; u PED; f projector_acquired; w M1; s0 P1 (3x3 south wall, facing the deck); c 1; w E | no cube; pit none; Q clears; fall impossible | orange A fixed on the deck face wall 2.5 m up; blue P1 at floor level; walk-through length 4 m |
| 01 | w PED2; u PED2; f projector_acquired; jump step 0.8 m; s0 P1 (near wall); s1 P2 (far platform back wall); c 1; w E | pit = death, restart S, tier kept | pit 5.0 m wide, 4 m deep (jump max 3.0, so not jumpable); landing 9x14 |
| 02 | w CB (crouch passage); u CB; s0 P1; s1 P2; c 1; w PL; u PL (drop); f door_open; w E | cube into pit respawns at CB in 2 s; player in pit restart S | pit 5.0 m; far deck 10x14; plate 3 m before D |
| 03 | s0 P1 (near wall); s1 P2 (island west wall); c 1; w island; s0 P3 (island east wall); s1 P4 (ledge back wall at +4); c 2; w E | pits kill; restart S | pit 6.0 and 5.0 (not jumpable); island 5x6; ledge rise 4.0 (portal only) |
| 04 | s0 P1; s1 P2 (east deck back wall); c 1; w E | water death, restart in 2 s | pool 14.0 m wide, surface -1.0; decks 5x14 |
| 05 | w M0 (alcove); s0 P1 (white panel before W1 in the ball line); s1 P2 (panel beyond W1 facing K); f ball_caught; w E | ball hit = death, restart; ball respawns 2 s after loss | ball path 22 m = 3.7 s; ball period 6 s; guide flag timeout 14 s |
| 06 | w edge of balcony; s1 P1 (floor strip under balcony, 3x3); s0 P2 (stub wall east face at the pit lip, 3 m high); walk off (fall into P1); x 1; w E | miss = pit, restart S; Q resets portals | H 9.0, R 6.0, gap 5.0, spare 1.0; landing 8x14 |
| 07 | w CB; u CB; s0 P1 (lower wall under gallery); s1 P2 (gallery back wall); c 1; w PL; u PL (drop); f door_open; jump down 3.5 m; w F; w E | cube in F burns, respawns at CB; walking through F clears portals (expected) | gallery edge drop 3.5 (no damage); no jump gap |
| 08 | w edge of +12 ledge; s1 P1 (shaft floor under ledge); s0 P2 (east face of stub wall on +6 mid ledge, centre +7.0); fall; x 1; w E | pit kills, restart S | H 12.0, R 6.9, gap 6.0, spare 0.9; landing 4x14 at +6 |
| 09 | s0 P1; s1 P2 (shelf wall behind 2.4 m wall); c 1; u CB; c 2; w PL; u PL (drop); w M1 (platform dock); f platform_far; w E | cube lost in pool respawns at CB; stranded platform stops at an end | pool 14.0; platform 3x3, 2.0 m/s, leg 7 s; wall 2.4 m not jumpable |
| 10 | A: s0 P1; s1 P2; f ball_caught; w D1. B: same with P3, P4; f ball_caught; w E | ball hit = death restart of the substage (A or B) | ball period 6 s; both launchers face the walls |
| 11 | A: s0 P1; s1 P2; f ball_caught; w D1. B: w CB; u CB; s0 P3; s1 P4; c 1; w PL; u PL (drop); f door_open; w E | cube into pit respawns 2 s | pit 4.0 m (not jumpable); far deck 8x14 |
| 12 | w edge of +16 balcony; s1 P1 (floor strip 3x3); s0 P2 (stub wall at the lip); fall; x 1; w E | pit kills; Q resets | H 16.0, R 8.0, gap 7.0, spare 1.0; landing 8x14; strip 6x14 |
| 13 | w PED; u PED; w M1 (platform dock); f platform_far; w L; s0 P1 (ledge wall); s1 P2 (exit ledge wall at +4); c 1; w E | pool death; if the 12 s ends mid-leg the platform finishes the leg; press again | pool 10.0; platform leg 5 s; timer 12 s; rise +4 portal only |
| 14 | w M0; s0 P1 (pillar panel in the ball line at +9); s1 P2 (east stub wall facing K at +1); f ball_caught; w E | ball hit = death | ball path 16 m; pit 8.0 not jumpable; landing 3x14 |
| 15 | w CB; u CB (carry); w edge; s1 P1 (floor strip); s0 P2 (stub wall at the lip); fall holding CB; x 1; u T1 (tip); u PL (drop); f door_open; w E | cube lost respawns at CB; Turrat damage regenerates in 2 s | H 12.0, R 6.9, gap 6.0, spare 0.9; landing 10x14; T1 4 m from landing, faces west |
| 16 | A: w CB; u CB; s0 P1; s1 P2; c 1; w PL; u PL (drop); f door_open; w D1. B: w CB2; u CB2; s0 P3; s1 P4 (shelf wall); c 1; w INC; u INC (drop); f incinerated; w E | cube lost respawns 2 s; Turrat T1 (A) covers the pit crossing | pit 4.0; shelf 2.5 m high via portal only |
| 17 | A: w CB; u CB; w edge; s1 P1; s0 P2; fall holding CB; x 1; u PL (drop); f door_open. B: s0 P3; s1 P4 (island 2 wall); c 1; w tower +6; s1 P5 (floor); s0 P6 (lip stub); fall; x 2; w D2. C: s0 P7; s1 P8; f ball_caught; w E | pit kills substage restart; cube respawns | A: H 9.0, R 6.0, gap 5.0; B: hop up 6.0 by portal, then H 6.0, R 4.9, gap 4.0; landings 4x6, 4x14 |
| 18 | A: w CB; u CB; s0 P1; s1 P2 (+4 ledge wall); c 1; w PL; u PL; f door_open. B: w PED; u PED; w M1; f platform_far; w +8 ledge. C: s0 P3; s1 P4; f ball_caught; w E | pool death; platform finishes its leg; Turrats T1 (A), T2 (C) | pool 10.0; ledge rises 4.0 portal only; fling none; ball path 14 m |
| 19 | A: w CB; u CB; s0 P1; s1 P2; c 1; w PL; u PL; f door_open. B: w CB2; u CB2; s0 P3; s1 P4 (ledge +4); c 1; w PL2; u PL2; f door_open. C: w edge; s1 P5; s0 P6; fall; x 1; w E | cube lost respawns 2 s; pool kills; T1-T3 optional | A pit 4.5; B ledge +4 portal only; C: H 22.0, R 9.4, gap 8.5, spare 0.9, landing 6x14 in front of the exit field |
Auto-player timeouts (8 s per action) are kept; the `flag` waits for ball and platform use `timeout` 14 s. Each stage's actions are written once and exported twice (`relay.guide` and `routes/portal/<stage>.json`, X section 2).

## 4. Layout sheet prompts (image worker; six sheets, four cells each)
Sheet header (every sheet): "Top-down architectural plan sheet, 2 x 2 grid of four chamber plans, thin black outlines on pale grey, floor levels shaded (darker = lower), pits and pools filled black or green, white wall strips accept portals, mid-grey wall strips refuse them, props as simple icons (cube square, plate circle, launcher triangle, catcher ring, Turrat T inside a small cone, platform dashed rectangle, field violet dashed line, incinerator double ring), 1 m faint grid, no text except S, E and the chamber number."
| Sheet | Cell | Prompt |
|---|---|---|
| 1 | 00 | 20 x 14 m room; west entry cell 3 x 3 marked S with a door; east deck 6 x 14 darker-lit (+2.5); pedestal icon beside the cell; white 3 x 3 panel on the south wall; fixed orange mark on the deck face; E on the deck. |
| 1 | 01 | 20 x 14 m; near deck 6 x 14 with S and a small step; black pit 5 x 14; far platform 9 x 14 with E; white panels on near wall and far back wall; second pedestal icon. |
| 1 | 02 | 22 x 14 m; near deck 7 x 14 with S, a 3 m narrow passage to the dispenser CB; black pit 5 x 14; far deck 10 x 14 with plate circle and a door line 3 m past it; white panels both sides of the pit. |
| 1 | 03 | 28 x 14 m; deck 5 x 14 (S); pit 6 wide; island 5 x 6; pit 5 wide; raised ledge 6 x 14 (E) shaded lighter; white panel on deck, island both ends, ledge back wall. |
| 2 | 04 | 24 x 14 m; two decks 5 x 14 (S west, E east); green pool 14 x 14 between; white panels on each deck's back wall. |
| 2 | 05 | 24 x 14 m; S west; launcher triangle on north wall x=2; catcher ring on east wall; solid grey block W1 across the middle with white panels before and after it; small alcove square near S. |
| 2 | 06 | 28 x 14 m; balcony 4 x 14 (S) dark-edged; strip 6 x 14 below it; white floor 3 x 3 at the strip; stub wall at its east edge with a white face; black pit 5 x 14; far deck 8 x 14 (E). |
| 2 | 07 | 26 x 14 m; lower hall with S, cube square, violet dashed line across at x=16, door at east; gallery 10 x 14 on the north half shaded lighter with a plate circle; white panels under and on the gallery wall. |
| 3 | 08 | 14 x 14 m shaft; start ledge 4 x 14 (S) darkest-edged; floor strip beneath it with a white 3 x 3; mid ledge 3 x 14 with a stub wall with a white east face; black pit 6 x 14; exit ledge 4 x 14 (E). |
| 3 | 09 | 26 x 14 m; west deck 6 x 14 (S) with a short grey wall hiding a cube square and a plate circle; green pool 14 x 14 with a dashed platform 3 x 3 on a line; east deck 6 x 14 (E). |
| 3 | 10 | 24 x 14 m in two 12 x 14 rooms split by a grey wall with a door D1; each room one launcher and one catcher on opposite walls, white panels on both sides of each blocking wall; S in room 1, E in room 2. |
| 3 | 11 | 22 x 14 m; room 1 with launcher, catcher and door; room 2 with a black pit 4 x 14, cube square, plate circle, far deck E; white panels at the pit edges. |
| 4 | 12 | 26 x 14 m; balcony 4 x 14 (S); strip 6 x 14 with white floor panel and a stub wall at the lip; black pit 7 x 14; far deck 8 x 14 (E). |
| 4 | 13 | 24 x 14 m; west deck 5 x 14 with S and a pedestal icon; green pool 10 x 14 with a dashed platform line; ledge 4 x 14; raised exit ledge 6 x 14 (E) lighter; white panels on ledge wall and exit wall. |
| 4 | 14 | 16 x 14 m; balcony 5 x 14 (S) with launcher triangle on the wall above; black pit 8 x 14; east deck 3 x 14 with catcher ring (E); one white pillar panel mid-pit. |
| 4 | 15 | 28 x 14 m; balcony 4 x 14 (S) with cube square; strip 6 x 14 with white floor panel and lipped stub wall; pit 6 x 14; far deck 10 x 14 with plate circle, a Turrat T in cone facing west, door and E. |
| 5 | 16 | Two rooms: A 20 x 14 with S, cube, pit 4 x 14, plate, Turrat cone, door; B 12 x 14 with a cube square, a shelf 2 x 4 shaded lighter, an incinerator double ring, E. |
| 5 | 17 | 30 x 14 m in three zones left to right: A balcony with cube, pit, island with plate; B two islands and a tall tower, white panels on each; C launcher and catcher across a final hall with E; Turrat cone on island B. |
| 5 | 18 | 16 x 14 m four stacked ledges drawn as four 4 x 14 strips with level shades 0, +4, +8, +12; plate on +4, pedestal and dashed platform over a green pool, catcher ring on +12 with launcher opposite, two Turrat cones. |
| 5 | 19 | 34 x 14 m; ledge S; pit 4.5 with cube and plate; second area with ledge +4, cube, plate, green pool; final black pit 8.5 wide below a high ledge, far deck 6 x 14, violet dashed line, Turrat cones, E. |
| 6 | getaway | Four rooms in a row: corridor 32 x 4 with three Turrat cones; office 6 x 5 with desk square and a 2 x 6 low passage; room 8 x 10 with a rocket drum and a glass pane dashed blue; tunnel 30 x 4 rising, dashed platform over a green gutter, two Turrat cones; S and E. |
| 6 | boss | Circular hall radius 14: central platform radius 4 (S); pit ring radius 4 to 10 filled black with an inner double ring (furnace trench); stone ring walkway radius 10 to 12 shaded; four rocket drums on outer ledges at west, east, south, north; a boss circle above the centre; a high ledge west and a glass pane south. |

## 5. Boss fight (stage `boss`, hall: R14, ceiling 25 m)
Geometry: platform r 4.0 at y 0 over the pit centre (P0); pit annulus r 4.0 to 10.0, floor y -10, incinerator band y -4 to -6 (hatch ring), kill_y -8; ring walkway r 10 to 12 at y +2 (stone); outer wall panels (light): W1 west, W2 north, W3 east, W4 south at y +2.5 to +5; H1 on ledge L3 (west, y +8, edge over the pit); glass pane GP on the south ring recess R4. Boss machine hangs at y +14 over the centre (hit zone radius 3 m). Floor panels on the platform: F1 centre (under the boss), F2 east pad. Marks: M1 west platform edge (lure). Rocket Sentri: RS1 west ledge (x -13, y +4), RS2 east ledge (13, +4), RS3 south ledge (0, -13, +4). Starts on P0 after the 5 s lift ride; bgm_boss from entry; sentries idle until burn 1.
| Phase | Starts | Bulb (lands where) | Player does | Rocket | Ends |
|---|---|---|---|---|---|
| 1 Morality (blue) | t 6 s: boss drops it (1.5 s fall) | pad A on P0 east (x 2.5) | E, walk 2 m, drop over the edge into the ring band | none | burn 1 (about t 20 s): `incinerated_1`; gas timer starts 360 s; gas_hiss loop; voice 50 |
| 2 Curiosity (green) | burn 1 + 3 s: RS1 wakes (spot 1.0 s, one every 4 s while seen) | ring walkway north N (0, +11, +2) | s1 F1; stand at M1 so RS1 sees you; s0 W1 on the rocket's line; rocket enters W1, leaves F1 straight up, hits the boss (`boss_hit_1`, stagger 2 s); bulb drops 2 s later; then s0 F2, s1 W2; walk through, E, return through, drop in the pit | RS1 | `incinerated_2`; voice 52 |
| 3 Intelligence (yellow) | burn 2 + 3 s: RS2 wakes | high ledge L3 (west, y +8) | same redirect with RS2 (blue W3, orange F1); then s0 F2, s1 H1 (exit on L3), E, return, drop | RS2 | `incinerated_3`; voice 54 |
| 4 Anger (red) | burn 3 + 3 s: RS3 wakes; period 3 s | recess R4 behind glass pane GP (south ring) | rocket redirect hits the boss (`boss_hit_3`, the bulb is released into R4), second rocket redirected into GP (blue W4, orange F1): `glass_broken`; then s0 F2, s1 W4 inside, E, return, drop | RS3 (two rockets) | `incinerated_4`; boss destroyed; ending |
Gas: visual level rises 0.01 m/s from burn 1 (0 to 3.6 m at 360 s); no health drain before zero. Countdown HUD top centre: `GAS 05:59` style, red below 60 s, flashes at 60 s. Voice at remaining 300 s (voice 51), 180 s (53), 60 s (55): played if idle 3 s, otherwise within 5 s. Zero: 1.5 s red haze, death, `boss` restarts from the lift arrival (bulbs, timer, sentries reset). Designed route: burn 1 at 20 s, burn 4 at about 235 s after start; slack 140 s. Target 10 min with retries.
Ending (stage clock from burn 4): +0 incinerator_roar 2.0 s; +0.5 voice 56 (glitch); +3.0 hall shake 1.5 s; +4.5 boss falls into the pit 4 s; +6.0 explosion; +9.0 white fade 1.5 s; +10.5 surface scene (wake in daylight beside a broken door and a lift cabin, still camera 8 s), jingle_victory starts (25 s); +12 voice 57; +19 voice 58; +30 camera fades; +36 result screen. E skips to the result after +10.
Result screen: banner `YOU GOT OUT` and a line `TIME hh:mm:ss  DEATHS n`; PLAY AGAIN restarts at chamber 00 with progress cleared except the reached list; MENU returns to the title (CHAMBER SELECT shows all 22).

## 6. Getaway (stage `getaway`, four substages; hostile band: no exit lifts, door slides only)
Look: damp brick, rusty pipes, dim amber lamps; band music bgm_brick continues; Turrats and the rocket are not announced as test items.
| Sub | Id | Room | Hazards and positions | Gate and route |
|---|---|---|---|---|
| G1 | `getaway` | corridor 32 x 4 x 3.2, side bays | Turrats T1 (x 8, faces west), T2 (x 16, east wall), T3 (x 24, faces west); all non-required; field F3 at x 30 | cube CB at x 2; carry to plate PL at x 28 (portal hop over a 3 m closed grate); door opens; tip T1-T3 with portals under them or run: damage regenerates |
| G2 | `getaway__ball` | office 6 x 5 x 3 (desk, dead plant) + crawl space 2 x 6 x 1.2 | T4 in the office facing the door; leaking toxic puddle 4 x 3 (lethal) | launcher in the office; s0 P1, s1 P2 to the catcher behind the desk; crouch through the crawl space to the next door |
| G3 | `getaway__glass` | room 8 x 10 x 5; glass pane GP2 across the exit | Rocket Sentri RS4 behind the pane (x 7, y 1.5) | stand at M1 in its sight; s0 on the panel in the rocket's line, s1 on the panel facing GP2; rocket breaks GP2 (`glass_broken`); walk through |
| G4 | `getaway__ballast` | tunnel 30 x 4 x 4 rising 8 m (15 degrees), gutter 6 m wide toxic, ping-pong platform 3 x 3 (6 m leg, 2.0 m/s) | Turrats T5 (x 12), T6 (x 24) both facing down the tunnel; field F4 at the top | cube CB at the foot; carry across the gutter on the platform to PL at the top; the door opens onto the boss lift |
Recovery: cube lost respawns in 2 s; gutter or puddle kills (substage restart); Turrats optional. Voice 43 at G1 entry, 44 at G1 gate, 45 at G2, 46 at G3, 47 at G4, 48 at the top door.

## 7. Screens (640 x 480, 4:3; code art 96 x 27, one cell = 6.67 x 17.8 px; Style for all: white sterile lab panels, thin grey bevelled frames, orange and blue accents, light grey backdrop, bold sans capitals, flat low-poly; minimum text 16 px, buttons 24 px, title 40 px)
| Screen | Layout (cols x rows of the output code art) | Labels / behaviour |
|---|---|---|
| Menu (M) | title box cols 28-67 rows 2-10 (x 187-447, y 36-195); PLAY box cols 38-57 rows 13-16 (x 253-380, y 231-285); CHAMBER SELECT box cols 36-59 rows 19-22 (x 240-400, y 338-409) | words PORTAL, PLAY, CHAMBER SELECT; bgm_menu loop; focus tick menu_move, confirm menu_select; PLAY resumes the last reached stage (new run = chamber 00); PLAY has focus on open (J14.2); 16 px icons: triangle on PLAY, 2x2 grid on CHAMBER SELECT (J14.1); accent orange (J07.1); button states (C12.1): focus = menu_move + 1 px orange outline, confirm = menu_select + 6 f invert, locked = dimmed, no cue; left click also confirms (C12.2) |
| HUD (M) | crosshair at col 47 row 13 (x 313, y 231, centre 320 x 240); icon frame cols 56-74 rows 12-14 (x 373-500, y 213-267) holding two round marks, blue and orange | marks filled when that portal is placed, hollow otherwise; the frame is hidden before the pickup; crosshair marks follow Relay (hud.cpp:1239); health red edge flash (1.2); boss countdown top centre; captions box below; progress `07 / 22` 16 px at the lower left of the caption row, shown 240 f at each stage start and in the pause panel (C03.1) |
| Result (M) | banner cols 18-77 rows 2-9 (x 120-513, y 36-178); PLAY AGAIN cols 26-43 rows 12-16 (x 173-293, y 213-302); MENU cols 48-65 rows 12-16 (x 320-440) | banner text and stats line from section 5; focus keys W/S/A/D, confirm E |
| Pause | panel centred 240 x 200; RESUME, KEYS, MENU stacked | key 1 pauses and resumes; pause cue; KEYS = relay rebinding page (allowed set only), each row shows the default beside the bound key (J03.6), lists the Q and R first-use hint lines, profile saved in `relay_keys.json` (J11.4); key 1 pauses in every scene including the lift ride and the ending (J10.2); Q = back inside the KEYS page and chamber select (J11.5); accent neutral grey (J07.1); MENU asks nothing |
| Chamber select | 6 columns x 4 rows of 96 x 72 cells (24 slots, 22 used, last two empty and not drawn) from x 32, y 60; header line shows the focused name (`TEST CHAMBAR 07`, `ESCEPE`, `GLAD0S CHAMBAR`); footer BACK | cell labels `00`..`19`, `ESC`, `G0S`; reached = bright with the best time; locked = dimmed, `--`, not focusable; opens at the first substage of the focused stage |
| Captions | box 480 x 44 at x 80, y 424, white 60 % panel, 16 px text; speaker prefix `GLaD0S:`; shown for the clip length plus 0.5 s | our lines only (section 8) |
| Countdown | top centre, 24 px, `GAS mm:ss` | appears at burn 1; red below 60 s |
| Lift ride | 5.0 s: interior of a cabin (reused `test_lift/cabin.glb`) with a window on the shaft wall; caption line shows `TEST CHAMBAR NN` for 2.0 s; ambience_area; no portal 2 plates | E skips after 1.0 s |
Non-control list and skips are in section 1.5. The HUD frame sits 60 px right of the crosshair and is small; this is the output's design (see exceptions).

## 8. Voice lines and sound bindings
One voice, calm, synthetic, polite. Files `assets/sounds/portal/portal_voice_NN.wav`. Timing: entry 1.0 s after the doors open, exit 0.5 s after the lift moves, never within 3 s of a portal shot or cube pick-up (queued, dropped after 20 s), one line at a time (F6). Every line 4 to 12 words, 3 s or less. Caption = the line.
| Id | Trigger | Purpose | Caption |
|---|---|---|---|
| 01 | ch 00 entry | greet, reassure | Welcome to the test. Please stay calm and follow the floor lights. |
| 02 | ch 00 device pickup | tool given | That tool is yours now. It is perfectly safe, mostly. |
| 03 | ch 00 exit | praise | Well done. The lift is waiting, and so is the next room. |
| 04 | ch 01 entry | second colour promised | A second colour has been prepared for you. Please enjoy it. |
| 05 | ch 01 device pickup | tool complete | Both ends of the tool now work. Try not to fall. |
| 06 | ch 01 exit | praise | You are doing very well. We are quietly impressed. |
| 07 | ch 02 entry | cube hint | This room contains a crate. Treat it kindly. |
| 08 | ch 02 exit | praise | The crate felt nothing. Please continue to the lift. |
| 09 | ch 03 entry | hops hint | Some floors are deliberately missing. Think in doorways. |
| 10 | ch 03 exit | praise | Your hopping was noted and approved. |
| 11 | ch 04 entry | water warning | The pool below is not water. It only looks friendly. |
| 12 | ch 04 exit | relief | Dry and intact. That is the best outcome. |
| 13 | ch 05 entry | ball warning | Please avoid the glowing ball. It is not sociable. |
| 14 | ch 05 exit | praise | The catcher is satisfied. So am I. |
| 15 | ch 06 entry | fling hint | Gravity is generous here. Please accept its speed. |
| 16 | ch 06 exit | praise | That was a very fast way to travel. |
| 17 | ch 07 entry | field warning | The violet curtain ahead erases doors and crates alike. |
| 18 | ch 07 exit | praise | You have learned to arrive before your belongings. |
| 19 | ch 08 entry | shaft hint | Tall rooms need a long run-up. Fall responsibly. |
| 20 | ch 08 exit | praise | You landed beautifully. We checked twice. |
| 21 | ch 09 entry | platform hint | The platform only moves while the crate is heavy enough. |
| 22 | ch 09 exit | praise | Crossing complete. The pool was disappointed. |
| 23 | ch 10 entry | two catchers | Two catchers, one launcher, and very little patience. |
| 24 | ch 10 exit | praise | Both catchers are pleased. Please move along. |
| 25 | ch 11 entry | two chores | Two rooms, two chores. Ball first, crate second. |
| 26 | ch 11 exit | praise | Chores complete. You are an excellent employee. |
| 27 | ch 12 entry | fling hint | This gap is wider than it looks. Fall further. |
| 28 | ch 12 exit | praise | Distance achieved. The pit sends its regards. |
| 29 | ch 13 entry | timer hint | The button is timed. Unlike me, it is impatient. |
| 30 | ch 13 exit | praise | Punctual. We will mention it in your file. |
| 31 | ch 14 entry | aim hint | Please aim down. The ball already is. |
| 32 | ch 14 exit | praise | Catch confirmed. Do not look so pleased. |
| 33 | ch 15 entry | Turrat warning | A guard lamp is on duty ahead. Please be rude to it. |
| 34 | ch 15 exit | praise | The guard has fallen. Do give it my regards. |
| 35 | ch 16 entry | cube purpose | Your crate wishes to be delivered. Then it wishes to be burned. |
| 36 | ch 16 exit | cold | Cuba has been recycled. Please do not write about it. |
| 37 | ch 17 entry | warning | Three small tasks. Several long falls. No rush. |
| 38 | ch 17 exit | cold praise | Your survival rate is higher than projected. |
| 39 | ch 18 entry | warning | The upper ledges are stacked for your convenience. |
| 40 | ch 18 exit | threat | Only one chamber remains. I will miss you. |
| 41 | ch 19 entry | last room | The last room. Please jump far and think less. |
| 42 | ch 19 exit | untrustworthy | The lift will now take you somewhere private. |
| 43 | getaway G1 entry | hostile | You were not meant to see this corridor. |
| 44 | G1 gate open | hostile | Those guards were expensive. You will be billed. |
| 45 | G2 entry | hostile | The crawl space is for pipes, not people. |
| 46 | G3 entry | hostile | A rocket is aimed at you. This is not a test. |
| 47 | G4 entry | hostile | The tunnel climbs. So does my temper. |
| 48 | G4 top door opens | invitation | The hall is open. Please come in. I insist. |
| 49 | boss, 1.0 s after the lift stops | taunt, task | Take the blue sphere to the furnace. Everything will be fine. |
| 50 | burn 1 + 1.0 s | gas starts | Gas is rising. Please use your remaining minutes wisely. |
| 51 | 300 s left | countdown | Five minutes remain. I would hurry, wouldn't you? |
| 52 | burn 2 + 1.0 s | taunt | That was my curiosity. You are being very thorough. |
| 53 | 180 s left | countdown | Three minutes. Your breathing sounds expensive. |
| 54 | burn 3 + 1.0 s | taunt | Two bulbs gone. I am becoming almost honest. |
| 55 | 60 s left | countdown | One minute. Please keep calm. It will not help. |
| 56 | burn 4 + 0.5 s | glitch | No, wait. I can be very rea-- |
| 57 | ending +12 s | report | Final report: you escaped. Nobody is more surprised than me. |
| 58 | ending +19 s | farewell | Thank you for testing. Please do not return. |
| 59 | first death in 00-09, 1.5 s after control | retry | That was educational. Please try again, slightly differently. |
| 60 | first death in 10-19 or later | retry | Again. I do enjoy watching. |
Cue binding (M's 45 cues; file `assets/sounds/portal/<id>.wav`, `new:` dropped; `bgm_area` is rendered twice as `bgm_teal.wav` (70 BPM, chambers 00-09) and `bgm_brick.wav` (76 BPM, darker, 10-19 and getaway, generated); bgm_boss 120 BPM; bgm_menu 80; jingle 100; ambience variants applied at run time: brick adds a drip layer, boss adds gas_hiss; priority ladder loud to quiet: death, explosion, incinerator_roar, hurt, voice, ball hum, portal sounds, menu, footstep, ambience, music):
- Music: bgm_teal/bgm_brick = chamber loop of the band; bgm_menu = title and chamber select; bgm_boss = boss hall entry to burn 4; jingle_victory = ending +10.5 s.
- Menu: menu_move = focus change; menu_select = confirm; menu_back = leave a page; pause = key 1 pause; resume = key 1 resume.
- Player: footstep = each step (0.5 s walk, 0.7 s crouch); jump = Left Shift; land = landing (louder by drop); hurt = health loss event; death = health 0 or water or ball; heal = regen starts; pickup = E on cube, bulb or pedestal; new:cube_drop = cube or bulb placed or dropped.
- Portals: new:portal_shot_blue / new:portal_shot_orange = click; portal_open = oval opens; new:portal_fizzle = refused surface; new:portal_close = replaced or field-cleared oval; portal_enter = crossing.
- Devices: door_open = door slides; switch_press = pedestal or plate pressed; new:button_release = cube removed; new:cube_buzz = loop while a cube rests on a plate; new:energy_ball_hum = loop while a ball flies; new:energy_catch = catcher receives; new:emancipation_zap = field crossing; new:acid_splash = water death; new:elevator_ding = lift reached; checkpoint = stage start autosave; new:incinerator_roar = burn.
- Enemies: gunshot = Turrat burst; bullet_impact = bullet hit; new:turrat_spot = spot; new:turrat_down = tipped; new:rocket_launch = rocket fired; explosion = rocket bursts; new:camera_swivel = Turrat or boss lens turning to follow the player.
- Voice and bed: announcer_call = voice lines 01-48, 57-60 (GLaD0S); new:boss_taunt = voice lines 49-56 (glitch tail); new:gas_hiss = loop from burn 1; ambience_area = chamber bed (all bands).
Footsteps vary by material (stone, metal, grating) by 3 pitch shifts at run time (I). Sound check: three setups (monitor, small speaker, headphones). One 4-note motif is shared by bgm_menu, both band loops, bgm_boss and the jingle (I04.2). bgm_boss tempo +10 % (120 to 132 BPM) when 60 s of gas remain (I01.2) and one layer is added per burn, four in all (I07.1). Portal shot = noise click 40 ms + 300 ms tail, a little exaggerated (I05.1). Natural textures: water drip, air-noise gas hiss, grating and stone footsteps (I11.2).

## 9. Models, textures and wanted list
| Need | Decision | Path / note |
|---|---|---|
| Portal gunn (held) | reuse `field_instrument_blue` (tier 1) and `field_instrument_amber` (tier 2), held versions; palette via `relay.appearance` | assets/props/portal2/... copied to portal/ |
| Weighted cube, Companion Cuba | reuse `open_crate`; textures weighted_cube, teal star decal on Cuba | |
| Floor button | reuse `deck_switch_amber` | |
| Pedestal button | reuse `switch_post_cyan` | |
| Chamber door | no model: Relay draws the box; texture chamber_door | |
| Energy ball launcher, catcher | new (two models, 1 m each); texture launcher_catcher | nothing fits (X section 6) |
| Toxic water | reuse `bridge_catch_water` (check look), texture toxic_water | |
| Emancipatian field | Relay draws; posts new (two simple posts) | |
| Portal oval | Relay draws | |
| Incinerator hatch | reuse `ivory_hatch` | check look: ring band for the boss annulus is generated geometry |
| Turrat | reuse `graphite_tripod`, re-tinted grey-green, brass dome added | |
| Rocket Sentri | new (drum, three tubes, orange lens, chevrons) | |
| GLaD0S machine | new ring frame with three lenses, mounted on reuse `ceiling_core/amber` body; `drum_gimbal` for the hoses | candidates alone do not give the three-lens ring |
| Four Coras | reuse `blue_orb`, `banded_orb`, `amber_orb`, `nest_potato_battery`, tinted blue, green, yellow, red; new brass cap and hook | |
| Chel1 | new (PS1 courier from the output prompt, rig from library skeleton, idle, walk, crouch, fall; seen only in portal views) | |
| Exit lift | reuse `test_lift/cabin.glb`, `gate.glb` | |
| Observation window | new (brass-framed glass box, balcony window) | |
| Moving platform | Relay box with trim texture | |
| Office props | new: desk, dead plant | getaway G2 |
| Band dressing | reuse `chamber_architecture` | |
Textures (new, 64x64 unless noted): the output's 5 sheets (portal_gunn 128x128, weighted_cube, floor_button, chamber_door, toxic_water) + floor, wall (light, accepts portals), dark plate (refuses), trim for the teal band, the brick band, and the boss hall (12), + sheets for launcher_catcher, rocket_sentri, chel1, glados_ring, cora, field posts, office props (7). One base sheet per prop; band sheets are swapped at run time (M sheet_rule). Draft chamber 00 room exists: `work/portal-area-one/` and `library/layouts/levels/portal_chamber_00.json` (reuse, not published).
Wanted list (not built; who needs it): capture pass for the original's chambers 03-05, 12-18 layouts, HUD and voice timing (stage author, fun monitor); a free planner (auto-player authors steps by hand, X section 5); difficulty menu (none in the original); portal 2's bridges, funnels, gels, lasers (not needed: chambers above use none); mechanics.json entries for the existing Relay features without a toggle (coders, before Stitching).

## 10. Achievements (6, bottom-right compact toasts; locked show `???`; `achievement_campaign` "portal")
| Id | Name | Role | Condition | Where | Relay event |
|---|---|---|---|---|---|
| ach_first_step | FIRST STEP THROUGH | introduction | cross one portal | chamber_00 | `relay crossings` >= 1 |
| ach_both_ends | BOTH ENDS OPEN | introduction | blue and orange placed at once | chamber_01 | `relay both_placed` |
| ach_long_flight | LONG FLIGHT | mastery | complete one fling | chamber_06 (or 08, 12) | `relay flings` >= 1 |
| ach_clean_burn | CLEAN BURN | mastery | burn the cube | chamber_16 | `relay incinerated` |
| ach_untouched | NOT A SCRATCH | mastery | clear chamber_15 with health never below max | chamber_15 (hp event, attempt-specific) | `relay health_min` == max at `/ev/campaign_clear/chamber_15` |
| ach_all_four | ALL FOUR BURNT | completion | burn the fourth bulb | boss | `relay incinerated_4` |
Each earned from a qualifying run, near-miss and reload tested (ACHIEVEMENT_WORKFLOW). Chapter achievements off. Growth (B08.1): reached chambers and achievements show on chamber select.

## 11. Acceptance checks
Check lines (`--sim relay_early_checks`, `relay_ui_checks`; one on, one off per switch; each prints `portal on|off <slug>`):
| Slug | on proves | off proves |
|---|---|---|
| health | damage 8 -> hp 92; 1 s later regen 50/s; flash alpha at hp 50 = 0.35; hp 0 = death | record without it: bullet = instant restart or no Turrat; no flash drawn |
| turrat | spot at 0.8 s, burst 3 x 8, tipped by cube, E, portal | record without it: no sentries, no `disabled_` flags |
| rockets | rocket 8 m/s, through a portal keeps speed, hits `boss_hit` | no launcher draws or fires |
| glass | explosion breaks pane, flag set | pane absent |
| parts | four burns set `incinerated_1..4` in order | single `incinerated` still works |
| onzero | timer 0 = death and reset | timer reaches 0 and stops |
| pingpong | platform goes both ways and stops at an end | platform one-way as before |
| timedswitch | flag clears after 12 s | switch latches |
| hazard | touch = death in 0.1 s | zone absent |
| select | reached stages listed; locked refuse focus | menu has only PLAY |
| result | PLAY AGAIN and MENU on the last stage | win returns as before |
| look | 640x480 presentation, continuing rooms | portal 2 plates still used by portal 2 |
| hud | name/status lines absent; crosshair kept | lines present |
| hint | panel blinks after 150 s | none |
| keyhints | `E  USE` shows 240 f at the pedestal in 00 and not after E was used | no line drawn |
Plus one `portal off <slug>` per OFF row of section 2 and the string scan over records, level files, route files and capture OCR.
Route test (named): `ORE_ENGINE=<build_portal>/OreEngine.exe python tools/portal2/campaign.py test --campaign portal --branch solo --scratch` (all 34 stages by the input route, each ends with `/ev/campaign_clear/<stage>`); then `... --autoplay` (each stage `bot_seconds` > 0, human input 0, step 0). Also `--only boss` repeated with the countdown run to zero (restart proven) and the ending to the result screen. The route test is re-run after the last performance change (D10.2); a tuning pass of ball, rocket and Turrat numbers follows once the portal view fps is final (N07.4); fps check also in the boss hall, 30 fps or better (N11.4). Captures (C25): greyscale of 01 shows white against mid-grey panels; a colour-blind (deuteranopia) capture of the HUD shows blue and orange marks apart by filled / hollow and position. Sound cue list checked in play on the three setups (I09.4).
Fun checks from F: F1 log `portal open colour dt <= 0.1`; F2 `portal refused dt <= 0.1`; F3 `portal view fps >= 30 depth 2`; F4 `fling err <= 5` and `fall damage=0`; F5 `chamber n new=<id> first_use_s >= 30`; F6 `voice start idle_s >= 3`; F7 captures of 01, 03, 06 from spawn; F8 `plate load`, `door open dt`; F11 boss log; F12 `door open dt <= 0.3`, `lift depart dt <= 1.0`; F15 `respawn dt <= 2`. Guide book B13.1 curve by the table in 1.4; C04.1 the 0:30 / 1:00 / 3:00 states recorded.
New-player test (B29.1): one person who has not played finishes chambers 00 to 05 with no help within 25 minutes; the result and any stuck point are written in the check list (generated target); the auto-player at timeout 8 s (14 s for ball and platform) is the baseline.
Six captures: title (menu), chamber select (all reached), HUD in chamber 00 with both marks, a fling mid-air (chamber 06), the boss with the countdown (phase 3), the result screen. Each caught on the 640x480 window, no loading plates, no scanned string visible.

## 12. Guide book exceptions
| Rule | Exception | Reason |
|---|---|---|
| Controls: jump key | Left Shift, not Space | fixed key set; Relay default is Space |
| D (nothing permanent covers the middle) | HUD icon frame at x 373-500, 60 px right of centre | the output's own HUD layout; it hides before the pickup |
| B (help for a stuck player) | no skip ahead; a hint flash and replay of reached chambers only | original has no skip; owner key set has no menu for it |
| C / N (every chamber uses everything earlier) | carry-over rule instead | D12 one idea per chamber needs single-idea teaching rooms |
| F11 gas drains 4 hp per second | no drain; zero at 360 s = death | lead decision (R: zero Unknown) |
| F10 first Turrat at chamber 15 with colour shift at 18 | colour shift is not built; band changes at 10 | brick band starts at 10 per the output |
| B (difficulty choice) | none | original has none |
| J skip every non-interactive scene | the ending is skippable only after 10 s | the jingle and two lines carry the story (the approved ending) |
| J03.1, J03.3, J03.4, J03.5, J03.8, J03.9, J13.1, C15.3 (options, volume, subtitle size, effect switches, audio-cue option, menu descriptions) | none built; scored n-a | the approved screen list (matcher output's three plus pause; no options panel) |
| J rows demanding Enter, Space, Esc or a gamepad | none; the fixed key set is used (E confirm, Q back, 1 pause) | the owner's fixed key set |
| D (fresh jump physics) | numbers are ours | R: original unknown |
| A result screen after the credits | added | the original has none; the output asks for it |

## Not-allowed list (avoided original names and designs, and where the replacement lives)
| Avoided | Replacement | Where |
|---|---|---|
| The original's AI name | GLaD0S (zero) | M names, section 8 |
| The player's original name | Chel1 | M, section 9 |
| Weighted Companion Cube | Companion Cuba, star crate | M, section 9 |
| Personality cores | Coras (four colours) | M, section 5 |
| Aperture and its branding | none; no brand in any record | section 2 scan |
| Emancipation grill | emancipatian field | M, section 1.1 |
| Handheld portal device | portal gunn | M, section 9 |
| Sentry turret and rocket turret | Turrat, Rocket Sentri | M, sections 1.2, 6 |
| Neurotoxin | gas, 360 s | section 5 |
| The cake, the end song, the original's dialogue | our jingle, our 60 lines | sections 5, 8 |
| The original's chamber layouts | our own routes | sections 3, 4 |
| Portal 2 captions, speakers, loading plates, chapter names, campaign menu | OFF rows | section 2 |
| Portal 2 asset paths | copies under `assets/props/portal/` | section 2 |
