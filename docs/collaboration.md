# Git and BinSync

Use narrow branches/worktrees, split file/layout ownership before parallel edits, and use separate build dirs or one linker writer (metadata locks protect neither source edits nor links). Submit affected-target checks; edit metadata via Rebrew writers only.

BinSync exchanges reviewed names, prototypes, comments, locals, globals, and types, never `STATUS`, flags, or byte claims, and never replaces source review.

## State repos & exchange

One ignored Git repo per exact reference (`binsync_state_dir`), unique user/branch per analyst/bridge, separate checkouts per live client (never switch branches under another): `server.dll`->`binsync/`, `Europa1400Gold_TL.exe`->`binsync-goldtl/`, `Europa1400Gold.exe`->`binsync-gold/`, `GildeGold_TL.exe`->`binsync-golddetl/`, `GildeGold.exe`->`binsync-goldde/`, `server_de.dll`->`binsync-serverde/`. Preserve archived `binsync-2026-09-22/` (older non-reference binary with user annotations) and all state repos. Names or source similarity do not make a state repo compatible.

```sh
uv run --frozen --extra binsync rebrew binsync {summary|diff} binsync --target server.dll --json
uv run --frozen --extra binsync rebrew {pull|push} binsync --target server.dll --user REBREW_USER --dry-run --json   # pull: add --no-git
```

Substitute each client's state dir/target. Use dedicated `REBREW_USER` != bridge user (`pull` excludes its branch, `push` writes it; never infer from `binsync/metadata.toml`). Resolve binary/health/field conflicts first (`diff` exits 1 on diffs; `pull --no-git` cannot see unfetched remote state). Review `--dry-run`, apply, re-test C, check `git diff`. `push` commits locally (`--git-push` publishes); watch loops on request only. Ghidra updates on plugin pull; pseudocode is advisory (verify native asm, binary hashes, tool versions; start read-only, preview types, keep attested names; never bulk-import partial layouts or conflicting private names).
