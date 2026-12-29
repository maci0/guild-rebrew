# German targets (GOLDDETL, GOLDDE, SERVERDE)

German v2.06 targets share `src/` via stacked `/* ADDRESS: ... */` anchors; DE-only diffs use `#if` guards or edition headers/TUs (no copies). Live status: `uv run --frozen rebrew status --all-targets --json`; open parity work: [TODO.md](../TODO.md).

| Target (`MODULE`) | Reference (size, SHA-256) | Status |
|---|---|---|
| `server_de.dll` (`SERVERDE`) | `original/de/server.dll` (266,240B, `b341730b...`) | Byte-identical (0B diff); 314 `EXACT` |
| `GildeGold_TL.exe` (`GOLDDETL`) | `original/de/GildeGold_TL.exe` (2,494,464B, `cd40c06e...`; sections match unpacked Steam DE, `.text` `52877ae2...`) | Pure-C link (no `data-layout.s`/`symbol_stubs.c`); 181 `EXACT` + 4,413 `RELOC` (0 non-matching) |
| `GildeGold.exe` (`GOLDDE`) | `original/de/GildeGold.exe` (2,301,952B, `d6f20fda...`; mirrors `Europa1400Gold.exe`, D21) | Pure-C link; 195 `EXACT` + 4,467 `RELOC` (0 non-matching) |

Files: [decisions.md](decisions.md) (decisions, assumptions, open items, DE server identity; historical D13 ranking after onboarding CSV/script retirement), `db/inventory-{GildeGold_TL.exe,GildeGold.exe,server_de.dll}.json`.

```sh
uv run --frozen rebrew test --all --target GildeGold_TL.exe  # or GildeGold.exe, server_de.dll
uv run --frozen rebrew source import-related --from Europa1400Gold_TL.exe --target GildeGold_TL.exe --pair-evidence --json
uv run --frozen rebrew binary preview-extents --target GildeGold_TL.exe --json
```

Use server targets/maps for DLLs. Pair scores and caller refs are evidence to review, not proof; apply reviewed inventory edits with digest-guarded `rebrew binary repair-extents`.
