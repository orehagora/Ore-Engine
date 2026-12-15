# Breakdown: Kirby's Adventure (1993, single player, NES original)

Facts came from Wikipedia and Wikirby (the game page, copy ability page). Our side comes from `library/titles/WHAT_WE_HAVE.md`.
Numbers not found are marked "(memory)". The NES game only; the 2002 remake adds things not counted here.

## 1. Core idea

A bright side-scrolling platformer where the hero never fights with a weapon of his own: he floats, inhales an enemy and either spits it back as a projectile or swallows it and takes its power as a "borrowed ability" until he is hurt. Short stages end at a goal, each world ends at a boss, and the whole game is gentle (floating makes most jumps safe) but deep in how many powers there are. Remove the inhale-and-borrow loop or unlimited floating and it stops being this game.

## 2. Mechanics

### Camera and view
- **Side-scrolling 2D**: stages scroll sideways, some vertically (memory); no zoom.

### Movement
- **Walk and run**: run by pressing a direction twice (Wikirby).
- **Jump**: A button; also swims in water (Wikirby).
- **Float / fly**: press up to inflate and fly; no attack while flying; exhaling ends the flight and the puff can hurt enemies or break blocks (Wikipedia).
- **Squat and slide**: down squats (or swallows); down plus a button slides (Wikirby). Dash and slide are new to this game.
- **Climb ladders and enter doors**: press up (Wikirby).
- **Water**: swimming with the jump button; a water-gun move exists (Wikirby).

### Combat and abilities
- **Inhale**: hold the attack button to pull in enemies and objects; inhaling several makes the spit hit harder (Wikipedia).
- **Star spit (air bullet)**: spit what you hold as a star-shaped projectile; damage grows with what was inhaled.
- **Swallow**: press down with a held enemy: if it has an ability, you copy it; otherwise nothing (memory for no-ability case).
- **Copy abilities**: 24 standard plus a special end-game one (Wikirby). Kinds: spin and body attacks (wheel, ball, stone, hi-jump, UFO), thrown and bladed (cutter, sword, throw, hammer, needle), elemental (fire, ice, freeze, spark, beam, laser, light, tornado), sound and screen (mike, crash), utility (parasol, sleep, backdrop). Attack numbers not looked up.
- **Loss of ability**: taking damage drops it as a star that bounces away; you can inhale it again before it disappears; you can also drop it on purpose with Select (Wikirby).
- **Mix roulette**: swallowing two or more ability enemies at once starts a roulette that picks a mixed result (Wikirby).
- **Touch damage**: enemies hurt by contact (memory).
- **Boss bars**: bosses have a visible health bar (memory).

### Items and health
- **Health**: a bar of vitality units; unit count (memory: 6). In the 100% bonus game Kirby has 3 health points and cannot save (Wikirby).
- **Healing food**, an **invincibility candy**, an **ability star**, a **warp star**, **1-ups** (Wikirby names the items). Heal amounts (memory).
- **Lives**: running out is game over; sub-games and a level-end timing bonus can give extra lives (Wikipedia, search). Starting number (memory).

### World and saving
- **Hub and doors**: stages are played in order; other doors lead to bonus areas (museums with an ability, arenas with a mid-boss, sub-games). Big switches open extra content; finished stages can be revisited for 1-ups or an ability (Wikirby).
- **Sub-games**: 3 (a crane-grab game, a quick-draw duel, an egg-catching game). Each door is boarded up after you play it.
- **Saving**: automatic after each level (Wikipedia); 100% unlocks the bonus game and a boss-only mode.

## 3. Themes and features

- Seven themed worlds in a sweet-names-in-the-landscape style (fields, ice, castle-block, night-grape, sky and sea, rainbow-sky); then a final dream place with one fight. Worlds are named after foods; our worlds get different names and themes.
- Cheerful, soft colours, round characters, one tune per world (memory).
- Features: ability museums, arenas, bonus sub-games, hidden doors, a 100% unlock, a mid-boss rematch mode (memory).
- Tone: playful, easy to start, long tail of secrets.

## 4. Level layout and count

- **Worlds**: 7 plus a last single-boss place: 8 "levels" (Wikirby). Each after the first opens when the previous boss falls.
- **Stages**: Wikipedia says 41; Wikirby's per-world table adds up to 46 numbered stages (5, 6, 7, 7, 7, 7, 7). The counts differ by source (maybe the sources count bonus areas differently); I use 41 to 46.
- **Layout style**: a hub map per world with numbered stage doors, each stage a short horizontal run broken into rooms linked by doors and pipes, ending with a goal that pays a bonus; one mid-boss arena per world on average (8 mid-bosses in total, so some worlds have more than one or none), then a boss door. Pace: easy start, ability pickups, a mid-boss, then the world boss.
- **Gates**: the previous world's boss; big switches; a required ability to open some secret doors (memory).
- **Run length**: not looked up (memory: about 3-5 hours).

## 5. Everything with AI

Behaviour numbers (health, speed) were not found; the mechanics below are in kinds. Health: "light" = defeated by one star spit or one hit (memory). Replacement keeps the same pattern, new look.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Basic walker (a round little walker, the most common) | Walks in one direction, turns at walls or edges; touch damage; light; can be inhaled; gives no ability. | **Buttonfoot** [`snow_slider`, tinted tan] |
| E2 | Spitting walker | Walks, then stops and fires a short beam or ball at close range; gives a beam ability. | **Sparkle spitter** [`spore_puff`] |
| E3 | Flame hopper | Hops and breathes fire in a short line; gives a fire ability. | **Cinder hopper** [`fire_sprite`, grounded] |
| E4 | Boomerang thrower | Throws a returning blade, then walks; gives a cutter ability. | **Fin thrower** [`goblin`, throws a fin disc] |
| E5 | Sword and blade knights | Walk and slash when near; the blade kind jumps; give a sword ability. | **Twig knights** [`haunted_armour`] |
| E6 | Slow flier on a wave | Flies in a smooth wave across the screen, light. | **Wave drifter** [`bat`, tinted blue] |
| E7 | Dive-bomber birds | Hover, then swoop at you and return; light. | **Needlebeak** [`bird`, tinted] |
| E8 | Homing sparky ball | Sits, then hops toward you; zaps in a radius; gives a spark ability. | **Static puff** [`spore_puff`, tinted yellow] |
| E9 | Cold walker | Walks; chilling breath freezes a zone; gives an ice ability. | **Frost waddler** [`snow_slider`] |
| E10 | Rolling rocks and stone walkers | Walk then fall heavy; invulnerable to inhale while hard (memory); gives a stone ability. | **Pebblehop** [`rock_small`] |
| E11 | Bomb dropper | Walks then throws a bomb in an arc; gives a bomb-type ability (memory). | **Pot lobber** [`imp`] |
| E12 | Hammer thrower | Spins and throws a hammer in an arc; gives a hammer ability. | **Mallet crab** [`crab`] |
| E13 | Spiked sitter | Sits, spiked; hurts on touch; gives a needle ability. | **Quillback** [`cactus_barrel`] |
| E14 | Small flying saucer | Hovers back and forth; fires a beam down; gives a UFO ability. | **Pollen saucer** [`tiny_ufo`] |
| E15 | Wheel and ball rollers | Speed along the floor and bounce; gives a wheel ability. | **Cogroller** [`wheel_sentry`] |
| E16 | Umbrella floater | Drifts down slowly with a parasol; gives a parasol ability. | **Leaf drifter** [`jellyfish`] |
| E17 | Invulnerable hazards | Float or swing on a pattern and cannot be inhaled; only avoided. | **Spike orb** [`hover_mine`] |
| E18 | Water swimmers | Swim in a line in water levels; some bite. | **Reed fish** [`fish`] |
| E19 | Tornado twirler | Spins along the ground, pulling you; gives tornado. | **Dust spinner** [`sand_worm`, small] |
| E20 | Sleeper | Stands still asleep; wakes when close; gives a sleep ability. | **Mossnapper** [`snapping_clam`] |
| E21 | Singing mic enemy | Sings a screen-wide sound; gives a mike ability. | **Chime beetle** [`giant_beetle`] |
| E22 | Fixed turret and block enemies | Stationary shooters in wall slots, blocks that fall when you pass. | **Wall nozzle** [`turret`] |
| MB1 | The 8 mid-bosses (a mix of walkers, jumpers, giants, a rolling turtle, a clock, twin throwers) | Fight in a closed arena; each has 2-3 attack patterns with visible tells; has a health bar; gives its own ability when swallowed afterwards (memory). | **Arena guards** (8: [`giant_beetle`] large, [`stone_golem`], [`armoured_ogre`], [`sewer_gator`], [`mech_walker`], [`yeti`], [`scorpion`], [`orc_brute`]) |
| B1 | World 1 boss (a big tree: stationary, drops apples and blows wind) | Stationary; attacks from fixed points; hit it with fallen items. | **Old toadwood** [`carnivorous_plant`, huge] |
| B2 | World 2 boss (a painter on a roller) | Rolls across the screen, then drops paint; two moves. | **Lampcrab** [`crab`, huge] |
| B3 | World 3 twin bosses (sun and moon) | Two bodies with rhythmic dives and beams; shrink as damaged (memory). | **Twin lanterns** [`fire_sprite`, `ice_elemental`] |
| B4 | World 4 flying boss (a cloud and its small copy) | Hovers, fires bolts and spawns minions; swoops. | **Thundermoth** [`wasp_swarm`, huge] |
| B5 | World 5 boss (a giant mole) | Digs, throws rocks, leaps; restores health on defeat in the Japanese version. | **Burrowbeast** [`snow_slider`, huge] |
| B6 | World 6 boss (a masked knight on a ship) | Duel: dashes, tornado-slash, fly; ability duel. | **Hollow duelist** [`haunted_armour`, caped] |
| B7 | World 7 boss (a king with a hammer) | Big hammer slam with shock waves, jump-slam, and a dash. | **Crown stomper** [`orc_brute`, huge, crowned] |
| B8 | Final boss, two forms in a dream space | Form 1: floating enemy firing star bolts and summoning; form 2: a boss with an eye and a big beam; you use a special ability on the last form. | **The Hollow Lamp** (new model: huge floating lantern with a crack and an open eye) |

Note: the game has no allies besides the hero and the hero's helper in the last fight (a rescued character; memory).

## 6. Goals and achievements

- **Win**: beat all seven world bosses, restore the stolen item, defeat the final dream boss. **Lose**: lose all lives; progress saves after each level.
- Achievement kinds:
  1. Finish each of the 7 worlds (7).
  2. Beat the final boss.
  3. Copy 10 different abilities.
  4. Copy all 24.
  5. Finish a stage without taking damage.
  6. Fly across a whole stage without touching ground.
  7. Win each of the 3 sub-games.
  8. Take every museum's ability.
  9. Find every secret door in a world.
  10. Mix two abilities.
  11. Beat a mid-boss without losing your power.
  12. Collect 99 stars (memory: no star count).
  13. Finish at 100%.
  14. Beat the bonus game.
  15. Collect an extra life in each world.
  16. Defeat a boss in under a minute.
  17. Hit a boss with a spat enemy.
  18. Rescue an ability star after a hit.
  19. Use up a whole food bar.
  20. Finish without a copied power.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The hero (round pink floater), his name, look, face | New round hero: a pale blue puffball with stubby arms (new model, owner's character slot) |
| Every enemy and boss name and look (section 5) | Section 5 names and models |
| World names (the food-named worlds) and the stage titles | New worlds, e.g. meadow, cold coast, lantern town, tide flats, cloud bridge, ember sky, last dream; names to be written |
| Story: a stolen star rod, a fountain of dreams, a dream-eating villain | New story by the owner |
| All stage layouts, secret doors and mini-game designs | New stages built from rules in section 4 |
| Ability names and moves as a list (the 24) | A different list of up to 24 abilities with different names; generic ones like fire, ice, sleep may stay |
| Music | Our own tracks (`assets/sounds`) |

Not-allowed list: no original names, designs, stage layouts, music, the exact ability list, or the villain.

## 8. Match against what we already have

Base: **walking sim** (`engine/game/game.cpp`: third-person, fixed levels, goals, `next` chain) is the nearest for a stage-based game; combat, health and creatures that fight are only in the **block sandbox** (first person). The side-scroll record fields (`cam.offset` to the side, `mover.lock`) exist but no record uses them.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side-scroll camera | `cam.offset` + `mover.lock` | 40 | Side offset, add look-ahead and bounds |
| M2 Walk and run | walking sim mover | 60 | Add double-tap run |
| M3 Jump | 1 m jump | 70 | Tune |
| M4 Unlimited float flight | none | 5 | New state |
| M5 Inhale | none | 10 | New pull cone |
| M6 Swallow and star spit | bow arrows hit creatures | 25 | Reuse arrow flight |
| M7 Air puff | none | 10 | New |
| M8 Take an ability | none | 5 | New state on the player |
| M9 24 abilities | `attacks` data shapes, sandbox only | 8 | Each a data attack, plus moving to the walking sim |
| M10 Ability loss and star | none | 0 | New |
| M11 Mix roulette | none | 0 | New |
| M12 Slide, dash | none | 5 | New |
| M13 Swim | flowing water only | 30 | Swim in a walking sim water record |
| M14 Vitality bar | health 20 points, sandbox | 55 | Move to the walking sim, change size |
| M15 Lives, game over | none | 10 | New |
| M16 Healing food | food items | 35 | Walking sim needs health |
| M17 Invincibility candy | none | 5 | Timer in `hurt()` |
| M18 Touch damage and knockback | knockback on player | 45 | Contact hurt |
| M19 Doors to bonus rooms | placed doors | 25 | Room swap |
| M20 World hub and unlock order | `next` chain | 30 | Hub scene |
| M21 Sub-games | none | 5 | New |
| M22 Autosave per level | `levels.json` | 55 | Same |
| M23 Breakable blocks, switches | lever | 20 | Breakable |
| M24 Warp star | none | 15 | Teleport to next area |
| M25 Level-end bonus | none | 5 | New |
| M26 100% unlock | achievements | 20 | Unlock logic |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Basic walker | wander 1.5 m only in walking sim; hostile in sandbox | 35 | Patrol with edge turn (cliff check exists in sandbox) |
| E2 Spitting walker | ranged | 40 | Short beam |
| E3 Flame hopper | data attacks | 30 | Add hops, fire strip |
| E4 Boomerang thrower | ranged bolt only | 25 | Returning shot |
| E5 Sword knights | hostile melee | 35 | Slash arc |
| E6 Wave flier | flyers only dragon | 20 | Sine flight |
| E7 Dive-bomber | none | 20 | Swoop |
| E8 Hopper sparker | area attack | 30 | Add hop |
| E9 Cold walker | none | 20 | Freeze state |
| E10 Stone walkers | hostile | 30 | Armoured |
| E11 Bomb dropper | area attack | 30 | Add lobbing |
| E12 Hammer thrower | ranged | 30 | Arc |
| E13 Spiked sitter | static creature | 35 | Touch hurt |
| E14 Small saucer | none | 20 | Hover |
| E15 Roller | none | 15 | Rolling body |
| E16 Floater | none | 15 | Drift |
| E17 Invulnerable hazard | none | 25 | `hover_mine` harms by touch |
| E18 Swimmers | none | 10 | Water record |
| E19 Spinner | none | 15 | Pull force |
| E20 Sleeper | none | 20 | Sleep trigger |
| E21 Singer | none | 10 | Screen effect |
| E22 Turret and falling blocks | `turret`, bolts | 40 | Fixed shooter |
| MB1 Mid-bosses | `_boss` code, no creature uses | 30 | Arena fight |
| B1 Tree boss | none | 20 | Fixed shooter boss |
| B2 Roller boss | none | 15 | New |
| B3 Twin bosses | none | 10 | New |
| B4 Flying boss | dragon | 25 | Flyer |
| B5 Digging boss | none | 15 | New |
| B6 Duel boss | none | 15 | New |
| B7 Slam boss | `slam` attack | 30 | Add shock wave |
| B8 Two-form boss | none | 10 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 7 worlds, 41-46 stages | `next` chain | 25 | Many fixed levels |
| F2 Hub and numbered doors | none | 15 | New |
| F3 Stage goal and bonus | goal LEVEL CLEAR | 60 | Pay a bonus |
| F4 Rooms joined by doors | none | 15 | Door travel |
| F5 Hidden doors and secrets | gates, notables | 20 | Hidden |
| F6 Cheerful look | PS1 renderer | 55 | 3D side view instead of sprites |
| F7 Sound | 54 ids | 50 | Add tracks |
| F8 Level editor | models only | 20 | Add enemy placement |
| F9 HUD (bar, lives, ability icon) | text label only | 20 | New HUD in walking sim |

Counts: Mechanics 26 + AI 31 + Features 9 = 66. At 80 or more: 0 of 66 (0%).

## 9. To build (everything under 80)

Code
1. Combat and creatures in the walking sim (or a side-view mode): health, touch damage, enemy patrol and shots, placed enemies (M14-M18, E1-E22, MB1, B1-B8).
2. Inhale, swallow, star spit, copy abilities with loss and star, mix (M5-M11, M9).
3. Floating flight, slide, dash, swim (M4, M12, M13).
4. Side-scroll camera with bounds and look-ahead (M1, M2).
5. Hub, doors, warp, sub-games, level bonus, 100% logic (M19-M21, M24-M26, F2-F5).
6. HUD with bar, lives and ability icon (M14, M15, F9).

Model / art
- New hero model; new models for Pollen saucer, Hollow Lamp; recolours of listed models.
- Picture wanted: a side-view stage mock-up with a hub map, for the stage editor.

## 10. Not verified

- Looked up: Wikipedia (7 worlds / 41 levels, release years, inhale and float, minigames, autosave, story), Wikirby (8 levels and stage counts per world, 8 bosses plus 8 mid-bosses, 24 abilities plus the special one, controls, ability loss, mix roulette, sub-games, 100% mode with 3 health, items named).
- Conflict: stage count 41 (Wikipedia) versus 46 (Wikirby table).
- From memory: vitality units, starting lives, heal amounts, enemy health, which enemy gives which ability, enemy movement details, boss patterns in detail, run length, vertical scrolling.
- Project: all from WHAT_WE_HAVE; no code read.
- Flag for the owner: the swallow-and-copy mechanic is the game's trademark; mechanics kept, hero and powers renamed.
