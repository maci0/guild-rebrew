# Leave request handling

Generated from [`data/lobby/lb-leave-lobby.json`](../../data/lobby/lb-leave-lobby.json). Do not edit.

[Atlas](../../README.md) / [lobby](README.md) / [All systems of the game](../app/game-systems.md) / [Multiplayer lobby overview](lobby-overview.md) / [Server lobby request dispatch (command 0x5f)](lb-server-lobby-command-dispatch.md)

Server handler of lobby request 3 (lb_BroadcastStateChange). It marks the sender's slot for closing, tells every lobby member who left and whether it was the host, and leaves the actual disconnect to the lobby loop.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/lb-leave-lobby)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Leave request handling](../../svg/lobby/lb-leave-lobby.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Validate" as s1
    state "Refused" as s2
    state "Marked and announced" as s3
    state "Connection closed" as s4
    state "Session ended" as s5
    [*] --> s0
    s0 --> s1: request
    s1 --> s2: [in_game_or_leaving]
    s1 --> s3
    s2 --> s0: return
    s3 --> s4: loop [!is_host]
    s3 --> s5: loop [is_host]
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No leave request is being handled. |  |
| Validate |  | choice | The server checks that the sender is a joined lobby player. |  |
| Refused | `2` | normal | Only the sender is told. Nothing changes. |  |
| Marked and announced | `0x3000` | normal | The slot carries the leave mark (flags 0x1000 and 0x2000) and all lobby members have been told to remove this player from their list. |  |
| Connection closed |  | final | A guest's slot has been closed and is free for a new player. |  |
| Session ended |  | final | The host left. The server terminates and every client drops out of the lobby. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | request |  | Validate | A player wants to leave the lobby. |  |  | `lb_BroadcastStateChange:7` |
| 1 | Validate | automatic | `in_game_or_leaving` | Refused | The sender is in no state to make lobby requests: it has not joined yet or the game already runs. The server logs 'invalid client state' and answers with a refusal (packet type 2). | `reply = 2` |  | `lb_BroadcastStateChange:9` |
| 2 | Validate | automatic |  | Marked and announced | The leave is accepted. The broadcast names the leaver and says whether the host is gone (lb_BroadcastStateChange:15-30). | `host_left = is_host`<br>`reply = 1` | `srv_PutConnSCommand` | `lb_BroadcastStateChange:13` |
| 3 | Refused | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_BroadcastStateChange:11` |
| 4 | Marked and announced | loop | `!is_host` | Connection closed | The lobby loop closes the guest's connection. |  | `cm_ClosePlayerConnection` | `ServerMainThread:145` |
| 5 | Marked and announced | loop | `is_host` | Session ended | The lobby loop sees that the host asked to leave and ends the whole session. |  |  | `ServerMainThread:140` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | lobby request 3 | The player pressed 'leave' in the lobby. The client sends its id with lb_RequestLeaveLobby. |
| `loop` | lobby loop pass | The server's lobby loop looks at all slots. |
| `return` | handler returns | Back to the dispatcher. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_game_or_leaving` | input | bool | 0 |  | The sender's connection has flag 0x4000 (game running) or 0x2000 (not yet joined) set. Lobby requests are only valid from a joined player before the game starts. |
| `is_host` | input | bool | 0 |  | Sender flag 0x400. |
| `host_left` | output | bool | 0 |  | Value at +0x18 of the broadcast. Clients that see 1 know the session is over. |
| `reply` | output | int | 0 | 0 = nothing sent, 1 = update sent to the lobby, 2 = refusal sent to the sender | What the server sent in answer. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `lb_BroadcastStateChange` | C source | EXACT | SERVER `0x10014a50` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `lb_RequestLeaveLobby` | C source | RELOC | GOLDTL `0x004ce260` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- The function name lb_BroadcastStateChange is inherited. The declared signature has three parameters but the dispatcher calls it with two (lb_BroadcastStateChange:1 and lb_ExLobbyServerCommand:17).
- On the client, lb_ExLobbyClientCommand case 3 removes the entry and sets g_9baa08 when the host left (lb_ExLobbyClientCommand:27-35). Nothing reads g_9baa08: in GOLDTL the only instructions that name 0x9baa08 are the clear in lb_InitLobby (0x004ce138) and this store (0x004ce4e4). The scene state block at 0x9baa00 is also handed out by lb_GetSessionState (0x004ce1c0), whose one caller d2_RunNetLobbySetup (0x00592744) keeps it in tp_d3_SceneState (0x779ce4); the readers of that pointer (0x00592f0e, 0x00592f65, d2_RunPlayerEditorDialog 0x00593b31) use only +4. The host-left flag is therefore never acted on.
- Setting flag 0x2000 also makes any later lobby request from this slot fail the state test.
