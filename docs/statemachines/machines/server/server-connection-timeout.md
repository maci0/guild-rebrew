# Server connection idle deadline

Generated from [`data/server/server-connection-timeout.json`](../../data/server/server-connection-timeout.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [Server connection slot flag word](server-connection-slot.md)

Each slot holds a tick deadline 300000 ms (0x493e0) in the future. Received body data and sent data move it forward. When a recv or send returns 0 after the deadline, the connection is closed. The sockets are non blocking, so a client that is merely idle gets WSAEWOULDBLOCK and is never closed here; recv returns 0 only after the client closed its side.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-connection-timeout)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 7 | `*(unsigned int*)(conn + 0x150)` |

Reviewed: a second reader compared every transition with the code.

![Server connection idle deadline](../../svg/server/server-connection-timeout.svg)

```mermaid
stateDiagram-v2
    state "Slot free" as s0
    state "Deadline armed" as s1
    state "Timed out" as s2
    [*] --> s0
    s0 --> s1: accept
    s1 --> s1: recv-data
    s1 --> s1: send-data
    s1 --> s2: recv-zero [deadline ＜ now]
    s1 --> s1: recv-zero
    s1 --> s2: send-zero [deadline ＜ now]
    s1 --> s1: send-zero
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Slot free |  | initial | No client sits in this slot, so nothing is timed. |  |
| Deadline armed |  | normal | The client is given five minutes (300000 ms) to show activity. |  |
| Timed out |  | final | Log "Connection timed out.", cm_ClosePlayerConnection, return -1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Slot free | accept |  | Deadline armed | A new client starts with a fresh five minute allowance. | `deadline = now + 0x493e0` |  | `srv_AcceptConnections:70` |
| 1 | Deadline armed | recv-data |  | Deadline armed | A complete or partial packet body from the client restarts the allowance. Header bytes alone do not. | `deadline = now + 0x493e0` |  | `srv_ReceivePacketHeader:73` |
| 2 | Deadline armed | send-data |  | Deadline armed | Data accepted by the client's socket restarts the allowance. | `deadline = now + 0x493e0` |  | `srv_SendPlayerData:35` |
| 3 | Deadline armed | recv-zero | `deadline < now` | Timed out | The client has closed its connection and the deadline has passed, so its slot is dropped. | `closed = 1` | `cm_ClosePlayerConnection` | `srv_ReceivePacketHeader:22` |
| 4 | Deadline armed | recv-zero |  | Deadline armed | The client closed its connection, but the slot is kept until the deadline passes. |  |  | `srv_ReceivePacketHeader:22` |
| 5 | Deadline armed | send-zero | `deadline < now` | Timed out | Nothing could be sent for more than five minutes and the client is dropped. | `closed = 1` | `cm_ClosePlayerConnection` | `srv_SendPlayerData:19` |
| 6 | Deadline armed | send-zero |  | Deadline armed | Nothing could be sent, but the allowance has not run out. |  |  | `srv_SendPlayerData:17` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `accept` | Connection accepted | A client connected and got this slot. |
| `recv-data` | Body recv returned data | The rest of a packet arrived from the client. |
| `send-data` | send returned more than 0 | The client's socket accepted outgoing bytes. |
| `recv-zero` | recv returned 0 | recv on the client's socket returned 0, which on a TCP socket means the client closed its side of the connection. |
| `send-zero` | send returned 0 | A write on the client's socket accepted nothing. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `now` | input | int | 0 |  | GetTickCount() in ms. |
| `deadline` | internal | int | 0 |  | Dword at conn + 0x150. |
| `closed` | output | bool | 0 |  | cm_ClosePlayerConnection was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_AcceptConnections` | C source | EXACT | SERVER `0x1000a080` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `srv_ReceivePacketHeader` | C source | EXACT | SERVER `0x1000a340` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `srv_SendPlayerData` | C source | EXACT | SERVER `0x1000a490` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- The comparisons are unsigned in the code. The simulator compares signed 32 bit values.
- A recv or send that fails with WSAEWOULDBLOCK (0x2733) returns at once without testing the deadline. The accepted sockets inherit non blocking mode from the listen socket (ioctlsocket FIONBIO, srv_CreateListenSocket:55), so an idle but open connection never reaches the timeout path.
