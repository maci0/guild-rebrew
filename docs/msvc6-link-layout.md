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

Measured on 2026-12-25 with CL and LINK of `msvc-6.0-sp5-pp` and compared with the
four clients. The image follows from the order of the objects and the text of each
file. No tool has to place anything.

### Objects

The Rich header counts the C objects of the compiler (product 48, build 9044):

| Client | C objects | Import and library records |
|---|---:|---|
| GOLD | 157 | `uv run --frozen rebrew binary pe` |
| GOLDDE | 157 | same command |
| GOLDTL | 154 | same command |
| GOLDDETL | 154 | same command |

The count includes zlib. A client is byte-identical only with this number of C
files, so each function has to stand in the file of its original unit.

### Order inside `.data`

| Part | Order |
|---|---|
| Initialised variables (`.data` of an object) | object order, inside an object the order of definition |
| String literals (one COMDAT each) | object order, inside an object by function; the literals of one function stand in reverse order. An equal literal in a later object is dropped |
| `static` variables without a value and variables set to 0 | `.bss` after the last initialised byte, in object order. The two kinds are separate groups |
| Variables without a value and without `static` (COMMON) | after `.bss`, the exact reverse of the symbol tables of all objects: the last object comes first |

A variable's place therefore shows how it was written: below the first COMMON
variable it is `static` or set to 0, above it is a plain `int x;`.

### Order of COMMON variables in a file

CL writes them by a hash of the name, not by declaration or use:

```c
unsigned int h = 0;
while (*name) h = (h >> 4) + h * 4 + (unsigned char)*name++;
bucket = ((h >> 16) ^ h) & 0x3ff;
```

The symbol table runs from the highest bucket to the lowest; names of one bucket keep
the order of their first mention. In the image the buckets of one file ascend with
the address. Six generated files with 2,135 names follow the rule without exception.
The names the developers used in messages follow it in the originals:

| Unit | Address order |
|---|---|
| `spiel.c` | `lpGebaeudePROT` 474, `lpObjekteINST` 483, `lpGebaeudeINST` 939, `lpObjektePROT` 995 |
| `command.c` | `cm_LastSyncCount` 63, `cm_LastRequCount` 611, `cm_LoadBuf` 713 |
| `d3_d3d.c` | `d3d_UsedZBufferFormat` 67, `d3d_UsedCard` 149, `d3d_UsedTexFormat` 891, `d3d_PrecacheBuffer` 991 |

The rule tests every inferred name of a COMMON variable: its bucket has to lie between
the buckets of its neighbours. Where the buckets start again from a low value, another
file begins.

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
`d3_RecalculateMeshNormals` and `d3_CalculateMeshNormals`. Two names at one address
in GOLD, GOLDDE or GOLDDETL are not evidence of a duplicate name: check whether
GOLDTL has both before merging them. `cmake/clients.cmake` still passes
`/OPT:NOREF` to all four, so the reconstructed links keep both copies. That agrees
with GOLDTL; the other three references point to `/OPT:REF`. The reconstructed GOLDDETL
link of 2026-12-23 is 2,805,760 bytes, 311,296 more than its reference.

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

None of the 593 game functions has a German twin in the T&L maps under
[`docs/de/`](de/README.md). Many are debug and tool code, for example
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
directly. The reconstructed GOLDTL link does not pass `/DEBUG`, so it has no debug
directory and lacks this shift.

The no-postlink rule means LINK has to write the directory and the record. Two links
of the control object to one PDB reproduced the original link timestamp, signature
and age:

1. `/DEBUG /PDB:<path>` with `SOURCE_DATE_EPOCH=1073554108`, the PDB signature.
2. The same options with `SOURCE_DATE_EPOCH=1073664562`, the image's link timestamp.

Passing the original PDB path failed with LNK1201 because the container has no `D:` drive.
The full client link is untested.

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

Older write-ups are in the [archive](goal-history.md#full-notebooks) under this filename.
