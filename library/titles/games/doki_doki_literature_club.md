# Breakdown: Doki Doki Literature Club! (2017, single player, the original release; Plus! noted where it differs)

Facts came from Wikipedia and web-search result summaries of fan and press pages (Fandom and similar refuse automated reads).
Only the systems are broken down as mechanics: the story, the characters and their lines are not copied and are on the section 7 list.
Content note for the owner: the original carries a content warning at the start and its story deals with self-harm and suicide.
This file records those themes only as "a scripted scare beat" and the mechanics that deliver them; nothing graphic is described.

## 1. Core idea

A short, text-and-portrait visual novel set in a school club. For a stretch of in-game days the player picks words for a daily
poem; which club member likes the poem decides whose scenes come next. It looks like a cosy dating sim, then the game itself
starts to misbehave: text corrupts, portraits distort, the save data is changed under you, and the player is asked to open the
game's own folder and delete a file to carry on. The loop is read, choose, write a poem, get a scene. What cannot be removed:
the game treating its own files, save, menu and window as part of the story (the "fourth wall" layer) and the sudden swing
from soft to wrong. Without that it is an ordinary dating sim.

## 2. Mechanics

### Presentation and flow
- **Visual-novel scene runner (dialogue)**: static background, one to three standing portraits with expression changes, a text box at the bottom, one line at a time; no voice acting. Click or key advances.
- **Text box and name tag**: speaker name above the box; narration in the same box with no name.
- **Typewriter text with skip (dialogue)**: text appears letter by letter; a click completes it; held skip fast-forwards already-seen text (engine default, Ren'Py (memory)).
- **History log (dialogue)**: scroll back through past lines (engine default, memory).
- **Choice menus (dialogue choices)**: a short list of 2-3 buttons mid-scene; choices shift friendships with three of the four members but change little of the final outcome (Wikipedia).
- **Relationship flags (relationships)**: hidden per-character counters raised by choices and poems; read later to pick scenes (memory on exact values).
- **Day structure (new mechanic)**: a day is a morning scene, a club scene, a poem-writing turn, a next-day scene with the favoured member; the story is split into acts, and the game restarts after each arc with changed events (Wikipedia: each arc has three acts and an epilogue).
- **Portrait and scene art layers (dialogue)**: sprite layers (body, face, arms) composited; special full-screen event pictures ("CGs") unlock; the good ending needs all nine of them in Plus! (search summary).
- **Transitions (new mechanic)**: fade, dissolve, hard cut, screen shake and flash used for emphasis.
- **Music cue changes (music ambience)**: one theme per mood, slowed or distorted for the wrong scenes; silence as a beat.

### The poem minigame
- **Word grid (new mechanic)**: about twenty words shown one at a time (search summary: 20 words chosen per poem); the player picks each.
- **Per-member word affinity (relationships)**: each member has liked word kinds; a pick scores for one or more members (point sizes 1-3 (memory)).
- **Poem result (new mechanic)**: the member with most points "likes" the poem and gets the next day's scene; the two others react less.
- **Visual feedback while picking (new mechanic)**: the member's portrait pops with a happy or unmoved face as a word is chosen.
- **The fourth member does not take part (new mechanic)** in the minigame; her events come from the story flags.
- **Moving-word variant (later acts) (new mechanic)**: the same grid with words that jitter and swap places, so it feels hostile (memory on the exact act).

### Fourth-wall layer
- **Fake game errors (new mechanic)**: error text boxes and crash-looking screens drawn by the game itself.
- **Text corruption (new mechanic)**: lines turn into garbled glyph runs, colours, repeated phrases; sprites stretch, tear, flicker or swap faces.
- **File-reading story beats (new mechanic)**: the game reads whether character data files exist in its folder and changes scenes to match.
- **Required file edit (new mechanic)**: at one point the player must change the game's files (rename or remove one) to continue; later must delete a named character's data file (Wikipedia).
- **Early-deletion branch (new mechanic)**: deleting that file before the story asks for it leads to a short premature bad ending (Wikipedia).
- **Save erasure (save slots)**: after the first story ends the game returns to the menu with all earlier saves erased (Wikipedia).
- **Menu changes (new mechanic)**: the main menu loses and gains buttons, names change, and one character's face replaces the menu picture.
- **Persistent memory across restarts (save slots)**: a small persistent store remembers that the player has seen events, so a later run starts different; a "first run" marker file is read (search summary).
- **Plus! virtual desktop (new mechanic)**: the file edits become actions on an in-game fake desktop (Wikipedia: Plus! replaces file manipulation with a virtual desktop), so consoles can play it.
- **Ending selector by flags (new mechanic)**: three endings, picked by what was done: normal, a better one requiring every optional scene and a particular choice, and the premature one (Wikipedia).

### Extras
- **Gallery and music player (new mechanic)**: unlocked CGs and a soundtrack player (Plus!).
- **Side stories (new mechanic)**: six short stories plus a shorter seventh without horror elements, and an eighth unlocked by full data collection (Wikipedia, Plus!).
- **Settings**: text speed, auto-forward, volume sliders, window or full-screen.
- **Save and load**: manual save slots (not in the premature path); load restores scene and flags.
- **Content warning screen (new mechanic)** before the first scene.

## 3. Themes and features

- Everyday school-club comedy and romance patter, with a deliberate switch to dread.
- Fourth-wall horror: the game addresses the player as a player.
- Soft pastel art, simple music, a short run (a first playthrough is a few hours (memory)).
- Freeware with pay-what-you-want at launch (Wikipedia); Plus! added a paid console release with extra stories.
- Distressing themes are central; the owner should decide whether our version keeps them or uses a milder fourth-wall story (see section 10).

## 4. Level layout and count

- No levels. A fixed sequence of scripted days in one school-club building made of about five background pictures (memory).
- The order is a script: a calm opening block, a branching poem week where the order of scenes depends on word picks, a first "turn" that restarts the game, a corrupted second run, a third phase inside a single empty room, then the ending selector.
- Gates: the poem result gates which character scenes appear; a flag from player choices gates the better ending; a deleted file gates the later story.
- Run length: a few hours for one playthrough; a short second run when you reload after the ending (memory).
- Pacing: long calm stretches, then fast breaks of two to three minutes when the game misbehaves.

**Units in play order** (the original's own units; sources in section 10). A screen game of still pictures; the units are its acts, all set in one school club room and a few school and home backgrounds:

| # | Unit (kind of place) | Rough size | First-time minutes | What it adds |
|---|---|---|---|---|
| 1 | Act 1 (school club room, school route, a home) | the calm opening and the poem days | about 110 minutes (one fan guide) | scene runner, choices, poem word grid, affinity, day structure; first scare beat at its end |
| 2 | Act 2 (the same school, replayed changed) | a corrupted second run of the poem days | about 100 minutes (one fan guide) | text corruption, sprite distortion, fake errors, moving words, file reads |
| 3 | Act 3 (one empty room) | a single still scene | about 15 minutes (one fan guide) | direct address to the player; the required file deletion |
| 4 | Act 4 (the club room, short) | a short closing run | about 10 minutes (one fan guide) | ending selector by flags; credits |
| 5 | Side stories (Plus!, after the main run) | six short stories plus two more | about 2-3 hours in all (memory) | no horror; unlocks by data collection |

**Unit 1 for our build**: act 1, the school club room with its few backgrounds, the poem days, about 110 minutes; a first build may stop after the first poem day (about 20 minutes, memory).

## 5. Everything with AI

There are no enemies and no combat. The "AI" are the club members (scripted characters whose behaviour is a table of
reactions) and the fourth-wall director (the part of the script that picks what breaks). Replacement rule: four new
cast members of different kinds, keeping the same reaction mechanics.

| # | In the original | Behaviour mechanics | Our replacement |
|---|---|---|---|
| A1 | Member A, the cheerful childhood friend | Likes cheerful, plain, warm words; her affinity grows with choices that spend time with her; the first arc's scenes are all hers; she is removed from the game by a scripted event, which is the first "turn". | **Pip the mascot** [`h_mascot`]: chibi club helper in a yellow raincoat; same word tastes (plain, warm), same removal beat but as "taken off the roster". |
| A2 | Member B, the reserved bookish one | Likes long, dark, elegant words; talks more and faster once her points pass a threshold; her arc ends in a possessive-behaviour beat. | **Quill the archivist** [`h_healer`]: hooded figure with ink-stained gloves; likes long ornate words; scripted drift into clinginess. |
| A3 | Member C, the blunt one who likes cute things | Likes short, cute, sweet words; defensive; her house scene gated by a flag; her arc ends in a conflict beat. | **Bramble the fox** [`h_critter`]: upright mascot fox with a tiny apron; likes short sweet words; guarded humour. |
| A4 | Member D, the club president | Does not take part in the poem minigame; gives helpful hints; hidden counter climbs as the other three are removed; later she is the "director" who manipulates the game's data and is the target of the deletion step. | **Marl the broadcaster** (new model: grey cube head with a screen face): speaks to the player directly, then drives the corruption. |
| A5 | The player's avatar | Never seen, never voiced; only choices and poems. | Same: first person text only; no model. |
| A6 | The fourth-wall director (script) | Triggers glitch events at fixed story points; reads file existence; switches sprites; chooses ending by flags. | A scripted event table in data: `at: scene, effect: garble/stretch/flash, reads: flag or file`. |
| A7 | Scripted scare beats (distressing scenes) | A fixed scene with a content-warning flag; full-screen picture and sound; always skippable. | One short stylised beat per act with a skip button, no depiction of harm (owner decision). |

Behaviour pattern count: 4 reaction tables (A1-A4) plus 3 director patterns; fewer than 12 because this genre has no AI roster.

## 6. Goals and achievements

- **Goal**: read the story through to an ending, steering it with choices and poems.
- **Win**: reach an ending; the best ending needs every optional scene and a particular choice before the first turn.
- **Lose**: there is no fail state; the premature path ends the game early and locks later saves.

**Unit 1 must-complete** (each one a check can tell is done):
- Read through the act 1 opening to the club's first meeting.
- Write one poem of 20 picked words.
- See the poem result scene of the member who liked it most.
- Make at least one menu choice.
- Reach the end-of-act-1 turn (the restart flag is set).
- Achievement kinds (our words): finish the first act; write your first poem; write a poem that every member likes; get each member's favourite scene; unlock every event picture; reach the premature ending; reach the normal ending; reach the best ending; delete a file the story asks for; return after the save erasure; see a corrupted line; skip no lines in a scene; load an old save and change a choice; read the history log; open the gallery; play a side story; finish all side stories; complete data collection; listen to the whole soundtrack; replay the second run.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| The title, studio and club name | "Verse Society": our own club and title (prompt record) |
| The four members' names, looks, personalities and arcs | A1-A4 above; new names and arcs in `library/prompts.json` record |
| The protagonist and his friendships | Unnamed first person narrator |
| Every line of dialogue, every poem text, the word lists | New writing; word lists generated per kind (cute, dark, plain, long) |
| The story: arcs, the turns, the deletions, the ending twists | New story in our record, sharing only the mechanic of "the game changes under you" |
| Art: sprites, backgrounds, event pictures, menu art | New pictures (picture wanted: pastel classroom background, four portraits with three faces each) |
| Music and its distorted versions | Own two loops; pitch-shift the same loop for the wrong scenes |
| The specific file names deleted or edited | Our own file names (`club_roster.dat`) |
| The "just ..." catch phrases and in-jokes | Not used |

Not-allowed list for a building agent: no copied names, dialogue, poems, art, music, file names, scene order, or the particular plot turns. Say that the first member disappears only as a mechanic ("a roster member is removed"), without staging the original's scene.

## 8. Match against what we already have

**Read first:** neither base is a visual novel. The walking sim has one centred text label only; the block sandbox has cursor screens. There is no text box with portraits, no choice menu, no dialogue system, no turn-based or cursor-only play. Section 6 of WHAT_WE_HAVE: "No text in the 3D world... no dialogue boxes" and "Card, board, strategy, puzzle and point-and-click games score low everywhere." So this game needs a new scene type. The closest base for a menu-driven loop is the block sandbox's cursor screens (`hud.cpp`).

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| M1 Scene runner | `game.cpp _menu`, one text label | 10 | New: script reader that steps lines |
| M2 Text box with name tag | `hud.cpp` rounded panels and FreeType text | 40 | Panel and text exist; add wrap, name, advance |
| M3 Typewriter and click-complete | none | 10 | Add a character counter and a click rule |
| M4 Skip and history | none | 0 | Seen-line set and a scroll list |
| M5 Choice menus | sandbox trade list (clickable list) | 40 | Reuse list clicking for 2-3 buttons |
| M6 Relationship flags | `achievements.cpp` stat counters | 40 | A counter map per character in the save |
| M7 Day structure | `sandbox.cpp _day` clock (a timer, not scripted days) | 15 | A script of days instead |
| M8 Portrait layers | `core/actor.cpp` swaps; no 2D sprites except `hud.cpp` pictures | 30 | Draw pictures with face swaps on the 2D layer |
| M9 Event pictures and gallery | `hud.cpp` pictures | 30 | Add an unlock list and a viewer screen |
| M10 Transitions | loading fade, sleep fade | 50 | Add shake and flash |
| M11 Music cue changes | `sfx.cpp` two loops | 30 | More cues; pitch-shift |
| M12 Word grid minigame | none | 5 | One word at a time with clickable items |
| M13 Per-member affinity scoring | `achievements.cpp` tally | 30 | Data table words x members |
| M14 Poem result picks scene | none | 5 | Argmax then branch |
| M15 Feedback while picking | none | 5 | Portrait reaction per word |
| M16 Moving-word variant | none | 0 | Jitter and swap logic |
| M17 Fake error screens | `hud.cpp` KNOCKED OUT screen drawing | 40 | New full-screen text blocks |
| M18 Text corruption | none | 5 | Glyph scramble per frame |
| M19 Sprite distortion | `ps1` shader snaps vertices | 10 | 2D stretch and tear |
| M20 File-existence story reads | `library.cpp` reads JSON; no player-facing file check | 30 | Check a named file in `user://` |
| M21 Required file edit or delete | none | 10 | Same plus a virtual desktop fallback |
| M22 Early-deletion branch | none | 0 | Flag from the file check |
| M23 Save erasure | NEW GAME deletes the block world (`DELETE WORLD?`) | 60 | Same code path, scripted |
| M24 Menu changes | `hud.cpp _menu` | 40 | Data-driven buttons and name |
| M25 Persistent memory across restarts | `user://levels.json`, `achievements.json` | 70 | Another small JSON |
| M26 Ending selector | achievements and `win` event | 50 | Flag test at the end |
| M27 Gallery and music player | none | 5 | Two screens |
| M28 Settings | pause menu options (volume, mouse) | 70 | Add text speed |
| M29 Save and load slots | sandbox JSON save | 60 | Per-script save |
| M30 Content warning screen | `_loading_screen` | 60 | Another timed screen |
| M31 Side stories | records chain `next` (`game.cpp`) | 50 | A chain of scripts |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| A1 Cheerful friend table | villager walking (`_villager`) | 5 | A reaction table, not a walker |
| A2 Bookish table | none | 5 | Same table kind |
| A3 Blunt table | none | 5 | Same |
| A4 President / hint giver | none | 5 | Same plus director hooks |
| A5 Avatar | none needed | 100 | No model |
| A6 Director events | `happened` events system (`game.cpp`) | 30 | Script table of effects |
| A7 Scare beat with skip | none | 10 | Timed picture and sound |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Scripted day sequence | level chain | 30 | A script instead of levels |
| F2 Branch by poem result | none | 5 | Flags |
| F3 Restart with changes | NEW GAME and `next` | 40 | Replay with a variant script |
| F4 One-room finale | fixed level | 40 | A text scene on a still picture |
| F5 Three endings | win event | 45 | Flag test |
| F6 Achievements | `achievements.cpp` | 80 | List only |
| F7 Auto-player | walking-sim bot | 0 | Needs a script-reading bot that picks words |
| F8 Menu name from typed prompt | `game.cpp _menu` | 80 | Data only |
| F9 Stream reaction events | `core/stream.cpp REACTS` | 80 | Map events |

Counts: mechanics 31 rows, AI 7 rows, features 9 rows: total 47. At 80 or more: 3 of 47 (6%).

## 9. To build (everything under 80)

### Code
1. **Script reader and text box** (lifts M1-M4, M10, M30, M31, F1): a data script of lines, speakers, portraits, effects.
2. **Choice menu and flags** (lifts M5, M6, F2, F5, A1-A4): click buttons, counters per character saved.
3. **Poem minigame** (lifts M12-M16): word table, affinity sums, branch.
4. **Fourth-wall tools** (lifts M17-M22, A6, A7, F3): corruption effect, file check, save erase, virtual desktop.
5. **Gallery, settings, text speed** (lifts M9, M27, M28).
6. **Script bot** that picks words and advances (lifts F7).

### Model / art
- picture wanted: four portrait sets (three faces each), one classroom background, ten event pictures.
- Models: none needed beyond the 2D art; replacement characters are portraits.

## 10. Not verified

- Looked up: Wikipedia (format, choices, poem minigame, acts, file deletion, glitch effects, saves, endings, Plus! extras, dates, platforms); search summaries from press and fan pages (20 words per poem, Ren'Py, premature ending, nine event pictures in Plus!).
- From memory: per-word point values 1-3; the number of in-game days; the count of act scenes and backgrounds; the moving-word variant act; run length in hours; skip and history being engine defaults; unlock thresholds. All marked "(memory)" above.
- Whole-edition note: breakdown covers the 2017 original; Plus! differences noted only where Wikipedia states them.
- Rule conflicts: replacement characters (A1-A4) keep the original's tastes as data (plain, dark, cute); owner should check this is distinct enough. The distressing themes are reduced to a skippable beat and flagged for the owner.
- Our code: read only WHAT_WE_HAVE; no code opened.
- Deepen pass 30 Nov 2026: web search for act lengths; a fan guide (vgkami) gives about 1 h 50 min, 1 h 40 min, 15 min and 10 min for the four acts, and the developer's news page says 4-5 hours to the credits on average. The act times rest on that one guide. New (memory): side-story total time, about 20 minutes to the first poem.
