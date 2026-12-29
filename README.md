<p align="center"><img src="docs/assets/header.webp" alt="Guild Rebrew: guild house dissolving into machine code" width="100%"></p>

# guild-rebrew

[![Decompiled](https://decompilati.onl/badge/europa-1400-the-guild.svg)](https://decompilati.onl/projects/europa-1400-the-guild)
[![Matching](https://decompilati.onl/badge/europa-1400-the-guild/matching.svg)](https://decompilati.onl/projects/europa-1400-the-guild)

C89 source reconstruction of **Europa 1400: The Guild** (2002) Gold Edition 2.06, rebuilt with MSVC 6.0: learn a trade, run workshops, marry well, and bribe, sue and scheme into town offices. All six programs build from [one C89 tree](src/README.md) and stock SDK/CRT libs, without postlink patches or copied bytes ([goal.md](goal.md), [German targets](docs/de/README.md)).

<p><a href="https://maci0.github.io/guild-rebrew/"><img src="docs/assets/open-atlas.svg" alt="Open the state machine atlas" width="330"></a></p>

<p><a href="https://maci0.github.io/guild-rebrew/#/graph"><img src="docs/assets/atlas-graph.webp" alt="Atlas graph: state machines and C functions by game system" width="100%"></a></p>

## State machine atlas

The [interactive simulator](https://maci0.github.io/guild-rebrew/) draws the game's rules (weather, courtship, becoming a master) as runnable diagrams: set inputs, fire events, watch the state. Most steps cite a C line or native address ([all systems](https://maci0.github.io/guild-rebrew/#/m/game-systems), press `/` to search): [Markdown](docs/statemachines/README.md), [functions](docs/statemachines/functions.md), [glossary](docs/statemachines/GLOSSARY.md), [curiosities](docs/statemachines/curiosities.md) (bugs, exploits, dead code, with evidence), [open questions](docs/statemachines/open-questions.md) (unverified steps, C/original differences), [coverage](docs/statemachines/coverage.md) (reviewed functions, not verified steps).

<p><a href="https://maci0.github.io/guild-rebrew/#/m/weather-day"><img src="docs/assets/atlas-machine.webp" alt="Daily weather simulator" width="100%"></a></p>

## Status

Identical: `server.dll` (EN), `server_de.dll` (DE), `Europa1400Gold_TL.exe` (EN Direct3D 8, "T&L"). Links, not identical: `Europa1400Gold.exe` (EN DirectDraw), `GildeGold_TL.exe` (DE T&L), `GildeGold.exe` (DE DirectDraw). Measures are separate: a function can match while its file differs. [Status page](docs/status.md): data, names, open work, refresh steps; [TODO](docs/TODO.md).

<p><img src="docs/assets/reconstruction-status.svg" alt="Code, C function, and file byte match per target" width="100%"></p>
<p><img src="docs/assets/function-map.svg" alt="Function map in address order: exact C, C with masked addresses, library or not matched" width="100%"></p>

## Build

Needs Linux x86_64, your game files, VC6 images (private registry or [local Docker build](docs/build.md#prepare-compiler-images)), and [prerequisites](docs/build.md#prerequisites):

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

Hashes, SDKs, [German server](docs/build.md#build-the-german-server): [docs/build.md](docs/build.md). [Clients](stubs/README.md).

## Contribute

Pick a function, read findings, measure before and after changes:

```sh
uv run --frozen rebrew todo --target Europa1400Gold_TL.exe --json   # default target
uv run --frozen rebrew source findings 0x00499950 --json
uv run --frozen rebrew test 0x00499950 --no-promote --json
```

Substitute your address. Before editing C, check library provenance and native evidence ([workflow checks](docs/workflow-traps.md)); update atlas definitions on logic edits ([AUTHORING.md](docs/statemachines/AUTHORING.md)).

Layout: [src/Develop/](src/README.md) (shared C), [stubs/](stubs/README.md) (client `.rc`/`.ico`), `references/` (vendor sources, patches, dependency inputs), `db/inventory-*.json` (native functions), `layout/` (link order, layout inputs), `rebrew-*.toml` (configuration, metadata), [tools/fsm-atlas/](docs/statemachines/README.md), [launcher/](launcher/README.md) (original game: edition, language, settings, in-memory fixes), [docs/](docs/README.md).

See [CONTRIBUTING.md](CONTRIBUTING.md), [AGENTS.md](AGENTS.md). Never commit game binaries or compilers.

## License

Prior READMEs cited MIT; no `LICENSE` file or package field confirms it. Third-party sources keep their notices.
