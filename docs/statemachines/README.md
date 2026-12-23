# Game state machine atlas

Every state machine, dispatcher and sequenced flow recovered from the game
binaries, from process lifecycle down to single flags. Scope is the game's
code under `src/Develop/`.

**[Interactive simulator](https://maci0.github.io/guild-rebrew/)** · **[Knowledge graph](https://maci0.github.io/guild-rebrew/#/graph)** · [Coverage](coverage.md) · [Function index](functions.md) · [Open questions](open-questions.md) · [Curiosities](curiosities.md) · [Glossary](GLOSSARY.md) · [Authoring guide](AUTHORING.md)

![Atlas](svg/atlas.svg)

1430 machines, 7846 states, 16687 transitions. 5107 of 5107 source files and native functions ruled on (100.0%).

Each machine page has a rendered SVG, a Mermaid chart, and tables of states,
transitions, events, variables and sources. The simulator runs the same
definitions: set inputs and internal variables, fire events, and watch the
state, outputs and called functions.

## Top of the hierarchy

```mermaid
flowchart LR
    game_systems["All systems of the game"]
    game_client["The game from start to exit"]
    game_server["The game server from start to exit"]
    engine3d_overview["3D engine overview"]
    actions_overview["Actions (Handlungen) overview"]
    characters_overview["Characters overview"]
    app_overview["Client program overview"]
    commands_overview["Command system overview"]
    ai_overview["Computer players overview"]
    crafts_overview["Crafts overview"]
    cutscenes_overview["Cutscenes overview"]
    events_overview["Event scripts overview"]
    game_rules_overview["Game rules overview"]
    server_overview["Game server overview"]
    lobby_overview["Multiplayer lobby overview"]
    network_overview["Network overview"]
    offices_overview["Offices and court overview"]
    plants_overview["Plants overview"]
    runtime_overview["Runtime services overview"]
    loadsave_overview["Saving and loading overview"]
    audio_overview["Sound and music overview"]
    ui_overview["User interface overview"]
    game_core_overview["World records overview"]
    game_systems --> engine3d_overview
    game_systems --> actions_overview
    game_systems --> characters_overview
    game_systems --> app_overview
    game_systems --> commands_overview
    game_systems --> ai_overview
    game_systems --> crafts_overview
    game_systems --> cutscenes_overview
    game_systems --> events_overview
    game_systems --> game_rules_overview
    game_server --> server_overview
    game_systems --> lobby_overview
    game_systems --> network_overview
    game_systems --> offices_overview
    game_systems --> plants_overview
    game_systems --> runtime_overview
    game_systems --> loadsave_overview
    game_systems --> audio_overview
    game_systems --> ui_overview
    game_systems --> game_core_overview
    click game_systems "machines/app/game-systems.md"
    click game_client "machines/app/game-client.md"
    click game_server "machines/server/game-server.md"
    click engine3d_overview "machines/engine3d/engine3d-overview.md"
    click actions_overview "machines/actions/actions-overview.md"
    click characters_overview "machines/characters/characters-overview.md"
    click app_overview "machines/app/app-overview.md"
    click commands_overview "machines/commands/commands-overview.md"
    click ai_overview "machines/ai/ai-overview.md"
    click crafts_overview "machines/crafts/crafts-overview.md"
    click cutscenes_overview "machines/cutscenes/cutscenes-overview.md"
    click events_overview "machines/events/events-overview.md"
    click game_rules_overview "machines/game-rules/game-rules-overview.md"
    click server_overview "machines/server/server-overview.md"
    click lobby_overview "machines/lobby/lobby-overview.md"
    click network_overview "machines/network/network-overview.md"
    click offices_overview "machines/offices/offices-overview.md"
    click plants_overview "machines/plants/plants-overview.md"
    click runtime_overview "machines/runtime/runtime-overview.md"
    click loadsave_overview "machines/loadsave/loadsave-overview.md"
    click audio_overview "machines/audio/audio-overview.md"
    click ui_overview "machines/ui/ui-overview.md"
    click game_core_overview "machines/game-core/game-core-overview.md"
```

## Slices

| Slice | Machines | States | Transitions | Overview |
| --- | ---: | ---: | ---: | --- |
| [actions](machines/actions/README.md) | 196 | 964 | 2207 | [Actions (Handlungen) overview](machines/actions/actions-overview.md) |
| [ai](machines/ai/README.md) | 152 | 987 | 1912 | [Computer players overview](machines/ai/ai-overview.md) |
| [app](machines/app/README.md) | 37 | 311 | 603 | [Client program overview](machines/app/app-overview.md) |
| [audio](machines/audio/README.md) | 20 | 96 | 275 | [Sound and music overview](machines/audio/audio-overview.md) |
| [characters](machines/characters/README.md) | 41 | 184 | 474 | [Characters overview](machines/characters/characters-overview.md) |
| [commands](machines/commands/README.md) | 46 | 374 | 835 | [Command system overview](machines/commands/commands-overview.md) |
| [crafts](machines/crafts/README.md) | 16 | 76 | 239 | [Crafts overview](machines/crafts/crafts-overview.md) |
| [cutscenes](machines/cutscenes/README.md) | 47 | 289 | 482 | [Cutscenes overview](machines/cutscenes/cutscenes-overview.md) |
| [engine3d](machines/engine3d/README.md) | 160 | 636 | 1361 | [3D engine overview](machines/engine3d/engine3d-overview.md) |
| [events](machines/events/README.md) | 21 | 143 | 300 | [Event scripts overview](machines/events/events-overview.md) |
| [game-core](machines/game-core/README.md) | 32 | 209 | 365 | [World records overview](machines/game-core/game-core-overview.md) |
| [game-rules](machines/game-rules/README.md) | 87 | 552 | 1419 | [Game rules overview](machines/game-rules/game-rules-overview.md) |
| [loadsave](machines/loadsave/README.md) | 12 | 140 | 248 | [Saving and loading overview](machines/loadsave/loadsave-overview.md) |
| [lobby](machines/lobby/README.md) | 12 | 74 | 123 | [Multiplayer lobby overview](machines/lobby/lobby-overview.md) |
| [native](machines/native/README.md) | 0 | 0 | 0 |  |
| [network](machines/network/README.md) | 9 | 41 | 95 | [Network overview](machines/network/network-overview.md) |
| [offices](machines/offices/README.md) | 32 | 187 | 365 | [Offices and court overview](machines/offices/offices-overview.md) |
| [plants](machines/plants/README.md) | 5 | 24 | 45 | [Plants overview](machines/plants/plants-overview.md) |
| [runtime](machines/runtime/README.md) | 43 | 198 | 580 | [Runtime services overview](machines/runtime/runtime-overview.md) |
| [server](machines/server/README.md) | 21 | 126 | 234 | [Game server overview](machines/server/server-overview.md) |
| [ui](machines/ui/README.md) | 441 | 2235 | 4525 | [User interface overview](machines/ui/ui-overview.md) |
| [unassigned](machines/unassigned/README.md) | 0 | 0 | 0 |  |

## Regenerate

```sh
cd tools/fsm-atlas && bun install --frozen-lockfile
bun run check    # definitions valid, every file ruled on
bun run build    # Markdown, SVG, coverage and tools/fsm-atlas/dist/
```

Edit only `data/`, `coverage/*.json`, `native.json`, `glossary.json` and `curiosities.json`. Everything else here is generated.
