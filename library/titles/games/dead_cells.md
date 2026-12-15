# Breakdown: Dead Cells (2018, single player, base game route only)

Facts came from Wikipedia, the Dead Cells wiki on wiki.gg (biomes, enemies, bosses, mutations, runes, flask, cells,
weapons, boss stem cells) and a web-search summary of the developers' level-design write-up (Game Developer).
Edition: the base game with its free updates. The five paid expansions (new biomes, bosses, weapons) are left out.
Boss Stem Cells (difficulty levels) and the Giant biome path came in a free 2019 update; they are listed once as an
option, not built in the first pass.

## 1. Core idea

A fast 2D side-view action game: you run, roll and slash through a chain of hand-built-then-shuffled rooms full of
enemies, pick up two weapons and two gadgets at random, grow stronger by choosing between three kinds of upgrade,
fight a boss at the end of each stretch, and when you die you lose the run and start again with only a few
permanent unlocks. What cannot be removed: tight movement with a roll and double jump, hit-and-roll combat against
telegraphed enemies, random gear each run, permadeath with a little carried over, and a route that branches between
different areas ending in boss fights.

## 2. Mechanics

### Camera and view
- **Side view**: a fixed 2D side-on view that scrolls with the player; rooms are bigger than one screen. Look-ahead
  details are from memory.

### Movement
- **Run, jump, roll**: run left/right; jump; roll is a short dodge with invulnerability frames (length memory);
  roll through enemies. The roll is part of combat.
- **Double jump and wall**: the base player gets one jump; later upgrades add a vine climb, a wall cling, a roll in
  the air, a high jump (all done by finding "runes" which permanently unlock travel).
- **Ladders and ledges**: climb ladders; drop through thin platforms; grab ledges (memory).
- **Fall dive**: a long fall into an enemy hits harder with the ram upgrade.

### Combat
- **Two weapon slots and two skill slots**: one tap each; skills are gadgets (traps, turrets, grenades, powers) with
  a cooldown. Around 50 weapons at launch in the developers' words; the wiki now lists about 70 melee, 41 ranged,
  15 shields, 13 deployable traps or turrets, plus grenades and powers (post-launch growth included).
- **Weapon kinds**: fast swords, big hammers, spears, whips, bows and crossbows, shields that parry, traps that sit
  on the floor, turrets, grenades, magic.
- **Parry and shield block**: a shield held at the right moment stuns the enemy, a block takes part of the damage
  (percentages memory).
- **Stun, freeze, fire, poison, bleed, slow, charm**: status effects that stack; negative effects on a boss run out
  20% sooner.
- **Colours**: three stats (Brutality red, Tactics purple, Survival green); each weapon scales with one or two;
  every gear piece also has a level (Roman numeral) set by the biome (1 to 8), a quality (+, ++, S, L) and up to 6
  affixes.
- **Health flask**: heals 60% of max health over about 1 second; 1 charge at first, up to 4 by upgrade (5 with five
  boss stem cells); refills at fountains, a "flask recharge" pickup adds one charge. A flask use resets the
  one-hit-protection cooldown.
- **One-hit protection**: a hit that would kill is limited for a short time after another hit (exact time memory).
- **Damage numbers and hit stop**: yes, small hit pauses (memory).

### Resources and progression
- **Cells**: dropped by enemies; they are spent at a Collector between biomes to unlock blueprints and flask
  upgrades; carried cells are lost if you die before the Collector.
- **Gold**: dropped by enemies; spent on shops, upgrading weapons at the smith, and resetting mutations (the reset costs
  1,000 gold and doubles each time up to 8,000); lost on death except a small reserve.
- **Gems** give 100 to 1,500 gold each (Gold Tooth 100, Malachite 250, Amethyst 500, Sapphire 1,000, Ruby 1,500);
  a cursed relic is worth 10,000.
- **Blueprints**: items found in the dungeon that, once carried out and paid for in cells, add a new weapon or
  mutation to the random pool for later runs.
- **Mutations**: 56 passive perks (12 Brutality, 12 Tactics, 12 Survival, 20 Colourless); you get one slot per cleared
  area, up to 3; chosen between levels; colour mutations scale by 1.15 to the power (stat level minus 1).
- **Power scrolls**: found in rooms; each adds one point to a stat (Brutality, Tactics or Survival), raising health
  and damage for that colour. Exact amounts memory.
- **Runes**: 10 permanent unlocks (vine, dash in the air, spider cling, teleport monolith, ram, explorer's map,
  homunculus head, high jump, daily run, custom mode); each comes from a specific elite or boss.
- **Daily run**: a shared seed challenge (unlocked by a rune).
- **Boss Stem Cells**: 0 to 5 (0 to 4 usable early); each adds 1.5x or more difficulty, bosses start in later phases,
  enemies drop 2x/3x cells, fewer flask charges; unlocks harder doors and better loot.
- **Merchants and a forge**: shops sell items; locked cursed chests curse you on opening; secret rooms need a rune or
  a hidden wall.
- **Cursed chests and curse**: opening one makes you "cursed": one more hit kills you until you kill a number of
  enemies (number memory).

### World rules
- **Room-based biomes**: each biome has an entrance, an exit or two, special rooms (shop, forge, treasure, scroll
  rooms, challenge doors) and fight rooms.
- **Traps and hazards**: spikes, toxic sludge, falling blocks, explosive barrels, crumbling floors.
- **Doors and gates**: timed doors that need a kill count, a "cell door" needing cells, a boss gate needing a flask
  drop.
- **Teleporters**: monoliths shortcut across a level once unlocked.
- **Save**: the run is saved at room exits so you can quit; death erases it.

### UI
- **HUD**: health bar, flask pips, cells and gold counts, weapon and skill icons, a map.
- **Menus**: run start, a hub with the collector, unlock tree.

## 3. Themes and features

- Dark-fantasy prison island: damp stone, rot, plague, a crumbling castle.
- Gloomy tone with bright effect colours and a very readable high-contrast sprite look.
- Roguelike loop: die, learn, try again, with slow permanent unlocks.
- Choices at forks: two or three exits lead to different biomes.
- Mix of hand-built "tile" rooms and random assembly; a fixed order of rooms follows a design skeleton.
- Optional harder modes (stem cells), daily run, custom run.

## 4. Level layout and count

- **Style**: a fixed hand-designed skeleton of biomes, each filled with pre-built room chunks (tiles) that have
  variants and are put together at random between an entrance and an exit; special rooms placed first, then fight
  rooms. Biome rooms are not reused across biomes.
- **Biomes (base route)**: 15 main biomes plus 4 boss arenas = 19, from the biome table: starting dungeon, an
  early-game street, a toxic sewer, two optional side biomes (a deep prison and a corrupted prison), ramparts, an
  ancient sewer, an ossuary, then boss 1; a crypt boss; a village on stilts, a sleeping sanctuary, a graveyard;
  a tower and a crypt; boss 3; a castle and a distillery; boss 4 (a throne).
- **Run structure**: the player visits about 8 to 10 biomes on a standard run (memory), chosen from 2 or 3 exits at
  each fork; each biome is 15 to 30 rooms (memory) and takes 3 to 8 minutes (memory).
- **Boss gates**: 4 bosses in the base route; bosses sit at fixed points after a biome group. Passages between
  biomes restore flask charges.
- **Run length**: 30 to 90 minutes to the last boss for a good run (memory).
- **Gates**: runes unlock new doors on later runs (a vine at a wall, a ram at a floor), so the route widens as you
  progress.
- Our map: 12 invented biomes, 3 boss arenas, 4 route forks, rooms built as an unrolled list of chunks.

## 5. Everything with AI

Health classes: light dies in 1 to 3 hits, medium in 4 to 8, heavy in 8 to 15, elite has an upgraded health bar and a
second attack set. The wiki lists no enemy health values; damage classes are from memory. About 55 base enemies
are grouped by behaviour pattern.

### Regular enemies (grouped by pattern)

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Basic claw walkers (Zombie family, Rancid Rat, Failed Experiment) | Walk toward you; swing a claw after a short tell; some leap or hop back; rats move in groups | **Mosscreep** [`zombie` is too close; use `goblin`]: small hunched goblin, scratchy claw; groups of three |
| E2 | Shield walkers (Shieldbearer, Oven Knight, Royal Guard, Weirded Warrior) | Hold a shield in front that blocks all front hits; charge; open when stunned or hit from behind; one absorbs one hit; one blocks projectiles | **Shellbacks** [`giant_beetle`]: domed shell faces you, charges, stunned by parry |
| E3 | Teleporting chasers (Runner, Slasher, Cannibal, Dark Tracker) | Vanish and reappear beside or behind you; triple slash; some leave a bomb | **Flicker imps** [`imp`]: tiny red imps that blink; short combo |
| E4 | Archers (Undead Archer, Inquisitor, Caster, Demolisher, Knife Thrower) | Fire arrows, magic bolts through walls or fast orbs; back off or teleport when approached; knives in threes | **Slingers** [`skeleton_warrior` retinted, no: use `goblin`] variants: a hooded sling goblin; a lantern caster [`fire_sprite`] with a bolt through walls |
| E5 | Grenade throwers (Grenadier, Bombardier, Bomber, Infected Worker) | Lob a delayed-blast grenade through walls; the blast splits; one dives from above; one throws barrels | **Pot lobbers** [`imp` retinted brown]: throws clay pots with a fuse |
| E6 | Suicide fliers and walkers (Kamikaze, Disgusting Worm, Living Barrel) | Rush and explode on contact; a worm bursts into six bombs; a barrel charges and self-destructs | **Fuse bats** [`bat`], **fuse barrels** [`oil_drum` moved], **burst worms** [`snake`] |
| E7 | Pure flyers (Bat, Buzzcutter, Sewer Fly, Corpse Fly) | Float; dive-charge; slash and fly away; spawned flies arc electricity | **Gnat swarm** [`wasp_swarm`], **bats** [`bat`] |
| E8 | Hook and grab enemies (Catcher, Golem) | A hook that pulls you in; punch and pulling shockwave with a long stun | **Hooker** (new model: a gaunt fisherman with a rope hook); **Rubble giant** [`stone_golem`] |
| E9 | Spinning or rolling chargers (Lacerator, Thorny, Sweeper) | Wind up then spin or roll along the floor tracking your roll; flaming shockwave after the charge | **Barrel rollers** [`wheel_sentry`] |
| E10 | Slammers and AoE stompers (Hammer, Slammer, Corpulent Zombie, Pirate Captain) | A long delayed slam that cannot be parried; delayed bombs; cannon slams | **Maul brutes** [`orc_brute`], **barrel cannon gnome** (new model: tiny gnome behind a barrel cannon) |
| E11 | Poison and curse enemies (Scorpion, Toxic Miasma, Sore Loser, Curser, Doom Bringer) | Ambush from the floor; poison tail; sludge arcs; adds "curse" when it hits or dies | **Sandstings** [`scorpion`], **fume bags** [`spore_puff`] |
| E12 | Stationary ground ambushers (Impaler, Sewer's Tentacle, Weaver Worm) | Spikes or tentacles erupt under you; a worm bites and teleports | **Thorn roots** [`carnivorous_plant`] |
| E13 | Buffers and healers (Protector, Masker, Spawner) | Make others invincible; fog hides allies; spawns small juice creatures while fewer than 3 are near | **Warding wisps** [`ghost`], **fog moth** (new model: grey moth that spreads fog), **brood mother** [`spider_queen`] |
| E14 | Elite-guard knights (Guardian Knight, Lancer, Automaton, Dancer) | A charge into a pull-in whirlwind; stabs through walls; two dashes while invisible; repeated stabs restart on parry | **Plate guards** [`knight_enemy`], [`haunted_armour`] |
| E15 | Gold and trick enemies (Gold Gorger, Pickpocket, Mimic) | Steals gold, grows when it holds gold; a mimic chest with tongue and bites | **Gilded hoarder** (new model), **chest mimic** [`treasure_mimic`] |
| E16 | Demons (Demon) | Claw at close range, flies, fires a volley | **Fire wraith** [`gargoyle`] |
| E17 | Shocker (area damage-over-time) | Plants a large damage-over-time zone that interrupts you | **Sparkle jelly** [`jellyfish`] |
| E18 | Rampager | Rushes into a combo and leaps across the map | **Beast sprinter** [`wolf`] |
| E19 | Pack summoners spawned by others (Corpse Worm, Corpse Juice) | Small teleport biters or stabbers spawned by a parent enemy | **Hatchlings** [`rat`] |
| E20 | Cursed-biome enemies | Appear only when cursed; stun and curse | merged into E11 |
| E21 | Elite versions of 15 of the above | A glowing coloured outline, more health, a stronger attack set (memory), drop a rune or a scroll piece | **Gilded edge** (a gold tint plus a larger body) on any of the above |
| E22 | Environmental traps (spikes, sludge, barrels, crumble floors) | Static damage zones | **Spike plates** [`spike_trap`] |
| E23 | Merchants and the Collector, Guillain, Smith | Stand in a hub room, take cells or gold in exchange | **Hub keepers** [`h_healer`, `s_chef`, `s_worker`] |
| E24 | Prisoner player (the headless flame-headed protagonist) | Player | **Wisp warden** (player model: a hooded figure with a flame head, built from a streamer preset) |

### Bosses (all four base-game bosses; every pattern covered)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Bridge boss (The Concierge) | Phase changes at set health with a shout that stuns near you and briefly protects him; stab (slow, parryable, gives a stun); fire shockwave along the floor both ways (jump to avoid); leap at you (parry or crouch); a charge inside a red aura that damages on touch (roll through with exact timing); skips to phase 2 at higher difficulty. Health 4,000 base, up to 167,306 at the top stem-cell level | **Gatewarden** [`armoured_ogre` retinted rust]: huge iron-barred door guard with a hammer |
| B2 | Crypt boss (Conjunctivius) | Chained by three shackles, one per phase; at set health she breaks one and floats to the middle, protected by a force field while 3 tentacles (+1 per phase) must be killed (they speed up and change colour as others die); attacks: a body slam shown by a red beam, an 8-bolt burst, an electric aura (cannot be blocked), a bolt rain across the room while the platforms retract; tentacles burrow and erupt under you, one sweeps the room. Health 4,000 base | **Bloodshot warden** [`floating_eye` scaled x4] with root tentacles [`carnivorous_plant`] |
| B3 | Clock boss (The Time Keeper) | Three phases at about 70% and 50% health, each starting with a teleport; slashes, 1 to 3 thrown shurikens, a hook that pulls you in; ring of spinning blades at the phase change; phase 2: faster, two-hit combos, 3 to 5 shuriken volley, a lightspeed dash; phase 3: sword rain, 3-hit combos, 5 to 7 volley, triple dash; a quick burst can skip phases. Health 2,500 base | **Hourglass duelist** (new model: a tall slim figure with a sand-glass body and a long blade) |
| B4 | Throne boss (The Hand of the King) | Immune to stun and slow; phase 1: delayed lance sweep, 3 volleys of paired bombs (6 bombs); at about 85% he floats invulnerable while ice platforms and enemies (including an elite) appear; phase 2: 3-hit combo (middle hit reaches behind), jab then a leap and a shockwave that cannot be parried or rolled, a charge that can push you into spikes, three banner flags that explode after about 6 s unless broken; at about 40% summons again with an elite per platform; phase 3: a double charge back and forth, and a rock slam across the whole arena that jumping on the platform avoids. Health 5,900 base | **Cinder regent** [`knight_enemy` x2 scale, retinted ash] with a long spear |

## 6. Goals and achievements

- Play: run through the biomes, defeat the 4 bosses, beat the last one, and unlock more of the item pool over many runs.
- Win: killing the final boss ends one run with a win screen. Lose: health reaches zero; the run and everything
  carried is lost except unlocks and a small gold reserve.
- Achievement kinds (our own words):
  1. Finish the first biome.
  2. Defeat each boss.
  3. Win a run.
  4. Win a run without taking a hit from a boss.
  5. Finish a run under a time.
  6. Kill an enemy with each damage kind.
  7. Unlock every rune.
  8. Collect a set number of blueprints.
  9. Use every weapon kind.
  10. Reach a chosen stat total.
  11. Use a flask upgrade.
  12. Find a hidden room.
  13. Open a cursed chest and survive.
  14. Parry a number of attacks.
  15. Kill an elite.
  16. Finish a daily run.
  17. Spend a set amount of gold.
  18. Win with one weapon only.
  19. Beat a run at harder difficulty.
  20. Die in a funny way.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, the "Prisoner" and the flame-head look | Our title; the Wisp warden (E24) |
| Every enemy name and look (Zombie, Shieldbearer, Runner, ...) | Section 5 replacements |
| The four bosses and their arenas | B1 to B4 replacements and invented arenas |
| Biome names and layouts, the specific room tiles | Invented biome names; our own tile lists |
| The weapon list, mutation list, rune list and blueprints | Our own kinds and names, composed from generic words (sword, bow, shield, trap) |
| Character names (Collector, Guillain, Hand of the King, etc.) | Hub keepers; invented names |
| Music and sound | Our two music loops and sound set |
| Pixel art style as created | Our PS1 look |

Not-allowed list: no enemy or boss name from the game; no biome name; no room layout copy; no weapon or mutation
name copied; do not reproduce the cell and Collector story; no original music.

## 8. Match against what we already have

**Base**: the block sandbox has creatures, combat and saving but first-person only; the walking sim has third
person but no combat and no enemies. A 2D side-view fighter has neither; the sandbox camera can be pinned to the side
with `mover.lock`, but that was never used (WHAT_WE_HAVE section 1). So most rows are held at 50 or below.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Side camera | `cam.offset` to the side with `mover.lock` | 40 | Untested in a record; add bounds and look-ahead |
| M2 Run and jump | walking mover | 70 | Tune speed; no air control values yet |
| M3 Roll with invulnerability | none | 5 | New action, i-frames |
| M4 Double jump, wall cling, vine, air roll | none | 0 | New movement abilities |
| M5 Ladders | sandbox `climb` blocks | 50 | Move to the fixed level base |
| M6 Melee weapon | sandbox `attack` | 40 | Add swing arc and weapon records |
| M7 Ranged weapons | `bow.cpp` | 45 | Side view aiming |
| M8 Shields and parry | armour share only | 5 | New block and parry window |
| M9 Skills (traps, turrets, grenades) | burst arrow, area attack | 25 | Deployable objects with cooldown |
| M10 Status effects | none on the player | 0 | New: freeze, poison, bleed, fire, slow |
| M11 Three stats and gear levels | sandbox xp level | 15 | New stat system |
| M12 Health flask | food and hunger heal | 20 | Charges and refills |
| M13 One-hit protection | none | 0 | Timer |
| M14 Cells and Collector | xp orbs | 15 | Run vs meta currencies |
| M15 Gold and shops | trade list, no money | 15 | New currency |
| M16 Blueprints and unlocks | none | 0 | Meta unlock list saved across runs |
| M17 Mutations (slots, reset cost) | none | 0 | Passive perk list |
| M18 Power scrolls | xp level | 10 | Stat pickup |
| M19 Runes (permanent unlocks) | achievements list | 15 | Flags saved across runs |
| M20 Permadeath and run reset | death bundle (opposite) | 15 | Wipe on death |
| M21 Room-chunk level assembly | worldgen chunks, level editor | 35 | Chunk list stitching |
| M22 Hazards (spikes, sludge) | lava `harms` block | 50 | More hazard kinds |
| M23 Daily and custom runs | seeded worlds | 40 | Date seed |
| M24 HUD (bars, flask, cells) | sandbox hearts, hotbar | 45 | New HUD |
| M25 Save at room exits | sandbox save | 40 | Run state save |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Claw walkers | `zombie`, hostile creature | 55 | Retarget to side view; models exist (`goblin`) |
| E2 Shield walkers | none (no blocking) | 25 | Facing-based block |
| E3 Teleport chasers | `teleport` ability | 55 | Add a behind-you option |
| E4 Archers and casters | ranged creature (bolts) | 65 | Wall-piercing and tell data |
| E5 Grenade throwers | bolts (no arc fuse) | 35 | Fuse projectile |
| E6 Suicide units | `boomer` area attack | 55 | Do not reuse boomer's look; data attack exists |
| E7 Flyers | `dragon`, flyer motion | 30 | Flyer AI beyond the dragon |
| E8 Hook and grab | none | 5 | Pull attack |
| E9 Rolling chargers | none | 10 | Charge with tracking |
| E10 Slammers | `attacks` area with windup | 65 | Data only |
| E11 Poison and curse | none on the player | 15 | Status and curse state |
| E12 Ground ambushers | none | 15 | Hidden-until-near |
| E13 Buffers and spawners | none | 10 | Aura and spawn |
| E14 Elite knights | data attacks | 55 | Combos |
| E15 Gold and mimic | none | 10 | `treasure_mimic` model only |
| E16 Demons | flyer, `ranged` | 35 | |
| E17 Shocker | area attack | 40 | Lingering zone |
| E18 Rampager | hostile, leap one block | 40 | Long leap |
| E19 Spawned hatchlings | spawning pool | 25 | Parent-driven spawn |
| E21 Elite versions | none | 20 | Tint and stat scale |
| E22 Traps | lava only | 40 | |
| E23 Hub keepers | villagers | 65 | |
| B1 Gatewarden | boss code (`_boss`: slam, volley) | 45 | Add fire wave, leap, aura charge, phases |
| B2 Bloodshot warden | none | 15 | Tentacle adds, shield phases |
| B3 Hourglass duelist | teleport, ranged | 25 | Three phases, volleys, dashes |
| B4 Cinder regent | boss code, summons none | 25 | Platform summons, banners |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Biome set (12 invented) | six voxel biomes, realms | 20 | |
| F2 Room chunks and special rooms | level editor, village | 30 | |
| F3 Branching exits | none | 5 | |
| F4 Boss gates and arenas | realms with dragon | 30 | |
| F5 Meta hub | none | 0 | |
| F6 Hero models | `h_` and `s_` actors | 70 | |
| F7 Weapon models | `sword`, `bow`, `knife`, `wooden_club`, `shield_pickup` | 75 | |
| F8 Achievements | achievements.cpp | 70 | New list |
| F9 Sound | 54 sounds incl. hit, parry-like block | 60 | |
| F10 Auto-player | sandbox bot | 25 | Needs side-view logic |

Counts: mechanics 25, AI 28 (24 rows + 4 bosses minus E20 merged = 27 rows scored), features 10 = 62 rows.
Rows at 80 or more: 0 of 62 (0%).

## 9. To build (everything under 80)

### Code
1. Side-view action base (lifts M1 to M6, M22, F10): pinned camera, roll with i-frames, air jump, hits with an arc,
   knockback in 2D.
2. Run system (lifts M14 to M20, M25): permadeath, meta saves, currencies.
3. Gear and stats (lifts M6 to M9, M11, M17, M18): weapon records with colour scaling, passives.
4. Room-chunk generator with branching exits (lifts M21, F1 to F4).
5. Enemy patterns E2, E5, E8, E9, E12, E13 (lifts those rows).
6. Four boss scripts with phases (lifts B1 to B4).
7. Status effects and curse (lifts M10, E11).
8. HUD (lifts M24).

### Model / art
- New: hooker, hourglass duelist, barrel cannon gnome, fog moth, gilded hoarder, wisp warden.
- Retints of existing models.
- picture wanted: a side-view biome with platforms and a hero, for the chunk art style.

## 10. Not verified

- Looked up: Wikipedia (genre, 2018 release, DLC list, runes, cells), wiki.gg Dead Cells wiki (biome table of 19 base
  entries, enemy table, four boss health values and behaviours, 56 mutations, 10 runes, flask facts, stem cell
  levels, weapon counts, gold values), a web-search summary of the developers' level design write-up.
- Still from memory: roll length, jump values, parry and block percentages, one-hit-protection time, curse kill
  count, power scroll amounts, run length and room counts, time per biome, elite details, how many biomes a run visits.
- The biome table came from a short summarised fetch; ordering and "exits" counts could be off.
- The paid expansions were not examined; Boss Stem Cells and the Giant were a free update of 2019.
- Our project: only WHAT_WE_HAVE; no code opened.
- Trademark: the flame-head hero and the clock-woman boss are strong marks; they are redesigned.
- Doubt: E4 and E1 rows name replacement models loosely; builder to settle.
