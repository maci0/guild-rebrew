# ![Guild Rebrew](docs/assets/guild-rebrew.png)

C89 reconstruction of Europa 1400: The Guild: one shared source tree reproducing raw MSVC6 builds for English (`server.dll`, `Europa1400Gold_TL.exe` / GoldTL, `Europa1400Gold.exe` / Gold) and German v2.06 (`GildeGold_TL.exe`, `GildeGold.exe`, `server_de.dll`).
[Reconstruction objective](goal.md) · [German targets](docs/de/README.md)

<a id="get-started"></a><a id="build-and-compare"></a><a id="4-build-the-compiler-images"></a><a id="5-compile-serverdll-with-cmake"></a><a id="6-compare-the-result-with-the-original"></a><a id="work-together"></a><a id="1-install-and-check-build-dependencies"></a><a id="2-clone-and-create-the-python-environment"></a><a id="3-supply-the-original-server-dll"></a><a id="reference-provenance"></a>

## Start here

- Install [build prerequisites](docs/build.md#prerequisites), run `make setup`, and supply target [SDK inputs](docs/build.md#sdk-inputs).
- Build and compare [English server.dll](docs/build.md#build-the-server) or [German v2.06 server.dll](docs/build.md#build-the-german-server) against your game copy.
- [Build and compare the clients](stubs/README.md).
- Pick work in [docs/TODO.md](docs/TODO.md) and read [AGENTS.md](AGENTS.md).
- Explore game logic in the [state machine atlas](https://maci0.github.io/guild-rebrew/) ([usage & updates](#state-machine-index)).
- Guides and research: [docs/README.md](docs/README.md).

## Reconstruction status

English server (`server.dll`, 286,720 bytes), German server (`server_de.dll`, 266,240 bytes), and English GoldTL (`Europa1400Gold_TL.exe`, 2,850,888 bytes) reproduce their reference binaries byte for byte from pure C89 and stock SDK/CRT libraries ([German server details](docs/de/decisions.md#german-server-file-identity)).

German GoldTL (`GildeGold_TL.exe`), English Gold (`Europa1400Gold.exe`), and German Gold (`GildeGold.exe`) also link in pure C89 with no `data-layout.s` or `symbol_stubs.c` files remaining, closing the last layout and linker diffs toward byte identity. Raw-file scores compare configured build artifacts at original offsets ([current work](docs/TODO.md)). Code accounting includes libraries and padding; C matches count object `EXACT`, linked `EXACT`, and `RELOC`, excluding whole-function assembly.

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

Function counts use the non-library catalog; data counts use `rebrew data status`. Source counts cover parsed declarations in tracked `src/` C/H files, excluding extern-only declarations and prototype parameters. Placeholder patterns include `g_00401234`, `local_10`, `uVar1`, `param_1`, `a2` ([naming conventions](docs/naming_conventions.md)).

<details>
<summary>Refresh status graphics</summary>

Install the pre-push hook once per checkout:

```sh
install -m 755 .githooks/pre-push "$(git rev-parse --git-path hooks/pre-push)"
```

Pushing refreshes the snapshot from local inputs (requiring reference binaries and current raw builds for file comparisons) and aborts if generated files need committing. Refresh manually:

```sh
uv run --frozen python scripts/refresh_readme_status.py
```

</details>

The startup and world-table names restored from Base v1.01 retain their Gold
and server definitions. See the [source layout notes](docs/source-layout.md#spiel-startup-declarations).

The [runtime storage notes](docs/source-layout.md#allocator-and-script-storage)
describe the restored allocator and script globals.

## Work on a function

```sh
uv run --frozen rebrew todo --target Europa1400Gold_TL.exe --json
uv run --frozen rebrew source findings 0x00499950 --json
uv run --frozen rebrew test 0x00499950 --no-promote --json
```

Substitute the selected function's VA; verify library attribution and native evidence before editing C. Default target is GoldTL; pass `--target <name>` for other targets ([workflow checks](docs/workflow-traps.md)).

## State machine index

The [state machine atlas](https://maci0.github.io/guild-rebrew/) provides runnable game-logic state diagrams:

- By topic: open [All systems of the game](https://maci0.github.io/guild-rebrew/#/m/game-systems) or press `/` to search machines, functions, and states.
- By C function: [function index](docs/statemachines/functions.md).
- In-repo: [Markdown edition](docs/statemachines/README.md) and [glossary](docs/statemachines/GLOSSARY.md).

Under Simulate, set inputs, fire events, and use Copy link to share state. Check notes first: [coverage](docs/statemachines/coverage.md) counts ruled files, not verified steps. See [open questions](docs/statemachines/open-questions.md) (unverified parts and C/native divergences) and [curiosities](docs/statemachines/curiosities.md) (evidenced bugs, exploits, dead code, oddities).

When C edits change game logic, update `docs/statemachines/data/` and (for new C files) add a ruling in `docs/statemachines/coverage/` ([authoring guide](docs/statemachines/AUTHORING.md)). Then with [Bun](https://bun.sh/):

```sh
cd tools/fsm-atlas
bun install --frozen-lockfile
bun run refs     # after committing C edits: update file.c:line references
bun run check    # validate definitions and list unruled files
bun run build    # regenerate Markdown, SVGs, coverage, dist/
python3 -m http.server -d dist
```

Commit definitions with regenerated files. Pushing to `main` publishes the site; the workflow fails (leaving the live site unchanged) if any definition is invalid or a likely state-machine file (`switch`, state-like write, or step-like name) lacks a ruling.

<a id="project-map"></a>

## Project layout

| Path | Purpose |
| --- | --- |
| [src/Develop/](src/README.md) | Shared C sources |
| [stubs/](stubs/README.md) | Client resource inputs (`client.rc`, `client.ico`) and build notes |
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
