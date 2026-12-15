# Breakdown: Hyper Light Drifter (2016, single player; the two-player co-op added in May 2016 is left out)

Facts looked up on Wikipedia (game page), a community enemy guide (ludo.guide: regular enemies and the central region),
and web-search summaries of beginner guides and region pages (Game Informer tips, Twinfinite boss notes). The Fandom
wiki, TCRF and GameSkinny refused or did not answer and were not read. Base game; the Special Edition extras (bonus
boss, two weapons, outfit, tower climb) are named only where they differ. Our side comes from `WHAT_WE_HAVE.md`.

## 1. Core idea

A fast top-down action-adventure in a pixel-art ruined land with no spoken words. The hero is sick and fragile: a few
hit points, a quick dash with a short invulnerable moment, a hard-light sword and a gun whose ammo is refilled by
hitting things with the sword. Fights are short and lethal; you learn each enemy's pattern, dash through gaps and
punish. The world is one hub town with four regions around it, each ending in a boss and each hiding keys, upgrades and
secrets behind shortcuts and puzzles. What cannot be removed: dash-and-strike combat against a screen full of patterned
enemies, the sword-fills-the-gun loop, health that is scarce, and the hub and four-region exploration with hidden things.

## 2. Mechanics

**Camera and view**
- **M1 Top-down pixel view**: a tilted overhead 2D view with a fixed zoom; the screen scrolls with the hero; some rooms lock the camera.
- **M2 Minimal HUD**: health pips, ammo pips, gear-bit count, the current module; no text boxes; story in pictograph panels.
- **M3 Picture story**: no speech; short illustrated scenes, monoliths that show visions, and one world map with region markers.

**Movement**
- **M4 Walk and run**: eight-direction movement at one speed (memory).
- **M5 Dash**: a quick burst in the move direction; a later patch gave it brief invulnerability; has a short recharge, a count of one at start (memory).
- **M6 Chain dash**: after a module, two dashes in a row; the key skill against bosses.
- **M7 Dash through gaps**: dash can cross a pit or small gap of a fixed length; some rooms are built on this.
- **M8 Falling and fall hazard**: falling into a pit costs a pip of health and returns you to the edge (memory).
- **M9 Climb and ledges**: set climbing spots and drop-down ledges; no free jump.
- **M10 Water and ice**: shallow water slows; ice slides (memory).
- **M11 Teleporters**: statues that move the hero between the hub and the four regions after the first visit.

**Combat**
- **M12 Sword strike**: a three-hit combo; a lunge on the third (memory); each hit that lands refills gun ammo.
- **M13 Sword slash reflect**: the swing deflects some bullets back (memory); homing rockets cannot be deflected.
- **M14 Gun and ammo**: pistol (and unlocked guns) with pips of ammo; ammo is not found, it refills only by striking enemies and objects; good for groups.
- **M15 Special weapons**: extra guns and a grenade-like throw unlock as regions are finished; two can be carried and swapped (memory on kinds).
- **M16 Hard-light blast and charge**: a charged shot or a sword-charge attack (memory).
- **M17 Health pips and knockdown**: small hit-point count; most hits cost 1 or 2; some hits knock the hero down for a moment.
- **M18 Health packs**: found in the world or bought; limited carried count; used with a button for a few seconds (memory); refills several pips.
- **M19 Enemy death burst**: enemies leave a short death effect; some explode and hurt nearby ones.
- **M20 Enemy-on-enemy damage**: some attacks (a stomp, a rocket blast, a burst on death) damage other enemies.
- **M21 Enemy alert groups**: one shout makes nearby enemies of a kind all attack at once.
- **M22 Arena rooms**: rooms that lock and spawn waves until cleared; the Abyss arenas ask for at least 10 waves in a row.

**Items, upgrades and economy**
- **M23 Gear bits**: the currency; dropped by bosses, large fights and hidden things; spent at shops.
- **M24 Weapon upgrades**: spend gear bits at the central weapon shop to raise gun ammo, damage and sword effects; ammunition upgrades are bought there too.
- **M25 Modules**: dash, sword and gun modules that need a power battery; unlocked by finding batteries or finishing regions; each equips in a slot.
- **M26 Keys and locked doors**: a door asks for a number of keys (a 12-key door in the central zone); keys are hidden.
- **M27 Upgrade points**: reaching a score in a region (like 100 percent of it) gives an upgrade point (memory on the rule).
- **M28 Outfits**: cosmetic hero outfits unlocked by challenges (2 in the central zone).
- **M29 Hidden things**: secret passages, walls that open, hidden paths, unreachable-looking platforms with collectibles.
- **M30 Shops**: 4 upgrade shops in the hub (weapons, abilities, health, outfits) (memory on roles).

**World, saving and difficulty**
- **M31 Hub and four regions**: one central zone plus four regions to the north, east, south and west, five in total; teleporters between them.
- **M32 Region boss and gate**: each outer region ends with a boss; clearing it opens the way on and gives a weapon (memory).
- **M33 Saves and autosave**: a re-activatable autosave at monoliths; death returns you to the last one with enemies reset.
- **M34 Achievements**: five in the central zone before the final boss plus one behind the key door.
- **M35 Difficulty**: a hard game by design; no difficulty setting in the base game (memory).
- **M36 Day-less world**: no day or night; the sky colour is set per area.

## 3. Themes and features

- A ruined, glowing, pink-and-teal fantasy-sci-fi land of drowned cities, crystal forests, frozen heights and arid hills; tone: melancholy, silent, dangerous.
- Four themed regions with a different enemy family each: a hilly wasteland with armed machines, a cold mountain range with bird-like mystics, a crystal forest, and a wet lake land with toads and plants.
- A hub town with shops and a long hidden underground ending with an arena set.
- No dialogue; pictographs, music and visuals tell the story.
- Mood is tied to a sick hero with a failing body; keep the hero's frailty as a mechanic (low health).
- Feature: a retro-modern pixel look with strong saturated colours and a layered parallax.
- Feature: optional challenge arenas and secret rooms.

## 4. Level layout and count

- One hub zone and four outer regions (five in total); each region is a large hand-shaped map of about 8-15 screens in each direction with side areas (memory), joined by teleporter stones and long walkways.
- Order: free choice of the first region after a short starting stretch; each region is a loop that opens shortcuts back to its teleporter; region bosses are the gate to the next stage of the story; the central zone's underground is last.
- Rooms: combat rooms with wave locks, puzzle rooms (switches and dash gaps), dash-challenge corridors, hidden rooms with batteries, and a boss room per region.
- Pacing: a few safe moments in the hub, then dense fights; 8-12 hours for a first full run (memory).
- Gates: keys (12-key door), batteries for modules, region bosses.
- Our layout, as style only: a hub of four spokes; each spoke a 3-6 section winding space with a lock-room final boss; five regions in total with reuse of our level pieces (ice_spire, crystal, rope_bridge, ruined pillar, tunnel_wall).

## 5. Everything with AI

HP in the table is hit points from the community guide where marked; damage is in health pips.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Common melee mini-soldier (a "dirk"), all regions, 3 HP, 1 damage | Walks into melee and strikes; light; group of 3-6; stops to wind up 0.4 s. | **Gutter goblin** [`goblin`] retinted green; same stats. |
| E2 | Rifle soldier, 2 HP, ranged | Stays at range and fires a single bolt in a line; reloads. | **Bone archer** [`skeleton_warrior`] bolt. |
| E3 | Gunman captain, 12 HP, Barren Hills | Heavy; calling shout makes all nearby soldiers attack together; fires in bursts. | **Cinder orc** [`orc_brute`] war-cry. |
| E4 | Rocketeer, 5 HP, 2 damage + knockdown | Homing rockets that cannot be deflected; explosions hurt other enemies; keeps a distance. | **Hover mine launcher**: [`security_drone`]. |
| E5 | Bladebot, 4 HP, Barren Hills | At range shoots 1 damage; close hit 2 and knockdown. | **Wheel sentry** [`wheel_sentry`]. |
| E6 | Leaper, 7 HP, all regions | Leaps and stomps 2 damage at range; 1 damage close; stomp damages other enemies. | **Spore puff** [`spore_puff`] bounces. |
| E7 | Robot spider, 1 HP, all regions | Melee 1 damage; runs in swarms. | **Spider** [`spider`]. |
| E8 | Slime, 1 HP, mountains and hills | Slow melee 1 damage; splits? (memory). | **Slime** [`slime`] retinted. |
| E9 | Vulture, 1 HP, mountains | Melee dive 1 damage; fast, erratic. | **Bat** [`bat`]. |
| E10 | Vulture acolyte, 2 HP | Ranged attack 2 damage; stays away. | **Imp** [`imp`] with a bolt. |
| E11 | Vulture shaman, 5 HP | Fires projectiles 1 each at range, 2 close; summons help (memory). | **Ghost** [`ghost`]. |
| E12 | Crystal wolf, 2 HP, mountains and forest | Fast melee 1 damage; flanks. | **Wolf** [`wolf`] retinted ice-blue. |
| E13 | Crystal knight, 5 HP; pistoleer, 3 HP | Melee 1 damage; the pistoleer shoots (memory). | **Haunted armour** [`haunted_armour`]. |
| E14 | Crystal brute, 9 HP | 1 ranged, 2 close; slow, strong. | **Stone golem** [`stone_golem`]. |
| E15 | Crystal spider, 1 HP | Melee 1 damage and holds you in place briefly. | **Scorpion** [`scorpion`]. |
| E16 | Bomber toad, 2 HP; ninja toad, 2 HP (lake) | Ranged 1 damage; jumps away; throws bombs. | **Crab** [`crab`]; **snapping clam** [`snapping_clam`]. |
| E17 | Plant beast, 6 HP | Slams for 2 and a knockdown when close. | **Carnivorous plant** [`carnivorous_plant`]. |
| E18 | Plant beastling, 1 HP | Melee 1; explodes on death for 2 nearby. | **Mushroom walker** [`mushroom_walker`]. |
| E19 | Mini-bosses and elite dirks | A tougher unit with a signature charge and extra HP; guarded rooms (memory). | Any E1-E18 body, larger, new name. |
| E20 | Region bosses: bird (north), toad (east), and two more (south and west) | Highly mobile, close in fast; telegraphed heavy attacks; the toad falls on its back after one hit then explodes after about 2 s; phases (memory). | Boss patterns below; **crow lord** [`gargoyle`], **marsh king** [`spider_queen` retinted], new **crystal queen**, new **gun colossus** [`mech_walker`]. |
| E21 | Final boss (a central underground cell), 75 HP | Charge 2 damage, bullet barrage 1 each, a laser that drains while in range, arm stab 2, light blast 2; attacks escalate as health falls. | New **Prime hollow** model: tall pale statue; keep every attack. |
| E22 | Arena wave spawners | Waves of mixed kinds until 10 cleared; the world arena after all four. | Spawner script; no new body. |
| E23 | Friendly townsfolk and shopkeepers | Stand in the hub, no speech; shops by a menu. | `h_*` bodies as silent folk; **kiosk** [`vending_machine`]. |
| E24 | The companion sprite | Follows the hero in a short lag; no combat. | New **spark sprite** [`fire_sprite`]. |

Boss pattern coverage: charge, projectile fan, laser sweep, ground slam, stomp, jump-and-fall exposed phase, add wave at
health step, arm stab, light burst, enrage at low health; covered by E20 and E21.

## 6. Goals and achievements

- Win: beat the four region bosses, reach the central underground and defeat the final boss; the ending is told in pictures.
- Lose: death returns you to the last autosave point with enemies back.
- Achievement kinds (our own words):
  1. Finish each region's boss.
  2. Beat the final boss.
  3. Finish a boss without a hit.
  4. Use dash to dodge a rocket.
  5. Clear an arena of ten waves.
  6. Clear the world arena.
  7. Buy every upgrade in a shop.
  8. Find all outfits.
  9. Open the key door.
  10. Chain-dash through a long corridor.
  11. Kill a group with one blast.
  12. Reflect a bullet to kill its shooter.
  13. Find all hidden batteries.
  14. Collect a large pile of gear bits.
  15. Complete a region at full health.
  16. Win a fight using only the sword.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Hyper Light Drifter", "the Drifter" | "Pale Courier" (title text) |
| Region names and their visual layout | Our own names; style rule: five regions in a hub (section 4) |
| Dirk, Vulture, Leaper, Crystal, Toad family names | The names in section 5 |
| The four region bosses and the final cell | New named bosses, patterns kept |
| Pictograph story and its scenes | A new wordless story |
| The companion sprite | Spark sprite |
| Music, sound, colour palette | Our music ids, our own palette |
| The hero's look (cloak, white hair) | New hero from `s_*` preset |
| Specific puzzle chains and secret rooms | New rooms using the same kinds |

Not-allowed list for a building agent: no copied region map, no copied boss designs or names, no copied pictograph
story, no copied music, no exact item or module list.

## 8. Match against what we already have

Base: the nearest is the walking sim with a top-down camera (`cam.offset` straight above; no record uses it), plus the
block sandbox's fight code. No 2D sprites, no dash, no combo, no health pips or ammo that refills on hit.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down view | `cam.offset` above (unused) | 35 | Record with a high camera |
| M2 Minimal HUD | sandbox HUD bars | 40 | Pips |
| M3 Picture story | pictures in HUD | 20 | Panels |
| M4 Walk and run | walking sim mover | 70 | 8-direction speed |
| M5 Dash | none | 5 | Burst with invulnerable frames |
| M6 Chain dash | none | 0 | Two-charge dash |
| M7 Dash over gaps | none | 0 | Gap tag |
| M8 Fall hazard | fall out of world | 40 | Pit returns |
| M9 Ledges | none | 5 | Drop edges |
| M10 Water and ice | flowing water slows | 30 | Ice slide |
| M11 Teleporters | gateways (sandbox) | 35 | Hub teleport |
| M12 Sword combo | melee `attack` | 35 | 3-hit combo |
| M13 Reflect | none | 0 | Deflect bolts |
| M14 Gun, ammo refill on hit | bow, arrows | 20 | Ammo on strike |
| M15 Special weapons | items | 15 | Gun set |
| M16 Charge attack | bow draw | 25 | Hold to charge |
| M17 Health pips, knockdown | 20 hearts, knockback | 55 | Few pips |
| M18 Health packs | food heal | 40 | Use-item |
| M19 Death burst | `_puff` | 50 | Burst |
| M20 Enemy-on-enemy damage | `area` hits creatures | 70 | Keep |
| M21 Group alert | none | 5 | Shout |
| M22 Arena waves | spawning | 20 | Wave script |
| M23 Gear bits | xp orbs | 40 | Currency |
| M24 Weapon upgrades | none | 5 | Shop |
| M25 Modules | none | 0 | Slots |
| M26 Keys, locked doors | key items for gateways | 30 | Counted key door |
| M27 Upgrade points | xp | 15 | Percentage rule |
| M28 Outfits | head and hat swaps | 55 | Unlock list |
| M29 Hidden things | notables | 25 | Secret tags |
| M30 Shops | trades | 40 | Currency shop |
| M31 Hub and regions | realms | 25 | Hub teleports |
| M32 Region bosses | boss flag | 35 | Gate |
| M33 Autosave and monoliths | sandbox save, bed | 50 | Save points |
| M34 Achievements | `achievements.cpp` | 85 | Data list |
| M35 Difficulty | none | 5 | Tuning |
| M36 Fixed sky | none | 60 | Per-area sky |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Melee soldier | `hostile` | 80 | Data change |
| E2 Rifle soldier | `ranged` | 75 | Data |
| E3 Captain call | none | 5 | Group alert |
| E4 Homing rockets | bolts | 20 | Homing path |
| E5 Bladebot | `ranged` + melee | 55 | Two states |
| E6 Leaper | hop movement | 40 | Stomp area |
| E7 Spider swarm | `spider` | 70 | Pack |
| E8 Slime | `slime` | 85 | Data |
| E9 Vulture | `bat` model | 45 | Flier AI |
| E10 Acolyte | `ranged` | 70 | Data |
| E11 Shaman | `ranged` | 50 | Summon |
| E12 Wolf | `wolf` | 85 | Data |
| E13 Knight, pistoleer | hostile/ranged | 70 | Data |
| E14 Brute | hostile | 80 | Data |
| E15 Crystal spider hold | none | 15 | Root effect |
| E16 Toads | `ranged` | 55 | Jump away |
| E17 Plant beast | hostile | 60 | Slam |
| E18 Beastling burst | boomer area | 55 | Burst 2 |
| E19 Elites | `attacks` | 55 | Data |
| E20 Region bosses | `_boss` | 40 | Four patterns |
| E21 Final boss | `_boss`, dragon | 40 | Escalating attacks |
| E22 Arena spawners | spawning | 30 | Wave logic |
| E23 Hub folk | villager | 65 | Silent |
| E24 Companion | `pet` | 45 | Follow lag |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Hub with four spokes | realms | 25 | Hub scene |
| F2 Region levels | fixed level | 35 | Record per region |
| F3 Wave rooms | none | 15 | Lock rooms |
| F4 Puzzle rooms (switches) | lever | 40 | Counted switches |
| F5 Pixel art look | PS1 renderer | 20 | Different style |
| F6 Underground ending | cavern realm | 30 | Level |

Counts: 36 mechanics, 24 AI things, 6 features = 66 rows. At 80 or more: 4 of 66 (6%): M34, E1, E8, E12.

## 9. To build (everything under 80)

Code
1. Top-down action core: dash with i-frames and charges, 3-hit sword combo, ammo refill on strike, deflect (lifts M5-M7, M12-M16).
2. Health pips, packs and knockdown, enemy alert groups (lifts M17, M18, M21, E3).
3. Enemy patterns: homing rocket, leaper stomp, flier, root effect, summon (lifts E4-E6, E9, E11, E15).
4. Region boss and final boss pattern scripts, wave arenas (lifts E20-E22, M22, F3).
5. Shop, currency, modules, keys and hidden-thing tags (lifts M23-M30).
6. Hub, teleporters and five region levels (lifts M11, M31, F1, F2, F6).

Model / art
- Five region sets from existing pieces; new **crystal queen**, **gun colossus**, **Prime hollow**; picture wanted: top-down view of a lit wasteland corridor with a dash path.

## 10. Not verified

- Looked up: Wikipedia (view, dash invulnerability patch, ammo refilled by sword hits, modules need batteries, co-op timing, Special Edition extras); ludo.guide (19 enemy kinds with HP, damage, region; central region arenas, the final boss at 75 HP and attack list, 12-key door, 2 outfits); Game Informer and Twinfinite summaries (four regions plus hub, 4 upgrade shops, gear bits, chain dash tip).
- Still from memory: hero health count, health pack rules, combo length, dash recharge, weapon list, module list, upgrade point rule, boss names beyond the bird and toad, map size, run length, ice and water rules, slime splitting, wolf speeds.
- Edition: base game; co-op and the Special Edition bonus boss left out.
- Our project: only WHAT_WE_HAVE was read.
- Owner decision: the dash-and-strike loop and ammo-from-sword are the trademark; mechanics kept, names and looks changed.
