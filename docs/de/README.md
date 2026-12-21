# German v2.06 target (GildeGold_TL.exe, module GOLDDETL)

Reference: GOG DE `GildeGold_TL.exe` (D3D8 client, SHA-256 `cd40c06e...`), byte-identical in all sections to the
Steam DE `Europa1400Gold.exe` after SteamStub removal (`.text` SHA-256 `52877ae2...`). Place it at
`original/de/GildeGold_TL.exe`.

The German build shares `src/` with the English TL. German twins get a stacked `/* ADDRESS: GOLDDETL 0x... */`
anchor above the shared definition; German-only differences belong in the same source (`#if`) or in their own
translation units, never in copies.

| File | Content |
|---|---|
| `map-en-de.csv` | EN TL -> DE function pairs by exact body hash (no `method` column; binder treats it as `hash`) |
| `map-en-de-aligned.csv` | pairs from link-order alignment between hash anchors (`method`: `gap`, `dup`) |
| `map-en-de-native.csv` | pairs from normalized native bodies (with hash and earlier DE measurement) |
| `map-en-de-sig.csv` | pairs from function signatures (ranked last; see `pair_rank`) |
| `map-en-de-callee.csv`, `map-en-de-gapmnem.csv`, `map-en-de-global.csv`, `map-en-de-review.csv` | additional pair sources for `de_bind_twins.py` (see rank order below); generation rules in `decisions.md` D13 (the generator scripts named there are not in the tree) |
| `map-en-de-measured.csv` | measured RELOC pairs for `de_bind_twins.py` |
| `map-exclude.csv` | EN->DE pairs `de_bind_twins.py` leaves unbound, with reasons; the binder skips that exact pair (either side may pair elsewhere) |
| `map-server-en-de.csv`, `map-server-en-de-native.csv` | server pairs (hash/gap/dup and normalized native bodies) |
| `map-server-en-de-callee.csv`, `map-server-en-de-review.csv` | additional server pair sources for `de_bind_twins.py` (callee ranks with native; review ranks first) |
| `map-en-de-gold.csv` | English Gold -> `GildeGold.exe` function pairs (`method`: `body` equal native bodies with operands masked, `order` link order, `review` call-site evidence) |
| `decisions.md` | decisions, assumptions and open questions for the German targets |
| `../../db/inventory-GildeGold_TL.exe.json` | German function inventory |
| `../../db/inventory-GildeGold.exe.json` | German DirectDraw client function inventory |

Maps and inventory come from Lennard's work on the German build (Ghidra export, used with permission).
`scripts/de_bind_twins.py` binds unbound twins by trying, in rank order
(`pair_rank` in `scripts/de_bind_twins.py`): reviewed pairs (-1) first;
empty/`hash`-method rows (0); native, measured and callee pairs (1);
link-order alignment, gap-mnemonic and global-mnemonic rows (2, by
`method`); signature pairs (3). Ties keep map order, then English VA, then
German VA. It skips pairs in `map-exclude.csv` and German addresses already
bound to another definition. `rebrew test --all --target GildeGold_TL.exe`
measures them.

Historical baseline 2026-11-27 (upstream a66112fe), recorded at the time --
not current coverage (see `docs/TODO.md` for the current snapshot): 4,141 twins bound, 3,126 byte-identical (132 EXACT, 2,994 RELOC),
38.3 % of German `.text`. Of the English-matched twins 3,125 of 3,509 match; 364 NEAR_MATCHING and 20 STUB are
German-specific work. The 505 SIZE_MISMATCH are unfinished in English too.

## GildeGold.exe (module GOLDDE)

The German DirectDraw client, SHA-256 `d6f20fda136cd7ced612b96094e527a137f129543753f0fec0e357f6aecb3074`, belongs at
`original/de/GildeGold.exe`. It mirrors `Europa1400Gold.exe` (D21). Bind and measure with:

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

Use the server targets and their map for the DLLs. Pair scores and caller
references are review evidence. Use the ordinary digest-guarded
`binary repair-extents` for accepted inventory changes.

## Moving the German work onto a new upstream main

Upstream (maci0/guild-rebrew) moves, merges and renames source files often, so a literal
`git rebase` conflicts in nearly every commit. The German work is replayed instead;
the previous state stays available as a ref (below: OLD, with BASE its merge base):

1. Branch from upstream main and `uv sync --frozen` (upstream pins rebrew).
2. Move the ignored SQLite replica aside (`rebrew-metadata.sqlite3*`, `.rebrew/metadata-journal.toml`,
   `.rebrew/metadata-replication.toml`); otherwise rebrew keeps reading the old branch's metadata.
   The first write re-initializes it from the TOML of the new branch.
3. Copy the files OLD added (`git diff --name-status BASE OLD`, status A) and apply OLD's hunks of
   `CMakeLists.txt`, `cmake/server.cmake`, `rebrew-project.toml` and `docs/provenance.md` (`git apply --3way`).
4. German rows: list OLD's GOLDDETL/SERVERDE rows with the file of the current English row that has
   the same object symbol, then `scripts/de_replay_rows.py rows.json --apply` (anchors + rows through
   the locked writers; LIBRARY rows without anchors) and `scripts/de_dedupe_anchors.py --apply`.
5. Content edits: `scripts/de_port_edits.py BASE OLD files.txt --apply` ports every changed function
   whose upstream text still equals BASE's; it lists functions changed upstream and non-declaration
   top-level lines (includes, `#if` guards) for a manual merge.
6. Assembly evidence recorded for German modules (`source.definitions`): `document_assembly` again at
   the new locations; re-record English evidence made stale by German edits with upstream's current text.
7. Measure all five targets. Compare German verdicts with OLD and English/Gold verdicts
   in changed files with upstream's stored values. Regenerate
   `stubs/goldtl/symbol_stubs.c` from a GoldTL link log, relink both clients, and run
   `scripts/gate.sh` and `rebrew lint --warnings-as-errors --all-targets`.
