# Verification and caches

Narrowest check for the claim ([measure-traps.md](measure-traps.md), [build.md](build.md)); `uv run --frozen rebrew verify ...`:
- `--data` / `--whole-binary`: existing image data/structure (no compile unless functions requested)
- `--text --raw-link`: placement + linked `EXACT` (checks functions + linked bytes)
- *(default)* / `--functions --data`: cached or fresh function/data checks
- `--no-cache`: rechecks verdicts (may reuse `.obj`)

Pass `--target` (default GoldTL) and `--built` with its `.map` beside it (or `--link-map`). `--text`, source scopes, `--context`, `--fix-sizes` also check functions, even with image checks (see `functions_checked` in JSON). `--dry-run` skips writes; `--no-promote` skips metadata updates while saving report/cache; `--raw-link` (implicit for configured `raw_link`) asserts unmodified linker output. Linked `EXACT` needs matching bytes & VA.

**Caches**: image, `.obj`, verdict, and CMake trees have distinct inputs/lifetimes (warm `.obj` still compares; a valid verdict hit can skip that but still enforces known-binding policy; CMake and test `.obj` can differ in flags, defines and compiler-visible paths, so never swap them; never retime generated files to avoid rebuilds). After an interrupted [metadata](../AGENTS.md#local-setup) write, run `rebrew metadata reconcile`. For timings, separate lock wait from compile time and record cache state/host load; a timeout is no verdict (check process/locks before retrying); clear objects: `uv run --frozen rebrew cache clear --force` (keep baselines/receipts).
