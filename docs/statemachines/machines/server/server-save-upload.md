# Savegame upload from the host

Generated from [`data/server/server-save-upload.json`](../../data/server/server-save-upload.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [ServerMainThread phases](server-main-thread-phases.md)

The host slot (flag 8) sends the savegame to the server. Command 8 announces the size, each command 9 carries 0x80 bytes. When the received count reaches the size, flag 8 is cleared and the receive loop of ServerMainThread ends.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-save-upload)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 3 (Component) | 5 | 11 | `srv_DownloadState.total_size, srv_DownloadState.received, slot flag 0x8` |

Reviewed: a second reader compared every transition with the code.

![Savegame upload from the host](../../svg/server/server-save-upload.svg)

```mermaid
stateDiagram-v2
    state "Waiting for command 8" as s0
    state "Receiving chunks" as s1
    state "Upload complete" as s2
    state "Datatransfer failed" as s3
    state "Loop left by shutdown" as s4
    [*] --> s0
    s0 --> s2: packet [cmd == 8 && size == 0]
    s0 --> s1: packet [cmd == 8]
    s0 --> s2: packet
    s1 --> s2: packet [cmd == 9 && received + 0x80 ≥ total]
    s1 --> s1: packet [cmd == 9]
    s1 --> s1: packet [cmd == 8]
    s1 --> s1: packet
    s0 --> s3: io-fail
    s1 --> s3: io-fail
    s0 --> s4: shutdown
    s1 --> s4: shutdown
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for command 8 |  | initial | The server waits for the host to say how large the savegame is. total_size and received are 0. |  |
| Receiving chunks |  | normal | The server collects the savegame chunks from the host. |  |
| Upload complete |  | final | Flag 8 cleared. The receive loop ends on its next pass. |  |
| Datatransfer failed |  | final | A connection failure ended the server thread. |  |
| Loop left by shutdown |  | final | The server was told to stop during the upload. srv_RecvGame still runs on whatever was received. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for command 8 | packet | `cmd == 8 && size == 0` | Upload complete | The host announced an empty savegame, so the upload is complete at once. | `total = size`<br>`received = 0`<br>`flag8 = 0` | `m_alloc` | `srv_LoadBuf:113` |
| 1 | Waiting for command 8 | packet | `cmd == 8` | Receiving chunks | The 8 per slot relay offsets are set to 0xffffffff and a buffer of total bytes is allocated with the tag "srv_LoadBuf". | `total = size`<br>`received = 0` | `m_alloc` | `srv_LoadBuf:85` |
| 2 | Waiting for command 8 | packet |  | Upload complete | The host sent something before it announced the size, and the server wrongly takes the upload as finished. total_size is still 0, so the test received >= total_size holds for any packet. A command 9 first copies 0x80 bytes to buffer + received with the buffer pointer still 0 (srv_LoadBuf:110). | `received = cmd == 9 ? 0x80 : 0`<br>`flag8 = 0` |  | `srv_LoadBuf:113` |
| 3 | Receiving chunks | packet | `cmd == 9 && received + 0x80 >= total` | Upload complete | The last chunk arrived and the savegame is complete. | `received += 0x80`<br>`flag8 = 0` |  | `srv_LoadBuf:113` |
| 4 | Receiving chunks | packet | `cmd == 9` | Receiving chunks | One more chunk of the savegame arrived. | `received += 0x80` |  | `srv_LoadBuf:110` |
| 5 | Receiving chunks | packet | `cmd == 8` | Receiving chunks | A second command 8 restarts the download with a new buffer. The old buffer is not freed here. | `total = size`<br>`received = 0` | `m_alloc` | `srv_LoadBuf:85` |
| 6 | Receiving chunks | packet |  | Receiving chunks | Other types are ignored while received is below total_size. |  |  | `srv_LoadBuf:113` |
| 7 | Waiting for command 8 | io-fail |  | Datatransfer failed | A connection failed during the upload. |  |  | `ServerMainThread:228` |
| 8 | Receiving chunks | io-fail |  | Datatransfer failed | A connection failed during the upload. |  |  | `ServerMainThread:228` |
| 9 | Waiting for command 8 | shutdown |  | Loop left by shutdown | The host game asked the server to stop during the upload. |  |  | `ServerMainThread:206` |
| 10 | Receiving chunks | shutdown |  | Loop left by shutdown | The host game asked the server to stop during the upload. |  |  | `ServerMainThread:206` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `packet` | Packet from the host slot | The host sent one upload packet. |
| `io-fail` | srv_LoadBuf or ProcessSendData returned -1 | A client connection failed during the receive loop. |
| `shutdown` | srv_ShutdownRequested is set | The host game asked the server to stop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd` | input | int | 8 | 0..255 | Type byte of the packet from the host. |
| `size` | input | int | 384 |  | Dword at packet offset 0x10 of command 8. |
| `total` | internal | int | 0 |  | srv_DownloadState.total_size. |
| `received` | output | int | 0 |  | srv_DownloadState.received. |
| `flag8` | output | bool | 1 |  | Flag 0x8 of the host slot. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_LoadBuf` | C source | EXACT | SERVER `0x1000a570` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `ls_SendGame` | C source | RELOC | GOLDTL `0x005259f0` | [`loadsave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave.c) |

## Notes

- The chunk is copied without a bound check against total_size (srv_LoadBuf:110). The client rounds the size up to a multiple of 0x80 (ls_SendGame:18), so its last chunk ends exactly at total_size.
- The comparison received >= total_size is unsigned in the code.
- The client side of this exchange is ls-send-game in the loadsave slice.
- SERVERDE sleeps 15 ms on every 16th pass of the receive loop.
