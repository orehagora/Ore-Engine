# Breakdown: Saints Row (2006, single player; the first game, online left out)

Facts came from Wikipedia's article on the 2006 game (gameplay, gangs, respect, notoriety, weapon wheel, customization, counts), plus a TrueAchievements guide and search summaries for the activity list and per-activity counts. The Fandom wiki, StrategyWiki and Giant Bomb refuse automated reads and were not used. Anything not found is marked "(memory)" beside it and listed in section 10. Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

An open-world crime game in a large city with a third-person on-foot and driving view. You start as a nobody in a small gang and take the city street by street from three bigger gangs. The loop is: do side activities to earn Respect, spend a full Respect bar to open the next story mission, win the mission to flip neighbourhoods to your colour, earn money, spend it on clothes, cars and guns, and cause enough trouble to draw gangs and police after you. Take away the free city, the Respect gate, the notoriety chase, or driving and shooting in the same world and it is no longer this game.

## 2. Mechanics

Camera and view
- **Third-person follow camera**: over-the-shoulder on foot, pulled back in a car; aim mode tightens it (memory).
- **Free aiming**: crosshair aim with guns (Wikipedia).
- **Minimap and GPS route**: radar with gang colours and a phone GPS route line (Wikipedia: GPS navigation).
- **Cinemas**: replay any finished story mission without limit (Wikipedia).

Movement
- **On foot**: walk, sprint, jump, climb small ledges, swim (Wikipedia: can swim).
- **Driving**: cars, trucks, bikes, boats, helicopters; steering with handbrake slides (memory for vehicle classes).
- **Taxi and fast travel**: call a taxi from the phone (Wikipedia).
- **Falling**: height and water damage (memory).
- **Streaming world**: the city loads in chunks as you move, no load screens (Wikipedia).

Combat
- **Weapon wheel**: eight slots, one weapon per type (Wikipedia).
- **Weapon kinds**: hand to hand, melee weapons, firearms, explosives (Wikipedia).
- **Lock-on and free aim**: both exist; auto-aim on by default (memory).
- **Cover**: duck behind objects (memory; this game had little cover).
- **Health regeneration**: health refills over time; fast food speeds it (Wikipedia).
- **Body armour**: pickup that adds a second bar (memory).
- **Grabbing and human shields**: take a person as a shield (memory).
- **Drive-by shooting**: shoot out of car windows (memory).
- **Homies**: call generic gang members from the phone, or a few named allies from the phone numbers (Wikipedia). Allies follow and fight for you.

Resources and economy
- **Cash**: from missions, activities, and robbing; spent on clothes, cars, weapons, tattoos and surgery (Wikipedia stores list: clothing, tattoo, barber, jeweler, plastic surgeon).
- **Respect**: one full Respect bar is needed to start a story mission; earned by activities and minigames (Wikipedia).
- **Property**: buy a garage to store vehicles; lost vehicles can be reclaimed for a fee (Wikipedia).
- **Chop shops and tuning**: modify cars (Wikipedia: chop shops handle tuning).
- **Weapon stores**: buy guns and ammo (memory).
- **Food shops**: eat to heal (Wikipedia).

World rules
- **Gang territory**: each neighbourhood belongs to a gang; as missions finish, the Saints take neighbourhoods and Saints members spawn there (Wikipedia).
- **Districts**: 15 districts, each with several neighbourhoods (search summary of a wiki; Wikipedia: two main islands).
- **Notoriety, two bars**: one bar for rival gangs, one for police; one filled bar gets a non-lethal response, bars two to five get lethal ones (Wikipedia).
- **Clearing notoriety**: drive-through confession booths, plastic surgeons, or cheat codes (Wikipedia).
- **Arrest and death**: respawn at a police station (arrest, with a small bounty taken) or hospital (death) (Wikipedia).
- **Day and night, traffic and radio**: a cycle with pedestrians; 12 radio stations and over 130 tracks (Wikipedia).
- **Civilians react**: hurting civilians or police triggers a response (Wikipedia).

Activities (side minigames, difficulty rises)
- **Kinds in the first game**: Snatch, Hijacking, Escort, Racing, Chop Shop, Mayhem, Hitman, Drug Trafficking, Demolition Derby (TrueAchievements achievement list); Insurance Fraud also exists (memory).
- **Levels**: eight difficulty levels per activity (one wiki summary, unconfirmed); most activities have three places, Snatch four, Demolition Derby one (TrueAchievements).
- **Rewards**: Respect and cash, and finishing every level of a kind gives an achievement (TrueAchievements).

Story and missions
- **Three story arcs**: one per rival gang, plus an introduction and an epilogue outside the arcs (Wikipedia). Non-linear order between arcs.
- **Mission retry**: instant retry after failure without losing Respect (Wikipedia).
- **Total number of story missions**: not found (memory: around 50 to 60).

Saving, UI, customization
- **Character creator**: ethnicity, fitness, face and hairstyle, changeable later at a plastic surgeon (Wikipedia). Body shape changes are cosmetic only.
- **Clothing, tattoos, barber, jewelry**: cosmetic shops (Wikipedia).
- **Vehicle and gang member customization**: colours and parts (Wikipedia).
- **Phone**: calls homies, taxis, and numbers on billboards (Wikipedia).
- **Save at safehouses and auto-save** (memory).
- **Online multiplayer** with co-op and competitive modes (Wikipedia): left out, bots in section 5 replace human players.

## 3. Themes and features

- A grey rust-belt city on two islands based on a cold American industrial city (Wikipedia: Detroit, with Baltimore and Chicago touches).
- Gang-war crime tone, comic and rough; four colours on the map: purple (player), yellow, red, blue (Wikipedia).
- Three gangs by theme: a vice-and-music gang, a drug-and-guns gang, a street-racing gang (Wikipedia).
- Large real-licensed radio soundtrack (12 stations, 130+ tracks): cannot be reused.
- Heavy character and car customization.
- Online play and downloadable packs (5 packs, Wikipedia): left out.
- Cinema replays of missions.

## 4. Level layout and count

- **One open city** on two main islands (Wikipedia), 15 districts of several neighbourhoods each. Style rule: a dense downtown, industrial strips, a docks and a rich hill, joined by bridges and a highway ring. Record counts, never the map.
- **Gang ownership layer**: 3 rival gangs each hold a block of districts; the player's gang starts with a small base. Each story arc flips one gang's neighbourhoods.
- **Progression order**: tutorial and introduction, then the three arcs in the player's chosen order, then an epilogue (Wikipedia). Gate: one full Respect bar per mission.
- **Activity spread**: nine or ten activity kinds, mostly three places each, spread over all districts.
- **Run length**: about 15 to 25 hours for the story (memory).
- **Mission shape**: a single set piece with a start marker, a goal such as kill, steal, chase or defend, and a retry (memory).

## 5. Everything with AI

Health/damage class: light = dies in 2 or 3 hits, medium = 5 to 10, heavy = more. Our replacements are non-human creatures with the same behaviour; the human roster becomes creatures in a creature-run city. Gang colours become clan colours.

### Gang and police AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Rival gang street member (pistol or melee) | Stands or walks in own turf; notices by sight (about 20 to 30 m, memory) when you wear enemy colours or have bar 1; fires from cover or rushes; light health; calls help when hurt | **Gutter goblin pack** [`goblin`], bandana colours |
| E2 | Rival gang gunman (SMG, shotgun) | Medium health, fires bursts at mid range, moves between cover, flanks when notoriety is high | **Bone gunner** [`skeleton_warrior`] with a scrap gun |
| E3 | Rival gang heavy / bruiser | Heavy health, melee rush, shrugs off pistol hits | **Stone bruiser** [`orc_brute`] |
| E4 | Rival gang driver | Drives cars at you, rams, shoots from windows; flees if car is hit hard | **Beetle rider** [`giant_beetle`] on a scrap kart [`go_kart`] |
| E5 | Rival gang vehicle convoy (late arc) | 2 to 4 cars chase, ram, drive-by fire | **Wheel sentries in a line** [`wheel_sentry`] |
| E6 | Rival gang lieutenants (named bosses of each arc, mission-only) | Mission bosses: larger health bar, called reinforcements, set-piece fights | **Clan chiefs**: new model per chief (three) |
| E7 | Rival gang leaders (three, final mission of each arc) | Boss with guards, a scripted finishing fight; killing ends the arc | **Three big chiefs**: [`armoured_ogre`], [`spider_queen`], new fire-tailed lizard |
| E8 | Police patrol officer (pistol) | Responds at one notoriety bar (non-lethal arrest first), then lethal; chases on foot and by car; calls radio | **Lantern wisp patrol** [`lamplight`] with chime |
| E9 | Police cruiser | Chases and rams; blocks roads at higher bars | **Siren drone** [`security_drone`] on wheels |
| E10 | Police SWAT / tactical (high bars) | Heavy health and armour, rifles, shields, fast response | **Plated golem** [`haunted_armour`] |
| E11 | Police or military helicopter (highest bars) | Hovers and fires, circles you, shot down by explosives | **Gargoyle flyer** [`gargoyle`] |
| E12 | Civilian pedestrians | Walk streets, flee shooting, call police, can be robbed or hurt | **Street critters** [`bird`, `rat`, `crab`] in clothes |
| E13 | Civilian drivers and taxi | Drive traffic loops, honk, brake, flee crashes; taxi can be called | **Snail-bus drivers**: new model, plus [`bus_city`] bodies |
| E14 | Homies (allies) | Follow within a few metres, fire at your target, drive with you, respawn on call | **Pet-pack** [`wolf`], tame style |
| E15 | Hostages and escort targets (activity) | Walk or ride with you, take damage, mission fails on death | **Little lamplit pal** [`snow_slider`] |
| E16 | Activity rivals (race and derby drivers) | Race a line with rubber-band speed, shove in derbies | **Kart beetles** [`go_kart`] |
| E17 | Hit targets and drug buyers (activity) | Stand, flee when seen, shoot or take cover | **Mushroom dealers** [`mushroom_walker`] |

Behaviour patterns grouped: standing guard, rush, fire from cover, flank, flee, drive and ram, chase by car, hover and strafe, boss with adds, follow ally, civilian flee, escort fragile target, race line (13 patterns).

### Multiplayer players (online left out)

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| P1 | Other co-op player | Follows host, fights nearest hostile, drives when host drives | Bot homie as E14 |
| P2 | Competitive player | Hunts the nearest enemy, takes points, avoids bars | Bot AI that picks the nearest enemy and retreats at low health |

## 6. Goals and achievements

Win: take the three arcs to their ends and finish the epilogue. Lose: no permanent lose; death sends you to a hospital and you retry.

Achievement kinds: finish one arc; finish all three arcs; claim a neighbourhood; claim every neighbourhood of a district; finish each activity kind at every level; finish every activity; reach top notoriety and survive; clear notoriety with a confession booth; own a full garage; buy every clothing slot; get a tattoo; customize a car fully; kill a number of enemies with each weapon type; drive a number of metres; perform a stunt jump; steal a helicopter; swim a distance; replay a mission in the cinema; call a homie; earn a large cash total; win a race without a crash.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title and the gang name | Our prompt name and our clan name (record) |
| The three rival gangs and their colours and themes | Our three clans (an art guild, a foundry crew, a racing club) with new colours (record) |
| The city and its districts, neighbourhoods, streets | An original city with our district names; layout as style only (new level pieces) |
| The protagonist and the three voice options | Our own bot-built hero (`s_hero` style, new body) |
| Named gang leaders, lieutenants, homies | Our creature chiefs and pals (section 5) |
| Story, missions, dialogue, set pieces | Our own mission list built from kinds of tasks |
| Activity names and their exact content | Our own names for the same task kinds (snatch, chase, escort, race, etc. as generic words) |
| The licensed radio stations | Our own two music loops |
| Real brands in stores and cars | Our own brand-free signs and `car_*` models |
| Clothing and tattoo catalogues | Kinds only, our own parts |

Not allowed for a building agent: the original's character, gang and street names, mission titles and plots, the city map, licensed songs, real car and clothing brands.

## 8. Match against what we already have

Base: neither base fits. The walking sim has third-person camera and a fixed or endless world but no combat; the sandbox has combat, HUD bars and creature AI but is first person on 1 m blocks. So every combat score is at most 50 outside the sandbox.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Third-person camera | `cam.offset` follow camera | 50 | No orbit, no aim zoom |
| M2 Free aim | Sandbox bow aim, first person | 25 | Needs third-person aim ray |
| M3 Minimap and GPS | None in game | 5 | Level editor projects points only |
| M4 Cinemas | None | 0 | New |
| M5 On-foot movement | Record `mover` (no sprint) | 55 | Sprint and climb to add |
| M6 Driving | None | 5 | No vehicle code |
| M7 Taxi and fast travel | None | 0 | New |
| M8 Fall damage | Sandbox only | 40 | Move to open world |
| M9 Streaming world | Endless chunk world `worldgen.cpp` | 55 | Ground sheet only, no buildings with insides |
| M10 Weapon wheel | Hotbar | 25 | Wheel UI new |
| M11 Weapon kinds | Melee and bow | 30 | No firearms or explosives |
| M12 Lock-on | None | 0 | New |
| M13 Cover | None | 0 | New |
| M14 Health regen | Hunger heal | 45 | Needs regen rule |
| M15 Body armour | Armour slot | 60 | Armour exists as one suit |
| M16 Shield grab | None | 0 | New |
| M17 Drive-by | None | 0 | New |
| M18 Homies | Pets `_pet` | 50 | Summon on call is new |
| M19 Cash | None | 0 | No currency |
| M20 Respect gate | Achievements stats | 20 | Gate on missions is new |
| M21 Garage and vehicles | None | 0 | New |
| M22 Chop shop and tuning | Crafting grid | 15 | |
| M23 Weapon stores | Villager trades | 40 | Swap list, no money |
| M24 Food heal | Food use | 80 | Data |
| M25 Gang territory | None | 0 | New |
| M26 Notoriety bars | Boss bar and HUD bars | 20 | Heat counter is new |
| M27 Clear notoriety | None | 0 | New |
| M28 Arrest and hospital respawn | Death and bundle | 40 | Wake-up exists, arrest new |
| M29 Day and night | Sandbox day cycle | 60 | Walking sim has none |
| M30 Radio | Two music loops | 15 | |
| M31 Activities | Achievements and gates | 15 | Each minigame is new code |
| M32 Mission retry | Level restart | 50 | |
| M33 Story arcs | Level chain | 25 | |
| M34 Character creator | Preset swaps | 35 | Head, hair, hat swaps exist |
| M35 Clothing shops | Hat and hair swaps | 30 | |
| M36 Tattoos | None | 0 | |
| M37 Phone | None | 5 | No dialogue boxes |
| M38 Saving | Sandbox save | 45 | One slot |
| M39 Civilians react | Passive flee on hit | 50 | |
| M40 Cheats | None | 0 | |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Gang member | `hostile` zombie | 50 | Needs a gun and cover |
| E2 Gunman | `ranged` skeleton | 55 | No strafing |
| E3 Bruiser | `hostile` heavy | 65 | Health data |
| E4 Gang driver | None | 5 | No vehicles |
| E5 Convoy | None | 0 | |
| E6 Lieutenant | `boss` code | 35 | No creature uses it |
| E7 Gang leaders | `boss` code | 35 | Adds and phases new |
| E8 Police patrol | `hostile` plus none | 25 | Heat-triggered spawn new |
| E9 Cruiser | None | 0 | |
| E10 SWAT | Hostile heavy | 35 | Armour per creature |
| E11 Helicopter | Dragon flyer | 25 | One flyer only |
| E12 Pedestrians | Passive wander | 55 | Flee exists |
| E13 Civilian drivers | None | 0 | |
| E14 Homies | Taming | 55 | |
| E15 Escort pal | Pet follow | 45 | Fail on death new |
| E16 Racers | None | 0 | |
| E17 Hit targets | Neutral | 40 | |
| P1 Co-op bot | Pet | 45 | |
| P2 Competitive bot | Sandbox bot | 30 | Only for the sandbox |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Open city, 15 districts | Endless chunks | 25 | No town, roads or buildings |
| F2 Two islands | None | 5 | |
| F3 Gang ownership colours | None | 0 | |
| F4 Three arcs plus intro | `next` chain | 25 | |
| F5 Nine activity kinds | None | 5 | |
| F6 Gate by Respect | None | 15 | |
| F7 Notable landmarks | worldgen notables | 55 | |
| F8 Cinematic missions | None | 0 | |
| F9 Streaming without loads | worldgen | 60 | |
| F10 Customization stores | Preset swaps | 30 | |

Counts: mechanics 40, AI 19, features 10 = 69 rows. At 80 or more: 1 (M24) = 1.4%.

## 9. To build (everything under 80)

Code
1. **Vehicles and driving** with traffic and police chase: M6, M7, M17, E4, E5, E9, E13, E16 (nearly 10 rows).
2. **Third-person combat in the open world** (aim, lock-on, cover, firearms): M1, M2, M11, M12, M13, E1, E2, E10.
3. **Notoriety, gangs, territory and heat**: M25, M26, M27, E8, F3.
4. **City from town pieces**: roads, buildings, districts: F1, F2, F7, M9.
5. **Cash, shops, property, Respect gate**: M19, M20, M21, M22, M23.
6. **Activity minigames** (snatch, hijack, escort, race, derby, mayhem, hit, trafficking, chop): M31, F5.
7. **Mission scripting and arcs**: M33, F4, F8, E6, E7.
8. **Homies, bots and arrest cycle**: M18, M28, P1, P2.

Model / art
- Four car bodies, scrap karts, three chief creatures, town buildings. picture wanted: one city block in our PS1 style with clan colours.

## 10. Not verified

- Looked up: Wikipedia (gangs, colours, weapon wheel slots, notoriety bars, Respect bar, arcs, districts, stores, DLC, soundtrack counts); TrueAchievements guide and search summaries (activity kinds, locations, eight levels per activity, which came from an unreachable fan wiki).
- From memory: story mission total, vehicle classes, sprint, cover, lock-on, body armour, police response radius and notice ranges, run length, Insurance Fraud, human shield, auto-save.
- Our project: WHAT_WE_HAVE only; no code opened.
- Owner flag: the colour-coded gang war is the identity; mechanics kept, names, colours and look changed.
