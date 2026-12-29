# Build and compare

## Prerequisites

Debian/Ubuntu x86_64:
```sh
sudo apt-get install git cmake make build-essential util-linux pkg-config libjson-c-dev p7zip-full cabextract curl clang clang-format clang-tidy pre-commit shellcheck
```

Install [uv](https://docs.astral.sh/uv/), [Crane](https://github.com/google/go-containerregistry/tree/main/cmd/crane) (imports images into the `unshare` cache). Check `crane version`, `unshare --user --map-root-user true`; `unshare` needs rootless overlayfs, `openat2`, `pidfd_open`, `close_range` ([guide](https://github.com/maci0/rebrew/blob/main/docs/TOOLCHAIN.md#experimental-unshare-backend)). Missing hook tools fail commits.

CMake runs tools via `unshare` (`rebrew-project.toml`). `REBREW_PE_RUNNER` (initialized from `REBREW_RUNNER`, default `wibo`; change an existing build with `-DREBREW_PE_RUNNER=...`) handles compiles/archives; client links and server exports/links use image Wine for original timestamps (`wibo`'s current clock breaks raw comparison). `Europa1400Gold_TL.exe` runs 2-pass `LINK.EXE` via [scripts/goldtl_link.py](../scripts/goldtl_link.py) in its own Rebrew warm session for native NB10/timestamps; Processor Pack (PP) `RC.EXE` builds client resources.

## Project environment

From checkout root (`uv` fetches the Python 3.15.2 of `.python-version`; [GHCR auth](#prepare-compiler-images) before `make setup`):
```sh
make setup-python   # dev sync, cmake-lint cache, hooks (no native/clang probes)
make setup          # native
```

`setup` checks `uv`, `pre-commit`, `git`, `clang-format`, `clang-tidy`, `shellcheck`, `cmake` 3.21+ (reports older versions), `crane`, `unshare`, `7z`, `cabextract`, `wine`, `i686-w64-mingw32-gcc` ([packages](../CONTRIBUTING.md#setup)), runs `uv sync --frozen --extra dev`, checks `rebrew --version`, pulls images, warms `cmake-lint` cache online (hook uses `uvx --offline`), and installs both Git hooks.

## Run the Python tests

Requires `--extra dev` (synced by `make setup*`; without it `uv run --frozen pytest` fails with `Failed to spawn: pytest`):
```sh
uv run --frozen --extra dev pytest -q 'tests/test_gate.py::test_verification_rejects_drift[None]'
```

`make test`/`make test-file FILE=...` wrap this (`FILE=` runs serially (`-n 0`); full suite uses `-n auto --dist loadfile`). `make coverage` runs [slipcover](https://github.com/plasma-umass/slipcover) on `scripts/` (subprocesses untraced). `make help` lists targets; [checks](../CONTRIBUTING.md#test--push).

## Check CMake listfiles

`cmakelang==0.6.13` needs Python 3.14.10 (lexer fails on 3.15). The hook lints changed listfiles; the first command, all. Warm a cold cache with `uvx --frozen --python 3.14.10 --from cmakelang==0.6.13 cmake-lint --version`, then add `--offline` to the previews:
```sh
git ls-files -z -- 'CMakeLists.txt' ':(glob)**/CMakeLists.txt' '*.cmake' | xargs -0 uvx --offline --python 3.14.10 --from cmakelang==0.6.13 cmake-lint --config-files=.cmake-format.json --
mkdir -p output && uvx --frozen --python 3.14.10 --from cmakelang==0.6.13 cmake-format CMakeLists.txt > output/CMakeLists.formatted.txt
uvx --frozen --python 3.14.10 --from cmakelang==0.6.13 --with "jinja2==3.1.6" "markupsafe==3.0.4" cmake-annotate --format page -o output/CMakeLists.html CMakeLists.txt
```

## Reference inputs

Your game binaries, at ignored paths (CMake configure reads PE timestamps):

| Path | Bytes | SHA-256 |
|---|---:|---|
| `original/Server/server.dll` | 286,720 | `3cc2ce9049e41ab6d0eea042df4966fbf57e5e27c67fb923e81709d2683609d1` |
| `original/de/server.dll` | 266,240 | `b341730ba273255fb0099975f30a7b1a950e322be3a491bfd8e137781ac97f06` |
| `original/Europa1400Gold_TL.exe` | 2,850,888 | `6fe7a24c93192f6511bc8595eb82fd166db44f6cbeaf7c2f036838f3b6b4af45` |
| `original/Europa1400Gold.exe` | 2,301,952 | `7d1f178f6463ab41f90987451187a93056814293832a5d2c76444dbd087e3ae8` |
| `original/de/GildeGold_TL.exe` | 2,494,464 | `cd40c06ee82db8e240a32d50f24481dfa980594a6faebd5c55989ef08cb2f6d0` |
| `original/de/GildeGold.exe` | 2,301,952 | `d6f20fda136cd7ced612b96094e527a137f129543753f0fec0e357f6aecb3074` |

**SDK inputs** (ignored, not release assets): EN server none; DE server `references/vs2003-psdk/lib/` ([PSDK](platform-sdk-inputs.md)); Gold/GoldDE `references/mss-6.1c/mss32.lib` ([Miles](../references/mss-6.1c/README.md)) + `references/dxsdk8/lib/ddraw.lib` ([DX](directx-inputs.md)); T&L uses Miles, `references/dxsdk8/lib/d3dx8.lib` and PSDK.

## Prepare compiler images

Private [GHCR images](https://github.com/users/maci0/packages/container/package/guild-vc6-toolchains), pinned by digest in [toolchain-images.lock](../toolchain-images.lock). Auth: `crane auth login ghcr.io --username LOGIN --password-stdin` (package read token on stdin) or:
```sh
gh auth token | crane auth login ghcr.io --username "$(gh api user --jq .login)" --password-stdin
make setup
```

`EDITION=<goldtl|gold|server|golddetl|goldde|serverde|all>` (default `all`) filters `make setup`/`make setup-toolchains` (cache only). With reference files, `make doctor EDITION=goldtl` checks tools, GHCR/cache and hashes, then byte-compares one function (no verdict writes); `make smoke EDITION=goldtl` only compares. `make onboarding-check EDITION=goldtl` tests Docker-free fresh import and cache reuse (manual CI: self-hosted Linux x86_64 `guild-onboarding` runner with host tools, GHCR auth, `GUILD_REFERENCE_DIR`=reference directory). Local Docker build (`REBREW_TOOLCHAINS_DIR` overrides the path):
```sh
git clone --branch v1.21.0 https://github.com/maci0/recompile-toolchains.git ../recompile-toolchains
uv run --frozen rebrew toolchain build msvc-6.0-sp5 && uv run --frozen rebrew toolchain build msvc-6.0-sp5-pp && uv run --frozen rebrew toolchain build msvc-6.0-sp5-crt
```

Targets compile with their VC6 image (EN server, T&L `/MT` LIBCMT; Gold/GoldDE `/ML` LIBC; `rebrew-project.toml`) and link with `msvc-6.0-sp5-crt` ([Microsoft's `qsort`](directx-inputs.md#library-order), [facts](general-knowledge.md#configured-build)). `-docker.cmake` names are historical (`unshare` backend); `-DCMAKE_TOOLCHAIN_FILE` matches `--toolchain` (CMake 3.21+).

## Build trees

`raw_link` dirs (read by `rebrew status`): `build/` (`server.dll`, [EN server](#build-the-server), `gate.sh`); `build-serverde/` (DE `server.dll`, [DE server](#build-the-german-server)); `build/consolidation-baseline-pp/` (EN clients, [clients](../stubs/README.md#build), `gate.sh`); `build/golddetl/` ([DE T&L](#link-the-german-client)); `build/goldde/` ([DE Gold](#link-the-german-gold-client)).

## Link the German client

Needs `original/de/GildeGold_TL.exe`, PP & linker images (`/OPT:REF /OPT:ICF`; 5 stripped shared TUs appended to match native pre-`/OPT:REF` library resolution and TU count, in `cmake/clients.cmake`: `debug.c`, `cmd_a_math.c`, `shp_blit.c`, `d3_memory.c`, `evt_world.c`) -> `build/golddetl/GildeGold_TL.{exe,map}`:
```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build/golddetl -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" -DCMAKE_BUILD_TYPE=Release -DREBREW_BUILD_SERVER=OFF -DREBREW_BUILD_GOLDDETL=ON
uv run --frozen cmake --build build/golddetl --config Release --target gildegold_tl --parallel "$(nproc)"
```

## Link the German Gold client

Needs `original/de/GildeGold.exe`, PP, Miles (`/OPT:REF /OPT:ICF`). Above, substitute `build/goldde`, `-DREBREW_BUILD_GOLDDE=ON` and `--target gildegold` -> `build/goldde/GildeGold.{exe,map}`.

## Build the server

Needs `msvc-6.0-sp5` (`REBREW_LEGACY_SERVER_LAYOUT` + `REBREW_SERVER`) -> `build/server.{dll,map}` (keep maps paired; pass `--target` explicitly, default GoldTL). CMake reads sources and TU flags through Rebrew. Compiling proves no identity; `verify` neither compiles nor writes verdicts and exits 1 on differences. Configure, build and `cmp` with the [README commands](../README.md#build), then:
```sh
uv run --frozen rebrew verify --target server.dll --built build/server.dll --data --whole-binary --raw-link --dry-run --json
```

## Run the server gate

`REBREW_RUNNER=wine` adds `wine-load` (`Init`/`Exit`; needs `wine`, `i686-w64-mingw32-gcc`); other runners skip it. [scripts/gate.sh](../scripts/gate.sh) rebuilds `build/server.dll`, verifies tree integrity, functions, lint (Rebrew, Python, shell, CMake, C89 hygiene), toolchain pins, `cmp`, PE geometry (`.text` VSize `0x22846`, 100 imports), and T&L `d3dx8.lib` screening (if present). With `original/Europa1400Gold_TL.exe` + `d3dx8.lib`, also runs the GoldTL gate in `build/consolidation-baseline-pp/` (override `GOLDTL_BUILD_DIR`): Release rebuild + `scripts/goldtl_link.py`, `cmp`, `check-tu-data` (0 flagged), pure-C COMMON, and `verify --target Europa1400Gold_TL.exe --text --raw-link`. Writes both targets' verdicts: run only on stable sources. A matching binary proves no other check; report each separately ([rules](measure-traps.md)):
```sh
uv run --frozen bash scripts/gate.sh
```

## Build the German server

Needs `original/de/server.dll`, PSDK ([hashes](platform-sdk-inputs.md#local-files)), PP & linker -> `build-serverde/server.{dll,map}` ([hash](#reference-inputs), [analysis](de/decisions.md#german-server-file-identity)):
```sh
uv run --frozen cmake -G "Unix Makefiles" -S . -B build-serverde -DCMAKE_TOOLCHAIN_FILE="$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake" -DCMAKE_BUILD_TYPE=Release -DREBREW_BUILD_SERVER=OFF -DREBREW_BUILD_SERVERDE=ON -DREBREW_BUILD_GOLD=OFF -DREBREW_BUILD_GOLDTL=OFF -DREBREW_DEBUG_INFO=OFF
uv run --frozen cmake --build build-serverde --config Release --target server_de_dll --parallel "$(nproc)"
cmp original/de/server.dll build-serverde/server.dll
```

Run `verify` [as above](#build-the-server) with `--target server_de.dll --built build-serverde/server.dll`.

## Remove unused locals

`scripts/drop_unused_locals.py` reads C4101 warnings (ungated) from clean build logs of every tree (client shown), previews dropping 1 declarator/warning; `--apply` keeps edits only if `rebrew test <file> --source-targets --no-promote` preserves every row's status/similarity/matches (unused locals can affect stack frames; skips headers/`static`/side-effect inits/multiline decls; restores `rebrew-functions.toml` after each trial; `--skip-list FILE` excludes paths; `--json`). Afterwards rebuild all [trees](#build-trees) and run the [gate](#run-the-server-gate): functions without metadata rows are not byte-checked:
```sh
uv run --frozen cmake --build build/consolidation-baseline-pp --config Release --clean-first --parallel "$(nproc)" > .scratch/clients.log 2>&1
uv run --frozen python scripts/drop_unused_locals.py [--apply] .scratch/clients.log
```
