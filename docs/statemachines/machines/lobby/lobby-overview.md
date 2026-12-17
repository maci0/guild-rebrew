# Multiplayer lobby overview

Generated from [`data/lobby/lobby-overview.json`](../../data/lobby/lobby-overview.json). Do not edit.

[Atlas](../../README.md) / [lobby](README.md) / [All systems of the game](../app/game-systems.md)

The time between joining a network session and the start of the game: lobby requests, player states, chat and the ready protocol.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/lobby-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 6 | 10 |  |

![Multiplayer lobby overview](../../svg/lobby/lobby-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Lobby waiting" as s0
    state "Client function at the" as s1
    state "Client lobby update dispatch" as s2
    state "Connection slot∶ from connect to game" as s3
    state "Ready and game start protocol" as s4
    state "Server lobby request dispatch" as s5
    [*] --> s0
    s0 --> s1: to-lb-client-hatred-reply-check
    s1 --> s0: done
    s0 --> s2: to-lb-client-lobby-update-dispatch
    s2 --> s0: done
    s0 --> s3: to-lb-connection-lobby-state
    s3 --> s0: done
    s0 --> s4: to-lb-ready-protocol
    s4 --> s0: done
    s0 --> s5: to-lb-server-lobby-command-dispatch
    s5 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Lobby waiting |  | initial | The players of the session are listed and nobody has changed anything. |  |
| Client function at the |  | normal | The client builds contain a function that the source lists under the name lb_ExPlayerRecordBroadcast but that has nothing to do with the lobby. | [Client function at the lb_ExPlayerRecordBroadcast address](lb-client-hatred-reply-check.md) |
| Client lobby update dispatch |  | normal | Client handler of command 0x5f. Every answer or broadcast of the server's lobby handlers arrives here. The request number at +0x10 selects how the local player list or chat log is updated, and the lobby screen is marked for redraw. | [Client lobby update dispatch (command 0x5f)](lb-client-lobby-update-dispatch.md) |
| Connection slot: from connect to game |  | normal | Each of the server's 8 connection slots carries a flag word that records how far a player has come: connected, introduced, in the lobby, joined, ready, in the game, or leaving. | [Connection slot: from connect to game start](lb-connection-lobby-state.md) |
| Ready and game start protocol |  | normal | How a click on 'ready' travels: the client sends lobby request 1 with its id, the server validates and stores it and broadcasts the change, every client updates the player's row, and the server's lobby loop starts the game once all seats are taken and all players are ready. | [Ready and game start protocol](lb-ready-protocol.md) |
| Server lobby request dispatch |  | normal | While a connection is in the lobby, the server passes every packet of type 0x5f to lb_ExLobbyServerCommand. The dword at +0x10 selects one of seven lobby requests: player list, ready status, join, leave, record change, entry query and chat. | [Server lobby request dispatch (command 0x5f)](lb-server-lobby-command-dispatch.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Lobby waiting | to-lb-client-hatred-reply-check |  | Client function at the | Client code calls the function at this address. |  |  |  |
| 1 | Client function at the | done |  | Lobby waiting | Client function at the has finished its step and control returns to the caller. |  |  |  |
| 2 | Lobby waiting | to-lb-client-lobby-update-dispatch |  | Client lobby update dispatch | An answer of the server reaches the client. |  |  |  |
| 3 | Client lobby update dispatch | done |  | Lobby waiting | Client lobby update dispatch has finished its step and control returns to the caller. |  |  |  |
| 4 | Lobby waiting | to-lb-connection-lobby-state |  | Connection slot: from connect to game | A player connects, joins or leaves. |  |  |  |
| 5 | Connection slot: from connect to game | done |  | Lobby waiting | Connection slot: from connect to game has finished its step and control returns to the caller. |  |  |  |
| 6 | Lobby waiting | to-lb-ready-protocol |  | Ready and game start protocol | A player clicks ready. |  |  |  |
| 7 | Ready and game start protocol | done |  | Lobby waiting | Ready and game start protocol has finished its step and control returns to the caller. |  |  |  |
| 8 | Lobby waiting | to-lb-server-lobby-command-dispatch |  | Server lobby request dispatch | A lobby request from a client reaches the server. |  |  |  |
| 9 | Server lobby request dispatch | done |  | Lobby waiting | Server lobby request dispatch has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-lb-client-hatred-reply-check` | Client function at the | Client code calls the function at this address: Client function at the lb_ExPlayerRecordBroadcast address. |
| `to-lb-client-lobby-update-dispatch` | Client lobby update dispatch | An answer of the server reaches the client: Client lobby update dispatch (command 0x5f). |
| `to-lb-connection-lobby-state` | Connection slot: from connect to game | A player connects, joins or leaves: Connection slot: from connect to game start. |
| `to-lb-ready-protocol` | Ready and game start protocol | A player clicks ready: Ready and game start protocol. |
| `to-lb-server-lobby-command-dispatch` | Server lobby request dispatch | A lobby request from a client reaches the server: Server lobby request dispatch (command 0x5f). |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `lb_ExPlayerRecordBroadcast` | C source | RELOC | GOLD `0x004f6f10` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `d3_ApplyLobbySceneUpdate` | C source | RELOC | GOLDTL `0x004ce430` | [`d3_ApplyLobbySceneUpdate.c`](../../../../src/Develop/Units/d3/d3_ApplyLobbySceneUpdate.c) |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `lb_RequestToggleReady` | C source | RELOC | GOLDTL `0x004ce210` | [`lb_RequestToggleReady.c`](../../../../src/Develop/DieGildeAddOn/command/lb_RequestToggleReady.c) |
| `lb_ExLobbyServerCommand` | C source | EXACT | SERVER `0x10014db0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |

## Sub-machines

- [Client function at the lb_ExPlayerRecordBroadcast address](lb-client-hatred-reply-check.md): The client builds contain a function that the source lists under the name lb_ExPlayerRecordBroadcast but that has nothing to do with the lobby. It looks at a mode from 1 to 4 and at two characters, may open the 'inciting hatred' dialog, and returns a result code. Its game role is not established.
- [Client lobby update dispatch (command 0x5f)](lb-client-lobby-update-dispatch.md): Client handler of command 0x5f. Every answer or broadcast of the server's lobby handlers arrives here. The request number at +0x10 selects how the local player list or chat log is updated, and the lobby screen is marked for redraw.
- [Connection slot: from connect to game start](lb-connection-lobby-state.md): Each of the server's 8 connection slots carries a flag word that records how far a player has come: connected, introduced, in the lobby, joined, ready, in the game, or leaving. The lobby loop starts the game when the configured number of players is connected and all of them are ready.
- [Ready and game start protocol](lb-ready-protocol.md): How a click on 'ready' travels: the client sends lobby request 1 with its id, the server validates and stores it and broadcasts the change, every client updates the player's row, and the server's lobby loop starts the game once all seats are taken and all players are ready.
- [Server lobby request dispatch (command 0x5f)](lb-server-lobby-command-dispatch.md): While a connection is in the lobby, the server passes every packet of type 0x5f to lb_ExLobbyServerCommand. The dword at +0x10 selects one of seven lobby requests: player list, ready status, join, leave, record change, entry query and chat.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
