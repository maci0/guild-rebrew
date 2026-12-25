# German v2.06 target (GildeGold_TL.exe, module GOLDDETL)

Reference: GOG DE `GildeGold_TL.exe` (D3D8, SHA-256 `cd40c06e...`), section-identical to Steam DE `Europa1400Gold.exe` after SteamStub removal (`.text` SHA-256 `52877ae2...`); place at `original/de/GildeGold_TL.exe`.

Shares `src/` with English TL via stacked `/* ADDRESS: GOLDDETL 0x... */` anchors; German-only differences use `#if` or German-only TUs, never copies.

| File | Content |
|---|---|
| `map-en-de.csv` | EN TL -> DE exact body-hash pairs (no `method` col; treated as `hash`) |
| `map-en-de-aligned.csv` | Link-order alignment pairs between hash anchors (`gap`, `dup`) |
| `map-en-de-native.csv` | Normalized native body pairs (with hash and prior DE measurement) |
| `map-en-de-sig.csv` | Signature pairs (lowest rank) |
| `map-en-de-{callee,gapmnem,global,review}.csv` | Extra `de_bind_twins.py` pair sources (rules in `decisions.md` D13; generators removed) |
| `map-en-de-measured.csv` | Measured `RELOC` pairs |
| `map-exclude.csv` | Exact EN->DE pairs `de_bind_twins.py` skips (with reasons; either side may pair elsewhere) |
| `map-server-en-de{,-native,-callee,-review}.csv` | Server pair sources (`review` first; `callee` ranks with `native`) |
| `map-en-de-gold.csv` | English Gold -> `GildeGold.exe` pairs (`body` masked bodies, `order` link order, `review` call sites) |
| `decisions.md` | Decisions, assumptions, open questions |
| `../../db/inventory-GildeGold{_TL,}.exe.json` | German D3D8 and DirectDraw function inventories |

Maps/inventories derive from Lennard's Ghidra export (used with permission). `scripts/de_bind_twins.py` ranks unbound pairs (`pair_rank`): `review` (-1) > empty/`hash` (0) > `native`/`measured`/`callee` (1) > alignment/`gapmnem`/`global` (2, by `method`) > `sig` (3); ties break by map order, EN VA, DE VA. Skips `map-exclude.csv` and already-bound DE VAs. Measure with `rebrew test --all --target GildeGold_TL.exe`.

Historical baseline (2026-11-27, upstream `a66112fe`; see `docs/TODO.md` for current): 4,141 twins bound, 3,126 matched (132 `EXACT`, 2,994 `RELOC`, 38.3% `.text`); 3,125/3,509 English-matched twins matched; 364 `NEAR_MATCHING`, 20 `STUB`, 505 `SIZE_MISMATCH`.

## GildeGold.exe (module GOLDDE)

German DirectDraw client (SHA-256 `d6f20fda136cd7ced612b96094e527a137f129543753f0fec0e357f6aecb3074`) at `original/de/GildeGold.exe`; mirrors `Europa1400Gold.exe` (D21):

```sh
uv run --frozen python scripts/de_bind_twins.py --help   # mode `gold`
uv run --frozen rebrew test --all --target GildeGold.exe
```

## Reviewing additional twins and inventory extents

```sh
mkdir -p .scratch
sed '1s/^en_va,de_va/source_va,destination_va/' docs/de/map-en-de.csv > .scratch/client-pair-anchors.csv
uv run --frozen rebrew source import-related --from Europa1400Gold_TL.exe \
  --target GildeGold_TL.exe --pair-evidence --pair-anchors .scratch/client-pair-anchors.csv --json
uv run --frozen rebrew binary preview-extents --target GildeGold_TL.exe --json
```

Use server targets/maps for DLLs. Pair scores and caller refs are review evidence; apply accepted inventory changes via digest-guarded `binary repair-extents`.

## Moving the German work onto a new upstream main

Replay German work instead of `git rebase` (frequent upstream moves/renames conflict); keep prior ref as `OLD` with merge base `BASE`:

1. Branch from upstream `main` and run `uv sync --frozen`.
2. Move ignored SQLite/journal files aside (`rebrew-metadata.sqlite3*`, `.rebrew/metadata-journal.toml`, `.rebrew/metadata-replication.toml`) so Rebrew reloads from the new branch's TOML.
3. Copy `OLD`-added files (`git diff --name-status BASE OLD`, status `A`) and `git apply --3way` `OLD`'s hunks for `CMakeLists.txt`, `cmake/server.cmake`, `rebrew-project.toml`, and `docs/provenance.md`.
4. Replay `GOLDDETL`/`SERVERDE` rows against current English symbol paths via `scripts/de_replay_rows.py rows.json --apply` (locked writers; `LIBRARY` rows unanchored) and `scripts/de_dedupe_anchors.py --apply`.
5. Port function edits with `scripts/de_port_edits.py BASE OLD files.txt --apply` (ports unchanged-upstream bodies; lists upstream-edited functions and top-level lines for manual merge).
6. Re-record `source.definitions` assembly evidence at new locations (`document_assembly`) and refresh English evidence staled by German edits.
7. Verify all five targets (compare DE verdicts vs `OLD` and EN/Gold verdicts in edited files vs upstream), regenerate `stubs/goldtl/symbol_stubs.c`, relink clients, and run `scripts/gate.sh` + `rebrew lint --warnings-as-errors --all-targets`.
