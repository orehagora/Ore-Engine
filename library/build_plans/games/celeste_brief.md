# celeste: Ore build brief (Planning phase, run celeste-91210)

> 14 Dec 2026 cleanup: the `*_research.md` files named below were removed (the Research phase no longer exists; git history keeps them), and the `work/` backups named below were moved to a local backup folder outside the repository (listed in `_moved.tsv`).

Title exactly "celeste". Names follow the matcher output (library/matching/out/celeste.json, one-character rule). Sources: R = celeste_research.md, F = celeste_fun.md (F1-F16), M = the matcher output, C0 = work/celeste/c0/ROOM_FORMAT.md plus sample_chapter.json, E = work/celeste/early/REPORT.md, MJ = library/mechanics.json. Every value not sourced is "(generated)". Tuning values live in the record and game/platformer.json, never in code (K chapter); no code comments. 60 steps a second, times in seconds with frames where a rule asks (C01.1). Room layouts, dialogue and designs are our own. The original's dialogue and layouts are not quoted or paraphrased.

Concept (N12.1 style): read a short puzzle room, hold your nerve, and come back at once when you fall. Pulls (B20.1): vertigo (pits, exposed ledges), imitation (the puppet mirrors you), competition (own best time). Audience (B17.1): patient platformer players who like retrying; a casual player finishes with 80-150 deaths because a death costs 0.7 s and nothing else. Peaks and valleys (B13.1): each chapter is teach, test, twist, rest, then a flag; every chase and boss room is followed by a calm room.

Ours versus the original (C22.1): auto-player earns every achievement; 10 chapters in 45 minutes; text with per-speaker blip instead of voice; one dash charge everywhere; a berry route is always one extra skill, never a new rule.

## 1. Scope, run length, what was cut down
| Item | Value | Source |
|---|---|---|
| Main mode | Side-view platformer: ten chapters, each a chain of single-screen rooms of 32 x 24 tiles (1 tile = 1 m) | M level, C0, Fable |
| Rooms | 60: chapter 1 has 4, chapters 2-9 have 6 each, chapter 10 has 8 | Fable |
| Human run | about 2.5 min chapter 1, about 4 min chapters 2-9, about 6 min chapter 10, plus 20 scenes (about 20 s each if read, skippable): about 45 min menu to ending | generated |
| Auto-player run | one room at most 60 s (route_limit 120), whole game about 25 min of sim time | C0 route_limit |
| Keys | move A/D, aim W/A/S/D, jump C, dash X, grab Z, pause 1, confirm E or mouse click, back Q. Left-hand set only (one hand on QWERT ASDFG ZXCVB 1-5, Shift/Alt/Ctrl) | Fable, memory player-keys |
| Players | single; no second seat, no AI partner needed | Fable |
| Ending | chapter 10 end scene, then the complete card, then MENU back to the chapter grid with all ten tiles marked done | generated |
| Save | one save file: unlocked chapters, best time, berries and deaths per chapter | Fable |

### What was cut down
| Cut | Reason |
|---|---|
| Alternate harder chapters, their key items, the end-of-chapter collectible, the optional side chapter | Fable; M "missing" lists them as cut. Mechanic `unlockables` is CUT |
| Three save slots | Fable: one save. `save-slots` is built as one slot |
| Voice acting | Fable: text plus blip. Cue new:dialogue_blip covers it |
| Second dash charge, assist options (slow, infinite dash, invincible, F16) | Fable: one charge. `difficulty` CUT, Wanted list |
| Limited light (dark rooms with lantern radius) | no code and a dark overlay would hide hazards at 640 x 480 (F: effects never hide hazards). Replaced by lantern switch + state blocks (chapter 6) |
| Fireball and ice orb hazards of "Cure" | no code; replaced by state blocks plus plain spikes, so hot and cold changes the route, not the hazards |
| Chase by a cloud wall (F13) | the matcher names two pursuers (snow beast chapter 3, puppet fight chapter 7); F13's chapters 4 and 8 are dropped, its numbers kept for Oshiko |
| Deaths plate in the HUD (F14) | the matcher HUD has two plates only (berries, clock). Deaths shown on pause and the card only |
| Peak half-gravity and corner correction (F4) | not in the record keys; C0's reach was measured without them and adding them changes every gap. Wanted |
| Dash after-image trail, dust puffs, squash (F1, F9) | kept as effects only where a hook already exists; BUILD small, no rule depends on them |
| Hair colour as dash indicator | the climber's hood hides her hair; the scarf shows the charge instead (orange = charged, pale blue = spent) |
| Wing berries, dash-count crystal variants, B-side music variants | out of scope |

## 2. Feature switch table
Owner rule: AGENTS.md "Mechanic toggles and the mechanic tree", point 7. Record path is under the game record. Proof of OFF means a `celeste: off <path>` check line: the merged record has the key false or absent, the auto-player run never fires the event, the achievement is not listed, and the capture scan finds none of the feature's strings.

### 2a. Switches in game/platformer.json and platformer.h
| Record path | What it does | Celeste | Why | OFF proof |
|---|---|---|---|---|
| platformer (object present) | walking sim body becomes a platformer body | ON | the whole game | n/a |
| platformer.jumps | air jumps (2 or 3) | OFF (1) | one ground jump only; double jump breaks every gap rule | no event /ev/double_jump in the full run; plat_double not in the achievement list |
| platformer.chain | triple-jump chain | OFF | not in the game | no /ev/triple_jump; plat_triple absent |
| platformer.wall_jump | kick off a wall (3.0 m up, 11 push) | ON | C0 measured; chapters 1-10 | n/a |
| platformer.wall_slide | slow fall pressed to a wall (2.5 m/s) | ON | P WallSlideStartMax 20 px/s | n/a |
| platformer.ledge | hang on a box edge | OFF | grip hop already hops over tops; hang would double the move | no /ev/ledge; plat_ledge absent |
| platformer.dash | aimed burst on X, 1 per air time | ON | signature move | n/a |
| platformer.dash_aim | eight directions from W A S D | ON | M mechanic dash | n/a |
| platformer.dash_freeze | 0.05 s freeze at dash start | ON | P DashBegin, F1 | n/a |
| platformer.air_dashes | dash charges (1) | ON at 1 | Fable: one charge | check `air_dashes == 1` in the record |
| platformer.refills | refill crystal gives the dash back | ON | chapter 2 on | n/a |
| platformer.dream_blocks | dash through dream blocks | ON | chapter 3 on | n/a |
| platformer.grip | Z grab, W/S climb, grip meter, hop over top | ON | M climbing, stamina | n/a |
| platformer.room_respawn | rooms, entry is the respawn point, room reset | ON | M checkpoints, instant-retry | n/a |
| platformer.room_camera | one room per screen, camera cut | ON | M room-graph | n/a |
| platformer.wind | wind zones push the body | ON | chapters 5, 8 | n/a |
| platformer.bumpers | bumpers throw the body | ON | chapters 9, 10 | n/a |
| platformer.crush | crush block slams its track | ON | chapter 6 on | n/a |
| platformer.feather | feather flight | ON | chapters 8, 10 | n/a |
| platformer.room_state | state switch and state blocks (hot and cold, lanterns) | ON | chapters 6, 9, 10 | n/a |
| platformer.glide | held glider: hold C in the air to fall at 2 m/s | ON (BUILD, new key) | chapter 7; no key exists today | n/a |
| platformer.pound | ground pound | OFF | no vertical stomp in the game | no /ev/pound; plat_pound absent |
| platformer.stomp | stomp a creature's head | OFF | enemies are never stepped on | no /ev/stomp; plat_stomp absent |
| platformer.crouch, platformer.slide | crouch and slide | OFF | no key for them in the fixed set | no /ev/slide; plat_slide absent; no crouch hitbox event |
| spring piece (platformer.spring 5.5) | spring throws up | ON | chapters 2, 5, 10 | n/a |
| platformer.run | Shift run multiplier | OFF (1.0) | one run speed; Shift ignored | `run == 1` in the record |
| platformer.hurt_knock, health bar | none exists in platformer | n/a | one-hit death | see 2b |

### 2b. Related toggles in mechanics.json and the record (walking sim, side view, first person)
| Record path | What it does | Celeste | Why | OFF proof |
|---|---|---|---|---|
| side (plane 0, cam.distance 25.73, rise 0) | locks the body to the side plane; 640 x 480 shows 32 x 24 m | ON | M side-scroller | n/a |
| first-person view / third-person / mouse-look | other camera modes | OFF | side view only | capture scan: view stays side; no `first_person` key |
| swimming / underwater | water movement | OFF | no water | no swim event; no water piece in any chapter |
| health, hit-points | HP bar and damage | OFF | one-hit death | HUD strings scan: no "HP", no heart icon; death count only through room respawn |
| lives, continues | extra lives | OFF | retry is free | no "LIVES" string; no game over screen |
| score, coins | score counter, currency | OFF | HUD shows berries and clock only | strings scan: no "SCORE", "COINS" |
| combat, weapons, projectiles base | player attacks | OFF | the climber never attacks | no attack input; contact kills use climb pieces |
| inventory, crafting | items | OFF | none | no inventory screen reachable |
| time-limit | countdown to lose | OFF | the clock counts up | no lose-on-zero action in the record |
| vehicles, mounts | none | OFF | none | none in chapter files |
| block sandbox, building | none | OFF | none | none |
| keys-and-doors (level pieces key, locked_door) | keys carried to doors | ON | chapter 4, 10 (BUILD side-view proof) | n/a |
| falling-platforms.platforms (crumble) | crumble blocks | ON | chapters 2, 4, 10 | n/a |
| collectibles.set | berries | ON | M collectibles | n/a |
| ui hud widgets: berry plate, clock plate | the HUD | ON (own two) | M hud | strings scan lists only the §9 strings |
| title-menu, level-select, level-clear, pause-menu | screens | ON (own) | M screens | donor strings scan |
| dialogue, cutscenes | portrait boxes, skippable scenes | ON | M | n/a |
| save (one slot) | best times | ON | one save | n/a |
| difficulty / assist | assist options | OFF | cut | pause menu has exactly the three entries of §9 |
| unlockables (alternate chapters) | none | OFF | cut | chapter grid has ten tiles only |
| camera-shake | shake on hard landing and crush | ON (BUILD hook) | F8, F9 | n/a |
| footsteps | step sound by surface | ON (BUILD hook) | M footsteps | n/a |
| music-ambience | per-chapter music and ambience | ON | M | n/a |
| ai second seat | second player | OFF | single player | no second seat in the record |

## 3. Mechanics of the matcher output (50 ids plus 7 level features) and their cover
Code state is from MJ "done" entries and E: PROVEN = proven in side view by climb_checks; LIB = done in the library, not proven in side view for this use; NONE = no code. Action: OK, BUILD (small, in the stitch job) or CUT.
| Mechanic | Switch or record key | Code | Action |
|---|---|---|---|
| side-scroller | side | PROVEN | OK |
| walking, ground-running, air-control | mover + platformer accel, air_accel | PROVEN | OK |
| jumping, variable-jump (cut 0.5) | mover.jump, platformer.cut | PROVEN | OK |
| coyote-time, jump-buffer | platformer.coyote, buffer | PROVEN | OK |
| wall-slide, wall-jump | platformer.wall_slide, wall_jump | PROVEN | OK |
| dash | platformer.dash, dash_aim, dash_freeze | PROVEN | OK |
| climbing, stamina | platformer.grip (+ grip_* numbers) | PROVEN | OK |
| level-based, room-graph | record "level_file" chapters, platformer.room_camera | PROVEN | OK |
| reach-goal | exit piece / flag per last room | PROVEN | OK |
| hazards, one-hit-death | hazard piece with room_respawn | PROVEN | OK |
| instant-retry, checkpoints, fall-respawn | platformer.room_respawn | PROVEN | OK. BUILD: reset berries, crumble blocks and enemies on room reset (MJ: "not reset yet") |
| power-ups (refill crystal) | platformer.refills | PROVEN | OK |
| bounce-pads | spring piece | LIB | BUILD small: prove in a chapter route (spring up 5.5 m in chapter 2 r4) |
| moving-platforms | platform piece (loop, ride, shuttle) | LIB | BUILD small: prove with a chapter route (chapter 3 r1) |
| falling-platforms | crumble piece to falling_platforms.platforms | LIB | BUILD small: side-view check plus room reset |
| new:crush-block | platformer.crush | PROVEN | OK. Simplified: fixed track, kills when it pins |
| new:dream-block | platformer.dream_blocks | PROVEN | OK |
| new:wind-gust | platformer.wind | PROVEN | OK (streaks drawn) |
| feather-flight | platformer.feather | PROVEN | OK. BUILD small: warning blink in last 0.5 s (F15); placeholder model becomes a feather |
| hot-cold-toggle | platformer.room_state | PROVEN | OK |
| new:bumper | platformer.bumpers | PROVEN | OK |
| pickups, collectibles (berries) | collectibles.set, berry piece | LIB | BUILD small: follow-trail, collect on safe ground 0.2 s, drop on death, count on plate and card (F11) |
| gliding | platformer.glide (new) + glider piece | NONE for side view | BUILD small: carried glider, hold C in air falls at 2 m/s, drops on landing or death; simple version, chapter 7 depends on it |
| enemy-flier-swoop (Seekar) | piece kind seeker (new in climb_parts) | NONE | BUILD small: tracks at 2.5 m/s, 0.6 s wind-up, charges straight at 14 m/s, stunned 3 s on a wall hit, lethal on touch |
| enemy-ai, contact-damage (Oshiko chase, Dusc Bunny) | piece kinds chaser, soot (new) | NONE | BUILD small: chaser follows a fixed speed from left; soot is a still hazard circle; both kill on touch and reset on room reset |
| bosses, boss-phases (Badelina) | piece kind boss_puppet, 3 hit-spots | NONE | BUILD small: three hit-spot crystals touched in order, orbs paused 4 s per hit, defeated after 3 |
| bullet-patterns | piece kind orb_emitter, patterns A B C | NONE | BUILD small: timed orbs along a straight line, kill on touch |
| keys-and-doors | key, locked_door pieces | LIB | BUILD small: prove in side view (key follows, door opens on touch, resets on death) |
| limited-light | none | NONE | CUT; replaced by state blocks (see §1). Wanted: dark-room overlay |
| dialogue | ui dialogue box with portrait, blip per character | LIB | BUILD small: portrait box, text typed at 40 characters a second, 5 speakers |
| cutscenes | scene list per chapter start and end, skippable with E or click | LIB | BUILD small: reuses the dialogue box, no camera moves |
| title-menu | own screen, PLAY | LIB | BUILD: own strings (§9) |
| level-select | 2 x 5 grid, preview, name, lock | LIB | BUILD small: tiles, locks until the previous chapter is done |
| level-clear | complete card TIME / BERRIES / DEATHS | LIB | BUILD small: own card text, best tag |
| high-score-stats | best time, berries, deaths per chapter | LIB | BUILD small: written at chapter done |
| timer-hud | clock plate m:ss.ss | LIB | BUILD small: counts only while a room is in play (not in scenes or pause) |
| area-names | name card for 1.5 s on a chapter's first room | LIB | BUILD small |
| camera-shake | shake 3 px on death, 2 px on landing over 3 m (F8, F9) | LIB | BUILD hook small |
| footsteps | step cue by surface (snow or stone by chapter) | LIB | BUILD hook small |
| pause-menu | key 1: RESUME, RESTART ROOM, BACK TO CHAPTERS | LIB | BUILD small |
| music-ambience | per-chapter music key and ambience | LIB | BUILD small: table in §10 and keys in §5 |
| death burst and hit stop (F3, F8) | effects on death | NONE | BUILD small: 0.1 s stop, 8 dots over 0.3 s |
| room entry grace (F10) | 0.13 s no-kill after a cut | NONE | BUILD small |
| save-slots | one slot only | LIB | BUILD (one slot), three slots CUT |
| difficulty (assist) | none | LIB | CUT; Wanted: assist rows (F16) |
| unlockables | none | LIB | CUT; Wanted: harder alternate chapters |
Totals for this table: BUILD 27 (25 rows plus the room-reset of berries, crumble blocks and enemies, and the feather warning blink, both inside OK rows), CUT 3 rows (limited-light, difficulty, unlockables) plus the three-slot half of save-slots. Every other row is OK with no change.

Section map to the assignment's numbering: 1 = 1, 2 = 2 and 3 (mechanics), numbers = 4, chapters = 5, rooms = 6, sheet prompts = 7, cast and scenes = 8, screens = 9, sound = 10, assets = 11, achievements = 12, acceptance checks = 13, not-allowed = 14.

## 4. Numbers table
Units: metres and seconds, 8 px of the original = 1 m. Where C0's measured number differs from the original's conversion, C0's is kept for layout (stated in the note). Record names are the keys of game/platformer.json.
| Value | Number | Source and note |
|---|---|---|
| Run speed | 11.25 m/s (mover.speed) | P MaxRun 90 px/s; C0 same |
| Run acceleration | 125 m/s2 (mover.accel) | P RunAccel 1000 px/s2; C0 same |
| Ground friction | 120 m/s2 (stops in 0.09 s) | generated, F5 (stop in about 5 frames). C0 measured with 50; reach is measured at full run so layout is unaffected |
| Air accel / air friction | 80 / 32 | C0 sample; P AirMult 0.65 gives 81 |
| Jump height | 3.25 m (mover.jump) | C0 measured; P derived differs (not used) |
| Gravity | 60 m/s2, fall x1.4, max fall 20 m/s | C0 sample; P max fall 160 px/s |
| Jump cut when C released | 0.5 | C0 sample (F5 says 0.4; C0 kept) |
| Coyote | 0.10 s | P JumpGraceTime 0.1 |
| Jump buffer | 0.08 s | generated, F4 (R: Unknown) |
| Wall slide max | 2.5 m/s | P 20 px/s |
| Wall jump | 3.0 m up, push 11 m/s, grace 0.1 s; one kick reaches 6.56 m out | C0 measured; P wall jump 16.25 m/s out is higher, not used |
| Dash | 30 m/s for 0.15 s, wait 0.2 s, keep 0.67 of the speed after | P DashSpeed 240 px/s, DashTime, DashCooldown, EndDashSpeed 160/240 |
| Dash freeze | 0.05 s | P DashBegin |
| Dash charges | 1; refilled on ground, crystal, bumper, room entry | P, L; Fable |
| Reach (C0 measured, binding) | plain jump 3.25 m high, 6.94 m across at full run; jump then dash ahead 12.36 m; jump then dash up 11.45 m; one wall jump 3.0 m up, 6.56 m out; climb from floor on full grip 6.25 m | C0 reach table |
| Tracer rules (binding) | plain jump gap at most 6 tiles; jump and dash gap at most 11; climb at most 5 tiles; step up at most 3 without a dash | C0 |
| Extra move limits (generated) | spring rises 5.5 m (step up at most 5 with a spring); wall-jump shaft width at most 6, each kick gains 3 (a shaft of height h needs ceil(h/3) kicks); crystal chain: each hop at most 11, total at most 22; feather leg at most 14 (7 m/s x 2.5 s = 17.5 minus margin); glider leg at most 11 measured edge to edge; wind-assisted jump gap at most 8; bumper hop gap at most 9 with the bumper between two ledges each at most 5 away; dream block crossing at most 10 from edge to edge | generated, inside the C0 rule class (jump and dash at most 11) except feather |
| Grip | max 110; holding drains 10 a second (11 s); climbing up drains 100 a second (1.1 s, 6.2 m at 5.6 m/s); climb jump costs 27.5; warning under 20; climb down 10 m/s; top hop 0.4 m, push 3 | C0 sample. P climbing up costs 45.45 a second (2.4 s); C0's 100 is kept so the 5-tile rule holds. F6 asks 2.5 s: not used. Refill on ground and on room entry |
| Spring | 5.5 m rise | generated (P bounce speed gives only 2.5 m, too small to matter) |
| Bumper | throws 12 m/s from its centre, restores the dash | MJ default; P launch 35 m/s too high |
| Wind | push 5 m/s sideways; updraft 7 m/s over 4 tiles wide | generated; P wall distance 3 px unused |
| Refill crystal | back after 2.5 s, dull clink and stays when the dash is available | generated, F7 (R recalled) |
| Feather | speed 7 m/s, 2.5 s, back after 3 s, blink in last 0.5 s, 4-frame flash and dash restored at end | F15 generated; P duration 2 s |
| Crush block (Kevir) | 2 x 2 tiles, slams its track at 14 m/s, waits 1.0 s, returns at 3 m/s, kills when it pins | generated; R: Unknown |
| Crumble block | falls 0.3 s after being stood on, returns after 2.0 s | generated |
| Moving platform | 4 m/s, waits 0.5 s at each end, shuttle or ride | generated |
| Dream block | passes only during a dash, carried straight at 30 m/s, dash restored on exit, a wall or no dash inside kills | MJ; P DreamDashSpeed 240 px/s |
| Death | hit stop 0.1 s, 8 dots over 0.3 s, back at room entry after respawn_wait 0.3 s: control at 0.7 s; shake 3 px | F3, F8 generated (R: Unknown, recalled 0.6 s) |
| Room entry grace | 0.13 s without death | F10 generated |
| Camera cut | cut_speed 140 m/s (about 0.23 s), climber keeps speed and dash state | C0; F10 asked a hard cut, C0's 0.23 s slide kept |
| Berry | follows the climber; collected after 0.2 s standing on safe ground (not a crumble block or moving platform); lost on death and returns with a shimmer | F11 generated |
| Seekar (eye watcher) | tracks 2.5 m/s, wind-up 0.6 s, charge 14 m/s straight, stunned 3 s when it hits a wall, kills on touch, body 1 m wide | generated |
| Oshiko (snow beast) chase | enters from the left edge 1.5 s after the room starts, 3.0 m/s rising to 4.5 m/s over 20 s of chase, restarts 6 tiles behind the room start on a death, stops at the flag, kills on touch | generated; F13 shape |
| Badelina (puppet) orbs | pattern A: ring of 4 orbs at 6 m/s every 3 s; B: row sweep of 5 orbs at 5 m/s every 4 s; C: fan of 3 aimed orbs at 7 m/s every 2.5 s; 3 hits; each hit pauses orbs 4 s; speed x1, x1.25, x1.5 per hit | generated |
| Dusc Bunny | still, radius 0.4 m, bobs 0.2 m, kills on touch | generated |
| Wipe between screens | 0.35 s | generated (D17.1: quick) |
| Area name card | 1.5 s at lower third | F10 (90 frames) |
| Chapter timer | m:ss.ss, runs only while a room is in play | generated |

## 5. Chapter table
Names, themes, floors, walls and trims, and skies are from the matcher output. Music key and tile icon are generated (I04.3: music fits the feeling; I01.1 tempo 90 BPM calm, 140 BPM chase).
| # | Name | Theme | Introduces | Reuses | Hazards | Chase or boss | Floor / wall / trim texture | Sky | Music key | Tile |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | Prologua | frozen trail below the peak | run, variable jump, grab and climb, wall jump | none | pit under the bridge | none | packed snow with ice patches / grey rock strata / wooden plank edging and rope | pale blue winter morning | C major | snow slope with a post |
| 2 | Forsaken Citi | ruined tram depot under snow | dash (eight ways), spikes, spring, crumble block, refill crystal | grab, wall jump | spikes, pits | none | cracked concrete with snow drifts / rusted girders and brick / frosted steel rails | grey overcast, dim sun | D minor | tram arch |
| 3 | Old Sitr | derelict mine camp at dusk | dream block, moving platform | dash, crystal, spikes | ceiling spikes, pits | Oshiko chase, rooms 5 and 6 | dark timber over gravel / shored earth with timber props / iron brackets and chain | orange dusk to indigo | A minor | tunnel mouth |
| 4 | Celestial Resorc | abandoned alpine lodge interior | keys and doors, Dusc Bunny soot | spring, crumble, wall jump, crystal | soot, spikes, pits | none | worn carpet over boards / faded striped wallpaper / brass rails and skirting | grey-violet evening | F major | key |
| 5 | Golden Rudge | windy ridge at sunset | wind and updraft | spring, moving platform, crystal | spikes, pits over cloud | none | sun-warmed pale stone slabs / ochre cliff layers / knotted prayer-cord | amber sunset | G major | flag on a ridge |
| 6 | Mirror Tempte | dark cave shrine with lanterns | crush block (Kevir), Seekar, lantern switch (state blocks) | dash, wall jump, crystal | Seekar, crush pin, spikes, pits | none | polished black stone / carved basalt glyph rows / inlaid glass and bronze | near-black ceiling, cold sparks | E minor | lantern |
| 7 | Reflectiom | glowing crystal cavern | glider, orb patterns | crystal, dash, wall jump | orbs, spikes, pits | Badelina fight, rooms 5 and 6 | faceted dark crystal slabs / translucent violet prisms / glowing cyan veins | teal and magenta glow | B minor | prism |
| 8 | Summat | high exposed rock spires | feather chains | wind, moving platform, crystal | spikes, pits, wind | none | grey granite shelves with snow dust / steep cliff with ice streaks / frozen rope and piton rings | blue-black with bright stars | D major | spire |
| 9 | Cure | split hot and cold cavern | hot and cold toggle, bumper chains | state switch, crystal, spikes | spikes, pits | none | red basalt and blue ice slabs / split red and blue rock / orange seams and frost | dark ceiling, orange and blue bands | C minor | split red and blue |
| 10 | Farewelt | floating ruins in dawn sky | nothing new, every move together | all | spikes, pits, crumble, soot, wind | none | weathered pale marble slabs / broken columns and arches / glowing white edge lines | peach and lavender dawn | E major | stair of islands |

## 6. Room list
Format: id; position n/N; in -> out (edge you enter by -> edge you leave by; `down` means you come from below, so the previous room left by `up`); role (teach, test, twist, rest); the one idea; pieces with counts; berry; gaps on the main route as `edge-to-edge tiles / height change / move`. Moves: J jump, J+D jump then dash, D-up dash up, WJ wall jump (3.0 m each), CL climb, CC crystal chain, SP spring, DB dream block, FE feather, GL glider, WA wind assist, BU bumper hop, MP moving platform ride, CRU walk over crumble blocks. All gaps sit inside the tracer rules of §4. A start y of 0 keeps every room at y >= 0 (chains that go up and down are laid out with the first room at y 0 and each `down` entry at +24). Every chapter's last room holds the flag. The loader adds the last step to the next entry. Pieces abbreviations: sp spike patches, cr refill crystals, spr springs, cru crumble blocks, mp moving platforms, db dream blocks, wz wind zones, bu bumpers, cb crush blocks, fe feathers, ss/sb state switches and blocks, ky key, dr locked door, sb soot, se Seekar, orb orb emitters, gl glider.
Teach before test (B02.3, C02.3): each new mechanic first appears in a room with a floor under the gap (no death) or only a minor spike.

### Chapter 1: Prologua (4 rooms, start y 0, rooms r1 r2 r3 left to right, r4 above r3)
| id | n/N | in -> out | role | idea | pieces | berry | gaps |
|---|---|---|---|---|---|---|---|
| c01_r1 | 1/4 | start -> right | teach | run and jump a ditch with a floor | post x2, boulder x1 | none | g1 3/0/J; g2 4/+1/J; g3 5/0/J (all over a 2-deep ditch with a floor) |
| c01_r2 | 2/4 | left -> right | teach | tap versus held jump, then the sagging plank bridge | bridge x1, pit | none | g1 2/+2/J tap; g2 3/+3/J held; g3 6/0/J plank gap over the pit |
| c01_r3 | 3/4 | left -> up | teach | grab Z and climb a 4-tile wall | wall, post | B1: a second ledge 5 up on the far wall, reached by a climb plus one wall kick; harder because the grip shows its low flash on the way | g1 wall 4/+4/CL; g2 3/0/J |
| c01_r4 | 4/4 | down -> flag | test | wall-jump a 5-wide shaft to the flag ledge | flag x1 | none | g1 shaft 5 wide, rise 6/WJ x2; g2 4/0/J to the flag |

### Chapter 2: Forsaken Citi (6 rooms, start y 0, ups only)
| id | n/N | in -> out | role | idea | pieces | berry | gaps |
|---|---|---|---|---|---|---|---|
| c02_r1 | 1/6 | start -> right | teach | spikes in the floor: jump over them, restart is quick | sp x2 (4 and 5 wide), lamp | none | g1 4/0/J over spikes; g2 5/0/J over spikes |
| c02_r2 | 2/6 | left -> up | teach | the dash in a room with a floor below | none | none | g1 8/0/J+D; g2 2/+5/D-up to the exit ledge |
| c02_r3 | 3/6 | down -> right | test | the same dash over real pits and spikes | sp x2, pit | B2: an alcove 6 across and 5 up, reached by a diagonal dash from the far ledge; a spike row on its underside makes a short dash fatal | g1 9/0/J+D; g2 6/+2/J; g3 10/0/J+D |
| c02_r4 | 4/6 | left -> right | teach | spring and crumble blocks, floor below | spr x2, cru x6 | none | g1 0/+5/SP; g2 5/0/CRU; g3 6/-2/J |
| c02_r5 | 5/6 | left -> up | teach | first refill crystal, floor below | cr x2, sp x1 | none | g1 7/0/J+D to a crystal; g2 7/+1/J+D from the crystal (chain 14); g3 wall 4/+4/CL |
| c02_r6 | 6/6 | down -> flag | twist | a tall shaft with spikes on one wall, then the roof | cr x1, sp x4, cru x2, flag | none | g1 shaft 6 wide, rise 9/WJ x3; g2 9/+2/J+D to the roof flag |

### Chapter 3: Old Sitr (6 rooms, start y 0; r2 up, r4 down: r3 at y 24, r5 at y 0)
| id | n/N | in -> out | role | idea | pieces | berry | gaps |
|---|---|---|---|---|---|---|---|
| c03_r1 | 1/6 | start -> right | teach | ride the ore-cart platform over a floor-safe dip | mp x1 (shuttle 8), sp ceiling x3 | none | g1 8/0/MP; g2 4/+2/J |
| c03_r2 | 2/6 | left -> up | teach | the dream block in a room with a floor | db x1 (6 x 3) | none | g1 6/0/DB; g2 3/+3/J |
| c03_r3 | 3/6 | down -> right | test | dream blocks over a pit | db x2, sp x2 | B3: a dream block rising 7 up and 4 across to an alcove, crossed by a diagonal dash with spikes on its rim | g1 9/0/DB; g2 4/0/J; g3 7/+4/DB |
| c03_r4 | 4/6 | left -> down | twist | the dash goes back after leaving a dream block, use the crystal after it | db x1, cr x1, mp x1, sp ceiling x3 | none | g1 7/0/DB; g2 8/0/J+D via the crystal; g3 6/0/J; exit through a floor hatch |
| c03_r5 | 5/6 | up -> right | test | chase starts: Oshiko follows, keep moving | sp x3, cru x2, chaser | none | g1 4/0/J; g2 5/0/J; g3 3/+2/J; g4 5/0/J |
| c03_r6 | 6/6 | left -> flag | test | chase in the narrowing tunnel to the flag, a calm room follows in chapter 4 | sp ceiling x5, chaser, flag | none | g1 4/+3/J; g2 6/0/J; g3 3/+2/J; g4 5/0/J to the flag |

### Chapter 4: Celestial Resorc (6 rooms, start y 0, ups only)
| id | n/N | in -> out | role | idea | pieces | berry | gaps |
|---|---|---|---|---|---|---|---|
| c04_r1 | 1/6 | start -> right | teach | a key on a shelf opens the door at the exit | ky x1, dr x1 | none | g1 5/+2/J to the key shelf; g2 3/0/J to the door |
| c04_r2 | 2/6 | left -> up | teach | the soot ball hovers; pass with 2 tiles clear | sb x3 | none | g1 5/0/J over the soot; g2 wall 4/+4/CL |
| c04_r3 | 3/6 | down -> right | test | spring to the balcony, key, door, dash across | spr x1, ky x1, dr x1, sb x2 | B4: a ledge behind a soot cluster at the chandelier, reached by SP then dash up; one touch kills | g1 0/+5/SP; g2 9/0/J+D; g3 4/-2/J |
| c04_r4 | 4/6 | left -> up | twist | laundry shaft with soot on one wall | sb x2, cru x3 | none | g1 shaft 5 wide, rise 9/WJ x3; g2 4/+1/J |
| c04_r5 | 5/6 | down -> up | test | the ballroom: collapsing balcony and a crystal chain | cru x8, sb x3, cr x2, ky x1, dr x1 | none | g1 6/0/CRU; g2 13/0/CC (7 + 6); g3 4/+3/J |
| c04_r6 | 6/6 | down -> flag | rest | calm climb to the roof | sb x1, flag | none | g1 5/+2/J; g2 3/+3/J; g3 4/0/J |

### Chapter 5: Golden Rudge (6 rooms, start y 0, ups only)
| id | n/N | in -> out | role | idea | pieces | berry | gaps |
|---|---|---|---|---|---|---|---|
| c05_r1 | 1/6 | start -> right | teach | a tailwind lengthens the jump (floor below) | wz x2 | none | g1 8/0/WA; g2 4/+2/J |
| c05_r2 | 2/6 | left -> right | teach | an updraft lifts you onto a high ledge | wz x1 (up) | none | g1 step +6/WA updraft; g2 5/0/J |
| c05_r3 | 3/6 | left -> up | test | springs and a moving block over cloud | spr x2, mp x2, wz x1 | B5: ride a moving block out into a crosswind, land on a pillar tip; dash too early drops you | g1 0/+5/SP; g2 9/0/MP; g3 4/+3/J |
| c05_r4 | 4/6 | down -> right | rest | the hollow: no hazards, a quiet room (Thea scene spot) | none | none | g1 5/0/J; g2 4/+2/J |
| c05_r5 | 5/6 | left -> right | twist | a headwind: dash pushes through it | wz x3 (against), cr x1, sp pits | none | g1 10/0/J+D; g2 6/+3/J; g3 7/0/J+D via the crystal |
| c05_r6 | 6/6 | left -> flag | test | steep final run to the flag line | spr x2, mp x1, wz x2, sp x3, cr x2, flag | none | g1 0/+5/SP; g2 12/0/CC (6 + 6); g3 8/0/MP; g4 4/+2/J |

### Chapter 6: Mirror Tempte (6 rooms, start y 0; r2 up, r4 down)
| id | n/N | in -> out | role | idea | pieces | berry | gaps |
|---|---|---|---|---|---|---|---|
| c06_r1 | 1/6 | start -> right | teach | a lantern switch makes a bridge of state blocks | ss x1, sb x6 | none | g1 4/0/J; g2 6/0/J across the lit blocks |
| c06_r2 | 2/6 | left -> up | teach | the stone block slams and carries you across (floor below) | cb x1 | none | g1 8/0/MP-ride on the block; g2 3/+3/J |
| c06_r3 | 3/6 | down -> right | teach | the eye watcher charges and stuns itself on a wall | se x1 | none | g1 5/0/J; g2 6/0/J |
| c06_r4 | 4/6 | left -> down | test | watcher plus a lantern bridge | se x1, ss x1, sb x8, sp pit | B6: stand in the slam line between two slams of a second block to reach a ledge | g1 7/0/J+D; g2 5/+2/J; g3 4/-3/J |
| c06_r5 | 5/6 | up -> right | test | stone blocks and a dash past them | cb x2, cr x1, sp x4 | none | g1 10/0/J+D; g2 5/+3/J |
| c06_r6 | 6/6 | left -> flag | twist | timed shaft between two slamming blocks | cb x2, se x1, ss x1, flag | none | g1 shaft 4 wide, rise 9/WJ x3; g2 5/+2/J to the flag |

### Chapter 7: Reflectiom (6 rooms, start y 0, ups only)
| id | n/N | in -> out | role | idea | pieces | berry | gaps |
|---|---|---|---|---|---|---|---|
| c07_r1 | 1/6 | start -> right | teach | pick up the glider and float over a gap (floor 4 below) | gl x1, shard platforms | none | g1 10/0/GL |
| c07_r2 | 2/6 | left -> up | test | glider over a pit | gl x1, sp x3, cr x1 | B7: glide 11 across a pit, then regrab a crystal to climb to a ledge; a miss falls onto spikes | g1 11/-3/GL; g2 4/+3/J |
| c07_r3 | 3/6 | down -> right | teach | orb pattern A, slow and readable | orb x2 (A) | none | g1 6/0/J; g2 7/0/J+D |
| c07_r4 | 4/6 | left -> right | test | pattern B sweep and crystals | orb x2 (B), cr x2 | none | g1 9/0/J+D; g2 5/+2/J |
| c07_r5 | 5/6 | left -> right | twist | boss stage 1 and 2: touch hit-spots 1 and 2 while orbs run | boss x1, hit-spot crystals x2, orb x3 (A, C) | none | g1 5/+2/J; g2 6/0/J; g3 5/+3/J |
| c07_r6 | 6/6 | left -> flag | test | boss stage 3 (hit-spot 3, pattern B at x1.5), then up the straight shaft | boss, hit-spot x1, orb x2 (B, C), flag | none | g1 5/+2/J; g2 shaft 5 wide, rise 9/WJ x3 |

### Chapter 8: Summat (6 rooms, start y 0, ups only)
| id | n/N | in -> out | role | idea | pieces | berry | gaps |
|---|---|---|---|---|---|---|---|
| c08_r1 | 1/6 | start -> up | teach | feather flight over a gap with a floor | fe x1 | none | g1 12/0/FE; g2 wall 4/+4/CL |
| c08_r2 | 2/6 | down -> right | test | two feathers over spikes | fe x2, sp x4 | B8: a diagonal feather flight 8 across and 6 up to a hanging shelf, steered by W and D | g1 12/0/FE; g2 11/-2/FE; g3 4/+2/J |
| c08_r3 | 3/6 | left -> up | test | wind on a narrow spire tip | wz x2, sp x3 | none | g1 6/0/WA; g2 5/+3/J |
| c08_r4 | 4/6 | down -> right | twist | hovering stones and a crystal chain | mp x3, cr x2 | none | g1 8/0/MP; g2 14/0/CC (7 + 7); g3 4/+2/J |
| c08_r5 | 5/6 | left -> up | test | spike corridor flown through | fe x2, sp x8 | none | g1 13/0/FE; g2 3/+3/J |
| c08_r6 | 6/6 | down -> flag | rest | the bare tip: one climb, one jump, the flag | flag | none | g1 wall 5/+5/CL; g2 6/0/J to the flag |

### Chapter 9: Cure (6 rooms, start y 0; r2 up, r4 down)
| id | n/N | in -> out | role | idea | pieces | berry | gaps |
|---|---|---|---|---|---|---|---|
| c09_r1 | 1/6 | start -> right | teach | the switch flips red and blue blocks | ss x1, sb x6 | none | g1 5/0/J; g2 6/0/J across the active blocks |
| c09_r2 | 2/6 | left -> up | teach | a bumper hop (floor below) | bu x2 | none | g1 8/0/BU; g2 4/+3/J |
| c09_r3 | 3/6 | down -> right | test | switch plus bumper over a pit | ss x1, sb x8, bu x1, sp x2 | B9: reach the switch twice in one jump arc so both block sets are touched | g1 9/0/BU; g2 6/+2/J; g3 7/0/J+D |
| c09_r4 | 4/6 | left -> down | twist | state-gated ground with two switches | ss x2, sb x10, sp x3 | none | g1 5/0/J; g2 6/+2/J; g3 4/-3/J |
| c09_r5 | 5/6 | up -> right | test | a bumper chain and one crystal | bu x3, cr x1, sp x4 | none | g1 8/0/BU; g2 9/0/BU; g3 6/+1/J |
| c09_r6 | 6/6 | left -> flag | test | three heights in one room, the bright vent as flag | ss x2, sb x12, bu x2, sp x5, flag | none | g1 4/+3/J; g2 7/0/J+D; g3 9/+2/BU; g4 5/0/J |

### Chapter 10: Farewelt (8 rooms, start y 0; r2 up, r4 down, r6 up: r3 y 24, r5 y 0, r7 y 24)
| id | n/N | in -> out | role | idea | pieces | berry | gaps |
|---|---|---|---|---|---|---|---|
| c10_r1 | 1/8 | start -> right | rest | island steps that recall jump, dash and climb | cr x1, sp x2 | none | g1 5/0/J; g2 9/0/J+D; g3 wall 4/+4/CL |
| c10_r2 | 2/8 | left -> up | test | crystal chain then a wall climb | cr x2, sp x3 | none | g1 14/0/CC; g2 wall 5/+5/CL |
| c10_r3 | 3/8 | down -> right | test | spring, moving platform and crumble blocks together | spr x2, mp x1, cru x5, sp x3 | B10a: from the platform, a spring to a high crumble ledge you must leave at once | g1 0/+5/SP; g2 8/0/MP; g3 5/0/CRU; g4 4/+3/J |
| c10_r4 | 4/8 | left -> down | rest | a calm island: no hazards, a rest | none | none | g1 6/0/J; g2 4/-3/J; exit through a hatch |
| c10_r5 | 5/8 | up -> right | twist | dream block then crystal then spikes | db x2, cr x1, sp x4, sb x1 | none | g1 8/0/DB; g2 9/0/J+D; g3 6/+2/J |
| c10_r6 | 6/8 | left -> up | test | wind and a feather past the arch | wz x2, fe x1, sp x3 | B10b: a feather loop against the wind to an island in the next sky; the feather ends 1 tile short unless the climber dashes at the end | g1 8/0/WA; g2 13/+2/FE; g3 wall 4/+4/CL |
| c10_r7 | 7/8 | down -> right | test | bumpers and state blocks stacked on three heights | bu x3, ss x2, sb x8, sp x4, cr x1 | none | g1 9/0/BU; g2 6/+2/J; g3 10/0/J+D; g4 4/+3/J |
| c10_r8 | 8/8 | left -> flag | twist | the final stair of islands going up and right | cr x2, spr x1, mp x1, cru x3, sb x1, flag | none | g1 0/+5/SP; g2 11/0/J+D; g3 shaft 6 wide, rise 9/WJ x3; g4 8/0/MP; g5 5/+2/J to the flag |

Berry total: 11 (one in each of chapters 1-9, two in chapter 10). Card shows "n of m" with m = 1, 1, 1, 1, 1, 1, 1, 1, 1, 2.

## 7. Sheet prompts (layout sheets for the tracers)
Each prompt = BASE + its chapter line, under 180 words. BASE: "Flat side-on blueprint, a plan of one chapter drawn as a grid of rooms, each room 32 by 24 cells, rooms joined in the stated order, solid ground as filled shapes with smooth outlines, pieces as small labelled symbols with a legend (spike, crystal, spring, crumble block, moving platform, dream block, wind, bumper, crush block, feather, key, door, switch, flag, berry), entry and exit arrows on the room edges, no characters, no text except room numbers and the legend, our own layout, pale background, clean thick lines."
| Chapter | Chapter line |
|---|---|
| 1 Prologua | "Four rooms: rooms 1, 2, 3 in a row left to right, room 4 above room 3. Snow trail with a ditch, a sagging plank bridge over a pit, a 4-tall wall, then a 5-wide wall-kick shaft ending in a flag." |
| 2 Forsaken Citi | "Six rooms: 1, 2 side by side, 3 above 2, 4 right of 3, 5 right of 4, 6 above 5. Concrete ledges, spike patches, springs, crumble rows, crystals, a tall girder shaft to a roof flag." |
| 3 Old Sitr | "Six rooms: 1, 2 side by side, 3 above 2, 4 right of 3, 5 below 4, 6 right of 5. Tunnels with ceiling spikes, a moving platform, dream blocks over pits, a narrowing end tunnel with a flag." |
| 4 Celestial Resorc | "Six rooms climbing a lodge: 1 and 2 side by side, 3 above 2, 4 right of 3, 5 above 4, 6 above 5. Keys and doors, soot balls, crumble balcony, crystal chain, roof flag at the top." |
| 5 Golden Rudge | "Six rooms: 1 and 2 side by side, 3 right of 2, 4 above 3 (empty hollow), 5 right of 4, 6 right of 5. Terraced ledges, wind arrows, springs, moving blocks, flag at top right." |
| 6 Mirror Tempte | "Six rooms: 1, 2 in a row, 3 above 2, 4 right of 3, 5 below 4, 6 right of 5. Lantern bridges, two large crush blocks with slam arrows, eye-watcher marks, a timed shaft with a flag." |
| 7 Reflectiom | "Six rooms: 1, 2 in a row, 3 above 2, 4 right of 3, 5 right of 4 (round arena), 6 right of 5 with a straight shaft. Floating shards, glider marks, orb arrows, three hit spots." |
| 8 Summat | "Six rooms climbing spires: 1 and 2 stacked right, 3 above, 4 right, 5 above 4, 6 above 5. Feather marks, wind arrows, hovering stones, spike corridor, a narrow top tip with a flag." |
| 9 Cure | "Six rooms: 1, 2, 3 up and right, 4 below 3, 5 right of 4, 6 right of 5. Each room split into red and blue halves, switches, round bumpers, three stacked heights, a vent flag top right." |
| 10 Farewelt | "Eight rooms as a stair of floating islands going up and right with two drops: rooms 1, 2, 3, 4, then 5 below 4, 6, 7, 8. Every piece type appears once in the legend, a final flag on the last island." |

## 8. Cast and scenes
Speakers have a tone: warm and plain. The player can skip any scene (E or click, or Q). Lines under 60 characters. Portraits: 5 characters plus 3 climber moods (smile, worried, tired) = 8 (generated).
### Cast and behaviour
| Name | Role | Appears | Behaviour |
|---|---|---|---|
| Madelyne | the climber, the player | all chapters | one-hit death, 0.7 s retry, grip, dash, one charge (§4). Scarf shows the dash |
| Grunny | goat guide | scenes in chapters 1, 3, 5, 8, 10 | standing prop at room edge; speaks in scenes, never chases |
| Thea | courier robot | scenes in chapters 2, 4, 6, 9 | standing prop; blip pitch high |
| Oshiko | snow beast | chapter 3 rooms 5-6, scenes in chapter 3 | chase of §4: 3.0 rising to 4.5 m/s, delay 1.5 s, kills on touch, stops at the flag |
| Badelina | clockwork puppet | chapter 7 scenes and rooms 5-6 | mirrors the climber's moves in the arena; fires patterns A, B, C; three hit-spot crystals; after the third hit the orbs stop and the way opens |
| Seekar | eye watcher | chapter 6 rooms 3-6 | numbers in §4; stunned 3 s on a wall hit; in chapter 10 none |
| Kevir | stone block | chapter 6 rooms 2, 4, 5, 6 | slam numbers in §4; also usable as a floor between slams |
| Dusc Bunny | soot ball | chapter 4 rooms 2-6, chapter 10 room 5 | still, kills on touch, never moves |
Voice (I06.1): none; one blip per speaker, pitch fixed: Madelyne mid, Grunny low, Thea high, Oshiko very low, Badelina double blip.
### Scene list (generated dialogue)
| Scene | Portrait speakers | Lines (speaker: line) |
|---|---|---|
| ch1 start | Grunny, Madelyne | Grunny: The trail begins at the post. / Madelyne: I carry an ember tin for the peak lamp. / Grunny: Then step softly on the boards. |
| ch1 end | Madelyne (smile), Grunny | Madelyne: The wall was taller than it looked. / Grunny: Your hands remember more than you do. |
| ch2 start | Thea, Madelyne | Thea: Tram sheds ahead, all of them buried. / Madelyne: Then I will go over the roofs. / Thea: Press X in the air and see. |
| ch2 end | Thea, Madelyne (smile) | Thea: You flew past my lens! Do it again. / Madelyne: Later. The hill is calling. |
| ch3 start | Grunny, Madelyne (worried) | Grunny: Old mine camp. Something sleeps below. / Madelyne: I will tiptoe. / Grunny: Do not stop for the lamps. |
| ch3 end | Oshiko, Madelyne (tired) | Oshiko: Hrrm. The tunnel is mine. / Madelyne: I am only passing through. / Oshiko: Hrrm. Then pass. |
| ch4 start | Thea, Madelyne | Thea: The lodge keeps its doors locked. / Madelyne: Keys hide in odd places. / Thea: Mind the soot. It sulks. |
| ch4 end | Thea, Madelyne (smile) | Thea: You found every key! / Madelyne: The roof is the last one. |
| ch5 start | Grunny, Madelyne | Grunny: The ridge breathes sideways today. / Madelyne: Wind I can lean on. / Grunny: Lean, but hold the ground first. |
| ch5 end | Grunny, Madelyne (tired) | Grunny: The hollow is warm for a while. / Madelyne: Just one breath, then onward. |
| ch6 start | Thea, Madelyne (worried) | Thea: Lanterns lead the way here. / Madelyne: And the eyes? / Thea: They watch, then they rush. |
| ch6 end | Thea, Madelyne | Thea: The shrine sleeps again. / Madelyne: Something below hums my song. |
| ch7 start | Badelina, Madelyne (worried) | Badelina: I copy what you do. / Madelyne: Then copy this: stay still. / Badelina: I cannot. The wheels run. |
| ch7 end | Badelina, Madelyne (smile) | Badelina: A wheel stopped. It feels light. / Madelyne: Walk beside me, then. / Badelina: I will follow, gently. |
| ch8 start | Grunny, Madelyne | Grunny: Thin air from here. Take small breaths. / Madelyne: The feathers will help. |
| ch8 end | Grunny, Madelyne (tired) | Grunny: The tip is bare and cold. / Madelyne: The lamp is just beyond it. |
| ch9 start | Thea, Madelyne | Thea: Half the cave burns, half the cave freezes. / Madelyne: Then I will switch sides. |
| ch9 end | Thea, Madelyne | Thea: One last stair of old stone. / Madelyne: And the sky is already pink. |
| ch10 start | Grunny, Madelyne (smile) | Grunny: Floating stones, my favourite kind. / Madelyne: Say it again when we land. |
| ch10 end (the ending) | Madelyne (smile), Thea, Grunny, Badelina | Madelyne: The lamp is lit. / Thea: I got it on camera! / Grunny: Rest now. / Badelina: I can see for miles. |

## 9. Screens and HUD binding (640 x 480; font fits checked at that size, J02.2, J02.4)
Style from M: dark navy backdrop with faint falling snow, 3 px pale-pink frame with a one-step bevel, off-white pixel lettering, soft pink highlights, flat shapes. Pixel font at 2x scale (16 px glyphs): title 48 px, buttons 24 px, chapter names and HUD 16 px, dialogue 14 px at most 38 characters a line, three lines per box.
| Screen | Box | Shows | Exact strings | Keys |
|---|---|---|---|---|
| Menu | title box (centre top) | the title | CELESTE | none |
| Menu | button (centre) | the only choice | PLAY | E or click confirms; W/S nothing to move |
| Chapter select | stage grid (left, 10 tiles, 2 x 5) | chapter number on each tile, tile icon (§5), a lock on unfinished later ones, a tick on finished | 1 to 10 as numerals | A/D and W/S move, E or click opens, Q back to the menu |
| Chapter select | stage preview (top right) | a live picture of the chapter's first room | none | none |
| Chapter select | stage name (bottom right) | the highlighted chapter's name; best time under it if finished | Prologua, Forsaken Citi, Old Sitr, Celestial Resorc, Golden Rudge, Mirror Tempte, Reflectiom, Summat, Cure, Farewelt; best as m:ss.ss | none |
| HUD | currency plate (top left) | a berry icon and the count of this chapter | `n` (digits only, e.g. 0 then 1), no label | none |
| HUD | timer plate (top right) | chapter clock | m:ss.ss (e.g. 0:00.00) | none |
| HUD | grip ring near the climber | an arc around the body, flashes under 20 percent (20 of 110) | none | none |
| HUD | area name card | lower third for 1.5 s on a chapter's first room | the chapter name | none |
| Scene | dialogue box (lower third) and portrait (left of box) | speaker name, text typed at 40 characters a second | the scene text (§8) | E or click skips the type then moves on; Q skips the whole scene |
| Pause | small panel over the room | three entries | RESUME, RESTART ROOM, BACK TO CHAPTERS; below them `Deaths n` | key 1 opens and closes; W/S move, E or click confirms, Q resumes |
| Chapter complete | banner (top) | chapter name and "complete" | the chapter name then COMPLETE | none |
| Chapter complete | result plate (middle) | three rows, a gold BEST tag beside a row that beat the stored best | TIME m:ss.ss / BERRIES n of m / DEATHS n | none |
| Chapter complete | button (bottom) | return to the chapter grid | MENU | E or click after 1.0 s; the card never needs reading |
Transitions (D17.1): wipe of 0.35 s (generated) between menu, chapter select, and a chapter; a room is a camera cut of 0.23 s with no black frame; death never uses a wipe. Scenes fade in 0.2 s. No loading screen is shown (every chapter loads under 1 s).

## 10. Sound binding
The output lists 29 cues (the count asked for was 30; the file has 29). Events are the Plat events of platformer.h where they exist (`/ev/<name>`) and new events (marked new) that the stitch job adds as hooks. Per chapter: bgm_area keeps the pad at 90 BPM in the chapter's key (§5); ambience_area uses the chapter's ambience prompt.
| Cue | Event that fires it | Notes |
|---|---|---|
| bgm_menu | menu or chapter select opens | loop, stops when a chapter starts |
| bgm_area | chapter start | per-chapter key; the area name card appears at the same time |
| bgm_boss | chase starts (ch3 r5 and r6), boss room (ch7 r5, r6) | back to bgm_area when the flag is touched or the room is left backwards (not possible) |
| jump | jump pressed on the ground, in coyote or by buffer | one cue; pitch +/- 1 step random (I02.3) |
| land | body lands after a fall of 1 tile or more | new event land |
| footstep | each step while running; snow cue in chapters 1, 2, 5, 8, 9, stone cue in 3, 4, 6, 7, 10 | new event step |
| dash | /ev/dash | second pitch up when the dash is a refilled one |
| new:wall_grab | grip starts | new event grab; rasp while holding |
| new:stamina_low | grip under 20 percent (Plat::tired, event grip_low) | loops while the ring flashes |
| danger_warning | chase or boss start (new event chase_start) | 0.4 s before bgm_boss starts |
| new:crystal_refill | /ev/refill | |
| new:crystal_return | a crystal returns after 2.5 s | new event refill_return |
| pickup | berry collected (new event berry) | |
| new:spring_bounce | /ev/spring | |
| new:crumble_block | a crumble block gives way (new event crumble) | positional |
| new:crush_block_slam | /ev/crush | positional |
| new:zip_block_move | a moving platform moves (new event mp_move) | looped, positional |
| death | death (new event death) | at the end of the 0.1 s hit stop |
| new:respawn | respawn at the room entry (new event respawn) | |
| checkpoint | a new room is entered (new event room_enter) | |
| new:wind_loop | the climber is in a wind zone (/ev/wind), also ambience in chapters 5, 8 | chapters 5, 8, 10 |
| ambience_area | chapter start | per chapter prompt |
| new:dialogue_blip | one per typed character, pitch by speaker | |
| menu_move | menu or grid cursor moves | |
| menu_select | confirm | |
| menu_back | Q in a menu | |
| pause | key 1 pauses | music low-passed |
| resume | pause ends | |
| jingle_victory | the flag is touched (new event chapter_done) | 5 s, then the card appears |
Priority (I02.1): death and refill chime louder than footsteps; footsteps quietest; dialogue blip lowest so it never covers music.

## 11. Asset matches
Searched with Grep over assets/index.json. EXISTS = an Ore asset; TO MAKE = within Fable's budget (4 new models, textures for 10 chapters as three small sheets, 8 portraits). The seven shared piece sheets and the three character sheets for new models are within texture budget.
### Models and piece kinds
| Item | Match |
|---|---|
| Spike row | EXISTS assets/level/hz_spikes/hz_spikes.glb (also assets/level/spike_trap) |
| Dasu Crystal / refill crystal | EXISTS assets/level/crystal/crystal.glb (current placeholder, recolour green with crystal_sheet) |
| Strawberrv / berry | TO MAKE (model 4; fruit_apple at assets/pickups/fruit_apple is the stand-in) |
| spring pad | EXISTS assets/level/spring_pad/spring_pad.glb |
| crumble block | box with crumble_sheet (TO MAKE sheet); no new model |
| moving platform | EXISTS assets/level/platform_floating/platform_floating.glb (or kit_platform_metal) |
| Dream Blok | box drawn by climb parts with dream_sheet (TO MAKE sheet); no new model |
| bumper | EXISTS assets/level/hz_bumper/hz_bumper.glb |
| feather | placeholder crystal; stand-in assets/level/crystal; Wanted feather model |
| key | EXISTS assets/pickups/key/key.glb |
| locked door | EXISTS assets/level/door_dungeon/door_dungeon.glb |
| flag | EXISTS assets/level/sg_flag/sg_flag.glb (also checkpoint_flag) |
| lantern | EXISTS assets/pickups/lantern/lantern.glb (also assets/props/forest_lantern) |
| crush block (Kevir) | box with Kevir sheet (TO MAKE sheet); stand-in assets/actors/p_facetblock (look unchecked) |
| wind zone | streaks drawn by code, no asset |
| glider | TO MAKE only if budget remains; stand-in assets/enemies/bat for the carried creature (Wanted) |
| orb | glowing sphere by code, no asset |
| hit-spot | refill crystal model |
### Characters
| Character | Match |
|---|---|
| Madelyne body | TO MAKE (model 1, first) plus 128 px texture and portrait |
| Badelina body | TO MAKE (model 2) plus texture and portrait |
| Dusc Bunny | TO MAKE (model 3) plus 64 px texture |
| Oshiko | EXISTS assets/enemies/yeti/yeti.glb; texture from the yeti, tint slate-blue; portrait TO MAKE |
| Grunny | EXISTS assets/enemies/goat/goat.glb; portrait TO MAKE |
| Thea | EXISTS assets/actors/c_robot/c_robot.glb (also s_robot); portrait TO MAKE |
| Seekar | EXISTS assets/enemies/floating_eye/floating_eye.glb; tint violet |
| Kevir | box with its 128 px sheet (TO MAKE sheet) |
| Portraits (8) | TO MAKE: Madelyne plain, smile, worried, tired; Grunny; Thea; Oshiko; Badelina (Seekar, Kevir, Dusc Bunny have none) |
### Chapter props and set pieces (three props and one set piece each in the output)
| Ch | Props | Set piece | Sky and ambience |
|---|---|---|---|
| 1 | rope bridge span = assets/level/rope_bridge; trail marker post = assets/level/sg_signpost; snow-capped boulder = assets/level/oa_boulder_m | plank-and-rope crossing = rope_bridge on kit_platform_wood | sky: coloured bands from the record; ambience: sound worker |
| 2 | tram carriage shell: Wanted (stand-in assets/level/cart); girder stack: Wanted (stand-in assets/level/pillar_toppled); dead street lamp = assets/level/street_lamp | toppled arch of girders = assets/level/sg_arch_braced | as above |
| 3 | ore cart = assets/level/cart on mine_cart_rail; winch shed frame: Wanted; hanging oil lamp = assets/props/ceiling_lamp_flicker | tunnel mouth with violet strip: Wanted (stand-in stone_arch_gate) | as above |
| 4 | laundry cart = assets/level/cart; tall wardrobe: Wanted; chandelier = assets/props/ceiling_lamp_flicker | ballroom stage: Wanted | as above |
| 5 | stone cairn = assets/level/oa_boulder_s; flag with torn banner = assets/level/sg_flag_woven_pennant; wind-bent pine = assets/level/pine_tall | bridge of stone slabs = kit_platform_stone plus oa_bridge_deck | as above |
| 6 | standing lantern = assets/props/forest_lantern; carved pillar = assets/level/pillar; glass panel on a frame: Wanted | vast dark hall with lantern bridge: Wanted | as above |
| 7 | floating shard = assets/level/crystal; crystal cluster = assets/props/forest_stump_crystals; glider cage: Wanted | round arena of crystal petals: Wanted | as above |
| 8 | rock spire = assets/level/ice_spire; wind-torn flag = assets/level/sg_flag; ice shelf = assets/level/kit_platform_snow | narrow top ridge with a flag = na_rock_large plus sg_flag | as above |
| 9 | spinning bumper = assets/level/hz_bumper; toggle crystal = assets/level/crystal; ember pillar: Wanted (stand-in assets/level/pillar) | central switchboard pillar: Wanted | as above |
| 10 | island chunk = assets/level/na_island; broken column = assets/level/broken_pillar; arched gateway = assets/level/goal_arch | final stair of islands = na_island chain | as above |
### Counts of TO MAKE
| Kind | Count | List |
|---|---|---|
| New models | 4 | climber, puppet, soot ball, berry |
| Texture sheets | 41 | 30 chapter sheets (floor, wall, trim for 10 chapters), 7 piece sheets (spike, crystal, berry, spring, crumble, platform, dream), 3 character sheets (climber, puppet, soot ball), 1 Kevir sheet |
| Portraits | 8 | see above |
| Total | 53 | skies are record colour bands; 29 sound cues belong to the sound worker |
Wanted list (what, who needs it): tram carriage shell and girder stack (chapter 2), winch shed frame and tunnel-mouth set piece (chapter 3), wardrobe and ballroom stage (chapter 4), glass panel and dark hall (chapter 6), glider cage, glider model and arena (chapter 7), ember pillar and switchboard pillar (chapter 9), feather model (chapters 8, 10), skybox images (all), dark-room overlay (limited light, chapter 6), assist rows (any player), harder alternate chapters and the end-of-chapter collectible, peak half-gravity and corner correction (feel), dust, squash and after-image effects, second dash charge.

## 12. Achievements (8-10)
Each needs its `needs` key on, is earned by the auto-player's plan lines, and appears in the achievement list only when its switch is on (platformer.json "needs").
| id | Name (generated) | Condition | Where | Mechanic |
|---|---|---|---|---|
| plat_grip | Hand over Hand | grab a wall and hop over its top once | c01_r3 | grip |
| plat_wall | Off the Wall | kick off a wall | c01_r4 | wall_jump |
| plat_dash_up | Skyward Burst | dash upward in the air | c02_r2 | dash_aim |
| plat_refill | Second Wind | get a spent dash back from a crystal | c02_r5 | refills |
| plat_dream | Through the Dream | dash through a dream block | c03_r2 | dream_blocks |
| celeste_outrun | Outrun the Beast | reach the flag of chapter 3 before Oshiko touches you (event chase_done, new) | c03_r6 | chaser |
| plat_wind | Gale Rider | ride a wind zone | c05_r1 | wind |
| plat_crush | Heavy Company | make a crush block slam | c06_r2 | crush |
| plat_feather | Light as Air | fly with a feather | c08_r1 | feather |
| celeste_ending | Top of the Ridge | touch the flag of chapter 10 (event ending, new) | c10_r8 | all |
The auto-player earns every one inside its normal route (sim climb_route plan lines); the berry-only route is not an achievement.

## 13. Acceptance checks for Stitching
Each is a `celeste:` check line in --sim checks (ON ones show the event fired; OFF ones show the feature absent per §2; chapter ones are `--sim climb_route library/layouts/levels/celeste_<n>.json` PASS).
| # | Check line | Proof |
|---|---|---|
| 1 | celeste: wall_jump on | event /ev/wall_jump in chapter 1 route |
| 2 | celeste: grip on | /ev/grip_hop in c01_r3; grip meter flashes under 20 |
| 3 | celeste: dash on, eight ways | dash events in all of up, down, diagonal; one charge only |
| 4 | celeste: dash_freeze on | freeze 0.05 logged |
| 5 | celeste: refills on | /ev/refill in c02_r5 and the crystal returns at 2.5 s |
| 6 | celeste: spring on | /ev/spring in c02_r4 |
| 7 | celeste: crumble on | block falls 0.3 s after stood on, returns 2.0 s, resets on room reset |
| 8 | celeste: moving platform on | c03_r1 ride completes |
| 9 | celeste: dream_blocks on | /ev/dream in c03_r2; no dash inside kills |
| 10 | celeste: keys and doors on | key follows, door opens in c04_r1, resets on death |
| 11 | celeste: soot on | touch kills |
| 12 | celeste: wind on | /ev/wind in c05_r1 and streaks drawn |
| 13 | celeste: crush on | /ev/crush in c06_r2 |
| 14 | celeste: state_switch on | room_state flips the block set in c06_r1 |
| 15 | celeste: seeker on | tracks, charges, stuns on a wall |
| 16 | celeste: glider on | fall at 2 m/s while C held |
| 17 | celeste: orbs on | patterns A, B, C fire at their periods |
| 18 | celeste: boss on | three hit-spots, orbs pause 4 s per hit, defeat after 3 |
| 19 | celeste: feather on | /ev/feather in c08_r1, blink in the last 0.5 s |
| 20 | celeste: bumpers on | /ev/bumper in c09_r2 |
| 21 | celeste: chase on | chaser at 3.0 m/s, restarts 6 tiles behind room start |
| 22 | celeste: room_respawn on | death returns to the room entry in 0.7 s, pieces and berries reset |
| 23 | celeste: room_camera on | camera frames one 32 x 24 room, cut 0.23 s |
| 24 | celeste: berry on | follows, collects after 0.2 s on safe ground, lost on death |
| 25 | celeste: off jumps | no double jump event |
| 26 | celeste: off pound, stomp, crouch, slide, ledge, chain | no events, achievements absent |
| 27 | celeste: off health, lives, score, coins, inventory | strings scan finds none, no game over screen |
| 28 | celeste: off views | only side view, no first-person key |
| 29 | celeste: off assist, unlockables, three slots | pause menu has three entries, grid has ten tiles |
| 30 | celeste: reach rules | tools/celeste_rooms.py RESULT PASS on all ten chapters; every gap in §6 inside the tracer rules |
| 31 | celeste: chapter 1 to 10 each finished | the auto-player reaches each flag, RESULT PASS, no room over 60 s |
| 32 | celeste: menu to ending | menu, PLAY, chapter grid, chapter 1 ... chapter 10, ending scene, card, MENU |
| 33 | celeste: own HUD strings present | CELESTE, PLAY, ten chapter names, TIME, BERRIES, DEATHS, RESUME, RESTART ROOM, BACK TO CHAPTERS, MENU, COMPLETE |
| 34 | celeste: no donor strings | no string outside the list above and the scene text appears on any screen |
| 35 | celeste: scenes | 20 scenes play and each can be skipped |
| 36 | celeste: save | best time, berries and deaths kept across a restart |
| 37 | celeste: sound | the 29 cues fire from the events in §10 |
| 38 | celeste: achievements | all 10 earned by the auto-player |
| 39 | celeste: fun gates | F1 to F12 acceptance checks of celeste_fun.md hold; control returns under 1.0 s after a death |

Feature count in section 2: 30 rows ON (19 in 2a, 11 in 2b) and 20 rows OFF (7 in 2a, 13 in 2b); each OFF row has a proof line above.

## 14. Not-allowed list
Every original name or design that is avoided and where its replacement lives. The owner changes these by hand.
| Original | Avoided because | Replacement | Where |
|---|---|---|---|
| the original's heroine, Madeline | a name | Madelyne, a hooded climber in a teal parka | §8, matcher output |
| her dark mirror, Badeline | a name and a story beat | Badelina, a clockwork puppet that copies the climber | §8 |
| the boss Oshiro | a name | Oshiko, a snow beast | §8 |
| Granny | a name | Grunny, a goat guide | §8 |
| Theo | a name | Thea, a courier robot | §8 |
| the Seeker | a name | Seekar, an eye watcher | §8 |
| Kevin | a name | Kevir, a stone block | §8 |
| Dust Bunny | a name | Dusc Bunny, a soot ball | §8 |
| Dash crystal, Strawberry, Dream Block | piece names | Dasu Crystal, Strawberrv, Dream Blok | §11 |
| moves Jump, Climb, Dash | move names | Jumb, Climd, Dasu | M abilities |
| chapters Prologue, Forsaken City, Old Site, Celestial Resort, Golden Ridge, Mirror Temple, Reflection, The Summit, Core, Farewell | chapter names | Prologua, Forsaken Citi, Old Sitr, Celestial Resorc, Golden Rudge, Mirror Tempte, Reflectiom, Summat, Cure, Farewelt | §5 |
| red hair and blue hair as the dash signal | a signature design | orange and pale-blue scarf | §1 |
| B-sides, C-sides, the collectible heart, the side chapter | modes | not made | §1 |
| the original's dialogue, music, pixel art, room layouts | copyright | all of it written or traced fresh: 60 room layouts from §6, 20 scenes in §8, music and sound prompts from the matcher | §6, §8 |
| the Farewell wavedash lesson | a teaching beat | none: the dash speed is not modified on the ground | §4 |

## Guide book rules used (Planning lines)
B01.5 berries are the ultimate-risk moment. B02.3 copy why a mechanic works (refill crystal and room puzzles, section 6). B13.1 peaks and valleys (teach, test, twist, rest). B17.1 audience stated. B20.1 pulls named. B22.1 verbs have a built-in risk (dash: spent charge, climb: grip, jump: pit). C01.1 frames at 60. C02.3 tutorials are real rooms. C09.1 sources marked. C22.1 ours versus the original. D01.1 hit stop on death. D03.1 jump from initial speed and gravity (C0 numbers). D06.1 to D06.3 retry 0.7 s, scenes skippable and lean. D17.1 to D17.4 quick wipes, a cut that shows the map. I01.1 90 BPM calm, 140 BPM chase. I02.1 to I02.3 sound priority and variation. I06.1 text with a blip, no voice. I07.1 chase loop shape. J01.1, J02.2, J02.4 font fits at 640 x 480. The fun monitor scoring is separate (not part of this brief).
