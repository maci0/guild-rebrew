# Ready and game start protocol

Generated from [`data/lobby/lb-ready-protocol.json`](../../data/lobby/lb-ready-protocol.json). Do not edit.

[Atlas](../../README.md) / [lobby](README.md) / [All systems of the game](../app/game-systems.md) / [Multiplayer lobby overview](lobby-overview.md)

How a click on 'ready' travels: the client sends lobby request 1 with its id, the server validates and stores it and broadcasts the change, every client updates the player's row, and the server's lobby loop starts the game once all seats are taken and all players are ready.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/lb-ready-protocol)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 2 (Feature) | 5 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Ready and game start protocol](../../svg/lobby/lb-ready-protocol.svg)

```mermaid
stateDiagram-v2
    state "Lobby shows current marks" as s0
    state "Request sent" as s1
    state "Server stored and broadcast" as s2
    state "Server refused" as s3
    state "Game starts" as s4
    [*] --> s0
    s0 --> s1: click
    s1 --> s2: server-recv [valid]
    s1 --> s3: server-recv [!valid]
    s3 --> s0: client-recv
    s2 --> s0: client-recv
    s0 --> s4: loop [all_ready]
    s0 --> s0: loop [!all_ready]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Lobby shows current marks |  | initial | All players see the same ready marks. Nothing is under way. |  |
| Request sent |  | normal | The client has queued request 1 with its id and the wanted value. Its own screen has not changed yet, the change only shows when the server's broadcast returns. |  |
| Server stored and broadcast |  | normal | The server holds the new mark (flag 0x800) and has sent the update to every lobby member. |  |
| Server refused |  | normal | The server answered with a refusal. The request ends as failed and no screen changes. |  |
| Game starts |  | final | The server leaves the lobby loop and moves all connections into the game. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Lobby shows current marks | click |  | Request sent | The player toggles ready. The client sends command 0x5f, request 1. |  | `cm_EnqueueClientPacket` | `lb_RequestToggleReady:12` |
| 1 | Request sent | server-recv | `valid` | Server stored and broadcast | The server accepts and tells everybody. |  |  | `lb_ExPlayerReadyStatus:24` |
| 2 | Request sent | server-recv | `!valid` | Server refused | The server rejects the request (wrong state, foreign id or bad value) and tells only the sender. |  |  | `lb_ExPlayerReadyStatus:9` |
| 3 | Server refused | client-recv |  | Lobby shows current marks | The refusal arrives as packet type 2. The reject handler leaves the request failed. |  |  | `cm_RejectCommand:3` |
| 4 | Server stored and broadcast | client-recv |  | Lobby shows current marks | Each client writes the new mark into the player's row and redraws the lobby. | `shown_ready = !shown_ready` |  | `lb_ExLobbyClientCommand:18` |
| 5 | Lobby shows current marks | loop | `all_ready` | Game starts | Every seat is taken and every player is ready, so the server starts the game. |  |  | `ServerMainThread:156` |
| 6 | Lobby shows current marks | loop | `!all_ready` | Lobby shows current marks | Somebody is missing or not ready. The lobby stays open and the server keeps announcing itself. |  |  | `ServerMainThread:92` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `click` | player toggles ready | The local player ticks or clears its ready box. |
| `server-recv` | server receives request 1 | The packet reaches the server's lobby receive path. |
| `client-recv` | clients execute the 0x5f broadcast | The broadcast comes back through the command queue. |
| `loop` | server lobby loop pass | The server checks whether the game can start. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `valid` | input | bool | 1 |  | The server accepts the request: joined sender, own id, value 0 or 1. |
| `all_ready` | input | bool | 0 |  | Connected slots equal srv_MaxPlayers and every one of them is ready. |
| `shown_ready` | output | bool | 0 |  | What the lobby screens show for this player. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `lb_RequestToggleReady` | C source | RELOC | GOLDTL `0x004ce210` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `lb_ExPlayerReadyStatus` | C source | EXACT | SERVER `0x100146c0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `lb_ExLobbyClientCommand` | C source | RELOC | GOLDTL `0x004ce430` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `cm_RejectCommand` | C source | EXACT | GOLDTL `0x004c75f0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- The lobby screen d2_RunNetLobbySetup (GOLDTL 0x005926f0, native read at 0x00592c62-0x00592d1b) calls lb_RequestToggleReady in two places and waits for each request with cm_GetCommandStatus and cm_StepCommandQueue. The control whose id is at 0x6a9b90 sends the opposite of the local ready field (0x00592c7b, d2_RunNetLobbySetup:205), copies the field into the control and closes the dialog when lb_AreAllPlayersReady returns true. The control at 0x6a9b94 first sends not ready when the player is ready (0x00592cf5, d2_RunNetLobbySetup:216) and then opens the player editor (d2_RunNetLobbySetup:222).
- The simulator toggles shown_ready on each accepted round trip. The real value is the one carried in the packet.
- The reject handler cited for the refusal is the client build of cm_RejectCommand in command.c.
