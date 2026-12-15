# Plan actors and objects after achievements

Use the [actor and object catalogue](ACTOR_ROSTERS.md) alongside the [achievement catalogue](ACHIEVEMENT_PLANS.md) and [play-time targets](PLAYTIME_TARGETS.md). Finalize the roster after listing the achievements and before designing the map. The standalone tactical maps share the VALORANT roster.

## Build the roster

1. Start with the player, enemies, bosses, rival bots, allies, neutral wildlife and NPCs the scope calls for. Include the interactables, pickups, vehicles, hazards, boards and rule-driven objects they depend on. Use an original Ore design and a stable slot ID for each actor, behavior variant or object.
2. Give each slot a list of required animations or visual states, a list of mechanic IDs and its behavior. Identify the current Ore animation set or model where the breakdown supplies one. Use a shared set where it covers the motions. For a missing motion, name the cue or transition that the build needs, such as attack wind-up, footfall, hit recovery, or gate unlock.
3. Record what the actor decides, what changes its state, and where it can move or act. Use **NA** for scripted, physics-driven or static slots and for titles with no AI beyond the player. A fixed motion or a board rule can still require animations, mechanics and play-space.
4. Bind each achievement with an actor or object requirement to its roster slot IDs and playable sections. Include all distinct variants for goals that ask for every type. For a boss, companion or rare spawn, record the prerequisite, accessible location, encounter or interaction, and result event. Create a planned slot when the achievement names a missing subject and resolve that slot's design before layout.

Link every playable character, NPC, enemy, and boss slot to its [animation record](PRODUCTION_PLANNING_WORKFLOW.md#animation-records-per-actor). Keep each variant's unique moves and each boss phase tied to its own roster entry. A shared motion can serve multiple entries when the answer key says they match.

## NPC behaviour

Describe each NPC in two or three sentences. Who are they, what do they normally do here, and how does meeting them help the player progress? Give them a distinctive attitude, speech pattern and a few local facts they could know. For a background character, record “ambient” as the progression role. They can improvise opinions and small details consistent with their job and surroundings.

For every required task, record the location, prerequisites, player interaction, game event, objective or reward, and the outcome on refusal, repeat visits and reload. Preserve each source interaction in the dialogue graph and quest system. A quest obtained by talking to a character must still be obtainable by talking to them. Write a short playable fallback for each state.

Put the setting in `talk.world` and the public brief in `talk.people.<id>.behaviour`. For example, a ferry keeper could have this brief.

```json
{
  "identity": "Iven keeps the east ferry.",
  "routine": "Checks the ropes every morning and watches the river from the landing.",
  "progression": "Tells travellers the current crossing arrangements.",
  "personality": "Patient with strangers. Describes the weather in boating terms.",
  "knowledge": ["Lives at the east landing", "Knows the local ferry traffic"]
}
```

Keep future reveals in the private game plan. Put facts available now in the active line's `text` and optional `scene`. Gate lines with the graph's usual conditions. The live speaker receives the public brief, setting, active cue, player question and up to three recent exchanges with this speaker. Each encounter starts fresh. The live speaker uses low reasoning effort and has no tools or game-action channel.

During an ordinary conversation, Tab opens a question, Enter sends it and Escape cancels. Give each NPC a few evergreen answers in `behaviour.saved_dialogue`, keyed by likely player questions. A greeting, a description of their work and a local observation give them something personal to say from the first offline session. Keep quest details on the active graph line. Ore first uses a matching authored answer, then a previously saved reply for the same question, character brief, scene and recent conversation. On a miss with API credit available, low-effort Luna answers from the AI-authored brief through the another AI provider API (`tools/npc_reply.py`). Ore keeps up to 2,048 validated replies locally across sessions. If the service cannot answer, the NPC speaks the authored line for the current state. Set `talk.captions` to the game's dialogue-text setting. Every NPC reply uses voice. Player choices remain available in voice-only games.

For a cutscene, record the speaker, intent, required facts, trigger, start time, duration and next beat. Render the line in production and schedule its recorded sound with the scene. For a dialogue graph cue, set `cutscene: true` and put the recorded sound ID in `voice_sound`. Each cue should play its voice once.

Play the quest offer, acceptance and return, then revisit and reload after the reward. Ask an ambient character an unrelated question and try asking for an unearned item. Verify their voice, knowledge boundary and unchanged quest state. Switch speakers and check that each starts fresh. Play each timed cue offline and check its voice and captions against the game's presentation.

## Put the roster into generation

Carry these requirements into the section brief so the layout provides spawn points, valid paths, combat and recovery space, safe NPC interactions, or the right mode and interface. Include the space for every achievement target assigned to the section. Where the catalogue gives an eligible section or flags a slot for review, select the actual section and confirm the dependency before drawing. Check that the same slot exists and can trigger the goal after retry or reload.

The map picture queue (`tools/picture_queue.py`) reads the roster after it reads the achievements. It adds placement requirements for actors and objects tied to the chosen section. For a new prompt, Ore generates the achievement plan first and seeds the actor roster from the [new-game slot rules](../actor_roster_rules.json) and the selected mechanics. The initial slots use `area1`. Refine their behavior, models and positions as the game scope takes shape.

The catalogue carries forward the title breakdowns and proposes extra slots for achievement and mechanic dependencies. Required motions and AI are production specifications. Verify the actual models, navigation, motion timing, and events in Ore when implementing the game.

Read one roster with `python tools/game_plan.py roster <title_or_map_slug>`. After changing achievements or source breakdowns, refresh achievements first, then run `python tools/build_title_rosters.py` (writes `library/title_actor_rosters.json` and ACTOR_ROSTERS.md). Use `python tools/build_title_rosters.py --check` to validate coverage and target references.
