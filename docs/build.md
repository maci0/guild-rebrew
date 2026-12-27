# Build and compare

Both editions build `server.dll`. Set up the shared environment, then follow your edition's recipe.
[English server](#build-the-server) · [German v2.06 server](#build-the-german-server) · [Client comparison builds](../stubs/README.md)

## Prerequisites

Linux x86_64 packages (Debian/Ubuntu):

```sh
sudo apt-get install git cmake make build-essential util-linux pkg-config libjson-c-dev
sudo apt-get install p7zip-full cabextract curl                            # SDK extraction
sudo apt-get install clang clang-format clang-tidy pre-commit shellcheck   # pre-commit hooks
```

Install [uv](https://docs.astral.sh/uv/) and [Crane](https://github.com/google/go-containerregistry/tree/main/cmd/crane) (imports immutable toolchain filesystems into the `unshare` cache), and verify:

```sh
crane version
unshare --user --map-root-user true
```

`unshare` also requires rootless overlayfs, `openat2`, `pidfd_open`, and `close_range` ([toolchain guide](https://github.com/maci0/rebrew/blob/main/docs/TOOLCHAIN.md#experimental-unshare-backend)). The optional Wine loader check requires `wine` and `i686-w64-mingw32-gcc` when the configured runner is Wine. Missing pre-commit hook executables fail commits.

CMake runs pinned tools through `unshare` (`rebrew-project.toml`). The configured PE runner handles compilation/archives (`REBREW_PE_RUNNER` initializes from `REBREW_RUNNER`, defaulting to `wibo`; change an existing build via `-DREBREW_PE_RUNNER=<runner>`). Client links and server export generation/linking use the image's Wine so timestamps match the originals (pinned `wibo` uses current clock, which breaks raw server timestamp comparison). `Europa1400Gold_TL.exe` runs a two-pass `LINK.EXE` link via [scripts/goldtl_link.py](../scripts/goldtl_link.py) inside a dedicated Rebrew warm session to reproduce its NB10 debug record and PE timestamp natively. `RC.EXE` in the Processor Pack image compiles client resources.

## Project environment

Run from checkout root (`.python-version` selects Python 3.15.2 via `uv`; `pyproject.toml`/`uv.lock` pin deps; no system Python 3.15 needed). [Authenticate to GHCR](#prepare-compiler-images) before native setup:

```sh
git clone https://github.com/maci0/guild-rebrew.git
cd guild-rebrew
make setup-python   # Python loop only: dev sync + cmake-lint cache warm + git hooks
make setup          # full native setup
```

`make setup` verifies `uv`, `pre-commit`, `git`, `clang-format`, `clang-tidy`, `shellcheck`, `cmake` 3.21+ (reports older parsed versions), `crane`, `unshare`, `7z`, `cabextract`, `wine`, and `i686-w64-mingw32-gcc` (`apt-get install wine gcc-mingw-w64-i686`; see [server gate](#run-the-server-gate)), then runs `uv sync --frozen --extra dev`, checks `rebrew --version`, imports pinned images, warms `cmake-lint` cache online (hook runs `uvx --offline`), and installs both git hooks. `make setup-python` skips native and clang tool probes.

## Run the Python tests

Script tests under `tests/` require `--extra dev` (synced by `make setup`/`make setup-python`; before syncing, plain `uv run --frozen pytest` fails with `Failed to spawn: pytest`):

```sh
uv sync --frozen --extra dev                                                                     # once
uv run --frozen --extra dev pytest -q tests                                                      # full suite
uv run --frozen --extra dev pytest -q tests/test_gate.py                                         # single file
uv run --frozen --extra dev pytest -q 'tests/test_gate.py::test_verification_rejects_drift[None]' # single case
```

`make test` / `make test-file FILE=...` wrap these: a narrowed `FILE=` runs serially (`-n 0`), while the full suite uses `-n auto --dist loadfile` from `pyproject.toml`. `make coverage` measures `scripts/` line coverage via [slipcover](https://github.com/plasma-umass/slipcover) (subprocess invocations are not traced). `make help` lists targets; `make check` runs `make lint` + `make fmt-c-check` + `make test` (excluding staged-only `clang-tidy`/`no-library-code` commit hooks and the native server gate). Native `rebrew test 0x<VA>` requires `original/` and compiler images.

## Check CMake listfiles

The `cmake-lint` pre-commit hook checks changed listfiles; run whole-tree:

```sh
git ls-files -z -- 'CMakeLists.txt' ':(glob)**/CMakeLists.txt' '*.cmake' |
  xargs -0 uvx --offline --python 3.14.10 --from cmakelang==0.6.13 cmake-lint --config-files=.cmake-format.json --
```

`cmakelang==0.6.13` requires pinned Python 3.14.10 (lexer fails on 3.15). On a cold cache (`cmakelang was not found in the cache`), warm once online with `uvx --frozen --python 3.14.10 --from cmakelang==0.6.13 cmake-lint --version`. Format/annotate previews (add `--offline` once warm):

```sh
mkdir -p output
uvx --frozen --python 3.14.10 --from cmakelang==0.6.13 cmake-format CMakeLists.txt > output/CMakeLists.formatted.txt
uvx --frozen --python 3.14.10 --from cmakelang==0.6.13 --with "jinja2==3.1.6" "markupsafe==3.0.4" \
  cmake-annotate --format page -o output/CMakeLists.html CMakeLists.txt
```

## Reference inputs

Supply your own game files at these ignored paths. These are the reference hashes:

| Path | Bytes | SHA-256 |
| --- | ---: | --- |
| `original/Server/server.dll` | 286,720 | `3cc2ce9049e41ab6d0eea042df4966fbf57e5e27c67fb923e81709d2683609d1` |
| `original/de/server.dll` | 266,240 | `b341730ba273255fb0099975f30a7b1a950e322be3a491bfd8e137781ac97f06` |
| `original/Europa1400Gold_TL.exe` | 2,850,888 | `6fe7a24c93192f6511bc8595eb82fd166db44f6cbeaf7c2f036838f3b6b4af45` |
| `original/Europa1400Gold.exe` | 2,301,952 | `7d1f178f6463ab41f90987451187a93056814293832a5d2c76444dbd087e3ae8` |
| `original/de/GildeGold_TL.exe` | 2,494,464 | `cd40c06ee82db8e240a32d50f24481dfa980594a6faebd5c55989ef08cb2f6d0` |
| `original/de/GildeGold.exe` | 2,301,952 | `d6f20fda136cd7ced612b96094e527a137f129543753f0fec0e357f6aecb3074` |

Each server recipe uses its own edition's DLL. CMake reads the reference PE
timestamps during configuration.

## SDK inputs

Some targets also link Microsoft and third-party SDK files. They are not
release assets: supply them at the ignored paths below, following each guide's
download, extraction and hash steps.

| Target | SDK inputs | Guide |
| --- | --- | --- |
| English server | none | |
| German server | Platform SDK import libraries in `references/vs2003-psdk/lib/` | [Platform SDK inputs](platform-sdk-inputs.md) |
| Gold, German Gold | Miles 6.1c `references/mss-6.1c/mss32.lib` and `references/dxsdk8/lib/ddraw.lib` | [Miles 6.1c](../references/mss-6.1c/README.md), [DirectX inputs](directx-inputs.md) |
| GoldTL, German GoldTL | Miles 6.1c; `references/dxsdk8/lib/d3dx8.lib`; the Windows and DirectX libraries in `references/vs2003-psdk/lib/` | [Miles 6.1c](../references/mss-6.1c/README.md), [DirectX inputs](directx-inputs.md), [Platform SDK inputs](platform-sdk-inputs.md) |

`scripts/gate.sh` screens GoldTL and GoldDETL against
`references/dxsdk8/lib/d3dx8.lib` and runs the `Europa1400Gold_TL.exe` raw-link gate when both `original/Europa1400Gold_TL.exe` and `references/dxsdk8/lib/d3dx8.lib` exist (skipping those checks when absent).

## Prepare compiler images

Native setup fetches [private GHCR images](https://github.com/users/maci0/packages/container/package/guild-vc6-toolchains) by digest from [toolchain-images.lock](../toolchain-images.lock). Authenticate once via `crane auth login ghcr.io --username YOUR_GITHUB_LOGIN --password-stdin` (package read token on stdin), or via `gh`:

```sh
gh auth token | crane auth login ghcr.io --username "$(gh api user --jq .login)" --password-stdin
make setup
```

Filter by edition with `EDITION=<goldtl|gold|server|golddetl|goldde|serverde|all>` (default `all`) for `make setup` or cache-only `make setup-toolchains`.

After adding reference files, run `make doctor EDITION=goldtl` (checks host tools, GHCR/cache, reference hashes, then byte-compares a known function without writing verdicts) or `make smoke EDITION=goldtl` (comparison directly).

The manual Native onboarding workflow runs on a self-hosted Linux x86_64 runner (`guild-onboarding`) with host tools, Crane GHCR auth, and `GUILD_REFERENCE_DIR` set to the reference directory, verifying fresh import and cache reuse without Docker; run locally via `make onboarding-check EDITION=goldtl`.

To build images locally with Docker (override path via `REBREW_TOOLCHAINS_DIR`):

```sh
git clone --branch v1.21.0 https://github.com/maci0/recompile-toolchains.git ../recompile-toolchains
uv run --frozen rebrew toolchain build msvc-6.0-sp5
uv run --frozen rebrew toolchain build msvc-6.0-sp5-pp
uv run --frozen rebrew toolchain build msvc-6.0-sp5-crt
```

Each target compiles with its VC6 image (English server `/MT` LIBCMT; Gold `/ML` LIBC; see `rebrew-project.toml`) and links with `msvc-6.0-sp5-crt` ([Microsoft's `qsort`](directx-inputs.md#library-order); [build facts](general-knowledge.md#configured-build)). `-docker.cmake` filenames are historical (driver uses `execution_backend = "unshare"`); `-DCMAKE_TOOLCHAIN_FILE=...` matches `--toolchain` (CMake 3.21+).

## Build trees

Each image has one build tree. Its `raw_link` in `rebrew-project.toml` points
there, so `rebrew status` and the commands in these recipes read the same file.

| Tree | Image | Configured by | Also read by |
| --- | --- | --- | --- |
| `build/` | `server.dll` | [server recipe](#build-the-server) | `scripts/gate.sh` |
| `build-serverde/` | German `server.dll` | [German recipe](#build-the-german-server) | |
| `build/consolidation-baseline-pp/` | English clients | [client recipe](../stubs/README.md#build) | `scripts/gate.sh` |
| `build/golddetl/` | German T&L client | [German client recipe](#link-the-german-client) | |
| `build/goldde/` | German Gold client | [German Gold recipe](#link-the-german-gold-client) | |

The client trees live inside `build/`.

## Link the German client

Supply `original/de/GildeGold_TL.exe` and prepare the pinned VC6 SP5 Processor Pack and linker images.

```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build/golddetl \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" \
  -DCMAKE_BUILD_TYPE=Release \
  -DREBREW_BUILD_SERVER=OFF -DREBREW_BUILD_GOLDDETL=ON
uv run --frozen cmake --build build/golddetl --config Release --target gildegold_tl --parallel "$(nproc)"
```

The pure-C link (`/OPT:REF /OPT:ICF`, zero `.s` layout files) writes `GildeGold_TL.exe` and `GildeGold_TL.map` to `build/golddetl/`. CMake also appends the five `/OPT:REF`-stripped shared client TUs listed in `cmake/clients.cmake` (`debug.c`, `cmd_a_math.c`, `shp_blit.c`, `d3_memory.c`, `evt_world.c`) so `LINK.EXE` matches the reference pre-`/OPT:REF` library resolution and TU count.

## Link the German Gold client

Supply `original/de/GildeGold.exe`. The target uses Gold's compiler image, `/ML` runtime and Miles input.

```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build/goldde \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" \
  -DCMAKE_BUILD_TYPE=Release \
  -DREBREW_BUILD_SERVER=OFF -DREBREW_BUILD_GOLDDE=ON
uv run --frozen cmake --build build/goldde --config Release --target gildegold --parallel "$(nproc)"
```

The pure-C link (`/OPT:REF /OPT:ICF`, zero `.s` layout files) writes `GildeGold.exe` and `GildeGold.map` to `build/goldde/`. All four clients share only the PE resource files in `stubs/res/`.

## Build the server

Prepare the VC6 SP5 image as described above, then configure the server
in `build/`.

```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-docker.cmake" \
  -DCMAKE_BUILD_TYPE=Release \
  -DREBREW_BUILD_SERVER=ON \
  -DREBREW_BUILD_GOLD=OFF -DREBREW_BUILD_GOLDTL=OFF \
  -DREBREW_DEBUG_INFO=OFF
uv run --frozen cmake --build build --config Release --parallel "$(nproc)"
```

This produces `server.dll` and `server.map` in `build/`, the raw-link path
`rebrew-project.toml` names for `server.dll`. Keep each image with its own map.
CMake reads source selection and TU flags through Rebrew. The server target
selects `REBREW_LEGACY_SERVER_LAYOUT` alongside `REBREW_SERVER` in
`rebrew-project.toml`. Successful compilation does not establish byte identity.

## Compare the raw output

```sh
cmp original/Server/server.dll build/server.dll
sha256sum original/Server/server.dll build/server.dll
uv run --frozen rebrew verify --target server.dll \
  --built build/server.dll \
  --data --whole-binary --raw-link --dry-run --json
```

`cmp` exits 0 with no output for identical files. The Rebrew command checks the
existing image without a function compile pass or verdict writes; exit 1 reports
differences. Name the target explicitly because the project defaults to GoldTL.

## Run the server gate

Requires `wine` and `i686-w64-mingw32-gcc` (`sudo apt-get install wine gcc-mingw-w64-i686`) for `rebrew build wine-load` (loading `build/server.dll` and resolving `Init`/`Exit`).

[scripts/gate.sh](../scripts/gate.sh) rebuilds `build/server.dll` and checks: build-tree integrity, functions, lint (Rebrew, Python, shell, C89 hygiene), toolchain alignment/pins, Wine load/exports, raw `cmp` equality, PE geometry (`.text` VirtualSize `0x22846`, 100 imports via `verify --whole-binary` and `rebrew binary pe`), and `d3dx8.lib` screening for GoldTL/GoldDETL when `references/dxsdk8/lib/d3dx8.lib` exists (skipped if absent).

When both `original/Europa1400Gold_TL.exe` and `references/dxsdk8/lib/d3dx8.lib` exist, `scripts/gate.sh` also runs the `Europa1400Gold_TL.exe` raw-link gate in `build/consolidation-baseline-pp/` (override with `GOLDTL_BUILD_DIR`): rebuilds `europa1400gold_tl` in `Release` (pure C89, zero `.s` layout files, two-pass NB10 PDB link via `scripts/goldtl_link.py`), requires full-file `cmp` byte identity against `original/Europa1400Gold_TL.exe` (2,850,888 bytes), checks `rebrew build check-tu-data` (0 flagged), verifies pure-C `COMMON` storage, and verifies `.text` placement and linked bytes with `rebrew verify --target Europa1400Gold_TL.exe --text --raw-link`. Skipped when either input is absent.

The gate writes server and GoldTL verdicts to metadata; run only on stable sources:

```sh
uv run --frozen bash scripts/gate.sh
```

A matching binary does not prove every gate check passed; report results separately ([measure-traps.md](measure-traps.md)).

## Build the German server

Supply `original/de/server.dll` and VS .NET 2003 Platform SDK libraries under `references/vs2003-psdk/lib/` ([hashes](platform-sdk-inputs.md#local-files)), plus the linker and VC6 SP5 Processor Pack images. Builds into `build-serverde/` (`server_de.dll` `raw_link`):

```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build-serverde \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" \
  -DCMAKE_BUILD_TYPE=Release \
  -DREBREW_BUILD_SERVER=OFF -DREBREW_BUILD_SERVERDE=ON \
  -DREBREW_BUILD_GOLD=OFF -DREBREW_BUILD_GOLDTL=OFF \
  -DREBREW_DEBUG_INFO=OFF
uv run --frozen cmake --build build-serverde --config Release --target server_de_dll --parallel "$(nproc)"
```

Writes `build-serverde/server.dll` and `server.map` (Rebrew target: `server_de.dll`). Compare:

```sh
cmp original/de/server.dll build-serverde/server.dll
sha256sum original/de/server.dll build-serverde/server.dll
uv run --frozen rebrew verify --target server_de.dll \
  --built build-serverde/server.dll \
  --data --whole-binary --raw-link --dry-run --json
```

Exact output: `cmp` exits 0, 266,240 bytes, SHA-256 `b341730ba273255fb0099975f30a7b1a950e322be3a491bfd8e137781ac97f06` ([reloc virtual size analysis](de/decisions.md#german-server-file-identity)).

## Remove unused locals

MSVC C4101 is unchecked, and unused locals can affect stack frames. `scripts/drop_unused_locals.py` reads C4101 warnings from build logs, removes one declarator per warning on its line, and keeps changes only if `rebrew test <file> --source-targets --no-promote` preserves status, similarity, and match count for every row (reverting frame-affecting ones). Skips headers, `static` locals, side-effecting initializers, and multiline declarations; restores `rebrew-functions.toml` after each serial trial.

Capture clean build logs for every [build tree](#build-trees), then preview/apply (`--skip-list FILE` excludes paths; `--json` outputs JSON):

```sh
uv run --frozen cmake --build build/consolidation-baseline-pp --config Release --clean-first --parallel "$(nproc)" > .scratch/clients.log 2>&1
uv run --frozen python scripts/drop_unused_locals.py .scratch/clients.log
uv run --frozen python scripts/drop_unused_locals.py --apply .scratch/clients.log
```

Rebuild every tree and run the [server gate](#run-the-server-gate) afterward (functions without metadata rows are not byte-checked).
