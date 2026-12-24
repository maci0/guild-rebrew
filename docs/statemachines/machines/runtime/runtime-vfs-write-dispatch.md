# Stream write dispatch

Generated from [`data/runtime/runtime-vfs-write-dispatch.json`](../../data/runtime/runtime-vfs-write-dispatch.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Virtual file system lifecycle](runtime-vfs-lifecycle.md) / [Stream handle lifecycle](runtime-vfs-stream-lifecycle.md)

vfs_fwrite checks the stream and the request and then writes through the back end named by the stream mode byte: zlib deflate into memory, memory copy, gzip file or C file.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-vfs-write-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 2 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Stream write dispatch](../../svg/runtime/runtime-vfs-write-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Select back end" as s1
    [*] --> s0
    s0 --> s0: write [!stream_ok]
    s0 --> s0: write [mode & 1]
    s0 --> s0: write [!has_handle && (mode & 0x20) == 0]
    s0 --> s0: write [total == 0 || ((mode & 0x28) == 0x20 && room ==…]
    s0 --> s0: write [!buf_ok]
    s0 --> s1: write
    s1 --> s0: [(mode & 0x28) == 0x28]
    s1 --> s0: [mode & 0x20]
    s1 --> s0: [mode & 8]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No write is in progress. |  |
| Select back end |  | choice | The request passed the checks. The mode byte picks the back end. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | write | `!stream_ok` | Idle | A null stream is rejected. SERVER builds log "vfs_fwrite(): stream == NULL". | `ret = -1`<br>`backend = 0` |  | `vfs_fwrite:10` |
| 1 | Idle | write | `mode & 1` | Idle | The stream was opened for reading. SERVER builds log "vfs_fwrite(): stream is read-only". | `ret = -1`<br>`backend = 0` |  | `vfs_fwrite:16` |
| 2 | Idle | write | `!has_handle && (mode & 0x20) == 0` | Idle | A file stream without a handle is rejected. | `ret = -1`<br>`backend = 0` |  | `vfs_fwrite:22` |
| 3 | Idle | write | `total == 0 \|\| ((mode & 0x28) == 0x20 && room == 0)` | Idle | Nothing to write, or the raw memory buffer is full. | `ret = 0`<br>`backend = 0` |  | `vfs_fwrite:32` |
| 4 | Idle | write | `!buf_ok` | Idle | No data was given, so nothing is written (null source). | `ret = -1`<br>`backend = 0` |  | `vfs_fwrite:36` |
| 5 | Idle | write |  | Select back end | The request is in order; next the kind of file decides how it is written. |  |  | `vfs_fwrite:41` |
| 6 | Select back end | automatic | `(mode & 0x28) == 0x28` | Idle | Compressed memory stream: the data is deflated into the buffer and added to the running CRC that the close call stores in the gzip trailer. | `backend = 1`<br>`ret = total` | `deflate` `crc32` | `vfs_fwrite:45` |
| 7 | Select back end | automatic | `mode & 0x20` | Idle | Raw memory stream: bytes are copied into the buffer, at most as many as fit. | `backend = 2`<br>`ret = min(total, room)` |  | `vfs_fwrite:51` |
| 8 | Select back end | automatic | `mode & 8` | Idle | The data is compressed by the gzip layer and written to a file on disk. | `backend = 4`<br>`ret = total` | `gzwrite` | `vfs_fwrite:101` |
| 9 | Select back end | automatic |  | Idle | Plain C file. The result is the item count returned by fwrite. | `backend = 5`<br>`ret = total` | `fwrite` | `vfs_fwrite:104` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `write` | vfs_fwrite(buf, size, count, stream) | Game code writes size * count bytes to a stream. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `stream_ok` | input | bool | 1 |  | The stream pointer is not null. |
| `mode` | input | int | 10 | 1 = read, 2 = binary, 8 = compressed, 32 = memory | Mode byte at stream + 0x13c. |
| `has_handle` | input | bool | 1 |  | The file handle at stream + 0x100 is set. |
| `total` | input | int | 16 | 0.. | size * count, the number of bytes to write. |
| `room` | input | int | 64 | 0.. | Bytes left in a raw memory stream. |
| `buf_ok` | input | bool | 1 |  | The source pointer is not null. |
| `backend` | output | int | 0 | 0 = none, 1 = deflate into memory, 2 = copy into memory, 4 = gzip file, 5 = C file | Back end that took the data. |
| `ret` | output | int | 0 |  | Result. -1 for a rejected call, 0 when there is nothing to write. The model returns the requested byte count for file back ends. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `vfs_fwrite` | C source | RELOC | GOLDTL `0x00430910` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |

## Notes

- There is no zip member back end: archives are read only.
