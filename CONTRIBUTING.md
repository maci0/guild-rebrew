# Contributing

Quick path from clone to first change. Details: [docs/build.md](docs/build.md); rules: [AGENTS.md](AGENTS.md).

## Setup (once per clone)

Install `uv` ([docs/build.md#prerequisites](docs/build.md#prerequisites)), then:

```sh
sudo apt-get install git cmake make build-essential util-linux pkg-config libjson-c-dev p7zip-full cabextract curl wine gcc-mingw-w64-i686 clang clang-format clang-tidy pre-commit shellcheck
make setup-python   # Python loop only: dev sync + cmake-lint cache warm + git hooks
make setup          # full native setup (authenticate Crane to GHCR first)
```

- [Install Crane and authenticate to GHCR](docs/build.md#prepare-compiler-images) before `make setup`.
- Linked worktrees: run `uv run --frozen python scripts/link_worktree_original.py` to expose the primary checkout's gitignored `original/` (no-op if present). Fresh clones must supply `original/` ([docs/build.md#reference-inputs](docs/build.md#reference-inputs)).
- `make setup-python` skips crane/unshare/cmake/toolchain and `clang-format`/`clang-tidy` probes (only staged C hooks need clang tools). `make setup` checks all tools (`uv`, `pre-commit`, `git`, `clang-format`, `clang-tidy`, `shellcheck`, `cmake` 3.21+, `crane`, `unshare`, `7z`, `cabextract`, `wine`, `i686-w64-mingw32-gcc`); `curl` serves SDK downloads. `uv` fetches Python 3.15.2 (`.python-version`) automatically.
- Native `rebrew test`/CMake builds require `unshare`, `cmake`, compiler images, and `original/` (otherwise `rebrew test`/`verify` fail naming the missing file).
- `make help` lists all entry points; `make check` runs `make lint` + `make fmt-c-check` + `make test`.

## Edit-test loop

```sh
make test                                                               # full Python suite (tests/)
make test FILE=tests/test_gate.py                                       # single file (-n 0)
make test FILE='tests/test_gate.py::test_verification_rejects_drift'    # single test (-n 0)
uv run --frozen rebrew test 0x00499950 --no-promote --json              # single native function
```

Before first `make setup`/`--extra dev` sync, plain `uv run --frozen pytest` fails (`Failed to spawn: pytest`); pass `--extra dev` in raw commands until synced. Narrowed `FILE=` runs serially (`-n 0` in the Makefile); full suite runs in parallel. Native `rebrew test` exits 2 naming any missing `original/` file or compiler image.

## Before pushing

```sh
make check   # make lint + fmt-c-check + make test
```

- `make lint` runs whole-tree: `ruff`, `black --check`, `ty`, C89 hygiene, `check_gate_configs.py`, `bash -n`/`shellcheck`, and `cmake-lint` (Python 3.14.10 pin; see [docs/build.md#check-cmake-listfiles](docs/build.md#check-cmake-listfiles)), reporting missing `shellcheck`/`pre-commit` tools up front.
- `make check` adds `make fmt-c-check` (changed C/C++ files vs `HEAD`) but excludes staged-only hooks (`clang-tidy`, `no-library-code`), which run on commit (host `clang-tidy` cannot parse most MSVC TUs; `no-library-code` requires `original/` + images). Because untouched C files are not formatted wholesale, `pre-commit run --all-files` fails by design; use `make lint` whole-tree.
- `.pre-commit-config.yaml` and `.githooks/pre-push` (which refreshes README status graphics and blocks push if outputs need committing) are the local gates. In `.github/workflows/`, `statemachine-atlas.yml` deploys the atlas on pushes to `main` and `onboarding.yml` is `workflow_dispatch`.
- The native gate (`scripts/gate.sh`, [docs/build.md#run-the-server-gate](docs/build.md#run-the-server-gate)) covers `server.dll` and `Europa1400Gold_TL.exe`, needs `original/`, images, and Wine, and writes verdicts; run only on stable sources, outside `make check`.
- Log each deliverable in [docs/provenance.md](docs/provenance.md) (date, change, reason, evidence, decision owner, verification); append reversals as new entries, never edit old entries.

## Adding a script test

Add `tests/test_<thing>.py` (`pyproject.toml` `testpaths` auto-discovers it); run `make test FILE=tests/test_<thing>.py`.

## Generated files

Regenerate README status graphics via `uv run --frozen python scripts/refresh_readme_status.py`. Never hand-edit `rebrew-functions.toml` or `rebrew-data.toml`; use `rebrew` CLI ([AGENTS.md](AGENTS.md)).
