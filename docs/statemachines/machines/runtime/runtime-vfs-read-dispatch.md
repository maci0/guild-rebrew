# Stream read dispatch

Generated from [`data/runtime/runtime-vfs-read-dispatch.json`](../../data/runtime/runtime-vfs-read-dispatch.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Virtual file system lifecycle](runtime-vfs-lifecycle.md) / [Stream handle lifecycle](runtime-vfs-stream-lifecycle.md)

vfs_ReadData checks the stream and the request and then reads through the back end named by the stream mode byte: zlib inflate, memory copy, zip member, gzip file or C file. The return value is the number of bytes or items read, or -1 for a bad call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-vfs-read-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 2 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Stream read dispatch](../../svg/runtime/runtime-vfs-read-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Select back end" as s1
    [*] --> s0
    s0 --> s0: read [!stream_ok]
    s0 --> s0: read [(mode & 1) == 0]
    s0 --> s0: read [!has_source && (mode & 0x20) == 0]
    s0 --> s0: read [total == 0 || ((mode & 0x28) == 0x20 && avail =…]
    s0 --> s0: read [!buf_ok]
    s0 --> s1: read
    s1 --> s0: [(mode & 0x28) == 0x28]
    s1 --> s0: [mode & 0x20]
    s1 --> s0: [mode & 0x10]
    s1 --> s0: [mode & 8]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No read is in progress. |  |
| Select back end |  | choice | The request passed the checks. The mode byte picks the back end. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | read | `!stream_ok` | Idle | No file was given, so nothing can be read (null stream). | `ret = -1`<br>`backend = 0` |  | `vfs_ReadData:11` |
| 1 | Idle | read | `(mode & 1) == 0` | Idle | The stream was opened for writing and cannot be read. | `ret = -1`<br>`backend = 0` |  | `vfs_ReadData:15` |
| 2 | Idle | read | `!has_source && (mode & 0x20) == 0` | Idle | A file stream without a handle is rejected. | `ret = -1`<br>`backend = 0` |  | `vfs_ReadData:20` |
| 3 | Idle | read | `total == 0 \|\| ((mode & 0x28) == 0x20 && avail == 0)` | Idle | Nothing to read: a zero size request, or a raw memory stream that is used up. The caller sees end of data. | `ret = 0`<br>`backend = 0` |  | `vfs_ReadData:33` |
| 4 | Idle | read | `!buf_ok` | Idle | A null destination is rejected. | `ret = -1`<br>`backend = 0` |  | `vfs_ReadData:37` |
| 5 | Idle | read |  | Select back end | The request is in order; next the kind of file decides how it is read. | `probed = 0` |  | `vfs_ReadData:40` |
| 6 | Select back end | automatic | `(mode & 0x28) == 0x28` | Idle | Compressed memory stream: zlib inflates into the destination and the result is the number of bytes produced. | `backend = 1`<br>`ret = total` | `inflate` | `vfs_ReadData:44` |
| 7 | Select back end | automatic | `mode & 0x20` | Idle | Raw memory stream: bytes are copied out of the buffer, at most as many as are left. | `backend = 2`<br>`ret = min(total, avail)` |  | `vfs_ReadData:49` |
| 8 | Select back end | automatic | `mode & 0x10` | Idle | Archive member. On its first read of 2 bytes or more the data is checked for the gzip magic and a text "vfs: gz-compressed file ... in zip found!" is formatted when it matches. The first-read bit is cleared. | `backend = 3`<br>`ret = total`<br>`probed = (mode & 4) != 0` | `unzReadCurrentFile` | `vfs_ReadData:101` |
| 9 | Select back end | automatic | `mode & 8` | Idle | A file on disk is read and unpacked by the gzip layer. | `backend = 4`<br>`ret = total` | `gzread` | `vfs_ReadData:118` |
| 10 | Select back end | automatic |  | Idle | Plain C file. The result is the item count returned by fread. | `backend = 5`<br>`ret = total` | `fread` | `vfs_ReadData:121` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `read` | vfs_ReadData(buf, size, count, stream) | Game code reads size * count bytes from a stream. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `stream_ok` | input | bool | 1 |  | The stream pointer is not null. |
| `mode` | input | int | 11 | 1 = read, 2 = binary, 4 = first read pending, 8 = compressed, 16 = zip member, 32 = memory | Mode byte at stream + 0x13c. |
| `has_source` | input | bool | 1 |  | The handle or buffer pointer at stream + 0x100 is set. |
| `total` | input | int | 16 | 0.. | size * count, the number of bytes asked for. |
| `avail` | input | int | 64 | 0.. | Bytes left in a raw memory stream. |
| `buf_ok` | input | bool | 1 |  | The destination pointer is not null. |
| `backend` | output | int | 0 | 0 = none, 1 = inflate from memory, 2 = copy from memory, 3 = zip member, 4 = gzip file, 5 = C file | Back end that served the read. |
| `ret` | output | int | 0 |  | Result. The model returns the requested byte count for file back ends, the real call returns what the back end delivered. |
| `probed` | output | bool | 0 |  | The first read of a zip member checked the data for a gzip header. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `vfs_ReadData` | C source | RELOC | GOLDTL `0x004306b0` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |

## Notes

- The gzip-in-zip text is not logged in the client build. A gzip file stored inside an archive is delivered still compressed.
- For a raw memory stream the request is clamped to the bytes left before the zero test (vfs_ReadData:29).
