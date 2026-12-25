# Git and BinSync

The project repository contains C, headers, configuration, layouts, native evidence and
managed metadata. Use a narrow branch/worktree and agree on source, header and
layout ownership before parallel edits. Use separate build directories or one
linker writer; metadata locks protect neither source edits nor links. Submit
affected-target checks with changes. Rebrew writers own metadata edits.

BinSync is optional analysis exchange. It carries reviewed names, prototypes,
comments, locals, globals and types. It does not import STATUS, compiler flags or
byte-match claims, and does not replace source review.

## State repositories

Use one state Git repository per exact reference binary. Give each
analyst and bridge its own BinSync username and branch. Use separate checkouts
for live clients with different users; do not switch branches under another client.

Each reference binary has an ignored state repository, set by
`binsync_state_dir` in `rebrew-project.toml`:

| Target | State directory |
|---|---|
| `server.dll` | `binsync/` |
| `Europa1400Gold_TL.exe` | `binsync-goldtl/` |
| `Europa1400Gold.exe` | `binsync-gold/` |
| `GildeGold_TL.exe` | `binsync-golddetl/` |
| `GildeGold.exe` | `binsync-goldde/` |
| `server_de.dll` | `binsync-serverde/` |

`binsync-2026-09-22/` is the archived September state. It is bound to a binary that
differs from the configured references and holds the user's own annotations.
Preserve that archive and all existing state repositories. Names and source similarity do not
establish a compatible state repository.

## Review an exchange

```sh
uv run --frozen --extra binsync rebrew binsync summary binsync --target server.dll --json
uv run --frozen --extra binsync rebrew binsync diff binsync --target server.dll --json
uv run --frozen --extra binsync rebrew binsync pull binsync --target server.dll --user REBREW_USER --no-git --dry-run --json
uv run --frozen --extra binsync rebrew binsync push binsync --target server.dll --user REBREW_USER --dry-run --json
```

For clients, substitute their state dir and target. Use a dedicated `REBREW_USER` distinct from the live bridge's username (`pull` excludes Rebrew's branch, `push` writes it; never infer it from `binsync/metadata.toml`). Resolve binary, state-health, and field conflicts first (`diff` exits 1 on diffs; `--no-git` uses locally fetched state and cannot inspect unseen remotes). Drop `--dry-run` only after reviewing the preview, then re-test C contracts and inspect `git diff`. `push` commits locally by default (`--git-push` publishes). Watch loops require explicit request.

## Decompiler connections

State exports do not update Ghidra until its BinSync plugin pulls. Pseudocode is advisory (past pseudocode omitted x87 work); verify native instructions. Match binary hashes and tool versions, start read-only, preserve attested names, preview types before import, and never bulk-import partial layouts or conflicting private names.

Older write-ups: [archive](goal-history.md#full-notebooks).
