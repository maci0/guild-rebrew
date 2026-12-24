# srv_LoadBuf packet routing

Generated from [`data/server/server-packet-dispatch.json`](../../data/server/server-packet-dispatch.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [Server connection slot flag word](server-connection-slot.md)

Routes each complete packet of a slot by the slot's flag bits. The bits are tested in a fixed order: hello expected, lobby mode, upload, needs savegame, awaits allocation, then the default arm that queues the command for the game.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-packet-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 13 | `slot flag word, packet type byte at conn + 0x18` |

Reviewed: a second reader compared every transition with the code.

![srv_LoadBuf packet routing](../../svg/server/server-packet-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting for packet" as s0
    state "Test flags" as s1
    state "Return -1" as s2
    [*] --> s0
    s0 --> s1: packet
    s1 --> s2: [f_hello && cmd == 3 && !put_ok]
    s1 --> s0: [f_hello && cmd == 3]
    s1 --> s0: [f_hello]
    s1 --> s2: [f_lobby && cmd == 0x5f && !lobby_ok]
    s1 --> s0: [f_lobby]
    s1 --> s0: [f_upload]
    s1 --> s2: [f_need_data && !put_ok]
    s1 --> s0: [f_need_data]
    s1 --> s2: [f_alloc && !queue_ok]
    s1 --> s0: [f_alloc]
    s1 --> s2: [!queue_ok]
    s1 --> s0
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for packet |  | initial | No complete packet of this client is waiting. |  |
| Test flags |  | choice | The client's current phase decides what its packet means. |  |
| Return -1 |  | final | A packet could not be answered or queued, and this ends the whole server. srv_LoadBuf returns -1 and the server thread ends. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for packet | packet |  | Test flags | A complete packet arrived and is classified. |  |  | `srv_LoadBuf:29` |
| 1 | Test flags | automatic | `f_hello && cmd == 3 && !put_ok` | Return -1 | The hello reply could not be queued. |  |  | `srv_LoadBuf:59` |
| 2 | Test flags | automatic | `f_hello && cmd == 3` | Waiting for packet | Type 3 is answered with the connection id and host marker. Flags 0x80 and 0x2 cleared, 0x200 set. | `route = 1`<br>`f_hello = 0`<br>`f_lobby = 1` | `srv_PutConnSCommand` | `srv_LoadBuf:33` |
| 3 | Test flags | automatic | `f_hello` | Waiting for packet | A first packet of another type gets no answer, but the client is still moved to the lobby: flags 0x80 and 0x2 cleared, 0x200 set. | `route = 1`<br>`f_hello = 0`<br>`f_lobby = 1` |  | `srv_LoadBuf:67` |
| 4 | Test flags | automatic | `f_lobby && cmd == 0x5f && !lobby_ok` | Return -1 | A lobby handler failed to queue its answer. |  |  | `srv_LoadBuf:73` |
| 5 | Test flags | automatic | `f_lobby` | Waiting for packet | Log "LOBBY mode". Only type 0x5f is passed to lb_ExLobbyServerCommand. Other types are dropped. Flag 0x80 cleared. | `route = 2` | `lb_ExLobbyServerCommand` | `srv_LoadBuf:70` |
| 6 | Test flags | automatic | `f_upload` | Waiting for packet | Type 8 starts the download, type 9 appends 0x80 bytes (server-save-upload). Flag 0x80 cleared. | `route = 3` | `m_alloc` | `srv_LoadBuf:84` |
| 7 | Test flags | automatic | `f_need_data && !put_ok` | Return -1 | The refusal could not be queued. |  |  | `srv_LoadBuf:124` |
| 8 | Test flags | automatic | `f_need_data` | Waiting for packet | Log "Unexpected Request from connection nr %i". A command of type 2 is sent back. Flag 0x80 cleared. | `route = 4` | `srv_PutConnSCommand` | `srv_LoadBuf:119` |
| 9 | Test flags | automatic | `f_alloc && !queue_ok` | Return -1 | The player creation command could not be queued because the buffer is full. |  |  | `srv_LoadBuf:135` |
| 10 | Test flags | automatic | `f_alloc` | Waiting for packet | Flags 0x80 and 0x10 cleared. | `route = 5`<br>`f_alloc = 0` | `srv_QueueCommandForProcessing` | `srv_LoadBuf:133` |
| 11 | Test flags | automatic | `!queue_ok` | Return -1 | The game command could not be queued because the buffer is full. |  |  | `srv_LoadBuf:142` |
| 12 | Test flags | automatic |  | Waiting for packet | The player's command is queued for the game and the next packet can come. Flag 0x80 is cleared. | `route = 6` | `srv_QueueCommandForProcessing` | `srv_LoadBuf:141` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `packet` | Complete packet | srv_ReceivePacketHeader set flag 0x80. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `f_hello` | input | bool | 0 |  | Slot flag 0x2: the client has not sent its hello yet. |
| `f_lobby` | input | bool | 0 |  | Slot flag 0x200: the client is in the lobby. |
| `f_upload` | input | bool | 0 |  | Slot flag 0x8: the client is the host and uploads the savegame. |
| `f_need_data` | input | bool | 0 |  | Slot flag 0x4: the client still waits for the savegame. |
| `f_alloc` | input | bool | 0 |  | Slot flag 0x10: the client must still create its player character. |
| `cmd` | input | int | 32 | 0..255 | Packet type byte. |
| `put_ok` | input | bool | 1 |  | srv_PutConnSCommand did not return -1. |
| `queue_ok` | input | bool | 1 |  | srv_QueueCommandForProcessing returned 0. |
| `lobby_ok` | input | bool | 1 |  | lb_ExLobbyServerCommand did not return -1. |
| `route` | output | int | 0 | 0 = none, 1 = hello, 2 = lobby, 3 = upload, 4 = unexpected request, 5 = allocation command, 6 = game command | Arm taken for the last packet. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_LoadBuf` | C source | EXACT | SERVER `0x1000a570` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- The inner loop repeats while flag 1 of the slot is set and stops when srv_ReceivePacketHeader leaves flag 0x80 clear.
- The reply packet on the unexpected request arm is a local buffer of which only byte 0 is written (srv_LoadBuf:123).
- SERVERDE indexes the slot table by slot number instead of walking a pointer (srv_LoadBuf:14).
