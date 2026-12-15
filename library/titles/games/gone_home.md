# Breakdown: Gone Home (2013, single player)

Facts came from Wikipedia, the Steam store page, and web-search summaries of reviews and walkthroughs (portforward, progameguides, a review site). The Fandom wiki, GameFAQs and StrategyWiki were not used. Specific puzzle solutions found in walkthroughs are recorded here only as kinds, never as the actual chain (section 7). Anything I could not confirm is marked "(memory)" and listed in section 10.
Edition: the 2013 original (the later console ports add nothing new to the rules). There is no sequel from the same studio with the same rules to mix in.

## 1. Core idea

A first-person story-exploration game with no enemies, no combat, no timer and no fail state. You come home to an empty family house on a stormy night and learn what happened by examining objects, reading notes and letters and triggering recorded journal entries read aloud. Doors and rooms open only once you find the right key, note or code, so exploration is a slow unlock chain, and one hidden-room trail is an optional discovery. What cannot be removed: first person, an empty lived-in house full of pickable and readable objects, story told by found text and voice-over, a gated unlock chain through the house, no danger, and a quiet ending.

## 2. Mechanics

### Camera and view
- **First person**: eye-height view; mouse look; walking only (Wikipedia: first person, no goals beyond exploring).
- **Zoom/inspect**: a held object is lifted close to the camera for reading and turning (memory for exact feel).
- **No HUD (new mechanic)**: almost no on-screen element except a small cursor and prompt text (memory).

### Movement
- **Walk and run (walking)**: normal walking and a faster walk (memory); no jump required (memory: it has a jump? the Steam page lists no platforming); crouch (memory).
- **Collision with props (physics objects)**: you can bump objects; many small objects are movable.
- **No fall damage or hazards**.

### Interaction
- **Examine objects**: pick up, rotate and read many items (the store page says you open drawers and doors and pick up objects to examine them).
- **Open and close drawers, cupboards and doors (interact use)**: lids, drawers, cupboards and doors swing open on a click.
- **Read notes and letters (examine)**: text appears on the item when held.
- **Light switches**: lights can be turned on and off, which helps you remember which rooms you have been in (Wikipedia).
- **Put objects back (new mechanic)**: you can drop or place things anywhere (memory).
- **Key items (keys and doors)**: progress depends on finding objects that unlock other parts of the house (Wikipedia); these are keys, notes and numeric codes.
- **Locked doors and secret passages (key doors)**: access to some parts is gated by keys, and some passages only open when you find a hidden panel or lever (review summary).
- **Combination locks (code locks)**: a locker and a safe use a four-digit code that is built from clues (walkthrough summary).

### Story delivery
- **Journal entries and voice-over (triggers)**: the main story is told by journal pages that trigger a recorded voice reading as you pick them up (review summary: "countless" objects, cassette tapes, journals).
- **Cassette tapes and music (music ambience)**: the mood is carried by tapes of music and recordings (review summary).
- **Environmental storytelling (things worth a look)**: the house reads as a lived-in space; objects, posters, belongings in unpacked boxes tell the story (Wikipedia: they recently moved, many possessions still in boxes).
- **Non-linear exploration (room graph)**: you choose any open room first and piece together events from clues (Wikipedia).
- **Ending (level clear)**: the game ends once you find the final collected letters in the attic (walkthrough summary); no fail state.

### Systems that do not exist
- No health, no stamina, no inventory beyond what you hold, no combat, no puzzles with time limits (the Steam page says no combat and no puzzles).

### UI and saving
- **Main menu with Modifiers (settings menu)**: includes a "commentary" mode (over 90 minutes, Steam page) and a setting to start with all locked doors open (review summary).
- **Save (save load)**: automatic; resumes where you left off (memory).
- **Achievements**: exist on Steam; count not confirmed.
- **Length (new mechanic)**: a first playthrough takes about 2-3 hours (review summaries).
- **Weather and sound**: constant storm noise, thunder and lightning flashes through windows (memory).

## 3. Themes and features

- Time and place: a rural American family home, a very large house seen only from the inside (an interior), in June 1995 (Wikipedia; PC Gamer calls it enormous).
- Tone: quiet, nostalgic, intimate, with a ghost-house atmosphere that proves to be a red herring (memory).
- Modes: single player and developer commentary.
- Content: coming-of-age and family relationships told through objects; the story is not our content (section 7).
- Visual: realistic low-key lighting in a single large house; thunder-lit windows.
- Engine and release: first built in a prototype engine, then Unity 4; PC 15 August 2013; consoles and phone later (Wikipedia).
- A "what happened here" detective feel with no villain.

## 4. Level layout and count

- One single house with a few floors plus a cellar and a roof space (memory for exact count); roughly 15-25 rooms (memory).
- Layout style: a central hall and stairs linking wings; side rooms off corridors; a cellar reached by a key; one hidden room; one attic reached by a key found behind a hidden panel (walkthrough summary).
- Gates: keys, hidden panels and a locker code (walkthrough summary); the player must find them in a chain that opens the cellar and the attic last.
- Order: any open room first; a loose chain: foyer and first rooms -> clues for a hidden panel -> locker code -> cellar -> attic and ending.
- Run length: 2-3 hours.
- Pacing: slow; story reveals rise through sub-stories about three family members; the end reveal comes in the attic.

**Units in play order** (the original's own units; sources in section 10). The whole game is one home; the units are its parts in the order the gates open them, recorded as kinds, never as the original's plan:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Front porch and entry hall: outside the home's door, then the interior hall | a porch and one hall with stairs | about 5-10 minutes (memory) | look, pick up, open a cupboard, find the door key, the storm |
| 2 | Open rooms on two floors (living rooms, bedrooms, bathrooms, a study) | most of the home's rooms (15-25 in all, memory) | about 40-60 minutes (memory) | notes, voice-over journals, light switches, tapes |
| 3 | Hidden passages between rooms | narrow passages and a hidden room | about 15-20 minutes (memory) | a drawn plan marks a passage; panels open on a find |
| 4 | A locked locker and its code | one bedroom | about 10 minutes (memory) | a code built from two halves found in different places |
| 5 | Cellar | a large basement | about 15-20 minutes (memory) | its own key; dark rooms and fake haunt cues |
| 6 | Attic and the ending | one roof room | about 10 minutes (memory) | key from a hidden room; the final letters end the game |

**Unit 1 for our build**: the porch and entry hall of the home's interior: one porch and one hall with stairs, about 10 minutes, ending when the front door is open and the first journal plays.

## 5. Everything with AI

There are no enemies, no allies and no people on screen in the original (Wikipedia: "no other people, no other characters"). The family members exist only as voice-over and written items.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The unseen family (4 people) | Not present as models; told through objects and journal voice-over; no behaviour. | Our own fictional family; voices as audio files only. |
| E2 | Storm and weather | Constant rain and thunder sound, lightning flashes; no gameplay effect. | Our own storm ambience (reuse `ambience` as a base). |
| E3 | Fake haunt cues (creaks, flickering lights) | Scripted sound or light flicker to build dread, no real threat (memory). | Scripted flicker. |

No behaviour patterns to match: zero AI.

## 6. Goals and achievements

- **Goal**: explore and understand the family's story.
- **Win**: reach the end (the last letters in the roof room).
- **Lose**: none; there is no lose state.

**Unit 1 must-complete** (each one a check can tell is done):
- open the porch cupboard and pick up the door key;
- open the front door and enter the hall;
- read one note and hear one journal voice-over;
- turn on one light in the hall.
- 16 achievement kinds (our words): finish the game; finish with commentary on; find every journal entry; find every tape; find every hidden room; open the locker; open the safe; read every note in one room; visit every room; turn every light on; turn every light off; find the attic; find the cellar; finish without turning a light on; return a moved object; finish in under a set time. (Steam lists achievements; count not confirmed.)

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Name "Gone Home", the family, the sister, the parents, the address | A new house and family. |
| Story, journal text, voice-over, letters | New story: our own plot and text. |
| The house plan, the hidden panels and key placements | Our own plan; counts only. |
| The locker code, the safe code, the chain of keys and notes | New codes and chain; same kinds only (key, note, code). |
| 1995 setting and period items (tapes, posters, music) | A different decade and our own props. |
| Soundtrack and tapes | New. |

**Not allowed for a building agent**: reuse of names, story, journal text, the house's room plan, the exact unlock chain and codes, the soundtrack, or poster and tape content of the original.

## 8. Match against what we already have

**Read first:** the base is the **walking sim**: first person, walk, pick things up, open lids and levers, find gates, fixed levels from record `items`, a single text label. It fits the genre well, but buildings with insides do not exist in the walking sim ground (a height sheet) and there is no reading UI or voice-over.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 First person | `game.cpp look` | 90 | As is. |
| M2 Walk and run | `_move` | 80 | As is; no run speed. |
| M3 Inspect/hold an object | none (pickups only) | 10 | Lift to the camera and rotate. |
| M4 Pick up objects | `pickups` in the walking sim | 60 | Pickup exists; carrying many and putting down is new. |
| M5 Open drawers and doors | `lever`, `door`, `lid` in the walking sim | 55 | Lids and levers exist; drawers are not. |
| M6 Read notes | text label in the HUD | 35 | Needs a paper-reading screen. |
| M7 Light switches | torches only in sandbox | 10 | Per-room light toggle. |
| M8 Key items gating doors | found `gates` | 45 | Need real doors with keys. |
| M9 Combination locks | none | 0 | A code input screen. |
| M10 Hidden panels | `lever` | 30 | A lever that opens a hidden wall. |
| M11 Voice-over journals | `sounds.json` (no voice) | 10 | Play an audio file on pickup. |
| M12 Cassettes and music | `music_walk` | 20 | Item that plays a track. |
| M13 Unpacked boxes and props | prop models (`cardboard_box`, `bookshelf`) | 80 | Models exist. |
| M14 Environmental storytelling | prop dressing | 60 | A level of items in a fixed record. |
| M15 Non-linear exploration | fixed level, `goal` | 60 | Fine; the goal is reached last. |
| M16 Ending trigger | `goal` (LEVEL CLEAR) | 70 | Show an ending text. |
| M17 No combat or fail state | walking sim | 100 | Exact. |
| M18 Modifiers menu | `menu_choose` | 35 | Extra menu. |
| M19 Commentary | none | 0 | Skip or add audio tracks. |
| M20 Autosave | walking sim saves only the level | 25 | Needs saved state. |
| M21 Storm ambience | `ambience` | 55 | Add rain and thunder loop. |
| M22 Lightning flashes | none (no post) | 10 | Timed ambient flash. |
| M23 Achievements | `achievements.cpp` (6 walking sim kinds) | 55 | New data list; new counters (rooms visited, notes read). |
| M24 Room fixtures (beds, desks) | `bed`, `desk`, `sofa` models | 90 | Models exist. |
| M25 Movable objects | none (no physics) | 5 | Needs rigid-body props. |
| M26 Buildings with insides | block-sandbox huts only | 25 | A building level from record `items`. |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Unseen family | none required | 100 | Nothing to build, audio only. |
| E2 Storm | ambience | 55 | |
| E3 Fake haunt cues | scripted sound | 40 | A trigger, a sound. |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 One big house | fixed level `items` | 50 | Boxes are solid; interior rooms are modelled from walls. |
| F2 Several floors and stairs | `stairs_block` | 55 | Stairs exist; floors and a cellar are new. |
| F3 Hidden attic | fixed level | 50 | Gate plus lever. |
| F4 Gate chain (keys, codes) | found gates only | 35 | Chain logic. |
| F5 2-3 hour length | record length | 70 | One long record. |
| F6 Dim realistic lighting | PS1 lights | 60 | |
| F7 Auto-player | walking-sim bot | 40 | Explores; must read and use things. |
| F8 Pause and options | `pause_menu` | 80 | As is. |
| F9 Sound set | `sounds.json` (door, chest, lever) | 70 | |
| F10 Units in play order (porch, open rooms, passages, locker, cellar, attic) | fixed level `items`, `gates` | 40 | One record; gates in the unit order |

Counts: 26 mechanics, 3 AI, 10 features = 39 rows; at 80 or more: 6 (M1, M2, M13, M17, M24, E1) plus F8 = 7 of 39 (about 18%).

## 9. To build (everything under 80)

### Code
1. **Inspect and read UI**: hold, rotate, read a note (lifts M3, M5, M6, M12).
2. **Doors with keys and code locks, hidden panels** (M8, M9, M10, F4, F10).
3. **Per-room light switches** (M7, M22).
4. **Audio-on-pickup voice-over** (M11).
5. **Interior building levels** with stairs and a cellar (M26, F1-F3).
6. **Saved state** for notes read and doors opened (M20, M23).
7. **Movable props** (M25).

### Model / art
- Mostly reuse the props in WHAT_WE_HAVE (bed, desk, bookshelf, sofa, lamp, boxes).
- New: a hand-held-note model, a cassette, and a stack of letters.
- picture wanted: the note-reading screen with a held paper.

## 10. Not verified

- Looked up: Wikipedia (setting, release, engine, no characters), the Steam store page (no combat/no puzzles, commentary over 90 minutes, release date, Metacritic), web-search summaries of review and walkthrough sites (playtime, journals, tapes, locker code kinds, attic and cellar gates, the ending item).
- From memory: house floor count and room count, run and crouch, put-down behaviour, autosave, lightning flashes, fake haunt cues, commentary details, inspection feel.
- Not counted: number of journal entries and achievements (no source gave a count).
- One note: sources differ on where a safe sits and on a hidden room's place; those details are recorded only as kinds.
- Deepen pass 30 Nov 2026: one web search (walkthrough summaries from portforward, progameguides, TrueAchievements; PC Gamer review) for the unlock order: porch key, open rooms, a sketch revealing a passage, a two-part locker code giving the cellar key, a note revealing a hidden room with the roof-room key. Recorded as kinds only; no codes or item names copied. New (memory): minutes per unit.
- Our project facts came from WHAT_WE_HAVE only.
