# Breakdown: Project Winter (2019, classic survivors-versus-traitors mode only; every other player is AI)

Facts from Wikipedia (article text, release dates, 5-8 players, 30 minute limit, bars, proximity chat), a Steam/Epic store listing and web-search summaries of previews (cabin centre, banishing from the cabin, blizzard, repair zones). Our side from `library/titles/WHAT_WE_HAVE.md`.
Edition: the 2019 Windows release, classic mode. The later "Cabin Fever" streamlined mode, mobile port and later added roles are NOT in this breakdown; anything I could not place in the 2019 game is marked (memory).

## 1. Core idea

Five to eight people are stranded in a snowy wilderness. Most are survivors who must scavenge, craft, keep warm and fed, find and repair two objectives and call for rescue inside 30 minutes. A few are traitors, hidden among them, who sabotage, trap and quietly kill. Everyone talks by proximity: only people close by can be heard. Survivors gather at a central cabin to vote someone out. The loop is "gather, build, split up, watch who is where, argue, banish". It stops being this game without: hidden roles, proximity-only talk, a cold survival squeeze that forces people apart, a team goal with a clock, and the banish vote. In our version the human is one of 5-8 and **everyone else is AI** that must cooperate, lie and vote.

## 2. Mechanics

**Camera and view**
- **Top-down view**: a high overhead camera centred on the player; the screen shows a limited area round you (about two screens is the talking range, per previews) and walls and trees block sight.
- **Fog of knowing**: you see other players only inside view; nothing shows who is a traitor.
- **HUD bars**: health, heat and hunger bars (Wikipedia), hotbar of carried items, a role card, a small objective list.

**Movement**
- **Walking and sprinting**: move at one speed, sprint spends a stamina bar (memory); walking in deep snow slows you (memory).
- **Climbing / crossing**: ladders, doors and a few ledges; no jumping (memory).
- **Carrying**: big parts for objectives are carried by hand and slow you (memory).

**Survival and time**
- **Heat**: a bar that falls out in the cold and in storms; it refills near fires, in buildings and by wearing clothes; at zero health drains (Wikipedia confirms the heat bar; refill rules from memory).
- **Hunger**: a bar that falls with time; refilled by eating cooked or raw food (memory); at zero health drains.
- **Health**: lost to cold, hunger, animals, traps and traitor attacks; restored by bandages and rest by a fire (memory).
- **Blizzard**: a sudden severe storm that pushes everyone toward shelter (store listing says it forces people together); heat falls fast outside (memory).
- **Day and night**: a round clock with darker, colder night (memory).
- **Round clock**: survivors must finish and call for help within 30 minutes (Wikipedia).

**Resources and crafting**
- **Scavenging**: search bunkers, buildings and crates for parts and gear (Wikipedia).
- **Gathering**: chop trees for wood, collect or mine small amounts of ore and scrap (memory).
- **Crafting**: build gear (axe, pickaxe, torch, snow shoes, clothes, armour, weapons, barricades) from gathered materials at a craft menu (Wikipedia says crafting is an alternative to scavenging; the list is from memory).
- **Cooking**: raw meat on a fire becomes safe food (memory).
- **Fires and camp**: building a campfire gives heat and light; one big camp fire at the cabin is the meeting place (memory).

**Combat**
- **Melee weapons**: axes, knives, spears and clubs swing in front of the wielder; each has damage and swing time (memory).
- **Ranged weapons**: a bow and crossbow, and rarer firearms with limited ammo (memory).
- **Armour and clothing**: reduce damage or cold (memory).
- **Hunting**: animals drop meat and hides (memory).
- **Knockout and revive**: a hit player at zero health falls and can be carried or lost (memory).

**Objectives**
- **Two objectives**: survivors must find and repair two objectives. Each needs a different fix method; some need parts, some do not (Wikipedia).
- **Repair zones**: previews say there are three possible zones for the key rescue apparatus per round; the layout changes each game.
- **Call for help**: after both repairs a call goes out; survivors win by surviving until rescue arrives (memory) within the 30 minutes.

**World rules**
- **Wildlife**: animals roam the map and can hurt you (Wikipedia mentions local wildlife).
- **Random layout**: the map changes each round with the cabin in the middle (previews).
- **Bunkers and buildings**: lockable structures holding the best loot.
- **Doors and locks**: some rooms need a key or code (memory).

**Traitor tools**
- **Sabotage**: traitors can wreck their surroundings to slow survivors (Wikipedia).
- **Traitor crates**: only traitors can open these; they hold useful items (Wikipedia).
- **Traps**: hidden traps that hurt or hold a survivor (previews).
- **Fake work**: a traitor pretends to repair or gather; the objective does not advance (memory).

**Social rules**
- **Proximity chat**: you hear people within about two screens only (previews). Talking is the only way to share suspicion.
- **Banish vote**: players are exiled from the starting cabin by vote (previews). Each living player votes once; the one with most votes is removed; a tie removes nobody (memory).
- **Role reveal**: whether an exiled player's role is shown (memory: shown).
- **Dead players**: spectate; they may keep talking to other dead players only (memory).

**Win and lose**
- **Survivors win**: repair two objectives and be rescued within 30 minutes (Wikipedia), or banish every traitor (memory).
- **Traitors win**: stop the escape: time runs out, or all survivors are dead or banished (Wikipedia: traitors win by stopping the escape).

**Saving and UI**
- **Lobby**: 5-8 players, a quick match; roles are random each round.
- **No saving**: each round is fresh; a few cosmetic unlocks (memory).

## 3. Themes and features

- **Tone**: cold, paranoid, darkly funny; a frozen survival story told through arguing.
- **Setting kinds**: a snowfield with scattered shacks, bunkers, a radio-style rescue site and a log cabin hub.
- **Mode**: online social deduction for 5-8 players; proximity voice chat is the main feature.
- **Round length**: up to 30 minutes.
- **Extras**: cosmetic outfits and emotes (memory).
- **Later modes** (excluded): a streamlined mode and a mobile edition.

## 4. Level layout and count

Style, not any one map:
- One **big outdoor map** per round, generated or shuffled from pieces so each round differs (previews). A **cabin hub** sits near the middle with a fire and the vote spot.
- Around it: 6-10 loot sites (bunker, shack, camp, ruin), 2-3 objective zones (one set from three possible, per previews), wildlife dens, forests, frozen lakes and cliffs.
- Paths are loose: open snow with trees for cover; no corridors.
- Loot is concentrated far from the cabin so survivors must split up, which is when traitors strike.
- Maps: the 2019 game shipped with a small number of maps (memory); our plan is **2 map kits** built from the same piece set, each re-laid at random each round.
- Pacing: 0-5 min gather and craft; 5-20 min split up, repair, accuse; 20-30 min final push or collapse.
- Run length: one round is up to 30 minutes (Wikipedia); a session is many rounds.
- Progression: none inside a round; no unlock gates besides keys and bunker doors.

## 5. Everything with AI

In the original every other player is human. In ours all others are AI bots. Each bot has a body (a replacement creature, never a copy of the original's characters), a name from our own list, a memory of who was seen where and when (their last 5 minutes), a suspicion number per player, and a trust number per player.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Survivor, scavenger (4-7 per round; the biggest group) | Goes to the nearest unvisited loot site, searches, takes parts and gear, returns to the cabin when carrying objective parts or when the storm warning starts, shares what it found by telling nearby players; keeps its heat above a floor by stopping at a fire. Decides to travel alone or in a pair using a risk number (lower when many players are suspected). | **Frostfolk**: reuse small finished bodies as crew: [`goblin`], [`imp`], [`rat`], [`mushroom_walker`], [`snow_slider`], [`h_critter`]. Each wears a colour modifier. |
| A2 | Survivor, builder / fixer | Carries parts to an objective, stands and repairs for a fixed time (memory, tens of seconds), asks for escorts, defends the site when threatened, reports sabotage when it finds a broken repair. | Same bodies as A1. |
| A3 | Survivor, hunter / food gatherer | Hunts animals with a weapon, cooks meat at a fire, brings food to the camp; engages wildlife only when health is above a floor. | Same bodies. |
| A4 | Survivor, guard of the cabin | Stays within 20 m of the fire; the camp's talker; collects accusations; calls a banish vote when suspicion clears a threshold. | Same bodies. |
| A5 | Traitor (1-3 per round depending on the lobby, memory) | Looks like a survivor: gathers and repairs for show, but never makes real progress on the objective; picks a lone survivor out of sight of others (nobody inside talk range), attacks with a weapon or sets a trap, then walks away calmly. Uses traitor crates alone. Sabotages repairs when no one watches. Chooses between "kill now" and "wait for a bigger crowd" by suspicion. | Same bodies (a traitor must look identical). One hidden tag. |
| A6 | **Traitor lying** | Claims a chore it could not have done but lies near its real place; copies a real alibi; accuses a survivor with a made-up sighting that fits the time and distance; defends a fellow traitor lightly; throws a doomed teammate under the bus when the vote is certain; when asked "where were you" gives a route that crosses ground it really covered. Never lies about a place it could not reach. | Speech system (new UI) with template lines. |
| A7 | **Survivor suspicion and honest speech** | Keeps a memory of sightings (who, where, when); accuses a player when: seen near a hurt or dead survivor; absent when sabotage happened; seen entering a traitor crate; repairing "for show" (progress not rising while claiming work); story contradicts another bot's; always alone. Each claim carries a confidence of 0.6-0.95 so honest bots are sometimes wrong. | Same speech system. |
| A8 | **Vote behaviour** | At the cabin meeting each bot votes for its highest-suspicion player above a threshold, else skips; voting is staggered a few seconds; a loud accuser makes others pile on (a weight, tuned); a bot with a trusted friend rarely votes for them; traitor bots vote with the crowd to blend in. A tie removes nobody. | Same. |
| A9 | **Cooperation** | Survivor bots form pairs and groups at the cabin: a pair shares a route, calls "follow me", splits loot, delivers parts to the repairer, covers the repairer while he works, and drops an ally who looks suspicious. Traitor bots coordinate by timing: one draws attention while another strikes; they avoid blaming each other early. | Planner module in code. |
| A10 | Dead player (killed or banished) | Becomes a spectator who may talk only to other dead; no interaction with the living. | A pale copy of the same body that cannot touch anything. |
| A11 | Wolf-like wildlife (hunts, in packs) | Notices a player within a short range, chases in a pack, bites for medium damage, flees when hurt (memory: wolves exist in the game). | [`alien_crawler`] (low eyeless four-legged) as the pack beast, white tint (not `wolf`: too close). |
| A12 | Bear-like wildlife (big, slow, hard hit) | Wanders; angers when you come close or hit it; charges; high health (30+), high damage (memory). | New model: low shaggy four-legged giant, sleet-grey. |
| A13 | Small game (deer-like) | Wanders and flees when seen, drops meat when killed. | [`goat`] retinted. |
| A14 | Blizzard (a weather AI) | Triggers at a time; the storm front moves over the map, heat falls fast outside shelter, vision shrinks; all players head for a roof or fire. | Weather controller (new code). |
| A15 | Trap | Hidden hazard that fires when stepped on (memory); a traitor places it. | [`spike_trap`] prop with a snow cover. |

## 6. Goals and achievements

**Goals**: as a survivor, repair both objectives and last until rescue, or banish every traitor; as a traitor, stop the rescue and thin the group without being banished. Lose when the opposite side's condition is met. A round is up to 30 minutes.

**Achievement kinds (our words)**:
1. Finish a round without dropping below half heat.
2. Repair an objective part alone.
3. Craft each gear type once.
4. Banish a traitor with a correct accusation.
5. Banish a survivor by mistake and still win.
6. Win as a traitor without being voted for.
7. Win as a traitor on one kill.
8. Survive a blizzard in the open.
9. Cook ten meals in a round.
10. Open a traitor crate and not be caught.
11. Be the first at a new loot site.
12. Escort a repairer to the end.
13. Be the last survivor alive and be rescued.
14. Kill an animal with a bare fist.
15. Win a round on both maps.
16. Play ten rounds.
17. Talk a whole table out of the right traitor.
18. Find both objectives in the first ten minutes.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title "Project Winter", the words "Survivor" and "Traitor" as role names, the game logo | Our title and role names (data in the record), e.g. "Frostbound", "Frostfolk" and "Hollows" |
| The specific characters, their faces and clothing | Creature bodies from section 5 with colour modifiers; outfits are data |
| The specific maps, their named locations, the cabin's exact plan and each objective site | Two new map kits from the style in section 4; place names ours |
| The exact loot, crafting and item lists, weapon and armour names, item art | Our own list of kinds (axe-like, bow-like, heater, blanket, bandage) with our names |
| The two specific objectives and their repair steps | Our own pair of repair jobs with different steps |
| The wildlife as drawn and named | Our creatures from section 5 |
| Sound effects, music, voice lines, menu design, emotes | Our own from `assets/sounds`; no copy |
| Developer and publisher marks | Not shown |

**Not-allowed list for the building agent**: no original map or place name, no original objective or item name, no original character art, no original menu layout, no original sound, no copy of the role names.

## 8. Match against what we already have

**Base it would run on**: the Block sandbox for survival, crafting, creatures and HUD bars, but it is first person only and gives a 1 m block world; Project Winter is top-down with a smooth snowy world. The Walking sim gives the smooth world and the top-down camera but has no bars, no combat, no creatures that act. Neither base has hidden roles, chat, voting or other players. Any mechanic that exists only in the sandbox scores at most 50 here.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Top-down camera | `cam.offset` straight above (walking sim, no record uses it) | 50 | Works for walking; sandbox first person is the wrong view |
| M2 Limited view round the player | none | 5 | New: line-of-sight cull of other players and a talk-range circle |
| M3 HUD bars health / heat / hunger | sandbox HUD (hearts, hunger pips, armour, xp) | 35 | Sandbox bars exist; the walking sim has none; a heat bar is new |
| M4 Walk and sprint | walking sim `_move` (4 m/s) | 55 | No sprint, no stamina |
| M5 Carrying a big part, slowed | none | 5 | New: carried-prop state with speed penalty |
| M6 Heat and cold loss | none (hunger exists in the sandbox, no temperature) | 15 | New: a heat stat with exposure and fire refill |
| M7 Hunger | sandbox hunger (20 points, drains with action) | 45 | Port to the walking sim; tune numbers |
| M8 Health and damage | sandbox health (20 points) | 45 | Port; add cold damage |
| M9 Blizzard and weather | none (no weather) | 0 | New weather controller; PS1 renderer has fog but no particles |
| M10 Day and night | sandbox day (600 s default) | 40 | Port the clock to the smooth world |
| M11 Round clock (30 min) | none | 10 | New: a countdown with end conditions |
| M12 Scavenging loot sites | village chest with loot (sandbox) | 35 | Chests exist; no loot sites, no locks in the walking sim |
| M13 Gathering wood and scrap | sandbox mining (hardness and tool speed) | 40 | Block mining differs; a smooth-world "chop a tree" is new |
| M14 Crafting menu | sandbox crafting (2x2 / 3x3, 47 recipes) | 45 | Recipes are data; a list menu instead of a grid is new |
| M15 Cooking at a fire | sandbox furnace (raw meat smelts to cooked) | 55 | Reuse the smelting idea; make it a camp fire prop |
| M16 Campfire heat and light | torches and omni lights (sandbox) | 35 | Light exists; no heat zone |
| M17 Melee weapons | sandbox melee (0.45 s hits, swords dmg 4-7) | 55 | Works in first person; top-down aim and swing arc are new |
| M18 Ranged weapons | sandbox bow (draw 1.0 s, 12-38 m/s) | 45 | First person only; a top-down aim is new |
| M19 Armour and clothing | sandbox armour (one suit slot, 5-16 points) | 55 | Reuse; add a cold-resist value |
| M20 Hunting animals and drops | sandbox drops, creature health | 55 | Behaviour exists; a top-down fight is new |
| M21 Knockout, carry, revive | death bundle (sandbox) | 10 | New |
| M22 Two repairable objectives | walking sim lever / lid / gates | 25 | Only toggles exist; parts, repair time and call for help are new |
| M23 Random map each round | endless world from a seed (walking sim) | 50 | Seeded chunks exist; a hub with placed loot sites is new |
| M24 Wildlife that harms | sandbox creatures (wolf, bog slime, hounds) | 60 | Port to the smooth world; packs exist (kiln hound) |
| M25 Traitor crates | sandbox chest | 30 | Chest exists; a role-locked one is new |
| M26 Sabotage and traps | none (hazards: lava only) | 10 | New: a damaging block or trap entity |
| M27 Proximity chat | none | 0 | New: text lines to nearby players |
| M28 Banish vote at the cabin | sandbox screens (cursor UI) | 25 | Cursor UI exists only in the sandbox |
| M29 Hidden roles | none | 0 | New role record per player |
| M30 Win / lose conditions | `LEVEL CLEAR` text (walking sim) | 15 | New two-sided checks |
| M31 Lobby with 5-8 players | pause menu options | 10 | New lobby |
| M32 Spectator ghosts | none | 5 | New |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Scavenger bot | walking-sim bot (A* over 96 x 96 m, explores) | 40 | Exploration reused; loot choice is new |
| A2 Builder / fixer bot | sandbox bot (crafts, repairs, builds) | 35 | Goal loop reused; objective repair is new |
| A3 Hunter bot | sandbox bot (fights, hunts, eats) | 50 | Already hunts and cooks; port it |
| A4 Cabin guard bot | none | 10 | New |
| A5 Traitor bot | sandbox creature hostile `_think` | 15 | A hidden-role planner is new |
| A6 Traitor lying | none | 0 | New: alibi builder |
| A7 Suspicion and honest talk | none | 0 | New: memory, templates, confidence |
| A8 Voting | none | 0 | New |
| A9 Cooperation | none | 0 | New group planner |
| A10 Dead spectator | none | 5 | New |
| A11 Pack hound | `shadow_hound` kiln hound packs 12/3/3.0 | 70 | Data change to a replacement body plus a snow tint |
| A12 Big beast | `kiln maw` neutral 30/6 | 65 | Data change, new model |
| A13 Small game | `goat` passive 8/1/1.3 | 90 | Retint and drops |
| A14 Blizzard | none | 0 | New |
| A15 Trap | `spike_trap` prop (no damage) | 25 | Prop exists; the trigger is new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Hub map with cabin and scattered sites | fixed level with level pieces, `log_cabin`, `watchtower`, `cave_mouth` | 55 | Hand-built; random placement is new |
| F2 Snow forests and frozen lakes | `snowy_pine`, `frozen_pond_edge`, `igloo`, `snow` texture, snowfield biome | 85 | Models and biome exist |
| F3 Round loop and role assignment | menu NEW GAME | 15 | New round controller |
| F4 5-8 players as bots | colour modifiers on creatures | 15 | Crowd logic is new |
| F5 Loot props (crates, lockers, bunkers) | `crate_stack`, `item_crate`, `cargo_container`, `locker_row` | 80 | Models exist |
| F6 Crew body variety | finished creature models | 80 | Use section 5 list |
| F7 Sounds | 54 sound ids (hit, hurt, door, chest, shoot) | 70 | Reuse; add a blizzard loop |
| F8 Achievements | `achievements.cpp` data list | 60 | New data; new counters |
| F9 Saving | not needed | 100 | Nothing |
| F10 Night and fog look | PS1 fog, ambient fade | 55 | Fog exists; no storm particles |

**Counts**: mechanics 32 rows, AI 15 rows, features 10 rows = 57 rows. At 80 or more: A13, F2, F5, F6, F9 = **5 of 57 (about 9%)**.

## 9. To build (everything under 80)

**Code** (ordered by how much of the game each unblocks)
1. **Social round engine**: roles, rounds, meetings, votes, win checks, spectators (lifts M27-M32, A6-A10, F3, F4).
2. **Bot memory, talk and cooperation** (lifts A1-A9; the biggest item).
3. **Survival stack on a top-down smooth world**: heat, hunger, health bars, fires, weather (M3, M6-M11, M16).
4. **Objectives and loot sites** with a repair job and a call for help (M12, M22, M25).
5. **Top-down combat** with aim on the ground plane (M17, M18, M20, M21).
6. **Traps and sabotage** (M26, A15).
7. **Seeded hub map placer** (M23, F1).
8. **Weather and blizzard** (M9, A14).

**Model / art**
- Snow beast pack hound tint and a new big beast (A11, A12).
- Cabin hub with a fire (new model if `log_cabin` is too small).
- Repair stations (two kinds), traitor crate, trap cover (new models).
- Pale ghost modifier and fallen pose.
- picture wanted: a top-down snow map with a cabin hub, for camera framing at 276 x 191.
- picture wanted: the vote screen with speech lines, for the HUD.

## 10. Not verified

- **Looked up**: Wikipedia (5-8 players, survivors versus traitors, two objectives, 30 minute limit, heat/health/hunger bars, wildlife, traitor crates, proximity chat, release dates); store listing and web-search summaries of previews (cabin at centre, banished from the cabin, changing layout, three repair zone options, blizzard forcing players together).
- **Still from memory**: sprint and stamina, carry slowdown, day and night, blizzard effects, crafting and weapon lists, cooking, armour, knockout and revive, role count by lobby size (1-3), whether the exiled role is shown, tie rule, wolf and bear existence, number of maps, repair durations, trap details, traitor fake work. All marked "(memory)" in section 2.
- **Edition**: later modes and roles (a detective was named in one preview) excluded as not confirmed in the 2019 game.
- **Our project**: read only `WHAT_WE_HAVE.md`; no code opened. Scores trust its limits column.
- **Flag for owner**: hidden-role deception with cold survival is the game's identity; we keep mechanics, change names, bodies, maps and item lists. The yeti body was avoided as too close to a snow ape.
- Page note: no instruction text aimed at me was seen in the fetched pages.
