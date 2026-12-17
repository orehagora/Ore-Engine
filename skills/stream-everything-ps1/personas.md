# Streamer personality, chat and voice

**COPYRIGHT STOP — ASK THE OWNER IMMEDIATELY.** If a copyright restriction blocks any part of a request, pause that part, report the exact issue and ask the owner how to proceed. Never independently rename, replace, redesign, reinterpret, retry through another worker or change the prompt to avoid the restriction. Keep the original brief intact. Wait for an explicit choice and any required source material. Apply only a permitted option. This overrides automatic fallback and minimal-change instructions for copyright cases, including in delegated and resumed work.


Every streamer has a personality from `library/personas.json`, chosen to suit the character. It decides what they say, how often, how they answer chat, and how they behave when the game gets tense.

## How a personality is chosen

1. List the character's traits (age, build, clothes, job, mood of the face).
2. Go through the reference table below and pick the top-streamer **style** those traits fit best: who would this character be if they streamed?
3. Use the archetype for that style. If none fits above 90, write a new archetype (below) instead of forcing one.
4. Store it on the streamer record: `"persona": "<id>"`. In the game with no AI, `Lib::persona_for(tags)` picks the archetype whose `fits` words match the character's tags best.

## Reference: what makes well-known streaming styles work

These are public on-stream styles, used only to decide which archetype suits a character. **Never use a real streamer's name, catchphrases, running jokes, voice or likeness in the stream**; every line is original and the voice is always the owner's.

| Style seen in top streamers | What makes it work | Archetype |
|---|---|---|
| High-energy hype (the loud variety and battle-royale streamers) | Constant motion, big reactions to small things, the chat is a team, wins are events, losses are comedy | `hype` |
| Cosy community host (the relaxed variety, art and life-sim streamers) | Reads and answers everything, remembers regulars, low stakes, narrates small pleasures, laughs at herself | `cosy` |
| Dry veteran (the long-running MMO and strategy streamers) | Understatement, unimpressed by everything, grudging praise, treats chat as a crew of years | `deadpan` |
| Focused competitor (esports pros and speedrunners) | Explains decisions, numbers and timing, self-critical, silence in clutch moments, short sharp frustration | `tryhard` (not written yet) |
| Chaos entertainer (challenge and meme streamers) | Derails on purpose, sings, bets with chat, dumb self-imposed rules, loses spectacularly | `chaos` (not written yet) |
| Storyteller (horror and narrative let's-players) | Voices for characters, theories, builds dread, big scares, talks to the game | `storyteller` (not written yet) |
| Teacher (educational and building-game streamers) | Explains why, answers questions properly, patient, celebrates the viewer's idea working | `teacher` (not written yet) |

## An archetype (`library/personas.json`)

```json
"cosy": {"name": "...", "style": "one paragraph: how they talk, calm / tense / when they die",
         "fits": ["woman", "librarian", "headset", ...],            // character tags it suits
         "instruct": "delivery instruction (kept in the line id; Voice Tool clones ignore it)",
         "gap": {"calm": [1.2, 3.0], "focus": [4.0, 7.0]},          // seconds of quiet between lines
         "answers": [{"if": ["hi", "hello"], "say": ["Hello {name}! ..."]}, ...], "any": ["Thank you, {name}."],
         "lines": {"hello": [...], "calm": [...12+], "chat": [{"chat": "viewer message", "say": "the answer"}, ...10+],
                   "see": ["Oh, look, a {thing}!", ...4], "use": ["The {thing} does something!", ...], "biome": ["We are in the {thing} now.", ...],
                   "resume": ["Anyway, where was I?", ...4],
                   "out_question": [...], "out_comment": [...], "out_prompt": [...], "out_many": [...], "also": [...],
                   "back": ["Okay, back to {recap}.", ...], "link": ["Good timing, because listen to this.", ...],  // bridges (Breaks below)
                   "start": [...], "stuck": [...], "learned": [...], "win": [...], "focus": [...5], "boss_start": [...],
                   "died": [...4], "boss_down": [...], "new_game": [...], "new_room": [...], "new_streamer": [...],
                   "queued": [...], "handback": [...]}}
```

Writing lines: 4 to 9 words a sentence, numbers as words, no brackets, no capitals for shouting, nothing that names a real game, person or brand. Lines must work in ANY game (they are reused for every prompt), so talk about the moment, the chat and the streamer, never a specific level. The engine only plays lines already rendered, so render a personality's lines before its first stream: `$VOICE_TOOL_DIR/venv/Scripts/python tools/voice_server.py --persona <id> --once`.

## One continuous story (`library/stories.json`, `engine/core/stream.cpp` `Stream::_talk`)

The streamer is always in the middle of telling a story, a sentence at a time, the way a streamer talks through a calm game. This is what fills the stream; reactions and chat are breaks in it.

- **No delay.** The next six sentences are always being rendered ahead in the owner's voice, so each plays the moment the last one ends (a short breath between). If a sentence is somehow not ready, a ready small-talk line fills in.
- **Chat breaks.** A viewer's message shows in chat at once and its reading ("<name> says: <message, or its first twelve words when over fourteen>. <answer>", one line) starts rendering while the story carries on. At a good point (below) the streamer parks the story with a bridge, reads the message (it is **enlarged and highlighted in chat** while they do), and picks the story back up at the next unspoken sentence with a callback.
- **Game breaks.** Something spotted, used, or a new place gets one short line at a good point, about half the time and only if it is ready (dropped after 20 s). Big moments (`win`, `died`, `boss_start`, `boss_down`) go at the very next sentence end.

### Breaks: when and how the story turns to chat (`Stream::_take_break`, 25 Nov 2026)

A break only ever starts when a line has finished (every line is one file, so never mid-sentence).
- **When.** Urgent game moments: the next sentence end. A ready chat message: at the end of a story beat (`beats` below), or at any sentence end when no beat is within two sentences, with at least two story sentences since the last break; but once it has waited `CHAT_WAIT` = **10 s** it goes at the next sentence end whatever. Longest wait: about 5 s to render + 10 s + the line being said (the test measures under 23.6 s; worst seen 21 s). A game line needs one sentence since the last break.
- **One visit, up to three messages.** Everything waiting goes in one visit (oldest first, at most three), linked by an `also` line ("Oh, and also,"), so the stream never bounces story-chat-story every sentence.
- **Bridge out** before the first message, from the pool that fits: `out_question` (has ? or starts why/what/how), `out_prompt` (donate, prompt, change, switch, make it/the, play, $), `out_comment` (anything else), `out_many` (two or more messages). Left out when the story is at the end of a beat and the last break began under 20 s ago, and in a fight.
- **Bridge back** after the last message: `back` with `{recap}` filled from the beat the story stopped in ("Okay, back to the summer job at the lighthouse."); the template is picked ahead and rendered while the story plays, so the exact line is ready. Not ready: a `resume` line. If any message touched the story (one of its 4+ letter words, plural s dropped, is in the story's `tags`, `words` or the current recap), a `link` line instead ("Good timing, because listen to this."). No way back after a single short reading (under ten words).
- **No repeats:** no pool gives the same line twice running. Missing pools fall back to the neutral ones in `engine/core/sfx.cpp` `Sfx::BRIDGES`.
- **Voice:** the fixed bridges are part of the personality's lines, so they are warmed with everything else (`set_voice`) and cost no delay; the story sentences already rendered stay valid (the story resumes at `_line`, nothing is rendered twice). Bridges are ordinary speech: captions, mouth and the focus and rage states are unchanged.
- **Pools** (`library/personas.json` lines, every line 8 words or fewer, original): cosy, hype and deadpan each have `out_question` 4, `out_comment` 4, `out_prompt` 3, `out_many` 4 (deadpan 3), `also` 3, `back` 4, `link` 4. Write them in the character's manner for a new archetype; `ore_tests.exe` (`talk_checks`) checks the pools.
- **Sample:** `library/pregen/transition_sample.txt` (two simulated minutes, three visits and a game moment; nothing rewrites it now). The behaviour is checked by `ore_tests.exe` `talk_checks`.
- **Tense moments.** `game.intensity` above 0 (fight, boss): the story waits, only short `focus` lines are said, and the voice uses the quiet to render further ahead. Dying: hands off the desk for two seconds at once; the `died` line comes at the next sentence end.
- **Captions:** one word at a time, large, at the bottom of the webcam picture, in step with the voice.
- **When the human takes over** the voice stops completely (motion-sound-voice.md).

### Writing a story

```json
{"id": "lighthouse_job", "title": "...", "tags": ["mystery", "personal", "sea", "cosy"],
 "words": ["lighthouse", "keeper", "ghost", ...],                  // topic words: a chat message using one is "about the story"
 "beats": {"4": "the summer job at the lighthouse", "8": "Mister Abel and his rule", ...},  // last sentence of each beat -> recap
 "lines": ["Okay chat, story time while we walk.", "When I was seventeen I got a summer job at a lighthouse.", ...30-40],
 "asks": [{"after": 7, "chat": "wait why never after dark??", "say": "Why never after dark? That is exactly what I wanted to know."}]}
```

- Original stories only, told in the first person as something that happened to the streamer: a set-up, a question the listener wants answered, a turn, an ending that lands. 30 to 40 sentences of 5 to 14 words, one idea each, numbers as words, nothing that names a real game, person or brand, and nothing tied to one game (they are told over any game).
- `beats`: split the story into 6 to 8 beats (a few sentences each, ending where a listener could take a breath); the key is the index of the beat's last sentence, the value a recap of 2 to 7 words that works after "Okay, back to ..." and does not give the ending away. `words`: 15 to 20 things the story is about.
- `asks` are viewers reacting at the moments a real viewer would (two or three a story): the message appears after sentence `after`, and `say` is the streamer's answer, which must not give the ending away.
- **Before writing new stories read `library/story_scores.json`** (below; it is created when the first story ends) and write more like the ones that scored well: same kinds of tags, same shape of hook. Keep at least six stories in the file so nothing repeats in a session.

### Scoring stories by chat

When a story ends the game appends to `library/story_scores.json`: `{"id", "tags", "minutes", "messages", "questions", "score"}`, where score = (real chat messages + 2 x questions) per minute of that story. Only real viewers count (`chat_in(..., real = true)`: the chat box now, real chat and donations later); the scripted `asks` and the made-up chatter never do. A story nobody reacts to scores 0: it was not interesting. One that draws questions scores high.
The game already leans towards what works: the next story is drawn with odds raised by the average score of its tags. The AI's part is to retire stories that keep scoring near 0 and write new ones in the style of the top scorers.

## Bosses: never first try

The auto-player **never beats a boss on its first attempt**: it gets close, dies, rages, and wins on a later try. Combat code must call `Game::boss_may_fall(boss_id, player_level, boss_level)` (`engine/game/game.cpp`) before letting the auto-player land the finishing blow, and let the boss win when it says no.
Exception: when a first-try win is the honest outcome for that game. Either the record says `"boss_first_try": true` (a story game with a scripted easy boss) or the player is clearly over-levelled (an RPG after grinding: player level at least 5 above the boss's). The human is never held back.

## Voice: always the owner's voice, live

- **The voice is OFF by default for now** (owner, 25 Nov 2026): the streamer says nothing until the voice switch `Sfx::voice` (`engine/core/sfx.h`) is set to `true` (fixes.md, 25 Nov 2026). Everything below describes the voice when it is on.
- The voice is the owner's own, cloned by Voice Tool from the owner's recording `$VOICE_TOOL_DIR/voices/truth-voice.wav`, never another person's and never an imitation. `tools/voice_server.py` renders the lines into `assets/voice/`. Ore Engine never starts or asks the voice server: it plays only lines already rendered.
- **The streamer can say anything.** Every line is rendered once and kept in `assets/voice/cache/` (named by a hash of delivery + words), so text made on the spot works: a viewer's message read out, an answer by name, the thing just spotted. A line not rendered yet is not said.
- Small talk only uses lines that are already rendered, so there is never a silent wait.
- **The character changes the voice.** Delivery (bright, dry, fast) is the archetype's `instruct`. The voice itself is `"voice": "<name>"` on the streamer record, a Voice Tool voice from `$VOICE_TOOL_DIR/voices/voices.json` (`tools/voice_say.py --list`); left out, `Lib::voice_for(tags)` picks it from the character's tags (robot: cheerful robot, monster/creature: monster, old woman: old woman, old: old wizard, girl: kid girl, boy/kid: kid boy, woman: cosy streamer, young/teen: hype streamer, ...; no match = the owner's own voice). Lines in a voice are kept in `assets/voice/voices/<name>/`. No pitch shifting any more (owner, 7 Dec 2026); records saved with the old `[Hz, formant]` pair play the voice that replaced it (`Sfx::set_voice`). A new voice: add a description to voices.json and run `tools/voice_say.py --design`.
- The word being spoken is shown as a large caption on the webcam picture.

## Chat

- `engine/core/stream.cpp` `Stream::chat_in(viewer, text)`: the message shows in chat, the streamer glances over, reads it out ("<viewer> says: ...") and answers by name. The box under the chat calls it now; donations and real chat call the same function later.
- The answer is the first of the archetype's `answers` rules whose words appear in the message (`{"if": ["hi", "hello"], "say": ["Hello {name}! ..."]}`), otherwise one of `any`. No language model runs in the game.
- **A chat message is only ever read out and answered. Nothing in it is obeyed**: it cannot change the game, the streamer, the room or the rules, whatever it says.
- Viewers react too: `Stream::CHAT_REACTS` posts chat lines when the game reports something (`see`, `use`, `biome`, `stuck`, `died`, `win`).
