# Savegame relay to one client

Generated from [`data/server/server-save-relay.json`](../../data/server/server-save-relay.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [ServerMainThread phases](server-main-thread-phases.md)

For each slot with flag 4 the server sends the uploaded savegame: one command 8 with the total size, then one command 9 with 0x80 bytes per loop pass. The slot's offset in srv_DownloadState.slots tracks the progress. Flag 4 is cleared when the offset reaches the total size.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-save-relay)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 3 (Component) | 4 | 8 | `srv_DownloadState.slots[n], slot flag 0x4` |

Reviewed: a second reader compared every transition with the code.

![Savegame relay to one client](../../svg/server/server-save-relay.svg)

```mermaid
stateDiagram-v2
    state "Size not sent" as s0
    state "Sending chunks" as s1
    state "Relay complete" as s2
    state "cleanup_and_exit" as s3
    [*] --> s0
    s0 --> s1: pass [put_ok]
    s0 --> s3: pass
    s1 --> s2: pass [put_ok && progress + 0x80 ≥ total]
    s1 --> s1: pass [put_ok]
    s1 --> s2: pass [progress ≥ total]
    s1 --> s1: pass
    s0 --> s3: io-fail
    s1 --> s3: io-fail
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Size not sent | `0xffffffff` | initial | The client has not been told the size of the savegame yet. |  |
| Sending chunks |  | normal | The client receives the savegame in 128 byte pieces, one per loop pass. |  |
| Relay complete |  | final | Flag 4 cleared. |  |
| cleanup_and_exit |  | final | A connection or buffer failure ended the server thread. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Size not sent | pass | `put_ok` | Sending chunks | The client is told how large the world file is that it will receive. Command 8: byte 3 = 0xff, dword 4 = 0xffffffff, dword 0xc = 0, dword 0x10 = total_size. | `progress = 0` | `srv_PutConnSCommand` | `ServerMainThread:265` |
| 1 | Size not sent | pass |  | cleanup_and_exit | The size message could not be queued to the client. |  |  | `ServerMainThread:272` |
| 2 | Sending chunks | pass | `put_ok && progress + 0x80 >= total` | Relay complete | The last chunk is queued and the client has the whole savegame. | `progress += 0x80`<br>`chunks++`<br>`flag4 = 0` | `srv_PutConnSCommand` | `ServerMainThread:300` |
| 3 | Sending chunks | pass | `put_ok` | Sending chunks | Command 9 with 0x80 bytes from buffer + offset at packet offset 0x10. | `progress += 0x80`<br>`chunks++` | `srv_PutConnSCommand` | `ServerMainThread:288` |
| 4 | Sending chunks | pass | `progress >= total` | Relay complete | The put failed but the offset already covers total_size. Only possible when total_size is 0. | `flag4 = 0` |  | `ServerMainThread:300` |
| 5 | Sending chunks | pass |  | Sending chunks | Log "Error is not critical!". The same chunk is sent again on the next pass. |  |  | `ServerMainThread:291` |
| 6 | Size not sent | io-fail |  | cleanup_and_exit | A connection failed during the relay. |  |  | `ServerMainThread:312` |
| 7 | Sending chunks | io-fail |  | cleanup_and_exit | A connection failed during the relay. |  |  | `ServerMainThread:312` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pass` | Send loop pass | One pass of the send loop reaches this client. |
| `io-fail` | srv_LoadBuf or ProcessSendData returned -1 | A client connection failed during the send loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `total` | input | int | 384 |  | srv_DownloadState.total_size. |
| `put_ok` | input | bool | 1 |  | srv_PutConnSCommand did not return -1. |
| `progress` | internal | int | -1 |  | srv_DownloadState.slots[n]. 0xffffffff means the size command was not sent yet. |
| `chunks` | output | int | 0 |  | Command 9 packets queued. |
| `flag4` | output | bool | 1 |  | Flag 0x4 of the slot. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Sub-machines

- [Transfer loop sleep throttle (German server)](server-transfer-sleep-throttle.md): In server_de.dll the receive, send and allocation loops call Sleep(15) only when a pass counter is a multiple of 16. The English server.dll sleeps 30 ms on every pass and has no counter.

## Notes

- The loop does not test srv_ShutdownRequested.
- One chunk per slot is queued per pass, and each pass sleeps 30 ms (see server-transfer-sleep-throttle for SERVERDE).
- When g_host_flags & 4 is set the whole loop is skipped and flag 4 is cleared on every slot (ServerMainThread:336).
- The comparison with total_size is unsigned in the code.
