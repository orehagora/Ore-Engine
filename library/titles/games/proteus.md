# Breakdown: Proteus (2013, PC/Mac, later PS3 and Vita; single player, first-person exploration)

Facts came from the Wikipedia article (gameplay, seasons, day and night, music, ending, release) and search summaries of two reviews and an essay (island generation, no win condition, wildlife sparse in later seasons). A PC Gamer page and a wiki mirror were refused or empty. Fandom, StrategyWiki and tcrf were not read.
Numbers marked "(memory)" could not be found. Our side comes from `library/titles/WHAT_WE_HAVE.md` only.

## 1. Core idea

A quiet walk on a small, randomly made island, seen in first person with flat sprite plants and animals in a soft 3D landscape. There is no goal, no text and no danger. Every object and animal carries a short musical voice, and the music you hear is the sum of what is near you and where you stand, so walking is composing. At night you can step into a marked place to move to the next season; after winter the game ends. Cannot be removed: first-person wandering, music that is built live from nearby things, a different island every new game, the four seasons, and the absence of any fail state.

## 2. Mechanics

### Camera and movement
| # | Mechanic | How it works |
|---|---|---|
| M1 | First-person view | Eye at walking height; mouse look (Wikipedia: first person). |
| M2 | Walking | Slow ground walk, no sprint, no jump needed (memory); the player cannot die or be hurt. |
| M3 | Swimming or wading | Water edges stop or slow you; a few reviews note you can enter shallow water (memory). |
| M4 | Look at the sky (new mechanic) | Stars and weather are seen by tilting up; moves with time (search summary: stars wink). |
| M5 | Hold a key to close the eyes and end (new mechanic) | Holding the escape key long enough closes the character's eyes and ends the session (search summary). |

### World rules
| # | Mechanic | How it works |
|---|---|---|
| M6 | Procedural island (procedural world) | Each new game builds a new island: hills, trees, buildings, animals (Wikipedia); the Vita edition can use the real date and place as the seed (Wikipedia). |
| M7 | Four seasons | Spring, summer, autumn, winter; the landscape's colours and trees change (Wikipedia). |
| M8 | Season advance by night ritual (seasons) | At night, entering a marked area moves time to the next season (Wikipedia). |
| M9 | Day and night | Day passes into night on a clock; night is needed to change seasons (Wikipedia, search summary). |
| M10 | Weather | Rain, snow and fog by season (Wikipedia mention of changing weather; kinds from memory). |
| M11 | Plants and trees (new mechanic) | Flat sprites of trees, flowers and grass; trees lose leaves in autumn (Wikipedia). |
| M12 | Buildings and standing structures | A few small houses, towers and shrines (memory). |
| M13 | Ending after winter (new mechanic) | The game finishes when winter ends (Wikipedia). |

### Creatures and objects
| # | Mechanic | How it works |
|---|---|---|
| M14 | Animals that run from you (harmless wildlife) | Frogs, rabbits and similar run when you come near (Wikipedia). |
| M15 | Animals that do not react (harmless wildlife) | Birds, chickens, owls and others sit or flit about (memory). |
| M16 | Night spirits (new mechanic) | Strange glowing figures at night (memory). |

### Sound and music
| # | Mechanic | How it works |
|---|---|---|
| M17 | Object music signature (new mechanic) | Each kind of object and animal has its own tune or note (Wikipedia). |
| M18 | Distance layering (new mechanic) | The nearer you are the louder and richer the music; far away it thins (Wikipedia). |
| M19 | Place-dependent music (new mechanic) | Silence on a hilltop, denser on the way down (Wikipedia). |
| M20 | Season-dependent music (new mechanic) | Each season changes the key and palette; most seasons have no drums (Wikipedia). |
| M21 | Time-of-day music (new mechanic) | Night uses different voices (memory). |
| M22 | Ambient sound (music and ambience) | Wind and water (memory). |

### Saving and interface
| # | Mechanic | How it works |
|---|---|---|
| M23 | Postcards (photo mode) | A key saves a screenshot with the island seed so it can be revisited (Wikipedia: "save a postcard"). |
| M24 | Menu (new mechanic) | A small start menu, no HUD (memory). |
| M25 | Pixel-sprite look (new mechanic) | Flat 2D sprites in a 3D world, low resolution (Wikipedia). |

## 3. Themes and features

- Calm, abstract, nature; no people; no text.
- Replayability by new islands and by trying different routes for different music.
- Four seasons as the only structure.
- Audio-first design, an award for audio in 2011 (Wikipedia).

## 4. Level layout and count

- One island per game; each new game makes another (Wikipedia). Size: not found (memory: about 1 km across).
- Island rules (style, not copy): hills and a lake, patches of forest, a few structures, a coast; the player starts at the shore.
- Four time periods (the seasons); a full run is about 1 hour (memory; reviewers called it short).
- Progression gate: a night-time spot per season that advances time (Wikipedia).

**Units in play order** (the original's own units are its four seasons on one island; sources in section 10):

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Spring on the island, starting at sea and walking onto the shore, then forest, hills and a lake | the whole island, about 1 km across (memory) | about 10-15 minutes (memory; a full run is 30-60 minutes by reviews) | walking, creatures that sing and run, day into night (about 5 minutes each by a search summary), the first night gathering spot |
| 2 | Summer on the same island | the same island | about 10-15 minutes (memory) | denser plants and animals, warm colours, new voices, a summer storm (memory) |
| 3 | Autumn on the same island | the same island | about 10-15 minutes (memory) | falling leaves, fewer animals, sparser music, rain (memory) |
| 4 | Winter on the same island | the same island | about 5-10 minutes (memory) | snow, little life, near silence, the ending as the view lifts away (memory) |

**Unit 1 for our build**: the first season, spring on a generated island about 1 km across, starting at the shore, walking and singing creatures to the first night gathering spot, about 10-15 minutes.

## 5. Everything with AI

There are no enemies. Animals and spirits are ambience. Each is a short state machine: stand, wander, run when the player is near, give a sound. Replacements keep the behaviours and look new.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Hopping animals (frog kind) | Sit; hop away at 3-5 m (memory); a note plays on each hop. | `snow_slider` retinted, or `slime`. |
| E2 | Rabbit-like runners | Run in a line when the player nears 8 m (memory). | `goat` retinted small. |
| E3 | Birds | Perch or flap on a loop; note when the player is near. | `bird`. |
| E4 | Night flyers (owl kind) | Appear only at night, hover at a tree; a low note. | `bat`. |
| E5 | Ground fowl | Wander within 1.5 m of a spot; peck; ignore the player. | `woolly` small. |
| E6 | Large grazers | Stand; look up at the player; slow walk away. | `boar`. |
| E7 | Insects, small swarms | Circle a flower; glow at night. | `wasp_swarm` (soft tint). |
| E8 | Night spirits | Float up from a spot, follow the player at 6 m, vanish at dawn. | `ghost` retinted. |
| E9 | Season spirit at the ritual spot | Stands still at the marked place; glows when it is night. | `fire_sprite`. |
| E10 | Fish | Jump from a lake with a note. | `fish`. |

Behaviour patterns: 10; no enemy kinds; counts per island not found (memory).

## 6. Goals and achievements

- **Goal**: walk the island through all four seasons; self-set goals: hear every animal, find every structure, find the night ritual spot in each season.
- **Win**: none; the game ends after winter.
- **Lose**: none; the player cannot be hurt.

**Unit 1 must-complete** (each one a check can tell is done):
- walk from the shore start to at least 300 m inland;
- come within 5 m of 3 different animal kinds so their voices play;
- stay until the clock reaches night;
- walk into the night gathering spot so the season moves to summer.

Achievement kinds (ours, for fun): 1. start; 2. see all four seasons; 3. find the ritual spot; 4. stand on the tallest hill at night; 5. hear the quietest place; 6. approach 5 animals in a minute; 7. take 5 postcards; 8. visit every structure; 9. find the lake; 10. see the first snow; 11. see autumn colour; 12. see a night spirit; 13. see the stars from the highest point; 14. walk 1 km without stopping; 15. reach a new island seed.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, name and logos | Our own title from the prompt. |
| Its specific tunes, notes and sound design | Our own music set, one voice per object in sound ids from our library. |
| Its specific sprite art (animals and plants drawn in its pixel style) | Our PS1-style models and billboard sprites from WHAT_WE_HAVE. |
| Island layouts and seeds | Our `world` record and seed; layouts generated by our own rules. |
| The exact ritual and ending sequence | Our own: a glowing stone at dusk; an end card after winter. |

Not-allowed list for the building agent: copying the sprite sheets, any of its tunes, or any of its generated islands.

## 8. Match against what we already have

Base: the walking sim is nearly this game: an endless smooth world from a seed, props on a jittered grid, biomes by temperature and moisture, creatures that wander, walk and look (WHAT_WE_HAVE 0, 4). It is third person by default; first person exists in the sandbox only for the hand. (30 Nov 2026: the world clock, seasons, weather and swimming now run in the walking sim; rows rescored.)

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person view | `game.cpp look`, eye 1.6 m | 85 | Set the record to first person |
| M2 Walking | speed 4 m/s walk | 90 | Slow the mover in the record |
| M3 Wading | swimming_deep_water (wade x0.8 in the endless world's lakes) | 80 | Data |
| M4 Look at sky | pitch clamp 80 degrees | 55 | Needs a sky with stars |
| M5 Hold to end | pause menu | 60 | Add hold-to-quit |
| M6 Procedural island | endless chunks from a seed | 75 | Make it a bounded island |
| M7 Four seasons | world clock `seasons` (named, weather weights) | 60 | Palette and prop swaps new |
| M8 Night ritual advance | world clock plus a trigger rule | 45 | A trigger action that moves the season new |
| M9 Day and night | world clock (walking sim sky, ambient and sun fade) | 85 | `day_s` data |
| M10 Weather | clock `weather` states (sky, dim, fog; looks only) | 55 | Rain and snow particles new |
| M11 Plants, trees | props on grid, `tree_*` models | 80 | Sprites optional |
| M12 Structures | notables | 70 | Data |
| M13 End after winter | goal; clock `season` event | 70 | Win on the season event |
| M14 Run-from animals | creatures only wander in walking sim | 45 | Add a flee rule |
| M15 Idle animals | wander | 80 | Data |
| M16 Night spirits | night spawn in sandbox | 35 | Move to walking sim |
| M17 Object music | none, two music loops | 5 | A new mixing system |
| M18 Distance layering | no positional audio | 5 | Per-object volume |
| M19 Place music | none | 5 | |
| M20 Season music | none | 5 | |
| M21 Time-of-day music | none | 5 | |
| M22 Ambient | ambience garden/room/dungeon | 70 | Data |
| M23 Postcards | `photo-mode` (extras_k: holds the player, hides the HUD) | 40 | Save the picture with the seed new |
| M24 Menu | menu present | 90 | |
| M25 Sprite look | PS1 renderer, no billboards | 40 | Billboard plants |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Hoppers | `slime` blob hop | 50 | Walking sim wander plus flee |
| E2 Runners | `goat` | 45 | |
| E3 Birds | `bird` static | 45 | |
| E4 Night flyers | `bat` | 35 | |
| E5 Fowl | `woolly` wander | 70 | |
| E6 Grazers | `boar` | 60 | |
| E7 Insect swarms | `wasp_swarm` | 55 | |
| E8 Night spirits | `ghost` | 40 | |
| E9 Ritual spirit | `fire_sprite` | 45 | |
| E10 Fish | `fish` | 40 | |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One island per game | world seed | 65 | |
| F2 Four time periods | world clock seasons | 60 | Season swaps new |
| F3 No fail state | walking sim has none | 95 | |
| F4 No HUD | one text label | 95 | |
| F5 Short run | level | 70 | |

Counts: mechanics 25, AI 10, features 5 = 40 rows. Rows at 80 or more: 9 of 40 (23%): M1, M2, M3, M9, M11, M15, M24, F3, F4 (F4 and F3 at 95; M1 85; M2 90; M3 80; M9 85; M11 80; M15 80; M24 90).

## 9. To build (everything under 80)

Code: 1. Music from nearby objects, per-object voice with distance volume, place and season layers (M17-M21: five rows at 5). 2. Season system on the world clock: palette and prop swaps, the night ritual, weather particles (M7 60, M8 45, M10 55, F2 60). 3. Flee rule for animals and night creatures in the walking sim (M14, M16, E1-E4). 4. Island bounds and coast (M6). 5. Weather particles (M10 55; shared with item 2). 6. Billboard sprites (M25). 7. Postcards (M23).
Model / art: sprite look for plants; a soft palette per season.
picture wanted: four colour palettes for the four seasons of one island.

## 10. Not verified

- Looked up: Wikipedia (first person, procedural islands, four seasons, night advance, music layering, ending, 2013 release, Vita date-based seed, audio award); search summaries (no win condition, hold-to-close-eyes ending, sparse wildlife).
- Still from memory: island size, animal kinds and behaviour, buildings, weather kinds, run time, wading, spirits, ambient sounds, menu.
- Flag for owner: none; the game has no trademark characters. Scores from WHAT_WE_HAVE only.
- 30 Nov 2026 deepen pass: one web search (review summaries: New Game Network, Press Start, GameSpot, TV Tropes, RAWG): a full run is 30-60 minutes, day and night about 5 minutes each. Added the season table, unit 1 line and must-complete list, Goal/Win/Lose lines, catalogue words on section 2 names. New (memory): minutes per season, the island size, what each season adds (storm, rain, the ending's lift). Rescored against WHAT_WE_HAVE (world clock, seasons, weather, swimming, photo mode): M3 20 -> 80, M7 10 -> 60, M8 30 -> 45, M9 40 -> 85, M10 0 -> 55, M13 60 -> 70, M23 5 -> 40, F2 15 -> 60; share at 80+ 17% -> 23%.
