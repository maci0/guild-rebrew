# Contributing

Runnable path from clone to a first change. Details: [docs/build.md](docs/build.md),
project rules: [AGENTS.md](AGENTS.md).

## Setup (once per clone)

```sh
sudo apt-get install git cmake make build-essential docker.io util-linux llvm p7zip-full cabextract curl wine gcc-mingw-w64-i686 clang clang-format clang-tidy pre-commit shellcheck
make setup-python   # Python loop only: uv sync --frozen --extra dev + cmake-lint cache warm + both git hooks
make setup          # native builds too; fails fast if uv/pre-commit/git/clang-format/clang-tidy/shellcheck/cmake(3.21+)/docker/unshare/llvm-ar/7z/cabextract/wine or the sibling recompile-toolchains checkout is missing/unreachable
```

`make setup` also fails pre-sync when the sibling `recompile-toolchains`
checkout is not at the pinned commit
`76a3dced0a44424c271df63cefc78dd10a918e8e` — clone it and check out that
pin before running `make setup` (docs/build.md#prepare-compiler-images).
In a linked worktree of an existing checkout, expose the primary
checkout's gitignored reference binaries with
`uv run --frozen python scripts/link_worktree_original.py` (no-op when
`original/` already exists); a fresh clone must supply its own files
under `original/` (docs/build.md#reference-inputs).

Install `uv` first (see docs/build.md#prerequisites); `make setup` names
missing tools (`uv`, pre-commit, git, clang-format/clang-tidy, shellcheck,
cmake 3.21+, docker, unshare, `llvm-ar`, `7z`, `cabextract`, `wine`,
`i686-w64-mingw32-gcc`) and the sibling `recompile-toolchains` checkout
(`REBREW_TOOLCHAINS_DIR` overrides).
`curl` serves the SDK downloads in docs/build.md.

Python-only loops (`make test`/`make lint`, no native builds) can skip the
docker/unshare/cmake/toolchain probes: `make setup-python` runs the same
sync, cmake-lint cache warm and hook install without them (and without the
`clang-format`/`clang-tidy` probes, which only the staged C hooks need).
Native `rebrew test`/CMake builds still need docker, `unshare`, `cmake`,
the toolchain checkout and `original/` (below).

```sh
make help    # list every entry point
make check   # before pushing: make lint + fmt-c-check + make test (remaining staged-only hooks excluded; see below)
```

`uv` fetches Python 3.15.2 (`.python-version`) if missing. Native builds
also need the reference binaries under `original/` and compiler images;
see docs/build.md#reference-inputs and docs/build.md#prepare-compiler-images.
Without `original/`, `rebrew test`/`verify` fail naming the missing file.

## Edit–test loop

```sh
make test                                   # whole Python suite (tests/)
make test FILE=tests/test_gate.py           # one file
make test FILE='tests/test_gate.py::test_verification_rejects_drift'  # one test (all parametrized drift cases)
uv run --frozen rebrew test 0x00499950 --no-promote --json  # one native function
```

On a fresh clone that has never synced the `dev` extra, plain
`uv run --frozen pytest` fails (`Failed to spawn: pytest`); after
`make setup` (which syncs `--extra dev`) the plain form works. Pass
`--extra dev` in the raw commands below so they also work before
that first sync. A narrowed `FILE=` runs serially (`-n 0` in the
Makefile): xdist startup costs seconds and buys nothing for one
file/test; the whole suite stays parallel.

The native single-function loop also needs the reference binary
under `original/` and the prepared compiler images
(docs/build.md#reference-inputs, docs/build.md#prepare-compiler-images);
without them `rebrew test` exits 2 naming the missing file.

## Before pushing

```sh
make check   # = make lint + fmt-c-check + make test; see `make help` for each piece
```

`make lint` is whole-tree: ruff + black --check + ty + c89 hygiene +
gate-configs parse + bash -n/shellcheck + cmake-lint. It names every
missing `shellcheck`/`pre-commit` tool (with the apt install) before
any stage runs; the commit hooks also need
`clang-format`/`clang-tidy`. `make check` runs `make fmt-c-check`
(changed C files, same clang-format as the commit hook) but not the other
staged-only hooks (`clang-tidy`, `no-library-code`): rely on the commit
hooks for those (host clang-tidy cannot parse most MSVC-targeted TUs, and
`no-library-code` needs `original/` + toolchain images). The native server
gate (`scripts/gate.sh`, docs/build.md#run-the-server-gate) is separate:
it needs `original/`, toolchain images and Wine, and writes verdicts --
run it only from stable sources, not as part of `make check`.

Log each deliverable's change in [docs/provenance.md](docs/provenance.md):
date, change, reason, evidence, decision owner, and verification.
Append reversals as new entries; never edit an old entry.

No CI workflow runs in-repo; `.pre-commit-config.yaml` (installed above)
is the local gate and the pre-push hook refreshes README stats. The
hooks also run `clang-format`, `clang-tidy` and `no-library-code` on
staged files only (both clang tools on C/C++) -- the tree is not formatted wholesale, so
`pre-commit run --all-files` fails on untouched files by design; run
`make lint` for the whole-tree check. To run the same clang-format check
locally before committing, use `make fmt-c-check` (C/C++ files changed vs
HEAD only). Match `cmake-lint`'s Python 3.14.10
pin -- it is documented in docs/build.md, not the project Python (3.15).

## Adding a script test

Drop `tests/test_<thing>.py`; `testpaths` in `pyproject.toml` picks it up.
No registration needed. Run it alone first: `make test FILE=tests/test_<thing>.py`.

## Generated files

README status graphics regenerate with
`uv run --frozen python scripts/refresh_readme_status.py` (the pre-push
hook does this and blocks the push if the outputs need committing).
Never hand-edit `rebrew-functions.toml` / `rebrew-data.toml` -- use the
`rebrew` CLI (see AGENTS.md).
