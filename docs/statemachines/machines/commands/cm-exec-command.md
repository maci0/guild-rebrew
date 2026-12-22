# Execute ready commands (client)

Generated from [`data/commands/cm-exec-command.json`](../../data/commands/cm-exec-command.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md)

Walks the execute queue once. A closed connection fails everything. Otherwise each node is held back while a group is open or its fragment chain is incomplete, or it is unlinked, reassembled, sequence checked and dispatched through the client command table.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-exec-command)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 10 | 21 |  |

Reviewed: a second reader compared every transition with the code.

![Execute ready commands (client)](../../svg/commands/cm-exec-command.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Connection closed∶ fail everything" as s1
    state "Examine node" as s2
    state "Group handling" as s3
    state "Left in queue" as s4
    state "Unlinked and reassembled" as s5
    state "Foreign command (handle -1)" as s6
    state "Own command∶ status preset to 2" as s7
    state "Dispatch by id" as s8
    state "Id 0x6a or above, no handler" as s9
    [*] --> s0
    s0 --> s1: call [closed]
    s1 --> s0: next
    s0 --> s2: call [nodes ＞ 0]
    s0 --> s0: call
    s2 --> s3: [in_group || type == 5]
    s2 --> s4: [type == 7 || !complete]
    s2 --> s5
    s5 --> s9: [type ≥ 0x6a]
    s5 --> s6: [handle == -1]
    s5 --> s7
    s7 --> s8: [seq == last_requ + 1]
    s7 --> s8
    s6 --> s8: next
    s8 --> s2: next [nodes ＞ 1]
    s8 --> s0: next
    s3 --> s2: next [nodes ＞ 1]
    s3 --> s0: next
    s4 --> s2: next [nodes ＞ 1]
    s4 --> s0: next
    s9 --> s2: next [nodes ＞ 1]
    s9 --> s0: next
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No pass over the execute queue is running. |  |
| Connection closed: fail everything |  | normal | Every queued node with a handle gets status 2 and is recycled, then all 0x8000 status slots are set to 2. If main_ExitGameLoopFlag was 0 it is set and main_ExitToFrameHandler is called. |  |
| Examine node |  | choice | Looks at one queued command and decides whether it may run now. |  |
| Group handling |  | normal | A type 5 node starts a hold. Nodes are skipped until the type 6 node arrives and the group is checked. | [Command group hold and all-or-nothing check](cm-command-group-check.md) |
| Left in queue |  | normal | Type 7 fragment, incomplete chain, or member of an open group. |  |
| Unlinked and reassembled |  | choice | The node is already on the free list while its handler runs. | [Fragment chain completion and reassembly](cm-fragment-reassembly.md) |
| Foreign command (handle -1) |  | normal | The command was issued by another player or by the server. Nobody here waits for its result. The handler gets a null result pointer. |  |
| Own command: status preset to 2 |  | choice | The command is one this client issued. Its handle is set to 'failed' in advance, so a handler that gives up without a word leaves the right answer behind. Status 2, kind 0 and result 0 are written before the handler. The handler overwrites them on success. |  |
| Dispatch by id |  | normal | The command's handler runs and changes the local world. | [Command id dispatch (client and server tables)](cm-command-dispatch.md) |
| Id 0x6a or above, no handler |  | normal | The packet names a command that does not exist. It is thrown away. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call | `closed` | Connection closed: fail everything | The connection is lost. Every waiting request is answered with failure and the game leaves the running session. | `status = 2` | `cm_RecycleCommandQueueNode` `main_ExitToFrameHandler` | `cm_IsQueuedCommandComplete.c:89` |
| 1 | Connection closed: fail everything | next |  | Idle | The queue is empty after the drain, so the walk does nothing. |  |  | `cm_IsQueuedCommandComplete.c:112` |
| 2 | Idle | call | `nodes > 0` | Examine node | The game loop asks for the ready commands to be applied. |  |  | `cm_IsQueuedCommandComplete.c:113` |
| 3 | Idle | call |  | Idle | No command is waiting, so nothing in the world changes. |  |  | `cm_IsQueuedCommandComplete.c:112` |
| 4 | Examine node | automatic | `in_group \|\| type == 5` | Group handling | The command is the start of an all-or-nothing group, or such a group is still being collected. |  |  | `cm_IsQueuedCommandComplete.c:117` |
| 5 | Examine node | automatic | `type == 7 \|\| !complete` | Left in queue | The command is an attachment piece or still waits for pieces. It stays where it is. |  |  | `cm_IsQueuedCommandComplete.c:134` |
| 6 | Examine node | automatic |  | Unlinked and reassembled | The command may run. It leaves the queue and its attachment is put together. |  | `cm_ReassembleQueuedCommand` | `cm_IsQueuedCommandComplete.c:135` |
| 7 | Unlinked and reassembled | automatic | `type >= 0x6a` | Id 0x6a or above, no handler | The packet names a command the game does not have (id 0x6a or above) and is thrown away. |  |  | `cm_IsQueuedCommandComplete.c:148` |
| 8 | Unlinked and reassembled | automatic | `handle == -1` | Foreign command (handle -1) | Somebody else issued this command. |  |  | `cm_IsQueuedCommandComplete.c:150` |
| 9 | Unlinked and reassembled | automatic |  | Own command: status preset to 2 | This client issued the command and is waiting for the answer. | `status = 2` |  | `cm_IsQueuedCommandComplete.c:154` |
| 10 | Own command: status preset to 2 | automatic | `seq == last_requ + 1` | Dispatch by id | The command is the next one this client sent, in order. Nothing was lost on the way. | `last_requ = seq`<br>`lost = 0` |  | `cm_IsQueuedCommandComplete.c:160` |
| 11 | Own command: status preset to 2 | automatic |  | Dispatch by id | Any other count. Two cases only format a log line and leave cm_LastRequCount alone: count equal to cm_LastSyncCount (cm_IsQueuedCommandComplete.c:162) and a sync packet, type 0x20 sub type 0xe (cm_IsQueuedCommandComplete.c:171). The simulator does not model those two. | `last_requ = seq`<br>`lost = 1` |  | `cm_IsQueuedCommandComplete.c:186` |
| 12 | Foreign command (handle -1) | next |  | Dispatch by id | The handler is called without a result record. |  |  | `cm_IsQueuedCommandComplete.c:189` |
| 13 | Dispatch by id | next | `nodes > 1` | Examine node | More commands are waiting in the queue. The walker looks at the next one. | `nodes--` |  | `cm_IsQueuedCommandComplete.c:195` |
| 14 | Dispatch by id | next |  | Idle | That was the last queued command. The pass is over. | `nodes = 0` |  | `cm_IsQueuedCommandComplete.c:198` |
| 15 | Group handling | next | `nodes > 1` | Examine node | More commands are waiting in the queue. The walker looks at the next one. | `nodes--` |  | `cm_IsQueuedCommandComplete.c:195` |
| 16 | Group handling | next |  | Idle | That was the last queued command. The pass is over. | `nodes = 0` |  | `cm_IsQueuedCommandComplete.c:198` |
| 17 | Left in queue | next | `nodes > 1` | Examine node | More commands are waiting in the queue. The walker looks at the next one. | `nodes--` |  | `cm_IsQueuedCommandComplete.c:195` |
| 18 | Left in queue | next |  | Idle | That was the last queued command. The pass is over. | `nodes = 0` |  | `cm_IsQueuedCommandComplete.c:198` |
| 19 | Id 0x6a or above, no handler | next | `nodes > 1` | Examine node | More commands are waiting in the queue. The walker looks at the next one. | `nodes--` |  | `cm_IsQueuedCommandComplete.c:195` |
| 20 | Id 0x6a or above, no handler | next |  | Idle | That was the last queued command. The pass is over. | `nodes = 0` |  | `cm_IsQueuedCommandComplete.c:198` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | cm_ExecCommand() | The client calls the queue walker from its network step (cm_StepCommandQueue), the frame loop and game set-up code. The server uses its own walker, cm_ProcessCommandQueue. |
| `next` | advance to the next node | The current step is finished and the loop moves on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `closed` | input | bool | 0 |  | nt_ConnectionClosed. |
| `nodes` | input | int | 2 | 0..60 | Nodes left to visit in this pass. |
| `type` | input | int | 17 | 0..255 | Type byte of the current node. |
| `in_group` | input | bool | 0 |  | A type 5 node is being held (prev != 0). |
| `complete` | input | bool | 1 |  | cm_IsQueuedCommandComplete(node). |
| `handle` | input | int | 5 | -1..32767 | Node field +4. -1 means another client issued the command. |
| `seq` | input | int | 1 |  | Node field +8, the sender's command tick. |
| `last_requ` | internal | int | 0 |  | cm_LastRequCount. |
| `lost` | output | bool | 0 |  | The 'Lost a Command' branch was taken. |
| `status` | output | int | 1 |  | Status slot value written before the handler runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExecCommand` | C source | RELOC | GOLDTL `0x004c4b00` | [`cm_IsQueuedCommandComplete.c`](../../../../src/Develop/DieGildeAddOn/command/cm_IsQueuedCommandComplete.c) |
| `cm_IsQueuedCommandComplete` | C source | RELOC | GOLDTL `0x004c41c0` | [`cm_IsQueuedCommandComplete.c`](../../../../src/Develop/DieGildeAddOn/command/cm_IsQueuedCommandComplete.c) |
| `cm_RecycleCommandQueueNode` | C source | RELOC | GOLDTL `0x004c4aa0` | [`cm_RecycleCommandQueueNode.c`](../../../../src/Develop/DieGildeAddOn/command/cm_RecycleCommandQueueNode.c) |

## Sub-machines

- [Fragment chain completion and reassembly](cm-fragment-reassembly.md): Decides whether a queued command may run. A command that names a follow up tick must wait until every type 7 fragment of its chain is in the execute queue. The chain is then copied into cm_IncomingPacketData.

## Notes

- The three log strings are built with sprintf into local buffers and are not passed to a log call in this build.
- cm_ExecCommand always returns 0.
