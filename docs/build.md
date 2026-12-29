# Build and compare

[EN server](#build-the-server), [DE v2.06 server](#build-the-german-server), [Clients](../stubs/README.md)

## Prerequisites

Debian/Ubuntu x86_64:
```sh
sudo apt-get install git cmake make build-essential util-linux pkg-config libjson-c-dev p7zip-full cabextract curl clang clang-format clang-tidy pre-commit shellcheck
```

Install [uv](https://docs.astral.sh/uv/) and [Crane](https://github.com/google/go-containerregistry/tree/main/cmd/crane) (imports toolchain images to `unshare` cache); check `crane version` and `unshare --user --map-root-user true`. `unshare` needs rootless overlayfs, `openat2`, `pidfd_open`, `close_range` ([guide](https://github.com/maci0/rebrew/blob/main/docs/TOOLCHAIN.md#experimental-unshare-backend)). Missing hook tools fail commits.

CMake runs tools via `unshare` (`rebrew-project.toml`). `REBREW_PE_RUNNER` (from `REBREW_RUNNER`, default `wibo`; override `-DREBREW_PE_RUNNER=...`) handles compiles/archives; client links and server exports/links use image Wine for original timestamps (`wibo` uses the current clock, breaking raw comparison). `Europa1400Gold_TL.exe` runs 2-pass `LINK.EXE` via [scripts/goldtl_link.py](../scripts/goldtl_link.py) for native NB10/timestamps; Processor Pack (PP) `RC.EXE` builds client resources.

## Project environment

From checkout root (`.python-version` pins 3.15.2 via `uv`; [GHCR auth](#prepare-compiler-images) before `make setup`):
```sh
git clone https://github.com/maci0/guild-rebrew.git && cd guild-rebrew
make setup-python   # Python loop: dev sync + cmake-lint cache + hooks (skips native/clang probes)
make setup          # full native setup
```

`make setup` checks `uv`, `pre-commit`, `git`, `clang-format`, `clang-tidy`, `shellcheck`, `cmake` 3.21+, `crane`, `unshare`, `7z`, `cabextract`, `wine`, `i686-w64-mingw32-gcc` (`apt-get install wine gcc-mingw-w64-i686`; [gate](#run-the-server-gate)), runs `uv sync --frozen --extra dev`, checks `rebrew --version`, pulls images, warms `cmake-lint` cache online (hook uses `uvx --offline`), and installs hooks.

## Run the Python tests

Requires `--extra dev` (synced by `make setup*`; plain `uv run --frozen pytest` fails before sync):
```sh
uv sync --frozen --extra dev                                                                     # once
uv run --frozen --extra dev pytest -q tests                                                      # full
uv run --frozen --extra dev pytest -q tests/test_gate.py                                         # file
uv run --frozen --extra dev pytest -q 'tests/test_gate.py::test_verification_rejects_drift[None]' # case
```

`make test` / `make test-file FILE=...` wrap these (narrowed `FILE=` runs serially (`-n 0`); full suite uses `-n auto --dist loadfile`). `make coverage` runs [slipcover](https://github.com/plasma-umass/slipcover) on `scripts/` (subprocesses untraced). `make help` lists targets; `make check` runs `lint` + `fmt-c-check` + `test` (excl. commit-only `clang-tidy`/`no-library-code` and native gate). Native `rebrew test` needs `original/` + images.

## Check CMake listfiles

`cmakelang==0.6.13` needs Python 3.14.10 (lexer fails on 3.15). Warm cold cache once with `uvx --frozen --python 3.14.10 --from cmakelang==0.6.13 cmake-lint --version`; add `--offline` to the previews once warm:
```sh
git ls-files -z -- 'CMakeLists.txt' ':(glob)**/CMakeLists.txt' '*.cmake' | xargs -0 uvx --offline --python 3.14.10 --from cmakelang==0.6.13 cmake-lint --config-files=.cmake-format.json --
mkdir -p output && uvx --frozen --python 3.14.10 --from cmakelang==0.6.13 cmake-format CMakeLists.txt > output/CMakeLists.formatted.txt
uvx --frozen --python 3.14.10 --from cmakelang==0.6.13 --with "jinja2==3.1.6" "markupsafe==3.0.4" cmake-annotate --format page -o output/CMakeLists.html CMakeLists.txt
```

## Reference inputs

Place your game binaries at these ignored paths (CMake reads PE timestamps at configure):

| Path | Bytes | SHA-256 |
|---|---:|---|
| `original/Server/server.dll` | 286,720 | `3cc2ce9049e41ab6d0eea042df4966fbf57e5e27c67fb923e81709d2683609d1` |
| `original/de/server.dll` | 266,240 | `b341730ba273255fb0099975f30a7b1a950e322be3a491bfd8e137781ac97f06` |
| `original/Europa1400Gold_TL.exe` | 2,850,888 | `6fe7a24c93192f6511bc8595eb82fd166db44f6cbeaf7c2f036838f3b6b4af45` |
| `original/Europa1400Gold.exe` | 2,301,952 | `7d1f178f6463ab41f90987451187a93056814293832a5d2c76444dbd087e3ae8` |
| `original/de/GildeGold_TL.exe` | 2,494,464 | `cd40c06ee82db8e240a32d50f24481dfa980594a6faebd5c55989ef08cb2f6d0` |
| `original/de/GildeGold.exe` | 2,301,952 | `d6f20fda136cd7ced612b96094e527a137f129543753f0fec0e357f6aecb3074` |

**SDK inputs** (ignored, not release assets): EN server none; DE server `references/vs2003-psdk/lib/` ([PSDK](platform-sdk-inputs.md)); Gold/GoldDE `references/mss-6.1c/mss32.lib` ([Miles](../references/mss-6.1c/README.md)) + `references/dxsdk8/lib/ddraw.lib` ([DX](directx-inputs.md)); T&L uses Miles, `references/dxsdk8/lib/d3dx8.lib` and PSDK (including its `ddraw.lib`). `gate.sh` also uses `d3dx8.lib` ([gate](#run-the-server-gate)).

## Prepare compiler images

Pulls private [GHCR images](https://github.com/users/maci0/packages/container/package/guild-vc6-toolchains) by digest from [toolchain-images.lock](../toolchain-images.lock). Auth via `crane auth login ghcr.io --username LOGIN --password-stdin` (package read token on stdin) or:
```sh
gh auth token | crane auth login ghcr.io --username "$(gh api user --jq .login)" --password-stdin
make setup
```

`EDITION=<goldtl|gold|server|golddetl|goldde|serverde|all>` filters `make setup`/`setup-toolchains` (cache only). With reference files, `make doctor EDITION=goldtl` checks tools, images and hashes, then byte-compares one function without writing verdicts; `make smoke EDITION=goldtl` only compares. `make onboarding-check EDITION=goldtl` tests fresh import and cache reuse without Docker (manual CI: self-hosted `guild-onboarding` runner, `GUILD_REFERENCE_DIR`). Local Docker build (`REBREW_TOOLCHAINS_DIR` override):
```sh
git clone --branch v1.21.0 https://github.com/maci0/recompile-toolchains.git ../recompile-toolchains
uv run --frozen rebrew toolchain build msvc-6.0-sp5 && uv run --frozen rebrew toolchain build msvc-6.0-sp5-pp && uv run --frozen rebrew toolchain build msvc-6.0-sp5-crt
```

Targets compile with their VC6 image (EN server `/MT` LIBCMT; Gold `/ML` LIBC; `rebrew-project.toml`) and link with `msvc-6.0-sp5-crt` ([`qsort`](directx-inputs.md#library-order), [facts](general-knowledge.md#configured-build)). `-docker.cmake` names are historical (`unshare` backend); `-DCMAKE_TOOLCHAIN_FILE` matches `--toolchain` (CMake 3.21+).

## Build trees

Configured `raw_link` dirs: `build/` (`server.dll`, [EN server](#build-the-server), `gate.sh`); `build-serverde/` (DE `server.dll`, [DE server](#build-the-german-server)); `build/consolidation-baseline-pp/` (EN clients, [clients](../stubs/README.md#build), `gate.sh`); `build/golddetl/` ([DE T&L](#link-the-german-client)); `build/goldde/` ([DE Gold](#link-the-german-gold-client)).

## Link the German client

Needs `original/de/GildeGold_TL.exe`, PP & linker images (`/OPT:REF /OPT:ICF`; to match native library resolution and TU count, appends 5 `/OPT:REF`-stripped TUs in `cmake/clients.cmake`: `debug.c`, `cmd_a_math.c`, `shp_blit.c`, `d3_memory.c`, `evt_world.c`):
```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build/golddetl -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" -DCMAKE_BUILD_TYPE=Release -DREBREW_BUILD_SERVER=OFF -DREBREW_BUILD_GOLDDETL=ON
uv run --frozen cmake --build build/golddetl --config Release --target gildegold_tl --parallel "$(nproc)"
```

## Link the German Gold client

Needs `original/de/GildeGold.exe`, PP (`/ML`), Miles (`/OPT:REF /OPT:ICF`; clients share only `stubs/res/`):
```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build/goldde -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" -DCMAKE_BUILD_TYPE=Release -DREBREW_BUILD_SERVER=OFF -DREBREW_BUILD_GOLDDE=ON
uv run --frozen cmake --build build/goldde --config Release --target gildegold --parallel "$(nproc)"
```

## Build the server

Needs `msvc-6.0-sp5` (`REBREW_LEGACY_SERVER_LAYOUT` + `REBREW_SERVER`) -> `build/server.{dll,map}` (keep maps paired; pass `--target` explicitly, default GoldTL). Compiling does not prove identity; `verify` neither compiles nor writes verdicts and exits 1 on differences:
```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-docker.cmake" -DCMAKE_BUILD_TYPE=Release -DREBREW_BUILD_SERVER=ON -DREBREW_BUILD_GOLD=OFF -DREBREW_BUILD_GOLDTL=OFF -DREBREW_DEBUG_INFO=OFF
uv run --frozen cmake --build build --config Release --parallel "$(nproc)"
cmp original/Server/server.dll build/server.dll && sha256sum original/Server/server.dll build/server.dll
uv run --frozen rebrew verify --target server.dll --built build/server.dll --data --whole-binary --raw-link --dry-run --json
```

## Run the server gate

Needs `wine` + `i686-w64-mingw32-gcc` (`wine-load` `Init`/`Exit`). [scripts/gate.sh](../scripts/gate.sh) rebuilds `build/server.dll`, verifies integrity, functions, lint, toolchain pins, Wine load, `cmp`, PE geometry (`.text` VSize `0x22846`, 100 imports), and T&L `d3dx8.lib` screening (if present). With `original/Europa1400Gold_TL.exe` + `d3dx8.lib`, also runs the GoldTL gate in `build/consolidation-baseline-pp/` (`GOLDTL_BUILD_DIR`): Release rebuild + `scripts/goldtl_link.py`, `cmp` (2,850,888B), `check-tu-data` (0), pure-C COMMON, and `verify --target Europa1400Gold_TL.exe --text --raw-link`. Writes metadata verdicts: run on stable sources only. A matching binary does not prove other checks passed; report them separately ([measure-traps.md](measure-traps.md)):
```sh
uv run --frozen bash scripts/gate.sh
```

## Build the German server

Needs `original/de/server.dll`, PSDK ([hashes](platform-sdk-inputs.md#local-files)), PP & linker -> `build-serverde/server.{dll,map}` ([hash](#reference-inputs), [analysis](de/decisions.md#german-server-file-identity)):
```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build-serverde -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" -DCMAKE_BUILD_TYPE=Release -DREBREW_BUILD_SERVER=OFF -DREBREW_BUILD_SERVERDE=ON -DREBREW_BUILD_GOLD=OFF -DREBREW_BUILD_GOLDTL=OFF -DREBREW_DEBUG_INFO=OFF
uv run --frozen cmake --build build-serverde --config Release --target server_de_dll --parallel "$(nproc)"
cmp original/de/server.dll build-serverde/server.dll
uv run --frozen rebrew verify --target server_de.dll --built build-serverde/server.dll --data --whole-binary --raw-link --dry-run --json
```

## Remove unused locals

`scripts/drop_unused_locals.py` reads C4101 warnings from clean build logs of every tree (one build command per tree; client shown), drops 1 declarator/warning, and keeps edits only if `rebrew test <file> --source-targets --no-promote` preserves every row's status/similarity/matches (unused locals can affect stack frames; skips headers/`static`/side-effect inits/multiline decls; restores `rebrew-functions.toml`; `--skip-list`, `--json`). Rebuild all [build trees](#build-trees) and run the [gate](#run-the-server-gate) after, since functions without metadata rows are not byte-checked:
```sh
uv run --frozen cmake --build build/consolidation-baseline-pp --config Release --clean-first --parallel "$(nproc)" > .scratch/clients.log 2>&1
uv run --frozen python scripts/drop_unused_locals.py [--apply] .scratch/clients.log
```
