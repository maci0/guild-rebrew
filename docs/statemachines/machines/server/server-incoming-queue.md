# Server incoming command queue of a slot

Generated from [`data/server/server-incoming-queue.json`](../../data/server/server-incoming-queue.json). Do not edit.

[Atlas](../../README.md) / [server](README.md) / [The game server from start to exit](game-server.md) / [Game server overview](server-overview.md) / [Server connection slot flag word](server-connection-slot.md)

Each slot owns 0x2000 incoming command nodes. srv_QueueCommandForProcessing appends a received command. cm_ProcessCommandQueue unlinks a node before it calls the handler and puts it back on the free list.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/server-incoming-queue)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `queue head at slot + 0x2641f0, free list head at slot + 0x2641f8` |

Reviewed: a second reader compared every transition with the code.

![Server incoming command queue of a slot](../../svg/server/server-incoming-queue.svg)

```mermaid
stateDiagram-v2
    state "Queue empty" as s0
    state "Commands queued" as s1
    [*] --> s0
    s0 --> s1: queue
    s1 --> s1: queue [free_nodes ＞ 0]
    s1 --> s1: queue
    s1 --> s0: process [queued == 1]
    s1 --> s1: process
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Queue empty | `0` | initial | No command from this client waits to be executed. |  |
| Commands queued |  | normal | Commands from this client wait for the next command pass. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Queue empty | queue |  | Commands queued | The first received command is stored for execution. | `free_nodes--`<br>`queued = 1`<br>`ret = 0` | `ahm_GetCommandPayloadSize` | `srv_QueueCommandForProcessing:24` |
| 1 | Commands queued | queue | `free_nodes > 0` | Commands queued | Another received command is appended behind the waiting ones. | `free_nodes--`<br>`queued++`<br>`ret = 0` | `ahm_GetCommandPayloadSize` | `srv_QueueCommandForProcessing:15` |
| 2 | Commands queued | queue |  | Commands queued | Log "Commandbuffer full!". srv_LoadBuf returns -1. | `ret = -1` |  | `srv_QueueCommandForProcessing:7` |
| 3 | Commands queued | process | `queued == 1` | Queue empty | The last waiting command is executed and the queue is empty again. | `queued = 0`<br>`free_nodes++` |  | `cm_ProcessCommandQueue:55` |
| 4 | Commands queued | process |  | Commands queued | One waiting command is executed and its node is reused. | `queued--`<br>`free_nodes++` |  | `cm_ProcessCommandQueue:55` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `queue` | srv_QueueCommandForProcessing(slot, cmd) | A command received from this client is stored for execution. |
| `process` | cm_ProcessCommandQueue removes a node | The command pass takes a command out to execute it. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `free_nodes` | internal | int | 8192 |  | Nodes on the free list. |
| `queued` | output | int | 0 |  | Nodes in the queue. |
| `ret` | output | int | 0 | 0 = queued, -1 = Commandbuffer full! | Result of the last srv_QueueCommandForProcessing. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `srv_QueueCommandForProcessing` | C source | EXACT | SERVER `0x1000a8f0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `cm_ProcessCommandQueue` | C source | EXACT | SERVER `0x1000aac0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Notes

- srv_LoadBuf writes the slot index into byte 3 of the command before it queues it (srv_LoadBuf:132, srv_LoadBuf:139). The handlers and the reply routing use that byte as the sender.
- Nodes that belong to an open command group stay queued (see cm-server-process-command-queue).
