# Breakdown: Crash Team Racing (1999, single player vs AI; the original PlayStation game only)

Facts from Wikipedia (game article), Push Square's 1999 review, a GitHub decompilation-based issue on relic timing, and web-search summaries of other pages. The 2019 remake adds weapons, tracks and rules: not used unless a line says the original had it. Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A cartoon kart racer: 3 laps on a short looping track against seven AI karts, with weapon crates, fruit that powers the weapons up, and a **power slide** that fills a boost meter you cash in with timed taps (up to three chained boosts). Around the races sits a hub-world campaign: win every track in a world to open its boss race, beat the boss to get a key, and so on to a final one-on-one race. Remove the drift-and-boost loop, the crate weapons, or the "race, win, unlock" hub and it stops being this game. The other racers are AI, so the original's 2-4 player modes become "the player against AI".

## 2. Mechanics

**Camera and view**
- M1 **Chase camera**: behind and above the kart, follows the heading, rear-view button, kart always on screen (look values: memory).
- M2 **Split screen**: up to 4 players with a multitap (Wikipedia, Push Square). Dropped for us: one human, all else AI.

**Driving**
- M3 **Kart driving**: accelerate, brake, reverse, arcade steering with grip; three kart classes (large, medium, small) that trade acceleration, handling and top speed (Wikipedia, Push Square). Numbers in speed units: memory.
- M4 **Power slide**: hold a shoulder button to hop, steer before landing, kart then slides sharply while a turbo meter fills; holding it too long spins you out (Wikipedia, Push Square).
- M5 **Turbo chain**: once the meter is red, tap the opposite shoulder; up to 3 boosts in a row, the third strongest (Wikipedia, Push Square). Meter fill rate and boost length: memory.
- M6 **Start boost**: tapping accelerate before the race starts gives a launch (Wikipedia).
- M7 **Air boost**: a longer jump gives a bigger boost on landing; steering in the air is allowed (Wikipedia, Push Square).
- M8 **Boost pads**: patches on the track that give a short push (Push Square). Strength: memory.
- M9 **Off-track and hazards**: falling off or touching a track hazard costs time and fruit (a guide in the search results says you lose fruit on a hit, a hazard or a fall).

**Pickups and weapons**
- M10 **Fruit**: loose fruit and fruit crates; each adds a little speed; **10 held** juices up the next weapon (Wikipedia, Push Square). Max count 10 shown.
- M11 **Weapon crates**: smash a question-mark crate for a random weapon; some are dropped behind, some fired ahead (Wikipedia). Pick odds depend on race place (memory).
- M12 **Weapon set**: forward bowling bomb, tracking missile, speed mask with brief invincibility; backward TNT crate and potion beaker; a shield; a turbo; a race-only warp orb that hits the leader; a race-only clock that slows everyone else (Push Square, search summaries; whether each is in the 1999 game: bowling bomb, missile, mask, TNT, beaker, orb confirmed by Push Square, shield/turbo/clock by remake guides so (memory) for the original).
- M13 **Juiced weapons**: with 10 fruit every weapon is stronger (bigger blast, longer shield) (Wikipedia). Exact effects: memory.
- M14 **Hit reaction**: a hit spins or flips the kart and it loses speed and fruit (memory for lengths).

**Race rules**
- M15 **Laps and checkpoints**: 3 laps in the relic race (Wikipedia); 3 laps for trophy races (memory); place shown in a corner (memory).
- M16 **Start countdown** with launch boost (M6).
- M17 **Race HUD**: place, lap, weapon box, fruit count, turbo bar bottom right (search summary), lap times.

**Campaign objects**
- M18 **Trophy**: win first place in a track race; 4 trophies in a world open its boss garage (Wikipedia).
- M19 **CTR letters and tokens**: collect letter pickups C, T, R on a track in a challenge race and win to earn a token of one of 5 colours (Wikipedia). Letter count per track: 3 by name.
- M20 **Relic race**: a time-attack of 3 laps; time crates stop the clock and breaking all of them takes 10 seconds off the final time (Wikipedia, decompilation issue). Three relic tiers exist in the remake (search summary): tier names and times for the original (memory).
- M21 **Boss keys**: each beaten boss gives one; keys open new worlds and the final race (Wikipedia).
- M22 **Gems and gem cups**: 4 tokens of one colour open that colour's gem cup in a hidden area; winning gives a gem; each gem cup has 4 tracks (Wikipedia); 5 colours (Wikipedia).
- M23 **Crystal challenge**: bonus rounds in the campaign (Push Square); rule: memory (collect a number of crystals within a time).
- M24 **Time trial and ghost**: run a track alone for a best time; a staff ghost to beat; beating it repeatedly unlocks racers (Push Square). Ghost count and rule: memory.
- M25 **Battle**: arena modes where players fight with weapons, 7 special battle arenas per Wikipedia; only the other-players part is multiplayer, so for us the player fights AI karts. Scoring rule: memory.
- M26 **Arcade cups**: four cups (Push Square); completing them on hard unlocks the battle arenas (Push Square).
- M27 **Mode list**: 5 modes: Adventure, Time Trial, Arcade, Versus, Battle (Wikipedia). Versus is the multiplayer one.
- M28 **Racer select and unlocks**: 8 racers at the start, 7 secret ones, so 15 (Push Square, Wikipedia); secret racers come from boss wins and gem cups.
- M29 **Saving**: memory card keeps progress (memory).
- M30 **Sound**: licensed-sounding cartoon score and per-character voices; engine whine and slide squeal (memory).

## 3. Themes and features

- Bright cartoon fantasy world split into 4 hubs: a beach, ruins, a glacier park and a city (Push Square). Each hub holds its tracks and one boss garage.
- Tone: silly menace, a villain who wants to conquer the planet by racing; 15 characters, one as final enemy.
- Track settings seen in the review: jungle cove, snow pass, mine, castle, sky run, pyramid, space station (Push Square names; our version uses its own).
- Short campaign: the main story under 1.5 hours (Push Square), the rest is relics, tokens, gems.
- Hidden gem-cup area reached by a secret path from a hub.
- Boss garage per hub: a one-on-one race on a special track.

## 4. Level layout and count

- **Tracks**: 16 trophy races in the campaign (Push Square); 4 gem-cup tracks per colour (Wikipedia) so the cups reuse tracks or use their own (memory); 7 battle arenas (Wikipedia); boss tracks 4, final track 1 (Push Square).
- **Hubs**: 4 open hub areas you drive through, each with 4 race gates, a boss gate, and 1 token or crystal challenge door (Push Square for the 4 hubs; door counts memory).
- **Track style**: short loops, about 1 minute a lap (memory), forks with a short risky shortcut, jump gaps with boost pads, off-track fall zones, weapon crates in rows of 3-4 (memory), a boost-pad strip before long straights.
- **Order and gates**: hub 1 open; 4 trophies open the hub's boss garage; the boss gives a key; a key opens the next hub; tokens, relics and gems are optional and unlock the 7 secret racers and the true ending (Wikipedia).
- **Run length**: main story under 1.5 hours (Push Square); full completion a handful of hours (memory).
- We record the above as rules and counts only. Our tracks are new loops; no original track plan is copied.

## 5. Everything with AI

The other six karts in a race are **AI**. Rows E1-E8 are racers and bosses; E9-E12 are track hazards and helpers.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The 7 other karts on an ordinary trophy race (drawn from the 15 racers) | Follow a stored racing line round the track; each has a skill and a kart class; use boost slides on corners; pick up crates and fire the weapon on a delay of 1-3 s (memory), forward weapons when a kart is ahead within about 20 m (memory), backward ones when someone is close behind; hits make them lose speed like the player. Difficulty by cup and mode. Catch-up help: backmarkers get a small speed bonus and leaders get weaker weapons (memory). | Eight **critter drivers** that look like a go-kart (`go_kart`) with an animal on top: [`goat`, `rat`, `boar`, `crab`, `snow_slider`, `bat`, `snake`, `scorpion`]. The model picks the kart class: boar/crab large, goat/snake medium, rat/bat/snow_slider small. New driver line per track from waypoints. |
| E2 | The 7 secret racers used as opponents too | Same AI as E1, a tougher setting; N. Tropy-style ghost is E5 | Seven more drivers from [`wolf`, `yeti`, `goblin`, `imp`, `spider`, `gargoyle`, `fire_sprite`], same kart. |
| E3 | Racers of the three classes | Class decides numbers: large fast top speed and slow accel; small quick accel, low top speed; medium between (Push Square: each start racer is balanced for accel, handling or top speed). | Three kart stat blocks in a data file (our `karts.json`, new). |
| E4 | Boss racer in each hub garage (4) | One-on-one race on a special track; faster than normal AI, uses weapons, hazards on the track; beat it to get a key (Wikipedia). Pace gets harder boss by boss. | Four **garage champions**: [`armoured_ogre`, `mech_walker`, `wyrm`, `knight_enemy`] each in a bigger kart with its own gimmick (new, see section 9). |
| E5 | Time-trial ghost (staff ghost) | A recorded replay of a fast lap set, drawn as a see-through kart; no collision, no weapons; beaten once or several times to unlock a racer (Push Square). | **Echo kart**: a stored lap of the AI in a see-through tint; reuse the AI line recorded at top skill. |
| E6 | Final boss racer | One-on-one on a final track, fastest AI with strong weapons; win to finish the campaign (Wikipedia). | **Slagmaster** [`stone_golem`] in a heavy furnace kart; strongest line, uses juiced weapons. |
| E7 | Battle-arena opponents | In an arena the AI hunts a target kart, fires weapons, picks up crates, avoids edges; points for hits; the exact scoring rule: memory. | Same driver set, a target-seeking mode on a flat arena. |
| E8 | Co-driver in team modes | None in the original (it had no team mode); skip. | n/a |
| E9 | Crates (weapon and fruit) | Static; break on touch; respawn after a while (memory); a weapon crate gives one of the list by place. | `crate`, `item_crate` props with a box glow. |
| E10 | Track hazards (moving obstacles, stationary mines, boulders, bats-like swoopers) | Run on a fixed loop or fixed trap spot; contact = spin-out; some are tied to a switch (memory). Kinds: rolling obstacle, popping spike, swinging blade, falling debris (kind list: memory). | **Spiked rollers** [`spike_ball_swing`], **tyre stacks** [`tyre_stack`], **mines** [`hover_mine`], **boulders** [`boulder_round`], **rock-fall** [`rock_small`]. Behaviour per kind: new timed script. |
| E11 | Tracking missile and shot weapons in flight | Missile homes on the kart in front; bowling bomb rolls straight and bounces; TNT crate sits where dropped; warp orb flies over the track to the leader. | **Weapon bodies** are new projectiles: homing dart (new model), rolling iron ball [`bomb`], crate-bomb [`crate`], vial [`potion_bottle`], warp bolt (new, a glowing orb). |
| E12 | Mask pickup effect (speed + invincible) | A spirit mask surrounds the kart for a few seconds; no damage, high speed (memory for seconds). | Floating mask (new model), a plain wooden face. |

## 6. Goals and achievements

**Goal**: finish the campaign by winning every trophy race, beating the four garage champions and the final racer; optional: relics, tokens, gems, all racers (Wikipedia). **Win**: first place in a race, or the final race. **Lose**: not first place (retry); no death. Race end: after 3 laps the standings show.

Achievement kinds (our words):
1. Win your first race.  2. Win 4 races in one hub.  3. Open a garage.  4. Beat a garage champion.  5. Get a key.  6. Open a new hub.  7. Finish a race without being hit.  8. Chain three boosts in a row.  9. Hold 10 fruit.  10. Win a race holding 10 fruit.  11. Hit the leader with a warp bolt.  12. Win after being last at lap 2.  13. Clear a race without leaving the track.  14. Collect all three letters in a race.  15. Win a letter challenge.  16. Earn a relic.  17. Break every time crate in one run.  18. Beat the echo kart.  19. Unlock a hidden driver.  20. Finish the campaign.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, logo | Working title "Pebble Cup Racers" (record name; `library/prompts.json`, new). |
| All 15 racer characters and the boss villain (names, looks, voices) | The 15 critter drivers in E1-E2 and the garage champions in E4/E6; names invented in the record. |
| The four hub areas and 16 tracks, the secret gem-cup area, the battle arenas | New hubs: harbour, canyon, ice mesa, rooftops; 16 original loops built from our level pieces (`bridge_stone_arch`, `cave_mouth`, `skate_ramp`, `track_kerb`, etc.). |
| Fruit item | Berries (new pickup, model `fruit_apple` retinted). |
| CTR letters | Three letters spelling our own word, e.g. R-A-C. |
| Weapons named after the original's characters (mask, beaker, etc.) | Generic names in E11/E12; rolling ball, crate bomb, vial, homing dart, warp bolt. |
| Story, intro and ending cut scenes, dialogue | New short text slides (our words). |
| Soundtrack and voices | Our `music_title`/`music_walk` loops plus new race loop (see section 9). |
| Boss "key" and relic icons | Brass token and stopwatch icons (new). |

**Not-allowed list for a building agent**: any original track plan or name, original racer, boss or villain name or look, original weapons by name, the soundtrack, character voices, the intro story, the 5 token colours' exact naming, the relic trophy names, and the exact order of the tracks.

## 8. Match against what we already have

Base: **walking sim** (third-person follow camera, fixed levels, goal) is the only fit, but it has no vehicle, no physics, no HUD but one text label, and no enemies. The block sandbox has all projectile and creature code but is first person only. WHAT_WE_HAVE section 1: "Every vehicle, ball or physics game scores 0-10 here."

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Chase camera | third-person follow (`cam.offset`) | 40 | Add turn lag and heading follow; sits on the kart. |
| M2 Split screen | none | 0 | Dropped (other racers are AI); no score impact. |
| M3 Kart driving | `walking` mover | 15 | Needs heading, throttle, grip; the mover has no vehicle. |
| M4 Power slide | none | 0 | New slide state with a hop. |
| M5 Turbo chain | none | 0 | New meter, timed taps. |
| M6 Start boost | none | 0 | New countdown rule. |
| M7 Air boost | jump / fall code | 10 | Jump exists; boost on landing is new. |
| M8 Boost pads | `boost_pad` model | 20 | Model done; pad effect new. |
| M9 Off-track | fall out of world resets to last floor | 40 | Becomes "drop back on track, lose fruit". |
| M10 Fruit | pickups (coin, gem) in walking sim | 40 | Pickup done; a counter and the 10-rule are new. |
| M11 Weapon crates | `item_crate` model, pickups | 25 | Random weapon on pickup is new. |
| M12 Weapon set | sandbox `bow`, creature bolts | 25 | Projectiles exist in sandbox only; homing, rolling and drop are new. |
| M13 Juiced weapons | none | 0 | New state keyed to fruit count. |
| M14 Hit reaction | knockback on player (sandbox) | 15 | Shove exists; spin-out is new. |
| M15 Laps and checkpoints | `checkpoint_flag` model, checkpoint sound; `goal` | 20 | Needs ordered checkpoints and lap count. |
| M16 Countdown | none | 10 | A text label could count; the gating rule is new. |
| M17 Race HUD | one text label (walking sim) | 15 | New place, lap, weapon box, meter. |
| M18 Trophy | achievements, level chain | 30 | Data for the count; the world gate is new. |
| M19 Letters and tokens | pickups, achievements | 30 | Letter pickups = pickups; token reward new. |
| M20 Relic race | none | 0 | New timer and time crates. |
| M21 Boss keys | `key` model, `next` chain | 30 | Key pickup exists; hub gating new. |
| M22 Gems and gem cups | `gem` model | 20 | Cup rule new. |
| M23 Crystal challenge | pickups | 25 | Collect-in-time rule new. |
| M24 Time trial ghost | none | 0 | Record and replay a path. |
| M25 Battle | sandbox combat | 10 | Combat is first person on foot only. |
| M26 Arcade cups | `next` chain | 30 | A cup = a chain of records. |
| M27 Mode list | main menu: NEW GAME / CONTINUE | 15 | No mode select. |
| M28 Racer select and unlocks | none | 5 | No character select; unlock flags kept in achievements. |
| M29 Saving | `levels.json`, achievements | 40 | Level reached is saved; unlocked racers are not. |
| M30 Sound | 54 sound ids (jump, hit, goal, crate, `music_*`) | 60 | Engine and slide loops are new. |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Normal AI karts | walking-sim bot (A* on 96 m grid) | 10 | The bot walks; no kart line, no weapon use. |
| E2 Secret racers as foes | same | 10 | Same code, more of them. |
| E3 Class stats | `creatures.json` per-creature numbers | 30 | Data idea fits; a kart data file is new. |
| E4 Garage champions | sandbox boss path (`_boss`) | 10 | Boss code is on foot. |
| E5 Echo kart | none | 0 | Record and replay. |
| E6 Final racer | same as E4 | 10 | |
| E7 Battle AI | hostile chase AI (sandbox) | 15 | Target seeking exists on foot. |
| E8 Co-driver | none | n/a | Dropped; counted 0 for honesty. |
| E9 Crates | `item_crate`, `crate` models | 50 | Model done; breakable respawn is new. |
| E10 Hazards | `spike_trap`, `spike_ball_swing`, `tyre_stack` models; `harms` blocks | 20 | Models done; moving timed hazards in walking sim not available. |
| E11 Weapon bodies | creature bolts, arrows | 25 | Straight bolts exist; homing, rolling, drop are new. |
| E12 Mask | none | 0 | New model and state. |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Hub world | endless smooth world with gates | 30 | Gates every `gate_every` m exist; no gate opened by trophies. |
| F2 Track building (loops, banking, ramps) | fixed level of `items` boxes and models | 20 | Models exist (`track_kerb`, `skate_ramp`); the ground is a flat sheet and the level editor adds models only. |
| F3 16 tracks | fixed level + `next` chain | 25 | A chain of fixed levels works; each must be authored. |
| F4 Boss garage | fixed level | 25 | Same as F3 with E4 racers. |
| F5 Gem-cup secret area | fixed level + `next` | 25 | |
| F6 Battle arena | fixed level | 25 | A box arena is simple to author. |
| F7 Run length and pacing | records and `next` | 35 | Nothing to write beyond records. |
| F8 PS1 look | PS1 renderer | 95 | Already the style. |
| F9 15 racer models | 40 creatures + `go_kart` prop | 55 | Models exist; none of them is a driver in a kart. |
| F10 Sound set | `sounds.json` | 60 | See M30. |
| F11 Menus | main menu, pause | 40 | Mode and racer select new. |
| F12 Auto-player for racing | walking-sim bot | 5 | New driver bot needed ("done" needs the bot to play). |

Counts: 30 + 12 + 12 = 54 rows. At 80 or more: 1 of 54 (2%). (F8 only.)

## 9. To build (everything under 80)

**Code**, in order of what it unlocks:
1. **Vehicle mover**: heading, throttle, brake, reverse, grip, collision with kerb/walls on the walking-sim base (lifts M3, M1, M9, M7, F2, E1). This is the biggest thing: no vehicle exists.
2. **Power slide plus turbo meter** (M4, M5, M6, M7, M8).
3. **Race manager**: ordered checkpoints, laps, places, finish, countdown, timer, HUD (M15, M16, M17, M20).
4. **Racer AI**: waypoint line, skill, weapon use, catch-up (E1, E2, E3, E4, E6, E7).
5. **Weapon and crate system**: random weapon by place, forward/back fire, homing, rolling, warp bolt, shield, juice at 10 fruit (M10-M14, E9, E11, E12).
6. **Hub gating and campaign data**: trophies, keys, tokens, gems, unlocks saved (M18-M22, M26, M28, M29, F1, F3-F5).
7. **Ghost record and replay** (M24, E5).
8. **Timed hazards** (E10).
9. **Driver bot** for the race loop so a sim can prove it (F12).
10. **Mode and racer select menus** (M27, F11).

**Model / art**: 16 track loops from our pieces (F2, F3); 4 garage-champion karts and the final kart (E4, E6); kart model per class (F9); homing dart, mask, warp bolt, brass token (E11, E12); a looped race music track and engine/slide sounds (M30).

picture wanted: one top-down sketch of a loop with a shortcut and jump gap, as style reference for the track builder.

## 10. Not verified

- **Looked up**: Wikipedia (CTR article; Nitro Kart page for relic rule), Push Square (1999 review; remake tips guide), a GitHub issue and pull requests on relic timing (10 seconds), web-search summaries for the remaining items.
- **Still from memory** (marked in place): kart speeds, boost lengths, meter fill, weapon odds and exact effects, lap length, per-track counts (letters, crates, crystals), battle scoring, crystal challenge rule, ghost count, relic times and tier names in the 1999 game, whether shield/turbo/clock exist in the 1999 weapon list, saving format, voices, the list of original racer names used only in section 7 context.
- **Conflict**: Wikipedia gives 7 battle arenas; a cheat-list source suggests 4 new arenas come from arcade hard clears, and the base count is unconfirmed.
- **Read in our project**: `WHAT_WE_HAVE.md` only; no code opened.
- **Owner decision**: the power-slide-and-boost loop is the signature of this game; we keep the mechanics and redesign the look and names. Flag for the owner.
