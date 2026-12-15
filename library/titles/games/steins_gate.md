# Breakdown: Steins;Gate (2009, the original visual novel; mechanics only, not its story or cast)

Facts came from Wikipedia (the Steins;Gate article, gameplay and platform sections), Steam's store page and web-search summaries of a Destructoid review and a US Gamer walkthrough (that page itself refused, so only the search summary was used). Fandom and GameFAQs were not used. Anything else is marked "(memory)". Remakes and sequels (Elite, 0, My Darling's Embrace) are out of scope. Our project facts come from `library/titles/WHAT_WE_HAVE.md`.

## 1. Core idea

You read. Nearly the whole game is on-screen text over still pictures with voices, and the only thing you actually do is, at certain moments, use a pretend mobile phone: pick up or ignore a call, open a text and tap a highlighted word to answer it. Those phone choices, not a menu of answers, steer which of several endings you reach. The pull is a story that rewards re-reading and trying a different reaction. Without the long text flow, the diegetic phone as the only choice device, and multiple endings kept apart by small decisions, it stops being this game.

## 2. Mechanics

| # | Mechanic | What it does (numbers where looked up) |
|---|---|---|
| 1 | Text advance | A click, key or tap shows the next line; most play is this (verified: most of the game is reading with little input). |
| 2 | Text box with speaker name | A box at the bottom with the speaker's name tag and the line, typed out letter by letter (memory). |
| 3 | Full-screen narration mode | First-person thoughts shown over the whole picture instead of in the box (memory). |
| 4 | Voiced lines | Almost every spoken line has an actor's voice; the box can be set to skip when the voice ends (memory). |
| 5 | Character stills with expressions | A figure image is placed left, centre or right and swaps for face expressions; slides in and out (memory). |
| 6 | Backgrounds | A still background per place with a cross-fade, black fade, white flash on events (memory). |
| 7 | Background music cue per scene | Music changes with mood; fades between tracks (memory). |
| 8 | Sound effects | Door, phone ring, keyboard, hit; simple one-shots (memory). |
| 9 | Auto mode | The text advances by itself after a delay or after the voice (memory). |
| 10 | Skip and fast-forward | Hold a key to run through already-read text; setting for "read only" or "all" (memory). |
| 11 | Backlog | A scroll of the past lines, with a button to replay a voice (memory). |
| 12 | Save and load slots | Save at any point to numbered slots, plus a quick save (memory). |
| 13 | Phone trigger | The central mechanic. The pretend phone sits in the player's hand and can be opened at decision points (verified). |
| 14 | Incoming call choice | When the phone rings the player can answer or ignore it, and which they do changes the plot (verified). |
| 15 | Text messages with reply words | Certain words in an incoming text are underlined in blue like a link; tapping one writes the reply (verified). |
| 16 | Most messages need no reply | Many texts are only flavour; some require an action (verified). |
| 17 | Choosing no action | Doing nothing, waiting out the ring or leaving a text unanswered is itself a choice with its own branch (memory). |
| 18 | Phone view on touch devices | On the phone app version the player holds the device upright to raise the phone view (verified for the iOS version). |
| 19 | Time-limited phone prompts | Some calls ring a short time and then stop (memory). |
| 20 | Hidden trigger requirements | Some branches only open if earlier flags were met, e.g. an earlier call answered (memory). |
| 21 | Branch structure | A common route splits near its middle into character routes; the player is led to one by the sum of phone choices (memory). |
| 22 | Endings | Six endings: five alternate and one true ending (verified from the article's list; the article does not state the count). |
| 23 | True ending gate | The true ending requires first reaching others and a final specific trigger decision (memory). |
| 24 | Reading order unlocks | The route to the true ending is closed until alternates are seen (memory). |
| 25 | Chapter or day headers | Title cards for each day count the story day (memory). |
| 26 | Glossary (TIPS) | Terms in text are highlighted; opening one shows an explanation page that grows as they appear (memory). |
| 27 | Gallery and extras menu | Seen pictures, music and voices become browsable after being seen (memory). |
| 28 | Divergence meter display | A nixie-style number display shown at some scenes to mark the current branch state (memory). |
| 29 | Option menu | Text speed, auto speed, volume per voice and music, window mode (memory). |
| 30 | Platforms | Xbox 360 (Japan, October 2009), Windows (Japan August 2010; worldwide March 2014), PSP, iOS, PS3, Vita, Android, PS4 (verified). |
| 31 | Achievements / trophies | Per-ending and per-event unlocks on platforms (verified in outline via the Steam store page). |
| 32 | Language and subtitles | Japanese voice with an English text option (memory). |
| 33 | Replay and chapter jump | After a first run, a jump to chapter starts (memory). |

## 3. Themes and features

- A cramped city flat and a nearby electronics town; one main "lab" room reused across the story (memory).
- Tone: nerdy comedy that turns tense; our version must invent its own premise (see section 7).
- The device: a mobile phone as the control, and messages that can change what happened. Our version keeps the mechanic of a message that alters a branch, not the plot.
- Modes: story only; after it, extras.
- No combat, no stats, no inventory (verified: reading with little input).

## 4. Level layout and count

- **Structure**: a single linear lead-in of about a third of the game, then it forks into character routes by phone choices (memory for the proportions).
- **Counts**: 6 endings (verified); about 5 character routes (memory); 1 true route.
- **Days**: the story spans a few weeks counted by day header (memory).
- **Locations**: about 10 still backgrounds used repeatedly (memory).
- **Pacing**: long calm scenes of banter, then one decision point, then a quick consequence scene.
- **Run length**: one playthrough is 25-30 hours of reading; all endings about 40 (memory).
- **Gates**: later routes appear only after the previous branch has been seen (memory).
- **Decision points**: about 10-20 phone moments per route, spaced a chapter apart (memory).
- **Re-read value**: the second run shows changed lines for the same scenes (memory).
- **Our rule**: our own script must keep scenes short (under 2 minutes of text) so a stream viewer can follow.

## 5. Everything with AI

There is no AI opponent or enemy. All persons are scripted: a line, a still, a voice. The row below groups them by the role they play for the mechanics. Their replacements are new roles (not the original's characters) and reuse our people bodies as the "figure" art where one fits.

| # | In the original (grouped by role) | Behaviour mechanics | Our replacement |
|---|---|---|---|
| E1 | The player's own avatar (a scientist-student narrator) | First-person voice; never shown fully; his phone is the control. | Unseen narrator "you"; our phone prop `mobile`-like device (new model). |
| E2 | The friend who works in the lab (loud best friend) | Calls and texts at set times; reacts to answered or ignored calls. | **Lab friend** [`s_gamer`]. |
| E3 | The young prodigy scientist | Appears in lab scenes; a call from her marks a branch; responds to replies. | **Young scholar** [`h_trainer`] (not shown as a copy: new hair). |
| E4 | The childhood friend who texts | Sends texts with blue reply words; branches by whether you answer. | **Friend with the messages** [`s_pupil`]. |
| E5 | The lab-mates in a supporting role (five more) | Each has a route; a flag per person is raised by shared choices. | **Route mates** [`h_adventurer`, `s_chef`, `s_maid`, `s_catfolk`, `h_marine`]. |
| E6 | The landlord and local shopkeepers | Scenery with small lines; some give flags. | **Shopkeepers** [`h_farmer`, `s_granny`]. |
| E7 | The pursuer organisation | Delivers threatening texts and calls; appears as a faceless group. | Faceless **visors** [`s_robot`]. |
| E8 | The unknown caller | A call from an unregistered number with a timer; the answer changes the day. | **Unknown caller** voice only, no model. |
| E9 | The scheduled-message sender | A message that arrives at fixed times regardless of the player (memory). | **Timed texts**: a clock on the message queue. |
| E10 | The child-like narrator voice in extras | Used in glossary scenes (memory). | **Glossary guide** [`s_gremlin`]. |

Notes for any bot: the "auto-player" for this game only needs to advance text and pick each phone choice by a weight list; no pathing is needed.

## 6. Goals and achievements

Win: reach the true ending. Other endings are also finished states. Lose: none; a wrong choice leads to an alternate ending.

Achievement kinds (our words): finish the first day; see the first call; answer a call; ignore a call; reply to a text; leave a text unanswered; see each alternate ending (five kinds); see the true ending; read every glossary entry; unlock all gallery pictures; use auto mode for a whole chapter; skip a read chapter; use the backlog replay; save in every slot; finish a run in one sitting; answer every call in a day; ignore every call in a day; find the hidden branch that needs waiting.

## 7. What must be renamed or redesigned

| The original's own | Our replacement (where it lives) |
|---|---|
| Title and the word "gate" | New title; menu name from the record `name`. |
| Every character, name, voice and look | New cast roles in section 5 (people bodies from the streamer kit). |
| The time-message premise and its story, plot, dialogue | A new one-line premise written fresh; not this story. |
| The "Phone Trigger" name and the phone's look | "Handset" with our own look; mechanic stays. |
| The "Divergence Meter" and its display | A different gauge, e.g. a "branch dial" with a different look. |
| The lab, its name, the district, real shops and real brands | Invented place names; no real brands. |
| The glossary entries (TIPS) | New entries. |
| Music, art style, the anime figures | Own. |

Not-allowed list for a building agent: no original names, no original text, no original route structure copied exactly, no character likenesses, no original music or voices, no real brand names.

## 8. Match against what we already have

Base: none. The walking sim has one text label at the centre; the sandbox has crafting screens with a cursor. There is no dialogue box, no choice menu, no picture-and-text scene, no phone. So most rows are 0-25.

### Mechanics

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| 1 Text advance | `hud.cpp` text label (one centred block) | 25 | Add input to advance lines |
| 2 Text box with name tag | `hud.cpp` rounded panels, FreeType text | 40 | Panel at bottom plus name tag |
| 3 Narration mode | text label | 30 | Full screen text with fade |
| 4 Voiced lines | none; 54 sound ids only | 10 | Voice clips per line |
| 5 Character stills | `hud.cpp` pictures | 35 | Image slots left/centre/right |
| 6 Backgrounds | pictures | 35 | Full screen picture with fades |
| 7 Music cues | `music_title`, `music_walk` loops | 25 | Per-scene track from data |
| 8 Sound effects | sound ids | 60 | Reuse door and ui |
| 9 Auto mode | none | 10 | Timer advance |
| 10 Skip | none | 5 | Fast flag |
| 11 Backlog | none | 0 | Stored list screen |
| 12 Save slots | sandbox save, one slot | 40 | Several slots, scene index |
| 13 Phone trigger | none | 0 | New overlay prop and open key |
| 14 Incoming call choice | none | 0 | Ring state, two buttons |
| 15 Reply words | none; cursor clicks exist in the sandbox screens | 15 | Click a highlighted word |
| 16 Optional messages | none | 0 | Message flag "needs reply" |
| 17 No action choice | none | 0 | Timeout branch |
| 18 Phone raising on touch | none | 0 | Skip; desktop only |
| 19 Time-limited prompts | none | 5 | Timer on a prompt |
| 20 Hidden requirements | none | 5 | Flag table |
| 21 Branch structure | `next` level chain | 15 | Scene graph data |
| 22 Six endings | achievements, win event | 20 | End-state data |
| 23 True ending gate | none | 5 | Flag check |
| 24 Reading order unlocks | `levels.json` progress | 20 | Seen-ending list |
| 25 Day headers | loading screen name card | 40 | Chapter card |
| 26 Glossary | none | 5 | Linked term pages |
| 27 Gallery | none | 5 | Seen list |
| 28 Branch dial display | HUD bars exist (sandbox only) | 20 | Digit display |
| 29 Options | `pause_menu` options | 60 | Add text speed |
| 30 Platforms | PC only | 30 | PC only |
| 31 Achievements | `achievements.cpp` | 80 | Data list |
| 32 Subtitles and language | none | 5 | Single language |
| 33 Chapter jump | `levels.json` CONTINUE | 30 | Menu |

### AI things

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| E1 Narrator | none | 10 | Text only |
| E2 Lab friend | streamer kit bodies | 15 | Still art plus lines |
| E3 Young scholar | `h_trainer` | 15 | Same |
| E4 Texting friend | `s_pupil` | 15 | Same |
| E5 Route mates | people bodies | 15 | Same |
| E6 Shopkeepers | villagers (no talk) | 15 | Same |
| E7 Faceless group | `s_robot` | 20 | Same |
| E8 Unknown caller | none | 5 | Voice-only entry |
| E9 Timed texts | none | 5 | Clock queue |
| E10 Glossary guide | none | 5 | Same |

### Features and layout

| Item | Closest thing we have | Score | How we would use or adapt it |
|---|---|---|---|
| F1 Linear lead-in + branching | none | 10 | Scene graph |
| F2 Six endings | none | 15 | Data |
| F3 Day structure | day clock in the sandbox | 10 | Header |
| F4 About ten backgrounds | none | 10 | Art |
| F5 Run length of 25 hours | none | 0 | Script writing |
| F6 Extras menu | menu | 15 | Menu page |

Counts: 33 mechanics + 10 AI + 6 features = 49 rows. At 80 or more: 1 (row 31) = 2%.

## 9. To build (everything under 80)

### Code

1. **A scene runner**: advance lines, name tag, background, figure slots and fades (rows 1-8, 25; lifts many 15-40 rows).
2. **The handset overlay** with ring, answer or ignore, messages with clickable words, timers and flags (13-20, E8, E9).
3. **Branch graph** with flags, endings and gates (20-24, F1, F2).
4. **Reading aids**: auto, skip, backlog, saves (9-12, 33).
5. **Glossary and gallery pages** (26, 27, F6).
6. **Voice clip playback** per line (4).
7. **Branch dial display** (28).

### Model / art

- A handset prop and its screen art; a set of about 10 background pictures; figure stills with expressions for each cast role.
- picture wanted: a full screen mock of the text box with the handset open, for the layout.

## 10. Not verified

- Looked up: Wikipedia (gameplay, endings, platforms), Steam store page and review summaries (phone trigger, text and mail, multiple endings).
- Still from memory: every reading aid (auto, skip, backlog), screen layout, true ending gate, route counts and proportions, run length, divergence display, glossary and gallery, voices.
- The Steam post that says a remake mostly removed the phone was not used; this breakdown covers the original.
- Read in our project: only `WHAT_WE_HAVE.md`.
- Owner decision: the phone trigger is the game's trademark device; mechanic kept, name, look and story changed.
