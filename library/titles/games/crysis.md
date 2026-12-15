# Breakdown: Crysis (2007, single-player campaign of the first game; Warhead, Crysis 2 and 3 excluded)

Facts come from Wikipedia and web-search result summaries (the Crysis fan wiki, StrategyWiki and Giant Bomb refuse automated reads, and one wiki host did not resolve). Many numbers could not be confirmed and carry "(memory)".
Our project facts come from `library/titles/WHAT_WE_HAVE.md`; no code was opened.

## 1. Core idea

A first-person shooter on a large tropical island, played in open outdoor spaces where you choose how to reach each objective: sneak, rush or snipe. A powered suit gives four modes on one shared energy bar: armour (take less damage), speed (run and move faster), strength (jump higher, hit and throw harder) and cloak (nearly invisible while energy lasts). Guns are rebuilt live with scopes and attachments. Enemy soldiers hold ground in outposts and react to sight and noise; later the island turns into an alien ice world and a flying-machine fight. Remove the suit modes sharing one energy bar and the open objective-by-objective approach and it stops being this game.

## 2. Mechanics

- **Camera and view**: first person; the player can lean (memory); a zoom on scoped weapons; a visor HUD with a mini-map and objective marker (memory). Lean and prone/crouch exist (memory).
- **Movement**: walk, sprint, crouch, prone (memory); jump; vehicles driveable (jeep-style trucks, boats, a hover craft late; memory); swimming and diving (memory).
- **Suit energy**: one bar; armour mode drains it only when damage is soaked; sprint in speed mode drains fast; cloak drains fast when moving and slowly standing; firing a weapon while cloaked empties the bar. Energy refills by itself when nothing drains it (rate not found; memory).
- **Armour mode**: damage is cut by a share of the hit while energy lasts (share not found, memory); also the recommended way to refill the bar.
- **Speed mode**: higher walk and swim speed at no energy cost, sprint drains energy quickly; a longer running jump than strength mode.
- **Strength mode**: higher jump, thrown objects and soldiers travel farther; thrown soldiers die; melee hits are stronger; heavy objects can be picked up and thrown (cars are punched through the air).
- **Cloak mode**: bulk invisibility; enemies lose sight unless close or the cloak shimmers in motion (memory).
- **Weapons**: pistols, assault rifles, shotguns, sniper rifles, SMGs, rocket launchers, grenades, mines, explosives (memory for the list; the page confirms attachments and scopes). Real-time customisation of scopes, silencers, lights and under-barrel items (confirmed in general).
- **Health**: regenerating health; the suit is one body-armour layer (memory).
- **Enemy knowledge**: soldiers spot by sight, hearing and alarm (memory); they flank and call others (memory).
- **Destruction**: trees, huts and cover can be shot apart; vegetation sways and blocks sight (memory).
- **Save**: checkpoint saves plus a manual quick save (memory).
- **Mode switching**: the four suit modes are picked from a quick menu or by hotkey while playing; a switch takes under a second and the bar keeps its charge across modes (memory).
- **Energy recharge**: the bar refills after a short pause with no drain; armour mode is the quickest to refill (the walkthrough tips say so, rate memory).
- **Power jump and punch**: strength mode charges a higher jump and a heavier punch; punched doors, huts and crates break (memory).
- **Pick up and throw**: any light object, barrel or body can be held in front of you and thrown; strength mode throws farther and hard enough to kill (confirmed: soldiers and cars flung).
- **Loadout slots**: one pistol-class sidearm, two primary guns, grenades and explosives in their own slot; a quick-swap key; fists as the empty hand (kinds confirmed from a walkthrough; slot counts memory).
- **Gun handling**: reload, fire modes (single, burst, auto), recoil and spread that grow while firing and shrink when crouched or scoped (memory).
- **Attachments**: silencer, laser pointer, flashlight, grenade launcher, tranquilizer dart, and several sights and scopes, swapped live while holding the gun (kinds confirmed).
- **Heavy and special weapons**: minigun, missile launcher, gauss rifle (a high-damage rail rifle), tactical cannon (a heavy single-shot launcher), and an alien freeze gun; each is a slower, rarer pick-up (kinds confirmed; numbers memory).
- **Grenade kinds**: frag, smoke and flashbang (confirmed); thrown on a short arc with a cooked fuse (memory).
- **Remote charges**: C4 charges are stuck to a surface and set off on a button press (confirmed kind; blast numbers memory).
- **Mounted guns**: a fixed machine gun can be taken over; it turns with the view and overheats (memory).
- **Vehicles**: light tactical vehicle, truck, patrol boat (confirmed kinds); the player drives, a passenger seat may fire; vehicles take damage and explode (memory). Tanks, APCs and helicopters are enemy machines (confirmed they appear); player use is unclear (memory).
- **Hit zones**: headshots do far more damage than body shots; the suit hides the player from none of it (memory).
- **Noise and stealth**: sprinting, firing without a silencer and breaking things raise the alert of nearby soldiers; a silenced gun and a still cloak do not (memory).
- **Alert states**: an enemy is unaware, suspicious (turns to a sound) or alerted (fights, calls others, searches the last known spot) (memory).
- **Difficulty levels**: four settings that change enemy aim, health and awareness (memory for the count).
- **Zero-gravity stretch**: one alien interior mission floats the player in weightless space; movement becomes free flight with thrust (confirmed it exists, details memory).
- **Day and weather**: time of day shifts across missions; the jungle has wind and rain in places (memory).
- **Fire and vegetation**: bullets cut leaves, trees fall when shot enough, explosions throw debris (memory).
- **Numbers on the suit**: a fan mod gives run 5.8 m/s, sprint 16.24 m/s, power jump 4 m but these are modded values; the original's are not found (memory).

## 3. Themes and features

- Tropical island: jungle, beach, hills, a mine, a sea-side base (confirmed island setting).
- A second act in a frozen alien interior and a third act in a city-like ice zone.
- Final act: a fight on an aircraft carrier deck against a rising alien ship (confirmed: ship rising from the sea).
- Near-future war story, a small special unit against an army, then an alien species.
- Tone: tense open-world sneak and rush; sandbox combat with a few scripted set pieces.
- Tools: suit modes, vehicle use, weapon modding, a lightweight objective system.

## 4. Level layout and count

- 11 campaign missions (Wikipedia gave none; the fan wiki and GamePressure via search say 11; TV Tropes says ten, a conflict).
- Layout style: wide semi-open outdoor spaces, 1-3 km across (memory), with a few set objectives; the player picks the route. Linear alien levels inside caves and a ship.
- Order: jungle assault and recovery, a long island-crossing mid-game, the alien reveal, an ice-world sequence, then a finale near the sea.
- Gates: objectives and scripted triggers open the next area; no skill tree.
- Run length: roughly 8-12 hours (memory).
- Counts to match, not copy: 11 missions; three acts; one open-island act, one alien interior act, one boss-style finale.

## 5. Everything with AI

Health/damage class: light = dies in 2-4 hits, medium = 5-10 hits, heavy = 10-20, boss = a long bar.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Regular infantry soldiers (outposts, patrols) | See you by sight, hearing and alarms; shoot rifles from cover; call others; lose you when cloaked and still; light-medium health (memory) | **Garrison goblin** [`goblin`] small hunched raider with a crude bow gun; groups of 3-5 around posts |
| E2 | Heavy gunners and rocket troops | Medium-heavy health; rockets or heavy fire; slower; guard fixed points (memory) | **Slab guard** [`stone_golem`] hulking rock-cut guard with a thrown boulder; heavy health |
| E3 | Snipers | Fixed high spots; long-range slow shot; retreat on contact (memory) | **Ledge goblin** (new model): thin hooded goblin with a long sling, perched on rocks |
| E4 | Vehicle crews (jeeps, boats, gun trucks) | Vehicle is a mobile gun; crew bail out when it burns (memory) | **Rattle-cart crew** [`cart` with `goblin` crew]; the cart drives straight at you; dies when the crew die |
| E5 | Alien scouts and flyers (small drone class) | Fly in loose swarms, fire energy bolts, retreat out of reach (memory) | **Spark swarm** [`wasp_swarm`] three glowing wasps; bolt shots |
| E6 | Alien troopers (walking infantry) | Fast, jumping, close and mid range attacks; come out of scout ships in drops of 4-6 (confirmed drop group, rest memory) | **Frost crawler** [`alien_crawler`] pale four-legged crawler; drops from a flying lamp-ship |
| E7 | Alien buffer/support entities | Hover over troopers and boost them; weak alone (confirmed role, numbers memory) | **Hum lantern** [`floating_eye`] glowing eye that boosts nearby crawler damage |
| E8 | Alien heavy walkers and exo machines | Heavy health, ranged beam, slow turn, weak joint; one or two per area (memory) | **Strider kiln** [`mech_walker`] wide flat walker with a vent beam |
| E9 | Final boss machine (rising warship / large flyer) | Long bar; several weak points; fires heavy bolts; summons small flyers (memory) | **Ice ghost wall** (new model): huge floating ice hull with eye ports, spits shards |
| E10 | Wildlife (crabs, birds, fish, pigs) | Flee when seen; no attack; ambient only (memory) | **Bird** [`bird`], **crab** [`crab`], **fish** [`fish`] |
| E11 | Captive or friendly soldiers (squad allies, one or two) | Follow along, shoot enemies, drive when told (memory) | **Scout hound** [`wolf`] follows and bites; tamed like the project's wolf |
| E12 | Recon and special-forces soldiers (confirmed as kinds) | Faster and tougher than infantry; flank, lob grenades, aim better; medium health (memory) | **Fen raider** [`goblin`] tougher goblin with a hood; flanks in pairs |
| E13 | Squad leaders (confirmed kind) | Give orders: others follow his alert and spread out; he calls reinforcements by radio; light-medium health (memory) | **Horn goblin** (new model): goblin with a big signal horn on his back; blast raises alarm in 40 m |
| E14 | Grenadiers and shotgunners (confirmed kinds) | Grenadier lobs arc grenades at cover from 15-30 m; shotgunner rushes to 5 m and fires a spread (memory) | **Pot thrower** [`imp`] hurls bursting pots on an arc; **Scatter boar** [`boar`] charges and fires a short spray |
| E15 | Anti-tank soldiers (confirmed kind) | Fire a guided missile at vehicles and heavy targets; slow reload (about 6 s, memory) | **Spear thrower** [`orc_brute`] hurls a long homing spear every 6 s at the largest target |
| E16 | Suited enemy soldiers, some with miniguns (confirmed kind) | Use armour or cloak modes of their own; heavy health; minigun spins up 1 s then fires a long stream; appear late in the first act (memory) | **Veil knight** [`knight_enemy`] fades out when standing still, armoured when hit; **Drum knight** [`haunted_armour`] spin-up repeater |
| E17 | Hunter walker (confirmed: giant quadruped alien machine) | Huge health; walks through jungle trampling; strikes with a long arm and a heavy bolt from its belly; slow turn; one or two in act two (details memory) | **Steel scorpion** [`scorpion`] enlarged, scaled up to 5 m; tail strike and a belly bolt |
| E18 | Alien scout ship in its MOAC variant (confirmed: most scouts) | Hovers and patrols; shoots a beam and bolts; drops troopers at its end; destroyed by explosives (memory) | **Lamp ship** [`tiny_ufo`] saucer that patrols and drops crawlers |
| E19 | Enemy helicopters and VTOL transport (confirmed helicopters exist) | Circle the player, fire a gun and rockets; drop soldiers on a rope; shot down by launchers (memory) | **Kite wasp** [`wasp_swarm`] larger swarm that dives and shoots; drops goblins at its nest |
| E20 | Enemy tanks and APCs (confirmed kinds) | Armoured vehicle: only heavy weapons hurt; turret fires slow shells, APC carries 3-4 soldiers and a machine gun (memory) | **Plated rhino** [`armoured_ogre`] walks slow with a cannon rock; **Cart crew** carries goblins |
| E21 | Patrol boats (confirmed kind) | Follow the shore and shoot a mounted gun; sink when hit enough (memory) | **Raft crew** [`boat_small` with `goblin` crew] fires bolts from the water |
| E22 | Fixed turrets and mounted-gun operators | Fixed machine gun on a post, turns to the player, overheats; an operator can be killed to stop it (memory) | **Post turret** [`turret`] on a guard tower, `goblin` operator |
| E23 | Alien ground troopers in the ice act (confirmed kind) | Fast jumping fighters with a close slash and a spit; grouped in dropped packs (memory) | **Frost crawler** (E6 family) with a jump and slash; vent bolts at 8 m |
| E24 | Alien exosuit gunner (the strongest ground alien, memory) | Fast, heavy health, rushes, fires a beam; uses cover less than humans (memory) | **Kiln stalker** [`wraith`] tall and fast; one rush then a beam |

## 6. Goals and achievements

- Win: finish all 11 missions and the finale. Lose: health to 0 reloads the last checkpoint.
- Achievements: finish a mission unseen; kill with a thrown object; a headshot with a scoped weapon; hold cloak for 60 s; fully modify a gun; drive a vehicle 500 m; destroy a vehicle with a rocket; complete a mission without armour mode; hit three foes with one explosion; take an outpost without alarms; kill with melee in strength mode; swim 100 m; survive a drop without damage; use all four modes in one fight; find all hidden packs; win on top difficulty; kill the finale hull; no deaths in one mission; use a mounted gun; finish the game in under N hours.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The suit's name and its four mode names | **Shell** suit with Guard, Dash, Heave, Veil modes (new naming; code to build) |
| The islands and their name | A **Cinder Archipelago** style (our own islands, procedural) |
| Soldiers' nation and uniforms | Anonymous raiders, our goblins, crawlers |
| The alien species name and its look | Frost crawlers, hum lanterns, strider kilns (section 5) |
| Characters, squad, plot, dialogue, mission names and scripted set pieces | New story outline in a later brief |
| Specific missions, maps, weapon list, vehicle list, attachment list | Kinds only (section 2) |
| Music, voice lines, logos | Own music, silent and text prompts |

Not-allowed list: no game character, mission title, weapon name, suit mode name, island name, map layout, set-piece, line of dialogue, logo or music of the original.

## 8. Match against what we already have

Base: the block sandbox (first person, creatures, health, bow, HUD) is the nearest, but it is a 1 m voxel world, not a large open island. The walking sim has fixed outdoor levels but no combat. Every score assumes the sandbox.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 First person view | sandbox first person | 80 | Already first person; add zoom |
| 2 Lean / crouch / prone | none | 0 | No sneak or lean |
| 3 Walk, sprint | sandbox mover (no sprint) | 50 | Add sprint speed |
| 4 Jump and strength jump | sandbox jump 1.25 m | 50 | Add a high-jump mode |
| 5 Suit energy bar | none (hunger bar only) | 20 | New resource bar |
| 6 Armour mode | armour slot (static reduction) | 30 | Needs dynamic on/off with energy |
| 7 Speed mode | none | 10 | Speed multiplier |
| 8 Strength mode (throw) | none (no throwing) | 5 | New throw action |
| 9 Cloak mode | none | 0 | Needs sight check in AI |
| 10 Guns | bow only | 35 | Hitscan guns to write |
| 11 Weapon modding | none | 0 | New attachment system |
| 12 Vehicles | none | 0 | Needs a vehicle base |
| 13 Swimming | flowing water only | 15 | Needs depth and dive |
| 14 Regenerating health | hunger-based regen | 40 | Different rule |
| 15 Destruction of cover | block breaking | 40 | Only voxels |
| 16 Checkpoint save | sandbox save | 60 | Save more often |
| 17 HUD with minimap | HUD no minimap | 35 | Add minimap |
| 18 Objectives | achievements only | 25 | Add objective marker |
| 19 Grenades / explosives | boomer area attack | 40 | Add throw |
| 20 Mode quick switch | hotbar numbers | 25 | New radial or hotkey menu |
| 21 Energy recharge delay | hunger regen | 30 | New timer on the suit bar |
| 22 Power jump and punch | sandbox jump, melee | 25 | Charge jump, heavier punch, break props |
| 23 Pick up and throw | none | 5 | New carry and throw |
| 24 Loadout slots | 36-slot bag, hotbar | 40 | Add fixed gun slots |
| 25 Gun handling (reload, recoil, spread) | bow draw | 20 | New firearm model |
| 26 Attachments | none | 0 | See 11 |
| 27 Heavy and special weapons | bow | 15 | New launcher, rail rifle, freeze shot |
| 28 Grenade kinds | boomer blast | 30 | Frag, smoke, flash data |
| 29 Remote charges | none | 5 | New placed bomb |
| 30 Mounted guns | none | 5 | Station and turret control |
| 31 Hit zones, headshots | none (hit is one box) | 10 | Add head box |
| 32 Noise and stealth, alert states | sensing, 16 m | 15 | Needs hearing and states |
| 33 Difficulty levels | none | 10 | Data scale of health and aim |
| 34 Zero gravity | none | 0 | Free-flight motion |
| 35 Weather | none | 0 | Rain and wind effect |
| 36 Vegetation damage and fire | block breaking | 15 | No fire |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Infantry | hostile + ranged skeleton_warrior | 55 | Needs cover, call others, sight check |
| E2 Heavy gunner | hostile with data attacks | 60 | New model, data change |
| E3 Sniper | ranged with long range | 55 | Data: longer range, slow shot |
| E4 Vehicle crew | none | 0 | Vehicles needed |
| E5 Flyer swarm | dragon only flyer | 25 | New flyer motion |
| E6 Troopers | giant_beetle climber | 50 | Jump and drop mechanic |
| E7 Support entity | none | 10 | Buff aura |
| E8 Walker | `mech_walker`, data attacks | 50 | Beam attack |
| E9 Final boss | dragon | 45 | New phases and weak points |
| E10 Wildlife | passive creatures | 80 | Data |
| E11 Ally follows | taming | 70 | Pet fits |
| E12 Recon troops | hostile with data attacks | 55 | Flank logic |
| E13 Squad leader | none | 10 | Alarm broadcast |
| E14 Grenadier, shotgunner | ranged bolt, melee | 50 | Arc throw, spread |
| E15 Anti-tank | ranged | 45 | Homing bolt |
| E16 Suited soldiers | hostile, teleport | 30 | Fade and armour state |
| E17 Hunter walker | `mech_walker` | 45 | Scale, belly bolt, trampling |
| E18 Alien scout ship | `tiny_ufo`, data attacks | 35 | Hover patrol, drop spawn |
| E19 Helicopter | dragon flyer | 25 | Circling, rope drop |
| E20 Tank and APC | none | 5 | Vehicle base |
| E21 Patrol boat | none | 0 | Water vehicle |
| E22 Turret | `turret` model, ranged | 55 | Overheat, operator |
| E23 Alien troopers (ice act) | giant_beetle, ranged | 50 | Jump, spit |
| E24 Exosuit gunner | ranged, dragon dive | 40 | Rush then beam |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Open island level | endless worldgen / voxel | 30 | Terrain with outposts |
| 2 11 missions | record `next` chain | 50 | Chain levels |
| 3 Outposts with guards | village generator | 30 | Different structure |
| 4 Alien interior act | realms | 40 | Realm with new look |
| 5 Finale set piece | dragon realm | 40 | Scripted fight |
| 6 Day / night, weather | sandbox day cycle | 50 | No weather |
| 7 Achievements | `achievements.cpp` | 80 | Data |
| 8 Routes to choose from | open world | 50 | Layout design |

Counts: mechanics 36 rows, AI 24 rows, features 8 rows, total 68. At 80 or more: 3 of 68 (4%) (mechanic 1, E10 and feature 7; the earlier count of 4 was wrong).

## 9. To build (everything under 80)

### Code
1. Suit energy bar and four modes (lifts mechanics 3-9, 6 etc.; 20 and below).
2. Guns: hitscan, recoil, ammo, scopes, attachments (lifts 10, 11, E1-E3).
3. Sight-based AI with cover, calls for help, loss of target when cloaked (lifts E1-E3, E7).
4. Vehicle base (lifts 12, E4).
5. Open outdoor level generator with outposts (lifts features 1, 3).
6. Throw action for objects and enemies (lifts 8, 19).
7. Boss with weak points and phases (lifts E9, feature 5).
8. Sprint, crouch, lean; depth swimming (lifts 2, 3, 13).
9. Mini-map and objective markers (lifts 17, 18).
10. Alert states, hearing, squad alarm broadcast (lifts 32, E12, E13, E16).
11. Arc throw for grenades and pots, C4 charges, mounted guns (lifts 28-30, E14, E22).
12. Homing bolt and hover patrol with drop spawns (lifts E15, E18, E19).
13. Hit zones and heads, difficulty scaling data (lifts 31, 33).

### Model / art
- Garrison goblin, ledge goblin, frost crawler, strider kiln, ice ghost wall, rattle-cart crew, horn goblin, spear thrower, steel scorpion (scaled), raft crew.
- picture wanted: an open island outpost, for the level generator.

## 10. Not verified

- Looked up: Wikipedia (mode names, setting, release date, enemy forces, Metacritic, remaster), web-search result summaries (mission count 11, ten per TV Tropes, mode behaviours, Ceph scout/trooper/support roles, 11 mission-name list).
- Deepening pass: Wikipedia gameplay section (no further numbers) and a walkthrough text on supercheats.com (enemy kinds, vehicle kinds, weapon and attachment kinds, mission names Recovery to Reckoning, so 11 missions stands). Section 2 lines and rows E12-E24 are marked (memory) where only the kind was confirmed. Models like `boat_small`, `cart`, `tiny_ufo` are from WHAT_WE_HAVE.
- Still from memory: every suit number (armour reduction, drain and regen rates, speeds, jump height), enemy health, weapon and vehicle lists, lean and prone, save system, run length, level sizes, how many missions use vehicles, alien walker and boss details, ally details.
- Not opened in our project: no code read; scores come from WHAT_WE_HAVE only.
- Owner decision: the four-mode suit with a shared energy bar is the game's trademark; mechanics are kept, names and look changed.
