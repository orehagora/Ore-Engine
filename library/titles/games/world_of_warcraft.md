# Breakdown: World of Warcraft (2004 original release, version 1.x "classic" rules; all other players are AI)

Facts were looked up on the Warcraft wiki (warcraft.wiki.gg) and Wikipedia, see section 10; every line is in our own words.
Our side comes from `library/titles/WHAT_WE_HAVE.md`. Numbers are the late 1.x ruleset (the one people call classic) unless stated.
Online-only parts (real players, servers, subscriptions, chat with strangers) are replaced by AI stand-ins (section 5).

## 1. Core idea

A third-person online fantasy world where you make one hero (a race and a class), kill things for experience, loot and
quest rewards, and climb from level 1 to the level cap (60) while the world's danger rises zone by zone. Fights are
real-time but paced by cooldowns, mana/rage/energy and a threat list, so a group splits into a tank who holds the
enemies, healers who keep people alive, and damage dealers who must not pull the enemies' attention. The top of the
game is 5-player dungeons and 20-40 player raids, with a player-run economy (auction house, crafting professions) and
a weekly player-versus-player rank. Remove the persistent shared world, the class-role trio with threat, the loot and
gear ladder, or the economy, and it stops being this game. Our version runs it offline: the "other players" are bots.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | Third-person orbit camera | Camera orbits the hero with mouse; zoom in and out to first person; movement is camera-relative; right mouse steers. |
| 2 | Click or key targeting | Select one enemy or friend (click, Tab cycles nearby enemies); all abilities act on the target; a target frame shows its health, level and cast bar. |
| 3 | Walk, run, jump, swim, mount | Run speed is the base; riding mounts (from level 40, memory) raise it by 60-100% (memory); swimming has a breath bar; falling does damage. |
| 4 | Auto-attack | Melee swings by itself at the weapon speed while in range; abilities are on top; ranged classes auto-shoot with a wand or bow. |
| 5 | Ability bars and cooldowns | Hotbars of abilities; each has a cost, a range, a cast time (instant or seconds) and a cooldown; a shared 1.5 s global cooldown for most. |
| 6 | Resources by class | Mana (casters, healers, hybrids), rage (warrior and bear form; builds when hitting and being hit, decays out of combat), energy (rogue and cat form; refills about 20 per 2 s, memory), combo points (rogue and cat finishers). |
| 7 | Health and regeneration | Health bar; regenerates slowly out of combat; eating and drinking sitting down restores health or mana over about 18-30 s (memory) but breaks if hit. |
| 8 | Threat table | Every enemy keeps a list: damage is 1 threat per point, healing 0.5 per effective point shared among enemies that see it; tank stances multiply threat by 5 (that wiki's current figure; vanilla value unconfirmed); a non-tank who passes 110% of the tank's threat in melee (130% at range) takes the enemy. Taunt copies the top threat. |
| 9 | Interrupts and crowd control | Stun, root, sleep, fear, polymorph and similar; casts can be interrupted by hits and by kicks; diminishing returns on repeated crowd control (memory). |
| 10 | Buffs and debuffs | Timed effects, long ones for out-of-combat prep (30-60 min, memory); damage-over-time poisons and bleeds; dispel and cure. |
| 11 | Talents | From level 10 one point per level, 51 points at level 60 (memory), three trees per class; a point total of 5 per tier must be spent to open the next tier; a paid reset costs more each time (memory). |
| 12 | Experience and levels | 4,084,700 XP total from level 1 to 60; kill XP falls as the enemy turns grey (grey line at level 60 is enemy level 51; level 20 is 13; level 40 is 31); quest XP drops to 10% when you are 10+ levels above the quest. |
| 13 | Rested bonus | Resting at an inn or city builds a bonus that doubles kill XP until used up (the wiki's current rates: 5% of a level per 8 hours in an inn, up to 150%; the 1.x rate is different, memory). |
| 14 | Quests | NPCs with a marker give tasks (kill n, collect n, deliver, escort, explore, a chain); rewards are XP, money and a choice of items; log of 20 quests (memory). |
| 15 | Gear and item quality | Slots for head, shoulders, chest, hands, legs, feet, cloak, two rings, two trinkets, neck, weapons; items are grey, white, green, blue, purple, orange (memory); stats and armour; level and class requirements; bind on pickup or on equip. |
| 16 | Durability | Gear wears with deaths and fights; broken gear is useless until repaired by a vendor for money. |
| 17 | Bags and bank | Bags of different sizes in slots (memory: 5 bag slots); a bank in cities with its own slots; mailbox sends items and money between characters. |
| 18 | Vendors and money | Copper, silver, gold (100 each); NPCs buy grey items and sell basics; repair costs money. |
| 19 | Professions | Two main (gathering: mining, herbalism, skinning; crafting: blacksmithing, tailoring, leatherworking, alchemy, engineering, enchanting) plus first aid, cooking, fishing; skill 1-300 raised by use (memory). |
| 20 | Auction house | Seller lists a stack for 12, 24 or 48 hours with a starting bid and optional buyout; a deposit of 15%, 30% or 60% of the vendor price is paid at listing and is lost if the item does not sell; the house takes 5% of the winning price; outbid money is returned. |
| 21 | Grouping | Party of up to 5, raid of up to 40; shared kill credit and XP (group XP per kill is lower); loot methods: free-for-all, round robin, master loot, group loot (roll above a quality), need-before-greed with a need/greed/pass roll. |
| 22 | Guilds | A named group with a chat channel, a rank list and a shared tabard; no guild bank in 1.x (memory). |
| 23 | Death and the corpse run | At 0 health you become a ghost at the nearest graveyard and run back to your body to come back at half health; or accept a spirit healer: 25% durability loss to all gear plus a resurrection sickness of up to 10 minutes; a first death costs 10% durability on worn gear; a ghost killed again loses another 10%. |
| 24 | Resurrection by others | A class spell or item can raise you at your corpse (reduced health) and costs little. |
| 25 | Hearthstone | An item that teleports to your set inn once every 60 minutes (memory); the inn is where you rest. |
| 26 | Flight paths | Pay a flight master to be carried between discovered towns along a fixed route; no control during the flight. |
| 27 | Combat log and chat | Text channels (say, party, guild, trade, general) and a log of every hit. |
| 28 | Aggro radius | Enemies notice you inside a radius that grows with their level over yours: about 20 yards at the same level, 1 yard more or less per level of difference, minimum 5, maximum 45 (reached 25 levels above you); height difference counts more than flat distance. |
| 29 | Social assist and leash | An enemy that joins a fight pulls its neighbours at roughly its assist radius with no threat to start; an enemy dragged too far from its spot (or one that cannot reach you) resets, heals fully and walks home (leash; distance memory). |
| 30 | Respawn | Killed enemies return after a timer (minutes by kind, memory); rare spawns have long timers; bosses in instances reset on a weekly or 3-day lockout (memory). |
| 31 | Instances | A group (5 or a raid) enters its own copy of a dungeon; cleared bosses stay dead until the lockout ends; no one outside can join. |
| 32 | Player versus player | Flagging for combat with the other faction; honor from kills; a weekly rank list; battlegrounds with set goals (below). |
| 33 | Honor and ranks | Needs 15 honorable kills in a week to count; rating decays 20% each week, at most 13,000 gained a week; 14 ranks, rank 2 at 2,000 and rank 14 at 60,000 rating points; same-target kills pay less; a kill of a target 10+ levels below you pays nothing. |
| 34 | Battlegrounds | Three by patch 1.12 (a flag-capture ground, a resource-point ground and a large 40-a-side siege ground); team of 10, 15 or 40 (memory); queue and teleport in. |
| 35 | Day and night | A world clock; some enemies and events by time; nights are dark. |
| 36 | Weather and ambient sound | Rain, snow, dust in zones; each zone has its own music and ambience. |
| 37 | Mounts and pets | A hunter pet follows and fights; companions are cosmetic only (memory). |
| 38 | Stealth and detection | Rogues sneak; enemies detect stealth inside a short range reduced by level difference; stealth detection items exist. |
| 39 | Cinematic opening and character creation | A race and class choice, a face, hair and name, then a start zone per race. |
| 40 | Saving | The server keeps everything; our version autosaves one character slot (new). |

## 3. Themes and features

- A high-fantasy world at war: two rival factions (a human-dwarf-elf side and an orc-undead-tauren-troll side), races with
  their own towns, starting zones and a racial ability each.
- Nine classes (memory) in three roles (tank, healer, damage), each with trees; no class does everything.
- Zones built for level bands, from sunny starting meadows to desert, swamp, snow, jungle, volcano, plague lands.
- Big capital cities as hubs for trade, banks, auctions and guild halls.
- Dungeons (about 16 five-player, memory) and seven raid kinds, the biggest taking 40 players (Molten Core 10 bosses,
  Blackwing Lair 8, Temple of Ahn'Qiraj 12, Onyxia 1; Zul'Gurub and the ruins version are 20-player, the raid list also
  holds a late plague raid).
- An economy where most gear is crafted or looted and sold by players.
- Tone: bright, humorous, a little cartoony art; quest text with jokes.
- Modes: normal servers, player-vs-player servers, role-play servers (memory); one character per slot.

## 4. Level layout and count

**Count (original release):** two continents (memory: about 30 outdoor zones in total); about 16 five-player dungeons and
7 raid instances; 3 battlegrounds by 1.12; a hundred or more flight-path towns (memory).

**Order and gates:**
1. A start zone per race (levels 1-10), one town with every basic trainer.
2. Zones follow level bands: a pair of 10-20 zones, 20-30, 30-40, 40-50, 50-60; each has a quest hub per band and a
   dungeon near its top.
3. Gates are level (enemy levels), distance (long walks between continents by boat or zeppelin) and flight paths
   discovered by visiting.
4. At 60: dungeons for gear, then raids in a fixed ladder (the 20-player ones first, then the 40-player ones, then the
   late plague raid); each raid needs gear from the previous one and "attunement" quests for a few.
5. Reputation with factions opens vendors and gear (memory).

**Layout style and rules (a style, not a map):**
- Zones are large open outdoor areas with roads between quest hubs; enemies sit in camps and along paths.
- Camps: a camp of 3-8 same-kind enemies with a leader; a few rare patrollers; elites in marked spots.
- Dungeons: a linear or looped run of 3-6 rooms, 5-10 bosses, trash packs between; the boss at the end opens a door or a shortcut.
- Cities: dense hub with a bank, an auction house, vendors, trainers for each class and a flight master.
- Run length: about 4 to 8 days played (100-200 hours, memory) to reach 60 and then months of raids; a TV-sized version is far shorter.

**Scaled for our TV game (suggestion):** one continent of 4 zones at four level bands (1-10, 10-20, 20-30, 30-40), one
capital with auction, one 5-bot dungeon with 4 bosses, one raid-lite with 2 bosses for 10 bots, a 2-sided small
battleground; 2-4 hours for the auto-player.

picture wanted: one top-down map in our own style showing four zone bands as rings from a start town to a dungeon at the edge.

## 5. Everything with AI

Health/damage class: light = dies in 2-4 hits of our player, medium = 5-10, heavy = 10-20, boss = a long bar. Numbers
in the middle are the original's unless marked; creatures are grouped by behaviour pattern (25 enemy patterns plus
characters, party bots, rivals and economy stand-ins). All replacements are new creatures; named models in brackets.

### 5a. Enemy patterns

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Passive critters (rabbit, sheep, frog) | Wander, never attack, flee when hit; give almost no XP; grey after a few levels. | `bird` and `fish` (existing) |
| E2 | Aggressive wild beasts (wolf, boar, spider, bear) | Notice within the aggro radius (about 20 yd at equal level, 5-45); chase at about run speed; melee 1 swing per 2 s (memory); loot skin. | `wolf`, `boar` already near; use `wolf` renamed "hill prowler" / `giant_beetle` (existing) |
| E3 | Humanoid camp members (bandits, tribesmen) | Aggro by radius; call neighbours (assist radius, social aggro) so one pull brings the camp; flee at about 20% health to bring more (memory). | `goblin` (existing) as "lantern raiders" |
| E4 | Caster humanoids | Keep range 20-30 yd; cast a bolt every 3 s with a 2-3 s cast (memory); when out of mana they melee or run; interruptible. | `s_wizard`-style staff acolyte; new model "bog hexer" |
| E5 | Fleeing-at-low-health enemies | At about 15-20% health run away at normal speed and call for help; the player loses XP time. | `imp` (existing) |
| E6 | Wandering patrol / path walkers | Walk a fixed circuit of waypoints at walk speed; stop at corners; aggro when you cross their path. | `skeleton_warrior` (existing) as "road wardens" |
| E7 | Ambushers (burrowers, stealthers) | Hidden or buried until within about 5 yd; then strike with a stun; reveal on hit. | `scorpion` and `sand_worm` (existing) |
| E8 | Elites | Marked with a dragon ring; about 3-5 times the health and more damage than a normal of the same level (memory); built for a group; do not leash easily. | `armoured_ogre` (existing) |
| E9 | Healers among enemies | Cast a heal on the lowest ally in range; priority target for interrupts; flee when alone. | `s_chef`-style tender; new model "moss mender" |
| E10 | Summoners | Stand back and call 1-3 helpers every 30 s (memory); helpers die with the summoner (not always). | `wraith` calling `ghost` (existing) |
| E11 | Undead risers | Corpses reanimate after a few seconds unless the body is dealt with; immune to some crowd control. | `zombie` renamed "ashen walker" (existing) |
| E12 | Pets with owners | A beast bound to a master; chases the master's enemy; the master gets stronger if the pet dies or vice versa. | `rat` pack plus `shadow_hound` (existing) |
| E13 | Totem or turret users | Plant a stationary pulse that buffs allies or damages in a radius; kill it to stop. | `turret` (existing) |
| E14 | Poisoners and bleeders | Hits apply a damage-over-time that stacks a few times and ticks every 3 s (memory); cured by antidote. | `snake` (existing) |
| E15 | Stunners and fear-casters | A fear makes you run in a random direction for 4-8 s (memory); stuns freeze for 3-6 s. | `jellyfish` / `floating_eye` (existing) |
| E16 | Stationary monsters | Root to a spot, hit anything in range with large melee or a bolt; do not leash. | `carnivorous_plant` (existing) |
| E17 | Flying and breathing creatures | Fly low over a loop; swoop and breathe a cone every 15-20 s (memory); drop to hover when engaged. | `dragon_red` renamed "ashwing" (existing, 74 accepted) |
| E18 | Swimmers (murlocs, crabs, turtles) | Stay in or near water; ambush at the shore; swarm in groups of 3-5. | `crab`, `snapping_clam` (existing) |
| E19 | Town guards | Level 60+ stationary or patrol; kill hostile-faction players on sight and enemies attacking friendly NPCs; immune to threat. | `knight_enemy` (existing) |
| E20 | Rare spawns | One named creature at a long respawn (hours, memory); wanders a big loop; drops a good item at a fixed chance. | new model "moss colossus" |
| E21 | Enrage-at-low-health enemies | Below about 30% health, damage and speed up by about 50% (memory) for the rest of the fight. | `orc_brute` (existing) |
| E22 | Charmers and mind controllers | Take a party member's body for 10-20 s; the member fights the group; broken by damage. | `wasp_swarm` with spore dust; new model "dream toad" |
| E23 | Kiting ranged enemies | Retreat as you close; shoot at 30 yd at a steady rate; run to their camp when low. | `skeleton_warrior` bow variant (existing) |
| E24 | Mount and wagon enemies (riders, cavalry) | Fast approach, trample, then a melee fight; one dismounts at half health. | new model "hare-rider" |
| E25 | World boss | A giant at a fixed spot with a long respawn (days, memory); needs a raid; large area attacks. | new model "mountain thrasher" |

### 5b. Bosses (every boss pattern covered)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Dungeon tank-and-spank boss | Stands in one place; high health, strong melee at the tank (threat-held); a loud telegraph every 20-30 s (a big hit, a stun or knockback, memory). | `stone_golem` (existing) |
| B2 | Boss with adds | Calls waves of 2-6 adds at set health points (75/50/25%, memory); adds must die or be tanked while the main one is fought. | `spider_queen` (existing) |
| B3 | Phased boss | Changes moveset at health marks; sometimes leaves the arena and returns; may switch tank target. | `wyrm` (existing) |
| B4 | Boss with a random-target debuff | Marks a random player every 10-20 s (a bomb, a fire, a curse); the marked must run out or be dispelled. | `fire_sprite` swarm (existing) |
| B5 | Fire raid boss with a room-wide pulse | A whole-room damage burst every 90 s (memory) unless you have resistance gear. | `gargoyle` (existing) |
| B6 | Four-boss chain (council) | Four enemies fought together; each has a separate role; must be killed within a short time of each other or they heal. | `s_hero`-type knights, new model "trio of lamp-bearers" |
| B7 | Dragon (raid, 40) | Flies off a platform, breathes a line, tail sweep; phases: ground, air, ground; knocks players back. | `dragon_red` (existing) |
| B8 | Mind-control raid boss | Takes over 1-3 raid members and makes them hit the raid; priests or tricks remove it. | `lamplight` (existing) |
| B9 | Eye-and-tentacle boss | A fixed body with arms that spawn and must be killed; the eye casts a ray that moves. | `floating_eye` (existing) |
| B10 | Plague gate boss | Poison cloud grows every 30 s; the group must keep moving; a spike of damage at 25%. | `spore_puff` (existing) |

### 5c. Characters and friendly AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Quest givers | Stand at a spot with a marker; talk gives text and tasks; reward at hand-in. | `h_civilian`, `h_farmer` (existing) |
| A2 | Vendors | Sell fixed goods at fixed prices; buy grey; repair gear for money; restock slowly. | `h_builder`, `s_worker` (existing) |
| A3 | Class trainers | Teach skills for money at set levels (every 2 levels, memory). | `s_gent`, `s_witch`-type (`s_wizard`) (existing) |
| A4 | Innkeepers | Set the hearth point; rest bonus building inside. | `s_cosy` (existing) |
| A5 | Flight masters | List discovered nodes; start a fixed flight. | `s_pirate` (existing) |
| A6 | Spirit healers | Stand at graveyards; resurrect you at a durability cost. | `ghost` (existing) |
| A7 | Auctioneers and bankers | Open the auction or bank window; no other behaviour. | `s_maid` (existing) |
| A8 | Party AI (replaces other players) | A tank bot: uses a taunt, holds threat, faces bosses away from the group, stays alive with cooldowns; a healer bot: heals the lowest health ally, rations mana, drinks between pulls, interrupts nothing; two damage bots: attack the tank's target, burn threat carefully (stop at 100% of the tank's threat), crowd-control a mark, kite when hunted; all: follow the leader, loot by need/greed rules, stand in fire never, drink and eat at 60% mana/health. | streamer kit actors `s_knight`, `s_wizard`, `s_ninja`, `s_hero` |
| A9 | Rival players (the other faction) | A bot group that wanders a zone, attacks flagged players when it has a numbers edge, runs at low health, camps the graveyard (memory); in battlegrounds takes goals (a flag, a point) by role. | streamer kit actors `s_rocker`, `s_punk`, `s_skeleton` |
| A10 | Guild stand-ins | A named set of bots with a rank list; chat lines on events; invite at start; one bot is the raid leader that calls a plan before bosses. | `s_streamer`-based bots |
| A11 | Auction traders (AI economy) | A set of bots that post and buy items at a price with noise around a base price per item kind; undercut the lowest by 1-5% (memory); a rare item sells above price. | `s_gent` / `s_afro` shopkeeper figures |
| A12 | Chat spammers and trade channel | Short lines on a timer ("selling X", "need a tank"); no mechanic effect. | text only |

## 6. Goals and achievements

- **Goal:** build one hero from level 1 to the cap, finish the zone quest chains, clear the dungeons and raids, own the best gear, earn gold, and reach a high PvP rank.
- **Win:** no end; milestones are level 60 and each raid boss. **Lose:** a death is a setback (corpse run), never a game over.
- Achievements in our own words (kinds): reach level 10, 20, 30, 40; first quest done; 10 quests done; first dungeon run finished;
  first boss killed with a group; auction a thing for profit; craft ten goods; reach skill 150 in a profession; find all flight points of a zone; slay a rare creature;
  survive a death without losing gear; heal a bot through a whole boss; hold a boss for a full minute without losing it;
  reach rank 3 in the weekly honor list; win a battleground; earn 100 gold; finish a raid-lite; fish a rare catch; name and join a guild.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, "Azeroth", "Warcraft", all place names (Kalimdor, Eastern Kingdoms, every zone and town) | our own world and place names, in the game record |
| Races and class names (human, orc, night elf, mage, warlock...) | new race and class names; same role split (tank, healer, damage) |
| Every named character, faction, deity, lore event and boss | new cast; only the behaviour mechanics are kept |
| Creature names (murloc, gnoll, kobold, boar names with lore) | new creatures with new names and shapes (section 5) |
| Zone layouts, dungeon maps, raid encounter scripts as written | style, rules and counts in section 4; new boss mechanics in our own combinations |
| Item names, set names, quest chains, quest text, item lists, talent trees | new items and quests built from kinds (a staff, a belt, a helm) |
| Music, voice lines, cinematics, art style specifics | our own sounds; PS1 style |
| Real brand marks (a gear logo, the company) | none |

**Not-allowed list for a building agent:** no WoW names, zone names, races, classes by name, boss or NPC names, quest chains,
item names, talent tree layouts, music, or art copies; no exact map copies; no dungeon or raid room layouts; no encounter
scripts copied move for move.

## 8. Match against what we already have

Base it would run on: neither base fits the game. The walking sim has the third-person camera but no combat; the block
sandbox has combat, threat-free AI, a HUD and saving but only in first person. A realistic build is the sandbox base
moved to a third-person camera, so most combat rows score at most 50.

### 8a. Mechanics

| # | Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|---|
| M1 | Orbit camera | Third person follow camera, fixed offset | 30 | add a mouse orbit and zoom to `main.cpp camera` |
| M2 | Targeting and target frame | `Sandbox::looked_at`, boss bar | 30 | add click or Tab target and a frame in `hud.cpp` |
| M3 | Run, jump, swim, mount | Walking and flowing-water swim | 40 | add mounts and a swim state |
| M4 | Auto-attack | Held mine button melee | 40 | auto-repeat on the target; pace by weapon speed |
| M5 | Ability bar and cooldowns | Item hotbar | 20 | new ability data, cooldown timers |
| M6 | Resource kinds | Hunger and health bars | 20 | add mana/rage/energy pools |
| M7 | Health and regeneration | Health 20 and regen at hunger 18+ | 55 | change rates and add a sit-and-eat state |
| M8 | Threat table | None (hostile targets only the player) | 0 | build per-enemy lists and bot taunt |
| M9 | Crowd control and interrupts | `windup` tell, teleport dodge | 15 | new status system |
| M10 | Buffs and debuffs | None (no status on the player) | 0 | new status system |
| M11 | Talents | None | 0 | build point trees |
| M12 | Experience and levels | Experience orbs and levels | 45 | change to a per-level table and XP per kill by level gap |
| M13 | Rested bonus | None | 0 | new inn timer |
| M14 | Quests | None (achievements only) | 10 | build quest log, markers, hand-in |
| M15 | Gear slots and quality | One armour slot | 25 | extend to many slots and quality tags |
| M16 | Durability | Tool uses and armour uses | 60 | repair vendor |
| M17 | Bags and bank | 36-slot inventory, chests | 65 | add bag slots and a bank chest |
| M18 | Vendors and money | Barter trades only | 20 | currency and price lists |
| M19 | Professions | Crafting and smelting recipes | 45 | gathering skill levels |
| M20 | Auction house | None | 0 | build with bot traders |
| M21 | Grouping and loot rolls | Taming pet follow only | 15 | party AI and roll logic |
| M22 | Guilds | None | 0 | data and bot chat |
| M23 | Death and corpse run | Death bundle and wake at bed | 55 | ghost run and a spirit healer |
| M24 | Resurrection by others | None | 0 | spell effect |
| M25 | Hearthstone | Bed return home | 40 | item with cooldown |
| M26 | Flight paths | None | 0 | scripted rides |
| M27 | Chat and combat log | Short HUD messages | 20 | text box |
| M28 | Aggro radius by level | 16 m fixed sense | 55 | scale by level difference |
| M29 | Social assist and leash | Single creature only | 20 | add group call and reset |
| M30 | Respawn timers | Spawn caps and removal | 40 | timed fixed spawns |
| M31 | Instances | Two realms | 30 | copy-per-party dungeon |
| M32 | PvP flag | None | 0 | bot rival rules |
| M33 | Honor ranks | Achievements list | 10 | weekly rank number |
| M34 | Battlegrounds | None | 0 | bot-vs-bot goal modes |
| M35 | Day and night | Day length 600 s and light | 85 | set a day length |
| M36 | Weather | None | 0 | rain particles |
| M37 | Pets | Tamed wolf follows and fights | 60 | hunter pet kinds |
| M38 | Stealth | None | 0 | sight rules |
| M39 | Character creation | Streamer presets | 45 | pick body and kit |
| M40 | Saving | Sandbox save | 80 | add class and gear fields |

### 8b. AI things

| # | Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|---|
| E1 | Passive critters | passive goat, boar | 85 | data change, models exist |
| E2 | Aggressive wild beasts | hostile creature chase | 80 | tune data |
| E3 | Humanoid camps | hostile creature, no group call | 35 | add social assist |
| E4 | Casters | ranged creature (skeleton archer) | 55 | add cast time and mana |
| E5 | Flee at low health | passive flee on hit only | 35 | threshold flee |
| E6 | Patrol walkers | wander only | 20 | waypoint walk |
| E7 | Ambushers | none; hidden creature absent | 10 | burrow and reveal |
| E8 | Elites | health values exist | 70 | data change |
| E9 | Healers among enemies | none | 0 | ally heal |
| E10 | Summoners | none | 0 | spawn helpers |
| E11 | Undead risers | none | 0 | revive timer |
| E12 | Pets with owners | taming code | 40 | owned enemy beasts |
| E13 | Totems | `turret` is a model only | 20 | stationary area attack |
| E14 | DoT hitters | none | 0 | status system |
| E15 | Stun and fear | none | 0 | status system |
| E16 | Stationary monsters | stationary `static` motion set | 45 | root and ranged attack |
| E17 | Flying breathers | dragon fan of bolts | 60 | fliers beyond the dragon |
| E18 | Swimmers | no swim for creatures | 10 | water movement |
| E19 | Town guards | none | 5 | faction rules |
| E20 | Rare spawns | spawn pool | 30 | timer and loop |
| E21 | Enrage | none | 0 | health-mark effect |
| E22 | Charmers | none | 0 | control effect |
| E23 | Kiting ranged | ranged keeps range band | 70 | tune data |
| E24 | Riders | none | 0 | mount model and rule |
| E25 | World boss | dragon | 55 | one big spot boss |
| B1 | Tank-and-spank boss | data attacks `slam`, `volley` | 60 | add threat and tank bot |
| B2 | Boss with adds | none | 10 | wave spawns |
| B3 | Phased boss | none | 10 | health-mark moves |
| B4 | Random-target debuff | none | 0 | status system |
| B5 | Room pulse | area attack | 60 | timed pulse |
| B6 | Council | none | 0 | linked bosses |
| B7 | Dragon raid boss | dragon (bell, dive, breath) | 55 | phases and group rules |
| B8 | Mind control | none | 0 | control effect |
| B9 | Eye boss | none | 5 | arms |
| B10 | Poison cloud boss | area attack | 40 | growing field |
| A1 | Quest givers | villager walk only | 10 | quest data |
| A2 | Vendors | barter list | 50 | money prices |
| A3 | Trainers | none | 0 | skill learn |
| A4 | Innkeepers | bed | 35 | rested bonus |
| A5 | Flight masters | none | 0 | scripted ride |
| A6 | Spirit healers | none | 0 | ghost rules |
| A7 | Auctioneers | none | 0 | auction window |
| A8 | Party AI | sandbox bot, taming pet | 30 | role-based bots |
| A9 | Rival players | none | 5 | rival bot groups |
| A10 | Guild stand-ins | none | 0 | bot data |
| A11 | Auction traders | none | 0 | price bots |
| A12 | Chat spammers | none | 0 | text |

### 8c. Features and layout

| # | Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|---|
| F1 | Large open zones | endless smooth world | 50 | zone records with level bands |
| F2 | Quest hubs | notables and gates | 25 | placed hubs |
| F3 | Capital cities | village (5 huts) | 25 | bigger town |
| F4 | Dungeons | caves, Kilnlands | 30 | hand-built instance with 4 bosses |
| F5 | Raids | Hollow Steppe boss | 15 | large boss room, 10 bots |
| F6 | Battlegrounds | none | 0 | a small flag map |
| F7 | Flight network | none | 0 | scripted rides |
| F8 | Zone level bands | biome rules | 40 | enemy level by zone |
| F9 | Auction/bank UI | chest and trade screens | 45 | auction window |
| F10 | HUD for many bars | sandbox HUD | 50 | add bars |
| F11 | Quest log UI | achievements overlay | 25 | list screen |
| F12 | Character creation | none | 20 | simple picker |

Counts: mechanics 40 (80 or more: 2), AI 47 (80 or more: 2), features 12 (80 or more: 0). Total 99 rows, 4 at 80 or more (4%).

## 9. To build (everything under 80)

**Code**
1. Third-person orbit camera with click and Tab targeting (M1, M2, M3): needed by every combat row.
2. Ability system with cooldowns, resources and a status system (M5, M6, M9, M10, E14, E15, E21, E22, B4, B8): the heart of the fights.
3. Threat tables, tank and healer bot roles, party AI (M8, M21, A8, B1, B2, B3): what makes it group play.
4. Quest log and level-banded enemies (M12, M14, F2, F8, A1).
5. Currency, vendor, auction and bot traders (M18, M20, A2, A7, A11, F9).
6. Social assist, leash and respawn rules (M28-M30, E3, E5, E6, E20).
7. Gear slots, durability, corpse run and spirit healer (M15, M16, M23, M24, A6).
8. Instance copies and raid boss moves (M31, B-rows, F4, F5).
9. PvP bots and a small battleground (M32-M34, A9, F6).
10. Flight paths, hearth, rested, weather, stealth (M13, M25, M26, M36, M38, A5).

**Model / art**
- New: "bog hexer", "moss mender", "moss colossus", "dream toad", "hare-rider", "mountain thrasher", "trio of lamp-bearers".
- Capital town set of level pieces; dungeon room set; auction house building; flight perch.
picture wanted: a menu mock-up of the ability bars and target frame at 276 x 191 so the HUD fits.

## 10. Not verified

- **Looked up (site names):** warcraft.wiki.gg (threat, aggro radius, experience, auction house, honor system (pre-2.0), loot, classic raid bosses, death results via search summary), Wikipedia (launch date, group sizes).
- **Not found on the pages read:** vanilla class and race counts, level cap 60 statement on the same page, dungeon count and list, talent totals, flight master details, resurrection sickness exact length (sources differ: up to 10 minutes), durability numbers beyond the 10% / 25% summary. All of these are marked "(memory)" above.
- **Still from memory:** run speeds, rage and energy rates, mount speeds, rested rate in 1.x, bag count, hearth cooldown, CC diminishing returns, elite multiplier, respawn timers, boss health marks, rare spawn timers, 51 talent points.
- **Version note:** the wiki threat and experience pages describe the modern game in parts; numbers for 1.x may differ.
- **Our project:** read only `WHAT_WE_HAVE.md`, no code opened.
- **Flag for owner:** the threat table, tank-healer-damage trio and corpse run are the game's trademark; kept as mechanics, new look and names.
