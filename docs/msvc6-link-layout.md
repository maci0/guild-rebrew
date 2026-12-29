# Link and PE layout

Compare raw linked image, map, and untouched reference (postlink copying/replacement imports retired; [build.md](build.md) owns procedure, [data-ownership.md](data-ownership.md) allocation claims).

## Server geometry

Section/file alignment `0x1000`, headers `0x1000`, total `0x46000`B (`uv run --frozen rebrew binary pe --target server.dll --json`):

- `.text`: RVA `0x1000`, VSize `0x22846`, raw `0x23000`, offset `0x1000`
- `.rdata`: `0x24000`, `0x2e81`, `0x3000`, `0x24000`
- `.data`: `0x27000`, `0x174059c`, `0xe000`, `0x27000`
- `.reloc`: `0x1768000`, `0x10374`, `0x11000`, `0x35000`

Raw rounds to FileAlignment; next RVA rounds VSize to SectionAlignment; next offset follows raw; BSS adds VSize only. IAT starts `.rdata` (no `.idata`; matching names prove no slot order/hints/placement). Both servers' Rich headers count 37 C objects (incl. data placeholders).

## Layout rules (`msvc-6.0-sp5-pp`, 2026-12-25)

Layout follows solely from object order and file text. From these, section-group starts and 1 COMMON VA, a model predicts every internal reloc (0 errors: 1,285 fields in 6 test links, 358,718 in our 4 client links at `a1214cb83` `/OPT:NOREF`, 5,320 in both servers `/OPT:REF /ORDER`; excludes 3,730-4,366 lib/IAT refs per client, identical-fn choice).

- **Objects/Rich**: Rich counts pre-`/OPT:REF` C objects (`48/9044`, incl. `mss32.lib` `cleanup.obj`, 20 Miles fns called only by discarded code, proving all clients compiled GOLDTL-only code). All six targets are pure C89 (0 `.s`/`symbol_stubs.c`/`llvm-mc`). Reference/built: GOLD/GOLDDE 157/149; GOLDTL 154/154; GOLDDETL 154/154 (153 user + `cleanup.obj`). Byte identity needs the exact C object count, even with unchanged code/data, and each function in its original TU. LINK 6.00.8447 pads `rich_off + 8` to PE header with `8 * (1 + ((rich_key >> 5) % 3))` zero bytes (`server.dll`/T&L 16, `server_de.dll`/GOLDDE 8, GOLD 24).
- **Functions**: definition order, except `static` before first caller emits right after that caller (several keep definition order; each pulls its own `static` callees recursively); forward-declared or initializer-referenced `static` stays at def; uncalled `static` omitted.
- **`.data`, `.rdata`**: object, then def order for initialized vars (`.data`, incl. local statics) and `const` (`.rdata`, incl. `const` zero); string COMDATs follow object's vars; `__real` floats follow `const`s. Literals per object: file inits, then functions in order, reverse codegen order inside (right-to-left args); first mention wins; `if (0)` absent. Under `/OPT:REF /GF`, dead-only literals drop, while live literals first seen in discarded fns keep that offset; guarding such a function can move them without changing code bytes. A var between two fns' literals proves an object boundary (80 on GOLDTL fns, 69 in all 4 clients).
- **`.bss`**: starts at next 16B boundary after init data in object order (raw `.data` page-padding covers early `.bss`; CRT follows ours). Per object: uninit `static` by ascending name hash (local statics `?name@?1??function@@9@9`), then `= 0`/`0.0`/`NULL`/`{0}` in def order, then `""`. `static` used only by dead code (`if (0)`, `while (0)`, post-`return`, unread value/address, uncalled `static`) reserves unlabelled space (`sizeof`, `0 && x`, or unreferenced drops it); unused globals/init statics/`const`s remain.
- **Alignment, `/ORDER`**: scalars `sizeof`; object arrays/structs/literals pow2 <=4 (8 if >=64B or containing `double`); COMMON pow2 <=32 (>=17B align 32B; smaller pack into tails). `/ORDER` (servers) puts named COMDATs first in file order; the rest follows these rules.
- **COMMON, `*_storage.h`**: uninit non-`static` globals follow `.bss` in reverse object symbol-table order (last object first; duplicates sit at first def with max size; `extern` ignored). All six targets reproduce this with `*_storage.h` structs for contiguous native buckets, checked at compile time by `sizeof`/`offsetof`:

  - GOLD, GOLDDE: first `.bss` `0x630f50`, end of raw `.data` `0x631000`, first COMMON `0x6f3300`
  - GOLDTL: `0x6b5b20`, `0x6b6000`, `0x7763a0`
  - GOLDDETL: `0x65ee40`, `0x65f000`, `0x71f4c0`

First `.bss` is `vfs_ConfigLineBuffer`; unit order ascends to CRT `_errno` (`0x6f2fa4` GOLD), then reverses at first COMMON (poker dialog, last `.text` unit): below: `static`/`= 0`; above: tentative globals. CL 6.0 quirk: depending on TU order and neighboring symbols, some >=`0x4000`B arrays emit COFF `val=0x4020` instead of `0x4000` (16,416B; `d3_FloorBlendWeights64` in `d3_floor.c.obj`; in a 5-line repro one of two identical `unsigned char x[16384]` got it).

### Order of COMMON variables in a file

CL sorts by name hash: `unsigned h = 0; while (*name) h = (h >> 4) + h * 4 + (unsigned char)*name++; bucket = ((h >> 16) ^ h) & 0x3ff;`. `.obj` emits high->low bucket (ties keep first mention incl. `extern`); image reverses: buckets ascend with VA, last-mentioned in bucket gets lowest VA (2,135 names verified): `spiel.c` `lpGebaeudePROT`(474), `lpObjekteINST`(483), `lpGebaeudeINST`(939), `lpObjektePROT`(995); `command.c` `cm_LastSyncCount`(63), `cm_LastRequCount`(611), `cm_LoadBuf`(713); `d3_d3d.c` `d3d_UsedZBufferFormat`(67), `d3d_UsedCard`(149), `d3d_UsedTexFormat`(891), `d3d_PrecacheBuffer`(991). Inferred names must hash between neighbors; wrap-around marks a new TU.

## Link contributions & unused/identical functions

<a id="unused-and-identical-functions"></a>
Inspect selected objects, archive extraction, and map before explaining gaps (`/OPT:REF` discards code; `/OPT:NOREF` adds no omitted TUs or archive members; undefined refs in discarded code can still matter; VA matches or adjacent constants prove no owner; `= 0` is not automatically BSS). Keep function order, literal pooling, COMMON alignment, CRT initialization, and archive selection separate.

Only GOLDTL has a debug dir ([CodeView](general-knowledge.md#codeview-record)), which implies `/DEBUG` (inferred; command lines are lost), flipping default `/OPT:REF` to `/OPT:NOREF` (LINK 6.00.8447 control 2026-12-24: [source](#linker-control), built through `rebrew build driver` with `/REBREW_TOOLCHAIN:msvc-6.0-sp5-pp`, `cl /nologo /c /O2 /Gd`, `link /nologo /nodefaultlib /entry:start /subsystem:windows /incremental:no /map:t.map`. Added options: none/`/OPT:REF`/`/DEBUG /OPT:REF` strip uncalled, fold duplicates; `/DEBUG`, `/OPT:NOREF` keep both). Identical non-lib fns (equal bytes and call targets) `<0x5e0000`: GOLDTL 44 groups, 147 extra copies; others 2 and 2 each. Names sharing 1 VA outside GOLDTL (e.g., `CalculatePointNormals`/`FSCalculatePointNormals`) may be folded copies: check GOLDTL for both before merging. `cmake/clients.cmake` sets `/DEBUG` on GOLDTL and `/OPT:REF /OPT:ICF` on GOLD/GOLDDE/GOLDDETL. LINK `/OPT:ICF` handles `static`/external COMDATs separately and unstable-sorts `bucket[1]` ties over the pre-`/OPT:REF` COMDATs, so small COMDAT-set differences (DE/EN) can flip which object keeps a folded helper (`_strncnt`: `a_map.obj` vs `a_cmp.obj`, `-0x10` `GildeGold.exe` `.text` VSize).

<a id="linker-control"></a>Control source:

```c
int g;
int used(int a) { return a*7+g; }
int same_a(int a) { return a*31+5; }
int same_b(int a) { return a*31+5; }
int unused_one(int a) { g=a; return a^0x1234; }
int start(void) { return used(1)+same_a(g)+same_b(g+1); }
```

**T&L size diff**: GOLDTL exceeds GOLDDETL by 356,424B (+315,392 `.text`, +32,768 `.rdata`, +8,192 `.data`, +72 CodeView; unpadded `.text` 314,677B):
- Game (`0x401000`): +128,944B; unreachable GOLDTL 593 fns (118,355B, 0 DE twins, many debug/tool code, e.g., `d2_DispatchDebugHotkey`, `misc_PlayerOptions`, `misc_SceneChecker`, `shp_GrabBit24`; a twinless GOLDTL function may be unused code DE's link removed), GOLDDETL 0. Of 119 reachable twinless fns (5,099B), 73 equal a function with a twin (folded in DE); 46 (2,818B) unexplained.
- D3DX8, thunks (`0x5ea7b0` vs `0x5cb000`): +164,944B; unreachable 574 (88,858B) vs 22 (5,988B).
- LIBCMT (`0x64d1a0` vs `0x6055a0`): +20,789B; unreachable 246 (16,084B) vs 46 (6,090B).
- Unreachable: no call/jump/address chain from the entry point or a data dword; unused vtables still mark methods reachable, so counts are lower bounds. GOLDTL has 46 extra imports (37 unreachable-only: 20 `mss32`, 12 `KERNEL32`, 3 `USER32`, `DirectDrawCreateEx`, `WS2_32` ord 57; 9 `KERNEL32` used by reachable D3DX8/LIBCMT); GOLDDETL has none of its own and lacks D3DX shader-assembler, `.x` skin strings. Gold, GoldDE: 2,301,952B each.

## GOLDTL debug dir & layout validation

28B debug dir: `.rdata` RVA `0x262480` (after IAT `0x262478`, before zlib CRC `0x2624a0`, +32B shift; GOLDDETL puts CRC directly after IAT). `scripts/goldtl_link.py` runs a 2-pass link, `/DEBUG /PDB:D:/develop/DieGildeAddOnVc/Release/Europa1400Exp_TL.pdb` (seed `SOURCE_DATE_EPOCH=1073554108`, the PDB signature; relink `1073664562`, the image timestamp) -> byte-identical `Europa1400Gold_TL.exe` (2,850,888B).

Preserve baselines, rebuild affected targets, compare full files/sections/imports/exports/relocs/resources/headers/layout. For source organization, run `rebrew source organize review` before and `rebrew source organize check BEFORE AFTER --json` after (compares raw PEs; earns no byte verdict). Locate shifts: [placement commands](tooling-upstream.md). Never pad or duplicate storage for same-offset scores; alignment needs exact-site evidence, not just a gap or short C body.
