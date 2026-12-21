# ![Guild Rebrew](docs/assets/guild-rebrew.png)

A C89 reconstruction of Europa 1400: The Guild. The goal is to recover one
shared source tree and reproduce the raw MSVC6 builds of the English and German
editions. The targets are the English `server.dll`, `Europa1400Gold_TL.exe`
(GoldTL), and `Europa1400Gold.exe` (Gold), plus the German v2.06
`GildeGold_TL.exe`, `GildeGold.exe` and `server_de.dll`.
[Reconstruction objective](goal.md) · [German targets](docs/de/README.md)

<a id="get-started"></a><a id="build-and-compare"></a><a id="4-build-the-compiler-images"></a><a id="5-compile-serverdll-with-cmake"></a><a id="6-compare-the-result-with-the-original"></a><a id="work-together"></a><a id="1-install-and-check-build-dependencies"></a><a id="2-clone-and-create-the-python-environment"></a><a id="3-supply-the-original-server-dll"></a><a id="reference-provenance"></a>

## Start here

- Install the [build prerequisites](docs/build.md#prerequisites), run `make setup`, and the [SDK inputs](docs/build.md#sdk-inputs) your target needs.
- Build and compare the [English server.dll](docs/build.md#build-the-server) or [German v2.06 server.dll](docs/build.md#build-the-german-server) with your own copy of the game.
- [Build the client comparison scaffolds](stubs/README.md).
- [Choose a reconstruction task](docs/TODO.md) and read the [project rules](AGENTS.md).
- Explore the game logic in the [state machine atlas](https://maci0.github.io/guild-rebrew/). [How to use and update it](#state-machine-index).
- [Find contributor guides, research and release notes](docs/README.md).

## Reconstruction status

The English and German server references are 286,720 and 266,240 bytes.
The German link reproduces its 61,236-byte virtual `.reloc` section directly.
[German server file identity](docs/de/decisions.md#german-server-file-identity)

The English client scaffolds still use placeholders. Raw-file scores compare
the configured build artifacts at original offsets. [Current work](docs/TODO.md)

Code accounting includes libraries and padding. C matches count object
`EXACT`, linked `EXACT` and `RELOC`, excluding whole-function assembly.

### Reconstruction metrics

![Code-byte accounting, C function matches and raw-file comparison for each target](docs/assets/reconstruction-status.svg)

### Function map

![Address-ordered function map marking C matches, libraries, assembly and unfinished functions](docs/assets/function-map.svg)

### Data verification

![Verified initialized data bytes, verified data records and exact placement](docs/assets/data-verification.svg)

### Outstanding work

![Function stubs and incomplete matches, unverified data, and explicit extern declaration counts](docs/assets/outstanding-work.svg)

The extern panel counts explicit declarations in tracked `src/` files.
Names without a definition there may be supplied by libraries, the SDK, or scaffolds.

### Naming coverage

![Named, generated and unnamed function and data counts by target](docs/assets/catalog-naming.svg)

![Source variable and parameter counts by placeholder pattern](docs/assets/variable-naming.svg)

Function counts use the non-library catalog. Data counts use `rebrew data status`.
Source counts cover parsed declarations in tracked C files and headers under
`src/`, excluding extern-only declarations and prototype parameters.
Placeholder patterns include `g_00401234`, `local_10`, `uVar1`, `param_1`, and `a2`.
[Naming conventions](docs/naming_conventions.md)

<details>
<summary>Refresh status graphics</summary>

Install the repository's pre-push hook once per checkout:

```sh
install -m 755 .githooks/pre-push "$(git rev-parse --git-path hooks/pre-push)"
```

A push of the checked-out branch refreshes the snapshot from local project
inputs and stops if the generated files need a commit. Supply the reference
binaries and current raw builds for file comparisons.
To refresh before committing, run:

```sh
uv run --frozen python scripts/refresh_readme_status.py
```

</details>

## Work on a function

```sh
uv run --frozen rebrew todo --target Europa1400Gold_TL.exe --json
uv run --frozen rebrew source findings 0x00499950 --json
uv run --frozen rebrew test 0x00499950 --no-promote --json
```

Use the selected function's address in the last two commands. Check library
attribution and native evidence before editing C. GoldTL is the default target.
Pass `--target <name>` to work on another target listed above.
[Reconstruction workflow](docs/workflow-traps.md)

## State machine index

The [state machine atlas](https://maci0.github.io/guild-rebrew/) documents the
game logic as state diagrams you can run. To find a machine:

- **By topic:** open [All systems of the game](https://maci0.github.io/guild-rebrew/#/m/game-systems) and follow the sub-machines, or press `/` to search machines, functions and states.
- **By C function:** use the [function index](docs/statemachines/functions.md), which links each cited function to its machines.
- **In the repository:** start at the [Markdown edition](docs/statemachines/README.md). Terms are in the [glossary](docs/statemachines/GLOSSARY.md).

On a machine page, set inputs and fire events under Simulate. Copy link shares
the current state. Check the notes before relying on a machine: the
[coverage](docs/statemachines/coverage.md) percentage counts files with a
ruling, not verified steps. [Open questions](docs/statemachines/open-questions.md) lists
unverified parts and places where the C source differs from the native code.
[Curiosities](docs/statemachines/curiosities.md) lists bugs, exploits, dead code
and odd design found in the game code, each with the code that shows it.

When a source change alters game logic, update the machine in
`docs/statemachines/data/` and, for a new C file, add its ruling in
`docs/statemachines/coverage/` ([authoring guide](docs/statemachines/AUTHORING.md)).
Then, with [Bun](https://bun.sh/) installed:

```sh
cd tools/fsm-atlas
bun install --frozen-lockfile
bun run refs     # after C edits are committed: move file.c:line references
bun run check    # validate definitions and list files without a ruling
bun run build    # regenerate Markdown, SVGs, coverage and dist/
python3 -m http.server -d dist    # preview the site
```

Commit the changed definitions with the regenerated files. A push to `main`
publishes the site. The workflow fails, and the live site stays unchanged, while
a definition is invalid or a likely state machine file (one with a `switch`, a
state-like write or a step-like name) has no ruling.

<a id="project-map"></a>

## Project layout

| Path | Purpose |
| --- | --- |
| [src/Develop/](src/README.md) | Shared C sources |
| [stubs/](stubs/README.md) | Client comparison placeholders |
| `references/` | Vendor sources, patches and dependency inputs |
| `db/inventory-*.json` | Native function inventories |
| `layout/` | Link order and layout inputs |
| `rebrew-*.toml` | Project configuration and managed metadata |
| [tools/fsm-atlas/](docs/statemachines/README.md) | State machine atlas generator and site |
| [docs/](docs/README.md) | Guides, measurements and research |

<a id="optional-coverage-dashboard"></a>

## Optional dashboard

```sh
uv run --frozen --extra dashboard recoverage serve
```

Open the URL printed by the server. The dashboard reads local sources, metadata
and reference binaries. Stored verdicts can predate working-tree edits.

## License

Earlier README versions named MIT. The repository has no LICENSE file or package
license field to confirm those terms. Third-party sources retain their notices.
