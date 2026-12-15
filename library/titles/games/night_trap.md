# Breakdown: Night Trap (1992 Sega CD original; single player; the camera-switching and trap-timing system only)

Looked up: Wikipedia (release dates and versions, eight camera locations, color-code lock, six codes, sensor bar,
counters, do-not-trap rule, endings vary, anniversary edition extras), a web-search summary of Sega Retro, Giant Bomb and
review sites (eight areas, light bar green to red, perfect result needs 95 captures plus the household, with a conflicting
review saying not all are needed). Sega Retro, Hardcore Gaming 101 and the manual PDF would not give readable text.
Anything not found is marked "(memory)". This file covers mechanics only: no footage, story, character or scene.
Our side comes from `WHAT_WE_HAVE.md`.

## 1. Core idea

You sit in a control room watching live camera feeds of a house. Intruders move through rooms on a hidden clock
while other people (to be protected) act in the same rooms. You switch cameras to see where things happen, learn the
current trap code by listening, set it, and fire a room's trap exactly when a sensor shows an intruder in the trap's
zone, never when someone friendly is. The game is split attention on a timer: every camera is playing at once. Remove
the camera switching, the code-and-sensor trap window, or the "do not trap the wrong person" rule and it stops being
this game.

## 2. Mechanics

1. **Fixed control-room screen**: one picture of a live feed, a map and a few meters; you never move a body (Wikipedia: control panel of surveillance footage).
2. **Eight camera feeds**: eight places (entry, living room, kitchen, bedroom, bathroom, two hallways, outside drive) each with its own feed (Wikipedia, search summary).
3. **Camera selection by map**: a map shows which rooms link to which; choose a room to see it (Wikipedia: a map shows how the rooms connect).
4. **All feeds run at once**: scenes in every room play on one shared clock; switching never pauses or rewinds them (reviews: real-time).
5. **Event schedule**: a fixed timetable says which room has what happening when; learning it by replay is the long-term skill (memory).
6. **One trap per trap-room**: some rooms hold a trap in the floor, wall or fitting (count and which rooms (memory)).
7. **Trigger button**: one press fires the trap of the room on screen.
8. **Sensor bar**: a bar changes from green to red when a person is in the trap's reach (search summary; Wikipedia: moves into a red zone when someone is in range).
9. **Capture window**: firing while the bar is red catches the person; firing outside the red zone fails and disables the trap briefly (Wikipedia). Disable time (memory: a few seconds).
10. **Color-code lock**: a trap works only if the code you set matches the code the house currently uses (Wikipedia: traps fire only when the access code is correct).
11. **Six codes**: there are six possible codes (Wikipedia).
12. **Learning the code by overhearing**: the current code is spoken or shown in scenes, so you must watch the right feed at the right time (Wikipedia: you learn by eavesdropping).
13. **Code change rule**: the code can be changed only when the speaker has left the room (Wikipedia: you must wait until the speaker leaves).
14. **Code cycling**: characters in the story change the house code every so often, forcing a re-learn (forum summary; only one source).
15. **Intruder entry**: intruders enter through set entry points (doors, windows, a duct, the drive) at set times (memory).
16. **Intruder routes**: each intruder walks a set route through rooms toward a target person or the house's weak spots (memory).
17. **Capture mechanic**: a captured intruder is removed from play with a short animation; the capture counter goes up (Wikipedia: counters track entered and captured).
18. **Entered counter**: counts every intruder who got in; it is shown beside the captured count (Wikipedia).
19. **Do-not-trap rule**: trapping an undercover agent, other agents, the house guests or the household costs you (Wikipedia: avoid trapping the agent, other agents and the guests); penalty (memory: a lost clue or a worse ending, not points).
20. **Misses have consequences**: intruders left alone reach their target and a protected person is harmed or taken, changing later scenes (reviews: endings vary by whom you save).
21. **Branching outcome**: the ending and some events depend on which people you save (Wikipedia).
22. **Perfect result**: a perfect run needs all 95 intruders caught and the household saved (Sega Retro via search); a review says not all 95 are needed to finish.
23. **Clue scenes**: an agent character gives hints and codes through conversation if you are watching the right room (Wikipedia: an undercover agent provides clues).
24. **Intro and tutorial**: a first-time briefing explains the controls (memory).
25. **No score**: no point score; results are the counters (search found no scoring system).
26. **Win and lose**: ends when the timeline runs out; the result is the ending reached (Wikipedia gave no explicit win/lose; memory).
27. **Survivor mode (anniversary edition)**: intruders placed randomly in rooms instead of by script (Wikipedia, 2017 edition only; out of scope for 1992).
28. **Video playback**: scenes are filmed video clips (Wikipedia: live footage). In our adaptation scenes are scripted 3D rooms instead.
29. **Sound cues**: a sting when something enters a room and when a trap fires (memory).
30. **Pause and options**: pause the clock; sound volume (memory).

## 3. Themes and features

- Surveillance thriller in a single large house; B-movie tone, night setting.
- Mood: threat from the unseen; humour is campy (memory). Our reading: a haunted-mansion or sci-fi lab keeper game with comic ghosts.
- Features: one session lasts about 30 to 45 minutes (memory); replay is the main loop; later editions add extras (Wikipedia: deleted scenes, commentary, theatre mode; not our scope).
- Controversy and a pulled release in 1994 (Wikipedia: pulled from sale in January 1994); our version needs no violent framing: intruders are caught by a harmless net trap and carried off.

## 4. Level layout and count

- **One location**: a single house plus a driveway, eight camera places, connected by a room map (counts from Wikipedia). Not copied: the room arrangement.
- **One continuous timeline** of about one night; no levels; no save needed (memory).
- **Pacing**: quiet waits, then several rooms active at once; the player is always behind (memory).
- **Progression**: a first run teaches the codes; later runs aim at a perfect result; no unlock gates.
- **Run length**: about 30 to 45 minutes (memory).
- Our map: eight rooms in a new floor plan, same connection kinds (hall links rooms, one outdoor camera).

## 5. Everything with AI

Intruder behaviour is scripted, not reactive. We keep that: each is a timed path with set events.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | Standard intruder (the vampiric kind; 95 in a full run) | Appears at an entry point on a set time; follows a set route room to room; can be caught only while in a trap's red zone with the right code; if missed it reaches its target | `ghost` (hooded sheet, flyer motion); trap catches it in a net |
| E2 | Pair or group intruders | Two or more enter together; one trap fires only if the sensor shows the zone is occupied; catching one per press | `imp` x2 or `goblin` x3 (small hunched, humanoid) |
| E3 | Stalker of a protected person | Walks straight to its target person in a room and acts at a set time | `wraith` (tall hooded floater) |
| E4 | Door or window breaker | Enters from outside through a set entry and crosses the hall | `goblin` |
| E5 | Intruder at the end of the timeline (a boss-like moment, memory) | Appears alone at a set time with no code change needed | `armoured_ogre` (huge fat giant) |
| F1 | Undercover agent (protected, gives clues) | Walks a route; never trap; speaks the code | `s_agent`-like body `h_agent` (new role name "inspector") |
| F2 | House guests (protected group) | Move room to room, talk, sleep; never trap; can be targeted by intruders | `s_cosy`, `s_granny`, `s_hero`, `s_pupil` as bodies |
| F3 | Household members | Same; also talk and change the code | `h_civilian`, `h_farmer` |
| F4 | Other agents | Wander and report; never trap | `s_worker`, `h_soldier` |

Behaviour patterns seen across them (Wikipedia gives no more): 1 walk-in alone; 2 walk-in group; 3 stalk target; 4 enter by
window; 5 hide until a set time (memory); 6 carry off a victim; 7 flee when caught.

## 6. Goals and achievements

- **Goal**: catch the intruders, save the people, learn the codes, reach the best ending.
- **Win**: finish with the household saved; best with every intruder caught.
- **Lose**: the people are harmed or lost before the timeline ends.
- **Achievement kinds**:
  1. Catch your first intruder.
  2. Catch ten in one run.
  3. Catch twenty-five in one run.
  4. Catch every intruder in a run.
  5. Never press the trap outside the red zone.
  6. Learn all six codes in one run.
  7. Change the code in time to catch someone.
  8. Catch two intruders in the same minute.
  9. Spot an entry before it happens.
  10. Save a protected person from a stalker.
  11. Reach each ending.
  12. Finish with no friendly person trapped.
  13. Finish a run with no failed trap press.
  14. Catch an intruder at each of the eight cameras.
  15. Win in survivor mode (our own extra).
  16. Finish a run in the fastest time.
  17. Replay a run and reach a different ending.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title, the intruder name, the vampire theme | Our own title; ghost-and-lab theme |
| Footage, actors, cast names and roles | Our own 3D scenes and our people bodies (WHAT_WE_HAVE people list) |
| Story, scene order, dialogue and code announcements | Our own script and codes |
| The house floor plan and trap placements | A new plan with the same kinds and counts |
| Sound effects, music | Our own, from `sounds.json` |
| The color names used for the code | Our own color or symbol set (six values) |
| The rating-controversy framing | Not used |

Not-allowed list for a building agent: the footage, cast and roles, scene scripts, house plan, scene-to-code timeline,
and any name from the original.

## 8. Match against what we already have

Base: none. Our walking sim has one body, no timeline, no cameras to switch, no HUD but one text label. The sandbox
has a HUD with bars. A camera-switching trap game is new: a fixed scripted scene with a UI layer.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Fixed control-room screen | `cam.offset` fixed camera | 50 | Camera exists; no body needed |
| 2 Eight camera feeds | `cam.offset` per record | 30 | Camera exists; switching missing |
| 3 Camera selection by map | none | 15 | 2D map UI new |
| 4 All feeds run at once | none | 10 | World runs; multi-camera view new |
| 5 Event schedule | achievements events | 15 | Timeline new |
| 6 Trap per room | `spike_trap` prop, `pressure_plate` | 25 | Props exist; behaviour new |
| 7 Trigger button | key input | 50 | Input exists |
| 8 Sensor bar | sandbox HUD bars | 35 | Bar draw exists; zone test new |
| 9 Capture window | area attack shape | 30 | Data attack radius idea |
| 10 Color-code lock | none | 5 | New |
| 11 Six codes | none | 5 | Data |
| 12 Learning by overhearing | HUD text label | 10 | Dialogue text; no boxes |
| 13 Code change rule | none | 5 | New |
| 14 Code cycling | none | 5 | Timer |
| 15 Intruder entry | spawning | 30 | Spawn exists but random, not timed |
| 16 Intruder routes | creature walk | 25 | Straight walk; routes new |
| 17 Capture mechanic | area attack, death | 35 | Creature removal exists |
| 18 Entered counter | stats tallies | 40 | Counter exists |
| 19 Do-not-trap rule | none | 5 | New |
| 20 Misses have consequences | none | 5 | New |
| 21 Branching outcome | achievements | 20 | Flags exist |
| 22 Perfect result | achievements | 50 | Stat reach n |
| 23 Clue scenes | none | 5 | No dialogue boxes |
| 24 Intro and tutorial | loading and menu | 40 | Text screens |
| 25 No score | none | 100 | Nothing needed |
| 26 Win and lose | LEVEL CLEAR | 40 | End states small |
| 27 Survivor mode | spawning | 30 | Random placement idea |
| 28 Video playback | none | 5 | We build 3D scenes |
| 29 Sound cues | `sounds.json` | 70 | alert, explosion present |
| 30 Pause and options | pause menu | 75 | Reuse |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Standard intruder | `ghost` model, creature walk | 35 | Model done; timed route new |
| E2 Group intruders | `imp`, `goblin` models | 35 | Models done; group timing new |
| E3 Stalker | `wraith` model, hostile chase | 40 | Chase to target exists |
| E4 Breaker | `goblin` | 35 | Entry new |
| E5 Final intruder | `armoured_ogre` | 35 | Model done |
| F1 Inspector | `h_agent` | 25 | Body done; route and speech new |
| F2 Guests | people bodies | 25 | Bodies done; schedule new |
| F3 Household | `h_civilian`, `h_farmer` | 25 | Same |
| F4 Other agents | `s_worker`, `h_soldier` | 25 | Same |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| One house, eight cameras | fixed level record | 30 | New interior; rooms are props |
| Timeline-driven night | sandbox day length | 20 | Clock exists in sandbox only |
| Camera map UI | none | 10 | New |
| Several endings | achievements | 30 | Counters exist |
| Sounds | `sounds.json` | 70 | Add a few |
| PS1 look | PS1 renderer | 85 | Fits |

Counts: 30 mechanics, 9 AI things, 6 features = 45 rows. At 80 or more: 2 of 45 (4.4%): No score (nothing to build) and the PS1 look.

## 9. To build (everything under 80)

Code, ordered by what it unblocks:
1. **Scripted timeline**: timed events, routes and entries for scene actors (rows 5, 15, 16, E1-E5, F1-F4).
2. **Multi-camera control room**: switchable fixed cameras with a room map and picture-in-picture (1-4).
3. **Trap system**: per-room trap, sensor zone, red window, disable timer, capture removal (6-9, 17).
4. **Code lock**: six codes, learn by overheard text, speaker-left rule, cycling (10-14, 23).
5. **Counters, do-not-trap penalty, consequences, branching endings** (18-22, 26).
6. **Menu text screens and pause** (24, 30).
Model / art: the eight rooms (use `door`, `bed`, `sofa`, `window_frame` props); a trap prop set (net drop, spring floor); `picture wanted`: one control-room mock with a map and sensor bar.

## 10. Not verified

- Looked up: Wikipedia (release dates, eight camera places, six codes, color-code lock, sensor bar red zone, counters, do-not-trap rule, endings vary, 1994 pull, anniversary edition extras); web-search summaries of Sega Retro, Giant Bomb and review sites (light bar, 95 intruders for a perfect result, the conflicting review).
- Not readable: the manual (compressed scan), Sega Retro and Hardcore Gaming 101 pages. Still from memory: disable time after a failed shot, penalty for trapping a friend, scene timetable, entry points, session length, number of traps and rooms having traps, clock display, win and lose conditions, tutorial, sound cues.
- Edition check: the numbers are for the 1992 Sega CD game. The 2017 edition's survivor mode and extras are listed only as row 27 and not scored as original features.
- Behaviour patterns of intruders beyond "walk a set route" could not be confirmed; E3 to E5 are plausible reading, flagged for the owner.
- Trademark: the "caught by a trap in a house at night" idea is the game's trademark; kept as mechanics with a different theme; the owner decides.
