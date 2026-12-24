# Server overflow connection slot

Generated from [`data/server/server-overflow-slot.json`](../../data/server/server-overflow-slot.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [Server connection slot flag word](server-connection-slot.md)

The ninth slot takes a connection when all 8 player slots are used. Its first complete packet is answered with a type 2 command and the connection is closed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-overflow-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 4 | `srv_OverflowConnectionFlags` |

Reviewed: a second reader compared every transition with the code.

![Server overflow connection slot](../../svg/server/server-overflow-slot.svg)

```mermaid
stateDiagram-v2
    state "Free" as s0
    state "Connected" as s1
    [*] --> s0
    s0 --> s1: accept
    s1 --> s0: poll [recv_fail]
    s1 --> s0: poll [packet_complete]
    s1 --> s1: poll
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free | `0` | initial | No surplus client is connected. |  |
| Connected | `0x2103` | normal | A surplus client is connected and will be turned away. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free | accept |  | Connected | A client connects while the game is full and is parked in the spare slot. |  |  | `srv_AcceptConnections:38` |
| 1 | Connected | poll | `recv_fail` | Free | The surplus client has gone by itself or its connection broke. srv_ReceivePacketHeader already closed the slot. srv_LoadBuf returns 0 on this path. |  |  | `srv_LoadBuf:163` |
| 2 | Connected | poll | `packet_complete` | Free | The surplus client sent a packet, gets a refusal and is disconnected. | `refusals++` | `srv_PutConnSCommand` `cm_ClosePlayerConnection` | `srv_LoadBuf:167` |
| 3 | Connected | poll |  | Connected | The surplus client has not sent a full packet yet. |  |  | `srv_LoadBuf:162` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `accept` | Connection accepted with all slots used | A client connects while all eight seats are taken. |
| `poll` | srv_LoadBuf tail loop | The receive pass checks the spare slot after the eight seats. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `recv_fail` | input | bool | 0 |  | srv_ReceivePacketHeader returned -1. |
| `packet_complete` | input | bool | 1 |  | Flag 0x80 is set after the receive call. |
| `refusals` | output | int | 0 |  | Type 2 replies queued. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_AcceptConnections` | C source | EXACT | SERVER `0x1000a080` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `srv_LoadBuf` | C source | EXACT | SERVER `0x1000a570` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- The type 2 reply is queued with srv_PutConnSCommand and the slot is closed in the next statement, before ProcessSendData could send it. ProcessSendData also visits only the 8 player slots (ProcessSendData:50). The client never receives the reply. srv_PutConnSCommand (srv_PutConnSCommand:1, SERVER 0x1000a9a0, EXACT) only links the command into the slot's outgoing list at +0x2641f4; sending happens in srv_SendPlayerData, which only ProcessSendData calls (0x1000a86e, 0x1000a8b2). cm_ClosePlayerConnection (srv_LoadBuf:170, 0x1000a2e0, EXACT) shuts down and closes the socket right after, so the peer sees the connection close without the reply.
- The loop at srv_LoadBuf:162 repeats while flag 1 is set and the packet is not complete, so it spins inside srv_LoadBuf as long as the overflow connection is open and silent. srv_ReceivePacketHeader returns 0 without data in that case, which keeps the loop running until data, an error or the 300000 ms deadline.
