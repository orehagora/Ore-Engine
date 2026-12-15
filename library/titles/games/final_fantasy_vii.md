# Breakdown: Final Fantasy VII (1997, original release; party role-playing game with menu battles)

Facts looked up on Wikipedia (release dates, gameplay overview, plot line), the FF7 modding community's flat wiki (damage-formula pages), and web-search results from StrategyWiki, Game Rant, GiantBomb and the Final Fantasy fandom wiki snippets (party size, materia colours, summon count, limit-break levels); the Fandom wiki, StrategyWiki and a research wiki refused or lacked automated reads, so many numbers are marked "(memory)". Version: the 1997 PlayStation original; the PC version's data is the same structure (the formula page warns console values may differ). Our project facts come from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

You walk a party of up to three through a long story across towns, dungeons and a world map. Random fights break out; in each fight every character and enemy has a gauge that fills with time, and when yours is full you pick a command from a menu (attack, magic, item, summon, a special move). Spells and stats come from small coloured gems (materia) placed in slots on weapons and armour, and a fight-fed limit meter lets each character unleash a signature move. Between fights you shop, rest, solve small puzzles and play event minigames, and vehicles open the world step by step. It stops being this game without: the time-gauge menu battle, equippable power gems that level up, random encounters, a party of three drawn from nine characters, and a long linear story with side content.

## 2. Mechanics

Camera and view
- **Field view**: fixed, pre-drawn angled backgrounds with 3D characters walking on them; the camera angle changes per screen.
- **World map view**: a 3D map seen from above and behind, rotatable; vehicles change speed and what you can cross.
- **Battle view**: a separate arena with the party on one side and enemies on the other, cinematic camera moves for attacks.

Movement
- **Walking on fixed screens**: eight-direction walk and run (a run button); exits and ladders mark transitions.
- **World map travel**: walk, ride a chocobo, board vehicles (a buggy-like car, a boat, a plane, a submarine, memory); natural barriers (mountains, sea) block foot travel.
- **Interaction**: a button to talk, open chests and read signs; hidden items in the scene.

Combat
- **Active Time Battle**: each fighter has a gauge that fills at a rate set by Speed (its Dexterity); a full gauge gives a menu turn; enemies fill their own gauges; a wait or active setting decides whether the gauges pause while a menu is open.
- **Commands**: attack, magic, summon, item, steal and other commands come from equipped materia; defend and change row exist (memory).
- **Party of three**: only three fight; the rest sit out; swapping at the menu (Wikipedia notes only three can be used at a time).
- **Physical damage formula**: (Power / 16) x (Attack + [(Level + Attack) / 32] x [(Level x Attack) / 32]), then a random factor of 3841-4096 out of 4096, then reduced by the target's Defense; barrier effects reduce it further.
- **Magical damage formula**: (Power / 16) x ((Level + Magic Attack) x 6), same random factor, reduced by Magic Defense.
- **Damage cap**: damage tops out at 9999 per hit for ordinary actions (memory; a known overflow glitch exists in the calculation, read).
- **Critical hits**: physical hits can crit for a multiplied hit (multiplier memory).
- **Elements**: fire, ice, lightning, earth, poison, gravity, water, wind, holy; a target can be weak (double damage), resistant (half), immune (none) or absorb (heals) (memory).
- **Rows**: front row hits harder and takes more; back row halves physical damage dealt and taken (memory).
- **Status effects**: poison, sleep, paralysis (stop), confusion, berserk, silence, slow, haste, regen, barrier, shield, darkness, frog, mini and others (memory for the full list).
- **Escape**: hold two shoulder buttons to run away unless the fight forbids it (memory).
- **Back attack and pre-emptive**: a fight may start with the enemies or the party fully charged, or the enemies behind you (flags exist on equipment bonus: pre-emptive chance and encounter rate; read).
- **Counter and cover**: some characters or gear counter a hit or cover an ally (chance fields exist, read).
- **Limit Break**: a limit gauge fills when the character takes damage; at full, a command appears; there are four limit levels and seven limit moves per character (two for each of levels 1-3, one at level 4), except two characters (read); the player picks the active limit level; kills and uses unlock individual moves (read).
- **Summons**: 16 summon spells in all plus a master orb that gives all of them (read); each can be cast a limited number of times per battle, one more per materia level, up to five at master (read).
- **Experience and levels**: kills give experience and AP; level raises stats; level cap 99 (memory).

Resources and crafting
- **Materia system**: coloured gems in five groups (magic green, command yellow, summon red, support blue, independent purple; read); equipped in weapon and armour slots; some slots are linked in pairs so a support gem modifies its partner; each gem gains AP and levels up to a maximum, and a mastered gem makes a fresh copy of itself (read).
- **Equipment**: a weapon, an armour and an accessory per character, with slots and growth; each character has their own weapon class (memory).
- **Shops and gil**: buy and sell weapons, armour, items and materia; inns restore HP and MP and clear status (read).
- **Items**: potions, ethers, revive items, stat seeds, tents; item and key-item lists (memory).
- **Stealing and morphing**: some commands steal an item or turn an enemy into an item.

World rules
- **Random encounters**: on fields and the world map, a fight starts at random intervals as you move; encounter rate can be changed by gear (read); story fights are scripted.
- **Disc structure**: three discs for story phases.
- **Vehicles and mounts**: chocobos can be caught, bred and raced (read: chocobos ridden to unreachable areas).
- **Minigames**: short story-linked event games and a theme park of arcade games, racing and snowboarding (read in outline; list memory).
- **Optional super-bosses and secret characters**: two optional recruits (Vincent, Yuffie) and optional giant bosses such as Ruby and Emerald Weapon.

Saving and UI
- **Menu**: party, items, equip, materia, status, order, limit, config, save (memory).
- **Save points** on the world map and in dungeons, plus anywhere on the world map.
- **Dialogue boxes** with portrait-less text; choice prompts.
- **Battle HUD**: HP, MP and the gauge per party member; enemy names; limit meter.

## 3. Themes and features

- **A mercenary ex-soldier joins a group fighting a power company that drains the planet's life; the quest turns to a superhuman rival** (Wikipedia, own words).
- **Industrial-fantasy setting**: steam and neon cities next to forests, deserts and ancient ruins; dark and funny by turns.
- **Party of nine playable characters** (Wikipedia names nine), three at a time.
- **Theme park**: a floating amusement town with arcade games and races.
- **Chocobo racing and breeding**: a side game that yields rare items and mounts.
- **Optional bosses and hidden characters.**
- **Trading and shopping hubs** in towns.
- **Cutscenes**: CGI scenes of about 40 minutes in total (read).
- **Mood**: a mix of sad story beats, humour and spectacle.

## 4. Level layout and count

- **Count**: about 3 discs; towns about 15, dungeons about 25, one world map with about 10 regions (memory for all counts).
- **Layout style**: a sequence of fixed field screens (rooms) joined by exits, with chests and hidden items; dungeons are strings of screens with a puzzle or boss at the end; towns have shops, an inn, and a few NPC rooms; the world map joins the sites.
- **Rules**: each field screen is a fixed 2.5D scene; encounter zones cover dungeons and the world map; towns have none.
- **Pacing**: story beat, dungeon, town, boss, new vehicle that opens a new map region; long cutscene moments.
- **Progression and gates**: a mix of story locks and vehicle gates; each vehicle opens new terrain (read); items like keys and materia unlock paths; the party changes by story.
- **Run length**: about 35-50 hours to finish; 100+ with all side content (memory).
- **Optional side content**: minigames, breeding, a hidden cave, hidden bosses.
- **Boss count**: about 40 bosses (memory); 3 big set-piece bosses with minions at disc ends.

## 5. Everything with AI

Enemy AI is scripted per enemy: each has a stat block, weaknesses, an attack list with a chance for each, and conditions (health below a share, status, which party member is front row) that choose an attack; a few counter physical hits or magic. Enemies fill their gauges at set speeds. There are roughly 250 enemy types (memory); the table groups them by behaviour pattern (more than 20 distinct patterns). Replacement creatures are new, from the project's finished models; the original creatures are not used.

Health and damage class: light / medium / heavy / boss relative to the level.

### Regular enemies by behaviour pattern

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Rifle and baton soldiers (company guards in squads) | Appear in groups of 2-4; each picks a basic attack or a rifle shot; sometimes a defensive crouch; light health; low damage. | **Capling guards** [`goblin`] with slings, groups of 3. |
| E2 | Small patrol robots and sweepers | Fixed attack list of a gun burst and a grenade drop; lower defence in the back after a hit; light-medium health. | **Wheel sentry** [`wheel_sentry`], **Hover mine** [`hover_mine`]. |
| E3 | Wild dogs and wolves (fast beasts) | Gauge fills fast; bite or pounce; occasional howl that calls another; light health. | **Gristle runner** [`alien_crawler`]. |
| E4 | Winged insects and birds (fliers) | Attack from the air; evasive; can only be hit by long reach or magic; physical hits miss often (memory). | **Wasp cloud** [`wasp_swarm`], **Bat** [`bat`]. |
| E5 | Self-destruct fire balls (bombs) | Grow with time; grow dangerous at low health; explode for fire damage; absorb fire; die to ice. | **Spore puff** [`spore_puff`], explodes at low health. |
| E6 | Counter-attackers (a monster that returns a physical hit) | Counters physical attacks with an attack list; magic avoids it; medium health. | **Snapping clam** [`snapping_clam`]. |
| E7 | Undead and ghosts | Weak to holy and healing spells (which hurt them) and revive items (which kill them); drain MP or poison; medium health. | **Ghost** [`ghost`], **Wraith** [`wraith`], **Skeleton** [`skeleton_warrior`], **Zombie** [`zombie`]. |
| E8 | Slimes and gooey blobs | Poison or paralysis touch; split or regrow; low defence to physical. | **Bog slime** [`slime`]. |
| E9 | Sleep and poison spore plants | Spray a status cloud; wait in the open; light health. | **Carnivorous plant** [`carnivorous_plant`], **Mushroom walker** [`mushroom_walker`]. |
| E10 | Thieves and item-snatchers | Steal an item from the party and run; flee at low health; drop the item when killed. | **Rat** [`rat`] snatchers; flee at low health. |
| E11 | Heavy armoured tanks (armour, shells, giant beetles) | High defence; low speed; charge attack; weak to a specific element. | **Giant beetle** [`giant_beetle`], **Stone golem** [`stone_golem`]. |
| E12 | Fire and ice elementals | Absorb their element; heal on being hit by it; cast their element at range; weak to the opposite. | **Fire sprite** [`fire_sprite`], **Ice elemental** [`ice_elemental`]. |
| E13 | Mages and spell-casters | Stay in the back; cast element spells and status; low defence, high magic. | **Thunder priest** [`s_wizard`], **Imp** [`imp`]. |
| E14 | Water and swamp monsters | Weak to lightning; attack from the water; reduce your defence; aggressive in a group. | **Sewer gator** [`sewer_gator`], **Crab** [`crab`], **Snake** [`snake`]. |
| E15 | Ambush box monsters (a chest that is a monster) | Look like a chest; wake when opened; a strong first hit. | **Treasure mimic** [`treasure_mimic`]. |
| E16 | Giants and brutes | Slow, heavy hits; knock a party member out of the front row; high health; guard rooms. | **Orc brute** [`orc_brute`], **Armoured ogre** [`armoured_ogre`], **Yeti** [`yeti`]. |
| E17 | Scorpions and spider-like tail attackers | Counter after a hit; sting with poison or a tail sweep; medium health. | **Scorpion** [`scorpion`], **Spider** [`spider`]. |
| E18 | Machines with parts (gun arm, shield arm) | Multiple targets on one body; destroy a part to remove an attack; counter on part destruction; repair themselves. | **Mech walker** [`mech_walker`]. |
| E19 | Floating eyes and orbs | Cast status and drain; float so physical misses; die to magic. | **Floating eye** [`floating_eye`], **Jellyfish** [`jellyfish`]. |
| E20 | Worms and burrowers | Burrow and surprise from below; knock out of formation; large health. | **Sand worm** [`sand_worm`]. |
| E21 | Dragons and wyverns (field bosses) | Breath fan; tail whip; fly out of reach and come back; very high health. | **Wyrm** [`wyrm`], **Gargoyle** [`gargoyle`]. |
| E22 | Gates, cannons and turrets | Fixed position; repeated shot; weak spot; destroyable. | **Turret** [`turret`], **Tiny UFO** [`tiny_ufo`]. |
| E23 | Haunted gear and armour | Appear as armour; attack list with parry stance; weak to lightning. | **Haunted armour** [`haunted_armour`], **Dark knight** [`knight_enemy`]. |
| E24 | Rolling and charging wheels | Charge across the row and then retreat; damage by ramming. | **Wheel sentry** [`wheel_sentry`]. |

### Bosses (grouped by pattern)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Multi-part scorpion-machine boss | Tail raises a counter laser when you attack the body while it is up; guard stance; kill-order trick. | **Mech walker, enlarged** [`mech_walker` x3]. |
| B2 | Giant tentacle and water bosses | Many targets; pull a character in and hold them; regrow limbs. | **Sand worm giant** [`sand_worm` x3]. |
| B3 | Boss with a time limit or a collapse | Fight while a timer counts; attack list changes on halves; guard or sacrifice. | **Idol warden** [`idol_head`]. |
| B4 | Boss pairs and trios (one heals, one attacks) | Multiple enemies, kill-first target; one revives; shared health. | **Rafter pair** [`spider_queen`, `spider`]. |
| B5 | Dragon summon boss | Calls helpers; breath; low-health enrage. | **Wyrm** [`wyrm`], retinted. |
| B6 | Giant weapon-bosses (the biggest set-pieces, optional super bosses) | Huge health, multi-target body, rotating attacks, phase changes, counter on a stat. | **Ashen titan** [`dragon_red` scaled up] with new multi-part body; super bosses are retinted. |
| B7 | The superhuman rival (final antagonist, many phases) | Multi-phase; summon-style finishing move; fights with a stolen power; final form with a cinematic. | **Hollow sovereign**: new model, tall robed figure of mirrored glass. |
| B8 | The party's own summons used as allies in battle | Appear for one turn and do a huge effect; limited casts. | **Wisp spirits** [`fire_sprite`, `ghost`, `wyrm`] summon visuals. |
| B9 | Companion NPCs fighting alongside (guest allies) | Controlled by script for a fight or two. | **Guest fighters** [`h_adventurer`]. |

### Friendly and neutral AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | Shopkeepers and innkeepers | Stand at a counter; menu on interact; fixed stock and price (stock memory). | **Shop clerks** [`h_farmer`, `s_chef`] (villager model). |
| N2 | Townspeople | Wander or stand; one or two lines; some give hints, items or start side quests. | **Villagers** [`h_civilian`, `s_granny`, `s_pupil`]. |
| N3 | Chocobo stable and racing opponents | Racers with stats and a rider; breeding results by pairing. | **Hopper birds** [`bird` large, new model: tall plump runner]. |
| N4 | Gold Saucer-type arcade opponents | Scripted opponents in minigames (fighting mini-game, shooter, racing). | Scripted dummy opponents. |
| N5 | Party members out of the active three | Idle in the background; join a battle only when swapped in; may get story events. | Party roster of nine [`h_swordsman`, `h_fighter`, `s_catfolk`, `h_healer`, `h_mage`, `s_robot`, `s_ninja`, `h_hunter`, `h_marine`]. |
| N6 | Cait-like fortune-teller helper character and slot-machine limit | A character whose limit is a slot machine; random result. | **Lucky automaton** [`s_robot`] with a slot-roll limit. |

## 6. Goals and achievements

Win: finish the story by defeating the final antagonist; optional: defeat hidden bosses, breed rare mounts, collect all limits and summons. Lose: all three in the party fall in a fight (game over, back to last save).

Achievement kinds:
1. Win the first fight.
2. Learn every limit move of one character.
3. Learn every limit move of all characters.
4. Level a gem to its maximum.
5. Win a fight in under ten seconds.
6. Steal a rare item.
7. Revive a downed ally mid-fight.
8. Beat a boss without using an item.
9. Win a fight with a back attack.
10. Cast every summon once.
11. Finish the first disc.
12. Finish the story.
13. Beat all optional bosses.
14. Breed a rare mount.
15. Win the arcade racing.
16. Finish the snowboard-style run.
17. Reach level 99 with one character.
18. Win a battle with one character alone.
19. Collect every key item.
20. Beat the final boss at the lowest level.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| All nine characters: names, looks, backstories, limit names | Original party of nine; new names in a party data file |
| The story, setting, villain and the planet's life-energy plot | Own story; **Hollow sovereign** and a different cause |
| Place names (cities, theme park, vehicles) | Original places in data |
| Materia: name and gem concept | **Charms**: coloured stones in slots; same rules; generic names (fire, ice) may stay |
| Summon creatures and spell names | Own summon list (Wisp spirits) |
| Enemy and boss designs (company soldiers, bomb, weapons) | Replacements in section 5 |
| Chocobo | **Hopper bird** |
| Music, battle fanfare, sound effects | Own loops, jingle and sounds |
| The company, the group, the world-map layout | Own organisations and map layout |

Not-allowed list for a building agent: no original character, place, summon or enemy name; no copy of the world map; no story beats; no music or fanfare; no sprite or model copies; no named limit moves.

## 8. Match against what we already have

**Read first:** neither base. The walking sim gives fixed levels, a goal and a third-person camera, but no combat, no dialogue boxes, no menus. The block sandbox has stats, hunger, death, creatures, a boss code path, trades and a bag and crafting screen that is the only cursor-only play in the project, but it is first person and voxel. The project has no turn-based or menu combat at all, no dialogue, no party and no random encounters.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Fixed-camera field screens | `cam.offset` third person | 30 | Per-room fixed cameras |
| M2 World map view and vehicles | endless world, third-person | 30 | Vehicles are zero |
| M3 Battle view with arena | none | 0 | New scene |
| M4 Walk and run on fields | `game.cpp _move` | 70 | Add run |
| M5 Interaction button | use button in sandbox | 50 | Talk, open |
| M6 ATB gauge and turn menu | none (turn-based: none) | 5 | New battle base |
| M7 Command menus | sandbox bag screens | 20 | Cursor lists |
| M8 Party of three from nine | none | 0 | Party data |
| M9 Physical damage formula | creature `damage`, armour | 15 | Formula |
| M10 Magical damage formula | none | 0 | Formula |
| M11 Damage cap and variance | none | 0 | Rules |
| M12 Critical hits | none | 0 | Chance and multiplier |
| M13 Elements, weak/resist/absorb | `harms` lava only | 5 | Table |
| M14 Rows | none | 0 | Modifier |
| M15 Status effects | none on player | 5 | List of states |
| M16 Escape | creature flee, bot flee | 10 | Escape roll |
| M17 Back attack and pre-emptive | none | 0 | Start rules |
| M18 Counter and cover | none | 0 | Chance fields |
| M19 Limit Break gauge | none; xp bar pattern | 10 | New meter |
| M20 Summons | none | 5 | Effect plays |
| M21 Experience, AP and levels | `survival.cpp add_xp, level` | 30 | Per-character levels, AP |
| M22 Materia slots and growth | none | 0 | Slot system |
| M23 Equipment slots | one armour slot | 20 | Three slots |
| M24 Shops, gil and inns | trading with villagers (swap list) | 30 | Money |
| M25 Items (potions, tents) | food, bandage none | 30 | Items |
| M26 Steal and morph | none | 0 | |
| M27 Random encounters | sandbox spawning | 15 | Step-based fights |
| M28 Disc structure | none | 0 | Chapters |
| M29 Chocobo-like mounts | `rideable` flag only | 5 | |
| M30 Minigames | none | 0 | |
| M31 Optional bosses | boss code | 20 | |
| M32 Save points and save | sandbox save | 50 | Fixed slots |
| M33 Menu screen set | pause menu | 25 | New menus |
| M34 Dialogue boxes | none | 0 | |
| M35 Battle HUD (HP, MP, gauge) | hearts, bars | 30 | New |
| M36 Sound set | 54 sound ids | 60 | Fanfare etc. |
| M37 PS1 look | PS1 renderer | 100 | None (a PS1 style matches the original) |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Rifle soldiers | `goblin` model; ranged trait | 40 | Move to battle |
| E2 Patrol robots | `wheel_sentry`, `hover_mine` | 35 | |
| E3 Wild dogs | `alien_crawler` / wolf pack | 45 | |
| E4 Winged fliers | flyer set | 35 | |
| E5 Self-destruct bombs | `boomer` blast shape | 40 | |
| E6 Counter-attackers | none | 10 | |
| E7 Undead | `zombie`, `skeleton_warrior` | 40 | |
| E8 Slimes | `slime` creature | 50 | |
| E9 Spore plants | models | 25 | |
| E10 Thieves | none | 5 | |
| E11 Armoured tanks | `giant_beetle` | 40 | |
| E12 Elementals | models | 25 | |
| E13 Mages | ranged trait | 25 | |
| E14 Water monsters | gator model | 25 | |
| E15 Ambush chest | `treasure_mimic` model | 30 | |
| E16 Giants | `orc_brute` etc. | 35 | |
| E17 Scorpions | `scorpion` model | 30 | |
| E18 Machines with parts | none | 10 | |
| E19 Floating eyes | models | 30 | |
| E20 Burrowers | `sand_worm` model | 20 | |
| E21 Dragons | `dragon_red`, `wyrm` | 35 | |
| E22 Turrets | `turret` model | 30 | |
| E23 Haunted armour | models | 35 | |
| E24 Rolling wheels | model | 20 | |
| B1 Multi-part machine boss | none | 10 | |
| B2 Tentacle bosses | none | 10 | |
| B3 Timed boss | none | 10 | |
| B4 Boss pairs | none | 10 | |
| B5 Dragon summon boss | `dragon` code | 30 | |
| B6 Giant weapon bosses | boss code | 20 | |
| B7 Final rival, multiphase | none | 5 | |
| B8 Summons as allies | none | 5 | |
| B9 Guest allies | pet | 20 | |
| N1 Shopkeepers | villager trades | 55 | |
| N2 Townspeople | villagers wander | 50 | |
| N3 Mount racing | none | 0 | |
| N4 Minigame opponents | none | 0 | |
| N5 Party members out of battle | tamed pet | 15 | |
| N6 Slot-limit character | none | 0 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Fixed-screen towns | level editor, house models | 40 | |
| F2 Dungeon strings with chests | level chain | 35 | |
| F3 World map with regions | endless world | 30 | |
| F4 Vehicle gates | none | 0 | |
| F5 Story with cutscenes | none | 0 | |
| F6 Three discs / chapters | `next` chain | 25 | |
| F7 Theme-park hub | none | 0 | |
| F8 Chocobo-style breeding | none | 0 | |
| F9 Optional super bosses | boss code | 20 | |
| F10 Collectibles and key items | key items | 40 | |
| F11 Achievement list | `achievements.cpp` | 55 | |
| F12 Level editor for rooms | `level_edit` | 40 | |

Counts: mechanics 37, AI things 39, features 12 = 88 rows. At 80 or more: 1 of 88 (1%) (M37).

## 9. To build (everything under 80)

Code
1. **Menu-battle base** (a third game type): the battle scene, gauge timing, command menu, party of three, damage and status rules, escape; lifts M3, M6-M18, E-rows, B-rows, M35.
2. **Party and progression data**: nine characters, levels, equipment slots, charm (materia) slots and growth, limit meter and four limit levels; lifts M8, M19-M23.
3. **Story and field shell**: fixed-camera rooms, dialogue boxes, scripted events, chapter chain, save points; lifts M1, M5, M33, M34, F1, F2, F5, F6.
4. **World map and vehicles**: map travel, mounts, vehicle gates; lifts M2, M29, F3, F4.
5. **Encounter system**: step counter, enemy groups, flags; lifts M17, M27.
6. **Economy and items**: money, shops, tents and potions, steal; lifts M24-M26.
7. **Minigames hub** and mount racing; lifts M30, N3, N4, F7, F8.

Model / art
- A party of nine original characters retinted from the people-body kit; picture wanted: one lineup with the nine silhouettes.
- Multi-part bosses and the final antagonist; picture wanted: the Hollow sovereign concept.
- Battle backgrounds; field background pictures (pre-drawn rooms); picture wanted: one example room.

## 10. Not verified

Looked up: Wikipedia (release dates, platforms, gameplay overview of the ATB, limit, materia, encounters, vehicles, chocobos, nine characters, CGI length, plot line), the FF7 modding flat wiki (physical and magical damage formulas, random factor 3841-4096, fields for encounter rate, pre-emptive, counter and cover, limit data), search-result summaries from StrategyWiki, Game Rant and a fan wiki (party of three, five materia colours, sixteen summons plus a master, four limit levels, seven limit moves per character except two).
Confirmed later: party of three (Wikipedia, IGN quote there), materia linked slots and copy-on-mastery, summon uses per battle rising per level to five, limit levels are four, chosen by the player, with kills and uses unlocking single moves (fan sites caves of narshe), steal and morph exist, three discs, Vincent and Yuffie optional, Ruby and Emerald Weapon optional (search summaries).
Still from memory (marked): damage cap and glitch, critical multiplier, element rules, rows, escape input, battle speeds, level cap, enemy total (about 250; a fan list shows ten pages of 25), boss count, vehicles list, minigame list, run lengths (one reviewer: 40 to 50 hours), item lists, command list, equipment classes, menu list.
Not read: the Fandom wiki (402), StrategyWiki battle pages (403), a research wiki (404), GameFAQs (403).
Read in the project: only `library/titles/WHAT_WE_HAVE.md`; no code opened.
Flagged for the owner: the limit gauge plus gem-slot system and the giant weapon bosses are the original's trademark; kept as mechanics with a new look and name (charms, Ashen titan). Doubt: enemy and boss counts in section 5 are by behaviour pattern, not by individual enemy.
