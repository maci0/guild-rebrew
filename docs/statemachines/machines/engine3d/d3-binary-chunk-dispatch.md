# Binary model chunk dispatcher

Generated from [`data/engine3d/d3-binary-chunk-dispatch.json`](../../data/engine3d/d3-binary-chunk-dispatch.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Model, scene and texture files](map-engine3d-loading.md)

d3_DispatchBinaryChunks reads tokens from a binary model stream and calls the handler registered for each token in a table of (token, handler, sub count) triples. Entries without a leaf handler open a nested block that is read by a recursive call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-binary-chunk-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 2 | 6 | `d3_BinaryChunkDepth` |

Reviewed: a second reader compared every transition with the code.

![Binary model chunk dispatcher](../../svg/engine3d/d3-binary-chunk-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Reading tokens of this block" as s0
    state "Block finished" as s1
    [*] --> s0
    s0 --> s1: token-read [token == 0x27]
    s0 --> s1: token-read [token == 0x2f || token == 0x2b]
    s0 --> s1: token-read [token == 0x28]
    s0 --> s0: token-read [known && leaf]
    s0 --> s0: token-read [known]
    s0 --> s0: token-read
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Reading tokens of this block |  | initial | The loader is inside one block of the model file and takes the next token. |  |
| Block finished |  | final | This call is over and the nesting depth counter was lowered by one; the caller continues with its own block. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Reading tokens of this block | token-read | `token == 0x27` | Block finished | Token 0x27 ends the block normally. | `depth -= 1` |  | `d3_DispatchBinaryChunks.c:53` |
| 1 | Reading tokens of this block | token-read | `token == 0x2f \|\| token == 0x2b` | Block finished | Tokens 0x2f and 0x2b stop the block without any handler. Their meaning in the file format was not established. | `depth -= 1` |  | `d3_DispatchBinaryChunks.c:18` |
| 2 | Reading tokens of this block | token-read | `token == 0x28` | Block finished | Token 0x28 closes the block and first runs the table's handler for 0x28 if there is one. The material table uses it to step to the next material slot (d3_AdvanceMatSlot) and the mesh table to fold pending section counts into the totals (d3_FinalizeBinMeshSection). | `depth -= 1` |  | `d3_DispatchBinaryChunks.c:28` |
| 3 | Reading tokens of this block | token-read | `known && leaf` | Reading tokens of this block | A data token: its handler reads the payload from the stream. |  |  | `d3_DispatchBinaryChunks.c:37` |
| 4 | Reading tokens of this block | token-read | `known` | Reading tokens of this block | A block token: the depth counter goes up and a nested call reads the block, with the entry's own sub table when it has one and with the current table otherwise. The nested call lowers the counter again when it returns. |  | `d3_DispatchBinaryChunks` | `d3_DispatchBinaryChunks.c:45` |
| 5 | Reading tokens of this block | token-read |  | Reading tokens of this block | A token the table does not know is skipped without consuming a payload. |  |  | `d3_DispatchBinaryChunks.c:34` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `token-read` | vfs_ReadStreamToken returns | The next token byte of the binary model file was read. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `token` | input | int | 0 | 39 = 0x27 end of block, 40 = 0x28 block close with handler, 43 = 0x2b stop, 47 = 0x2f stop | Token returned by vfs_ReadStreamToken. |
| `known` | input | bool | 1 |  | FindTableEntryIndex found the token (it returns 0x27 when it did not). |
| `leaf` | input | bool | 1 |  | The table entry has a handler and a sub count of 0. |
| `depth` | internal | int | 1 | 0..64 | d3_BinaryChunkDepth. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_DispatchBinaryChunks` | C source | RELOC | GOLDTL `0x0044d7e0` | [`d3_DispatchBinaryChunks.c`](../../../../src/Develop/Units/d3/d3_DispatchBinaryChunks.c) |
| `d3_AdvanceMatSlot` | C source | EXACT | GOLDTL `0x0044d8d0` | [`d3_AdvanceMatSlot.c`](../../../../src/Develop/Units/d3/d3_AdvanceMatSlot.c) |
| `d3_FinalizeBinMeshSection` | C source | EXACT | GOLDTL `0x0044df20` | [`d3_FinalizeBinMeshSection.c`](../../../../src/Develop/Units/d3/d3_FinalizeBinMeshSection.c) |

## Notes

- The handler roles for token 0x28 come from the native tables of the English T&L client, which pair 0x28 (at 0x0067b720 and 0x0067b7c8) with 0x0044d8d0 (d3_AdvanceMatSlot) and 0x0044df20 (d3_FinalizeBinMeshSection).
- The value 0x27 doubles as the end token and as the not-found result of FindTableEntryIndex.
- The caller must raise d3_BinaryChunkDepth before the outermost call; that code is not covered by this machine.
