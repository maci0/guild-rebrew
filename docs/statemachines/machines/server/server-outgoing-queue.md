# Server outgoing command queue of a slot

Generated from [`data/server/server-outgoing-queue.json`](../../data/server/server-outgoing-queue.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [Server connection slot flag word](server-connection-slot.md)

Each slot owns 0x2000 outgoing command nodes of 0x99 bytes. srv_PutConnSCommand takes a node from the free list and appends it to the queue. ProcessSendData copies the head into the send buffer when the buffer is idle and returns the node to the free list.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-outgoing-queue)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 6 | `queue head at slot + 0x2641f4, free list head at slot + 0x2641fc` |

Reviewed: a second reader compared every transition with the code.

![Server outgoing command queue of a slot](../../svg/server/server-outgoing-queue.svg)

```mermaid
stateDiagram-v2
    state "Queue empty" as s0
    state "Commands queued" as s1
    [*] --> s0
    s0 --> s1: put
    s1 --> s1: put [free_nodes ＞ 0]
    s1 --> s1: put
    s1 --> s0: pump [send_idle && queued == 1]
    s1 --> s1: pump [send_idle]
    s1 --> s1: pump
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Queue empty | `0` | initial | Nothing waits to be sent to this client. |  |
| Commands queued |  | normal | Commands for this client wait until its send buffer is free. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Queue empty | put |  | Commands queued | The node becomes the head. Its length word at +1 is set from ahm_GetCommandPayloadSize. | `free_nodes--`<br>`queued = 1`<br>`ret = 0` | `ahm_GetCommandPayloadSize` | `srv_PutConnSCommand:24` |
| 1 | Commands queued | put | `free_nodes > 0` | Commands queued | The list is walked to its tail and the node is appended. | `free_nodes--`<br>`queued++`<br>`ret = 0` | `ahm_GetCommandPayloadSize` | `srv_PutConnSCommand:15` |
| 2 | Commands queued | put |  | Commands queued | Too many commands already wait for this player, so the new one is refused. Log "Commandbuffer full!". | `ret = -1` |  | `srv_PutConnSCommand:7` |
| 3 | Commands queued | pump | `send_idle && queued == 1` | Queue empty | The last waiting command moves into the send buffer and the queue is empty. | `queued = 0`<br>`free_nodes++` | `list_unlink_relink` | `ProcessSendData:32` |
| 4 | Commands queued | pump | `send_idle` | Commands queued | The oldest waiting command moves into the send buffer. | `queued--`<br>`free_nodes++` | `list_unlink_relink` | `ProcessSendData:32` |
| 5 | Commands queued | pump |  | Commands queued | The previous command is still on its way to the player, so the waiting ones stay in the queue. |  |  | `ProcessSendData:25` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `put` | srv_PutConnSCommand(slot, cmd) | Some part of the server wants to send a command to this client. |
| `pump` | ProcessSendData takes the head | The send pass looks at this client's queue. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `send_idle` | input | bool | 1 |  | Flag 0x100 of the slot. |
| `free_nodes` | internal | int | 8192 |  | Nodes on the free list. |
| `queued` | output | int | 0 |  | Nodes in the queue. |
| `ret` | output | int | 0 | 0 = queued, -1 = Commandbuffer full! | Result of the last srv_PutConnSCommand. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_PutConnSCommand` | C source | EXACT | SERVER `0x1000a9a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `ProcessSendData` | C source | EXACT | SERVER `0x1000a860` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `list_unlink_relink` | C source | EXACT | SERVER `0x1000aa50` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- Node links: previous at +0x91, next at +0x95.
- A -1 result ends the server thread in every caller except two: the savegame relay logs "Error is not critical!" and retries the chunk (ServerMainThread:287), and the refusal to the overflow slot ignores the result (srv_LoadBuf:169).
