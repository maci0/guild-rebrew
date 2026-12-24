# Server download state (DOWNLOAD_STATE)

Generated from [`data/network/net-download-state.json`](../../data/network/net-download-state.json). Do not edit.

[Atlas](../../README.md) / [network](README.md) / [All systems of the game](../app/game-systems.md) / [Network overview](network-overview.md)

The server's buffer for the savegame that travels from the host through the server to the other clients. srv_LoadBuf fills it from the host's upload, srv_RecvGame parses it, the send loop of ServerMainThread reads it for each client and then frees it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/net-download-state)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 5 | 11 | `srv_DownloadState (total_size, received, slots[8], buffer)` |

Reviewed: a second reader compared every transition with the code.

![Server download state (DOWNLOAD_STATE)](../../svg/network/net-download-state.svg)

```mermaid
stateDiagram-v2
    state "Empty" as s0
    state "Filling" as s1
    state "Complete" as s2
    state "Parsed" as s3
    state "Relaying" as s4
    [*] --> s0
    s0 --> s1: cmd-8
    s1 --> s2: cmd-9 [received + 0x80 ≥ total]
    s1 --> s1: cmd-9
    s1 --> s1: cmd-8
    s2 --> s3: parse
    s1 --> s3: parse
    s0 --> s3: parse
    s3 --> s4: relay-pass [clients_pending ＞ 0]
    s4 --> s4: relay-pass [clients_pending ＞ 0]
    s4 --> s0: free
    s3 --> s0: free
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Empty | `0` | initial | No savegame is held. All fields are 0. |  |
| Filling |  | normal | The host's savegame arrives piece by piece. |  |
| Complete |  | normal | The whole savegame is in memory and the host's upload mark is cleared. |  |
| Parsed |  | normal | srv_RecvGame has run. On success the server has built its world from the savegame; it fails when the stream cannot be opened, the header lacks mask 2 (short save) or the save version is outside 0x10013 to 0x1005a. ServerMainThread ignores the result, so the raw bytes are relayed to the clients either way. |  |
| Relaying |  | normal | Clients are being sent the raw savegame, each at its own offset in slots[n]. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Empty | cmd-8 |  | Filling | The server reserves memory for the announced size and marks every client's relay offset as not started (0xffffffff). | `total = size`<br>`received = 0`<br>`buffer = 1` | `m_alloc` | `srv_LoadBuf:93` |
| 1 | Filling | cmd-9 | `received + 0x80 >= total` | Complete | The last piece of the host's savegame arrived, so the server has the whole world. | `received += 0x80` |  | `srv_LoadBuf:113` |
| 2 | Filling | cmd-9 |  | Filling | One more piece of the host's savegame arrived and is appended. | `received += 0x80` |  | `srv_LoadBuf:110` |
| 3 | Filling | cmd-8 |  | Filling | A second size announcement restarts the upload with a new buffer. The old buffer is not freed. | `total = size`<br>`received = 0` | `m_alloc` | `srv_LoadBuf:93` |
| 4 | Complete | parse |  | Parsed | The server reads the savegame as a gzip stream and loads the world from it. A failed load is not reported to the caller (ServerMainThread:251). |  | `vfs_OpenStream` `srv_RecvGame` | `srv_RecvGame:7` |
| 5 | Filling | parse |  | Parsed | A shutdown request ended the receive loop early and the server parses the partial data anyway (ServerMainThread:206). |  | `srv_RecvGame` | `srv_RecvGame:7` |
| 6 | Empty | parse |  | Parsed | Nothing was uploaded, for example because no host exists. srv_RecvGame is still called and fails to open the stream. |  | `srv_RecvGame` | `srv_RecvGame:7` |
| 7 | Parsed | relay-pass | `clients_pending > 0` | Relaying | The first pass sends each waiting client the total size. |  |  | `ServerMainThread:262` |
| 8 | Relaying | relay-pass | `clients_pending > 0` | Relaying | Each waiting client gets its next 0x80 bytes. |  |  | `ServerMainThread:278` |
| 9 | Relaying | free |  | Empty | Every client has the savegame, so the raw copy is released. | `total = 0`<br>`received = 0`<br>`buffer = 0` | `m_FreeTracked` | `ServerMainThread:345` |
| 10 | Parsed | free |  | Empty | The relay was skipped because the clients load a saved network game from their own disk. | `total = 0`<br>`received = 0`<br>`buffer = 0` | `m_FreeTracked` | `ServerMainThread:345` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `cmd-8` | Command 8 from the host | The host announces the savegame size. |
| `cmd-9` | Command 9 from the host | The host sends 0x80 bytes. |
| `parse` | srv_RecvGame() | The receive loop ended. |
| `relay-pass` | Send loop pass | One pass over all slots with flag 4. |
| `free` | m_FreeTracked(buffer) | The send phase is over or was skipped. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `size` | input | int | 384 |  | Size announced by the host in command 8. |
| `clients_pending` | input | int | 1 | 0..8 | Slots that still have flag 4. |
| `total` | output | int | 0 |  | total_size: the savegame size the host announced. |
| `received` | output | int | 0 |  | received: savegame bytes that arrived from the host so far. |
| `buffer` | output | bool | 0 |  | buffer is not 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_LoadBuf` | C source | EXACT | SERVER `0x1000a570` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `srv_RecvGame` | C source | EXACT | SERVER `0x10014260` | [`loadsave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave.c) |

## Notes

- received is not reset by the free at ServerMainThread:350. Only total_size and buffer are written there. The model clears it for readability. The next command 8 sets it to 0.
- The failure paths of srv_RecvGame free g_recv_game_buffer (0x101de560), which is a different global from srv_DownloadState.buffer (0x101deac0 + 0x28) (srv_RecvGame:19).
- src/Develop/download_state.h defines the struct. Its users are server.c and loadsave.c. spiel.c includes the header and does not use the fields.
- Per packet detail of the upload is in server-save-upload and of the relay in server-save-relay (server slice).
