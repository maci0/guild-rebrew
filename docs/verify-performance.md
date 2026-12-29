# Verification and caches

Run the narrowest check for the claim ([measure-traps.md](measure-traps.md), [build.md](build.md)); `uv run --frozen rebrew verify ...`:
- `--data` / `--whole-binary`: existing image data/structure (no compile unless functions requested)
- `--text --raw-link`: placement + linked `EXACT` (checks functions + linked bytes)
- *(default)* / `--functions --data`: cached or fresh function/data checks
- `--no-cache`: rechecks verdicts (may reuse `.obj`)

Pass `--target` (default GoldTL), `--built`, and keep its `.map` beside it (or `--link-map`). `--text`, source scopes, `--context`, `--fix-sizes` also check functions (check `functions_checked` in JSON). `--dry-run` skips writes; `--no-promote` skips metadata updates while saving report/cache; `--raw-link` (implicit for configured `raw_link`) marks unmodified linker output. Linked `EXACT` needs matching bytes & VA.

**Caches**: image, `.obj`, verdict, and CMake trees have distinct inputs/lifetimes (warm `.obj` still compares; valid verdict hit enforces known-binding policy; CMake `.obj` != test `.obj`; never touch timestamps to skip header rebuilds). `unshare` uses immutable images (no host fallback; [prerequisites](build.md#prerequisites)). Metadata reads ignored `rebrew-metadata.sqlite3`, writes SQLite + TOML (`rebrew metadata reconcile` after interruption). Separate lock wait from compile time; timeouts give no verdict; clear object cache via `uv run --frozen rebrew cache clear --force` (keep baselines/receipts).
