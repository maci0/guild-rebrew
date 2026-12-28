<p align="center">
  <img src="docs/assets/header.webp" alt="Guild Rebrew: a timber-framed guild house at night, one wing dissolving into green machine code" width="100%">
</p>

# guild-rebrew

[![Decompiled](https://decompilati.onl/badge/europa-1400-the-guild.svg)](https://decompilati.onl/projects/europa-1400-the-guild)
[![Matching](https://decompilati.onl/badge/europa-1400-the-guild/matching.svg)](https://decompilati.onl/projects/europa-1400-the-guild)

Learn a trade, run workshops, marry well, and bribe, sue and scheme your way into the town's offices. **Europa 1400: The Guild** came out in 2002. This project reconstructs the C source of its Gold Edition 2.06 and rebuilds the original programs with the compiler of the time, Microsoft Visual C++ 6. Both servers and the English Direct3D client already come out byte for byte identical.

<p><a href="https://maci0.github.io/guild-rebrew/"><img src="docs/assets/open-atlas.svg" alt="Open the state machine atlas" width="330"></a></p>

[Status](#status) · [Build](#build) · [Contribute](#contribute) · [Documentation](docs/README.md) · [Current work](docs/TODO.md)

<p><a href="https://maci0.github.io/guild-rebrew/#/graph"><img src="docs/assets/atlas-graph.webp" alt="The atlas graph: thousands of dots for state machines and C functions, colored and labeled by game system" width="100%"></a></p>

*The game's state machines and C functions in the [atlas graph](https://maci0.github.io/guild-rebrew/#/graph).*

## How the game works

The [state machine atlas](https://maci0.github.io/guild-rebrew/) draws the game's rules as diagrams you can run: how the weather is rolled, what a courtship needs, when an apprentice becomes a master. Set the inputs, fire events and watch the state change. Most steps name the C line or native address behind them.

<p><a href="https://maci0.github.io/guild-rebrew/#/m/weather-day"><img src="docs/assets/atlas-machine.webp" alt="The daily weather roll as a state diagram, with the simulator's events and inputs beside it" width="100%"></a></p>

- Start at [All systems of the game](https://maci0.github.io/guild-rebrew/#/m/game-systems), or press `/` to search machines, functions and states.
- Look up a C function in the [function index](docs/statemachines/functions.md), or read the [Markdown edition](docs/statemachines/README.md) and its [glossary](docs/statemachines/GLOSSARY.md).
- [Curiosities](docs/statemachines/curiosities.md) collects bugs, exploits and dead code, with the evidence.
- [Open questions](docs/statemachines/open-questions.md) lists what is unverified and where the C differs from the original. [Coverage](docs/statemachines/coverage.md) counts reviewed functions, not verified steps.

## Versions

| File | Edition | Rebuilt file |
| --- | --- | --- |
| `server.dll` | English server | Identical |
| `Europa1400Gold_TL.exe` | English client, Direct3D 8 (T&L) | Identical |
| `Europa1400Gold.exe` | English client, DirectDraw | Links, not yet identical |
| `server.dll`, built as `server_de.dll` | German server | Identical |
| `GildeGold_TL.exe` | German client, Direct3D 8 (T&L) | Links, not yet identical |
| `GildeGold.exe` | German client, DirectDraw | Links, not yet identical |

All six build from [one C89 source tree](src/README.md) and stock SDK and C runtime libraries. The linked file is compared as it is, without patches or copied bytes. See the [objective](goal.md) and the [German targets](docs/de/README.md).

## Status

The measures are separate: a function can match while the file around it still differs. The [status page](docs/status.md) adds global data, names and outstanding work, and explains how to refresh the figures.

<p><img src="docs/assets/reconstruction-status.svg" alt="Code bytes, C functions and file bytes that match the original, for each of the six files" width="100%"></p>

<p><img src="docs/assets/function-map.svg" alt="Function map: one block per function in address order, colored by exact C, C with masked addresses, library or not matched" width="100%"></p>

## Build

Requires Linux x86-64, your own copy of the game, and the VC6 compiler images, which come from a private registry or a [local Docker build](docs/build.md#prepare-compiler-images). Install the [prerequisites](docs/build.md#prerequisites), then build and compare the English server:

```sh
git clone https://github.com/maci0/guild-rebrew.git
cd guild-rebrew
make setup
mkdir -p original/Server
cp /path/to/your/server.dll original/Server/server.dll
uv run --frozen cmake -G "Unix Makefiles" -S . -B build \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-docker.cmake" \
  -DCMAKE_BUILD_TYPE=Release -DREBREW_DEBUG_INFO=OFF \
  -DREBREW_BUILD_SERVER=ON -DREBREW_BUILD_GOLD=OFF -DREBREW_BUILD_GOLDTL=OFF
uv run --frozen cmake --build build --config Release --parallel "$(nproc)"
cmp original/Server/server.dll build/server.dll    # no output: identical
```

The [build guide](docs/build.md) has the reference hashes, SDK inputs and the [German server](docs/build.md#build-the-german-server). Clients have [their own recipe](stubs/README.md).

## Contribute

Pick a function, read what is known about it, and measure it before and after your change:

```sh
uv run --frozen rebrew todo --target Europa1400Gold_TL.exe --json
uv run --frozen rebrew source findings 0x00499950 --json
uv run --frozen rebrew test 0x00499950 --no-promote --json
```

Replace the address with your function's. The default target is `Europa1400Gold_TL.exe`; `--target <name>` selects another. Check whether the function belongs to a library, and check the native evidence, before editing C ([workflow checks](docs/workflow-traps.md)).

When an edit changes game logic, update the atlas definitions with it ([authoring guide](docs/statemachines/AUTHORING.md)).

| Path | Purpose |
| --- | --- |
| [src/Develop/](src/README.md) | Shared C sources |
| [stubs/](stubs/README.md) | Client resources (`client.rc`, `client.ico`) and build notes |
| `references/` | Vendor sources, patches and dependency inputs |
| `db/inventory-*.json` | Native function inventories |
| `layout/` | Link order and layout inputs |
| `rebrew-*.toml` | Project configuration and managed metadata |
| [tools/fsm-atlas/](docs/statemachines/README.md) | Atlas generator and site |
| [launcher/](launcher/README.md) | Launcher for the original game: edition, language, settings and bug fixes in memory |
| [docs/](docs/README.md) | Guides, measurements and research |

Start with [CONTRIBUTING.md](CONTRIBUTING.md) and the [project rules](AGENTS.md). Do not commit original game files or compilers.

## License

Earlier README versions named MIT. The repository has no LICENSE file or package license field to confirm those terms. Third-party sources retain their notices.
