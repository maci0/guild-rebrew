# Text model block parser

Generated from [`data/engine3d/d3-text-block-parser.json`](../../data/engine3d/d3-text-block-parser.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Model, scene and texture files](map-engine3d-loading.md)

d3_ParseTextBlock reads one brace block of a text model or material file line by line. The first word of a line selects a table entry: a leaf handler, or a nested block parsed recursively. Blocks with an unknown keyword are skipped by counting braces.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-text-block-parser)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Text model block parser](../../svg/engine3d/d3-text-block-parser.svg)

```mermaid
stateDiagram-v2
    state "Reading lines of this block" as s0
    state "Skipping an unknown block" as s1
    state "Block closed" as s2
    [*] --> s0
    s0 --> s2: line [eof]
    s0 --> s2: line [closes]
    s0 --> s0: line [known && leaf]
    s0 --> s0: line [known]
    s0 --> s1: line [opens]
    s0 --> s0: line
    s1 --> s0: line [closes && skip_depth == 1]
    s1 --> s1: line [closes]
    s1 --> s1: line [opens]
    s1 --> s1: line
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Reading lines of this block |  | initial | The parser is inside a known block. On entry the table's first entry (index 0) was called as the block begin handler. |  |
| Skipping an unknown block |  | normal | The file contains a block this table has no keyword for; its lines are discarded until the braces balance. |  |
| Block closed |  | final | The closing brace or the end of the file was reached and the call returns to the enclosing block. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Reading lines of this block | line | `eof` | Block closed | The file ended inside the block; the block end handler is not called in this case. |  |  | `d3_ParseTextBlock.c:31` |
| 1 | Reading lines of this block | line | `closes` | Block closed | A line starting with '}' ends the block and the table's second entry (index 1) runs as the block end handler. |  |  | `d3_ParseTextBlock.c:34` |
| 2 | Reading lines of this block | line | `known && leaf` | Reading lines of this block | A value line: its handler takes the rest of the line with strtok. d3_ParseMatBlendMode is one such handler: it stores material blend mode 0 by default, 1 for MIX and 2 for ADD. |  |  | `d3_ParseTextBlock.c:44` |
| 3 | Reading lines of this block | line | `known` | Reading lines of this block | A nested block keyword: a recursive call parses it with the entry's sub table, or with the same table when the entry has none. |  | `d3_ParseTextBlock` | `d3_ParseTextBlock.c:47` |
| 4 | Reading lines of this block | line | `opens` | Skipping an unknown block | An unknown keyword that opens a block: skipping starts at depth 1. | `skip_depth = 1` |  | `d3_ParseTextBlock.c:54` |
| 5 | Reading lines of this block | line |  | Reading lines of this block | An unknown single line is ignored. |  |  | `d3_ParseTextBlock.c:67` |
| 6 | Skipping an unknown block | line | `closes && skip_depth == 1` | Reading lines of this block | The unknown block is closed; normal parsing resumes. | `skip_depth = 0` |  | `d3_ParseTextBlock.c:65` |
| 7 | Skipping an unknown block | line | `closes` | Skipping an unknown block | A nested block inside the skipped block closes. | `skip_depth -= 1` |  | `d3_ParseTextBlock.c:62` |
| 8 | Skipping an unknown block | line | `opens` | Skipping an unknown block | A nested block inside the skipped block opens. | `skip_depth += 1` |  | `d3_ParseTextBlock.c:59` |
| 9 | Skipping an unknown block | line |  | Skipping an unknown block | Any other line of the skipped block is discarded. |  |  | `d3_ParseTextBlock.c:56` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `line` | vfs_ReadConfigLine returns | The next line of the text model or material file was read. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `eof` | input | bool | 0 |  | vfs_ReadConfigLine returned no line. |
| `closes` | input | bool | 0 |  | The line starts with '}' (reading) or ends with '}' (skipping). |
| `opens` | input | bool | 0 |  | The line ends with '{'. |
| `known` | input | bool | 1 |  | d3_LookupParserToken found the first word in the table. |
| `leaf` | input | bool | 1 |  | The entry has a handler and no sub table. |
| `skip_depth` | internal | int | 0 | 0..64 | Open brace count of the unknown block being skipped. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ParseTextBlock` | C source | RELOC | GOLDTL `0x0044cdb0` | [`d3_ParseTextBlock.c`](../../../../src/Develop/Units/d3/d3_ParseTextBlock.c) |
| `d3_ParseMatBlendMode` | C source | RELOC | GOLDTL `0x0044d080` | [`d3_ParseMatBlendMode.c`](../../../../src/Develop/Units/d3/d3_ParseMatBlendMode.c) |
| `d3_FinalizeMeshSection` | C source | EXACT | GOLDTL `0x0044d550` | [`d3_FinalizeMeshSection.c`](../../../../src/Develop/Units/d3/d3_FinalizeMeshSection.c) |

## Notes

- The skip loop does not test for the end of the file: a null line is dereferenced at d3_ParseTextBlock.c:57. A truncated file inside an unknown block therefore crashes instead of ending the parse.
- d3_FinalizeMeshSection (0x0044d550) has the same body as d3_FinalizeBinMeshSection. It is the *DONE* handler (entry 1) of the 7 entry text mesh table at 0x0067b370 (*INIT* with no handler, *DONE*, TIME_INDEX, NUM_VERTICES and the others), which the MESH keyword entry at 0x0067b3f4 names as its sub table. The parser calls it when the MESH block's closing brace is read.
- d3_ParseTextBlock has only a GOLDTL address.
