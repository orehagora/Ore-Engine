# Ore Engine

Read [AGENTS.md](AGENTS.md) for the repository workflow. For full game-generation requests, delegate the generation session to `ore-fable` using the Agent tool and wait for its final decision. You can also start that workflow directly with `claude --agent ore-fable` from the repository root. Start generation workers in fresh contexts and pass results between them through Fable. Every new game starts with the matching workflow and Ore Matcher, our own local AI ([docs/PLAN_FAST_GAMES.md](docs/PLAN_FAST_GAMES.md#the-matching-workflow-comes-first-owner-14-dec-2026)).

## Code

Never write comments in code. This applies to every agent and every language; put explanations in the commit message or the docs instead.

## Background parts

Every waiting part is tried. A part that cannot be done through the engine API is hidden with `python tools/desk.py hide <id> --why "<reason>"`, so parts never pile up. A `--parts` session takes four jobs at a time; a job it leaves waiting twice is hidden automatically.
