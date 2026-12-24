# Command queue setup and handshake

Generated from [`data/commands/cm-command-queue-lifecycle.json`](../../data/commands/cm-command-queue-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md)

Builds the command node pool, clears the status slots, sends the type 3 init packet and waits for the server's type 3 reply before commands flow. A missing or wrong reply closes the connection.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-command-queue-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 6 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Command queue setup and handshake](../../svg/commands/cm-command-queue-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Not initialized" as s0
    state "Pool linked, slots cleared" as s1
    state "Init packet queued" as s2
    state "Waiting for type 3 reply" as s3
    state "Running" as s4
    state "Connection closed" as s5
    [*] --> s0
    s0 --> s1: init
    s0 --> s2: reset
    s1 --> s2: reset
    s2 --> s3: wait
    s3 --> s4: [reply == 1]
    s3 --> s5: [reply != 1]
    s4 --> s2: reset
    s5 --> s2: reset
    s4 --> s5: pool-exhausted [online]
    s4 --> s4: pool-exhausted
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not initialized |  | initial | The command system has not been set up in this process yet. |  |
| Pool linked, slots cleared |  | normal | The memory for commands is prepared and every request handle reads as finished. 0x2000 nodes chained into the free list, both queue heads 0, tick 0, all 0x8000 status slots set to status 1 and sequence -1. |  |
| Init packet queued |  | normal | The client has introduced itself to the server with a magic number and waits to learn its player id and whether it is the host. Type 3 packet with 0xa03ef57c at +0x10 and 0 at +0x14. nt_RecvBuffer points at cm_RecvCommandSlot. |  |
| Waiting for type 3 reply |  | choice | The client blocks until the server answers the introduction or the wait runs out. |  |
| Running |  | normal | The client is accepted. Commands flow in both directions. cm_NextLocalTickDeadline is set to gm_GameTicks. |  |
| Connection closed |  | normal | The server did not answer correctly or the client ran out of command memory. The session is over for this client. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not initialized | init |  | Pool linked, slots cleared | Program start prepares the command memory once. |  |  | `cm_InitCommandQueue.c:15` |
| 1 | Not initialized | reset |  | Init packet queued | A session starts without the separate init call. Reset repeats the pool setup itself. |  | `cm_SendCommandQueueInit` | `cm_ResetCommandQueue.c:56` |
| 2 | Pool linked, slots cleared | reset |  | Init packet queued | A session starts: the client introduces itself to the server. |  | `cm_SendCommandQueueInit` | `cm_ResetCommandQueue.c:56` |
| 3 | Init packet queued | wait |  | Waiting for type 3 reply | The scene setup asks for the server's answer and waits for it. |  | `cm_WaitForQueuedCommand` | `cm_RecvSceneInitPacket.c:16` |
| 4 | Waiting for type 3 reply | automatic | `reply == 1` | Running | The server answered with the right magic number. The scene state is initialised from the reply and play can begin. |  | `d3_InitSceneState` `cm_RecycleCommandQueueNode` | `cm_RecvSceneInitPacket.c:23` |
| 5 | Waiting for type 3 reply | automatic | `reply != 1` | Connection closed | No valid answer came. The client gives up on this server. cm_RecvSceneInitPacket returned 1 (cm_RecvSceneInitPacket.c:17 and :20). A type 3 reply with the wrong magic is left in the execute queue, and cm_NextLocalTickDeadline is set to gm_GameTicks on this path too. |  | `nt_CloseClientConnection` | `cm_ResetCommandQueue.c:58` |
| 6 | Running | reset |  | Init packet queued | A new session starts while one is running, for example when a new game is joined. |  |  | `cm_ResetCommandQueue.c:30` |
| 7 | Connection closed | reset |  | Init packet queued | After a lost connection a new session starts from the introduction again. |  |  | `cm_ResetCommandQueue.c:30` |
| 8 | Running | pool-exhausted | `online` | Connection closed | So many commands are waiting that no memory is left for another one. The client treats this as fatal and drops the connection. cm_EnqueueCommand found the free list empty while a socket is open. |  | `nt_CloseClientConnection` | `cm_EnqueueCommand.c:24` |
| 9 | Running | pool-exhausted |  | Running | Without a server connection the received command is dropped: cm_EnqueueCommand returns 1 and nothing is closed, so that command never runs. |  |  | `cm_EnqueueCommand.c:26` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | cm_InitCommandQueue() | Program start prepares the command memory. |
| `reset` | cm_ResetCommandQueue() | A session starts: cm_ResetCommandQueue rebuilds the queues. |
| `wait` | cm_RecvSceneInitPacket() | Scene setup waits for the server's answer to the introduction. |
| `pool-exhausted` | no free command node | A command had to be stored and all 0x2000 nodes were in use. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `reply` | input | int | 1 | 0 = no type 3 packet within 0x165 ticks, 1 = type 3 with magic 0xa03ef57c, 2 = type 3, wrong magic | Outcome of the wait for the server's init reply. |
| `online` | input | bool | 1 |  | nt_ClientSocket is not -1, so a server connection exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_InitCommandQueue` | C source | RELOC | GOLDTL `0x004c3e30` | [`cm_InitCommandQueue.c`](../../../../src/Develop/DieGildeAddOn/command/cm_InitCommandQueue.c) |
| `cm_ResetCommandQueue` | C source | RELOC | GOLDTL `0x004c3d50` | [`cm_ResetCommandQueue.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ResetCommandQueue.c) |
| `cm_SendCommandQueueInit` | C source | RELOC | GOLDTL `0x004c3f70` | [`cm_SendCommandQueueInit.c`](../../../../src/Develop/DieGildeAddOn/command/cm_SendCommandQueueInit.c) |
| `cm_RecvSceneInitPacket` | C source | RELOC | GOLDTL `0x004c3fa0` | [`cm_RecvSceneInitPacket.c`](../../../../src/Develop/DieGildeAddOn/command/cm_RecvSceneInitPacket.c) |
| `cm_WaitForQueuedCommand` | C source | RELOC | GOLDTL `0x004c49a0` | [`cm_WaitForQueuedCommand.c`](../../../../src/Develop/DieGildeAddOn/command/cm_WaitForQueuedCommand.c) |
| `cm_EnqueueCommand` | C source | RELOC | GOLDTL `0x004c49f0` | [`cm_EnqueueCommand.c`](../../../../src/Develop/DieGildeAddOn/command/cm_EnqueueCommand.c) |

## Notes

- cm_ResetCommandQueue also sets cm_SessionQuitEntityId to -1 (cm_ResetCommandQueue.c:30).
- cm_WaitForQueuedCommand only flushes and polls while it waits. It scans the execute queue for the first node of the wanted type and does not run handlers.
- The server answers a type 3 packet by filling +0x14 with the connection id and +0x18 with 1 for the host or 2 for a guest (server.c:1325-1341).
