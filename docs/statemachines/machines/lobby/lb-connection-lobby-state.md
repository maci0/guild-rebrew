# Connection slot: from connect to game start

Generated from [`data/lobby/lb-connection-lobby-state.json`](../../data/lobby/lb-connection-lobby-state.json). Do not edit.

[Atlas](../../README.md) / [lobby](README.md) / [All systems of the game](../app/game-systems.md) / [Multiplayer lobby overview](lobby-overview.md)

Each of the server's 8 connection slots carries a flag word that records how far a player has come: connected, introduced, in the lobby, joined, ready, in the game, or leaving. The lobby loop starts the game when the configured number of players is connected and all of them are ready.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/lb-connection-lobby-state)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 8 | 17 | `srv_ConnectionSlots[i] (flag word at offset 0, stride 0x264264)` |

Reviewed: a second reader compared every transition with the code.

![Connection slot: from connect to game start](../../svg/lobby/lb-connection-lobby-state.svg)

```mermaid
stateDiagram-v2
    state "Free slot" as s0
    state "Connected, not introduced" as s1
    state "In lobby, not yet joined" as s2
    state "Joined, not ready" as s3
    state "Joined and ready" as s4
    state "Leave requested" as s5
    state "In game" as s6
    state "Session ended by host" as s7
    [*] --> s0
    s0 --> s1: accept
    s1 --> s2: hello
    s2 --> s3: join [!lobby_full]
    s2 --> s0: join [lobby_full]
    s3 --> s4: ready [want_ready]
    s3 --> s3: ready [!want_ready]
    s4 --> s3: ready [!want_ready]
    s4 --> s4: ready [want_ready]
    s3 --> s5: leave
    s4 --> s5: leave
    s5 --> s0: loop [!is_host]
    s5 --> s7: loop [is_host]
    s4 --> s6: loop [all_ready]
    s1 --> s0: drop
    s2 --> s0: drop
    s3 --> s0: drop
    s4 --> s0: drop
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free slot | `0` | initial | No player uses this slot. It can take the next incoming connection. |  |
| Connected, not introduced | `0x2103` | normal | A player has connected. The server waits for the client's first packet before it treats the connection as a lobby member. Flags: 0x1 active, 0x2 awaiting hello, 0x2000 not yet joined; the meaning of 0x100 is unknown. The first slot also gets 0x400, host. |  |
| In lobby, not yet joined | `0x200 \| 0x2000` | normal | The connection is introduced and now speaks the lobby protocol, but the player has not sent its name and colour yet, so other players do not see it. |  |
| Joined, not ready | `0x200` | normal | The player appears in everybody's lobby list and can change its entry, chat and set ready. |  |
| Joined and ready | `0x200 \| 0x800` | normal | The player has ticked 'ready'. The game starts when all players are in this state. |  |
| Leave requested | `0x1000 \| 0x2000` | normal | The player has said goodbye. The lobby loop will close the slot on its next pass. |  |
| In game | `0x4004` | normal | The game has started. The slot leaves the lobby protocol and its packets are game commands from now on. The meaning of flag 0x4 is unknown. |  |
| Session ended by host |  | final | The host left the lobby, so the server shuts the session down for all players. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free slot | accept |  | Connected, not introduced | A player's game connects. The server gives it the first free slot and a new id. The connection that takes slot 0 gets flag 0x400 and is the host (srv_AcceptConnections:62-64); at the start of a session that is the first player to connect. |  |  | `srv_AcceptConnections:59` |
| 1 | Connected, not introduced | hello |  | In lobby, not yet joined | The client's first packet arrives. For a type 3 packet the server answers with the connection id and whether this client is host (1) or guest (2) (srv_LoadBuf:43-61). Whatever the packet type, the slot then switches to lobby mode: 0x2 and 0x80 cleared, 0x200 set. |  | `srv_PutConnSCommand` | `srv_LoadBuf:67` |
| 2 | In lobby, not yet joined | join | `!lobby_full` | Joined, not ready | The player's record is stored and announced to everybody in the lobby. The player is now visible. |  | `lb_ExPlayerHasJoined` | `lb_ExPlayerHasJoined:132` |
| 3 | In lobby, not yet joined | join | `lobby_full` | Free slot | The lobby already holds the configured number of players. The newcomer is told 'Game is full' and disconnected. |  | `cm_ClosePlayerConnection` | `lb_ExPlayerHasJoined:43` |
| 4 | Joined, not ready | ready | `want_ready` | Joined and ready | The player ticks 'ready'. Everybody in the lobby sees the mark. |  |  | `lb_ExPlayerReadyStatus:26` |
| 5 | Joined, not ready | ready | `!want_ready` | Joined, not ready | The player confirms 'not ready'. Nothing changes but the lobby is told again. |  |  | `lb_ExPlayerReadyStatus:29` |
| 6 | Joined and ready | ready | `!want_ready` | Joined, not ready | The player takes its 'ready' back, for example to change a setting. |  |  | `lb_ExPlayerReadyStatus:29` |
| 7 | Joined and ready | ready | `want_ready` | Joined and ready | The player repeats 'ready'. The lobby is told again. |  |  | `lb_ExPlayerReadyStatus:26` |
| 8 | Joined, not ready | leave |  | Leave requested | The player leaves. The others are told, and whether the leaver was the host. |  |  | `lb_BroadcastStateChange:13` |
| 9 | Joined and ready | leave |  | Leave requested | A ready player leaves. The others are told. |  |  | `lb_BroadcastStateChange:13` |
| 10 | Leave requested | loop | `!is_host` | Free slot | The lobby loop finds the leave mark on a guest and closes its connection. The slot is free again. |  | `cm_ClosePlayerConnection` | `ServerMainThread:145` |
| 11 | Leave requested | loop | `is_host` | Session ended by host | The lobby loop finds the leave mark on the host. The server logs 'Terminating, serving host requested <<END OF SESSION>>' and shuts down. | `session_over = 1` |  | `ServerMainThread:140` |
| 12 | Joined and ready | loop | `all_ready` | In game | All seats are taken and everybody is ready. The server logs 'SERVER>>>> ALL PLAYER ARE READY', leaves the lobby loop and moves every active slot into the game. |  |  | `ServerMainThread:156` |
| 13 | Connected, not introduced | drop |  | Free slot | The connection breaks before the client introduced itself. |  |  | `cm_ClosePlayerConnection:1` |
| 14 | In lobby, not yet joined | drop |  | Free slot | The connection breaks before the player joined. |  |  | `cm_ClosePlayerConnection:1` |
| 15 | Joined, not ready | drop |  | Free slot | The connection breaks. The slot is cleared without a leave message from this function. |  |  | `cm_ClosePlayerConnection:1` |
| 16 | Joined and ready | drop |  | Free slot | The connection of a ready player breaks. The slot is cleared. |  |  | `cm_ClosePlayerConnection:1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `accept` | TCP connection accepted | A player's game connects to the server's listen socket. |
| `hello` | first packet received | The first complete packet from the client while flag 0x2 is set. A type 3 packet (the command queue introducing itself) also gets an answer. |
| `join` | lobby request 2 | The client sends its player record to enter the lobby. |
| `ready` | lobby request 1 | The player toggles its ready box. |
| `leave` | lobby request 3 | The player leaves the lobby. |
| `loop` | lobby loop pass | One pass of the server's lobby loop, about every SRV_LOOP_SLEEP_MS. |
| `drop` | connection closed | The socket fails or the server closes the slot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_host` | input | bool | 0 |  | Flag 0x400: this is the first connection, the player who hosts. |
| `want_ready` | input | bool | 1 |  | The ready value in a ready request (0 or 1). |
| `lobby_full` | input | bool | 0 |  | The number of joined lobby players has reached srv_MaxPlayers when the join request arrives. |
| `all_ready` | input | bool | 0 |  | Connected slots equal srv_MaxPlayers and every connected slot has flag 0x800. |
| `session_over` | output | bool | 0 |  | The server ends the whole session. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `srv_AcceptConnections` | C source | EXACT | SERVER `0x1000a080` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `srv_LoadBuf` | C source | EXACT | SERVER `0x1000a570` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `lb_ExPlayerHasJoined` | C source | EXACT | SERVER `0x100147b0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `lb_ExPlayerReadyStatus` | C source | EXACT | SERVER `0x100146c0` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `lb_BroadcastStateChange` | C source | EXACT | SERVER `0x10014a50` | [`lobbycommands.c`](../../../../src/Develop/DieGildeAddOn/command/lobbycommands.c) |
| `cm_ClosePlayerConnection` | C source | EXACT | SERVER `0x1000a2e0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- Other flag bits in the same word are transport state and are not modelled: 0x80 packet ready, 0x20 and 0x40 set by system messages 1 and 0xe during the game.
- The start condition reads the slot count, not the joined count: connected_players counts every slot whose flag word is nonzero (ServerMainThread:76-82), and each of them must have 0x800 (ServerMainThread:87-99). A connection that has not joined therefore blocks the start.
- While waiting, the server broadcasts its announce packet every 3000 ms with the current player count (ServerMainThread:107-111).
- The start transition sets (flags & ~0x200) | 0x4004 on every slot with mask 1, including one that never set ready, although the condition before it excludes that case.
- The server tells nobody when a connection drops without a leave request. cm_ClosePlayerConnection (cm_ClosePlayerConnection:1, SERVER 0x1000a2e0, EXACT) shuts the socket, clears the flag word, the id and 87 bytes of the slot and logs Connection dropped.; it sends nothing despite its comment. Its drop callers srv_ReceivePacketHeader (0x1000a340, EXACT, srv_ReceivePacketHeader:26,35,59,68) and srv_SendPlayerData (0x1000a490, EXACT, srv_SendPlayerData:21,29) only log the timeout or Winsock error first. The cleared slot drops out of the player count of the next announce packet and of the start condition. Whether the remaining clients detect the loss by other means is not traced here.
- The code after the lobby loop (map transfer and game loop) belongs to the server slice.
