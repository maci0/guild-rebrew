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

The Rich header counts the C objects of the compiler (product 48, build 9044;
`uv run --frozen rebrew binary pe`). One of them is `cleanup.obj` of `mss32.lib`:

| Client | C objects in the Rich header | Our own units, zlib included |
|---|---:|---:|
| GOLD | 157 | 156 |
| GOLDDE | 157 | 156 |
| GOLDTL | 154 | 153 |
| GOLDDETL | 154 | 153 |

A client is byte-identical only with this number of C files, so each function has to
stand in the file of its original unit.

The header counts objects as loaded, before `/OPT:REF`. It counts 20 Miles functions
that only removed functions call, so the sources of all clients hold the functions we
know only from GOLDTL.

### Order of functions

Functions stand in the order of their definitions. A static function defined before its
first caller stands directly behind that caller instead. Several such functions follow in
the order of their definitions, each with the static functions it brings in directly
behind it. A static function that is declared first and defined later stays at its
definition. So does one whose address an earlier initialiser holds. A static function
nothing calls is not in the object.

A static helper behind function F was therefore defined anywhere above F, not
necessarily next to it.

### Order inside `.data` and `.rdata`

| Part | Order |
|---|---|
| Initialised variables (`.data` of an object) | object order; inside an object the order of definition, local statics included |
| String literals (one COMDAT each) | object order, directly behind the variables of the object; see below |
| `const` variables (`.rdata` of an object) | object order; inside an object the order of definition. A `const` zero stays here |
| Floating point constants (`__real`, one COMDAT each) | behind the `const` variables of the object, by the same rule as string literals |

The literals of an object form groups. The literals of all initialisers of the file are
the first group. Each function adds one group, in the order of the functions. A group
stands in the reverse order in which its literals appear in the generated code; the
arguments of a call are evaluated from right to left. A literal that occurs several
times stands at its first mention, and an equal literal in a later object is dropped. A
literal in removed code, such as `if (0)`, does not exist.

`/OPT:REF` keeps the order: a literal that a removed function mentions first, and a
remaining function later, stays at the place of the removed function. A literal out of
order in GOLD, GOLDDE or GOLDDETL points to a removed function. In GOLDTL no floating
point constant is out of order.

A variable between the literals of two functions proves that an object starts there.
The four clients prove 80 object starts this way on GOLDTL's functions, 69 of them in
all four.

### Order inside `.bss`

| Part of an object | Order |
|---|---|
| `static` variables without a value | ascending by the hash of the name ([COMMON](#order-of-common-variables-in-a-file)); a local static counts under its linker name `?name@?1??function@@9@9` |
| Variables set to 0 (also `0.0`, a null pointer, `{0}`), static or not | order of definition |
| The literal `""` | behind both |

`.bss` starts on the next multiple of 16 behind the last initialised byte, in object
order. The file holds whole pages of `.data`, so the first `.bss` variables lie inside
the raw data and a raw zero there is not an initial value. The C library's `.bss`
follows ours.

A static variable that only removed code mentions keeps its room, without a symbol.
Removed code is `if (0)`, `while (0)`, code behind `return`, a value or address nobody
reads, or a static function nobody calls. `sizeof x`, `0 && x` or no mention at all
gives no room. An unused global, an unused static with a value and an unused `const`
stay.

### COMMON

Variables without a value and without `static` follow all `.bss`, in the exact reverse
of the symbol tables of all objects: the last object comes first. A variable several
files define stands with the first of them, with the largest size. An `extern`
declaration in an earlier object has no effect on its place.

| Client | First `.bss` variable | End of the raw data | First COMMON variable |
|---|---|---|---|
| GOLD, GOLDDE | `0x630f50` | `0x631000` | `0x6f3300` |
| GOLDTL | `0x6b5b20` | `0x6b6000` | `0x7763a0` |
| GOLDDETL | `0x65ee40` | `0x65f000` | `0x71f4c0` |

The first `.bss` variable is `vfs_ConfigLineBuffer` of the first unit in all four. At the
first COMMON variable the unit order turns round: below, the variables ascend through the
units and end with the C library (`_errno` at `0x6f2fa4` in GOLD); above, they begin with
the poker dialog, the last unit in `.text`.

A variable's place therefore shows how it was written: below the first COMMON
variable it is `static` or set to 0, above it is a plain `int x;`.

### Alignment

| Where | Alignment |
|---|---|
| Scalars in an object | their size |
| Arrays, structures and literals in an object | size rounded up to a power of two, at most 4; 8 from 64 bytes on, or with a `double` inside |
| COMMON | size rounded up to a power of two, at most 32 |

### `/ORDER`

The named COMDATs come first, in the order of the file; everything else follows by the
rules above. The servers are linked this way.

### Order of COMMON variables in a file

CL writes them by a hash of the name, not by declaration or use:

```c
unsigned int h = 0;
while (*name) h = (h >> 4) + h * 4 + (unsigned char)*name++;
bucket = ((h >> 16) ^ h) & 0x3ff;
```

The symbol table runs from the highest bucket to the lowest; names of one bucket keep
the order of their first mention, for which an `extern` declaration in the file counts.
In the image the name mentioned last has the lowest address of its bucket, and the
buckets of one file ascend with the address. Six generated files with 2,135 names follow the rule without exception.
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
