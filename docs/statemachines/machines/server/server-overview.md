# Game server overview

Generated from [`data/server/server-overview.json`](../../data/server/server-overview.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md)

The game server as it runs in its own thread: the start and stop of the thread, its phases and the state of each client connection.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 4 | 6 |  |

![Game server overview](../../svg/server/server-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Server thread sleeping" as s0
    state "Server connection slot flag word" as s1
    state "Server thread lifecycle" as s2
    state "ServerMainThread phases" as s3
    [*] --> s0
    s0 --> s1: to-server-connection-slot
    s1 --> s0: done
    s0 --> s2: to-server-thread-lifecycle
    s2 --> s0: done
    s0 --> s3: to-server-main-thread-phases
    s3 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Server thread sleeping |  | initial | The server thread waits for the next pass of its loop. |  |
| Server connection slot flag word |  | normal | Life of one client connection slot on the server, expressed by the flag dword at the start of the slot. The server thread and the lobby and system message handlers set and clear the bits. Each phase of ServerMainThread waits on one of them. | [Server connection slot flag word](server-connection-slot.md) |
| Server thread lifecycle |  | normal | Creation and shutdown of the server thread in server.dll. Init starts ServerMainThread and keeps the handle. Exit raises srv_ShutdownRequested, waits until the thread clears it, then terminates the thread and closes the handle. | [Server thread lifecycle (Init, Exit)](server-thread-lifecycle.md) |
| ServerMainThread phases |  | normal | The phases of the dedicated server thread: read configuration, open the listen socket, run the lobby, pick the host, receive the host's savegame, relay it to every connected client, the host included, wait for player allocation, then run the game loop. | [ServerMainThread phases](server-main-thread-phases.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Server thread sleeping | to-server-connection-slot |  | Server connection slot flag word | A client connects, sends data or leaves. |  |  |  |
| 1 | Server connection slot flag word | done |  | Server thread sleeping | Server connection slot flag word has finished its step and control returns to the caller. |  |  |  |
| 2 | Server thread sleeping | to-server-thread-lifecycle |  | Server thread lifecycle | The client loads or unloads the server. |  |  |  |
| 3 | Server thread lifecycle | done |  | Server thread sleeping | Server thread lifecycle has finished its step and control returns to the caller. |  |  |  |
| 4 | Server thread sleeping | to-server-main-thread-phases |  | ServerMainThread phases | The server thread runs. |  |  |  |
| 5 | ServerMainThread phases | done |  | Server thread sleeping | ServerMainThread phases has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-server-connection-slot` | Server connection slot flag word | A client connects, sends data or leaves: Server connection slot flag word. |
| `to-server-thread-lifecycle` | Server thread lifecycle | The client loads or unloads the server: Server thread lifecycle (Init, Exit). |
| `to-server-main-thread-phases` | ServerMainThread phases | The server thread runs: ServerMainThread phases. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_AcceptConnections` | C source | EXACT | SERVER `0x1000a080` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `Init` | C source | EXACT | SERVER `0x10009320` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Sub-machines

- [Server connection slot flag word](server-connection-slot.md): Life of one client connection slot on the server, expressed by the flag dword at the start of the slot. The server thread and the lobby and system message handlers set and clear the bits. Each phase of ServerMainThread waits on one of them.
- [Server thread lifecycle (Init, Exit)](server-thread-lifecycle.md): Creation and shutdown of the server thread in server.dll. Init starts ServerMainThread and keeps the handle. Exit raises srv_ShutdownRequested, waits until the thread clears it, then terminates the thread and closes the handle.
- [ServerMainThread phases](server-main-thread-phases.md): The phases of the dedicated server thread: read configuration, open the listen socket, run the lobby, pick the host, receive the host's savegame, relay it to every connected client, the host included, wait for player allocation, then run the game loop. Each phase is a polling loop that ends when its slot flag condition holds.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
