# Guild Rebrew

A C89 reconstruction of Europa 1400: The Guild. The goal is to recover one
shared source tree and reproduce the raw MSVC6 builds of the English and German
editions. The targets are the English `server.dll`, `Europa1400Gold_TL.exe`
(GoldTL), and `Europa1400Gold.exe` (Gold), plus the German v2.06
`GildeGold_TL.exe` and `server_de.dll`.
[Reconstruction objective](goal.md) · [German targets](docs/de/README.md)

<a id="get-started"></a><a id="build-and-compare"></a><a id="4-build-the-compiler-images"></a><a id="5-compile-serverdll-with-cmake"></a><a id="6-compare-the-result-with-the-original"></a><a id="work-together"></a><a id="1-install-and-check-build-dependencies"></a><a id="2-clone-and-create-the-python-environment"></a><a id="3-supply-the-original-server-dll"></a><a id="reference-provenance"></a>

## Start here

- Build and compare the [English server.dll](docs/build.md#build-the-server) or [German v2.06 server.dll](docs/build.md#build-the-german-server) with your own copy of the game.
- [Build the client comparison scaffolds](stubs/README.md).
- [Choose a reconstruction task](docs/TODO.md) and read the [project rules](AGENTS.md).
- [Find contributor guides, research and release notes](docs/README.md).

## Reconstruction status

Both server DLLs match their shipped files byte for byte. The English DLL is
286,720 bytes and the German v2.06 DLL is 266,240 bytes. The German raw link
matches all 249 game functions and all 65 compiled library functions. All
58,524 initialized data bytes are verified, and all 674 tracked data records
are at their original addresses. LINK reproduces the 61,236-byte virtual
`.reloc` section directly. [How discarded functions determined its size](docs/de/decisions.md#german-server-file-identity)

The December 5 snapshot records C matches for 4,476 of 5,257 functions in
English GoldTL, 3,272 of 4,414 in English Gold, and 3,858 of 4,851 in German
GoldTL. Both English client builds still use placeholders. The German client
has stored function verdicts and no raw build in this comparison. [Current work](docs/TODO.md)

Code accounting includes libraries and padding. C function matches count object
`EXACT`, linked `EXACT` and `RELOC` for game functions, excluding whole-function
assembly.

### Reconstruction metrics

![Code-byte accounting, C function matches and raw-file comparison for each target](docs/assets/reconstruction-status.svg)

### Function map

![Address-ordered function map marking C matches, libraries, assembly and unfinished functions](docs/assets/function-map.svg)

### Data verification

![Verified initialized data bytes, verified data records and exact placement](docs/assets/data-verification.svg)

<details>
<summary>Refresh status graphics</summary>

Keep sources and metadata stable during the refresh. The function map checks the
snapshot against live project state.

```sh
mkdir -p .scratch
uv run --frozen rebrew status --all-targets --json > .scratch/status.json
uv run --frozen rebrew coverage progress-svg .scratch/status.json --mode summary --output docs/assets/reconstruction-status.svg
uv run --frozen rebrew coverage progress-svg .scratch/status.json --mode map --output docs/assets/function-map.svg
uv run --frozen rebrew coverage progress-svg .scratch/status.json --mode data --output docs/assets/data-verification.svg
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
