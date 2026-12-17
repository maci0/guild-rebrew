# Command system overview

Generated from [`data/commands/commands-overview.json`](../../data/commands/commands-overview.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md)

Every change to the game world travels as a command packet. The map shows the client pipeline, the server queue and the table that routes a packet to its handler.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/commands-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 4 | 6 |  |

![Command system overview](../../svg/commands/commands-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Queue empty" as s0
    state "Client command pipeline" as s1
    state "Command id dispatch" as s2
    state "Server command queue processing" as s3
    [*] --> s0
    s0 --> s1: to-cm-client-command-pipeline
    s1 --> s0: done
    s0 --> s2: to-cm-command-dispatch
    s2 --> s0: done
    s0 --> s3: to-cm-server-process-command-queue
    s3 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Queue empty |  | initial | No command packet is waiting. |  |
| Client command pipeline |  | normal | The client side of the command system. Game code builds a 0x99 byte packet and queues it, then each call of cm_StepCommandQueue sends or loops back outgoing packets, receives incoming ones and executes what is ready. | [Client command pipeline](cm-client-command-pipeline.md) |
| Command id dispatch |  | normal | Routes one queued command packet to its handler by packet byte 0. The client indexes its own 106-entry table in cm_ExecCommand, the server indexes cm_CommandDispatchTable in cm_ProcessCommandQueue. Ids 0x6a and above are never dispatched. | [Command id dispatch (client and server tables)](cm-command-dispatch.md) |
| Server command queue processing |  | normal | The server walks the incoming queue of each of its 8 connection slots. A packet that may run is moved to the slot's free list and dispatched. Success is relayed to every connected client, failure is reported to the sender only. | [Server command queue processing](cm-server-process-command-queue.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Queue empty | to-cm-client-command-pipeline |  | Client command pipeline | Game code on the client queues a command. |  |  |  |
| 1 | Client command pipeline | done |  | Queue empty | Client command pipeline has finished its step and control returns to the caller. |  |  |  |
| 2 | Queue empty | to-cm-command-dispatch |  | Command id dispatch | A packet is due and its first byte selects the handler. |  |  |  |
| 3 | Command id dispatch | done |  | Queue empty | Command id dispatch has finished its step and control returns to the caller. |  |  |  |
| 4 | Queue empty | to-cm-server-process-command-queue |  | Server command queue processing | The server has received packets from its clients. |  |  |  |
| 5 | Server command queue processing | done |  | Queue empty | Server command queue processing has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-cm-client-command-pipeline` | Client command pipeline | Game code on the client queues a command: Client command pipeline. |
| `to-cm-command-dispatch` | Command id dispatch | A packet is due and its first byte selects the handler: Command id dispatch (client and server tables). |
| `to-cm-server-process-command-queue` | Server command queue processing | The server has received packets from its clients: Server command queue processing. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_StepCommandQueue` | C source | RELOC | GOLDTL `0x00535960` | [`cm_StepCommandQueue.c`](../../../../src/Develop/DieGildeAddOn/command/cm_StepCommandQueue.c) |
| `cm_ExecCommand` | C source | RELOC | GOLDTL `0x004c4b00` | [`cm_IsQueuedCommandComplete.c`](../../../../src/Develop/DieGildeAddOn/command/cm_IsQueuedCommandComplete.c) |
| `cm_ProcessCommandQueue` | C source | EXACT | SERVER `0x1000aac0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Sub-machines

- [Client command pipeline](cm-client-command-pipeline.md): The client side of the command system. Game code builds a 0x99 byte packet and queues it, then each call of cm_StepCommandQueue sends or loops back outgoing packets, receives incoming ones and executes what is ready.
- [Command id dispatch (client and server tables)](cm-command-dispatch.md): Routes one queued command packet to its handler by packet byte 0. The client indexes its own 106-entry table in cm_ExecCommand, the server indexes cm_CommandDispatchTable in cm_ProcessCommandQueue. Ids 0x6a and above are never dispatched.
- [Server command queue processing](cm-server-process-command-queue.md): The server walks the incoming queue of each of its 8 connection slots. A packet that may run is moved to the slot's free list and dispatched. Success is relayed to every connected client, failure is reported to the sender only.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
