# Breakdown: Rome: Total War (2004, single player and multiplayer, the base game)

Facts from Wikipedia and the official Total War wiki (section 10); own words. Our side from `library/titles/WHAT_WE_HAVE.md`.
Rival factions and the other players are AI.

## 1. Core idea

A turn-based strategy campaign on a map of ancient lands, with real-time battles when armies meet. You run a family
dynasty: build cities, fund armies, bribe and ally, and win by conquering provinces and the capital. Battles give you
hundreds of soldiers in formations, with morale breaking units. Without both layers (turn map and real-time battle) it is
not this game.

## 2. Mechanics

| # | Mechanic | How it works |
|---|---|---|
| 1 | Campaign map | Turn-based map of Europe, North Africa and the Near East, time span 270 BC to 14 AD. |
| 2 | Settlements | Cities and towns with buildings (temples, barracks, amphitheatres, aqueducts for health); unhappy ones revolt. |
| 3 | Economy | Taxes, trade, upkeep for troops (numbers not found, memory). |
| 4 | Family | Members are born, adopted or married in; males of age can govern or lead armies; they gain traits good and bad. |
| 5 | Generals and agents | Hire agents: spies, diplomats, assassins; they carry abilities and ancillaries. |
| 6 | Diplomacy | Alliances, tribute, trade rights, and bribes to switch a city. |
| 7 | Senate and missions | The home government gives missions and rewards (memory, not in the official text). |
| 8 | Campaign victory | Long: conquer 50 provinces then capture the capital; short: take 15 provinces. |
| 9 | Siege | Starve, assault or bribe; in a siege battle attackers win by holding the town centre long enough. |
| 10 | Real-time battle | Camera free over a battlefield; units in formations (phalanx, testudo) that trade speed for defence. |
| 11 | Unit categories | Infantry, cavalry, archers, siege engines; each unit has hit points and morale. |
| 12 | Morale | Casualties, fatigue, terrain, intimidation and tactics reduce it; a unit routs when low; a brave general nearby bolsters it. |
| 13 | Unit abilities | Special abilities, stances and weak points (flanks, rear). |
| 14 | Integrated maps | Campaign terrain carries into battle. |
| 15 | Auto-resolve | Skip the battle and let the game decide it (memory). |
| 16 | Historical battles | Preset famous fights. |
| 17 | Custom and multiplayer battles | Set up armies and fight against AI or others. |
| 18 | Difficulty | Several levels changing AI and morale (memory). |
| 19 | Saving | Save at any time (memory). |
| 20 | Expansions | Two later add-ons with new eras; not covered here. |

## 3. Themes and features

- Classical-world conflict: legions, tribes, desert and forest, kingdoms.
- Scale and spectacle: huge armies, siege towers and burning ships (memory).
- Modes: long campaign, short campaign, custom battle, historical battle, multiplayer.
- Factions have different unit lists and strengths.

## 4. Level layout and count

- One campaign map, about 3 Roman starter families plus 8 unlockable others (11 playable in total); roughly 20 more non-playable factions and rebels (memory).
- Provinces: conquer 50 for the long game, 15 for the short; the full count of regions is more than 100 (memory).
- Battle maps are built from the campaign terrain at the contact point: open fields, hills, forests, rivers, walled towns.
- Gates: factions beyond the three starters unlock by conquering with Romans or by finishing the campaign; advanced units need building upgrades.
- Run length: 30-60 hours for a long campaign, a battle 10-30 minutes (memory).

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Rival faction leaders (turn AI) | Pick targets by strength, build, expand, offer or refuse treaties, bribe, betray allies; difficulty adds bonuses. | **Hill Lords** (`h_adventurer` and `s_queen`; reuse people bodies as rulers). |
| E2 | Spear infantry (phalanx and shield lines) | Hold a line in formation; strong in the front; weak flank and rear; morale as sections 2-12. | **Bog Slime ranks** (`slime`): wobbly blobs, slow. |
| E3 | Sword infantry | Fast charge, high attack; routs when flanked. | **Dune Archer** replacement: `goblin` squads. |
| E4 | Heavy infantry and elites | More health, slow, better morale. | **Rock Marcher** (`stone_golem`). |
| E5 | Archers and slingers | Ranged fire at close ranges; flee from cavalry. | **Bone Archer** (`skeleton_warrior`). |
| E6 | Light cavalry | Fast flankers and skirmishers; rout quickly. | **Kiln hound** pack (`shadow_hound`). |
| E7 | Heavy cavalry and chariots | Charge damage on contact; brittle when stopped. | **Ridge Boar** (`boar`). |
| E8 | Elephants (memory) | Huge, panic when hurt, trample both sides. | **Ogre Mound** (`armoured_ogre`). |
| E9 | Siege engines (catapults, rams) | Fixed or slow; break walls and gates; weak to melee. | **Brass Stinger** (`turret`) and **Wheel Sentry** (`wheel_sentry`). |
| E10 | General's bodyguard | Elite unit around the general; a dead general drops nearby morale (memory). | **Helm Hauler** (`armoured_ogre` variant). |
| E11 | Agents (spy, diplomat, assassin) | Walk the map, infiltrate cities, open gates, bribe, kill (assassin chance-based). | **Whisper** (`ghost`), **Courier** (`h_agent`), **Dagger** (`s_ninja`). |
| E12 | Rebels and brigands | Appear from unrest; hostile to all; weak. | **Bog Slime** loose groups. |
| E13 | Allied factions | Join wars on request, break treaties on weakness. | As E1. |
| E14 | Multiplayer opponents | AI commander bots choose army composition and formation, then advance and flank; morale rules as normal. | As E1. |

Look-alike groups: E2/E3/E4 foot soldiers differ in health and attack; E6/E7 cavalry.

## 6. Goals and achievements

- Win: complete the long or short campaign; win battles. Lose when your faction is wiped out or the capital falls.
- Achievements (our words): 1 Win a battle outnumbered. 2 Win without losing a unit. 3 Take a city by bribe. 4 Take a city by assault. 5 Hold a city 10 turns. 6 Finish the short game. 7 Finish the long game. 8 Unlock every faction. 9 Win a siege by waiting out hunger. 10 Kill a general. 11 Route an army with cavalry flank. 12 Marry into a house. 13 Build every building type. 14 Assassinate a rival's agent. 15 Never lose a general. 16 Win a battle in under 5 minutes. 17 Win online. 18 Win on the hardest setting.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and series name | Own title |
| The three families and every faction name | New names; look from section 5 |
| Real historical figures, battles and the map of the real ancient world | Invented lands and invented battles |
| Unit names, building names and exact tech tree | Generic: spear line, charge line, raiders |
| Voice, music, art | Own |
| The campaign map layout | Own map (section 4 style) |
| The senate and its missions | Own council |

Not allowed for a building agent: no real people, no named legions, no copied faction list, no the original's map or battle scenarios.

## 8. Match against what we already have

Base: nothing. The project has no turn-based or cursor-only play (section 6 of the digest) and no group-of-units AI; both bases are first-person or follow-camera. The block sandbox holds the nearest creature AI; its fixed 8-hostile cap is far under an army.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Campaign map | none | 0 | New map screen |
| 2 Settlements | village (huts) | 15 | Management |
| 3 Economy | barter | 10 | New |
| 4 Family | none | 0 | |
| 5 Agents | villager | 10 | |
| 6 Diplomacy | trading | 10 | |
| 7 Senate | none | 0 | |
| 8 Victory | goal rule | 25 | Province count |
| 9 Siege | none | 5 | |
| 10 Real-time battle | combat, creatures | 10 | RTS camera, orders |
| 11 Unit categories | creature types | 25 | Data |
| 12 Morale | flee when hit (passive) | 20 | Morale model |
| 13 Abilities | data attacks | 25 | |
| 14 Integrated maps | none | 0 | |
| 15 Auto-resolve | none | 0 | |
| 16 Historical battles | none | 0 | |
| 17 Custom battles | none | 0 | |
| 18 Difficulty | `tune.json` | 60 | |
| 19 Saving | sandbox save | 40 | |
| 20 Expansions | n/a | 0 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 leaders | none | 0 | Strategy AI |
| E2 spears | creature AI, one at a time | 15 | Squad AI |
| E3 swords | hostile creature | 20 | |
| E4 elites | health data | 25 | |
| E5 archers | `skeleton_warrior` ranged | 45 | Volley formation |
| E6 light cavalry | `shadow_hound` pack | 30 | |
| E7 heavy cavalry | none | 10 | Charge |
| E8 elephants | none | 5 | |
| E9 siege | `turret` | 20 | |
| E10 bodyguard | boss data | 15 | |
| E11 agents | none | 0 | |
| E12 rebels | spawns | 20 | |
| E13 allies | tamed pets | 10 | |
| E14 bots | none | 0 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Campaign map and provinces | none | 0 | |
| F2 Battlefields | smooth world terrain | 30 | Open fields |
| F3 Factions | none | 0 | Data |
| F4 Unlocking | achievements | 25 | |
| F5 Ancient look | PS1 look, props like `barn`, `temple_pyramid` | 55 | |
| F6 Achievements | data list | 70 | |

Counts: mechanics 20, AI 14, features 6 = 40. At 80 or more: 0 of 40 (0%).

## 9. To build (everything under 80)

### Code

1. **Turn-based campaign layer with map screen, cursor play and province ownership** (1-8, E1, E13, F1, F3).
2. **Real-time battle with a free camera, selection and orders** (10, 14-17).
3. **Squad AI: many units, formations, morale, routing, flanking** (11-13, E2-E10, E14).
4. **Siege rules** (9, E9).
5. **Cursor UI, dialogs, unit cards** (UI gap).
6. **Economy and family systems** (3, 4).

### Model / art

- Mostly reuse section 5 models; new models: foot-soldier set for each faction, a general, a siege engine.
- picture wanted: a campaign map with provinces, for layout of the screen at TV size.

## 10. Not verified

- Looked up: Wikipedia (setting years, campaign systems, expansions), the official Total War wiki (three starter families, 11 playable, 50 and 15 province goals, morale factors, agents).
- Still from memory: economy, senate, auto-resolve, difficulty, elephants and bodyguards, total faction and region counts, run length, saving. Fandom not read.
- Owner decision: none.
- WHAT_WE_HAVE was trusted; no code opened.
