# Breakdown: Phasmophobia (early access 2020, current build; co-op of up to 4, every teammate is AI, voice becomes key presses and typed lines)

Facts from Wikipedia (article text: release, players, evidence, sanity, hunts, maps, cursed items, difficulty, objectives), Fextralife (equipment, optional objectives pages), a ghost-type reference page (blueprintedgaming: all 30 ghosts, thresholds, speeds) and a community cheat sheet (sanity drain multipliers, grace times, ranges), plus web-search summaries. Our side from `library/titles/WHAT_WE_HAVE.md`.
Edition: the current build (30 ghost types, media system of 2025). Reduced-evidence difficulties are covered. VR and console differences are NOT. The ghost count is 29 or 30 depending on the page; the 30-ghost list is used.

## 1. Core idea

A small team enters a haunted building from a van outside, with a few tools that each detect one kind of sign. Somewhere inside one hidden ghost, of one of 30 kinds, lives in a favourite room. The team measures things (cold, writing, prints, voices, magnetic readings, orbs, projected shapes), reads three signs, matches them to the kind and names it in a journal, then leaves alive. Staying in the dark and near the ghost wears down sanity; at low average sanity the ghost may start a hunt: doors lock, lights stutter, and it walks the building looking for anyone it can see or hear. Hide, or die and watch. It stops being this game without: the tools-and-signs puzzle with one hidden answer, sanity that drains in the dark, the hunt with a hiding spot as the only defence, and a van as home base. In our version the human is one of up to 4 and **the others are AI**; voice (the ghost hearing you talk, the spirit box question) becomes key presses and typed lines.

## 2. Mechanics

**Camera and view**
- **First person**: eye-height camera, mouse look, no body shown but a held item in the hand; an item can be put on the floor or on a tripod.
- **Van screens (security cameras)**: a van interior with a camera wall (one feed per head camera or fixed camera), a sanity monitor for each player, a journal and a shop.

**Movement**
- **Walk, sprint, crouch**: walk about 1.6 m/s, sprint about 3 m/s for about 3 s then a rest (cheat sheet; sprint numbers partly memory); crouching lowers noise.
- **Doors and light switches**: every door opens and shuts by hand; every room has a switch; a fuse box can be on or off (off = no electric light, some tools dead).
- **Hiding**: step into a closet or locker and shut it; the ghost cannot see you inside but will check it.
- **Stairs and floors (interiors)**: a map has 1-3 floors (a one-storey map exists; a ten-floor map is listed by one source).

**Combat**
- **None for the player (new mechanic)**: there is no weapon. Defence = hide, close a door, drop a crucifix, burn a smudge stick.
- **Ghost kill (one hit death)**: a hunting ghost that reaches a player (about 1.5 m, from the Kormos note) kills in one hit.

**Resources and equipment**
- **Money**: contract pay buys equipment for the van; the ranks (levels) unlock tiers.
- **Eight starter tool kinds (ghost hunting tools)** (Fextralife): D.O.T.S. projector, EMF reader, flashlight, ghost writing book, spirit box, thermometer, UV light, video camera; each has 3 tiers (tier I free, tiers II and III unlocked by level and paid with cash, e.g. tier II at level 18-27 for $3,000; tier III at level 34-65 for $2,000-4,500). Prices are one-time item buys of $30-65 each.
- **Further items (ghost hunting tools)** (memory unless noted): crucifix, smudge stick (incense), sanity pills (40% each at tier I, per a guide), salt, motion sensor, parabolic microphone, firelight (candle or lighter), glow stick, head-mounted camera, tripod, photo camera.
- **Loadout limit (hotbar)**: a few slots in hand (3 slots, memory); the rest in the van.

**Evidence and journal**
- **Seven signs (ghost hunting)**: EMF level 5 (EMF reader), spirit box answer, ultraviolet prints (UV light or glow stick), ghost writing (writing book in the ghost room), freezing temperature below 0 degrees C (thermometer), D.O.T.S. silhouette (laser projector, 6 s at most), ghost orbs (night-vision camera in the dark).
- **Three signs per ghost (ghost hunting)** on standard difficulty; two or fewer on Nightmare (Wikipedia); one on Insanity and zero in custom (Fextralife page).
- **Journal (new mechanic)**: the player ticks the signs seen and picks a ghost type; the main contract is paid on the right pick.
- **Ghost room (ghost hunting)**: one favourite room; signs show up there; the thermometer and the spirit box only work properly in it (a spirit box answers within 3 m, 4 m, 5 m by tier).

**Sanity**
- **Sanity meter**: 100% at the start (75% on Insanity); drains in darkness and drains more near ghost events; can be restored by pills (+40% at amateur, down to +20% on Insanity). Drain is scaled by difficulty: 1.0x amateur, 1.5x intermediate, 2.0x professional/nightmare/insanity; halved in solo.
- **Setup phase (new mechanic)**: a no-hunt grace at the start (5 min amateur, 2 min intermediate, none above) and sanity cannot fall below 50% during it.
- **Lit rooms and firelights (torches and light)** slow the drain (Wikipedia).

**Hunts**
- **Start (stalker)**: the average sanity of the team drops below the ghost's threshold (usually 50%); the ghost also needs the hunt cooldown over (25 s regular, 20 s for the Demon). Hunt grace before it starts moving: 5 s amateur down to 2 s on nightmare (cheat sheet).
- **During (stalker)**: exit doors lock, lights flicker, the ghost walks at its speed (1.7 m/s base; speeds up to 1.65x after about 13 s in line of sight), hears voice within 9 m and carried electronics within 7.5 m on the same floor, sees players in line of sight up to 75 m.
- **Ends (stalker)** by time (longer on bigger maps; the seconds are memory), by a crucifix or smudge, or when the ghost loses you.
- **Survival (hiding)**: hide (closet), break line of sight, drop electronics.
- **Death (spectator camera)**: the dead player becomes a spectator ghost who can talk to the other dead; the others lose sanity (15%, summary).
- **Blood moon (new mechanic)**: some contracts add 15% ghost speed (cheat sheet).

**Ghost events and interactions**
- **Events (jump scares)** (Fextralife summary): walking up to you, a song, a light flicker, a drifting mist, a short appearance in its room; each lasts about 3-16 s; touching costs 10% sanity (20% for the Oni); no events during a hunt. Cooldowns are memory.
- **Interactions (physics objects)**: throws and slides items, slams or opens doors, switches lights, leaves prints and footprints in salt, writes in the book, answers the spirit box.
- **Voice (enemies hear noise)**: the ghost answers certain spoken words near it and the spirit box answers questions; talking near some ghosts raises their hunt chance (Yokai).

**Protection items**
- **Crucifix (new mechanic)**: placed on the floor; stops a hunt starting within about 3 m (5 m for the Banshee; tier-based per one guide) and has two charges at tier I; tier III can stop a cursed-object hunt.
- **Smudge / incense (new mechanic)**: burned near the ghost: it cannot hunt for about 90 s (180 s for the Spirit, 60 s for the Demon) and a smudge during a hunt makes it lose you.
- **Salt (new mechanic)**: a line shows ghost footprints; a ghost can step in it once per 10 s and never during a hunt.

**Cursed possessions**
- **Seven items (new mechanic)** (Wikipedia): e.g. a spirit board, music box, tarot cards, summoning circle, haunted mirror, voodoo doll, monkey paw. Usually only one per map; using it costs sanity (mirror about 7.5% per second; circle 16% per candle; voodoo pin 5%, heart pin 10%; tarot sun sets sanity 100%, moon 0%; monkey paw wish can set it 50%) and can trigger a hunt.

**Objectives, money and rank**
- **Main (missions)**: name the ghost: $100 small, $150 medium, $200 large map plus bonuses.
- **Optional (missions)**: 3 per contract drawn from those unlocked by level; $25 each ($30 for firelight and incense ones): photograph an EMF read, escape a hunt, get team sanity to 25% or less, see a ghost event, record unique sounds, photograph or film the ghost, detect it with a motion sensor, stop a hunt with a crucifix, make it blow out a firelight, cleanse with incense.
- **Media system (photography)** (2025): photo, video and sound captures are worth money; a "perfect game" needs 5 unique photos, 5 unique videos and 3 unique audio clips.
- **Levels and prestige**: rank rises with XP; items unlock by rank; (prestige is memory).

**Difficulty**
- **Presets (difficulty)**: Amateur, Intermediate, Professional, Nightmare, Insanity, plus a custom setup (speed, weather, evidence count, cursed items, starting sanity) with money and XP multipliers (Wikipedia).

**Saving and UI**
- **Profile save (save and load)**: money, rank, unlocks; no mid-contract save (memory).

## 3. Themes and features

- **Tone**: dread and dry humour, quiet rooms, bad light, a hand torch and a muttering team.
- **Settings**: family homes, a farm, a school, a prison, an institution, a diner, a camp, a street of tall houses; always an enclosed, lived-in building.
- **Modes**: contracts of 1-4 players; solo; VR; weekly challenges and holiday events (memory).
- **Cosmetics**: investigator outfits and van skins (cosmetic only).
- **Weather**: rain, wind, fog and moon phases change a map's mood (memory; weather is a custom setting).

## 4. Level layout and count

Style, not any one map:
- **Map count**: about 17 unique locations (Wikipedia), grouped small, medium, large. A cheat sheet lists 14 (7 small, 5 medium, 2 large).
- **Size**: small 10-16 rooms on 1-3 floors; medium 21-29 rooms on 2-3 floors; large 58-69 rooms on 2 floors (cheat sheet).
- **Structure**: one building with a front door, a van parked outside it, a fuse box on the ground floor or basement, a ghost room chosen at random among the rooms, closets and lockers scattered through, cold rooms and stairs; loops are common so a hunting ghost can be circled.
- **Hiding spots**: 3-8 per map (memory).
- **Pacing**: setup phase, evidence phase, first hunt, escalation as sanity falls.
- **Run length**: a contract is about 20-40 minutes (memory).
- **Progression**: no story; rank and gear gate harder difficulties and tier III items. One guide (GameSpot) gives the difficulty unlocks as Intermediate at level 10, Professional 20, Nightmare 30, Insanity 40; an older guide has medium maps at level 5 and large at 10 (patches changed these; other guides differ).

**Units in play order** (the original's own units; there is no story, so the units are contracts by map size and difficulty in the order a new player meets them; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | First contract: a small family home (a suburban house interior) on the easiest preset | 10-16 rooms on 1-3 floors (cheat sheet) | 15-25 minutes (memory) | The van, the starter tools, the journal, a 5-minute no-hunt setup phase, sanity, the first hunt and hiding |
| 2 | More small homes and a small farmhouse on the easiest preset (levels 1-4) | 10-16 rooms each | 15-25 minutes each (memory) | Optional tasks, crucifix and smudge, the first cursed item, money and the first shop buys |
| 3 | Medium buildings (a school, a prison block, a camp) | 21-29 rooms on 2-3 floors (cheat sheet) | 25-40 minutes each (memory) | Longer hunts, loops to circle a ghost, more ghost kinds named |
| 4 | Intermediate preset (from level 10, one guide) | any map | 20-40 minutes (memory) | 1.5x sanity drain, a 2-minute setup, a shorter hunt grace |
| 5 | Large buildings (an institution and similar) | 58-69 rooms on 2 floors (cheat sheet) | 40-60 minutes (memory) | Many floors and wings, longer searches for the ghost room |
| 6 | Professional, Nightmare and Insanity presets (levels 20, 30, 40, one guide) | any map | 20-45 minutes (memory) | No setup phase, fewer signs (two, one), lower start sanity, tier II and III tools |

**Unit 1 for our build**: the first contract, a small family home (a house interior of about 12 rooms on 2 floors, our plan's small building) on the easiest preset, 15-25 minutes (memory).
- **Our plan**: **4 buildings**: 1 small (12 rooms), 2 medium (22-26 rooms), 1 large (45+ rooms), built from the sandbox level editor's block mode or from level pieces (`house_small`, `door`, `ceiling_light`, `bed`, `bookshelf`, `desk`, `locker_row`, `coffin`, `candelabra`, `table_lamp`).

## 5. Everything with AI

### The ghosts

Every ghost keeps the original's behaviour; the look is a different creature (a haunting thing of ours). All share: one ghost room, hunt grace, cooldown 25 s, detection by sight (75 m), voice (9 m) and electronics (7.5 m), speed 1.7 m/s unless stated. "Signs" are the three evidence kinds. Ghosts in the original pass through walls only when they roam; our walking creature cannot (see section 8).

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| G1 | Spirit (baseline) | Signs: EMF 5, spirit box, writing. Hunts at 50%, 1.7 m/s. Incense stops hunting for 180 s. | **Mould hulk** [`mushroom_walker`] |
| G2 | Wraith (ignores salt) | EMF 5, spirit box, D.O.T.S. Never leaves salt prints; can drift to a player. | **Cinder moth** [`bat`] |
| G3 | Phantom (photo/look) | Spirit box, UV, D.O.T.S. Looking at it drains sanity; a photo makes it vanish. | **Shutter wasp** [`wasp_swarm`] |
| G4 | Poltergeist (multi-throw) | Spirit box, UV, writing. Throws several items at once, each costs sanity. | **Hurl sprite** [`imp`] |
| G5 | Banshee (one target) | UV, orbs, D.O.T.S. Picks one player; threshold uses that player's sanity; ignores others. | **Wail gull** [`bird`] |
| G6 | Jinn (fast at range) | EMF 5, UV, freezing. Faster (2.5 m/s) when far from the target while the fuse box is on. | **Coil scorpion** [`scorpion`] |
| G7 | Mare (darkness) | Spirit box, orbs, writing. Hunts at 60% in dark, 40% in light; breaks lights. | **Night snail** [`slime`] |
| G8 | Revenant (slow then sprint) | Orbs, writing, freezing. 1.0 m/s until it detects you, then 3.0 m/s. | **Lurk gator** [`sewer_gator`] |
| G9 | Shade (shy) | EMF 5, writing, freezing. Hunts at 35% and not while a player is in its room. | **Hush mouse** [`rat`] |
| G10 | Demon (aggressive) | UV, writing, freezing. Threshold 70%, can hunt with no sanity cause; cooldown 20 s; incense lasts 60 s. | **Slag beast** [`orc_brute`] |
| G11 | Yurei (door closer) | Orbs, freezing, D.O.T.S. Shuts doors, draining nearby sanity. | **Hinge crab** [`crab`] |
| G12 | Oni (visible, active) | EMF 5, freezing, D.O.T.S. Many events, shows itself, no mist event, touch costs 20%. | **Ember ogre** [`armoured_ogre`] |
| G13 | Yokai (voice) | Spirit box, orbs, D.O.T.S. Threshold 80% if voices nearby; hunts only hear voices/electronics within 2.5 m. | **Chime jelly** [`jellyfish`] |
| G14 | Hantu (cold speed) | UV, orbs, freezing. Speed 1.4-2.7 m/s by room temperature (faster cold). | **Frost wyrm** [`wyrm`] |
| G15 | Goryo (camera only) | EMF 5, UV, D.O.T.S. D.O.T.S. shows only on camera with nobody in the room; stays near its room. | **Lens toad** [`snapping_clam`] |
| G16 | Myling (quiet) | EMF 5, UV, writing. Footsteps and hunt noises audible only within 12 m. | **Felt owl** [`snow_slider`] |
| G17 | Onryo (flames) | Spirit box, orbs, freezing. Threshold 60%, 40% near a flame; every third blown flame starts a free hunt. | **Wick imp** [`fire_sprite`] |
| G18 | The Twins (two places) | EMF 5, spirit box, freezing. Interacts from two spots; speed 1.5 or 1.9 each hunt. | **Pair of burrs** [`spore_puff`, two] |
| G19 | Raiju (electric) | EMF 5, orbs, D.O.T.S. Near live electronics: 2.5 m/s and 65% threshold. | **Static eel** [`hover_mine`] |
| G20 | Obake (shapeshifter) | EMF 5, UV, orbs. Changes model; 75% chance prints show; rare six-finger print. | **Moult spider** [`spider`] |
| G21 | The Mimic | Spirit box, UV, freezing, plus fake orbs always. Copies another ghost's traits and switches. | **Chest-trap** [`treasure_mimic`] |
| G22 | Moroi (curse) | Spirit box, writing, freezing. Speed 1.5-2.25 base, up to 3.7 at low sanity with sight; doubles a cursed player's drain. | **Leech vine** [`carnivorous_plant`] |
| G23 | Deogen (finds you) | Spirit box, writing, D.O.T.S. Always knows where you are; 3.0 m/s far, 0.4 m/s up close; threshold 40%. | **Plod golem** [`stone_golem`] |
| G24 | Thaye (ages) | Orbs, writing, D.O.T.S. Starts at 75% and 2.75 m/s, ages with time near players to 15% and 1.0 m/s. | **Blossom husk** [`cactus_creature`] |
| G25 | Aswang | Freezing, writing, D.O.T.S. 1.53 m/s base up to 2.53 m/s; cannot kill a hider in a locker. | **Cave maw** [`alien_crawler`] |
| G26 | Dayan (motion) | EMF 5, orbs, spirit box. Threshold 45% near still players, 65% near moving ones; 1.2-2.25 m/s. | **Sway kelp** [`floating_eye`] |
| G27 | Deildegast | EMF 5, writing, D.O.T.S. 3.0 m/s down to 0.4 as props are moved; resets each hunt. | **Dust hound** [`shadow_hound`] |
| G28 | Gallu (states) | EMF 5, UV, spirit box. Normal 50%, enraged 60% and 1.955 m/s, weakened 40% and 1.36 m/s; switches on protective items. | **Rust sentinel** [`robot_guard`] |
| G29 | Kormos (sound) | Orbs, spirit box, UV. Hunts by sound: 2.21 m/s toward noise; footsteps heard at 10 m crouching, 15 m walking, 30 m sprinting; kills within 1.5 m; 70% if a player sprints nearby. | **Echo bat** [`gargoyle`] |
| G30 | Obambo (cycle) | UV, writing, D.O.T.S. Calm 10% and 1.445 m/s, aggressive 65% and 1.955 m/s; flips about every minute. | **Tide ape** [`yeti`] |

All 30 patterns are covered one to one (no group is merged), so all thresholds and speeds above are the whole catalogue.

### Other AI (our work): the teammates

Up to 3 AI teammates replace the other players. Each has a body from our people models (`h_survivor`, `h_explorer`, `s_gamer`, `s_astro`, `h_hunter`, `h_civilian`) wearing a coloured jacket.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Truck operator teammate | Stays at the van, watches the camera screens and sanity monitor, calls out sign readings by typed line, can reset the fuse box instruction. | Same AI; text lines on the HUD. |
| A2 | Scout teammate | Walks the rooms in a loop, drops tripods and motion sensors, places salt in doorways, reports temperature, EMF and orbs with a short line, stays within 12 m of one other teammate in the dark. | Same. |
| A3 | Evidence-taker teammate | Carries the writing book and spirit box into the ghost room once found, asks the question lines on a timer, records and photographs, tags signs in the shared journal. | Same. |
| A4 | Hunt behaviour (all teammates) | At the first hunt sign (lights flicker, door locks, warning line) goes to the nearest hiding spot out of line of sight, drops electronics, stays until the ghost leaves; panics in the dark below 30% sanity (random run). | Same; also turns off its flashlight when hiding. |
| A5 | Deaths | A killed teammate falls; becomes a spectator marker; the others lose 15% sanity. | Same; our "KNOCKED OUT" screen reused for the human. |
| A6 | Chat | The human's spoken words become a typed line or a key (T asks the spirit box a stock question, R says "show yourself", C calls a sign); teammates reply in short templates. | New text-line UI (section 9). |

## 6. Goals and achievements

- **Goal**: name the ghost correctly and get out alive; earn pay and XP to unlock tier II and III items and harder difficulties.
- **Win**: the right ghost kind ticked in the journal and at least one player back at the van.
- **Lose**: everyone dead or the van left with no pick; wrong pick still pays a smaller sum (memory).

**Unit 1 must-complete** (each one a check can tell is done):
- Find the ghost room (a sign reading taken in it).
- Record 3 different signs in the journal.
- Name the ghost kind correctly.
- Survive the first hunt (the human alive when it ends).
- Return to the van and leave.

**Achievement kinds (our words)**:
1. Name the creature correctly three times in a row.
2. Name it with only two signs found (reduced evidence).
3. Finish a contract on the hardest preset.
4. Finish a contract at 100% sanity.
5. Survive three hunts in one contract.
6. Survive a hunt by hiding the whole time.
7. Stop a hunt with a crucifix.
8. Stop a hunt with smudge incense.
9. Photograph the creature.
10. Film the creature.
11. Win with every teammate alive.
12. Win as the last one alive.
13. Finish solo.
14. Fill the whole media list (photos, clips, sounds).
15. Finish every optional task of a contract.
16. Finish a contract on every building size.
17. Get a team sanity of 25% or less and still win.
18. Use every cursed item kind once.
19. Raise the rank to 20.
20. Name every one of the 30 creature kinds once.
21. Name the creature correctly in the first contract.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Phasmophobia", studio and brand marks | Our own title in the record |
| Ghost names (Spirit, Wraith, Phantom, Poltergeist, Banshee, Jinn, Mare, Revenant, Shade, Demon, Yurei, Oni, Yokai, Hantu, Goryo, Myling, Onryo, Twins, Raiju, Obake, Mimic, Moroi, Deogen, Thaye, Aswang, Dayan, Deildegast, Gallu, Kormos, Obambo) | Our creature names from the table in section 5 |
| Ghost models and looks | The finished creature models named in section 5 |
| The specific maps (names, floor plans, room names) | 4 new buildings from the style rules in section 4 |
| The exact tool designs and names (EMF reader, spirit box, D.O.T.S., etc.) | Our own gadget names and shapes using our prop models (`flat_monitor`, `lantern`, `keyboard`) |
| The van and its screens layout | Our own van interior from level pieces (`cargo_container`, `computer_console`) |
| Cursed item set (spirit board, music box, tarot, circle, mirror, doll, paw) | Seven of our own objects with the same rules |
| Journal layout, ghost-type descriptions, tips | Our own text |
| Music, sound effects, the ghost's voice lines | Our sounds from `assets/sounds` |
| The money, level and unlock table | Our own numbers in a data table |
| Player character look and cosmetics | Our people models |

Not-allowed list for the building agent: no ghost names, map names or floor plans, no copy of the journal or tool art, no cursed item names, no copied unlock table, no real brand or person names.

## 8. Match against what we already have

**Read first**: the base is the **block sandbox** (survival, creatures, light, doors, saving, the level editor's block mode), which is first person: that suits this game. Rescored 30 Nov 2026: the stealth base (sight cone, hearing, light, hide spots), the stalker base (a hunter with a sanity bar), creature paths round walls, squad allies, stances and the pack shop now exist (stealth, stalker and squad run in the block sandbox too); the EMF meter, the camera bank, photography and missions are walking-sim pieces (a fixed-level house in the walking sim is the other choice). Still missing: the seven-sign readings, the journal pick, a hunt gated by average sanity, door locks and flicker, the typed-line voice.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person camera and held item | sandbox first person + `hand.cpp` | 85 | Held gadget model in the hand |
| M2 Van screens, journal, shop | security camera bank (monitor, flip feeds), pack shop | 65 | Sanity monitor and journal screens |
| M3 Walk, sprint, crouch | stances sprint and crouch, stamina | 85 | Data |
| M4 Doors and switches | sandbox doors; torches | 65 | Doors exist; add light switches and a fuse box |
| M5 Hiding in a closet | stealth hide spots | 60 | A closet you step into and shut |
| M6 Floors and stairs | block world stairs | 80 | Stairs and slabs exist |
| M7 No player weapon | (nothing to build) | 100 | Remove the melee swing in this record |
| M8 Ghost kill on contact | `survival.cpp hurt` (`lethal` data attack) | 75 | A `lethal` attack with range 1.5 m exists |
| M9 Money and shop | pack wallet and shops | 80 | Data |
| M10 Starter gadgets, 3 tiers | standin `ghost_hunt` EMF 0-5 meter (HUD only) | 45 | Seven tools as readings |
| M11 Further items (crucifix, salt, pills, mic) | standin `healing_items` (pills), level pieces | 45 | Crucifix and salt as placed pieces |
| M12 Loadout slots | 9-slot hotbar | 65 | Smaller limit as data |
| M13 Seven signs and their tools | standin `ghost_hunt` (EMF only) | 30 | Six more sign kinds |
| M14 3 signs per creature, fewer on hard | none | 5 | A creature table row (data) |
| M15 Journal and naming | none | 5 | A checklist screen and a pick list |
| M16 Ghost room | none | 5 | Pick a random room cell id at start |
| M17 Sanity meter | stalker sanity bar | 55 | Drain by room light |
| M18 Setup phase and drain scaling | extras `difficulty` | 40 | Setup timer, drain scale |
| M19 Hunt state | stalker (appears, walks to last known, catches) | 55 | Door lock, flicker, gating by sanity |
| M20 Hunt detection (sight, voice, electronics) | stealth sight cone and hearing; creature `paths` | 60 | Electronics range |
| M21 Hunt speed rules (1.7, ramp 1.65x) | creature `speed` data | 50 | Speed is data; a ramp over time is new |
| M22 Hunt cooldown, grace | `every` (attack wait) | 40 | A timer in the ghost's data |
| M23 Ghost events | extras `random_events`, triggers | 30 | Ghost events |
| M24 Interactions (throws, doors, prints) | physics bodies (`Physics::strike`) | 40 | Ghost throws |
| M25 Voice detection | conversations (choices, no typed text) | 10 | Typed lines |
| M26 Crucifix | none | 10 | A block with a radius that cancels a hunt start |
| M27 Smudge | none | 10 | Item that sets a ghost timer |
| M28 Salt | block placing | 45 | A placeable decal block; footprint mark when the ghost steps |
| M29 Cursed possessions | none | 5 | Seven props with a use effect |
| M30 Main and optional objectives | quests and missions base | 75 | Optional task list |
| M31 Photos, videos and sounds | extras_k `photography` | 50 | Video and sound captures |
| M32 Difficulty presets and custom | extras `difficulty` | 80 | Data |
| M33 Level and unlocks | character build levels, unlocks | 70 | Unlock list |
| M34 Death and spectating | extras_c `spectator-camera` (logic only) | 50 | Hook in |
| M35 Blood moon, weather | weather (looks only) | 30 | Speed modifier |
| M36 Save profile | sandbox save, `levels.json` | 55 | Profile file |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| G1 Baseline hunter | stalker + stealth senses | 60 | Ghost-room home, hunt gating |
| G2 Salt-ignoring | none | 10 | Flag in data |
| G3 Look-drain / photo vanish | stalker look check (`freeze` cone) | 40 | Drain on look, photo vanish |
| G4 Multi-item thrower | none | 5 | Needs thrown props |
| G5 Single-target hunter | creature `target` is the player | 30 | Pick one of the team |
| G6 Fast at range, fuse box | speed data | 25 | Speed switch by state |
| G7 Darkness threshold | stealth light `zones` | 45 | Threshold from room light |
| G8 Slow then sprint on detect | stealth alert then the creature's chase speed | 55 | Two speeds on a notice flag |
| G9 Shy | none | 25 | A room-occupied check |
| G10 Aggressive any sanity | `hostile` | 50 | Data |
| G11 Door closer | doors exist (player placed) | 25 | Creature closes door blocks |
| G12 Visible active | none | 20 | More events, no mist |
| G13 Voice-triggered | none | 5 | Needs typed-line voice (M25) |
| G14 Temperature speed | none | 10 | Needs room temperature value |
| G15 Camera-only | none | 5 | Needs gadget logic |
| G16 Quiet | stealth `hear` ranges | 40 | Hear range data |
| G17 Flame blower | torches are blocks | 25 | Creature removes light blocks |
| G18 Twins | pack creatures (`shadow_hound`) | 25 | Two bodies, shared state |
| G19 Electric speed | none | 15 | Near gadget in use |
| G20 Shapeshifter | motion sets only | 5 | Swap models at run time |
| G21 Mimic | none | 5 | Copies another row at run time |
| G22 Curse | none | 5 | A status on the player |
| G23 Finds you always | notices within 16 m through walls | 55 | Remove range; slow when near |
| G24 Aging | none | 10 | A timer lowering threshold and speed |
| G25 Cannot kill hiders | stealth hide spots (unseen) | 40 | No kill in a locker |
| G26 Motion reactive | stealth hearing by player speed | 30 | Track player speed |
| G27 Prop-move slow | none | 5 | Count of moved props |
| G28 State machine | boss attack data | 15 | States on a timer |
| G29 Sound hunter | stealth hearing; stances `noise` by stance | 50 | Join noise to the hunter |
| G30 Calm/aggressive cycle | `neutral` anger (20 s) | 30 | Timed flip |
| A1-A4 Teammate roles (operator, scout, evidence-taker, hider) | squad allies (follow, hold, attack orders) | 40 | Four role goal loops |
| A5 Deaths of teammates | squad downed and revive | 50 | Spectator marker |
| A6 Chat lines | conversations | 30 | Teammate lines |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 Map count (4 of ours) | village (1 cluster of huts) | 15 | Four hand-built houses |
| L2 Map sizes (10-69 rooms) | block editor fill and place | 45 | Hand-building time |
| L3 Structure (van outside, fuse box, loops) | none | 20 | Level design plus actors |
| L4 Hiding spots | stealth hide spots | 60 | See M5 |
| L5 Pacing and run length | none | 40 | Data timers |
| L6 Progression gates | character build levels | 60 | Unlock list |
| F1 Tone and settings | PS1 look, darkness, torches | 70 | Fits well; ambience `dungeon`/`room` exist |
| F2 Cosmetics | head/hair swaps | 70 | Data |
| F3 Weather | weather (looks only) | 30 | Rain missing |
| F4 Solo and co-op | squad `co-op-bot` allies | 70 | Co-op is AI allies, not network |
| F5 Pause menu, options, sound | `pause_menu`, 54 sounds | 85 | Fits |

| L7 Unit 1: small family home, about 12 rooms on 2 floors, easiest preset | fixed house + stalker + stealth + `ghost_hunt` meter + squad allies | 45 | Waits for the sign and journal core |

Counts: 36 mechanics + 36 AI (30 ghosts + 6 team rows) + 12 features = 84 rows. At 80 or more: M1, M3, M6, M7, M9, M32, F5 = 7 of 84 (8%) (was 4 of 83, 5%, before the 30 Nov rescore).

## 9. To build (everything under 80)

**Code**
1. Ghost AI core: one ghost with a room, hunt state with gating by average sanity and cooldown, three senses (sight ray, voice by typed line, electronics) and a path that does not stick on walls (lifts M17-M22, G1-G30; the biggest block).
2. Sanity meter and darkness drain, setup phase and difficulty multipliers (lifts M17, M18, M32).
3. Gadget and evidence system: seven signs, per-creature three-sign rows, tools that read them, journal and naming (lifts M10, M13-M16, G-all).
4. Hiding, door lock, light flicker and fuse box (lifts M4, M5, M19, M23).
5. AI teammates with four role goal loops and hide-in-hunt behaviour (lifts A1-A5).
6. Typed-line voice: key presses that ask the spirit box, the ghost reacting to stock phrases, teammate lines on the HUD (lifts M25, A6, G13).
7. (Built since: sprint, crouch and stamina; M3 now 85.)
8. Protection items and cursed items (lifts M26-M29).
9. Objectives list, money, shop, rank unlocks, capture events (lifts M2, M9, M30, M31, M33).
10. Throwable props or scripted prop throw (lifts M24, G4).
11. Moving a creature model between states: shape swap, two-body twins (lifts G18, G20, G21).

**Model / art**
- Four house builds from level pieces; a van interior; 8 gadget models (reuse `flat_monitor`, `lantern`, `keyboard`, `webcam`, `headphones`, `potion_bottle`); 7 cursed props (reuse `coffin`, `candelabra`, `picture_frame`, `plush_toy`, `book_stack`) plus a closet and a fuse box.
- picture wanted: an interior of a dim two-storey house with a hallway, a closet and a van outside, as a layout reference for the first building.
- picture wanted: the van interior with a camera wall, as a screen layout.

## 10. Not verified

- Looked up: Wikipedia (release, 4 players, ghost count 29 or 30, 7 evidence kinds, 3 per ghost, sanity rules, crucifix, 8 starter tools, about 17 maps, 7 cursed items, voice, perfect media game 5/5/3); Fextralife (equipment table with tiers and levels, optional objectives list and pay); blueprintedgaming (all 30 ghost rows, thresholds, speeds, evidence); a community cheat sheet (drain multipliers, setup times, grace, cooldown, ranges, cursed-item sanity numbers, map room counts); web-search summaries (crucifix ranges and charges, smudge, salt, pills, ghost events and touch cost). About 85 numbers.
- Still from memory: sprint numbers, the 3 hand slots, hunt duration by map size, event cooldowns, hiding spot counts, contract length, cursed item names for the spirit board and music box, penalty for a wrong pick, prestige, weather list. Where used they carry "(memory)" or are in this list.
- Conflicts seen: crucifix range 3, 4 or 5 m and one or two charges; smudge duration 3-6 s versus 90 s; Moroi top speed 3.7 or 3.71; Demon 70% or 100%. The 70% and 90 s forms are used.
- Our side: WHAT_WE_HAVE only; no code opened.
- Deepen pass 30 Nov 2026: a web search (GameSpot, Destructoid, ProGameGuides, GameRevolution summaries) for unlocks: difficulty levels 10 / 20 / 30 / 40 per GameSpot (others give 10 / 15 or 20), medium maps at level 5 and large at 10 in an older guide; no source named the first small map or a training mode. New (memory) facts: unit minutes, the order of map kinds in units 2-3, the small farmhouse in unit 2.
- Rescored 30 Nov 2026 against WHAT_WE_HAVE (stealth, stalker, squad, stances, pack shop, camera bank, standin ghost_hunt and healing items, extras difficulty, photography, spectator, missions, character levels): 35 rows, 5% -> 8% (with the new L7 row).
- For the owner: the Mimic and "ghost passes through walls" are signature behaviours; the mechanics are kept and the look changed. Our creatures cannot pass through walls and have no pathfinding, a real risk for a hunt that must follow the player round a house.
