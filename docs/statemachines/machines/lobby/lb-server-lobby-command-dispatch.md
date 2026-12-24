# Server lobby request dispatch (command 0x5f)

Generated from [`data/lobby/lb-server-lobby-command-dispatch.json`](../../data/lobby/lb-server-lobby-command-dispatch.json). Do not edit.

[Atlas](../../README.md) / [lobby](README.md) / [All systems of the game](../app/game-systems.md) / [Multiplayer lobby overview](lobby-overview.md)

While a connection is in the lobby, the server passes every packet of type 0x5f to lb_ExLobbyServerCommand. The dword at +0x10 selects one of seven lobby requests: player list, ready status, join, leave, record change, entry query and chat.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/lb-server-lobby-command-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 9 | 16 | `*(int*) (msg + 0x10)` |

Reviewed: a second reader compared every transition with the code.

![Server lobby request dispatch (command 0x5f)](../../svg/lobby/lb-server-lobby-command-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "0 player list" as s1
    state "1 ready status" as s2
    state "2 player has joined" as s3
    state "3 leave lobby" as s4
    state "4 player record" as s5
    state "5 entity sync" as s6
    state "6 chat or routed message" as s7
    state "Unknown sub command" as s8
    [*] --> s0
    s0 --> s1: request [sub == 0]
    s1 --> s0: return
    s0 --> s2: request [sub == 1]
    s2 --> s0: return
    s0 --> s3: request [sub == 2]
    s3 --> s0: return
    s0 --> s4: request [sub == 3]
    s4 --> s0: return
    s0 --> s5: request [sub == 4]
    s5 --> s0: return
    s0 --> s6: request [sub == 5]
    s6 --> s0: return
    s0 --> s7: request [sub == 6]
    s7 --> s0: return
    s0 --> s8: request [sub ＞ 6]
    s8 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The server is waiting for the next lobby request from this player. |  |
| 0 player list | `0` | normal | A client asks who is in the lobby. The server answers that client alone with the ids of all connected lobby players (lb_ExPlayerlist:15-25). A sender that has not joined or is in the game gets a refusal. |  |
| 1 ready status | `1` | normal | A player ticks or clears its 'ready' box. | [Ready request handling](lb-player-ready-status.md) |
| 2 player has joined | `2` | normal | A newly connected player enters the lobby with its name and chosen colour slot. | [Join request handling](lb-player-has-joined.md) |
| 3 leave lobby | `3` | normal | A player leaves the lobby. If it is the host, the session ends for everybody. | [Leave request handling](lb-leave-lobby.md) |
| 4 player record | `4` | normal | A player changes its own lobby entry, for example its colour slot or name. | [Player record change handling](lb-player-record-broadcast.md) |
| 5 entity sync | `5` | normal | A client asks for the current lobby entry of one player. | [Lobby entry query](lb-entity-sync.md) |
| 6 chat or routed message | `6` | normal | A player sends a chat line, either to everybody or as a whisper to one player. | [Lobby chat routing](lb-route-command.md) |
| Unknown sub command |  | normal | The request type is not one of the seven the server knows. It is ignored and the handler reports 1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | request | `sub == 0` | 0 player list | A client asks who is in the lobby. The server answers that client alone with the ids of all connected lobby players (lb_ExPlayerlist:15-25). A sender that has not joined or is in the game gets a refusal. |  |  | `lb_ExLobbyServerCommand:11` |
| 1 | 0 player list | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExLobbyServerCommand:11` |
| 2 | Idle | request | `sub == 1` | 1 ready status | A player ticks or clears its 'ready' box. |  |  | `lb_ExLobbyServerCommand:13` |
| 3 | 1 ready status | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExLobbyServerCommand:13` |
| 4 | Idle | request | `sub == 2` | 2 player has joined | A newly connected player enters the lobby with its name and chosen colour slot. |  |  | `lb_ExLobbyServerCommand:15` |
| 5 | 2 player has joined | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExLobbyServerCommand:15` |
| 6 | Idle | request | `sub == 3` | 3 leave lobby | A player leaves the lobby. If it is the host, the session ends for everybody. |  |  | `lb_ExLobbyServerCommand:17` |
| 7 | 3 leave lobby | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExLobbyServerCommand:17` |
| 8 | Idle | request | `sub == 4` | 4 player record | A player changes its own lobby entry, for example its colour slot or name. |  |  | `lb_ExLobbyServerCommand:19` |
| 9 | 4 player record | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExLobbyServerCommand:19` |
| 10 | Idle | request | `sub == 5` | 5 entity sync | A client asks for the current lobby entry of one player. |  |  | `lb_ExLobbyServerCommand:21` |
| 11 | 5 entity sync | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExLobbyServerCommand:21` |
| 12 | Idle | request | `sub == 6` | 6 chat or routed message | A player sends a chat line, either to everybody or as a whisper to one player. |  |  | `lb_ExLobbyServerCommand:23` |
| 13 | 6 chat or routed message | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExLobbyServerCommand:23` |
| 14 | Idle | request | `sub > 6` | Unknown sub command | A lobby packet with an unknown request type, from a newer or broken client. |  |  | `lb_ExLobbyServerCommand:25` |
| 15 | Unknown sub command | return |  | Idle | The server is done with this lobby request and returns to reading the player's socket. |  |  | `lb_ExLobbyServerCommand:25` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | 0x5f packet from a lobby connection | srv_LoadBuf calls the dispatcher for a connection with flag 0x200 (srv_LoadBuf:73). |
| `return` | handler returns | The handler has sent its answers. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sub` | input | int | 0 | 0..255 | Request type, the dword at packet offset 0x10. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `lb_ExLobbyServerCommand` | C source | EXACT | SERVER `0x10014db0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `lb_ExPlayerlist` | C source | EXACT | SERVER `0x100145e0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `srv_LoadBuf` | C source | EXACT | SERVER `0x1000a570` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Sub-machines

- [Join request handling](lb-player-has-joined.md): Server handler of lobby request 2. A connection that is in lobby mode but not yet joined sends its player record. The server refuses it when the lobby is full, moves it to a free colour slot when the wanted one is taken, stores the record and announces the new player.
- [Leave request handling](lb-leave-lobby.md): Server handler of lobby request 3 (lb_BroadcastStateChange). It marks the sender's slot for closing, tells every lobby member who left and whether it was the host, and leaves the actual disconnect to the lobby loop.
- [Lobby chat routing](lb-route-command.md): Server handler of lobby request 6 (cm_RouteCommand). A message with a target id is delivered to that player and echoed to the sender. A message without target goes to every lobby member. Clients append it to the chat log.
- [Lobby entry query](lb-entity-sync.md): Server handler of lobby request 5. The sender names a player id and gets that player's stored lobby record back. Only the sender receives the answer.
- [Player record change handling](lb-player-record-broadcast.md): Server handler of lobby request 4. A joined player sends a new version of its own lobby record. If the new colour slot belongs to another player, the sender keeps its old slot. The ready mark is kept, and every lobby member receives the result.
- [Ready request handling](lb-player-ready-status.md): Server handler of lobby request 1. It accepts a ready value of 0 or 1 from a joined player for its own id, stores it in the player's lobby record and the slot's flag 0x800, and tells every lobby member.

## Notes

- The caller only dispatches when the connection has flag 0x200 and the packet type is 0x5f (srv_LoadBuf:70-73). A return of -1 means a send failed and ends srv_LoadBuf with -1.
- Every request is logged as 'lb_ExLobbyServerCommand: <n>' (lb_ExLobbyServerCommand:5-8, not in SERVERDE).
- Clients receive the answers as command 0x5f and apply them in lb_ExLobbyClientCommand, see lb-client-lobby-update-dispatch.
- During the game the server's command table maps 0x5f to a no-op, so lobby requests have no effect after the start.
