# Current work

## Status

`uv run --frozen rebrew status --all-targets --json` reports stored verdicts. The [status figures](status.md) are canonical (`scripts/refresh_readme_status.py`).

- English server (`server.dll`): byte-identical (286,720 bytes, 0 B diff).
- German server (`server_de.dll`): byte-identical (266,240 bytes, 0 B diff).
- English T&L client (`Europa1400Gold_TL.exe`): byte-identical (2,850,888 bytes, 0 B diff) from pure C89 (`/DEBUG`, two-pass NB10 PDB link via `scripts/goldtl_link.py`, no `data-layout.s` or `symbol_stubs.c`).
- German T&L client (`GildeGold_TL.exe`): pure C89 (`/OPT:REF /OPT:ICF`, no `data-layout.s` or `symbol_stubs.c`). Exact entry point, image size, imports, `.bss`, `.data1`, `.rsrc`, and zero non-pointer diffs in `.data` and `.rdata`; closing the last `/OPT:ICF` winner (`ret0` in `ch.c`) toward byte identity.
- Gold pair (`Europa1400Gold.exe`, `GildeGold.exe`): pure C89 (`/OPT:REF /OPT:ICF`, no `data-layout.s`, `symbol_stubs.c`, `specials.toml`, or `aliases.toml`). Exact file sizes, entry points, image sizes, imports, and `.rsrc` (`0 B` diff), with `+0xa0 B` (`160 B`) left in `.data`/`.bss` virtual size; closing remaining `.bss`, `.data`, `.rdata` alignment, and `.text` diffs plus TU parity (`156` C TUs).

See [Server and client gates](build.md#run-the-server-gate) and [Client builds](../stubs/README.md).

## Open work

1. **Finish `GildeGold_TL.exe` byte identity**: align the remaining `/OPT:ICF` winner (`ret0` in `ch.c`) and `.text` relocations (`ret` in `d3_tools.c`, `ret1` in `useobject.c`, and `?jpeg_mem_init@D3DX` already match).
2. **Finish `Europa1400Gold.exe` and `GildeGold.exe` byte identity**: close the final `160 B` `.bss` delta, remaining `.data` / `.rdata` alignment and `.text` diffs, and reach `156`-TU parity.
3. **Move server BSS ownership out of `src/bss_layout/*.c`** into real owning TUs while keeping `server.dll` and `server_de.dll` byte-identical.
4. **Refresh documentation and gates**: prune resolved entries from `docs/checkpoint-exceptions.txt`, keep `tools/fsm-atlas` (`bun run check`) green, and clear `rebrew lint --warnings-as-errors --all-targets`.

## Choose work from canonical inputs

```sh
uv run --frozen rebrew todo --target Europa1400Gold_TL.exe --json
uv run --frozen rebrew source findings 0x00499950 --json
```

Verify evidence applies to the selected target.
