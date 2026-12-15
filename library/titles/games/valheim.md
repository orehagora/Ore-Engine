# Breakdown: Valheim (early access 2021, full release 1.0 in 2026, single player)

Facts from Wikipedia (release, biomes, bosses, skills, food, combat kinds), a boss-summon table (valheimmap.com, version 1.0.21 page; health, offerings, powers, drops), a progression guide (valheimdatabase.com), a community enemies list (valheimwiki.wiki, per-biome health and behaviour), a weakness table (valheimhub.wiki), the Fextralife wiki (Eikthyr page, food page), a skills list (valheimdb.com, valheimmap.com), a survival basics page (valheimhub.wiki: death penalty table, tombstone), a building stability summary (search result), and web-search summaries of parry and food guides. Our side from `library/titles/WHAT_WE_HAVE.md`.
Edition: the single-player game as it stands at 1.0 with eight biomes of play and eight bosses. The Ashlands and Deep North (late tiers) are covered only as far as boss and enemy patterns; their crafting and many numbers are marked (memory). Multiplayer, PvP and server rules are NOT in this breakdown.

## 1. Core idea

A third-person survival game in a huge procedural world. You wake with nothing, gather, build, eat, fight and sail from biome to biome. Each biome gives new materials, stronger enemies and one big boss; killing the boss gives a power and opens the next tier. The loop is "gather, craft a better station, craft better gear, build a base, push to the next biome, summon its boss". Food (three slots) sets your health and stamina; building is real: pieces need support or they fall; gear comes from a chain of stations. Dying drops your things in a tombstone and costs skill. It stops being this game without: the biome ladder with a boss per step, three-slot food, the support rule for building, stamina-driven melee with block, parry and dodge roll, the tombstone corpse run, and a seeded world big enough to need boats.

## 2. Mechanics

**Camera and view**
- **Third person**: shoulder-height follow camera that you can zoom in and out with the wheel, pushed in by walls; free orbit with the mouse; first person by zooming fully in (memory).
- **Map**: a minimap and a full map that fills in by walking; you can place pins (memory).

**Movement**
- **Walk, run, jump, sneak**: running and jumping cost stamina; sneaking is quiet.
- **Dodge roll**: costs 15 stamina (more with heavy gear), invulnerable through the move; a good dodge refunds some stamina (a guide says half).
- **Swim**: the skill-based stamina drain; no drowning but stamina empties (memory).
- **Climb and ladders**: ladders yes; no wall climbing (memory).
- **Sailing**: rafts, longships; wind from behind is fastest; oars when becalmed (memory).
- **Mounts**: lox (slow, tough) and asksvin (fast) with saddles (valheimwiki.wiki).
- **Portals**: build two linked portals and walk between them; ores and metal cannot pass (a building guide notes iron cannot).
- **Carry weight**: a limit; overweight stops stamina regeneration (valheimhub.wiki); base carry weight 300 (memory); the Moder power adds 300.

**Combat**
- **Melee**: light attack, secondary/heavy attack (a chargeable or stance move per weapon), spend stamina; weapon kinds: swords, axes, clubs, knives, polearms, spears, fists, one- and two-handed (Wikipedia, skills list).
- **Ranged**: bows (draw time, arrow drop; skill raises damage), crossbows (Mistlands), thrown spears.
- **Magic**: staffs using eitr (Mistlands); elemental and blood magic skills (Wikipedia, skills list).
- **Block**: raise a shield or weapon; a hit costs stamina in proportion to damage over block power; overflow staggers you.
- **Parry**: a block begun in the last 0.25 s before a hit lands staggers the attacker; free since a 2023 patch; buckler x2.5, most shields x1.5-2, tower shields cannot parry (search summaries).
- **Backstab**: hitting an unaware enemy from behind multiplies damage (sources differ: x3 normal, x10 knives, or x2 to x10); the target is immune to another backstab for about 5 minutes (summary).
- **Stagger**: bar built by damage; full bar = a stun window (all bosses except some are immune, see weaknesses).
- **Damage types**: blunt, slash, pierce, fire, frost, lightning, poison, spirit; each enemy has weaknesses and resistances (valheimhub.wiki).
- **Status**: wet (less stealth and comfort), cold in the mountains, burning, poison, frost; armour does not stop poison or fire.
- **Armour and set bonuses**: a helmet, chest, legs and cape; armour value cuts damage; sets give a bonus (memory).
- **Health and stamina**: base 25 health and 50 stamina before food (food guide; one source says 75 stamina, unsure).

**Resources and crafting**
- **Gathering**: chop trees (the trunk falls and can crush), mine rocks and veins with the right tool tier, pick plants, hunt, fish.
- **Stations**: workbench (needs a roof), forge, cauldron, stonecutter, artisan table, black forge etc.; each has upgrade pieces that unlock item levels (memory for the lists).
- **Item upgrades**: each item can be upgraded at its station in levels (up to 4 at most, memory); items have durability and wear.
- **Inventory**: a grid bag plus quick slots (memory).

**World rules**
- **World**: seeded, circular, radius about 10 km (community measured); 64 m zones; zones near you are active (96 m), loaded (160 m) and generated (288 m) (gamecore wiki summary).
- **Biomes**: Meadows, Black Forest, Swamp, Mountain, Plains, Ocean, Mistlands, Ashlands, Deep North (Wikipedia). Mistlands spawn 5,900-10,000 m out (summary).
- **Day and night**: a clock with night threats (day length 30 minutes real time is memory).
- **Weather**: rain wets you and slowly harms exposed buildings (5% health per minute without a roof, down to 50%, search summary), cold and snow in the mountains, mist in Mistlands, fog and storms at sea (memory).
- **Hazards**: fall damage, fire, poison water and cold; lava in Ashlands (memory).
- **Raids**: from time to time an event sends a group of enemies at your base while you stand near it (memory; messages like "the forest is moving").
- **Building**: pieces from wood, core wood, stone, iron, and later materials; support values run from the ground: wood max 100, core wood 140, stone 1000, iron 1500; each step away loses support (wood 1/8 vertical, 1/5 horizontal); pieces break at their minimum; about 16 m straight up for wood or stone, 24 m core wood, 50 m iron (building summary).
- **Comfort and Rested**: fire, roof and furniture raise comfort; Rested adds regeneration and +50% skill gain (valheimdb); sleeping in a bed sets spawn.

**Survival and time**
- **Food**: three slots, each food gives health, stamina (and eitr from Mistlands) for a duration of 10 to 50 minutes (cooked boar meat 30 health, 10 stamina, 20 min; fish and bread 30/90, 30 min; oatmeal 39/115 and eitr 85, 30 min; Fextralife); eating does not heal; regeneration refills up to the maximum; re-eating a dish needs it partly gone; more food kinds in later biomes.
- **Hunger**: no starvation; stats just drop when food runs out (food guide).
- **Death**: items drop in a tombstone where you died; walk back to take them; skills lose 5% on Normal and progress to the next level resets; 10 minutes of no skill loss after a death (skills pages). Difficulty settings: 1% (casual), 1%, 2.5%, 5%, 7.5% with destroyed inventory, 100% hardcore (valheimhub.wiki). Respawn at your bed, else at the start stones.

**Skills**
- **24 skills** (valheimdb): swords, bows, axes, wood cutting, fists, knives, clubs, polearms, spears, blocking, pickaxes, jump, sneak, run, swim, riding, elemental magic, blood magic, crossbows, fishing, cooking, farming, crafting, dodge. Each caps at 100; they rise by use; they raise damage, cut stamina cost, and so on.

**Tameables and animals**
- **Taming**: leave favourite food near the creature and stay out of combat; the taming bar fills in about 30 minutes (lox 30, wolf 30, boar 30, asksvin about 20; valheimwiki.wiki); a pen is needed; tame animals breed when two are near with food (within 5 m) and offspring gain star levels up to 4.
- **Farming and cooking**: plant seeds (carrots, turnips, barley, flax, etc.) in tilled ground with space between; cook at a fire or cauldron (memory).
- **Fishing**: rod and bait (memory).

**Bosses and powers**
- **Eight bosses**: each is summoned by putting a set offering on its altar; killing it gives a trophy; hang the trophy at the central altar to get a power (one active at a time with a cooldown) (Wikipedia, boss table); details in section 5.

**World modifiers and difficulty**
- **Modifiers** (memory): combat difficulty, death penalty, resource rate, raid rate, portals rules, passive mobs; presets (Casual, Easy, Normal, Hard, Hardcore).

**Saving and UI**
- **Characters and worlds are saved separately**; autosave about every 20 minutes (memory); a single player can carry the character between worlds.
- **HUD**: health, stamina, eitr bars, status icons, food icons with a timer bar, a mini compass map, an item hotbar.

## 3. Themes and features

- **Tone**: quiet, mythic, lonely and beautiful; low-poly look with dusk light and fog.
- **Biomes**: a green start meadow, a dark pine forest, a poison swamp, snowy peaks, open plains with raiding tribes, an ocean, a misty ruined highland, a lava wasteland, a frozen north.
- **Modes**: co-op up to 10 players and PvP (Wikipedia) exist; ours is single player only.
- **Features**: base building, sailing, taming, farming, cooking, boss summoning, portals, skills.
- **Platforms**: PC, Xbox, Mac, PlayStation 5, Switch 2 (Wikipedia).

## 4. Level layout and count

Style, not any one world:
- **One world per seed**: a disc, radius about 10 km, the start always in the Meadows near the middle; the biomes sit in rings and patches around it, harder ones farther out; oceans and shores link them; Mistlands out at 5.9-10 km.
- **Count**: 9 biomes (Meadows, Black Forest, Swamp, Mountain, Plains, Ocean, Mistlands, Ashlands, Deep North), 8 bosses, one altar per boss per world (some worlds carry more than one site, memory).
- **Locations inside biomes**: camps and ruins (Black Forest), crypts (Swamp, entered with a key from the Black Forest boss), cave dungeons (Mountain), villages (Plains), towers and halls (Mistlands), a fortress (Ashlands).
- **Pacing and gates**: material gates (a pickaxe tier lets you mine a vein), boss gates (the Black Forest boss gives the swamp key), cold gates (frost resistance for mountains), a boat for oceans, and a wind and sail gate for far lands.
- **Run length**: 100-200 hours for a first full run (memory); a session is 1-3 hours.
- **Our plan**: **one hand-built world** of 6 zones at 300 m wide each (a scaled-down world), with 6 bosses; larger worlds as the engine allows. Biomes are named ours. A seeded smooth ground world exists, so it can be much bigger in code than the hand-built plan.

## 5. Everything with AI

Health bands from the community list: small <100, medium 100-300, big 400-1,000, huge 1,000+. "Notices" = senses. Replacements keep the behaviour exactly and are different creatures.

### Regular creatures (grouped by behaviour pattern)

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| V1 | Fleeing prey: deer, hare, chicken (fish at sea) | Flee on sight at a long range (tens of m), no attack; drop meat, hide, feathers (valheimwiki.wiki); weak to pierce. | **Moss hopper** [`goat`] and **plume bird** [`bird`] |
| V2 | Provoked-only neutrals: boar (60 HP), crow, seabird | Wander; attack only if hurt or cornered; boar charges and is tameable by food. | **Tusk pig** [`boar`] (renamed look needed; it is already finished and our own) |
| V3 | Small swarm in the start meadows: Greyling (20 HP), Neck (25 HP) | Groups of 3-5; weak melee; Neck was listed as a ranged spitter by the page used and as melee in memory (unsure); weak to blunt, fire. | **Pebble crab** [`crab`] |
| V4 | Tree-born melee swarm: Greydwarf (80 HP), nests spawn them at night | Night melee in groups; weak to fire; spawn endlessly from nests until the nest is destroyed. | **Burr goblin** [`goblin`] |
| V5 | Heavy tree brute: Greydwarf Brute (250 HP) | Slow, heavy single melee; weak to fire and blunt. | **Rootbear** [`yeti`] |
| V6 | Healer caster: Greydwarf Shaman (60 HP), Fuling Shaman (200 HP), Charred Shaman (200 HP) | Stays behind; heals nearby allies; weak to fire; kill first. | **Kindle wisp** [`fire_sprite`] |
| V7 | Archer undead: Skeleton (60 HP) | Shoots arrows at range; denser at night; weak to blunt and fire; resistant to pierce. | **Tin bonecage** [`skeleton_warrior`] (look re-tint needed; owner decides) |
| V8 | Boulder giant: Troll (600 HP) | Throws boulders at range; AoE stomp; weak to fire (body resistant to blunt); more at night. | **Hillcrag ogre** [`armoured_ogre`] |
| V9 | Armoured stone brute: Stone Golem (600+ HP) | Slow to wake; heavy blunt melee in the mountain; weak to blunt (memory). | **Slab sentinel** [`stone_golem`] |
| V10 | Swamp melee undead: Draugr (120 HP), Elite (240 HP) | Melee chains; elite at night; weak to blunt, slash, pierce; resistant to fire. | **Bog husk** [`wrapped_shambler`] |
| V11 | Splash blobs: Blob (80 HP), Oozer (250 HP) | AoE poison splash projectile; weak to blunt, frost, lightning. | **Sump jelly** [`slime`] |
| V12 | Flying wall-passer: Wraith (200 HP) | Flies through walls; night or storm events; weak to spirit and blunt. | **Fume moth** [`bat`] |
| V13 | Fire geyser caster: Surtling (200 HP) | Emerges from geysers; fire AoE; weak to water/frost (memory). | **Spark crawler** [`fire_sprite`, red tint] |
| V14 | Water ambusher: Leech (80 HP); Sea Serpent (500 HP) | Aquatic; pierce attacks; serpent bites and AoE threatens boats; weak to fire. | **Mire eel** [`snake`]; **Brine coil** [`wyrm`] |
| V15 | Pack runners: Wolf (165 HP, 2-4), Fenring (250 HP, leaping) | Packs close fast, melee, a leap; weak to slash and blunt; wolf tameable. | **Grit hound** [`shadow_hound`]; **Leap lynx** [`wolf`] (look change needed) |
| V16 | Frost flyer: Drake (memory, about 100 HP) | Hovers and spits frost bolts at range; weak to blunt and pierce. | **Ice gull** [`ice_elemental`] |
| V17 | Cultist village ranged: Cultist (100 HP) | Ranged, in huts; night; fire bolts (memory). | **Hut archer** [`goblin`] |
| V18 | Raiding tribe: Fuling (250), Berserker (450, AoE), Shaman | Groups at night; melee; AoE for the berserker; weak to slash/blunt/pierce; villages with a totem to loot. | **Ridge orcs** [`orc_brute`] and **Scrap imp** [`imp`] |
| V19 | Flying stinger: Deathsquito (50 HP) | Fast dive-sting that can one-shot a wood shield; weak to pierce. | **Needle wasp** [`wasp_swarm`] |
| V20 | Heavy herd stomper: Lox (1000+ HP) | Passive by day, aggressive at night; AoE stomp; tameable by cloudberries; a mount. | **Plains tusker** [`woolly`] |
| V21 | Mist hunters: Seeker (400 HP, pairs), Brood (200 HP, hover ranged) | Lunge melee; brood spits from a hover and disables itself when shot; weak to blunt, lightning; resist slash and pierce. | **Husk beetle** [`giant_beetle`]; **Husk dart** [`security_drone`] |
| V22 | Burrower: Tick (50 HP) | Hidden; leaps; damages structures; weak to pierce. | **Rust mite** [`spore_puff`] |
| V23 | Big AoE flyer: Gjall (800 HP) | Floats; lobs AoE pierce and blunt shots; fires from distance. | **Fog whale** [`jellyfish`] |
| V24 | Hazard dwellers: Dvergr (towers) | Mage/rogue; hazards in towers; weak to blunt, pierce/slash. | **Tower sprites** [`haunted_armour`] |
| V25 | Charred group (Ashlands): Warrior 450, Archer 250, Shaman 200, Valkyrie mini-boss 1500+ | Fire melee that leaves fire puddles; fire archers; a heavy mini-boss with AoE fire. | **Cinder crew** [`knight_enemy`, `skeleton_warrior`, `fire_sprite`] and **Cinder queen** (new model) |
| V26 | Cold-north group (Deep North): seal, moose, Elaking, Barka, Eyeless One, Gammeltroll | Cold creatures; most weak to fire; Gammeltroll takes damage mostly at the head (memory for stats). | **Ice-field mix** [`yeti`, `snow_slider`, `ice_elemental`] |
| V27 | Raids (event) | A timed group from the nearest biome attacks your base; sizes by progress (memory). | Event spawner using the creatures above |
| V28 | Tame animals and mounts | Wolf, boar, lox, asksvin, hen: follow, breed, fight when attacked (memory). | **Hearth pets**: [`wolf`], [`boar`], [`goat`], a mount (new model) |

### Bosses (eight patterns, each its own)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Eikthyr (Meadows), 500 HP; offering 2 deer trophies | Charges, stomps and (memory) throws lightning; immune to stagger; no damage weakness; drops 1 trophy and 3 hard antlers; power: less stamina for jump and swim (-60%). | **Thunder elk** (new model: lanky antlered storm elk) |
| B2 | The Elder (Black Forest), 2500 HP; 3 ancient seeds | Stomps and shoots roots from the ground; weak to fire; immune to poison, spirit, stagger; drops swamp key; power: +30% health regen, +60% chop and mine damage. | **Rootwarden** (new model: tall walking root tree) |
| B3 | Bonemass (Swamp), 5000 HP; 10 withered bones | Poison AoE and punch; weak to blunt and frost; resists fire, pierce, slash; immune to poison, stagger; power: block stamina cost -100%. | **Sump tower** (new model: heaped slime mound) |
| B4 | Moder (Mountain), 7500 HP; 3 dragon eggs | Flies; bite, claws, ice-shard spit, frost breath; immune to frost, spirit, stagger; weak to fire; power: +300 carry weight, +10% speed, frost resistance. | **Rime wyvern** (new model: pale wing-limbed wyrm) |
| B5 | Yagluth (Plains), 10000 HP; 3 fuling totems | Beam attack and nova; very resistant to pierce; resists fire; power: +10% damage and lightning resistance. | **Beacon colossus** (new model: stone idol with eye) |
| B6 | The Queen (Mistlands), 12500 HP; 3 seeker soldier trophies (a table said a sealbreaker made of fragments; unsure) | Teleports, rushes, bites, spits, slaps and an area pierce; resists pierce; immune to spirit; power: +100% eitr regen and poison resistance. | **Hive empress** (new model: huge winged insect queen) |
| B7 | Fader (Ashlands), 25000 HP; 3 bells | Fissure, bites and claws, spin, flame breath, fire wall; immune to fire and spirit; power: fire resistance. | **Magma stag** (new model: smouldering four-legged giant) |
| B8 | Kall Fimbulbringer (Deep North), 10000 / 7000 / 30000 HP in three phases | Chain slams, whirl, rush, double sweep; resists pierce, fire, frost, lightning; no power listed. | **Chain titan** (new model: bound giant dragging chains) |

## 6. Goals and achievements

**Goal**: survive, build a home, and defeat each of the bosses in order, using each power to push farther. There is no ending cutscene needed to continue; the world stays open. **Lose**: nothing is final; dying costs a corpse run and skill percent (hardcore setting wipes the character).

**Achievement kinds (our words)**:
1. Survive the first night.
2. Build a roofed house with a bed and fire.
3. Kill each of the 8 bosses (8 achievements or 8 tallies).
4. Win a fight with no damage taken.
5. Parry a heavy hit.
6. Backstab a sleeping creature.
7. Dodge-roll through a boss attack.
8. Cook a meal that fills all three food slots.
9. Plant and harvest a crop.
10. Tame a wild animal and breed it.
11. Ride a mount.
12. Sail across an ocean.
13. Build a portal pair.
14. Build a structure over 30 m tall.
15. Reach skill level 50 in any skill.
16. Reach skill level 100 in any skill.
17. Recover a tombstone after dying.
18. Defend the base from a raid.
19. Visit every biome.
20. Craft an item at its top upgrade level.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title "Valheim", Odin and the Norse framing, "Forsaken", "Valkyrie", rune style of the title | Our own title and our own myth words (data in the record) |
| The nine biome names and exact biome look mix | Our own six biomes with our names |
| Boss names and models (Eikthyr, The Elder, Bonemass, Moder, Yagluth, The Queen, Fader, Kall Fimbulbringer) and their summon items | Section 5 replacements and our own offering names |
| Creature names (Greyling, Neck, Greydwarf, Troll, Draugr, Wraith, Surtling, Fuling, Lox, Deathsquito, Seeker, Gjall, Tick, Fenring etc.) | Section 5 names |
| The two ravens (Hugin, Munin) and the tutorial hint texts | Our own tutorial lines |
| Item names and recipes (Antler pickaxe, bronze, etc.) and the full crafting tree | Our own item names; trees from our own tiers |
| The exact food list (with their numbers) | Our own food list built from kinds (meat, bread, soup, berries) |
| Building piece set and their look (longhouse roofs, dragon-headed prow) | Our own piece shapes from level pieces |
| Music, sounds and the art look | Our own from `assets/sounds`, PS1 look |
| Vendor character in the Black Forest and his sell list | Our own merchant with a different wares list |
| Real brand marks and developer name | Not shown |

Not-allowed list for the building agent: no original creature or boss names, no copied crafting tree or food list, no copied altar locations or world generator parameters, no Norse proper names tied to the game, no copy of the building piece names.

## 8. Match against what we already have

**Read first**: the base is the **block sandbox**: survival, hunger, crafting, smelting, farming, taming, villagers' barter, health, armour, death bundle, saving, a boss bar, two realms and one big flyer with phases-light behaviour. It is **first person only and voxel**. Valheim needs a third-person camera with a smooth ground world; the walking sim has the third-person camera but no combat or survival. So many items score as "exists in the other base" at 50 or less. A third-person block sandbox route (`"fp": false`) was never run (WHAT_WE_HAVE section 11).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person follow camera with zoom | walking-sim camera at `cam.offset` | 40 | No orbit, no zoom, no wall push-in; sandbox mouse look would need to move to the camera |
| M2 Map and pins | compass and place name only | 10 | New map screen |
| M3 Walk, run, jump, sneak | `_move` walk/jump | 40 | Add run, sneak and stamina costs |
| M4 Dodge roll | none | 5 | Invulnerable move with a `hurt()` gate |
| M5 Swim | flowing water only | 20 | Deep water volume, stamina drain |
| M6 Sailing and boats | none | 0 | A vehicle: not in the engine |
| M7 Mounts | `rideable` flag only | 5 | Rider logic and saddle |
| M8 Portals | realm gateway arches | 55 | Pair of placeable portals with a veil-step |
| M9 Carry weight | 36 slots, no weight | 10 | Weight value per item |
| M10 Melee light and heavy | `sandbox.cpp attack` one swing | 35 | Second attack kind; per-weapon stamina |
| M11 Bows | `bow.cpp` | 70 | Close; first person only; add aim in third person |
| M12 Crossbows and magic | bow only; no eitr | 15 | Another ranged item plus a magic bar |
| M13 Block and shield | armour percent only | 5 | Raised guard with stamina |
| M14 Parry | none | 0 | 0.25 s window staggering the attacker |
| M15 Backstab | none | 5 | Angle check and unaware flag |
| M16 Stagger bar | creature knock back only | 20 | Bar and stun |
| M17 Damage types and resistances | one damage number | 5 | Types in data per creature and item |
| M18 Status effects (wet, cold, burn, poison) | lava `harms` only | 15 | Statuses and a HUD row |
| M19 Armour sets | one suit slot (5-16 points) | 35 | Four slots and set bonuses |
| M20 Health and stamina | health 20 only | 40 | Add stamina bar and food-set maxima |
| M21 Gathering with tool tiers | mining with tool tier, ores | 80 | Present; add tree falling physics (not present) |
| M22 Stations and upgrades | workbench, furnace, repair | 40 | More station kinds and item upgrade levels |
| M23 Inventory grid | 36 slots, no weight | 60 | Weight and a quick bar |
| M24 World radius 10 km | endless chunks (smooth) or 48 m tall voxel chunks | 40 | Smooth world is endless; no biome rings or radius |
| M25 Zones near you | chunk streaming | 70 | Streaming exists |
| M26 Biomes (9) | 6 voxel biomes + 2 realms | 40 | More biome rules and a ring layout |
| M27 Day and night | `sandbox.day` clock, sun | 85 | Fits; set length |
| M28 Weather (rain, cold, mist) | none | 5 | New rain and cold zones |
| M29 Hazards | lava harms, fall damage | 60 | Add cold and poison zones |
| M30 Raids | spawner by light level | 30 | An event spawner near the base |
| M31 Building with support | blocks (place, break, falling sand) | 25 | New stability rule per piece; blocks are 1 m cubes only |
| M32 Comfort and Rested | bed and light level | 20 | Comfort counter around the bed |
| M33 Food (3 slots, duration, max stats) | hunger and food eating | 35 | New slot model (eating raises maxima, not heals) |
| M34 Death tombstone | `Survival::_die` death bundle (pick up within 1.6 m) | 85 | Already the same rule; add skill loss |
| M35 Skills (24) | experience level only | 20 | Per-skill counters from actions |
| M36 Taming | `feed`, `_pet` tame food counts | 70 | Add 30-minute timer, breeding |
| M37 Farming and cooking | wheat farming, furnace | 55 | More crops and a cooking station |
| M38 Fishing | none | 0 | New mini-action |
| M39 Boss altars and powers | boss code and dragon bell | 35 | Offering altars, a power slot with cooldown |
| M40 Difficulty modifiers | record fields, `tune.json` | 50 | Data table |
| M41 Save | sandbox save | 80 | Fits (one slot, so a character/world split is new) |
| M42 HUD bars | hearts, hunger pips, xp, boss bar | 55 | Bars for stamina, eitr and food timers |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| V1 Fleeing prey | `passive` flees 4 s at 2.2x | 70 | Sight flee range is data |
| V2 Provoked neutrals | `neutral` | 90 | Fits |
| V3 Small swarms | `hostile` + spawn groups | 70 | Data |
| V4 Nest-born swarms | spawn pool | 30 | Nest block that spawns until broken |
| V5 Heavy brute | `hostile` damage data | 65 | Data |
| V6 Healers | none | 5 | Heal-ally action |
| V7 Archers | `ranged` | 80 | Fits (6-11 m default; longer range data) |
| V8 Boulder thrower | `ranged` bolts; `breaks_blocks` | 50 | Arc shot plus AoE stomp attack data |
| V9 Armoured brute | `hostile` | 65 | Data |
| V10 Melee undead chains | `data attacks` | 70 | Data |
| V11 Splash blob | `attacks` area shape; slime | 65 | Poison status missing |
| V12 Wall-passing flyer | dragon only flyer | 10 | New flying and wall-pass code |
| V13 Geyser caster | none | 10 | Spawn from a block |
| V14 Water ambusher | no swimmers | 5 | Water creature code |
| V15 Packs and leaps | `shadow_hound` packs | 60 | Add a leap move |
| V16 Frost flyer | dragon flight | 20 | A smaller flyer using the same flight |
| V17 Village ranged | `ranged` | 75 | Placement near huts |
| V18 Raiding tribe | hostile groups; village exists | 40 | Group AI and loot totem |
| V19 Flying stinger | none | 10 | Small flyer with dives (dragon dive exists) |
| V20 Herd stomper | `neutral`, taming | 60 | Day/night aggression switch |
| V21 Seekers and hovering brood | `climb`, ranged | 35 | Hover and self-disable need new code |
| V22 Burrower | none | 5 | Hidden state and block damage |
| V23 Big AoE flyer | dragon | 30 | Lobbed AoE shots |
| V24 Tower hazards | none | 5 | Placed hazard blocks |
| V25 Charred group | burning creature flames | 40 | Add fire puddles |
| V26 Cold-north group | `yeti`, `ice_elemental` models | 35 | Behaviours as the others |
| V27 Raids | spawner | 30 | See M30 |
| V28 Pets and mounts | `_pet` | 60 | Mount missing |
| B1 Charging boss | `_boss` (slam, volley) | 40 | Charge and stomp as data attacks; add lightning |
| B2 Ground-root boss | `_boss` | 40 | Root shot as data |
| B3 Poison AoE boss | `attacks` area | 35 | Poison status missing |
| B4 Flying frost boss | dragon (circle, breath, dive, bell) | 60 | Closest: dragon; add frost breath and claw ground phase |
| B5 Beam and nova boss | `volley` | 35 | Beam shape is new |
| B6 Teleport boss | `teleport`, `volley` | 45 | Teleport exists; rush and call exist as data |
| B7 Fire giant | `_boss` | 40 | Fire wall and fissure are new |
| B8 Chain boss, three phases | none (no phases) | 15 | Phase thresholds are new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| L1 One seeded world, start in the middle | `worldgen.cpp` seed, template biomes | 60 | Biome rings are data |
| L2 Nine biomes in rings | six voxel biomes | 35 | Add three; ring rules |
| L3 Camps, crypts, villages, towers | one village template | 20 | More structure templates |
| L4 Boss and material gates | key items and realm gates | 50 | Gate by item or boss kill |
| L5 Run length | n/a | 80 | Fits as design |
| F1 Tone and look | PS1 renderer, fog, ambient | 80 | Fits |
| F2 Co-op | none (AI allies absent) | 100 | Out of scope: single player |
| F3 Seas and boats | none | 0 | Vehicle |
| F4 Pause and options | `pause_menu` | 90 | Fits |
| F5 Sound | 54 ids | 85 | Add sea and wind ambience |

Counts: 42 mechanics + 36 AI + 10 features = 88 rows. At 80 or more: M21, M27, M34, M41, V2, V7, F1, F2, F4, F5, L5 = 11 of 88 (13%). F2 is 100 because co-op is out of scope for this breakdown (single player).

## 9. To build (everything under 80)

**Code**
1. Third-person camera in the combat base: orbit, zoom, wall push-in; WASD relative to camera (lifts M1, M3, B-all).
2. Stamina and the combat set: dodge roll, block, parry, stagger bar, damage types, backstab (lifts M4, M10, M13-M17, M20, V-all).
3. Statuses and weather: wet, cold, burn, poison, rain and snow zones (lifts M18, M28, M29, V11, V13).
4. Food slots, skills, comfort and death skill loss (lifts M32, M33, M35).
5. Building support rule and station tree with item upgrades (lifts M22, M31).
6. Boss kit: altars with offerings, phases, powers with cooldown, new attack shapes (beam, nova, fire wall, root, chain) (lifts B1-B8, M39).
7. Creature abilities: healer, wall-passing flyer, burrower, hover-and-disable, nest spawners, leap, aquatic swimmers (lifts V4, V6, V12-V14, V16, V19-V24).
8. Boats and sailing, mounts, swimming (lifts M5-M7, F3).
9. Map screen, weight, raids event spawner, portals pair (lifts M2, M9, M8, M30).
10. Fishing and cooking station; breeding timers (lifts M37, M38, M36).

**Model / art**
- 8 boss models (new): thunder elk, rootwarden, sump tower, rime wyvern, beacon colossus, hive empress, magma stag, chain titan; a mount model; boat and sail models; building piece set from level pieces (`log_cabin`, `stone_wall_segment`, `fence_segment`); cinder queen.
- picture wanted: a hand-drawn concept sheet for each of the 8 boss silhouettes and the biome ring colour scheme.

## 10. Not verified

- Looked up: Wikipedia (release dates, 1.0 in September 2026, biome list, 8 bosses, skills cap 100, food, combat kinds, eitr, travel); valheimmap.com boss table (health, offerings, powers, drops and attack names for all 8); valheimdatabase.com progression (offerings; the sites conflict on The Queen's summon and on Yagluth's offering, so both are noted); valheimwiki.wiki enemies and creatures pages (health, behaviour, taming times and mounts); valheimhub.wiki (weaknesses, death penalty table, tombstone); valheimdb.com and valheimmap.com skills (24 skills, 5% loss, 10-minute grace); Fextralife (Eikthyr page, food numbers); search summaries (parry 0.25 s, dodge cost 15, parry multipliers, backstab values, food slots, stability numbers, world radius about 10 km, zone size 64 m). About 100 numbers.
- Still from memory: drake health, cultist attacks, Surtling and troll details, stone golem weakness, base carry weight 300, day length, autosave interval, item upgrade level cap, number of raid rules, tree-fall mechanics, sailing details, fishing, world modifier names, Eikthyr lightning, Elder root attack, run length. Most carry "(memory)" above.
- Conflicts and doubts: Neck as ranged (page) versus melee (memory); Greyling as passive until provoked (page; unsure); base stamina 50 or 75; backstab x2-x10 or x3 and x10; Moroi-like source differences do not apply here; skill grace 10 minutes (valheimdb) versus none on another page.
- Our side: WHAT_WE_HAVE only; no code opened. A third-person block sandbox is untested.
- For the owner: signature behaviours kept with new looks: Troll boulder throw, Deathsquito one-shot, Gjall, the Elder's roots, and the Draugr/skeleton crypt key chain. Co-op and PvP are out of scope by the task.
