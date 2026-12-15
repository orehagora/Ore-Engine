# Breakdown: Zelda II: The Adventure of Link (1987 Japan, 1988 West, NES version, single player)

Facts came from Wikipedia (game page), zeldadungeon and zeldawiki.wiki pages as seen through web-search result summaries (their pages refused direct reads), a GitHub gist that lists the spell-cost table taken from the ROM, and the Wikibooks item list. Anything marked "(memory)" is not confirmed.
Edition: the NES/Famicom game only. Palace on the Sea's boss differs by version (see section 10). Compared against `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A small RPG-adventure with two views. On the overworld you walk a top-down map between towns, caves and palaces, and meet random roaming monsters. Entering a place or touching a monster drops you into a side-view fight where you jump, crouch, swing a sword and block with a shield. Experience points from kills raise three separate levels (attack, magic, life); towns teach eight spells; items open the overworld; six palaces end in a boss and a crystal; a final palace holds the last guardians and your own shadow. Take away the two-view split, the stance-based sword-and-shield fight (high/low), the three upgradeable stats and the spells and it is no longer this game.

## 2. Mechanics

Numbers are the original's as checked in section 10.

| # | Mechanic | How it works |
|---|---|---|
| 1 | Two views | Overworld is top-down; towns, caves, palaces and monster fights are side-scrolling (Wikipedia). |
| 2 | Overworld walking | Free walk in four directions over terrain kinds (roads, grass, forest, desert, swamp, mountains, graveyard, water); some terrain needs an item (memory for exact list). |
| 3 | Random encounters | Roaming monster shapes walk on the overworld; touching one starts a side-view fight: a small blob (weak), a large biped (strong) or a fairy that heals (Wikipedia). Strong ones are met on road and forest tiles (memory). |
| 4 | Side-view walk | Link walks left and right on flat ground, no run; climbs only by jumping onto ledges (memory). |
| 5 | Jump | A fixed arc, steerable in the air; needed to reach platforms and to hit tall enemies (Wikipedia). |
| 6 | Crouch | Holding down makes Link crouch, lowers his body so he can attack and block low (Wikipedia). |
| 7 | Sword attack | A short horizontal thrust in front; standing and crouching swings hit at different heights (Wikipedia). Reach and speed fixed (memory). |
| 8 | Downward thrust | In mid-air, a stab straight down that bounces Link off the target; required for spiky enemies (Wikipedia: learned later). |
| 9 | Upward thrust | A stab straight up used on enemies on ceilings and above (Wikipedia: learned later). Both thrusts are taught by a townsperson as a side reward (memory). |
| 10 | Shield | The shield blocks attacks from the front at the stance's height; the enemy's Iron Knuckle matches stance to beat it (Wikipedia). Some axes and arrows go over or through (memory). |
| 11 | Hit points ("life") | A row of heart containers; Link starts with 4 and can gain up to 4 more, so 8 maximum (Wikipedia). |
| 12 | Magic points | A row of magic containers; starts with 4 and rises to 8 (Wikipedia). Refilled by magic jars (memory) or the Life spell for health only. |
| 13 | Experience points | Kills give experience; amounts differ by enemy (search summaries). Some enemies drain experience, but a level is never lost (Wikipedia). |
| 14 | Attack level | Eight levels (1-8); raises sword damage (Wikipedia). Thresholds to reach levels 2-7: 200, 500, 1000, 2000, 3000, 5000 (zeldawiki.wiki / cheatcc summary). |
| 15 | Magic level | Eight levels; lowers every spell's cost. Thresholds: 100, 300, 700, 1200, 2200, 3500 for levels 2-7 (summary). |
| 16 | Life level | Eight levels; lowers damage taken. Thresholds: 50, 150, 400, 800, 1500, 2500 for levels 2-7 (summary). |
| 17 | Level-up choice | At a threshold, one of three levels is raised when you choose it; the cost rises with the number of level-ups already taken, not with the single stat's level (summary). |
| 18 | Maximum level extra life | Past level 8, extra experience grants an extra life (Wikipedia); the threshold is 9000 in one summary (memory-level). |
| 19 | Lives | A count of lives; losing all lives resets your levels in the Japanese version and the gentler western rule is that you restart (Wikipedia; western reset rule memory). A 1-up doll gives a life (Wikibooks). |
| 20 | Death and restart | Die in a palace: return to the palace entrance; elsewhere: return to the start of the area or north palace start (memory). |
| 21 | Eight spells | Learned from a wise man in each of 8 towns after a task (Wikipedia). Shield halves damage; Jump lifts Link very high; Life restores three hearts; Fairy turns Link into a fairy (flies, small); Fire shoots a fire shot from the sword; Reflect blocks shots; Spell turns enemies on screen into Bots; Thunder damages everything on screen (Wikibooks and summaries). |
| 22 | Spell cost by magic level | Table of magic points from the ROM: Shield 32 down to 16; Jump 48 down to 8; Life 70 down to 50; Fairy 80 down to 40; Fire 120 down to 16; Reflect 120 down to 16; Spell 120 down to 16; Thunder 120 down to 64 (gist; each raw byte divided by 2). |
| 23 | Heart container pickup | Found in hidden spots; adds one life bar (Wikibooks; count 4 extra from Wikipedia). |
| 24 | Magic container pickup | Adds one magic bar; 4 extra (Wikipedia). |
| 25 | Treasure bags and 1-up dolls | Bags give varying experience; dolls give an extra life (Wikibooks). Counts and places (memory). |
| 26 | Keys and locked doors | Palace doors need small keys held in a counter; a late Magic Key gives unlimited keys (Wikibooks). |
| 27 | Candle | Lights dark palace rooms and cave enemies (Wikibooks). |
| 28 | Handy Glove | Lets Link break specific blocks with his sword (Wikibooks). |
| 29 | Raft and Boots | Raft crosses water on the overworld; Winged Boots cross water the raft cannot (Wikibooks). |
| 30 | Hammer | Breaks boulders that block overworld paths (Wikibooks). |
| 31 | Flute | Removes the river devil and reveals the Three-Eye Rock palace and New Kasuto (Wikibooks). |
| 32 | Cross | Reveals invisible graveyard enemies (Wikibooks). |
| 33 | Quest items in towns | Mirror for the Life spell, Trophy for Jump, Medicine for Fairy, Missing Child for Reflect, Bagu's Note for Death Mountain (Wikibooks). |
| 34 | Crystals and palaces | Six palaces each end in a boss and a crystal; the crystal is set in a statue; after six the Great Palace opens (Wikipedia). |
| 35 | Palace rooms | Each palace is a connected set of side-view rooms with elevators, ledges, locked doors, breakable blocks, a mini-boss (Iron Knuckle) midway and a boss at the end (memory for layout rules). |
| 36 | Elevators | Platforms that go up and down on a button press (memory). |
| 37 | Towns | Eight towns each with a wise man; people give hints, a healer restores health, a magic woman restores magic, some give a thrust skill (memory). |
| 38 | Houses and healing | A house with a woman restores health and a house with a wise man restores magic (memory). |
| 39 | Falling and pits | Falling into a pit costs a heart and returns Link to the room entry (memory). |
| 40 | Saving | The cartridge keeps 3 save sessions (Wikipedia). Saving resets accumulated experience to zero but keeps levels (Wikipedia). |
| 41 | Continue | After game over you can continue from the last palace or start (memory). |
| 42 | Overworld side cave and bridge features | Caves, bridges and passages connect map regions; some need a spell or item (memory). |

## 3. Themes and features

- Fantasy kingdom with six palaces, eight towns, a desert, swamp, graveyard, mountains, a sea and an island region; tone is serious and bright (Wikipedia).
- A sleeping princess quest; a Triforce of Courage final goal (Wikipedia). Our replacement: a sleeping queen and a "sun seal" (no copied names).
- Dark double: a shadow of the hero as final foe (Wikipedia).
- Two views, RPG leveling with permanent upgrades, spells, towns with talkers.
- Modes: single player; three save slots.

## 4. Level layout and count

- Style: one overworld map made of terrain tiles split in a western and an eastern landmass joined by bridges, a raft and boots crossings; a mountain and a swamp ring.
- Count: 8 towns, 6 palaces plus a final palace (Great Palace), 6 crystals (Wikipedia); caves between regions (counts memory).
- Connection: overworld nodes link to areas; palaces are 1-screen-wide side-scrolling room networks with up to about 3 floors (memory).
- Order and gates: towns and palaces are opened by items and spells in a chain: candle, glove, raft, boots, flute, hammer, key, cross (Wikibooks); crystals open the final palace.
- Pacing: each palace ends in a boss with a new item before it; spells make later areas passable.
- Run length: about 6-10 hours first time (memory).

## 5. Everything with AI

Health class: light = dies in 1-3 hits, medium = 4-8, heavy = 9-20, boss = long fight. "Notices" = how it finds you. Stats from search summaries are noted; the rest are marked memory.

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Small overworld blob (Bot-style): jumps and rams; 4 HP, 2 experience (summary) | Hops toward Link, ramming; also what Spell turns enemies into. Light health. | **Puff hopper** [`spore_puff`]: squat grey puffball that bounces. |
| E2 | Large overworld biped (spear thrower, slow) | Walks slowly, throws spears in straight lines; medium health (summary: Moblin-like). | **Quill carrier** [`goblin`]: hunched goblin with a throwing stick. |
| E3 | Fairy on overworld | Wandering heal object; touching it restores health (Wikipedia). | **Glow mote** [`fire_sprite`, tinted white-blue]. |
| E4 | Swooping bats (Ache; blue 3 experience, red turns into a man after landing, 10) (summary) | Hang near ceilings, swoop at Link when he nears, erratic flight; light health. | **Swoopwing** [`bird`]: plump brown bird. |
| E5 | Hanging spiders (Deeler; red stays on web; blue drops and jumps) (summary) | Hang on a thread; one kind stays in the air (upward thrust or dodge), another drops and hops; light health. | **Jelly dangler** [`jellyfish`] on a thread. |
| E6 | Spiky slimes (Myu; 3 exp overworld, 5 or 10 in palaces) (summary) | Crawl on the ground; can only be hurt by a downward thrust. | **Thorn crab** [`crab`]: spiky shell, hit only from above. |
| E7 | Charging runners (Lowder) (summary) | Runs at Link very fast when near; duck and strike as it closes. | **Dart rat** [`rat`]. |
| E8 | Two-part head enemy (Geldarm) (summary) | Body must be hit once to make the head lower, then the head is vulnerable. | **Neck worm** [`sand_worm`]. |
| E9 | Skeleton soldiers (Stalfos: red 8 HP 30 exp, blue 12 HP 50 exp; power 16) (summary) | Walk, swing a sword at your height; jump; defended by shield. | **Husk guard** [`haunted_armour`]: empty armour suit. |
| E10 | Axe throwers (Daira: one kind throws axes that go over shields, one plain) (summary) | Walk and throw an axe in an arc at crouch height; medium health. | **Hatchet imp** [`imp`]. |
| E11 | Flying fire heads (Moa, Fire Moa 16 HP 50 exp) (summary) | Float in sine waves through walls or rooms, fire heads; some invisible without the Cross; palace only for fire kind. | **Wisp eye** [`floating_eye`] and **Ember wisp** [`fire_sprite`]. |
| E12 | Octorok (red 16 HP, blue 48 HP) (summary) | Pop up in a spot, spit rocks. | **Mud pot** [`snapping_clam`] spitting stones. |
| E13 | Iron Knuckles (orange 64 HP, red 96, blue 224) (summary) | Armoured fighter; changes sword height and shield height to match yours (Wikipedia); the mini-boss of each palace; dangerous throwing blades on blue (memory). | **Stone sentry** [`stone_golem`]: heavy golem that copies stance. |
| E14 | Experience drainers (Wosu: 8 HP, endless spawn) (summary) | Appear again and again in one place; reduce experience on touch; no experience from them. | **Mire leech** [`slime`]. |
| E15 | Ghost-like graveyard foes (invisible without the Cross) (Wikibooks) | Stay unseen until Link has the item; walk and attack. | **Mist walker** [`ghost`]. |
| E16 | Palace ropes and snakes (memory) | Drop from ceilings and slither; light health. | **Rafter snake** [`snake`]. |
| E17 | Stationary shooters (Wizzrobe-like casters) (memory) | Appear, fire a bolt, vanish; teleport short ranges. | **Spark caster** [`wraith`]. |
| E18 | Bago-Bago and lizard-warriors (memory) | Palace lizards that jump and slash at head height. | **Lizard guard** [`wyrm` shrunk, `scorpion` for the low one]. |
| E19 | Giant overworld monster (memory) | Larger wandering foe, tougher. | **Rock hulk** [`orc_brute`]. |
| E20 | Merchants, townspeople, wise men | Stand still, talk; give hints and spells when a task is done. | **Townsfolk** [`s_granny`, `h_healer`, `s_farmer`, `s_wizard`]. |
| B1 | Parapa palace boss (Horsehead) | Armoured knight with a mace; fights from jump and slash; ends with a crystal (summary names). | **Hornguard** [`armoured_ogre`] with a hammer. |
| B2 | Midoro palace boss (Helmethead) | Floating helmet that shoots; hit it from below or above (memory). | **Gargoyle head** [`gargoyle`]. |
| B3 | Island palace boss (Rebonack) | Mounted blue Iron Knuckle with a lance (summary). | **Stone rider** [`mech_walker`]. |
| B4 | Maze island boss (Carock) | Invulnerable to the sword; hurt only by magic spells; casts back (summary). | **Veil shade** [`ghost`], hit only by Fire or Thunder. |
| B5 | Palace on the Sea boss (Gooma) | A large club-wielding boss that appears in the international releases only (summary). | **Frost brute** [`ice_elemental`]. |
| B6 | Three-Eye Rock boss (Barba) | Giant dragon snake rises from one of three lava pools and shoots fire (summary). | **Cinder serpent** [`wyrm`]. |
| B7 | Great Palace boss (Thunderbird) | Bird guardian; fires bolts; reached after an elevator gauntlet (Wikipedia). | **Storm raptor** [`dragon_red`, flyer]. |
| B8 | Link's Shadow | A black copy of Link that blocks and strikes with the same moves and jump (Wikipedia). | **Mirror twin** (new model: dark grey copy of the hero, same clips). |

## 6. Goals and achievements

Wake the sleeping princess by restoring six crystals to six palaces and beating the Great Palace's guardians (Wikipedia). Lose condition: all lives gone.
Achievement kinds: first spell learned; all eight spells learned; first palace boss down; all six bosses down; Great Palace entered; Thunderbird down; shadow beaten; any level at 4; all levels at 8; first heart container; all heart containers; all magic containers; first 1-up found; 5 dolls found; use downward thrust on a spiky enemy; use the upward thrust to kill a hanging enemy; cross water by raft; cross by boots; finish without using a spell; finish without losing a life; clear a palace without taking damage; finish under a fixed hour count.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, hero, princess, villain, Triforce, all place names and named towns | **Wayfarer** hero, **sleeping queen**, **sun seal**, our own place names in the record |
| The eight spell names (generic words may stay) | Plain names in our data; Fairy -> **Float**, Spell -> **Hush** |
| Items: candle, glove, raft, boots, flute, hammer, key, cross (generic words) | Keep behaviours, rename: **lantern, grip mitt, ferry plank, wind soles, reed pipe, breaker maul, ring key, sun mark** |
| Bosses and enemies and their looks | The replacement table in section 5 |
| Specific overworld map, palace layouts, cave placements | Rules and counts from section 4 only |
| Music and sound effects | Our own tracks |
| Exact item locations and puzzle chain | Our own chain of gates |

Not-allowed list for a building agent: any named character, place or item above, the specific map, any palace layout, the spell icons, any tune, the shadow double's look.

## 8. Match against what we already have

Base: neither base fits whole. The walking sim has the third-person view and fixed levels but no combat; the block sandbox has combat, health, items and saving but is a first-person voxel world. A side-view palace needs `cam.offset` to the side with `mover.lock` on one axis (no record uses them).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Two views | `game.cpp` chain of levels, `next` | 25 | Overworld record plus palace records; a view switch |
| 2 Overworld walking | walking sim `_move` | 70 | Top-down camera at a high offset; terrain kinds as ground types |
| 3 Random encounters | creature spawn caps (sandbox) | 20 | Wandering overworld token that loads a fight level |
| 4 Side-view walk | `mover.lock` | 45 | Lock one axis and side camera; no record yet |
| 5 Jump | walking sim jump (1 m) | 65 | Tune the arc; air control present |
| 6 Crouch | none | 5 | New input state with a lower hitbox |
| 7 Sword attack | sandbox melee (0.45 s, crosshair) | 35 | Forward thrust box with high/low height |
| 8 Downward thrust | `_fall` tracking | 10 | Air attack with bounce |
| 9 Upward thrust | none | 5 | Upward hit box |
| 10 Shield | armour percent (sandbox) | 15 | Stance-based block cone |
| 11 Hit points | sandbox 20 health, hearts | 55 | Change to 4-8 hearts, damage in half hearts |
| 12 Magic points | `survival.cpp tire()` pips | 25 | New bar |
| 13 Experience points | sandbox experience orbs (level system) | 55 | Reuse xp pickup and kill xp |
| 14 Attack level | none (xp only for repair) | 10 | Level table as data |
| 15 Magic level | none | 5 | Same |
| 16 Life level | armour points | 10 | Damage reducer |
| 17 Level-up choice | none | 5 | Menu at threshold |
| 18 Max-level extra life | none | 0 | Rule |
| 19 Lives | none | 5 | Counter |
| 20 Death and restart | sandbox wake at bed | 40 | Respawn at the palace entry |
| 21 Eight spells | none | 5 | Actions; Fire could reuse bolt, Thunder reuse area attack |
| 22 Spell cost table | none | 0 | Data table |
| 23 Heart container pickup | `heart` pickup model | 35 | Pickup that raises max |
| 24 Magic container | none | 10 | Same |
| 25 Treasure bags, 1-ups | `treasure_sack`, `heart` models | 40 | Pick-up effects |
| 26 Keys and doors | `key`, `door_dungeon`, `iron_gate` models | 30 | Key counter and lock rule |
| 27 Candle | torches | 30 | Light radius toggle |
| 28 Glove (break blocks) | block breaking (sandbox) | 30 | Sword breaks a block kind |
| 29 Raft and boots | none (no water crossing) | 5 | Water walking rule |
| 30 Hammer | mining | 35 | Tool opens a boulder |
| 31 Flute | none | 5 | Event reveals places |
| 32 Cross | none | 5 | Reveal invisible creatures |
| 33 Quest items | key items (`kiln_lamp`) | 30 | Item gives a spell |
| 34 Crystals and palaces | gateways, realms | 35 | Six goals unlock a final level |
| 35 Palace rooms | fixed level `items` | 40 | Hand-built in the level editor |
| 36 Elevators | none | 0 | Moving platform |
| 37 Towns | village (one cluster) | 45 | Towns with a talker |
| 38 Houses healing | village beds | 40 | Heal on interact |
| 39 Pits | fall out of world | 55 | Return to entry |
| 40 Saving | sandbox save | 35 | Slots, xp reset rule |
| 41 Continue | `CONTINUE` | 65 | Reuse |
| 42 Caves and bridges | `cave_mouth`, `bridge_segment` models | 55 | Props exist |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Puff hopper | `slime` hop | 55 | Hop-and-ram on the lock axis |
| E2 Quill carrier | ranged `skeleton_warrior` | 45 | Straight spear line |
| E3 Glow mote | none | 10 | Touch heal |
| E4 Swoopwing | `bat` model, flyer set | 30 | Flying attack arc |
| E5 Jelly dangler | none | 10 | Hang and drop |
| E6 Thorn crab | none | 5 | Immune to horizontal hits |
| E7 Dart rat | wolf chase | 55 | Fast chase when near |
| E8 Neck worm | none | 5 | Two-state hurt zone |
| E9 Husk guard | hostile walking | 50 | Walk and sword |
| E10 Hatchet imp | ranged | 40 | Arc throw |
| E11 Wisp eye | flyer | 30 | Sine flight |
| E12 Mud pot | ranged | 40 | Static shooter |
| E13 Stone sentry | `boss` code (slam, volley) | 35 | Stance mirroring is new |
| E14 Mire leech | none | 5 | Drains xp |
| E15 Mist walker | `ghost` model | 20 | Invisible unless item |
| E16 Rafter snake | climbing, none | 15 | Ceiling drop |
| E17 Spark caster | teleport (`tallerman` copy) | 40 | Teleport then bolt |
| E18 Lizard guard | hostile | 45 | Jump slash |
| E19 Rock hulk | zombie scale | 55 | Heavy stats |
| E20 Townsfolk | villager | 55 | Talkers need dialogue boxes |
| B1 Hornguard | `_boss` slam | 40 | Hammer with windup |
| B2 Gargoyle head | flyer | 25 | Hit from below rule |
| B3 Stone rider | boss | 35 | Lance thrust, mounted |
| B4 Veil shade | none | 10 | Invulnerable to melee |
| B5 Frost brute | boss | 40 | Club windup |
| B6 Cinder serpent | `dragon` breath | 45 | Rises from a pool, fire fan |
| B7 Storm raptor | `dragon` circle and dive | 60 | Closest AI we have |
| B8 Mirror twin | none | 5 | Copies the hero's moves |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Overworld map | endless smooth world | 45 | Fixed top-down map |
| F2 Eight towns | one village | 35 | Many village clusters |
| F3 Six palaces and a final one | fixed levels | 40 | Hand-built |
| F4 Crystal progression | achievements and gateways | 30 | Chain state |
| F5 Item-gated route | key items | 40 | Gate checks |
| F6 HUD (hearts, magic, level, xp) | sandbox HUD | 55 | Reuse bars, new rows |
| F7 Menu and spell select | pause menu | 35 | Spell list |
| F8 Dialogue | text label only | 5 | New dialogue box |
| F9 Art: castles, towns, caves | many level pieces | 80 | Props exist |
| F10 Sound | `swing`, `hit`, `magic_cast`, `boss_roar`, music | 75 | Reuse ids |
| F11 Auto-player | walking-sim bot | 15 | No combat knowledge |
| F12 Achievements | achievements.cpp | 70 | New list |
| F13 Day and time | none needed | 100 | Not used |
| F14 Three save slots | one slot | 40 | Add slots |

Counts: mechanics 42, AI things 28, features 14 = 84. At 80 or more: 2 of 84 (2%).

## 9. To build (everything under 80)

Code:
1. Side-view combat base on the walking sim: side camera, axis lock, crouch, sword thrust box, shield stance, downward and upward thrust, hit points (lifts mechanics 4-12, 20, 39, 41).
2. Two-view flow: overworld record loads fight and palace levels and returns (lifts 1, 2, 3, 34, 35, F1, F3).
3. Three levels and experience, level-up menu, extra life at max (lifts 13-19, 40, F6, F14).
4. Spell system with a cost table (lifts 21, 22, B4 and the Fire, Thunder, Reflect effects).
5. Items and gates: lantern, grip mitt, ferry plank, wind soles, reed pipe, maul, ring key, sun mark (lifts 26-33, F5).
6. Enemy behaviours on the lock axis: stance mirroring, downward-only immune, hanging droppers, swoopers, stationary shooters (lifts E1-E19, B1-B8).
7. Towns and dialogue box (lifts 37, 38, E20, F2, F8).
8. Lives, pickups, moving platforms (lifts 19, 23-25, 36).

Model / art: Wayfarer hero, Veil shade tint, Mirror twin, Dust-dark hero copy; picture wanted: a palace side-view room with elevator and ledges; a top-down overworld with terrain kinds.

## 10. Not verified

- Looked up: Wikipedia (two views, 3 attributes up to level 8, hearts and magic start 4 up to 8, 8 spells and 8 towns, 6 crystals and palaces, Iron Knuckle stance matching, lives, 3 save slots, Thunderbird and shadow, bosses named); a GitHub gist (spell cost table, ROM based); web-search summaries of zeldadungeon / zeldawiki.wiki (experience thresholds, HP and experience of several enemies, boss names and order); Wikibooks (item and spell effects).
- Still from memory: terrain kinds and encounter tiles, sword reach and speed, the palace layout rules and elevators, enemy behaviours for E2-E8, E16-E19, boss behaviours for B1-B3, B5, B7, number of dolls and containers, death return rules, how upward and downward thrusts are taught, extra-life experience (one summary said 9000), final-level thresholds for level 8.
- Version doubt: the Palace on the Sea boss is Gooma only in the international releases; Wikipedia says "Volvagia" is named Barba in the NES release.
- Wikipedia text on 5 town names matching later games is a trivia aside, not used.
- Read in our project: only WHAT_WE_HAVE; no code opened.
- Owner decision: the Iron Knuckle stance-matching gimmick and the shadow-double final fight are trademark moments; mechanics kept, looks changed.
