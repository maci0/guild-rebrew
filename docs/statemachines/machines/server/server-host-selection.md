# Host selection

Generated from [`data/server/server-host-selection.json`](../../data/server/server-host-selection.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [ServerMainThread phases](server-main-thread-phases.md)

Which connection is the host. Flag 0x400 is given to the connection accepted into slot index 0. If the host asks to leave during the lobby the server ends. After the lobby the first slot with 0x400 gets flag 8 and uploads the savegame.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-host-selection)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 7 | `slot flag 0x400, then 0x8` |

Reviewed: a second reader compared every transition with the code.

![Host selection](../../svg/server/server-host-selection.svg)

```mermaid
stateDiagram-v2
    state "No host slot" as s0
    state "Host in lobby" as s1
    state "Host uploads savegame" as s2
    state "Session ended by host" as s3
    state "Started without host" as s4
    [*] --> s0
    s0 --> s1: accept [slot_index == 0]
    s0 --> s0: accept
    s0 --> s0: hello
    s1 --> s1: hello
    s1 --> s3: leave
    s1 --> s2: lobby-end
    s0 --> s4: lobby-end
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No host slot |  | initial | Nobody sits in the first seat, so the session has no host (no slot has flag 0x400). |  |
| Host in lobby | `0x400` | normal | The client in the first seat is the host of the session. |  |
| Host uploads savegame | `0x400 \| 0x8` | normal | The host is the client that sends the world savegame to the server. |  |
| Session ended by host |  | final | Log "Terminating, serving host requested <<END OF SESSION>>". |  |
| Started without host |  | final | No connected player is marked as host, so nobody can upload a world. srv_CleanupSockets runs at ServerMainThread:171: it closes every client socket and the listen socket, calls WSACleanup, frees the entities and shuts down the allocator and the log. ServerMainThread then still sends the start commands (payload 2) into the slot buffers; their sockets are closed, and what follows was not traced further. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No host slot | accept | `slot_index == 0` | Host in lobby | The first seat is taken, so this client becomes the host. |  |  | `srv_AcceptConnections:63` |
| 1 | No host slot | accept |  | No host slot | A client in another seat joins as a normal player. |  |  | `srv_AcceptConnections:63` |
| 2 | No host slot | hello |  | No host slot | A normal player is told its connection id and that it is not the host. | `is_host_reply = 2` | `srv_PutConnSCommand` | `srv_LoadBuf:57` |
| 3 | Host in lobby | hello |  | Host in lobby | The host is told its connection id and that it is the host. | `is_host_reply = 1` | `srv_PutConnSCommand` | `srv_LoadBuf:57` |
| 4 | Host in lobby | leave |  | Session ended by host | The host left the lobby, so the server shuts the session down. |  |  | `ServerMainThread:136` |
| 5 | Host in lobby | lobby-end |  | Host uploads savegame | The lobby is over and the host is told to send the savegame. | `start_payload = 9` |  | `ServerMainThread:221` |
| 6 | No host slot | lobby-end |  | Started without host | No host exists when the lobby ends. Instead of asking anyone for a savegame the server tears down its sockets and its game state with srv_CleanupSockets. | `start_payload = 2` | `srv_CleanupSockets` `srv_PutConnSCommand` | `ServerMainThread:171` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `accept` | Connection accepted | A client connected and got a seat. |
| `hello` | Client sends command 3 | First packet while flag 0x2 is set. |
| `leave` | Slot gets flag 0x1000 | Lobby command 3. |
| `lobby-end` | Lobby complete | All players are present and ready. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_index` | input | int | 0 | 0..8 | Slot index of the accepted connection. |
| `is_host_reply` | output | int | 0 | 0 = no reply yet, 1 = host, 2 = not host | Dword at +0x18 of the command 3 reply. |
| `start_payload` | output | int | 0 | 0 = not sent, 2 = receiver, 9 = uploader | Byte 0x10 of command 4 sent to this slot. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_AcceptConnections` | C source | EXACT | SERVER `0x1000a080` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `srv_LoadBuf` | C source | EXACT | SERVER `0x1000a570` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- A leave request from a non host slot only closes that slot (ServerMainThread:145).
- The reply to command 3 carries the connection id at +0x14 and 1 for the host or 2 for other clients at +0x18 (srv_LoadBuf:54).
- SERVERDE writes the same two reply fields with an if and else instead of a conditional expression (srv_LoadBuf:45).
