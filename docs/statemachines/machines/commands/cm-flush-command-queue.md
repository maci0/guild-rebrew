# Flush outgoing packets

Generated from [`data/commands/cm-flush-command-queue.json`](../../data/commands/cm-flush-command-queue.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md)

Empties the outgoing list. Offline, each packet is copied into the execute queue. Online, one packet at a time is handed to the network send buffer, and the function stops when the buffer is still busy.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-flush-command-queue)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 11 | `cm_ClientPacketQueueHead` |

Reviewed: a second reader compared every transition with the code.

![Flush outgoing packets](../../svg/commands/cm-flush-command-queue.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Offline∶ loop back to execute queue" as s1
    state "Online∶ hand packets to the send buffer" as s2
    state "Send buffer busy, returns 0" as s3
    state "No free command node, returns 1" as s4
    [*] --> s0
    s0 --> s0: flush [pending == 0]
    s0 --> s1: flush [!online]
    s0 --> s2: flush
    s1 --> s0: [pending == 0]
    s1 --> s4: [!free_nodes]
    s1 --> s1
    s2 --> s0: [pending == 0]
    s2 --> s3: [send_busy]
    s2 --> s2
    s3 --> s0: return
    s4 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | Nothing is being sent. |  |
| Offline: loop back to execute queue |  | choice | Single player: there is no server, so the player's requests are treated as approved and go straight to execution. |  |
| Online: hand packets to the send buffer |  | choice | Multiplayer: requests are sent to the server one after the other. |  |
| Send buffer busy, returns 0 |  | normal | The network cannot take more data right now. The rest waits for the next step. |  |
| No free command node, returns 1 |  | normal | No memory is left for another command. The caller is told to stop. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | flush | `pending == 0` | Idle | The player has issued nothing since the last step. | `ret = 0` |  | `cm_client_request_packets.c:40` |
| 1 | Idle | flush | `!online` | Offline: loop back to execute queue | There are requests and no server connection. |  |  | `cm_client_request_packets.c:42` |
| 2 | Idle | flush |  | Online: hand packets to the send buffer | There are requests and a server connection. |  |  | `cm_client_request_packets.c:54` |
| 3 | Offline: loop back to execute queue | automatic | `pending == 0` | Idle | All requests have been looped back. | `ret = 0` |  | `cm_client_request_packets.c:49` |
| 4 | Offline: loop back to execute queue | automatic | `!free_nodes` | No free command node, returns 1 | Command memory ran out in the middle of the loop. | `ret = 1` |  | `cm_client_request_packets.c:45` |
| 5 | Offline: loop back to execute queue | automatic |  | Offline: loop back to execute queue | One request is copied into the execute queue as if the server had approved it. | `pending--` | `cm_EnqueueCommand` | `cm_client_request_packets.c:47` |
| 6 | Online: hand packets to the send buffer | automatic | `pending == 0` | Idle | All requests have been handed to the network. | `ret = 0` |  | `cm_client_request_packets.c:67` |
| 7 | Online: hand packets to the send buffer | automatic | `send_busy` | Send buffer busy, returns 0 | The previous packet has not fully left. Sending more would overwrite it. | `ret = 0` | `nt_FlushSend` | `cm_client_request_packets.c:58` |
| 8 | Online: hand packets to the send buffer | automatic |  | Online: hand packets to the send buffer | The next request becomes the packet in transmission. | `pending--` | `nt_FlushSend` | `cm_client_request_packets.c:61` |
| 9 | Send buffer busy, returns 0 | return |  | Idle | The caller continues. The unsent requests keep their order. |  |  | `cm_client_request_packets.c:58` |
| 10 | No free command node, returns 1 | return |  | Idle | The caller is told that the queue is full. |  |  | `cm_client_request_packets.c:53` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `flush` | cm_FlushCommandQueue() | The network step sends what the player has requested. |
| `return` | return to caller | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `online` | input | bool | 0 |  | nt_ClientSocket != -1. |
| `pending` | input | int | 3 | 0..60 | Packets in the outgoing list. |
| `send_busy` | input | bool | 0 |  | nt_SendBuffer is still nonzero after nt_FlushSend. |
| `free_nodes` | input | bool | 1 |  | cm_CommandQueueFreeHead != 0. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_FlushCommandQueue` | C source | RELOC | GOLDTL `0x004c3ff0` | [`cm_client_request_packets.c`](../../../../src/Develop/DieGildeAddOn/command/cm_client_request_packets.c) |
| `cm_EnqueueCommand` | C source | RELOC | GOLDTL `0x004c49f0` | [`cm_EnqueueCommand.c`](../../../../src/Develop/DieGildeAddOn/command/cm_EnqueueCommand.c) |

## Notes

- The online loop sends the list head and unlinks it before the send completes. The ring slot stays referenced by nt_SendBuffer, which is why cm_EnqueueClientPacket refuses to reuse that slot.
