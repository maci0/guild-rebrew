# German targets (GOLDDETL, GOLDDE, SERVERDE)

German v2.06 targets share `src/` with English targets via stacked `/* ADDRESS: ... */` anchors. German-only differences use `#if` guards or edition-specific headers/TUs, never drifting copies.

| Target | Module | Reference | Status |
|---|---|---|---|
| `server_de.dll` | `SERVERDE` | `original/de/server.dll` (266,240 bytes, SHA-256 `b341730b...`) | Byte-identical (`0 B` diff); 314 `EXACT` functions |
| `GildeGold_TL.exe` | `GOLDDETL` | `original/de/GildeGold_TL.exe` (2,494,464 bytes, SHA-256 `cd40c06e...`, section-identical to Steam DE after SteamStub removal, `.text` SHA-256 `52877ae2...`) | Pure-C link (no `data-layout.s` or `symbol_stubs.c`); 181 `EXACT` + 4,413 `RELOC` (0 non-matching) |
| `GildeGold.exe` | `GOLDDE` | `original/de/GildeGold.exe` (2,301,952 bytes, SHA-256 `d6f20fda...`; mirrors `Europa1400Gold.exe`, see D21) | Pure-C link (no `data-layout.s` or `symbol_stubs.c`); 195 `EXACT` + 4,467 `RELOC` (0 non-matching) |

See [TODO.md](../TODO.md) for remaining whole-image parity work and run `uv run --frozen rebrew status --all-targets --json` for live verdicts.

| File | Content |
|---|---|
| [decisions.md](decisions.md) | Decisions, assumptions, open questions, and German server file-identity notes |
| `../../db/inventory-GildeGold_TL.exe.json` | German D3D8 client function inventory |
| `../../db/inventory-GildeGold.exe.json` | German DirectDraw client function inventory |
| `../../db/inventory-server_de.dll.json` | German server function inventory |

The one-off EN-to-DE onboarding pair CSVs and twin-replay scripts were retired after DE consolidation. All bindings now live in `rebrew-functions.toml` and stacked `/* ADDRESS: ... */` anchors; the historical ranking rules remain in [decisions.md](decisions.md) D13.

## Measuring German targets

```sh
uv run --frozen rebrew test --all --target GildeGold_TL.exe
uv run --frozen rebrew test --all --target GildeGold.exe
uv run --frozen rebrew test --all --target server_de.dll
```

## Reviewing additional twins and inventory extents

```sh
uv run --frozen rebrew source import-related --from Europa1400Gold_TL.exe \
  --target GildeGold_TL.exe --pair-evidence --json
uv run --frozen rebrew binary preview-extents --target GildeGold_TL.exe --json
```

Use server targets and maps for DLLs. Pair scores and caller refs are review evidence; apply accepted inventory changes via digest-guarded `rebrew binary repair-extents`.
