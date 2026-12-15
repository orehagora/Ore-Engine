# Mechanics needed across the breakdowns

Made by `python tools/make_templates.py` (word matching, no model). 446 games.

| Count | Number |
|---|---|
| Distinct mechanics needed (matched ids + unmatched groups) | 8183 |
| Catalogue ids: done | 403 |
| Catalogue ids: partial | 3 |
| Catalogue ids: not done | 0 |
| Not in the catalogue (unmatched groups) | 7777 |
| Unmatched phrases in all | 9625 |
| Templates playable now | 438 |
| Median coverage | 30.0% |

## 40 most needed ids not done

| Id | Status | Base | Games |
|---|---|---|---|
| `status-drag` | partial |  | 7 |
| `danger-warning` | partial |  | 4 |
| `ledge-pull` | partial |  | 1 |

## 60 largest unmatched groups

| Group (normalised words) | Phrases | Games | Nearest id (similarity) |
|---|---|---|---|
| saving | 131 | 131 | `save-slots` (0.50) |
| hud | 95 | 95 | `hud-speedometer` (0.50) |
| death | 27 | 27 | `one-hit-death` (0.50) |
| experience and levels | 25 | 25 | `xp-levels` (0.50) |
| sound | 24 | 24 | `footsteps` (0.50) |
| menus | 21 | 21 | `title-menu` (0.50) |
| ui | 20 | 20 | `None` (0.00) |
| melee | 19 | 19 | `melee-attack` (0.50) |
| modes | 19 | 19 | `photo-mode` (0.50) |
| weapons | 18 | 18 | `weapon-switching` (0.50) |
| map | 16 | 14 | `overworld-map` (0.50) |
| view | 16 | 16 | `side-scroller` (0.50) |
| saving (save slots) | 15 | 15 | `save-slots` (0.50) |
| shield | 15 | 15 | `energy-shield` (0.50) |
| run | 14 | 13 | `auto-run` (0.50) |
| falling | 13 | 13 | `no-fall-damage` (0.50) |
| hud (new mechanic) | 13 | 13 | `hud-speedometer` (0.50) |
| levels | 12 | 12 | `level-based` (0.50) |
| sound (new mechanic) | 12 | 12 | `footsteps` (0.50) |
| rank | 12 | 12 | `None` (0.00) |
| camera | 11 | 11 | `isometric` (0.50) |
| keys | 11 | 11 | `keys-and-doors` (0.50) |
| sound (music ambience) | 10 | 10 | `footsteps` (0.50) |
| weapon classes | 10 | 10 | `weapon-switching` (0.33) |
| controls | 10 | 10 | `air-control` (0.50) |
| gathering | 10 | 10 | `unit-commands` (0.50) |
| gold | 10 | 10 | `None` (0.00) |
| hearts | 10 | 10 | `None` (0.00) |
| items | 10 | 10 | `healing-items` (0.50) |
| movement | 10 | 10 | `vehicle-only` (0.50) |
| skills | 10 | 10 | `skill-tree` (0.50) |
| time | 10 | 10 | `coyote-time` (0.50) |
| water | 10 | 10 | `thirst` (0.50) |
| coins | 9 | 9 | `None` (0.00) |
| grenades | 9 | 9 | `projectiles` (0.50) |
| saving (save and load) | 9 | 9 | `save-slots` (0.50) |
| save points | 9 | 9 | `no-avatar` (0.33) |
| terrain | 9 | 9 | `terrain-forest-burns` (0.33) |
| win | 9 | 9 | `win-by-points` (0.50) |
| bombs | 8 | 8 | `None` (0.00) |
| collisions | 8 | 8 | `push-collision-damage` (0.33) |
| continue | 8 | 8 | `None` (0.00) |
| lighting | 8 | 8 | `torches-light` (0.50) |
| objectives | 8 | 8 | `objective-modes` (0.50) |
| respawn | 8 | 8 | `fall-respawn` (0.50) |
| blueprints | 7 | 7 | `None` (0.00) |
| board | 7 | 7 | `board-world` (0.50) |
| cash | 7 | 7 | `None` (0.00) |
| classes | 7 | 7 | `None` (0.00) |
| experience | 7 | 7 | `xp-levels` (0.50) |
| food | 7 | 7 | `None` (0.00) |
| loot | 7 | 7 | `loot-containers` (0.50) |
| medals | 7 | 7 | `None` (0.00) |
| music | 7 | 7 | `rhythm-notes` (0.50) |
| music and sound | 7 | 7 | `rhythm-notes` (0.33) |
| ranged | 7 | 7 | `enemy-ranged-keep-distance` (0.33) |
| shotgun | 7 | 7 | `None` (0.00) |
| stages | 7 | 7 | `percent-damage` (0.50) |
| autosave | 6 | 6 | `milestone-autosave` (0.50) |
| campaign | 6 | 6 | `relay-look` (0.33) |
