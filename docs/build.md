# Build and compare

Both editions build `server.dll`. Set up the shared environment, then follow your edition's recipe.
[English server](#build-the-server) · [German v2.06 server](#build-the-german-server) · [Client comparison builds](../stubs/README.md)

## Prerequisites

On Linux x86_64, install Git, CMake 3.21+, Make, a C compiler and
util-linux. On Debian/Ubuntu:

```sh
sudo apt-get install git cmake make build-essential util-linux pkg-config libjson-c-dev
```

Install [uv](https://docs.astral.sh/uv/) and [Crane](https://github.com/google/go-containerregistry/tree/main/cmd/crane), then check:

```sh
crane version
unshare --user --map-root-user true
```

Crane imports immutable toolchain filesystems into the `unshare` cache. The
runner also needs rootless overlayfs, `openat2`, `pidfd_open` and `close_range`.
The namespace check covers only part of these requirements. See the
[toolchain guide](https://github.com/maci0/rebrew/blob/main/docs/TOOLCHAIN.md#experimental-unshare-backend).

For client builds and SDK extraction on Debian/Ubuntu:

```sh
sudo apt-get install llvm p7zip-full cabextract curl
```

The optional Wine loader check also requires `wine` and `i686-w64-mingw32-gcc`
when the configured runner is Wine.

The pre-commit hooks (`.pre-commit-config.yaml`) also need `clang-format`,
`clang-tidy` and `pre-commit` (missing executables fail the hook). On Debian/Ubuntu:

```sh
sudo apt-get install clang clang-format clang-tidy pre-commit shellcheck
```

CMake runs the pinned tools through `unshare`, as configured in
`rebrew-project.toml`. The configured PE runner handles compilation and archives; the
client links use Wine, whose clock gives the original's time stamp. On the first configure, `REBREW_PE_RUNNER` takes `REBREW_RUNNER` from the
environment and defaults to `wibo`. To change an existing build, reconfigure
with `-DREBREW_PE_RUNNER=<runner>`. `RC.EXE` of the Processor Pack image compiles the client resources.
The clients use `llvm-mc` to assemble their [data layout](../stubs/README.md#placeholder-stubs).

Server export generation and linking use the toolchain image’s Wine with
the reference timestamps. The pinned Wibo uses the current clock. The raw
server byte comparison includes timestamps. The gate runs its Wine DLL
loader check only when Wine is the configured runner.

## Project environment

Clone the repository and create its pinned environment. Python-only work
(`make test`/`make lint`) needs only the project-local sync -- run
`make setup-python` and skip the native probes below; the full
`make setup` additionally requires Crane, `unshare`, CMake 3.21+, and native tools.
[Authenticate to GHCR](#prepare-compiler-images) before native setup:

```sh
git clone https://github.com/maci0/guild-rebrew.git
cd guild-rebrew
make setup-python   # Python loop only: dev sync + hooks, no native probes
make setup          # native builds too
```

`make setup` runs `uv sync --frozen --extra dev` (without `--extra dev`,
`pytest`/`ruff` are missing and `make test`/`make lint` fail), checks
`rebrew --version`, imports the pinned images, warms the `cmake-lint` cache
once online (the
hook runs `uvx --offline`, which fails cold), and installs both git hooks.
It fails before syncing if `uv`, `pre-commit`, `git`, `clang-format`,
`clang-tidy`, `shellcheck`, `cmake` (3.21+; an older `cmake` is named
with its parsed version, not only a missing one), Crane, the
`unshare` backend, `llvm-mc`, `7z`, `cabextract`, `wine` or
`i686-w64-mingw32-gcc` is missing, naming the install for each.
`wine` and `gcc-mingw-w64-i686` serve the server-gate loader
(`apt-get install wine gcc-mingw-w64-i686`, see
[Run the server gate](#run-the-server-gate)).

Run from the checkout root. `.python-version` selects Python 3.15.2.
`pyproject.toml` and `uv.lock` pin dependencies. `uv` downloads that
interpreter if missing; no system Python 3.15 is required.

## Run the Python tests

The script tests under `tests/` need the `dev` extra (`pytest`,
`ruff` and friends are not base dependencies). On a fresh clone that
has never synced the dev extra, `uv run --frozen pytest` fails with
`Failed to spawn: pytest`; after `make setup` (or the equivalent sync
below) the plain form works, because the dev tools are then in
`.venv`:

```sh
uv sync --frozen --extra dev                 # once (or `make setup`), creates .venv with dev tools
uv run --frozen --extra dev pytest -q tests  # whole suite
uv run --frozen --extra dev pytest -q tests/test_gate.py  # one file
uv run --frozen --extra dev pytest -q 'tests/test_gate.py::test_verification_rejects_drift[None]'  # one parametrized case
```

`make test` / `make test-file FILE=...` wrap the same commands and
name `make setup-python` (or `make setup` for native builds) if the
dev environment is missing. A narrowed `FILE=` (one file or one
test) runs serially (`-n 0`): starting xdist workers costs several
seconds and buys nothing for a single file. The whole suite keeps
`-n auto --dist loadfile` from `pyproject.toml`.
The whole suite runs in parallel (that same addopt); `-n 0` runs any
invocation serially. `make coverage` runs the suite under
[slipcover](https://github.com/plasma-umass/slipcover) and prints line
coverage of `scripts/`. Scripts the tests launch as subprocesses are not
traced, so they show as uncovered.
`make help` lists every entry point; `make check` runs `make lint` +
`make fmt-c-check` + `make test` (the native gate below is separate, and
the staged-only `clang-tidy`/`no-library-code` hooks stay out of it:
`make fmt-c-check` -- part of `make check` -- covers changed C files,
the commit hooks the rest).
Python-only loops can use `make setup-python` to skip the
crane/unshare/cmake/toolchain probes in `make setup` (it also skips the
`clang-format`/`clang-tidy` probes: `make test`/`make lint` never invoke
them; the commit hooks name them when a C file is staged).
Native `rebrew test 0x<VA>` also needs the reference
binary under `original/` and the compiler images below; without them it
fails naming the missing file.

## Check CMake listfiles

The `cmake-lint` pre-commit hook checks changed `CMakeLists.txt` and `.cmake`
files. To check every tracked listfile from the checkout root, run:

```sh
git ls-files -z -- 'CMakeLists.txt' ':(glob)**/CMakeLists.txt' '*.cmake' |
  xargs -0 uvx --offline --python 3.14.10 --from cmakelang==0.6.13 cmake-lint --config-files=.cmake-format.json --
```

The pinned `cmakelang` release needs Python 3.14.10 because its lexer fails
under Python 3.15; the patch version is pinned so a later 3.14.x cannot
drift the lint result. The `--offline` form needs a warm tool cache; `make setup`
warms it once. On a cold cache the error is `cmakelang was not found in the
cache`; run `uvx --frozen --python 3.14.10 --from cmakelang==0.6.13 cmake-lint --version`
once (online), then retry. Use the same environment to preview formatting or
generate a standalone HTML view of a listfile (all pinned `--frozen` so the
tool environment cannot drift between runs; add `--offline` once warm):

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
`references/dxsdk8/lib/d3dx8.lib` and skips that check when the file is missing.

## Prepare compiler images

Native setup fetches the [private GHCR images](https://github.com/users/maci0/packages/container/package/guild-vc6-toolchains)
by digest from [toolchain-images.lock](../toolchain-images.lock). Authenticate
once with `crane auth login ghcr.io --username YOUR_GITHUB_LOGIN --password-stdin`,
passing a token with package read access on stdin. If GitHub CLI already has
that access:

```sh
gh auth token | crane auth login ghcr.io --username "$(gh api user --jq .login)" --password-stdin
make setup
```

Use `make setup EDITION=goldtl` to fetch only that edition's toolchain.
The choices are `goldtl`, `gold`, `server`, `golddetl`, `goldde`, `serverde`, and
`all` (the default). To refresh only the cache, run `make setup-toolchains`
with the same selection.

After adding the reference files, run `make doctor EDITION=goldtl` to check
host tools, GHCR or the cache, and reference hashes. If those checks pass,
it byte-compares a known function without writing verdicts.
`make smoke EDITION=goldtl` runs the comparison directly.

The manual Native onboarding workflow uses a private self-hosted Linux x86_64
runner labeled `guild-onboarding`. Provision the host tools, authenticate
Crane to GHCR, and set `GUILD_REFERENCE_DIR` to an absolute path holding
the reference files. The workflow checks a fresh import and cache reuse
with the Docker daemon unavailable. Run the same check locally with
`make onboarding-check EDITION=goldtl`.

To build the images locally with Docker, clone the recipes next to this repo and check
out the release required by pinned Rebrew. Set `REBREW_TOOLCHAINS_DIR` if
the checkout lives elsewhere.

```sh
git clone --branch v1.21.0 https://github.com/maci0/recompile-toolchains.git ../recompile-toolchains
uv run --frozen rebrew toolchain build msvc-6.0-sp5
uv run --frozen rebrew toolchain build msvc-6.0-sp5-pp
uv run --frozen rebrew toolchain build msvc-6.0-sp5-crt
```

Each build below uses its edition's VC6 compiler image (English server
`/MT`/LIBCMT; Gold `/ML`/LIBC; see `rebrew-project.toml`) and links with the
`msvc-6.0-sp5-crt` image, which has [Microsoft's `qsort`](directx-inputs.md#library-order).
[Build facts](general-knowledge.md#configured-build)

The `-docker.cmake` filename is historical: the driver runs the configured
backend (`execution_backend = "unshare"`). Commands below use
`-DCMAKE_TOOLCHAIN_FILE=...` ([`--toolchain`](https://cmake.org/cmake/help/latest/manual/cmake.1.html#cmdoption-cmake-toolchain)
equivalent; CMake 3.21+ is required either way, see `cmake_minimum_required`
in `CMakeLists.txt`).

## Build trees

Each image has one build tree. Its `raw_link` in `rebrew-project.toml` points
there, so `rebrew status` and the commands in these recipes read the same file.

| Tree | Image | Configured by | Also read by |
| --- | --- | --- | --- |
| `build/` | `server.dll` | [server recipe](#build-the-server) | `scripts/gate.sh` |
| `build-serverde/` | German `server.dll` | [German recipe](#build-the-german-server) | |
| `build/consolidation-baseline-pp/` | English clients | [client recipe](../stubs/README.md#build) | |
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

The comparison link writes `GildeGold_TL.exe` and `GildeGold_TL.map` to `build/golddetl/`. Its unresolved game providers use the German comparison scaffold.

## Link the German Gold client

Supply `original/de/GildeGold.exe`. The target uses Gold's compiler image, `/ML` runtime and Miles input.

```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build/goldde \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" \
  -DCMAKE_BUILD_TYPE=Release \
  -DREBREW_BUILD_SERVER=OFF -DREBREW_BUILD_GOLDDE=ON
uv run --frozen cmake --build build/goldde --config Release --target gildegold --parallel "$(nproc)"
```

The comparison link writes `GildeGold.exe` and `GildeGold.map` to `build/goldde/`, using the
placeholders in `stubs/goldde/`.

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

Install the gate's host loader tools on Debian/Ubuntu. The wine-load check
(`rebrew build wine-load`, loading `build/server.dll` and resolving `Init`/`Exit`)
fails if Wine or its 32-bit cross-compiler helper (`i686-w64-mingw32-gcc`) is absent:

```sh
sudo apt-get install wine gcc-mingw-w64-i686
```

The broader [server gate](../scripts/gate.sh) rebuilds `build/server.dll` in that
tree and also checks build-tree integrity, functions, lint (Rebrew and
Python/shell/C89 hygiene), toolchain alignment and pins, and Wine load/exports.
It requires raw file equality with `cmp`; the expected .text VirtualSize
0x22846 and 100 imports come from `verify --whole-binary` and
`rebrew binary pe`. It screens GoldTL and GoldDETL against the D3DX8 archive when present
(`references/dxsdk8/lib/d3dx8.lib`; skipped, not failed, when absent).
The gate records server verdicts in managed metadata; run it only while
sources are stable:

```sh
uv run --frozen bash scripts/gate.sh
```

A matching server file does not mean every gate check passed. Report the results
separately; see [measurement rules](measure-traps.md).

## Build the German server

Before configuring, put the German v2.06 DLL at `original/de/server.dll`
and the Visual Studio .NET 2003 Platform SDK import libraries in
`references/vs2003-psdk/lib/`. Check the library hashes against the
[Platform SDK input list](platform-sdk-inputs.md#local-files).

Prepare the shared linker and VC6 SP5 Processor Pack images as described
above. This edition builds in `build-serverde/`, the
raw-link path `rebrew-project.toml` names for `server_de.dll`.

```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build-serverde \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" \
  -DCMAKE_BUILD_TYPE=Release \
  -DREBREW_BUILD_SERVER=OFF -DREBREW_BUILD_SERVERDE=ON \
  -DREBREW_BUILD_GOLD=OFF -DREBREW_BUILD_GOLDTL=OFF \
  -DREBREW_DEBUG_INFO=OFF
uv run --frozen cmake --build build-serverde --config Release --target server_de_dll --parallel "$(nproc)"
```

CMake writes `server.dll` and `server.map` in `build-serverde/`. Use
`server_de.dll` as the Rebrew target name. Compare the raw DLL and run the
data and whole-binary checks against the same file.

```sh
cmp original/de/server.dll build-serverde/server.dll
sha256sum original/de/server.dll build-serverde/server.dll
uv run --frozen rebrew verify --target server_de.dll \
  --built build-serverde/server.dll \
  --data --whole-binary --raw-link --dry-run --json
```

For an exact build, `cmp` exits 0 and the 266,240-byte DLL has SHA-256
`b341730ba273255fb0099975f30a7b1a950e322be3a491bfd8e137781ac97f06`.
See [how discarded functions determined the relocation section size](de/decisions.md#german-server-file-identity).

## Remove unused locals

MSVC reports unreferenced locals as C4101, but no check enforces it. Rebrew's
matcher can add unused locals to change a stack frame, so a removal must keep
the function bytes. `scripts/drop_unused_locals.py` reads C4101 warnings from
build logs, removes one declarator per warning on its declaration line, and keeps
the removal only when `rebrew test <file> --source-targets --no-promote` reports
the same status, similarity and match count for every row. It reverts the rest
and lists them as frame-affecting. It skips headers, `static` locals,
initializers that may have side effects and declarations spanning lines.
Each trial restores `rebrew-functions.toml`. Tests run one at a time.

Capture the logs from clean builds of every tree in the [build trees](#build-trees)
table, then preview and apply:

```sh
uv run --frozen cmake --build build/consolidation-baseline-pp --config Release --clean-first --parallel "$(nproc)" > .scratch/clients.log 2>&1
uv run --frozen python scripts/drop_unused_locals.py .scratch/clients.log
uv run --frozen python scripts/drop_unused_locals.py --apply .scratch/clients.log
```

`--skip-list FILE` leaves the listed repository paths alone; `--json` prints the
report. Rebuild every tree and run the [server gate](#run-the-server-gate) after
applying, since functions without metadata rows are not byte-checked.
