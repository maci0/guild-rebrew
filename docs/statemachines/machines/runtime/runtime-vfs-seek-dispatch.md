# Stream seek dispatch

Generated from [`data/runtime/runtime-vfs-seek-dispatch.json`](../../data/runtime/runtime-vfs-seek-dispatch.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Virtual file system lifecycle](runtime-vfs-lifecycle.md) / [Stream handle lifecycle](runtime-vfs-stream-lifecycle.md)

vfs_fseek moves the read position. Plain and gzip files use their library seek. A zip member cannot seek, so the function reads and discards bytes to move forward and reopens the member to move backward. Memory streams and write streams are not supported.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-vfs-seek-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 2 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Stream seek dispatch](../../svg/runtime/runtime-vfs-seek-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Seek inside a zip member" as s1
    [*] --> s0
    s0 --> s0: seek [!valid]
    s0 --> s0: seek [(mode & 1) == 0]
    s0 --> s1: seek [mode & 0x10]
    s0 --> s0: seek [(mode & 8) && lib_ok]
    s0 --> s0: seek [!(mode & 8) && lib_ok]
    s0 --> s0: seek [!lib_ok]
    s1 --> s0: [whence == 0 && pos == off]
    s1 --> s0: [whence == 0 && pos ＜ off && skip_ok]
    s1 --> s0: [whence == 0 && pos ＞ off && reopen_ok && skip_ok]
    s1 --> s0: [whence == 0]
    s1 --> s0: [whence == 1 && off == 0]
    s1 --> s0: [whence == 1 && off ＞ 0 && skip_ok]
    s1 --> s0: [whence == 1 && off ＞ 0]
    s1 --> s0: [whence == 1]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No seek is in progress. |  |
| Seek inside a zip member |  | choice | The member is a compressed sequential stream, so the position can only be moved by reading. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | seek | `!valid` | Idle | Null stream, missing handle or a memory stream: nothing happens and the call fails. | `method = 0`<br>`ret = -1` |  | `vfs_fseek:12` |
| 1 | Idle | seek | `(mode & 1) == 0` | Idle | A file being written cannot jump to another position. The message "Seeking only supported in read-only files" is reported. | `method = 6`<br>`ret = -1` | `ReportMessage` | `vfs_fseek:73` |
| 2 | Idle | seek | `mode & 0x10` | Seek inside a zip member | Archive member. The first-read probe bit is cleared because the next read no longer starts at the file header. |  |  | `vfs_fseek:15` |
| 3 | Idle | seek | `(mode & 8) && lib_ok` | Idle | File behind the gzip layer: gzseek does the work. | `method = 4`<br>`ret = 0` | `gzseek` | `vfs_fseek:64` |
| 4 | Idle | seek | `!(mode & 8) && lib_ok` | Idle | Plain C file: fseek does the work. | `method = 5`<br>`ret = 0` | `fseek` | `vfs_fseek:68` |
| 5 | Idle | seek | `!lib_ok` | Idle | gzseek returned -1 or fseek returned nonzero: the call reports -1. | `method = (mode & 8) ? 4 : 5`<br>`ret = -1` |  | `vfs_fseek:65` |
| 6 | Seek inside a zip member | automatic | `whence == 0 && pos == off` | Idle | The member is already at the wanted position. | `method = 1`<br>`ret = 0` |  | `vfs_fseek:19` |
| 7 | Seek inside a zip member | automatic | `whence == 0 && pos < off && skip_ok` | Idle | Target lies ahead: bytes are read into a scratch block and thrown away. | `method = 2`<br>`ret = 0` | `unztell` `m_alloc` `unzReadCurrentFile` `m_FreeTracked` | `vfs_fseek:24` |
| 8 | Seek inside a zip member | automatic | `whence == 0 && pos > off && reopen_ok && skip_ok` | Idle | Target lies behind: the member is closed and opened again, which rewinds it, then bytes up to the target are read and thrown away. | `method = 3`<br>`ret = 0` | `unztell` `unzCloseCurrentFile` `unzOpenCurrentFile` `m_alloc` `unzReadCurrentFile` `m_FreeTracked` | `vfs_fseek:32` |
| 9 | Seek inside a zip member | automatic | `whence == 0` | Idle | The reopen or the discard read failed. When the reopen fails the member stays closed, so later reads of the stream fail too; a short discard read leaves the position where the read stopped. | `method = 0`<br>`ret = -1` |  | `vfs_fseek:35` |
| 10 | Seek inside a zip member | automatic | `whence == 1 && off == 0` | Idle | A relative seek by 0 bytes succeeds at once. | `method = 1`<br>`ret = 0` |  | `vfs_fseek:44` |
| 11 | Seek inside a zip member | automatic | `whence == 1 && off > 0 && skip_ok` | Idle | Relative seek forward: bytes are read and thrown away. The fast chunk scan skips chunks this way. | `method = 2`<br>`ret = 0` | `m_alloc` `unzReadCurrentFile` `m_FreeTracked` | `vfs_fseek:48` |
| 12 | Seek inside a zip member | automatic | `whence == 1 && off > 0` | Idle | The discard read ended early, for example at the end of the member. | `method = 0`<br>`ret = -1` |  | `vfs_fseek:49` |
| 13 | Seek inside a zip member | automatic | `whence == 1` | Idle | Relative seek backward is not supported in a zip member. The message "Unsupported vfs_fseek(inzip,SEEK_CUR)" is reported. | `method = 6`<br>`ret = -1` | `ReportMessage` | `vfs_fseek:56` |
| 14 | Seek inside a zip member | automatic |  | Idle | Seeking from the end is not supported in a zip member. The message "Unsupported vfs_fseek(inzip,SEEK_END)" is reported. | `method = 6`<br>`ret = -1` | `ReportMessage` | `vfs_fseek:60` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `seek` | vfs_fseek(stream, off, whence) | Game code skips over data or jumps to a position in a file. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `valid` | input | bool | 1 |  | Stream and handle are set and the stream is not a memory stream. |
| `mode` | input | int | 19 | 1 = read, 8 = compressed, 16 = zip member | Mode byte at stream + 0x13c. |
| `whence` | input | int | 0 | 0 = SEEK_SET, 1 = SEEK_CUR, 2 = SEEK_END | Origin of the seek. |
| `off` | input | int | 32 |  | Offset in bytes. |
| `pos` | input | int | 0 | 0.. | Current position inside the zip member (unztell). |
| `reopen_ok` | input | bool | 1 |  | The member can be opened again after it was closed. |
| `skip_ok` | input | bool | 1 |  | The discard read delivered all requested bytes. |
| `lib_ok` | input | bool | 1 |  | gzseek returns something other than -1, or fseek returns 0. |
| `method` | output | int | 0 | 0 = nothing, 1 = already there, 2 = read and discard forward, 3 = reopen member, then read and discard, 4 = gzseek, 5 = fseek, 6 = unsupported, message reported | How the seek was done. |
| `ret` | output | int | -1 |  | 0 on success, -1 on failure. Library seek results are mapped to 0 or -1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `vfs_fseek` | C source | RELOC | GOLDTL `0x00430a80` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |

## Notes

- The absolute forward seek reads off minus pos bytes (vfs_fseek:23). The backward seek reads off bytes from the reopened start (vfs_fseek:34).
- gzseek and fseek results are mapped to 0 or -1 (vfs_fseek:65, vfs_fseek:69; vfs_fseek is RELOC in all three editions). The lib_ok input covers the failing library seek.
