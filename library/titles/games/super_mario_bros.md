# Breakdown: Super Mario Bros. (1985, single player, side-scrolling levels)

Facts: Wikipedia and Super Mario Wiki (rules, scoring, enemies), the "smbpedia" movement notes and Data Crystal notes (physics, in subpixels), TASVideos (engine facts). Gaps are marked "(memory)".
Our side: `library/titles/WHAT_WE_HAVE.md` only. Original release only; the later "second quest" is noted but not covered.

## 1. Core idea

You run and jump right through a scrolling level of ground, pipes, floating blocks, pits and walking enemies, against a countdown, and reach a flagpole. Jump height depends on how long the button is held; running makes you faster and jump farther. Landing on an enemy kills or stuns it; touching it hurts. Question blocks give coins and power-ups that change your size and powers. Eight worlds, each ending at a castle boss. Remove the momentum-based run and variable jump, or stomping, and it is no longer this game.

## 2. Mechanics

**Camera and view**
- **Side-scroller camera**: scrolls right as you pass the middle of the screen; never scrolls back left.
- **Level length**: about 200+ tiles long in a ground level (memory).

**Movement**
- **Walk and run**: speed is counted in sixteenths of a pixel per frame. Walking caps at 24 (1.5 px/frame, about 90 px/s); holding the run button caps at 40 (2.5 px/frame, about 150 px/s). Turning around doubles the braking.
- **Variable jump**: launch speed and gravity depend on how fast you are going; holding the button keeps the rise gravity lower, so a held jump goes higher. Fall gravity is much stronger than rise gravity. (Tile = 16 px.)
- **Enemy bounce**: stomping bounces you up by a small fixed kick (3-4 units).
- **Swimming**: in water levels you swim with button presses; weaker gravity; speed capped lower (24 in water).
- **Springboard**: a spring that launches you higher if you press jump at the moment of full compression; red spring -12 with the button held, -7 otherwise.
- **Pipes**: down on a marked pipe enters it (bonus room, warp, or level exit).
- **Walk off ledges**: no ledge grab, no wall jump.

**Combat and powers**
- **Stomp**: landing from above kills or stuns most walkers; stomping on a flame-spitter, spiked or plant-like enemy hurts you instead.
- **Shell kick**: a stomped shell-carrier becomes a shell; touching it sets it sliding; it kills what it hits and chains points.
- **Size states**: small (one hit kills), big (twice as tall, breaks bricks, one hit shrinks you), fire (shoots bouncing fireballs; hit shrinks you to small).
- **Fireballs**: two on screen at once (memory); bounce along the ground and kill most enemies, except shell-backed and cannon-shot ones.
- **Star**: about 10 seconds of invincibility; touching enemies kills them.
- **Hit and flash**: after a shrink you flash and cannot be hurt for a short time (memory: about 2 s).

**Resources and scoring**
- **Coins**: 200 points each; 100 coins give one extra life.
- **Items touched**: 1,000 points each.
- **Enemy points**: little walker 100, shell walkers 100, winged shell walkers 400, spiny and egg 200, plant 200, swimmers and bullet kind 200, thrower 1,000, boss by fireballs 5,000; consecutive stomps and shell chains rise in value and end in an extra life (ladder values from memory).
- **Flagpole**: higher grab = more points, top 5,000; castle fireworks 500 each if the timer ends in 1, 3 or 6.
- **Lives**: start with 3 (memory); extra from 100 coins, hidden green mushroom blocks, long shell chains, and long stomp chains; game over restarts the world, keeping you in the same world.

**World rules**
- **Timer**: counts down from 400 (about 160 s of play), music speeds up under 100; at 0 you lose a life. Time left at the end becomes bonus points.
- **Pits**: falling costs a life; castle pits show lava, cosmetic only.
- **Bricks and question blocks**: bump from below; small Mario bumps, big Mario breaks bricks; question blocks give coins or items; some bricks hold many coins for a short time.
- **Hidden blocks**: invisible blocks hold coins or 1-ups.
- **Moving lifts**: flimsy ones that fall when stepped on; balance lifts that tilt as a pair; looping lifts.
- **Fire bars**: rotating chains of fireballs, usually 6 long, sometimes 12.
- **Warp zones**: pipes in hidden rooms skip to later worlds; one early secret leads to worlds 2-4; others later (counts from memory).
- **Hard mode**: after beating the game once, a second run swaps in tougher enemies (a harder shell-beetle in place of the walker) and more of them.

**Saving and UI**
- **HUD**: score, coin counter, world number, time at the top; lives on the world intro screen. No saving.
- **Sounds**: jump, stomp, coin, power-up, 1-up, pipe, fireball, flag, death; music per level type, quicker when time is low.

## 3. Themes and features

- Bright cartoon fantasy, overground, cave, underwater, sky and castle moods.
- One mode; second quest is a harder repeat.
- Secrets: hidden blocks, warp rooms, coin rooms, a "minus" glitch world (a bug, not designed).
- Tone: friendly, fast, readable.

## 4. Level layout and count

- 8 worlds with 4 levels each = 32 levels; the fourth of every world is a castle with a boss at the end.
- Level types (with counts from the wiki): ground 13, athletic (high platforms, trees, lifts) 7, underground 2, underwater 2, castle 8.
- Flow: a ground start, a middle section with a bonus pipe, a goal flagpole with a small castle; each world raises danger, repeats earlier ideas, adds one new one.
- World 1 stage 1 is a tutorial built on repetition and escalation (hazards are met safely first); we can use that teaching style but not its layout.
- Rules: one-way scroll; no backtracking; checkpoints (a mid-level restart point) exist (memory).
- Run length: about 2-3 minutes a level, about 1-1.5 hours for a full clear with deaths.
- Gates: none other than finishing the level; hidden warps skip worlds.

## 5. Everything with AI

Health/damage: nearly all light (one hit, a stomp or a fireball); the boss is the exception.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Little walker (the first enemy) | Walks toward you at slow constant speed; turns at walls; walks off ledges; one stomp or any hit kills; 100 points; flattens | **Burrow rat** [`rat`]: low pear-shaped rat that trots; flattens when stomped. |
| E2 | Shell walkers, green and red | Green turns only at walls and walks off ledges; red also turns at ledge edges; stomp = shell; a shell slides on kick, kills enemies, chains points; shell wakes after a few seconds (memory); 100 points | **Shieldback** [`giant_beetle`]: low beetle with a domed shell; the shell slides when kicked; red-banded ones turn at ledges. |
| E3 | Winged shell walkers | Bounce or fly up and down on a fixed path; a stomp removes the wings and leaves an E2; 400 points | **Winged shieldback**: new model, [`giant_beetle`] with small wing flaps. |
| E4 | Beetle that fireballs cannot hurt | Slow walker; stomp makes a shell; immune to fireballs; replaces E1 in the hard mode; 100 points | **Stone clam** [`crab`]: low flat crab that hides under its shell; immune to fire. |
| E5 | Spiked walker and its egg | Egg thrown from above, hatches on landing into a spiked walker that cannot be stomped; best killed by fire; 200 points | **Thorn pup** [`spore_puff`]: warty puffball with spikes; hatches from a seed pod. |
| E6 | Cloud-riding thrower | Floats along the top, tracks you, drops the eggs; respawns when killed; stops at the flag; stomp or fireball kills; 200 points | **Stray kite** [`tiny_ufo`]: small saucer that tracks you and drops pods. |
| E7 | Pipe plant | Rises from a pipe on a set interval; stays down if you stand on or next to that pipe; stomping hurts you; fireballs kill; 200 points | **Jar snake** [`snake`]: a serpent rising from a clay-jar-looking pipe; same timing rules. |
| E8 | Hammer thrower | Appears in pairs; hops between block rows; throws hammers on an arc; chases you if you stay on screen long; 1,000 points; dies to stomp or fire | **Clay goblin** [`goblin`]: small goblin hurling mallets in an arc. |
| E9 | Cannon and its bullet | The cannon does not fire when you are on or next to it; fires a straight flier that fires at a set height; fireballs do nothing; stomped bullets die; 200 points | **Dart cannon** [`cannon`] and **iron dart**: new model, a flying iron dart. |
| E10 | Red and grey swimmers | Swim along a set line at two speeds (the grey one is faster); only fireballs or a star kill them; 200 points | **Eel fry** [`wyrm`] scaled small, tinted orange and grey. |
| E11 | Erratic squid swimmer | Swims in jerky jumps toward you; dies to fireballs; 200 points | **Bell jelly** [`jellyfish`]: pulses toward you. |
| E12 | Lava jumper | Leaps straight up from lava at a fixed spot, falls back; cannot be killed | **Slag spark** [`fire_sprite`]: leaps out of slag in castle pits. |
| E13 | Fire bar | Rotates a chain of 6 (sometimes 12) fireballs around a fixed block; touch hurts; cannot be killed | **Ember chain**: new model, a ring of spinning glow beads. |
| E14 | Fake boss | Walks back and forth and jumps on the bridge; breathes flames (worlds 1-5), throws hammers (worlds 6-7); dies to the axe or five fireballs, revealing a small creature (5,000 points) | **Stone bellower** [`armoured_ogre`]: round-bellied ogre on a bridge. |
| E15 | The real boss (world 8) | Same moves as E14 and both flame and hammers; dies to the axe or fireballs | **Bellower king**: same model tinted dark red, with a crown spike. |
| E16 | Rescued figure at each castle | Stands at the end; tells you it is elsewhere in worlds 1-7 (a "fake" gag); in world 8 tells you the game is won | **Garden keeper** [`s_granny`] ; not in combat. |
| E17 | Mushroom retainers | Appear only at the end of castles as the rescued; no AI | **Moss gnome** [`s_gremlin`] |
| E18 | Platform lifts | Not creatures but AI-like movers: balance pair, falling, looping; set speeds | **Cart planks** [`platform_floating`] |

Player replacement: **Hatted courier** [`s_worker`] (hard hat, small) for small state, same model scaled up 2x for big.

## 6. Goals and achievements

- Goal: reach the flagpole of each level, beat each world's castle, reach and defeat the final boss. Lose: out of lives.
- Achievements: finish level 1; collect 25 coins; collect 100 coins (extra life); grab a power-up; grow big; become fire; stomp 5 enemies in a row; use a shell to kill 3 enemies; grab a star and kill 3 enemies with it; reach the flag top; finish a level with 200 seconds left; finish a world; find a hidden block; use a warp; reach world 5; defeat a castle boss with fireballs; reach the castle without losing a life; finish the game; finish the game without warps; finish the game in the hard second run; finish with 10 or more lives.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Super Mario Bros." and the hero, brother, villain, princess and retainers | **Tumble Courier**, the **Hatted courier** hero, a boss called **Bellower**, **Garden keeper** at the end (`library/prompts.json` record) |
| Every enemy and boss in section 5 | Section 5 replacements |
| Question block, brick block, mushroom, flower, star, 1-up, coin look | **Gift crate**, **plank block**, **stout power-fruit** [`fruit_apple`], **spark bloom**, **comet star** [`star` is generic; recolour], **green sprout**, **coin** [`coin`] |
| Pipes in green | **Clay jars** or **stone chimneys** (recolour) |
| Flag and castle | **Banner mast** [`checkpoint_flag`], **hill fort** [`gate_tower`] |
| Music themes and sound effects | Our `music_walk` and `coin`, `powerup`, `jump`, `checkpoint`, `game_over`, `level_clear` sounds |
| The level layouts of any named stage | Our own generated or hand-placed levels |
| The 1-1 layout and warp-zone positions | Own warp placement; do not copy the first stage |

Not-allowed list: all names; the overalls-and-cap silhouette; the mushroom-with-spots power-up look; the fake-boss-reveal gag as drawn; the exact stage layouts; music; pipe and flag looks; the 1-1 level in any form; the "minus world" glitch.

## 8. Match against what we already have

Base it would run on: Walking sim (fixed levels, `mover` with a locked axis, `next` chain, pickups, solid boxes); no enemies, health, or physics there. The block sandbox's creature AI and damage would have to be moved over (50 at most).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side-scroll camera | `cam.offset` to the side with `mover.lock` | 45 | No scroll bounds, no one-way scroll, no look-ahead |
| M2 Walk and run | walking `mover` speed 4, accel 30 | 45 | Add a run button and speed caps |
| M3 Variable jump | fixed jump 1 m | 25 | Hold-to-rise gravity is new |
| M4 Enemy bounce | none | 5 | New |
| M5 Swim | sandbox water only | 10 | New underwater rules |
| M6 Springboard | none | 5 | New |
| M7 Pipe enter | gates and `next` | 35 | Down on a jar, load a sub-level |
| M8 Stomp | none (no combat in walking sim) | 5 | New |
| M9 Shell kick | none | 0 | New |
| M10 Size states | player health 20 | 15 | New state machine |
| M11 Fireballs | sandbox bow projectile | 20 | Bouncing, first-person only |
| M12 Star | none | 0 | New |
| M13 Hit flash | red hurt flash (sandbox) | 30 | Time window |
| M14 Coins and 100 = life | `coin` pickup, `pickups` | 55 | Counter, life rule new |
| M15 Points and chains | stat counters | 25 | Points ladder new |
| M16 Lives and game over | death bundle, no lives | 10 | New |
| M17 Timer 400 | none, HUD has no timer | 10 | New counter on 2D layer |
| M18 Bump blocks, break bricks | sandbox mining; walking sim has none | 10 | New |
| M19 Hidden blocks | none | 5 | New |
| M20 Pits and lava | walking sim snaps back after 8 m fall | 25 | Death instead of snap |
| M21 Moving lifts | none (no moving platforms) | 0 | New |
| M22 Fire bars | sandbox `harms` hazard blocks, no rotation | 10 | New |
| M23 Warp zones | `next` chain | 30 | Alternate target |
| M24 Hard second run | none | 0 | Data set after clear |
| M25 HUD (score, coins, world, time) | one text label | 30 | New counters |
| M26 Sounds | `coin`, `jump`, `powerup`, `checkpoint`, `level_clear`, `game_over`, `enemy_die`, `hurt` | 85 | Data only; pick sound ids |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Walker | `rat` model (static motion set) | 25 | Straight walk, wall turn: nothing in walking sim; sandbox wander 1.5 m only |
| E2 Shell walker | `giant_beetle` model, climber | 30 | Shell state new |
| E3 Winged variant | none | 5 | Path flyer new + model |
| E4 Fire-proof beetle | `crab` model | 25 | Stationary-type motion; needs walker |
| E5 Spiked walker and egg | `spore_puff` model | 25 | New egg rule |
| E6 Cloud thrower | `tiny_ufo` model | 15 | Tracks player, drops items: new |
| E7 Pipe plant | `snake` model | 20 | Timed emerge new |
| E8 Hammer thrower | `goblin` model; sandbox ranged creature | 35 | Arc throw, hop between rows new |
| E9 Cannon and dart | `cannon` prop; creature bolt | 40 | Straight flight exists; cannon rule new |
| E10 Swimmers | `wyrm` model | 10 | Water AI new |
| E11 Squid swimmer | `jellyfish` model | 10 | New |
| E12 Lava jumper | `fire_sprite` model | 25 | Vertical hop new |
| E13 Fire bar | none | 0 | New |
| E14 Fake boss | `armoured_ogre` model; sandbox boss code (`slam`, `volley`) | 30 | Jump + flame + hammer set |
| E15 Real boss | same | 30 | Retint |
| E16-E17 Rescued figures | `s_granny`, `s_gremlin` models | 60 | Static actors with a text line |
| E18 Lifts | `platform_floating` prop | 20 | Movement is new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 32-level world | `next` chain, fixed levels, level editor | 45 | Levels must be hand-built; counts fine |
| F2 Level types (ground, athletic, underground, water, castle) | level pieces list, textures | 55 | Pieces exist; water rules new |
| F3 Flagpole goal | `goal`, `checkpoint_flag`, LEVEL CLEAR | 70 | Score by height is new |
| F4 Level pieces (pipes, blocks, platforms) | `platform_floating`, `crate`, `spring_pad`, `ladder` | 55 | Pipe model: new jar |
| F5 Checkpoints | `checkpoint_flag` | 40 | Restart point rule |
| F6 Main menu | `game.cpp _menu` | 90 | Title only |
| F7 Achievements | `achievements.cpp` | 45 | New counters |
| F8 Pause menu | `hud.cpp pause_menu` | 85 | Reuse |
| F9 Auto-player | walking-sim bot knows nothing of enemies | 10 | Needs jumping and stomp logic |

Counts: mechanics 26 + AI 17 (E16-E17 are one row) + features 9 = 52 rows. At 80 or more: 3 of 52 (6%) (M26, F6, F8).

## 9. To build (everything under 80)

**Code**
1. Enemy AI in the walking sim: straight walkers, ledge turn, stomp-kill, shell state, hit rules (lifts E1-E4, M4, M8, M9, M13).
2. Platformer movement: run button, variable jump, enemy bounce, springboard, one-way side scroll with bounds (lifts M1, M2, M3, M4, M6).
3. Block interaction: bump, break, item release, hidden blocks, coin counter and 100 coins (lifts M14, M18, M19).
4. Size states, power-ups, fireballs, star (lifts M10, M11, M12).
5. Lives, timer, score ladder, game over, HUD counters (lifts M15, M16, M17, M25).
6. Special movers: lifts, fire bars, lava jumpers, cannon, pipe plants, thrower arcs (lifts M21, M22, E6-E13, E18).
7. Boss set: flames, hammers, bridge axe, fireball kill (lifts E14, E15).
8. Water level rules and swimmer AI (lifts M5, E10, E11).
9. Warps, checkpoints, hard second run (lifts M7, M23, M24, F5).
10. Level building: 32 levels (lifts F1, F2).

**Model / art**
- New models: winged shieldback, iron dart, ember chain, clay jar pipe, gift crate, plank block, power-fruit and spark bloom pickups, bellower king tint.
- Picture wanted: a ground level with the hero (small and big), a jar pipe and the shieldback shell state, to check readability at 276 x 191.

## 10. Not verified

- Looked up: Wikipedia "Super Mario Bros." (8 worlds x 4, power-ups, star, 1-up methods, hidden warps, second run); Super Mario Wiki (400 timer, scoring values, enemy list and behaviours, fire bar length, 5 fireballs for boss, level type counts 13/7/2/2); smbpedia movement notes (walk cap 24, run cap 40, gravity and jump tables; converted to px at 16 sub-pixels per pixel and 60 frames); TASVideos (SMB facts, fireworks rule). The speedrun.com guide and StrategyWiki refused automated reads.
- From memory: 3 starting lives; the stomp-chain points ladder and its end in a 1-up; star and flicker durations; fireball count on screen (two); number and place of warp zones; level length; checkpoint rule; shell wake time.
- Project: only `WHAT_WE_HAVE.md`.
- Owner decision: Bowser-style fake-boss reveal and the pipe plant are signature behaviours; kept in mechanics, changed in look and name.
