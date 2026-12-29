# Contributing

Clone to PR ([docs/build.md](docs/build.md), [AGENTS.md](AGENTS.md)).

## Setup

Install [prerequisites](docs/build.md#prerequisites), `wine`, `gcc-mingw-w64-i686`; [Install Crane and authenticate to GHCR](docs/build.md#prepare-compiler-images), then:
```sh
make setup-python   # Python only (clang needed only for staged C)
make setup          # native
```

Worktrees: `uv run --frozen python scripts/link_worktree_original.py` links the primary checkout's ignored `original/` (no-op if present); fresh clones supply `original/` ([hashes](docs/build.md#reference-inputs)).

## Test & push

```sh
make test                                                           # all, parallel
make test FILE=tests/test_gate.py                                   # one file or `file.py::test`
make check
```

`FILE=` runs serially (`-n 0` in the Makefile). Native [`rebrew test`](README.md#contribute) exits 2 naming missing `original/` or images. Add tests as `tests/test_<thing>.py`.

- `make lint`: `ruff`, `black --check`, `ty`, C89 hygiene, `check_gate_configs.py`, `bash -n`/`shellcheck`, `cmake-lint` ([pin](docs/build.md#check-cmake-listfiles)); reports missing `shellcheck`/`pre-commit` first.
- `make check`: `lint`, `fmt-c-check` (changed C/C++ vs `HEAD`), `test`; not commit-only hooks (`clang-tidy`, which cannot parse most MSVC TUs; `no-library-code`, which needs `original/` and images). `pre-commit run --all-files` fails by design on untouched C; use `make lint`.
- Hooks/CI: `.pre-commit-config.yaml`, `.githooks/pre-push` ([figures](docs/status.md#refresh--dashboard)), `statemachine-atlas.yml` (deploys the atlas from `main`), `onboarding.yml` (`workflow_dispatch`). Native gate ([gate.sh](docs/build.md#run-the-server-gate)) is outside `make check`.
- Log deliverables and reversals in append-only [docs/provenance.md](docs/provenance.md); edit metadata only through [Rebrew](AGENTS.md#source-addresses-and-metadata).
