# Breakdown: Crimson Skies (2000, PC; single player campaign plus online/LAN multiplayer)

Facts came from Wikipedia (platform, campaign, plane count, cameras, HUD, customisation, multiplayer, factions) and
web-search summaries (a 2000 press fact sheet, GameSpot and PC review snippets, an Xbox-sequel review used only to
mark what differs). Wiki-style sources for the plane roster and weapon list did not answer, so those parts are
"(memory)". Edition: the 2000 PC game only; the Xbox sequel's boost, sky-high-road structure and other changes are left out.
Our side: `WHAT_WE_HAVE.md`. The setting, its named factions, characters, planes and missions are never reused.

## 1. Core idea

Arcade flight combat in an alternate 1930s where airships, pirates and flying stunt planes rule a broken country. You
fly one of a dozen exotic propeller planes, kept simple to control but quick and tight, in a sequence of missions where
you shoot down raiders, escort, hijack and bomb, then spend the loot on better guns and armour. Wingmates fly beside
you. What cannot be removed: arcade-simple flying with big manoeuvres, guns plus a limited secondary weapon, a
plane built from parts and paid for by the campaign, and missions that are mostly dogfights around larger set pieces.

## 2. Mechanics

### Camera and view
- **M1 Three views**: cockpit view, cockpit-less first person, and a third-person chase view (Wikipedia).
- **M2 Look controls**: a free look around the plane in cockpit views (memory).
- **M3 HUD**: compass, altimeter, speedometer, damage indicator, ammunition counts (Wikipedia).
- **M4 Spyglass**: magnifies the selected target and shows its heading (Wikipedia).
- **M5 Target cycling**: a key selects the next enemy; an arrow points to the chosen target (memory).

### Flight
- **M6 Arcade flight model**: planes are more powerful and manoeuvrable than real ones, enabling stunts (Wikipedia):
  pitch, roll, yaw, throttle; stalls are soft or absent (memory).
- **M7 Throttle and speed**: a throttle sets speed; no landing or take-off is needed in a mission (memory).
- **M8 Per-plane handling**: each plane differs in top speed, armour and weapons (memory, sequel review says so;
  assumed true here too); exact numbers not found.
- **M9 Stunts and the scrapbook**: flying through gaps, under bridges, inverted or close to things is logged as stunts
  in a scrapbook (Wikipedia names the scrapbook; the stunt rules are memory).
- **M10 Danger zones**: places such as canyons, tunnels, between buildings; flying through them shakes off pursuers
  (Wikipedia).
- **M11 Collision with ground and scenery**: flying into terrain or a building destroys the plane or does heavy damage (memory).
- **M12 Wingmates**: allied planes fly with you; you choose their loadouts before a mission but cannot give orders
  during play (Wikipedia).

### Weapons and damage
- **M13 Guns**: several gun types in different calibres, using different ammunition types; larger guns fire slower
  (Wikipedia and a player review); ammo counts are limited and shown (HUD).
- **M14 Ammo types**: each gun can load different shell types (for example standard, armour piercing, incendiary)
  (memory on the kinds; Wikipedia says "different ammunition types").
- **M15 Hardpoints for rockets**: rockets mount on hardpoints (Wikipedia); homing or dumb (memory).
- **M16 Damage model**: a damage indicator tracks the plane's health by section (memory); engine hits slow the
  plane, wing hits hurt handling (memory). A plane that takes enough damage falls out of the sky and burns.
- **M17 Armour**: armour is a choosable part with a weight cost (Wikipedia).
- **M18 Weight limit**: airframe, engine, armour and weapons together must stay under a weight limit (Wikipedia).
- **M19 Bailing out and death**: no bail-out; death restarts the mission from the start (memory).

### Plane building and money
- **M20 Customisation**: airframe, engine, armour, weapon layout and paint (Wikipedia).
- **M21 Cash economy**: in the campaign, the cash you hold limits purchases (Wikipedia); rewards are paid per mission
  and per kill (memory); cash buys new planes and parts.
- **M22 Plane roster**: 11 playable planes (Wikipedia) versus 12 in a 2000 press sheet; the plane count is
  disputed. Planes vary from light fighters to heavy gunships to a gyrocopter and a flying wing (memory).

### Missions and flow
- **M23 Campaign**: 24 missions (Wikipedia) across several places (Wikipedia names six regions and an ending).
- **M24 Difficulty levels**: three difficulty settings (Wikipedia).
- **M25 Mission objectives**: shoot down attackers, escort, hijack a plane, pick up people from trains, bomb targets
  (search summary; sub-details memory).
- **M26 Pre-mission briefing and loadout**: choose plane and ammunition and wingmates' loadouts (Wikipedia).
- **M27 Instant action**: replay any mission or build custom scenarios (Wikipedia).
- **M28 Cutscenes and voice acting**: story told between missions with voice (Wikipedia: praised voice acting).

### Multiplayer
- **M29 Modes**: dogfight, capture the flag and zeppelin-to-zeppelin combat (Wikipedia).
- **M30 Host rules**: the host sets victory conditions and allowed parts and ammo (Wikipedia).
- **M31 Connection types**: lobby, LAN, internet or direct serial link (Wikipedia). Not useful for us; the other
  players become AI.
- **M32 Saves**: campaign progress saved; an early save-loss bug was patched (search summary).

## 3. Themes and features

- A broken-nation 1930s with air pirates, private air security, militia, and foreign powers (Wikipedia names several).
- Big mission moments: airships, trains, canyon chases, cities with skyscrapers.
- Humour and bravado in the voice acting; pulp-adventure tone.
- Planes with wild gun counts (a player says planes can mount absurd numbers of guns).
- Modes: campaign, instant action, multiplayer.

## 4. Level layout and count

- **Count**: 24 missions in the campaign (Wikipedia); 3 difficulty levels. A plane count of 11 or 12.
- **Structure**: a linear chain of missions grouped by region (six regions then an ending hook, Wikipedia names
  Cuba, Hawaii, Pacifica, Hollywood, a Colorado hub, and New York); the player returns between missions to buy and
  change planes (memory).
- **Mission arena**: an air box over a stylised landscape: a coast, a canyon, a city of towers, a rail line, a
  mountain base; the arena has a boundary after which the game warns you to turn back (memory).
- **Mission length**: 5-15 minutes (memory).
- **Pacing**: early missions are plain dogfights; later ones mix airship attacks, trains and ground targets.
- **Gates**: finish each mission to unlock the next; cash and plane choices carry over.
- **Multiplayer arenas**: a handful of maps (memory).
- **Rule for us**: our arenas are authored air boxes built from level pieces, with their own regions and invented
  names; no copy of original mission order or map.

## 5. Everything with AI

"Pass" means the plane flies in at the player, shoots, flies on; "turn fight" means it circles to stay behind.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Enemy fighters (pirate gangs: a light fast type) | Spot you at long range; approach in pairs; turn fight with gun bursts; evade when hit; break off at low health (memory). | **Wasp wing** [`wasp_swarm`]: three giant wasps flying together; stingers fire small spikes. |
| E2 | Heavier fighters (security firms) | Slower, armoured; make steady gun passes; hold formation in fours; call for help (memory). | **Gargoyle flight** [`gargoyle`]: stone-grey winged brutes in a diamond formation. |
| E3 | Militia squadrons | Patrol a set area; attack on sight; are less accurate; wide turns (memory). | **Batwing militia** [`bat`]: furry bat-flyers with clipped wings. |
| E4 | Bombers | Slow and tough; fly a straight run to a target dropping bombs; escorts around them; easy to catch but hit hard. | **Egg-bellied drone** [`tiny_ufo`]: wide saucer craft that drops pods. |
| E5 | Gunships with turrets | Fly steady; gun turrets cover all sides; need a rear or head-on pass; can be hijacked in some missions (memory). | **Plated carrier** [`mech_walker`, flying variant] (new model): a wide hovering gun platform with ring turrets. |
| E6 | Zeppelins and airship carriers | Huge slow targets with many gun mounts, armour and spawned fighters; need sustained fire on weak points; hold the story mission together; also in multiplayer as zeppelin-to-zeppelin base. | **Gas whale** [`jellyfish` enlarged]: a drifting dome-bodied airship creature with hanging gun-polyps. |
| E7 | Ground flak and gun emplacements | Fixed; fire bursts at planes in range (memory: shells with a burst height); inaccurate at speed; destroyed by a pass. | **Spike pods** [`turret`]: fixed eight-sided turrets. |
| E8 | Trains | Run on a rail path; sometimes carry targets or people to pick up; armed in some missions (memory). | **Rail crawler** [`mine_cart_rail` train] (new model): a long beetle-shell wagon train. |
| E9 | Wingmates | Fly in formation; engage targets on their own; no orders (Wikipedia); can be shot down (memory). | **Escort birds** [`bird`]: large friendly raptors painted in team colours. |
| E10 | Hijackable plane (a mission objective) | A friendly or neutral plane you board, via a close-pass or a boarding move; then it becomes yours for the rest (memory). | **Parked skiff** (new model): an empty winged boat. |
| E11 | Civilians | Neutral aircraft that fly set routes; avoid you; some missions penalise hitting them (memory). | **Drift lanterns** [`fire_sprite`]. |
| E12 | Rival gang aces | Named enemy pilots with tougher health; strongest manoeuvres; break off and return at will; drop a reward (memory). | **Ember aces** [`fire_sprite`, `ghost`]: coloured flame-wraiths with long tails. |
| E13 | Bosses (airship final fights and big gunships) | Several phases: a main body with turrets, escorts, then a final exposed core (memory). | **Gas whale lord** [`wyrm`] flying: a huge serpent airship. |
| E14 | Other players (dogfight, CTF, airship fight) | Bots must: fly a turn fight, pick weak targets, use danger zones, grab and carry a flag in CTF, defend the carrier, attack and defend an airship base. | **Skybots**: use E1-E3 flying rules with a role flag (hunter, carrier, defender). |

## 6. Goals and achievements

- **Goal**: finish the 24-mission campaign, earn cash, upgrade the plane, uncover the story.
- **Win**: complete a mission's objectives; finish the last mission. **Lose**: your plane destroyed, a required
  ally or the escort target destroyed, or time out (memory).

Achievement kinds: 1 finish the first mission; 2 finish a region; 3 finish the campaign; 4 finish on the hardest
difficulty; 5 shoot down ten planes in one mission; 6 take down an airship; 7 hijack a plane; 8 pick up passengers
from a train; 9 fly through a danger zone with a pursuer behind; 10 log a set number of stunts; 11 finish a mission
without damage; 12 build a plane at the weight limit; 13 buy every plane; 14 win a dogfight; 15 win a flag game; 16 win
an airship duel; 17 finish without any loss of wingmate; 18 spend all cash on one gun upgrade.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The setting (alternate-1930s America, its factions and regions) | An invented sky-archipelago with new regions and factions |
| Named gangs, firms, militias and foreign forces | New named crews and guilds |
| The hero, crew, rivals and story | New cast and story |
| The plane designs and names | Our creature-flyers and craft: `wasp_swarm`, `gargoyle`, `bat`, `tiny_ufo` |
| Mission list and map order | New missions, authored by pattern |
| Real place names (Cuba, Hawaii...) | Invented place names |
| Music | Original |

Not-allowed list for the building agent: no named faction, person, plane, region, mission, line of dialogue or song of the original; no real country.

## 8. Match against what we already have

Base it would run on: neither. No flight, no planes, no vehicles at all; the walking sim has a third-person camera and the
block sandbox has creatures including one flyer (the dragon) and a bow. Nothing models 3D flight. All flight rows are 0-25.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Three views | first person and third person follow | 40 | Switching needs new code; no cockpit meshes |
| M2 Look controls | mouse look, pitch clamp | 35 | Remove clamp |
| M3 HUD | `hud.cpp` bars and compass | 40 | Add altimeter, speed, ammo |
| M4 Spyglass | none | 0 | Zoom view of a target |
| M5 Target cycling | `Mobs::pick` crosshair | 15 | Cycle key and arrow |
| M6 Arcade flight model | none (dragon circle only) | 5 | New 6-DOF plane |
| M7 Throttle and speed | none | 10 | New |
| M8 Per-plane handling | none | 5 | Data table |
| M9 Stunts and scrapbook | `achievements.cpp` tally | 15 | Stunt detection new |
| M10 Danger zones | none | 0 | Volumes that break lock |
| M11 Collision with scenery | `game.cpp` solid items | 25 | Reuse, add destroy on hit |
| M12 Wingmates | tamed pets (`_pet`) | 30 | Follow and fight pattern, in the air |
| M13 Guns | `bow.cpp` projectiles | 25 | Fire-rate guns, tracers; bow is slow |
| M14 Ammo types | items | 20 | Data kinds |
| M15 Rockets | burst arrow | 40 | Homing is new |
| M16 Damage model | `survival.cpp` hearts only | 15 | Section damage new |
| M17 Armour | `survival.cpp` suit | 55 | Maps well |
| M18 Weight limit | none | 0 | New |
| M19 Death and restart | KNOCKED OUT bundle | 25 | Restart a mission |
| M20 Customisation | none | 5 | Build screen |
| M21 Cash economy | trading (swaps, no money) | 10 | New |
| M22 Plane roster | none | 5 | New models |
| M23 Campaign of 24 missions | level chain `next` | 40 | Records |
| M24 Difficulty levels | tune.json | 60 | Data changes |
| M25 Mission objectives | goal and gates | 25 | Kill, escort, pickup objectives |
| M26 Briefing and loadout | none | 5 | New screens |
| M27 Instant action | menu | 30 | |
| M28 Cutscenes | none | 5 | |
| M29 Multiplayer modes | none | 0 | Bots |
| M30 Host rules | none | 0 | Not needed |
| M31 Connection types | none | 0 | Skip |
| M32 Saves | `levels.json` and sandbox save | 45 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Wasp wing | `wasp_swarm` [flyer] | 25 | Model there; air combat AI new |
| E2 Gargoyle flight | `gargoyle` [flyer] | 25 | Same |
| E3 Batwing militia | `bat` | 20 | Same |
| E4 Egg-bellied drone | `tiny_ufo` | 25 | Bomb run script |
| E5 Plated carrier | `mech_walker` (new variant) | 10 | |
| E6 Gas whale | `jellyfish` [flyer] | 20 | Needs many mounts |
| E7 Spike pods | `turret` | 55 | Fixed shooters fit the ranged AI |
| E8 Rail crawler | none | 5 | New |
| E9 Escort birds | `bird` | 25 | Pet follow reuse |
| E10 Parked skiff | none | 5 | New |
| E11 Drift lanterns | `fire_sprite` | 30 | |
| E12 Ember aces | `fire_sprite`, `ghost` | 25 | |
| E13 Gas whale lord | `wyrm`, dragon `_dragon` | 35 | Dragon circle and breath reuse |
| E14 Skybots | sandbox bot (block only) | 5 | New |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Air arenas | level records | 25 | Large open ground only |
| F2 Mission chain | `next` | 40 | |
| F3 Set pieces (towers, canyon, train) | `skyscraper_segment`, `cliff_face`, `mine_cart_rail` | 60 | |
| F4 Region variety | worldgen biomes | 30 | |
| F5 Soundtrack | `music_*` | 10 | |
| F6 Voice acting | none | 0 | |

Counts: 32 + 14 + 6 = 52 rows. At 80 or more: 0 of 52 (0%).

## 9. To build (everything under 80)

### Code
1. **Flight model and air camera** (6-DOF, throttle, stall-free, three views): lifts M1, M2, M6-M8, M11, M5.
2. **Air combat AI** (turn fights, passes, evade, formation, flee): lifts E1-E4, E9, E12, E14.
3. **Guns, ammo kinds, rockets, damage by section**: lifts M13-M16, M18.
4. **Mission scripts** (objectives: kill, escort, bomb, hijack, pickup): lifts M23, M25, E5, E8, E10, E13.
5. **Build-a-plane and cash**: lifts M20-M22, M26.
6. **Stunt/danger-zone detection**: lifts M9, M10.
7. **Flight HUD and spyglass**: lifts M3, M4.

### Model / art
- Flying craft for our player (a `mech_walker`-like plane model, new), a gas whale, rail crawler, parked skiff,
  floating islands, bridges and canyons.
- picture wanted: a side view of one finished player craft so the flight model can be matched to its shape.

## 10. Not verified

- Looked up: Wikipedia (platform, 24 missions, 3 difficulties, 11 planes, cameras, HUD, spyglass, danger zones, scrapbook,
  customisation limits, multiplayer modes, factions, regions); web-search summaries (press fact sheet saying 12 planes,
  reviews: gun differences, wingmates, hijack and train objectives).
- From memory: stall behaviour, plane roster and stats, ammo kinds, hardpoint count, damage by section, bail-out,
  cash rewards, mission length, multiplayer map count, mission failure rules, target cycling, bomber and flak behaviour,
  aces' retreat, arena boundary. About 20 items.
- Edition check: boost, sky-high-road structure and the Xbox sequel's weapons were excluded; the plane count of 11 vs
  12 is unresolved.
- Our code: only `WHAT_WE_HAVE.md` read. The gas whale and rail crawler are new models.
- Owner decision: the setting's whole identity (alternate-history 1930s sky pirates) is itself its trademark; we
  keep the arcade flight and mission rules and change the world completely.
