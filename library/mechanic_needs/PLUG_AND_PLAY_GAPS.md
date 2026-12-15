# Plug-and-play mechanics gaps

The audit used 358 per-game needs records and 103 source inventories in this checkout. Their identifiers have different levels of detail. For example, a game can request `results-screen` while its existing implementation is indexed under a mission or UI module. The rows below were checked against runtime code.

| Mechanic | Current coverage | Shared implementation |
|---|---|---|
| Secret discovery count | Implemented in this slice. Fixed-level triggers, screen actions, and block-world flag reads share one counter. | The level record declares discovery flags. HUD widgets, mission results, and the level bonus use those flags. |
| End-of-level results | Missions show time, kills, damage and secrets. The level bonus gives points. Item completion and par-time comparison still lack a shared results panel. | Use the existing HUD and results system with common per-level statistics. |
| Air jumps | Platformer, traverse, ordinary walking, and block worlds accept `"air_jump": {"count": 1, "height": 0.8}`. `"air_jump": false` disables extra jumps. | Human input and the auto-player share the jump budget. Walking and block worlds keep spent charges through live-rebuild restoration. |
| Fall damage | `"fall_damage": {"safe_distance": 3.5, "damage_per_unit": 1.0}` enables configurable landing damage. Use `false` to opt out. | Walking mover collisions and block worlds share the damage calculation. Use scenario-specific thresholds where documented. |
| Armour | Survival is shared, but its equipment mitigation reads the block inventory. Tactical mode has its own armour path. | Apply mitigation through the shared damage path and leave equipment durability and armour pickups to their respective units. |
| Triggers | The trigger table skips the block world. Its rules include position and camera checks as well as mode-independent flags, timers, and events. | Route common conditions through shared state and pass the active world's body and camera to spatial conditions. |
| Enemy wake on nearby noise | The fixed-level trial calls for gunshots that wake enemies. Guns and the creature alert logic lack a shared noise channel for this. | Use a generic noise event with a position and radius so footsteps, impacts, and weapons can feed the same awareness rule. |

## Choose mechanics in a scenario

See [the complete overlay inventory](MECHANIC_OVERLAYS.md) for the catalogue IDs, their presets, shared record fields, and declared dependencies. Put `mechanic_overlays` on a game record or its level file. The engine applies the entries in list order before setting up the game.

```json
{
  "mechanic_overlays": [
    {"id": "economy", "patch": {"economy": {"resources": {"money": {"start": 35}}}}},
    {"id": "double-jump", "defaults": false, "patch": {"air_jump": {"count": 1, "height": 0.8}}},
    {"id": "damage-numbers", "enabled": false}
  ]
}
```

An enabled entry starts with its `any` preset, adds a named preset when you specify `preset`, and applies your `patch` last. The game's genre label plays no part in that choice. Use `defaults: false` for a fully authored configuration. Object keys merge recursively. Presets append unique list entries to the scenario's lists. An explicit patch replaces the lists and scalar values it names. Use `append_items` for entities owned by one overlay, such as checkpoints, pickups, and doors. Those items can be added or removed while preserving the level's other geometry. The first enabled entry in a declared clash group takes precedence. The worker log reports invalid selections.

To switch off a mechanic added by an overlay, remove the entry or set `enabled: false`. Keep fields owned by that mechanic in its overlay so reloading the original record can leave them out. Fields supplied by the base record, another overlay, or the runtime still take effect. For the air-jump example, configure a platformer or traversal mover in the scenario. Each mechanic still needs its underlying runtime systems, which are listed under declared needs where the catalogue identifies them.

## Named title coverage

Run `python -B tools/audit_title_mechanics.py --out engine/run/title-mechanics` to produce one row per named title. Each row includes individual requirements, source parameters, the catalog mapping when known, notes on inputs and AI use, and the saved record's selected overlays. It distinguishes a breakdown from title tags, and a saved scenario from a title without one.

Every title resolves to an authored record or an original starter scenario. The generated records live in `library/title_scenarios.json` and are rebuilt by `python -B tools/build_title_scenarios.py`. An authored record in `library/prompts.json` takes precedence. Save title-specific parameter changes in the authored record so regenerating the starter list preserves them.

Starter scenarios select catalog presets that fit the scenario and use an original play area or an existing prototype system. The generated file records mechanics needing an adapter, missing settings, and conflicts separately from active overlays. The per-title report also tracks requirements with no catalogue mapping.

The four authored titles currently have these independently selectable settings.

| Saved prompt | Selections |
|---|---|
| `minecraft` | Swimming for the player and auto-player, plus navigation for hostile creatures. |
| `ratchet and clank` | One extra 1 m jump, gliding with a 1.5 m/s fall cap and 5 m/s travel speed, melee, and the placed boss. The existing misspelled alias has the same selections. |
| `valorant` | Existing weapons, team bot settings, and navigation settings. |
| `slay the spire` | Existing deck rules shared by the UI and auto-player, with enemy actions driven by their deck-run data. |

`OreEngine.exe --sim title_rollout` checks the starter records through normal title resolution and game setup, and disables each overlay in turn at the configuration layer. `OreEngine.exe --sim title_overlays "<saved prompt>"` checks the live state with each authored overlay disabled in turn. Missing player art falls back to the cadet. Missing creature art falls back to the built-in humanoid while retaining the creature kind's logic.

## Enable secret tracking

Set `secrets` to a list of discovery flag IDs on any game record. Each distinct flag counts once. Discoveries can come from normal flag setters, such as a zone trigger, or from a UI action such as `discover_secret loft`.

```json
{
  "secrets": ["loft", "alcove"],
  "ui": {
    "hud": [{"kind": "label", "text": "SECRETS {secrets_found}/{secrets_total}", "at": [4, 20]}],
    "end": ["secrets_found", "secrets_total"]
  },
  "triggers": [
    {"id": "find_loft", "when": {"enter": [0, 0, -4]}, "do": [{"set": "loft"}]}
  ]
}
```

The example's zone trigger applies to walking levels. A screen-mode record can use `{"do": "discover_secret loft"}` on a menu action. In a block world, use an existing flag producer. The counter follows the game's normal flag save and restore behavior. Remove `secrets` to disable the record-level counter. Mission records can still declare a separate `mission.secrets` list.
