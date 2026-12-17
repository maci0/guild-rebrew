# Client command pipeline

Generated from [`data/commands/cm-client-command-pipeline.json`](../../data/commands/cm-client-command-pipeline.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md)

The client side of the command system. Game code builds a 0x99 byte packet and queues it, then each call of cm_StepCommandQueue sends or loops back outgoing packets, receives incoming ones and executes what is ready.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-client-command-pipeline)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 6 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Client command pipeline](../../svg/commands/cm-client-command-pipeline.svg)

```mermaid
stateDiagram-v2
    state "Queues not set up" as s0
    state "Idle between steps" as s1
    state "Queue outgoing packet" as s2
    state "1 Flush outgoing" as s3
    state "2 Poll incoming" as s4
    state "3 Execute ready commands" as s5
    [*] --> s0
    s0 --> s1: reset
    s1 --> s2: request
    s2 --> s1: next
    s1 --> s3: step
    s3 --> s4: next
    s4 --> s5: next
    s5 --> s1: next
    s1 --> s1: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Queues not set up |  | initial | Before a game or lobby session starts. No command can be issued yet. | [Command queue setup and handshake](cm-command-queue-lifecycle.md) |
| Idle between steps |  | normal | The game is running between two network steps. Game code may queue new requests at any time. |  |
| Queue outgoing packet |  | normal | Some game code wants a change to the world (buy, build, hire) and hands it in as a command instead of changing the world itself. Returns the status slot index used later with cm_GetCommandStatus and cm_GetCommandResult. | [Queue an outgoing command packet](cm-enqueue-client-packet.md) |
| 1 Flush outgoing |  | normal | First part of a network step: the player's waiting requests leave for the server, or loop back locally in a single player game. | [Flush outgoing packets](cm-flush-command-queue.md) |
| 2 Poll incoming |  | normal | Second part: commands the server has approved and relayed are collected from the socket. | [Poll incoming packets](cm-poll-command-queue.md) |
| 3 Execute ready commands |  | normal | Third part: approved commands are applied to the local world, the same ones in the same order on every machine. | [Execute ready commands (client)](cm-exec-command.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Queues not set up | reset |  | Idle between steps | A session starts. The queues are built and the client introduces itself to the server. |  | `cm_ResetCommandQueue` | `cm_ResetCommandQueue.c:33` |
| 1 | Idle between steps | request |  | Queue outgoing packet | Game code asks for a change to the world. The request is stored and a handle is returned so the caller can ask later whether it worked. |  | `cm_EnqueueClientPacket` | `cm_EnqueueClientPacket.c:24` |
| 2 | Queue outgoing packet | next |  | Idle between steps | The request is stored. The caller continues and the world is still unchanged. |  |  | `cm_EnqueueClientPacket.c:74` |
| 3 | Idle between steps | step |  | 1 Flush outgoing | The game loop runs its regular network step. |  | `cm_FlushCommandQueue` | `cm_StepCommandQueue.c:13` |
| 4 | 1 Flush outgoing | next |  | 2 Poll incoming | Sending is finished or the line is busy. Next the incoming side is read. |  | `cm_PollCommandQueue` | `cm_StepCommandQueue.c:14` |
| 5 | 2 Poll incoming | next |  | 3 Execute ready commands | Everything received so far is in the execute queue. Next it is applied. |  | `cm_ExecCommand` | `cm_StepCommandQueue.c:15` |
| 6 | 3 Execute ready commands | next |  | Idle between steps | The step is over. The world now reflects every command that came back. |  |  | `cm_StepCommandQueue.c:16` |
| 7 | Idle between steps | reset |  | Idle between steps | A reset rebuilds the pool and repeats the handshake. The queues are ready again at once. |  | `cm_ResetCommandQueue` | `cm_ResetCommandQueue.c:34` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `reset` | cm_ResetCommandQueue() | A session starts: cm_ResetCommandQueue rebuilds the queues. |
| `request` | game code queues a command | Game code queues a command with cm_EnqueueClientPacket. |
| `step` | cm_StepCommandQueue() | The game loop performs its regular network step. |
| `next` | sub step finished | The current step is finished and the loop moves on. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_StepCommandQueue` | C source | RELOC | GOLDTL `0x00535960` | [`cm_StepCommandQueue.c`](../../../../src/Develop/DieGildeAddOn/command/cm_StepCommandQueue.c) |
| `cm_EnqueueClientPacket` | C source | RELOC | GOLDTL `0x004c4330` | [`cm_EnqueueClientPacket.c`](../../../../src/Develop/DieGildeAddOn/command/cm_EnqueueClientPacket.c) |
| `cm_ResetCommandQueue` | C source | RELOC | GOLDTL `0x004c3d50` | [`cm_ResetCommandQueue.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ResetCommandQueue.c) |

## Sub-machines

- [Attribute packet builder](cm-attribute-delta-packet.md): Builds the payload of a CHANGE_ATTRIBUTE (0x16) or SET_ATTRIBUTE (0x17) command in a global buffer. Begin clears it, each append adds one field descriptor while the payload stays under 0x77 bytes, and a send call copies it into a packet.
- [Batch completion window](cm-command-sync-window.md): Lets a caller queue several commands and wait for all of them. cm_BeginCommandSync and cm_EndCommandSync record the tick range, cm_AreQueuedCommandsDone scans the status slots of that range.
- [Cart dispatch](cm-cart-transfer.md): Sends a loaded cart from one building to another. Running actions for the cart are ended, a tutorial hook may veto the dispatch, then a transport action is requested and the escort fee is charged.
- [Command group hold and all-or-nothing check](cm-command-group-check.md): Commands between a type 5 packet and a type 6 packet form a group. The queue walker holds the group until the type 6 packet is present, then runs every member's check handler. The result is written into the type bytes: 1 for accepted, 2 for rejected.
- [Command queue setup and handshake](cm-command-queue-lifecycle.md): Builds the command node pool, clears the status slots, sends the type 3 init packet and waits for the server's type 3 reply before commands flow. A missing or wrong reply closes the connection.
- [Command status slot](cm-command-status-slot.md): One of 0x8000 ten byte records that report the outcome of a request to the code that issued it. The slot is pending from queuing until the command comes back and runs, then holds success or failure plus a result pointer.
- [Execute ready commands (client)](cm-exec-command.md): Walks the execute queue once. A closed connection fails everything. Otherwise each node is held back while a group is open or its fragment chain is incomplete, or it is unlinked, reassembled, sequence checked and dispatched through the client command table.
- [Flush outgoing packets](cm-flush-command-queue.md): Empties the outgoing list. Offline, each packet is copied into the execute queue. Online, one packet at a time is handed to the network send buffer, and the function stops when the buffer is still busy.
- [Poll incoming packets](cm-poll-command-queue.md): Moves every fully received packet from the single receive slot into the execute queue. Does nothing offline. Stops with 1 when the node pool is empty.
- [Queue an outgoing command packet](cm-enqueue-client-packet.md): Copies a request into the outgoing ring slot for the next command tick, marks its status slot pending and appends it to the outgoing list. A staged raw payload is cut into type 7 fragments that follow the packet.
- [Starting figures and bonus distribution](cm-distribute-starting-wares.md): Creates the starting figures of a new game in two command batches. Batch one allocates each figure and moves its starting credits. Batch two adjusts the five skill bytes of figures whose bonus choice is not the neutral one. Each batch is waited for through the completion window.

## Notes

- Two queues exist. cm_ClientPacketQueueHead holds outgoing packets in a ring of 0x8000 slots indexed by command tick. cm_CommandQueueHead holds packets ready to execute, taken from a pool of 0x2000 nodes.
- Without a server connection (nt_ClientSocket == -1) the flush step moves outgoing packets straight into the execute queue, so the same handlers run locally.
