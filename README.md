<p align="center"><img src="docs/assets/header.webp" alt="Guild Rebrew: a timber-framed guild house at night, one wing dissolving into green machine code" width="100%"></p>

# guild-rebrew

[![Decompiled](https://decompilati.onl/badge/europa-1400-the-guild.svg)](https://decompilati.onl/projects/europa-1400-the-guild)
[![Matching](https://decompilati.onl/badge/europa-1400-the-guild/matching.svg)](https://decompilati.onl/projects/europa-1400-the-guild)

C89 source reconstruction of **Europa 1400: The Guild** (2002) Gold Edition 2.06, a game of learning a trade, running workshops, marrying well, and bribing, suing and scheming into town offices, rebuilt with MSVC 6.0. All six programs build from [one C89 tree](src/README.md) and stock SDK/CRT libs, without postlink patches ([goal.md](goal.md), [German targets](docs/de/README.md)).

<p><a href="https://maci0.github.io/guild-rebrew/"><img src="docs/assets/open-atlas.svg" alt="Open the state machine atlas" width="330"></a></p>

[Docs](docs/README.md), [TODO](docs/TODO.md)

<p><a href="https://maci0.github.io/guild-rebrew/#/graph"><img src="docs/assets/atlas-graph.webp" alt="Atlas graph of state machines and C functions, colored by game system" width="100%"></a></p>

## State machine atlas

The [interactive simulator](https://maci0.github.io/guild-rebrew/) draws the game's rules (weather, courtship, becoming a master) as diagrams: set inputs, fire events, watch the state change. Most steps cite a C line or native address ([all systems](https://maci0.github.io/guild-rebrew/#/m/game-systems), press `/` to search): [graph](https://maci0.github.io/guild-rebrew/#/graph), [Markdown](docs/statemachines/README.md), [functions](docs/statemachines/functions.md), [glossary](docs/statemachines/GLOSSARY.md), [curiosities](docs/statemachines/curiosities.md) (bugs, exploits, dead code, with evidence), [open questions](docs/statemachines/open-questions.md) (unverified steps, differences between C and original), [coverage](docs/statemachines/coverage.md) (counts ruled functions, not verified steps).

<p><a href="https://maci0.github.io/guild-rebrew/#/m/weather-day"><img src="docs/assets/atlas-machine.webp" alt="Daily weather state machine simulator" width="100%"></a></p>

## Status

Identical: `server.dll` (EN), `server_de.dll` (DE), `Europa1400Gold_TL.exe` (EN D3D8). Links, not identical: `Europa1400Gold.exe` (EN DirectDraw), `GildeGold_TL.exe` (DE D3D8), `GildeGold.exe` (DE DirectDraw). Measures are separate: a function can match while its file differs. [Status page](docs/status.md): data, names, open work, refresh steps.

<p><img src="docs/assets/reconstruction-status.svg" alt="Code, C function, and file byte match per target" width="100%"></p>
<p><img src="docs/assets/function-map.svg" alt="Function map in address order: exact C, C with masked addresses, library or not matched" width="100%"></p>

## Build

Needs Linux x86_64, your own game files, VC6 images (private registry or [local Docker build](docs/build.md#prepare-compiler-images)), and [prerequisites](docs/build.md#prerequisites):

```sh
git clone https://github.com/maci0/guild-rebrew.git && cd guild-rebrew
make setup
mkdir -p original/Server && cp /path/to/server.dll original/Server/server.dll
uv run --frozen cmake -G "Unix Makefiles" -S . -B build \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-docker.cmake" \
  -DCMAKE_BUILD_TYPE=Release -DREBREW_DEBUG_INFO=OFF \
  -DREBREW_BUILD_SERVER=ON -DREBREW_BUILD_GOLD=OFF -DREBREW_BUILD_GOLDTL=OFF
uv run --frozen cmake --build build --config Release --parallel "$(nproc)"
cmp original/Server/server.dll build/server.dll   # silent = identical
```

Hashes, SDKs, [German server](docs/build.md#build-the-german-server): [docs/build.md](docs/build.md). Clients: [stubs/README.md](stubs/README.md).

## Contribute

Pick a function, read its findings, and measure it before and after your change:

```sh
uv run --frozen rebrew todo --target Europa1400Gold_TL.exe --json   # default target; pass --target for others
uv run --frozen rebrew source findings 0x00499950 --json
uv run --frozen rebrew test 0x00499950 --no-promote --json
```

Replace the example address. Check library provenance and native evidence before editing C ([workflow checks](docs/workflow-traps.md)); update atlas definitions on logic edits ([AUTHORING.md](docs/statemachines/AUTHORING.md)).

Layout: [src/Develop/](src/README.md) (shared C), [stubs/](stubs/README.md) (client `.rc`/`.ico`), `references/` (vendor sources, patches, dependency inputs), `db/inventory-*.json` (native functions), `layout/` (link order, layout inputs), `rebrew-*.toml` (configuration, metadata), [tools/fsm-atlas/](docs/statemachines/README.md), [launcher/](launcher/README.md) (original-game launcher: edition, language, settings, in-memory bug fixes), [docs/](docs/README.md).

See [CONTRIBUTING.md](CONTRIBUTING.md), [AGENTS.md](AGENTS.md). Never commit game binaries or compilers.

## License

Prior READMEs cited MIT, but no `LICENSE` file or package license field confirms it; third-party sources keep their notices.
