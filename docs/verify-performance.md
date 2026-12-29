# Verification and caches

Run the narrowest check for the claim ([measure-traps.md](measure-traps.md), [build.md](build.md)); `uv run --frozen rebrew verify ...`:
- `--data` / `--whole-binary`: existing image data/structure (no compile unless functions requested)
- `--text --raw-link`: placement + linked `EXACT` (checks functions + linked bytes)
- *(default)* / `--functions --data`: cached or fresh function/data checks
- `--no-cache`: rechecks verdicts (may reuse `.obj`)

Pass `--target` (default GoldTL), `--built`, and keep its `.map` beside it (or `--link-map`). `--text`, source scopes, `--context`, `--fix-sizes` also check functions (check `functions_checked` in JSON). `--dry-run` skips writes; `--no-promote` skips metadata updates while saving report/cache; `--raw-link` (implicit for configured `raw_link`) marks unmodified linker output. Linked `EXACT` needs matching bytes & VA.

**Caches**: image, `.obj`, verdict, and CMake trees have distinct inputs/lifetimes (warm `.obj` still compares; a valid verdict hit skips comparison but still enforces known-binding policy; CMake and test `.obj` are not interchangeable; never touch timestamps to skip header rebuilds). After an interrupted metadata write, run `rebrew metadata reconcile`. Separate lock wait from compile time and record cache state/host load before comparing timings; timeouts give no verdict (check process/locks before retrying); clear object cache via `uv run --frozen rebrew cache clear --force` (keep baselines/receipts).
