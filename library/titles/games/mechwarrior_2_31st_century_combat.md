# Breakdown: MechWarrior 2: 31st Century Combat (1995, the base PC game, single player; NetMech, Ghost Bear's Legacy and Mercenaries left out)

Facts came from Wikipedia's article, the Sarna BattleTech wiki page for the game, and a web-search digest. Anything not confirmed is marked "(memory)".
Our own facts come from `library/titles/WHAT_WE_HAVE.md`; no code was opened.

## 1. Core idea

You pilot a huge walking war machine from its cockpit. You steer legs and aim the torso, fire weapon groups at enemy machines,
and keep an eye on a heat gauge: every weapon adds heat, too much heat forces a shutdown or damage. Between missions you
rebuild your machine in a lab. What cannot go: slow heavy walking with a torso that turns apart from the legs, heat as the real
limit on firepower, locational damage and the loadout lab.

## 2. Mechanics

**Camera and view**
- **Cockpit view**: first-person with a heads-up display; a computer reports nearby forces, system damage and ammunition (confirmed).
- **Control modes**: from simple point-and-shoot to separate control of legs and torso (confirmed).

**Movement**
- **Throttle walking**: speed is set by a throttle; heavy turning (memory).
- **Torso twist**: aim is independent of the walking direction in advanced mode (confirmed).
- **Jump jets**: some machines can jump (memory).

**Combat**
- **Weapon families**: energy beams, ballistic cannons, missiles (long and short range), machine guns (memory for the list; no verified in-game roster).
- **Weapon groups and linked fire** (memory).
- **Ammo**: ballistic weapons and missiles use limited ammo; ammunition can explode when hit or when heat is too high (confirmed that heat can cause ammo explosions).
- **Locational damage**: armour per body section, then internal damage; limbs and actuators can be lost (confirmed).
- **Targeting**: target selection and lock for missiles (memory).

**Resources and crafting**
- **Mech lab**: change weapons, armour, engine and heat sinks of any drivable machine between missions (confirmed). A tonnage budget limits the build (memory).
- **Machine roster**: 15 featured machines plus 2 unlockable (and 1 unlockable infantry unit) in the base game (confirmed from Sarna).

**Heat (survival rule)**
- **Heat gauge**: each shot adds heat; heat sinks bleed it off; high heat triggers an emergency shutdown the player can override; extreme heat can destroy the reactor (confirmed).
- **Environment**: heat and cooling differ by planet type (memory).

**World rules**
- **Squad**: the player starts alone; later missions allow giving commands to a squad (confirmed).
- **Mission types**: search and destroy, reconnaissance, base strike, defend, patrol, escort, recover or capture, sabotage, inspection, raids (confirmed).

**Saving and UI**
- **Campaign**: choose one of two clans; 12 battle missions plus 4 trials per clan; 6 training missions for a sibko cadet (confirmed from Sarna). Wikipedia and the Sarna count differ: up to 32 missions in total fits 2 x (12+4).
- **Instant action** (memory): a mode of single fights for any machine.
- **Save**: progress between missions (memory).

## 3. Themes and features

- Giant-machine warfare among clans on distant planets; arid, ice, forest and lava worlds (memory).
- Mission briefing, a lab, trials as duels for rank.
- Cockpit with heat, radar and damage displays.
- Heavy, ponderous feel: weight is the point.
- Console versions made it faster and arcade-like; not covered here.

## 4. Level layout and count

- **Layout style**: open outdoor battlefield on a terrain map with objectives scattered at distances; a base to strike or a convoy to escort.
- **Count**: per clan 12 battles + 4 trials; the training path has 6. Total up to 32 missions plus 6 training (confirmed).
- **Gates and pacing**: missions are in a fixed order; failing in trials stops the clan rise (memory).
- **Run length**: 10-20 minutes a mission (memory).

## 5. Everything with AI

Enemy machine class names and counts are partly from memory; behaviour numbers unconfirmed.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Light enemy machines (fast scouts) | Fast, flank, fire light weapons, flee when damaged (memory) | `scorpion` scaled up (walker), our colours |
| E2 | Medium machines | Balanced move and mixed weapons; close to mid range | `robot_guard` scaled up |
| E3 | Heavy and assault machines | Slow, tough, long-range heavy fire; heat limits them as well (memory) | `armoured_ogre` scaled up |
| E4 | Ground vehicles and tanks (memory) | Drive on a route, fire a cannon, no heat | `wheel_sentry` |
| E5 | Fixed defences (turrets, base) | Never move, shoot in range | `turret` |
| E6 | Aircraft or helicopters (memory) | Fly passes and strafe | `security_drone` |
| E7 | Squadmates the player commands | Follow, attack the player's target, hold, return (memory) | pet logic with `hover_mine` models |
| E8 | Trial opponent duelists | One machine at a time, fights near the player's rank | `stone_golem` scaled up |

The player's own machine: new model "four-legged war walker", based on `mech_walker` (wide flat quadruped) with a turning turret on top; do not use the original's humanoid shapes.

## 6. Goals and achievements

- Goal: win each mission's objective and win the trials to rise through the clan; the campaign ends with the final battle. Lose: your machine is destroyed or you are ejected (memory).
- Achievement kinds: first kill; destroy an enemy with no damage; win a mission with a clean heat record; override a shutdown and survive; blow up an ammo store; complete training;
  win a trial; build a custom machine in the lab; pass 10 missions; destroy a light, medium and heavy machine; escort convoy intact; strike a base in time; complete a mission with one weapon type;
  survive a reactor near-miss; reach the last mission; unlock a hidden machine; command a squad kill; defeat four enemy in a minute; no limbs lost in a mission.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the BattleTech licence, "MechWarrior" | Prompt-title only |
| Machine names and designs (all 15 featured, unlockables) | Our four-legged and other walker models, new names |
| The clans, houses, Refusal War, characters | A fictional faction conflict in the record |
| Weapons with named catalogue designations | Generic: beam, cannon, missile, rapid gun |
| The mission list and their planets | Mission kinds only, generated by the record |
| Mission briefing text and voices | New writing |
| Music and cockpit art | New |

Not-allowed for a building agent: machine names or silhouettes, clan names, mission plots, the licensed setting, the soundtrack, the lab's catalogue of named parts.

## 8. Match against what we already have

Base: block sandbox (first person, hostile AI, bolts, boss bar, armour). The walking sim has no combat. Terrain is the weak point: the voxel world is 48 blocks tall, small for a mech. Nothing about a vehicle, torso twist or a heat bar exists.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Cockpit view with HUD | first person plus HUD | 40 | Cockpit frame and panels |
| M2 Control modes (legs and torso apart) | none | 5 | New |
| M3 Throttle walking | walking | 25 | Throttle state, heavy turning |
| M4 Torso twist aiming | mouse look | 25 | Mouse turns torso only |
| M5 Jump jets | jump | 15 | Held thrust with heat |
| M6 Energy and cannon weapons | bow, creature bolts | 35 | Hitscan and fast bolts, damage by weapon |
| M7 Missiles with lock | bow arrows | 25 | Homing bolt (not built) |
| M8 Weapon groups | none | 5 | Fire groups |
| M9 Ammo and explosion | arrows count, area attack | 30 | Limited ammo, blow on hit |
| M10 Locational damage | one health pool, armour % | 15 | Body sections |
| M11 Limb loss | none | 0 | New |
| M12 Targeting and radar | compass only | 10 | Radar panel |
| M13 Mech lab | crafting grid | 25 | Slot screen with a mass budget |
| M14 Roster of machines | `mech_walker` model | 20 | Several walker models |
| M15 Heat gauge and shutdown | hunger meter pattern | 15 | New meter with sinks |
| M16 Squad commands | taming and pet | 25 | Orders |
| M17 Mission types | achievements | 15 | Objective rules per record |
| M18 Campaign of 12+4 per clan | level chain `next` | 25 | Records chain |
| M19 Instant action | none | 15 | Mode flag |
| M20 Save and sound | sandbox save, `explosion`, `shoot` | 50 | Data |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Light machines | `giant_beetle` hostile fast | 40 | Large scale |
| E2 Medium | hostile | 40 | Mixed weapons |
| E3 Heavy | high-health hostile | 40 | Slow, heavy fire |
| E4 Vehicles | hostile, no road path finding | 30 | Route driving |
| E5 Fixed defences | `turret` as a model, ranged AI | 70 | Stationary mode |
| E6 Aircraft | `dragon` flyer | 25 | Passes |
| E7 Squadmates | pet logic | 40 | Orders |
| E8 Trial duelists | boss code | 40 | One-on-one |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Open battlefield terrain | endless smooth world | 45 | Scale up props and ground |
| F2 Planet climates | biomes | 30 | Records |
| F3 Bases and convoy targets | props (`silo`, `fuel_tank`) | 55 | Reuse |
| F4 Heavy cockpit sounds | `explosion`, `hit` | 45 | New |
| F5 PS1 look | PS1 renderer | 90 | As is |

Counts: 33 rows (20 + 8 + 5). At 80 or more: 1 of 33 (3%).

## 9. To build (everything under 80)

**Code**
1. A walker body: throttle walking, torso twist, heavy turning, cockpit view (M1-M5, M3).
2. Heat system with sinks, shutdown and override (M15).
3. Weapon groups, ammo, missiles, locational damage and limb loss (M6-M11).
4. Lab screen with a mass budget and roster (M13, M14).
5. Mission rules and campaign chain (M17-M19).
6. AI that uses the new damage and heat model, plus squad orders (E1-E8, M16).

**Model / art**
- Four walker models: scout, medium, heavy, player (E1-E3, M14).
- Cockpit frame and HUD panels (M1, M12).
- picture wanted: a cockpit with torso-turn and heat bars, for the HUD builder.

## 10. Not verified

- Looked up: Wikipedia (campaign, heat, lab, clans, expansions); Sarna BattleTech wiki (15 machines plus 2 unlockable, 12+4 missions per clan, 6 training, mission types); a search digest.
- From memory: weapon list and families, weapon groups, jump jets, machine classes and AI numbers, aircraft and vehicles, mission length, instant action, loss condition, terrain climates.
- Project: scores from WHAT_WE_HAVE only; no code opened.
- Flag for owner: a walker that turns torso separately is the original's trademark; kept, with a new look.
- Page text addressing me: none.
