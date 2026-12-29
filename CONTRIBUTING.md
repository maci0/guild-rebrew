# Contributing

Quick path from clone to PR ([docs/build.md](docs/build.md), [AGENTS.md](AGENTS.md)).

## Setup

Install `uv` ([prerequisites](docs/build.md#prerequisites)) and [Install Crane and authenticate to GHCR](docs/build.md#prepare-compiler-images), then:
```sh
sudo apt-get install git cmake make build-essential util-linux pkg-config libjson-c-dev p7zip-full cabextract curl wine gcc-mingw-w64-i686 clang clang-format clang-tidy pre-commit shellcheck
make setup-python   # dev sync + cmake-lint cache + hooks (skips native/clang probes)
make setup          # full native setup (uv/pre-commit/git/clang/shellcheck/cmake 3.21+/crane/unshare/7z/cabextract/wine/mingw)
```

`uv` installs Python 3.15.2 automatically. Worktrees: `uv run --frozen python scripts/link_worktree_original.py` links primary `original/`; fresh clones supply `original/` ([hashes](docs/build.md#reference-inputs)). `make help` lists targets.

## Test & push

```sh
make test                                                           # full parallel suite (tests/)
make test FILE=tests/test_gate.py                                   # single file (-n 0)
uv run --frozen rebrew test 0x00499950 --no-promote --json          # single native function
make check                                                          # lint + fmt-c-check + test
```

Before `--extra dev` sync, raw `uv run --frozen pytest` fails. Narrowed `FILE=` runs serially (`-n 0` in the Makefile). Native `rebrew test` exits 2 naming missing `original/` or images. Add tests as `tests/test_<thing>.py`.

- `make lint`: `ruff`, `black --check`, `ty`, C89 hygiene, `check_gate_configs.py`, `bash -n`/`shellcheck`, `cmake-lint` (Python 3.14.10; [docs/build.md#check-cmake-listfiles](docs/build.md#check-cmake-listfiles)).
- `make check` adds `fmt-c-check` (changed C/C++ vs `HEAD`), excluding commit-only hooks (`clang-tidy`, `no-library-code`). Use `make lint` whole-tree (`pre-commit run --all-files` fails on untouched C).
- Hooks/CI: `.pre-commit-config.yaml`, `.githooks/pre-push` (runs `scripts/refresh_readme_status.py`), `statemachine-atlas.yml` (`main`), `onboarding.yml` (`workflow_dispatch`). Native gate ([gate.sh](docs/build.md#run-the-server-gate)) writes verdicts — run on stable sources outside `make check`.
- Append deliverables to [docs/provenance.md](docs/provenance.md) (never edit old entries); edit `rebrew-{functions,data}.toml` only via `rebrew` CLI.
