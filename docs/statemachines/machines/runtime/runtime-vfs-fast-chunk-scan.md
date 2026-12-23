# Fast chunk scan in an asset file

Generated from [`data/runtime/runtime-vfs-fast-chunk-scan.json`](../../data/runtime/runtime-vfs-fast-chunk-scan.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Virtual file system lifecycle](runtime-vfs-lifecycle.md) / [Stream handle lifecycle](runtime-vfs-stream-lifecycle.md)

Asset files are a list of tagged chunks. vfs_OpenFastChunk and vfs_SeekFastChunkOffset open such a file and step from chunk to chunk until they meet the chunk with id 0xfab50005, the precomputed (fast) form of the asset. The first function returns the stream positioned inside that chunk, the second returns the file position of the chunk and closes the file.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-vfs-fast-chunk-scan)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Fast chunk scan in an asset file](../../svg/runtime/runtime-vfs-fast-chunk-scan.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Stepping through chunks" as s1
    state "Fast chunk found" as s2
    state "No fast chunk" as s3
    [*] --> s0
    s0 --> s3: open [!opens]
    s0 --> s1: open
    s1 --> s2: chunk [token == 0x2d && chunk_is_fast && want_offset]
    s1 --> s2: chunk [token == 0x2d && chunk_is_fast]
    s1 --> s1: chunk [token == 0x2d]
    s1 --> s3: chunk [token == 0x2b]
    s1 --> s1: chunk
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No asset file is being scanned. |  |
| Stepping through chunks |  | normal | The file is open and its 4 byte header was read. Each step reads one tag and either stops or skips the chunk. |  |
| Fast chunk found |  | final | The asset has a fast chunk. The loader can read it directly instead of converting the asset. |  |
| No fast chunk |  | final | The asset file has no fast chunk or does not exist. The loader has to fall back to its slow path. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | open | `!opens` | No fast chunk | The asset file cannot be opened. | `ret = 0` | `vfs_Tfopen` | `vfs_OpenFastChunk.c:28` |
| 1 | Idle | open |  | Stepping through chunks | The file is open. Its first four bytes (a file header value that is not checked) are read. | `skipped = 0` | `vfs_Tfopen` `vfs_ReadData` | `vfs_OpenFastChunk.c:31` |
| 2 | Stepping through chunks | chunk | `token == 0x2d && chunk_is_fast && want_offset` | Fast chunk found | Offset query: the position taken before the tag is the answer and the file is closed. | `ret = 2` | `vfs_TellStream` `vfs_ReadStreamToken` `vfs_ReadDwordTL` `CloseVfsStream` | `vfs_SeekFastChunkOffset.c:30` |
| 3 | Stepping through chunks | chunk | `token == 0x2d && chunk_is_fast` | Fast chunk found | The stream is handed to the caller, positioned behind the chunk id. | `ret = 1` | `vfs_ReadStreamToken` `vfs_ReadDwordTL` | `vfs_OpenFastChunk.c:38` |
| 4 | Stepping through chunks | chunk | `token == 0x2d` | Stepping through chunks | A chunk with another id is skipped by its size minus the 4 id bytes already read. | `skipped++` | `vfs_ReadDwordTL` `vfs_fseek` | `vfs_OpenFastChunk.c:40` |
| 5 | Stepping through chunks | chunk | `token == 0x2b` | No fast chunk | End of the file or an end tag was reached without meeting the fast chunk. The file is closed. | `ret = 0` | `CloseVfsStream` | `vfs_OpenFastChunk.c:44` |
| 6 | Stepping through chunks | chunk |  | Stepping through chunks | Any other tag is followed by a size, and that many bytes are skipped. | `skipped++` | `vfs_ReadDwordTL` `vfs_fseek` | `vfs_OpenFastChunk.c:48` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | vfs_OpenFastChunk(path) / vfs_SeekFastChunkOffset(path) | The 3D loader looks for the fast chunk of an asset. |
| `chunk` | Next tag read | vfs_ReadStreamToken delivers the tag byte of the next chunk. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `opens` | input | bool | 1 |  | vfs_Tfopen(path, "rb") returns a stream. |
| `token` | input | int | 45 | 39 = 0x27 any byte outside 0..0x3a, 43 = 0x2b end of file or end marker, 45 = 0x2d chunk with size and id | Next tag byte read from the file. |
| `chunk_is_fast` | input | bool | 0 |  | The id of the current 0x2d chunk is 0xfab50005. |
| `want_offset` | input | bool | 0 |  | 0 for vfs_OpenFastChunk, 1 for vfs_SeekFastChunkOffset. |
| `skipped` | internal | int | 0 |  | Chunks stepped over so far. |
| `ret` | output | int | 0 | 0 = not found (null stream or -1), 1 = stream left open inside the fast chunk, 2 = file offset of the fast chunk returned | Outcome of the scan. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `vfs_OpenFastChunk` | C source | RELOC | GOLDTL `0x0044f190` | [`vfs_OpenFastChunk.c`](../../../../src/Develop/Units/vfs/vfs_OpenFastChunk.c) |
| `vfs_SeekFastChunkOffset` | C source | RELOC | GOLDTL `0x0044f010` | [`vfs_SeekFastChunkOffset.c`](../../../../src/Develop/Units/vfs/vfs_SeekFastChunkOffset.c) |
| `vfs_ReadStreamToken` | C source | RELOC | GOLDTL `0x0044d770` | [`vfs_ReadStreamToken.c`](../../../../src/Develop/Units/vfs/vfs_ReadStreamToken.c) |

## Notes

- vfs_ReadStreamToken returns 0x2b when no byte could be read and maps bytes below 0 or from 0x3b up to 0x27 (vfs_ReadStreamToken.c:10 to vfs_ReadStreamToken.c:16).
- The same loop is in vfs_SeekFastChunkOffset.c:23 to vfs_SeekFastChunkOffset.c:42, with failure value -1.
- vfs_OpenFastChunk has exactly one call reference, at 0x0044f26a in d3_LoadFastChunk (Units/m_alloc/d3_LoadFastChunk.c:119). The tag bytes are the token ids of the binary chunk format; the generic reader d3_DispatchBinaryChunks (0x0044d7e0, RELOC) treats 0x27 as end of block (also returned for bytes outside 0 to 0x3a), 0x2b as end of file, 0x2f as a stop and 0x28 as a final entry, and looks every other id up in a handler table. No string or table names the ids, so their names remain unknown.
- vfs_SeekFastChunkOffset takes vfs_TellStream before every tag read, so the returned offset points at the tag byte of the fast chunk (vfs_SeekFastChunkOffset.c:24).
