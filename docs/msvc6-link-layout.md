# Link and PE layout

Compare the raw linked image, its matching map and the untouched reference.
Postlink copying and replacement-import recipes are retired. [Build instructions](build.md)
own the current procedure; [data ownership](data-ownership.md) owns allocation claims.

## Server geometry

The server reference uses section and file alignment `0x1000`, headers `0x1000`,
and a total file size of `0x46000` bytes.

| Section | RVA | VirtualSize | Raw size | File offset |
| --- | --- | --- | --- | --- |
| .text | 0x1000 | 0x22846 | 0x23000 | 0x1000 |
| .rdata | 0x24000 | 0x2e81 | 0x3000 | 0x24000 |
| .data | 0x27000 | 0x174059c | 0xe000 | 0x27000 |
| .reloc | 0x1768000 | 0x10374 | 0x11000 | 0x35000 |

Raw size rounds file-backed content to FileAlignment. The next section RVA rounds
VirtualSize to SectionAlignment. The next file offset follows the preceding raw
size. BSS contributes virtual extent without file payload.

The IAT begins .rdata; the server has no separate .idata section. A matching import
name list does not establish identical slot order, hints or physical placement.
Inspect the reference with `uv run --frozen rebrew binary pe --target server.dll --json`.

The Rich headers of `server.dll` and `server_de.dll` count 37 C objects each. Our
links have the same number, placeholder files for data included, so every added or
removed C object breaks the byte identity even when code and data stay the same.

## How the original image is laid out

Measured on 2026-12-25 with CL and LINK of `msvc-6.0-sp5-pp`. The image follows from the
order of the objects and the text of each file. No tool has to place anything.

A model of these rules predicts the address of every symbol from the objects in link
order. Its input from the map is the start of each section group and one COMMON address.
Compared with the linked images, over every relocation field that points to our own code
or data:

| Image | Fields right | Fields wrong |
|---|---:|---:|
| Six small links of generated files | 1,285 | 0 |
| Our links of the four clients (`a1214cb83`, `/OPT:NOREF`) | 358,718 | 0 |
| `server.dll` and `server_de.dll`, equal to the originals (`/OPT:REF`, `/ORDER`) | 5,320 | 0 |

The model leaves out fields that point into libraries or the import table (3,730 to
4,366 per client) and the choice among identical functions
([Unused and identical functions](#unused-and-identical-functions)).

### Objects

Rich header counts compiler C objects (`48/9044`, `rebrew binary pe`), including `mss32.lib`'s `cleanup.obj`. All six targets build in pure C89 with zero `data-layout.s`, `symbol_stubs.c`, or `llvm-mc` inputs:

| Client | Reference Rich C objects | Built Rich C objects |
|---|---:|---:|
| GOLD, GOLDDE | 157 | 149 |
| GOLDTL | 154 | 154 |
| GOLDDETL | 154 | 154 target (153 user + `cleanup.obj`) |

Byte-identical clients require exact C file counts (each function in its original TU). Rich counts loaded objects pre-`/OPT:REF` (including 20 Miles functions called only from discarded functions, proving all clients compiled GOLDTL-only functions).

### Rich header checksum padding

LINK 6.00.8447 pads the space between the end of the `Rich` marker (`rich_off + 8`) and the PE signature with zero bytes using:

```c
pad_bytes = 8 * (1 + ((rich_key >> 5) % 3));
```

This yields 8, 16, or 24 bytes and matches all checked reference and built images (`server.dll` 16, `server_de.dll` 8, `GOLDTL`/`GOLDDETL` 16, `GOLD` 24, `GOLDDE` 8).

### Order of functions

Functions follow definition order, except `static` functions defined before their first caller are emitted directly after that caller (preserving definition order among several, recursively bringing in their own `static` callees). Forward-declared or initializer-referenced `static` functions stay at definition; uncalled `static` functions are omitted.

### Order inside `.data` and `.rdata`

| Part | Order |
|---|---|
| Initialized vars (`.data`) | Object order, then definition order (including local statics) |
| String literals (COMDATs) | Object order, right behind object's vars (see below) |
| `const` vars (`.rdata`, incl. `const` zero) | Object order, then definition order |
| Float constants (`__real` COMDATs) | Behind object's `const` vars (same rule as string literals) |

Literal groups per object: file initializers first, then one group per function in function order; within each group, reverse codegen order (call args evaluate right-to-left). First mention wins; duplicate literals in later objects drop; dead-code literals (`if (0)`) are absent. Under `/OPT:REF` + `/GF`, string literals referenced only by discarded functions are dropped, while live string literals also referenced by a discarded function earlier in TU order stay at that first-occurrence offset. Thus guarding a dead-after-`/OPT:REF` function can displace a live string literal without changing code bytes. A variable between two functions' literals proves an object boundary (80 proven across clients on GOLDTL functions, 69 in all four).

### Order inside `.bss`

| Object part | Order |
|---|---|
| Uninitialized `static` vars | Ascending name hash ([COMMON](#order-of-common-variables-in-a-file)); local statics hash `?name@?1??function@@9@9` |
| Zero-initialized vars (`0`, `0.0`, `NULL`, `{0}`) | Definition order |
| `""` literal | Behind both |

`.bss` starts at the next 16B boundary after initialized data in object order (raw data is page-padded, so early `.bss` zeroes sit inside raw `.data`; CRT `.bss` follows ours). A `static` referenced only by dead code (`if (0)`, `while (0)`, post-`return`, unread value/address, uncalled `static`) reserves unlabelled space; `sizeof x`, `0 && x`, or unreferenced drops it. Unused globals, initialized statics, and `const`s remain.

### COMMON and pure-C `*_storage.h` buckets

Uninitialized non-`static` globals follow `.bss` in exact reverse object symbol-table order (last object first; multiply defined vars stand at first definition with largest size; `extern` has no effect). All six targets reconstruct this layout in pure C89 using `*_storage.h` structs for contiguous native buckets (verified with compile-time `sizeof` and `offsetof` assertions), with no assembly layout files:

| Client | First `.bss` | End raw `.data` | First COMMON |
|---|---|---|---|
| GOLD, GOLDDE | `0x630f50` | `0x631000` | `0x6f3300` |
| GOLDTL | `0x6b5b20` | `0x6b6000` | `0x7763a0` |
| GOLDDETL | `0x65ee40` | `0x65f000` | `0x71f4c0` |

First `.bss` is `vfs_ConfigLineBuffer` (first unit); at first COMMON, unit order reverses (below: ascending through units to CRT `_errno` `0x6f2fa4` in GOLD; above: starts at poker dialog, last `.text` unit). Thus below first COMMON = `static` or `= 0`; above = plain `int x;`.

CL 6.0 also exhibits a `COMMON` size-emission quirk on some `>= 0x4000`-byte arrays: depending on TU order and neighboring symbols, `unsigned char x[16384]` can emit COFF `val=0x4020` (16,416 B) instead of `0x4000` (observed on `d3_FloorBlendWeights64` in `d3_floor.c.obj` and reproduced in a 5-line C file where an identical array emitted `0x4000` while another emitted `0x4020`).

### Alignment

- Object scalars: `sizeof`
- Object arrays/structs/literals: power-of-2 ceiling <= 4 (8 for >= 64B or containing `double`)
- COMMON: power-of-2 ceiling <= 32 (`>= 17` B symbols align to 32 B; smaller scalars pack into preceding tails)

### `/ORDER`

Named COMDATs come first in file order; remaining sections follow rules above (used by servers).

### Order of COMMON variables in a file

CL sorts by name hash (`bucket = ((h >> 16) ^ h) & 0x3ff`):

```c
unsigned int h = 0;
while (*name) h = (h >> 4) + h * 4 + (unsigned char)*name++;
bucket = ((h >> 16) ^ h) & 0x3ff;
```

Symbol tables run high-to-low bucket; ties keep first-mention order (including `extern`). In the image, last-mentioned in a bucket gets the lowest VA and buckets ascend with VA (verified on 2,135 names across 6 test files and attested symbols):

| Unit | Address order (buckets) |
|---|---|
| `spiel.c` | `lpGebaeudePROT` 474, `lpObjekteINST` 483, `lpGebaeudeINST` 939, `lpObjektePROT` 995 |
| `command.c` | `cm_LastSyncCount` 63, `cm_LastRequCount` 611, `cm_LoadBuf` 713 |
| `d3_d3d.c` | `d3d_UsedZBufferFormat` 67, `d3d_UsedCard` 149, `d3d_UsedTexFormat` 891, `d3d_PrecacheBuffer` 991 |

Inferred COMMON names must hash between neighbor buckets; bucket wrap-around marks a new TU.

## Find the actual contribution

Inspect the selected objects, archive extraction and map before explaining a gap.
`/OPT:REF` can discard compiled contributions; `/OPT:NOREF` does not select omitted
TUs or every archive member. Undefined references can still matter in discarded code.

Keep function order, literal pooling, COMMON alignment, CRT initialization and
archive selection separate. A global address match does not identify its owner.
An initialized zero is not automatically BSS. Adjacent constants need not
share an owner.

## Unused and identical functions

GOLDTL is the only client with a debug directory
([CodeView record](general-knowledge.md#codeview-record)), so it was linked with
`/DEBUG`. That option changes LINK's default from `/OPT:REF` to `/OPT:NOREF`, which
keeps unused functions and identical copies. The original command lines are lost;
the options are inferred from the images.

A control with LINK 6.00.8447 (2026-12-24) links one object with an uncalled function
and two identical called functions:

```c
int g;
int __cdecl used(int a) { return a * 7 + g; }
int __cdecl same_a(int a) { return a * 31 + 5; }
int __cdecl same_b(int a) { return a * 31 + 5; }
int __cdecl unused_one(int a) { g = a; return a ^ 0x1234; }
int __cdecl start(void) { return used(1) + same_a(g) + same_b(g + 1); }
```

```sh
uv run --frozen rebrew build driver cl -- /REBREW_TOOLCHAIN:msvc-6.0-sp5-pp \
  /nologo /c /O2 /Gd t.c /Fot.obj
uv run --frozen rebrew build driver link -- /REBREW_TOOLCHAIN:msvc-6.0-sp5-pp \
  /nologo /nodefaultlib /entry:start /subsystem:windows /incremental:no \
  /map:t.map /out:t.exe t.obj
```

Adding these options to the link gives:

| Options | Uncalled function | Identical functions |
|---|---|---|
| none, or `/OPT:REF` | removed | folded to one address |
| `/DEBUG`, or `/OPT:NOREF` | kept | both kept |
| `/DEBUG /OPT:REF` | removed | folded to one address |

### Identical functions

Functions below 0x5e0000 with equal bytes and equal call targets, library rows
excluded:

| Client | Groups | Extra copies |
|---|---:|---:|
| GOLDTL | 44 | 147 |
| GOLD | 2 | 2 |
| GOLDDE | 2 | 2 |
| GOLDDETL | 2 | 2 |

Two GOLDTL functions can therefore share one address elsewhere, for example
`d3_RecalculateMeshNormals` and `FSCalculatePointNormals`. Two names at one address
in GOLD, GOLDDE or GOLDDETL are not evidence of a duplicate name: check whether
GOLDTL has both before merging them. `cmake/clients.cmake` now matches the original
linker flags on all four clients: `/DEBUG` on `GOLDTL` (implying `/OPT:NOREF`), and
`/OPT:REF /OPT:ICF` on `GOLD`, `GOLDDE` and `GOLDDETL`.

Under `/OPT:ICF`, LINK 6.00.8447 keeps `static` and external COMDATs in separate
equivalence handling and uses an unstable sort over the pre-`/OPT:REF` COMDAT array
for `bucket[1]` ties. As a result, tiny differences in the pre-`/OPT:REF` COMDAT set
(for example between localized `DE` and `EN` objects) can flip which object keeps a
folded helper such as `_strncnt` (`LIBC:a_map.obj` vs `LIBC:a_cmp.obj`, shifting
`GildeGold.exe` `.text` VSize by `-0x10` bytes through tail alignment).

### Size of the T&L clients

`Europa1400Gold_TL.exe` is 356,424 bytes larger than `GildeGold_TL.exe`: 315,392 in
`.text`, 32,768 in `.rdata`, 8,192 in `.data` and 72 in the CodeView record. Without
section padding, `.text` differs by 314,677 bytes:

| Code | GOLDTL start | GOLDDETL start | Extra bytes in GOLDTL | Unreachable in GOLDTL | Unreachable in GOLDDETL |
|---|---|---|---:|---:|---:|
| Game | 0x401000 | 0x401000 | 128,944 | 593 functions, 118,355 bytes | none |
| D3DX8 and import thunks | 0x5ea7b0 | 0x5cb000 | 164,944 | 574 functions, 88,858 bytes | 22 functions, 5,988 bytes |
| LIBCMT | 0x64d1a0 | 0x6055a0 | 20,789 | 246 functions, 16,084 bytes | 46 functions, 6,090 bytes |

An inventory function is unreachable when no chain of calls, jumps or address
constants leads to it from the entry point or from a dword in a data section. An
unused vtable still makes its methods reachable, so the counts are lower bounds.

None of the 593 game functions has a German twin (see [`docs/de/README.md`](de/README.md)). Many are debug and tool code, for example
`d2_DispatchDebugHotkey`, `d2_RunCharacterDebugDialog`, `d2_RunSceneChecker` and
`shp_GrabBit24`. A GOLDTL function without a German twin may therefore be unused code
that the German link removed.

Another 119 game functions (5,099 bytes) have no German twin but are
reachable. Of these, 73 equal a function that has a twin, so the German link folded
them. The other 46 (2,818 bytes) are unexplained.

GOLDTL has 46 imports that GOLDDETL lacks, and GOLDDETL has none of its own. Only
unreachable functions use 37 of them: 20 from `mss32.dll`, 12 from `KERNEL32.dll`, 3
from `USER32.dll`, `DirectDrawCreateEx` and `WS2_32.dll` ordinal 57. D3DX8 and LIBCMT
functions that count as reachable use the other nine, all from `KERNEL32.dll`.

The German image also lacks the strings of the D3DX shader assembler and the `.x` skin
mesh templates. `Europa1400Gold.exe` and `GildeGold.exe` have no debug directory and
are both 2,301,952 bytes.

## Debug directory of the English T&L client

The 28-byte debug directory is at RVA 0x262480 in `.rdata`, after the IAT (which ends
at 0x262478) and before the first constant, the zlib CRC table at 0x2624a0. With its
padding it moves the constants by 32 bytes. In GOLDDETL the CRC table follows the IAT
directly.

`scripts/goldtl_link.py` performs the two-pass NB10 PDB link so LINK itself writes
the exact debug directory and CodeView record with no postlink patching:

1. Seed the PDB (`/DEBUG /PDB:D:/develop/DieGildeAddOnVc/Release/Europa1400Exp_TL.pdb`)
   with `SOURCE_DATE_EPOCH=1073554108`, the PDB signature.
2. Re-link with the same options and `SOURCE_DATE_EPOCH=1073664562`, the image's link
   timestamp.

`Europa1400Gold_TL.exe` builds byte-identically (`2,850,888` bytes, `0 B` diff,
including `.rdata`, `.data`, `.rsrc`, debug directory, and Rich header).

## Validate a layout change

Preserve a baseline, rebuild affected targets and compare complete files plus
sections, imports, exports, relocations, resources, headers and layout. Use
`rebrew source organize review` before source organization changes and
`rebrew source organize check BEFORE AFTER --json` after rebuilding each affected
target. The latter compares preserved and rebuilt raw PE files; it does not earn
a byte verdict. Use the placement commands listed in [tooling](tooling-upstream.md)
to locate shifts.

Do not insert bytes or duplicate storage to improve same-offset agreement.
Alignment requires evidence at the exact site; a gap or short C body is insufficient.
