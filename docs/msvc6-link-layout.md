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

## Find the actual contribution

Inspect the selected objects, archive extraction and map before explaining a gap.
`/OPT:REF` can discard compiled contributions; `/OPT:NOREF` does not select omitted
TUs or every archive member. Undefined references can still matter in discarded code.

Keep function order, literal pooling, COMMON alignment, CRT initialization and
archive selection separate. A global address match does not identify its owner.
An initialized zero is not automatically BSS. Adjacent constants need not
share an owner.

## Identical functions

The English T&L client was linked without identical-code folding; the other three
clients have the result of it. Functions below 0x5e0000 with equal bytes and equal
call targets, library rows excluded:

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
`/OPT:NOREF` to all four, so the reconstructed links keep both copies.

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
