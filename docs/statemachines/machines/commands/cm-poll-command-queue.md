# Poll incoming packets

Generated from [`data/commands/cm-poll-command-queue.json`](../../data/commands/cm-poll-command-queue.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md)

Moves every fully received packet from the single receive slot into the execute queue. Does nothing offline. Stops with 1 when the node pool is empty.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-poll-command-queue)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 6 | `nt_RecvBuffer` |

Reviewed: a second reader compared every transition with the code.

![Poll incoming packets](../../svg/commands/cm-poll-command-queue.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Receive loop" as s1
    state "No free command node, returns 1" as s2
    [*] --> s0
    s0 --> s0: poll [!online]
    s0 --> s1: poll
    s1 --> s0: [ready == 0]
    s1 --> s2: [!free_nodes]
    s1 --> s1
    s2 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | Nothing is being received. |  |
| Receive loop |  | choice | Reads commands the server relayed, one packet at a time. nt_RecvBuffer == 0 means the packet in cm_RecvCommandSlot is complete. |  |
| No free command node, returns 1 |  | normal | A packet arrived but there was no memory to keep it. The connection is given up. cm_EnqueueCommand closes the connection in this case. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | poll | `!online` | Idle | Single player has no socket to read. | `ret = 0` |  | `cm_PollCommandQueue.c:15` |
| 1 | Idle | poll |  | Receive loop | Multiplayer: ask the socket for data. |  | `nt_Recv` | `cm_PollCommandQueue.c:17` |
| 2 | Receive loop | automatic | `ready == 0` | Idle | No further complete packet is available right now. Also the loop exit at cm_PollCommandQueue.c:30. | `ret = 0` |  | `cm_PollCommandQueue.c:20` |
| 3 | Receive loop | automatic | `!free_nodes` | No free command node, returns 1 | A packet arrived and could not be stored because the command memory is used up. | `polled++`<br>`ret = 1` | `cm_EnqueueCommand` `nt_CloseClientConnection` | `cm_PollCommandQueue.c:26` |
| 4 | Receive loop | automatic |  | Receive loop | A complete packet is put at the end of the execute queue and the next one is requested. | `polled++`<br>`ready--` | `cm_EnqueueCommand` `nt_Recv` | `cm_PollCommandQueue.c:25` |
| 5 | No free command node, returns 1 | return |  | Idle | The caller is told about the failure. |  |  | `cm_PollCommandQueue.c:26` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `poll` | cm_PollCommandQueue() | The network step collects what the server has relayed. |
| `return` | return to caller | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `online` | input | bool | 1 |  | nt_ClientSocket != -1. |
| `ready` | input | int | 2 | 0..60 | Complete packets the socket can deliver now. |
| `free_nodes` | input | bool | 1 |  | cm_CommandQueueFreeHead != 0. |
| `polled` | output | int | 0 |  | cm_PolledCommandCount. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_PollCommandQueue` | C source | RELOC | GOLDTL `0x004c4940` | [`cm_PollCommandQueue.c`](../../../../src/Develop/DieGildeAddOn/command/cm_PollCommandQueue.c) |
| `cm_EnqueueCommand` | C source | RELOC | GOLDTL `0x004c49f0` | [`cm_EnqueueCommand.c`](../../../../src/Develop/DieGildeAddOn/command/cm_EnqueueCommand.c) |
