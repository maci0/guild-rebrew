# Current work

## Status

`uv run --frozen rebrew status --all-targets --json` reports stored verdicts. README SVGs are canonical (`scripts/refresh_readme_status.py`).

- English server (`server.dll`): byte-identical (286,720 bytes).
- German server (`server_de.dll`): byte-identical.
- English T&L client (`Europa1400Gold_TL.exe`): byte-identical (2,850,888 bytes) from pure C (`/DEBUG`, no `data-layout.s` or `symbol_stubs.c`).
- German T&L client (`GildeGold_TL.exe`): pure C (`/OPT:REF /OPT:ICF`, no `data-layout.s` or `symbol_stubs.c`). Closing remaining `.text`, `.rdata`, `.data`, and `.bss` diffs to reach byte identity.
- Gold pair (`Europa1400Gold.exe`, `GildeGold.exe`): `/OPT:REF /OPT:ICF`, `symbol_stubs.c` removed; `stubs/gold{,de}/data-layout.s` remain until the pure-C `COMMON` migration lands.

See [Server and client gates](build.md#run-the-server-gate) and [Client builds](../stubs/README.md).

## Open work

1. **Finish `GildeGold_TL.exe` byte identity**: align edition-specific `*_storage.h` / `COMMON` `.bss` extents (`REF 0xf03304`), verify `.text`, `.rdata`, and `.data` parity after TU consolidation and unguarded `/OPT:REF` units (`sfx.c`, `sb.c`, `movie.c`, `main.c`, `minigzip.c`).
2. **Finish `Europa1400Gold.exe` and `GildeGold.exe` pure-C migration**: move the remaining Gold/GoldDE `data-layout.s` globals into real owning C TUs, retire `stubs/gold{,de}/{data-layout.s,specials.toml}` and `stubs/aliases.toml`, and match `.rdata`/`.data`/`.text` and TU consolidation (`156` C TUs).
3. **Move server BSS ownership out of `src/bss_layout/*.c`** into real owning TUs while keeping `server.dll` and `server_de.dll` byte-identical.
4. **Refresh documentation and gates**: prune resolved entries from `docs/checkpoint-exceptions.txt`, keep `tools/fsm-atlas` (`bun run check`) green, and keep `rebrew lint --warnings-as-errors --all-targets` clean.

## Choose work from canonical inputs

```sh
uv run --frozen rebrew todo --target Europa1400Gold_TL.exe --json
uv run --frozen rebrew source findings 0x00499950 --json
```

Verify evidence applies to the selected target.
