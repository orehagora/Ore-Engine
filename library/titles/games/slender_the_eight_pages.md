# Breakdown: Slender: The Eight Pages (2012, the single-player original; no multiplayer exists)

Facts from Wikipedia (release, developer, engine, goal, loss rule, flashlight, stamina) and web-search summaries of the game's own readme and version notes (controls, stamina cost, fog by page count) and of reviews. Numbers I could not confirm are marked "(memory)". Our side is from `library/titles/WHAT_WE_HAVE.md`. Edition covered: the 2012 free game, versions 0.9.x to 1.0 (the version notes are quoted by version in section 10). Not covered: the later paid sequel, other "slender" fan games, the daylight extra beyond one line.

## 1. Core idea

You walk alone through a dark forest at night with a torch, looking for eight sheets of paper pinned to landmarks. Something tall stalks you. Every sheet you take makes it appear more often and nearer, and the only defence is to keep your eyes off it and run: staring at it for too long ends the game. Fear comes from sound, static and not knowing when it will be there. It stops being this game if you take away the helplessness (no weapon, no map), the "do not look" rule, or the rising pressure per page.

## 2. Mechanics

Numbers are the original's as checked in section 10; ours can differ.

| # | Mechanic | How it works |
|---|---|---|
| M1 | First-person view | Eye at head height, mouse look; no body shown; a hand is not drawn (memory). |
| M2 | Walking | WASD walk, slow; no crouch and no jump (memory). |
| M3 | Sprint | Left Shift (readme); faster; costs stamina; starting a sprint at once drops 5% of the stamina (v0.9.7 notes). |
| M4 | Stamina | One meter that drains when running and refills when walking; when empty the character is out of breath and gasps (memory); no bar is shown on screen (memory). |
| M5 | Sprint speed rises with pages | A later version raised jogging speed little by little as pages are collected (version notes). |
| M6 | Flashlight | Right mouse button toggles it (readme); a cone of light in the dark; it is the player's only item; Wikipedia says its battery is limited, other sources say the light flickers and dims (memory). |
| M7 | Flashlight interference | When the monster is close the light flickers and dies (memory). |
| M8 | Collecting pages | Face a page, press the use key (left mouse button (memory)); eight in all (verified); a short paper sound; the counter shows at once (memory). |
| M9 | Random page placement | Eight pages are placed on eight of a larger fixed set of places at the start of each run (memory); the map is the same, the pages differ. |
| M10 | Win | Take all eight; the game ends on a closing scene, and later versions unlock a daylight mode (Wikipedia: extras). |
| M11 | Loss by looking | If the player views the monster for too long the game ends on its face through static (verified). |
| M12 | Static | Image noise, a buzz and a camera glitch build when the monster is in view or close (verified: signals approach, TV-static look); the closer or longer, the stronger. |
| M13 | Escalation by pages | More pages means the monster shows up more often and gives less time (verified); fog starts almost absent and thickens with each page (v0.9.6 notes). |
| M14 | Randomness | The developer added chance to the monster's appearances so the game is not scripted (verified, sources quoted). |
| M15 | Dark map and fog | One night forest; short view distance; thick fog in later pages; no day. |
| M16 | Landmarks | Eight kinds of place inside the forest (a shed, a bridge, a truck, rock cuts, a latrine, fences and so on) used to find pages (memory; the exact list is level content and is not recorded). |
| M17 | No weapon, no map, no health | The player cannot fight or heal; death is instant on the loss rule; no compass (memory). |
| M18 | Soundscape | Wind, night insects, footsteps on grass, a low drone that rises near the monster, a sting when it appears, breathing when winded (memory). |
| M19 | Page sound and music | A cue for each page, a deeper tone from the third page (memory). |
| M20 | Fall boundary | Fences and a cliff-like edge hold the player in; walking toward the edge does nothing (memory). |
| M21 | Sight check | The monster counts as "seen" when it is within the view cone and not blocked by trees (memory). |
| M22 | Monster spawn rule | He appears at a distance from the player (a few dozen metres (memory)), usually where the player is facing away or on the side, and is gone when you look away (memory). |
| M23 | Monster stalking move | He closes in while unseen and stands still when looked at (memory). |
| M24 | Menu and settings | Title, start, quit, resolution; no save; every run starts anew (memory). |
| M25 | No save, no checkpoints | A death returns to the title; short runs of 10-20 minutes (memory). |
| M26 | Page visual | A sheet with a crude drawing, pinned flat to a tree or wall (memory); the drawings are the original's art. |

## 3. Themes and features

- Lonely night, fog, the sound of your own feet; no light but the torch.
- A figure that is never fought and rarely seen long.
- Found-paper horror: pages as the only goal, with crude drawings.
- A minimal single-map game made by one person in Unity (Wikipedia: Mark J. Hadley, Unity, May 2012 start).
- Extras after a win (a daylight mode) (Wikipedia).

## 4. Level layout and count

- One map: a dense forest cut by a fence line, a few built places and a road; paths wind between landmarks. Count: 1 map, 8 pages, 8 distinct landmark kinds as the page places (memory).
- Size: the whole map is walked end to end in about 3-5 minutes (memory).
- Progression order: free; there is no gate. Pages can be taken in any order; the monster's pressure follows the count, not the place.
- Run length: 5-20 minutes.
- The original's specific layout is not recorded. Our map: an invented orchard-and-quarry night wood with 12 pins to choose 8 from.

## 5. Everything with AI

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The tall stalker (one only) | Spawns out of sight at a distance, closes while unseen, stays still when looked at (memory); looking at it for a few seconds builds static and then kills (verified: "too long"); more often and nearer with every page (verified); random timing (verified); near the end he is on you almost always (memory); no attack animation, the end is instant; he can pass through trees (memory). | **Stilt heron** (new model): a tall thin bird-like grey figure on two stilt legs with a smooth blank mask head, an invented shape; keep every rule. |
| E2 | Ambient fear sounds | Triggered by page count and distance, not creatures. | Sound only. |

A single AI thing is the whole game, so the 12-pattern floor does not apply: patterns are spawn out of sight, freeze when watched, static meter on look, escalating frequency per page.

## 6. Goals and achievements

- Goal: take all eight pages and survive. Lose: stare too long at the monster, or be caught when he is next to you.
- 15-20 achievement kinds (our words): first page; three pages; half the pages; all pages; win without sprinting; win with the light off for half the run; a page taken within 10 seconds of a sighting; survive a sighting by turning away; look at the stalker for the longest safe time; take a page while winded; first death; ten runs; win under 10 minutes; see him close without dying; take a page in fog; reach the exit by dawn mode; all landmark pages in one run; a run with no light; a perfect no-static run.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The monster: a tall faceless man in a suit with tentacles (a well-known internet character); its name | `stilt heron`, the new model of E1 |
| The game's name | Our title |
| The forest map, its landmarks and exact page places | Our invented wood; counts only |
| The pages' drawings and the page text | New crude drawings made by us |
| The title screen, static look and music; the sound set | Our own static overlay and drone; our two loops |
| Control layout (flashlight on right button) | May stay (generic) |

Not-allowed list: no tall suited faceless figure, no tentacle backpack, no copy of the map or its landmark set, no copy of the page art, no original music or stings.

## 8. Match against what we already have

**Read first:** the base is the **walking sim** (first person is available in both bases; pickups, a goal and a fog renderer exist), but its creatures only wander. The creature code that could act as the stalker is in the **block sandbox** (`creatures.cpp`: the owner's `tallerman` teleports away when looked at; a "far" teleport hunts you; the 0.3 s look test is a dozen lines). Plan: run the game as a walking-sim record with a new stalker rule. Scores below assume the walking sim unless said.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First-person view | `game.cpp look`, eye 1.6 m, pitch clamp | 90 | Works; `fp` for walking sim exists |
| M2 Walking | walking-sim mover 4 m/s | 85 | Lower to about 2.5 m/s in tune |
| M3 Sprint | none (`sprint` not done) | 10 | Speed multiplier plus meter |
| M4 Stamina | `survival.cpp tire()` meter (sandbox) | 30 | Same pattern, in walking sim |
| M5 Speed rises with pages | none | 10 | Tune with a counter |
| M6 Flashlight | omni light (sandbox torches, range 8) | 35 | A light that follows the view; walking sim has no held light |
| M7 Flashlight interference | none | 5 | A flicker timer by monster distance |
| M8 Collect pages | walking-sim pickups | 85 | Pickup model `scroll`; one counter label |
| M9 Random placement | `worldgen.cpp` notables on a seed | 50 | Pick 8 of 12 pins at start |
| M10 Win | `game.cpp goal` LEVEL CLEAR | 70 | Goal reached when count is 8 |
| M11 Loss by looking | `Mobs` `looked_at` 0.3 s (sandbox) | 35 | Longer look timer and an end screen |
| M12 Static | no post effects; 2D rectangles drawn over the picture | 25 | Noise bars on the 2D layer plus a buzz |
| M13 Escalation by pages | none | 10 | Page count drives spawn rate and fog |
| M14 Randomness | spawning uses random picks | 40 | Randomised delays |
| M15 Dark map and fog | PS1 fog and sky colour, ambient | 85 | Set to dark, tune |
| M16 Landmarks | props: `barn`, `well`, `cargo_container`, `watchtower`, `log_cabin`, `tent` | 80 | Place as landmarks |
| M17 No weapon, map, health | walking sim has none | 95 | Nothing to add |
| M18 Soundscape | `ambience`, 54 sounds, two loops | 55 | Add wind, insects, a drone tied to distance |
| M19 Page sound and music | `pickup` sounds | 60 | Reuse |
| M20 Edge boundary | fall out of world reset | 60 | Fences as `fence_segment` |
| M21 Sight check | `_reach` clear line | 40 | Needs a view-cone test with the player's camera |
| M22 Spawn rule | `_try_spawn` places kinds 16-32 m away | 55 | Spawn behind the view at a distance |
| M23 Stalking move | `_think` walk at the player | 50 | Add freeze-when-seen |
| M24 Menu and settings | `hud.cpp _menu` | 85 | Title only |
| M25 No save | NEW GAME with no CONTINUE in walking sim | 80 | Nothing to add |
| M26 Page visual | `scroll` model | 70 | New art |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Stalker | `tallerman` (look-triggered teleport, 'far' hunt) in the sandbox only; walking-sim creatures only wander | 45 | A new rule: freeze when seen, spawn rate by page count, static meter; model new |
| E2 Fear sounds | ambience, sfx | 60 | Drone by distance |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One night map | endless smooth world or a fixed level | 75 | Fixed level with the record `items`; trees and props exist |
| F2 Eight pins with random picks | gates every `gate_every` m and notables | 55 | Reuse the notable picker |
| F3 Extras after win | achievements | 80 | A day-mode flag |
| F4 Short run | `LEVEL CLEAR` | 85 | Nothing |

Counts: mechanics 26 (80+: M1, M2, M8, M15, M16, M17, M24, M25 = 8), AI 2 (80+: 0), features 4 (80+: F3, F4 = 2). Total 32 rows; 10 at 80 or more: 31%.

## 9. To build (everything under 80)

Code:
1. The stalker rule: spawn out of the view cone, freeze when seen, a look timer that builds static and ends the run, more often per page, random delay (lifts E1, M11, M13, M14, M21-M23).
2. Stamina and sprint with the on-start cost and the page-count speed rise (lifts M3-M5).
3. A held light with a flicker when the stalker is near (lifts M6, M7).
4. The static overlay and a rising buzz on the 2D layer (lifts M12, E2, M18).
5. Page placement from a pool and a page counter (lifts M9, F2).
6. View-cone and line-of-sight test from the camera (lifts M21).

Model / art:
- The stilt heron (new model) with a spawn and idle pose.
- Crude hand-drawn page textures, eight to twelve.
- `picture wanted: a night wood path in fog with a lone torch cone, for the style target`.

## 10. Not verified

- Looked up: Wikipedia (page counts, flashlight, stamina, static, loss and win, release 26 June 2012, Unity, one-person developer); web-search summaries of the game's readme and version notes (controls, 5% sprint cost, fog and speed by page count, randomness quote), reviews and an article on its design.
- From memory (marked): page-taking key, battery or dim rule of the flashlight (Wikipedia says limited), spawn distance, freeze behaviour, flicker, sound set, map walk time, landmark kinds, stamina bar hidden, no jump.
- Sites that refused automated reads (a developer analysis and fan wikis) were skipped; the Cutting Room Floor was not read.
- Our side: WHAT_WE_HAVE only; no code opened. The `tallerman` look rule is the owner's copy of a well-known block-game monster and was used only as a pointer to code, not as a replacement.
- For the owner: the "freeze when watched" rule is the trademark of the original's monster. It is kept as mechanics with a new look and name; please decide if that is too close.
