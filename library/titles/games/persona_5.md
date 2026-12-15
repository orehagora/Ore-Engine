# Breakdown: Persona 5 (2016 Japan / 2017 West, single player; base game, not the Royal re-release)

Facts came from Wikipedia (dates, calendar, Palaces, Mementos, confidants, fusion, battle basics) and web-search summaries of three guide sites (stats, confidant count, fusion modes, difficulty). Fandom and the main fan wikis were not readable. Royal-only content is left out. Our side comes from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

A school-year life sim welded to a turn-based dungeon game. By day you go to class, work, study and spend time with friends to raise five personal stats and relationships; by night, on a fixed calendar with deadlines, you go into imagined dungeons ("Palaces") built from one bad person's twisted heart, sneak through them, fight in turns by hitting enemy weaknesses, and steal the heart's treasure before the deadline. Time is a currency: every day has a limited number of free slots, so every choice costs another. Without the calendar pressure, the relationship-to-combat link, and the weakness-chain turn combat, it stops being this game.

## 2. Mechanics

**Camera and view**
- **Third-person follow camera** in dungeons and town, player can rotate it; fixed set camera angles in cutscenes (memory).
- **Menu-driven battles** with a stylised command wheel and cut-ins (memory).

**Movement and sneaking (dungeon)**
- **Walk and run**; jump between cover points; hiding behind cover and then pressing the button ambushes a foe (search summary: guide).
- **Alert state**: guards notice you by sight; a rising alert meter in the Palace; a full meter forces a security level up (memory).
- **Grapple and vault/climb points** (memory).
- **Safe rooms**: save, travel, rest points inside each Palace (Wikipedia).

**Combat (turn-based)**
- **Party** of 4 on the field with reserves; the lead is the main character (memory).
- **Weakness hit**: hitting an enemy's weak affinity knocks it down and gives an extra turn (Wikipedia). Baton Pass hands that extra turn to an ally (search summary).
- **Hold Up**: when all enemies are down, the player may hold them up: demand money or items, or recruit one as a Persona, or do an All-Out Attack (Wikipedia).
- **All-Out Attack**: a big group strike on downed enemies.
- **Skill types**: physical, magic (fire, ice, lightning, wind, etc.), recovery, support, ailment (search summary); skills cost HP or SP (memory).
- **Persona**: the main character carries several and swaps them freely in a fight; each has stats, skills and affinities; the main character takes the weakness of the equipped Persona (memory).
- **Guard, items, run, direct commands** (guide mentions direct commands vs broad commands, search summary).
- **Negotiation**: talk a downed enemy into joining you as a Persona; success depends on the enemy mood and your answers (Wikipedia mentions recruiting).
- **Difficulty**: four settings, changeable outside combat and cutscenes (search summary).
- **Aggro to sneak-attack**: striking first gives the party a first turn bonus (memory).

**Calendar and social life**
- **Calendar**: starts April 9, 2016 and covers one school year (Wikipedia); each day has free slots: after school and evening (memory), plus daytime on weekends (memory); some days are forced story days; deadlines for each Palace (memory).
- **Five social stats**: knowledge, guts, proficiency, kindness, charm (guide); each has 5 levels (memory); raised by activities (library, batting, movies, bathing; guide; bath bonus on Mondays and Thursdays and diner study bonus on rainy days, search summary).
- **Confidants**: 21 people to build bonds with (guide), ranked 1 to 10 (memory); each is tied to an Arcana; rank gives bonus experience to fused Personas of that Arcana (search summary), and party-member confidants unlock combat abilities (Wikipedia).
- **Requests (Mementos)**: side missions in the random dungeon (search summary).
- **Jobs and activities**: part-time work, bath house, batting cage, cinema (guide examples).
- **Money**: yen; used for shopping, ammo, items and gifts (memory).

**Fusion**
- **Voice Tool Room**: fuse two or more Personas in an execution-themed fusion (Wikipedia); four fusion modes: normal, advanced, by result, network (search summary). A fusion alarm event raises odds of rare results (search summary). Fused Personas inherit skills and stats; strength depends on confidant rank (Wikipedia).

**Dungeons**
- **Palaces**: seven in the main story (Wikipedia), each a hand-designed multi-floor place with a puzzle, an item hunt, a treasure and a boss.
- **Mementos**: an endless, randomly generated dungeon in floor sets (Wikipedia), used for requests, levelling and money.

**Saving and UI**
- Save at fixed points (Safe rooms, home and a few others, memory); a stylised phone and menus.

## 3. Themes and features

- **Modern city-and-school story**: students, a small team with a cat-like guide, a hidden world under real life.
- **Warped hearts**: each villain's mind becomes a themed dungeon (castle, museum, bank, etc.). Themes are listed as kinds only.
- **Mood**: stylised, jazz-pop music, bright red and black user interface, cut-ins.
- **Social network**: texts, phone, rumours (memory).
- **Seasons and school events**: exams, festivals, a trip, summer break (memory).
- **Optional extras**: Mementos requests, a sleepy-slot activities list, fishing and gardening style hobbies (memory for base game).
- **New game plus**: carry over some items and levels (memory).
- **Ending branches**: more than one ending (memory); no names kept.

## 4. Level layout and count

- **Story calendar**: 1 school year in a city and 7 main Palaces (Wikipedia) in order, with a required deadline for each (memory) and a final one.
- **Palace layout style**: one theme per Palace; 4-7 floors (memory); a start zone; a puzzle gate or two; a key item; one or more safe rooms; the treasure room; a boss room. Never a copy of one Palace. Our records keep style: "themed building dungeon, rooms linked by corridors, vertical shortcuts, a gating item".
- **Mementos**: ~ 9 areas of up to 10 floors each (memory), randomly generated each visit; more unlock by story.
- **Town**: a few districts (shops, school, station, shrine, etc.) as small walkable hubs plus menus for travel.
- **Run length**: 80-100 hours (memory).
- **Pacing**: day -> dungeon -> deadline -> next target; the social life is in the daily slot between.
- **Progression gates**: story dates; Palace keys; confidant ranks for abilities; Persona levels.

## 5. Everything with AI

The roster has hundreds of Shadows, ~ 21 confidants and several bosses, so it is grouped by behaviour pattern. Health/damage class: light/medium/heavy/boss as in the earlier breakdowns. All of them need turn-based combat; our only combat is real-time, so a whole turn queue is new code.

### Regular enemy patterns (Shadows)

| # | In the original (grouped) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Plain guards and soldiers | Patrol a route; notice by sight within a cone (memory); alert; in battle use physical or one element; 1 weakness each | **Capling** [`mushroom_walker`]: patrol, same weakness chain; elemental variants by tint. |
| E2 | Fire elementals | Float; fire attacks; weak to ice (memory); resist fire | **Ember wisp** [`fire_sprite`]: weak to cold. |
| E3 | Ice elementals | Float; ice attacks; weak to fire | **Frost shard** [`ice_elemental`]: weak to heat. |
| E4 | Lightning and wind creatures | Fast, low health; lightning or wind; weak to the other (memory) | **Spark mote** [`tiny_ufo`], **Gale puff** [`spore_puff`]. |
| E5 | Ghosts, wraiths | Pass through walls; curse or drain; weak to light (memory) | **Pale drift** [`ghost`], **Hushveil** [`wraith`]. |
| E6 | Beasts (dogs, cats, wolves) | Fast, physical; pack of 2-3; weak to ice or fire (memory) | **Gristle runner** [`alien_crawler`], **kiln hound** [`shadow_hound`]. |
| E7 | Large physical brutes | Slow, high health; big physical; weak to a mage element (memory) | **Mossback** [`orc_brute`], **Gate Cairn** [`stone_golem`]. |
| E8 | Armoured knights and statues | Defensive; high physical resist; weak to magic (memory) | **Hollow plate** [`haunted_armour`], **Dark knight** [`knight_enemy`]. |
| E9 | Insects and spiders | Swarm; poison or sleep ailments; weak to fire | **Sting cloud** [`wasp_swarm`], **Rafter spider** [`spider`]. |
| E10 | Slimes and blobs | Slow; ailments; weak to one element | **Bog slime** [`slime`]. |
| E11 | Plants and mushrooms | Static, ailment spores; weak to fire | **Bulb bloom** [`carnivorous_plant`], **Spore puff** [`spore_puff`]. |
| E12 | Machines and drones | Float or roll; shock; weak to lightning (memory) | **Hover mine** [`hover_mine`], **Turret** [`turret`], **Robot guard** [`robot_guard`]. |
| E13 | Demons with spells | Cast chains of spells; heal; buff allies | **Imp** [`imp`], **Gargoyle** [`gargoyle`]. |
| E14 | Mimic and trap shadows | Disguised as objects; ambush when touched | **Lurk chest** [`treasure_mimic`]. |
| E15 | Healers and buffers | Stay at back; buff or heal; die first | **Kindle wisp** [`fire_sprite`]. |
| E16 | Rare treasure shadows | Flee as soon as seen; drop money or rare items | **Glintshell** (new model: thumb-sized glittering crab). |
| E17 | Large reaper-like timers | Appears after a long time in Mementos; chases; strong | **Hourbell** [`wyrm`, retinted]: a dread beast that arrives after 5 minutes. |
| E18 | Aquatic or flying shadows | Float; wind or water; weak to lightning | **Jelly bell** [`jellyfish`], **bat** [`bat`]. |
| E19 | Humanoid thieves and soldiers | Use guns (ranged physical) and knives; take cover | **Bone archer** [`skeleton_warrior`], **Goblin** [`goblin`]. |
| E20 | Elite floor guards | Stand guard in a room; double health; one big attack | **Armoured ogre** [`armoured_ogre`]. |
| E21 | Shadow clones of party | Mirror a party member's skills (memory) | **Echo thief** [`s_ninja`]. |

### Patterns for bosses and unique foes

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| B1 | Palace ruler (7 of them): a unique large villain with minions | Multi-phase; each phase changes weakness or adds a shield; calls minions; heal or buff by a guard class; resists one element at a time; a gimmick per boss | Each boss maps to one of our big models: **Stone Warden** [`stone_golem` x2], **Span Tusker** [`boar` x4], **Glassbell** [`jellyfish` x4], **Cinder Stinger** [`scorpion` x4], **Rampart Engine** [`mech_walker`], **Brood Matron** [`spider_queen`], **Grove Wyrm** [`wyrm`]. Each uses a different phase gimmick (see section 9). |
| B2 | The last boss of the campaign | Several phases; a final phase with a revealed true form; the party is boosted by a story event | **The Hollow King** (new model: a tall hooded crowned figure of black glass) |
| B3 | Mementos bosses (requests) | One-off Shadow with a story-boss gimmick; many weaknesses | Reuse E-group models scaled up x2-3 with new colour. |
| B4 | Mementos depth boss | A great beast at the bottom of each area | **Floor Beast** [`sand_worm` x3]. |
| B5 | Rival (a fellow thief turned foe) | A human fighter with several skills | **Pursuer** [`s_hero`]: swordsman with spell skills. |
| B6 | A mid-story "reaper" chase | A strong foe appears after time in a dungeon; cannot be beaten early (memory) | See E17. |
| B7 | Final-hour rival duel | A scripted boss with his own Persona | Same as B5. |

### Friendly and social AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| N1 | Party members (allies, 8 incl. the guide) | In battle act on AI or on your direct command; use skills by affinity; join at set story times; each has a rank 10 bond that unlocks abilities (Wikipedia) | **Crew** [`h_adventurer`, `h_swordsman`, `h_mage`, `h_rookie`, `h_trainer`, `s_astro`, `h_mascot` as a small animal guide]: they follow in line, use skills. |
| N2 | Confidants (21, guide): shopkeepers, teachers, a doctor, etc. | Stand in a fixed place at fixed days; talk with choices; each has a request; some give discounts (memory) | **Townfolk** from `h_*` and `s_*` actors: `s_chef`, `s_granny`, `s_maid`, `s_worker`, `s_wizard`, `h_healer`, `h_civilian`, `h_farmer`. |
| N3 | Voice Tool Room attendants | Offer fusion and requests; always at the same place | **Cellar tailors** [`s_gent`, `s_queen`]. |
| N4 | Palace guide in the field | A talking cat-like companion who tells where to go and what to do | **Pocket guide** [`h_critter`]. |
| N5 | Shopkeepers | Sell items on a list; fixed stock by day | **Peddler** [`s_pirate`]. |
| N6 | Other players | None. | n/a |

## 6. Goals and achievements

- **Goal**: finish the year by stealing seven hearts' treasures on time, then the last conspiracy; **lose**: a missed deadline or all party members at 0 health (game over screen, retry from last save).
- **Achievement kinds** (own words):
  1. Finish each Palace; 2. defeat each boss; 3. first sneak attack; 4. first weakness chain of 4+; 5. first Hold Up; 6. first fusion; 7. first rare fusion; 8. a Persona of every Arcana; 9. every stat maxed; 10. a confidant at rank 10; 11. all confidants at rank 10; 12. all Mementos requests done; 13. the deep Mementos boss defeated; 14. 100 yen of savings goal; 15. no deadline missed; 16. all treasures stolen; 17. a perfect day (no wasted slot); 18. a new game plus; 19. each ending; 20. all items listed.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, "Persona", "Palace", "Mementos", "Voice Tool Room", "Phantom Thieves" | Our own: "Echoes", "Mind Keeps", "Underhall", "Tailor's cellar", "Night Crew" in the record. |
| All characters (main, party, confidants, rivals, villains, the cat) | Our own named characters made from `h_*` and `s_*` actors. |
| All Shadows and Personas (names, designs) and the Arcana list as exact | New creatures (section 5); our own set of "traits" instead of the tarot arcana. |
| Palace layouts, puzzles, bosses, storylines, dialogue | Our own themes from kinds (a stage, a bank-like vault, a ship) and our own text. |
| The real calendar story (dates and events) | A different school year with our own events. |
| Music, jazz vocals, UI art | Our own loops and UI. |
| Real brands, food, places, Tokyo landmarks | Fictional ones. |

Not-allowed list for a building agent: all named characters, all named Shadows/Personas, the Palace layouts and boss gimmick orders as exact, the tarot-arcana-to-confidant mapping, the story and ending set, the soundtrack, the UI art.

## 8. Match against what we already have

Base: neither. The walking sim gives a town to walk in and fixed level items; the block sandbox gives creature AI, hearts, a death rule, and the only cursor-driven screens. `WHAT_WE_HAVE` section 6 says turn-based and cursor-only play are "None outside the sandbox screens" and score low everywhere; section 2 says combat is one swing kind in first person only; section 5 has no money, prices or restock.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Third-person follow camera | `main.cpp camera` (walking sim) | 70 | Add rotate and wall push-in |
| 2 Walk, run, jump | `game.cpp _move` | 70 | Add run |
| 3 Cover and ambush | none | 0 | New cover points |
| 4 Alert meter | none | 0 | New |
| 5 Safe rooms (save, travel) | bed and home point; `save` | 40 | A record flag |
| 6 Turn-based battle system | none | 0 | A new battle state with a turn queue |
| 7 Weakness knock-down and extra turn | none | 0 | New |
| 8 Baton pass | none | 0 | New |
| 9 Hold Up and All-Out Attack | none | 0 | New |
| 10 Skills with SP cost, elements | `Mobs` data attacks; hunger as meter | 10 | Skill data and SP bar new |
| 11 Persona swap and stats | none | 0 | New |
| 12 Negotiation and recruit | taming (food feeds) | 15 | Taming exists; dialogue choices new |
| 13 Difficulty settings | record `tune.json` | 30 | Data |
| 14 Calendar with slots and deadlines | `sandbox._day` clock | 15 | Day exists; slots and calendar new |
| 15 Five social stats | `survival.cpp level` | 15 | New stats and UI |
| 16 Confidant ranks and bonuses | none | 5 | New |
| 17 Requests (side missions) | `achievements.cpp` list | 25 | Data goals |
| 18 Jobs and activities | none | 0 | New small scenes |
| 19 Money, shops | trading list swap (no money) | 15 | Prices new |
| 20 Persona fusion | `crafting.cpp` shapeless recipes | 25 | Recipes as data, with skill inheritance new |
| 21 Palaces | fixed levels (items) and level editor | 30 | Hand-built; rooms without ceilings; puzzles new |
| 22 Mementos random dungeon | `voxel.cpp` caves, worldgen | 30 | Random floors in voxels |
| 23 Menu and command UI | sandbox screens (cursor) | 35 | Screens exist; command wheel new |
| 24 Dialogue and choices | none | 0 | New dialogue box |
| 25 Save game | sandbox save | 40 | Different data |
| 26 Pause menu | `hud.cpp` | 80 | Tuning |
| 27 Main menu | `game.cpp _menu` | 80 | Data |
| 28 Music, stylised UI | `sfx.cpp` music 2 loops | 20 | Needs many loops |
| 29 New game plus | none | 0 | New |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1-E21 Shadow groups | models exist for E1-E15, E18-E20 (see section 5); behaviour: real-time `Mobs` | 25 | Models good; turn-based combat, weakness table, ailment all new; E14 `treasure_mimic` as is; E16 new model |
| E17 Timed dread beast | `Mobs` spawn rules | 15 | New timer |
| B1 Palace rulers (7) | `boss` code and dragon phases | 25 | Only `slam`/`volley`; phases and shields new |
| B2 Final boss | none | 5 | New model and phases |
| B3-B4 Mementos bosses | models scaled | 20 | Data and tint |
| B5 Rival | `Mobs` humanoid | 15 | New skills |
| N1 Party AI | pet follows, fights | 30 | Pet logic exists; skills new |
| N2 Confidants (21) | villager | 25 | Place and time schedule; dialogue new |
| N3 Cellar tailors | villager | 20 | Fusion UI new |
| N4 Pocket guide | `h_critter` | 40 | Model; text hints new |
| N5 Peddler | villager trades | 40 | Prices new |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 School-year story and calendar | none | 5 | Data and events |
| F2 Seven themed Palaces | level kit pieces | 30 | Kit exists; ceilings and interiors are lacking (`WHAT_WE_HAVE` section 4) |
| F3 Town hub | fixed level, village | 40 | Needs shops with insides |
| F4 Stylised UI | `hud.cpp` | 35 | Art new |
| F5 Treasure steal event | goal arch (LEVEL CLEAR) | 40 | A goal exists |
| F6 Auto-player | `game.cpp _bot` | 0 | Needs turns |
| F7 Streamer reactions | `stream.cpp REACTS` | 70 | Add new events |
| F8 Multiple endings | none | 0 | New |

Counts: mechanics 29 rows, AI 11 rows, features 8 rows, total 48. At 80 or more: 2 of 48 (4%) (pause menu, main menu).

## 9. To build (everything under 80)

### Code
1. **Turn-based battle state**: turn queue, weakness table, knock-down, extra turn, baton pass, Hold Up, All-Out Attack, guard, items, run (6-9, E1-E21, B1-B7, N1).
2. **Skills, SP, affinities, ailments as data** (10, E2-E13).
3. **Persona set**: swap, stats, skills, negotiation, fusion with inheritance (11, 12, 20).
4. **Calendar with slots, deadlines, five stats, confidant ranks** (14-16, N2).
5. **Dialogue and choices UI** (24, N2-N5).
6. **Money and shops** (19, N5).
7. **Dungeon features**: cover, ambush, alert meter, safe rooms, treasure steal (3, 4, 5, F5).
8. **Palaces with interiors, puzzles and gates; random Mementos floors** (21, 22, F2).
9. **Boss phases**: shield swap, minion calls, resist cycle, final transformation (B1, B2).
10. **Timer chaser** (E17), **flee-and-vanish treasure foe** (E16, `Glintshell` new).
11. **New game plus, endings** (29, F8), **auto-player that fights turns** (F6).

### Model / art
1. New models: Glintshell (E16), The Hollow King (B2).
2. Retints and scales: boss list in B1.
3. Cast of actors: from `h_*`/`s_*` parts (N1-N5).
4. Battle UI art, social stat icons, calendar page.
5. Town shop interiors, school, station.
6. Music: many loops (28).
picture wanted: one battle screen in our PS1 style showing the command wheel, for UI layout.

## 10. Not verified

- **Looked up**: Wikipedia (dates, one school year starting April 9, 2016; 7 Palaces in the main story; Mementos random; confidants, fusion in the cellar room, weakness knock-down, Hold Up, All-Out Attack, recruiting a Shadow); web-search summaries from three guide sites (five social stats, 21 confidants, fusion modes, bonus experience by Arcana, four difficulty settings, baton pass, cover and ambush, bath and diner bonuses).
- **Not readable**: the main fan wikis; one guide page without the numbers asked.
- **Still from memory**: stat levels 5, confidant ranks 10, party size 4 and number of allies, alert meter, free slot count per day, Mementos area and floor counts, run length, treasure-room rules, elemental weakness pairings per type, skill costs, new game plus, ending count, reaper-like chaser timing, each boss gimmick order.
- **Edition**: base game; Royal's extra Palace, semester and extras left out.
- **Project**: scores from WHAT_WE_HAVE only; no code opened. The match is poor because the project has no turn-based play and no dialogue.
- **Owner decision**: the weakness-chain combat is the original's trademark: kept the mechanics, changed names and looks.
