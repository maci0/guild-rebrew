# Current work

Live verdicts: `uv run --frozen rebrew status --all-targets --json`; figures: [status.md](status.md); gates: [build.md](build.md#run-the-server-gate); clients: [stubs/README.md](../stubs/README.md).

- **Byte-identical (0B diff)**: `server.dll` (286,720B), `server_de.dll` (266,240B), `Europa1400Gold_TL.exe` (2,850,888B, pure C89 `/DEBUG`, `scripts/goldtl_link.py` NB10).
- **`GildeGold_TL.exe`**: pure C89 (`/OPT:REF /OPT:ICF`); exact entry, image size, imports, `.bss`, `.data1`, `.rsrc`, 0 non-ptr `.data`/`.rdata` diffs; closing `/OPT:ICF` winner `ret0` (`ch.c`).
- **`Europa1400Gold.exe` / `GildeGold.exe`**: pure C89 (`/OPT:REF /OPT:ICF`); exact file/image sizes, entries, imports, `.rsrc`; `+0xa0`B (160B) `.data`/`.bss` VSize delta, `.data`/`.rdata`/`.text` diffs, and 156-TU parity left.

**Open**: (1) Finish `GildeGold_TL.exe` byte identity (`ret0` `ch.c` & `.text` relocs; `ret` `d3_tools.c`, `ret1` `useobject.c`, `?jpeg_mem_init@D3DX` match); (2) finish Gold/GoldDE byte identity (160B `.bss`, alignment/`.text`, 156 TUs); (3) move `src/bss_layout/*.c` into owning TUs keeping both servers identical; (4) prune `docs/checkpoint-exceptions.txt`, keep `tools/fsm-atlas` (`bun run check`) and `rebrew lint --warnings-as-errors --all-targets` clean.

```sh
uv run --frozen rebrew todo --target Europa1400Gold_TL.exe --json
uv run --frozen rebrew source findings 0x00499950 --json   # check target applicability
```
