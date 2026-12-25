# Command status slot

Generated from [`data/commands/cm-command-status-slot.json`](../../data/commands/cm-command-status-slot.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md)

One of 0x8000 ten byte records that report the outcome of a request to the code that issued it. The slot is pending from queuing until the command comes back and runs, then holds success or failure plus a result pointer.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-command-status-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 10 | `cm_CommandStatusQueue[handle].status` |

Reviewed: a second reader compared every transition with the code.

![Command status slot](../../svg/commands/cm-command-status-slot.svg)

```mermaid
stateDiagram-v2
    state "1 Done (or never used)" as s0
    state "0 Pending" as s1
    state "2 Failed or executing" as s2
    [*] --> s0
    s0 --> s1: enqueue
    s2 --> s1: enqueue
    s1 --> s2: exec-begin
    s2 --> s0: handler-ok
    s2 --> s2: handler-fail
    s2 --> s2: handler-ok-2
    s1 --> s2: connection-closed
    s0 --> s2: connection-closed
    s1 --> s0: reset
    s2 --> s0: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 1 Done (or never used) | `1` | initial | The request succeeded, or the handle was never used. Callers treat 1 as 'done'. |  |
| 0 Pending | `0` | normal | The request is on its way to the server or back. Callers keep waiting. |  |
| 2 Failed or executing | `2` | normal | The request failed, or it is just now being executed, or it is one of the character commands whose handler writes 2 on success. Callers that see 2 after the step treat the action as refused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 1 Done (or never used) | enqueue |  | 0 Pending | A new request takes this handle. |  |  | `cm_EnqueueClientPacket:33` |
| 1 | 2 Failed or executing | enqueue |  | 0 Pending | The handle number comes round again after 0x8000 requests and is taken by a new request. Slots are reused after 0x8000 ticks. |  |  | `cm_EnqueueClientPacket:33` |
| 2 | 0 Pending | exec-begin |  | 2 Failed or executing | The command has come back from the server and is about to run. Failure is assumed until the handler says otherwise. | `kind = 0`<br>`has_result = 0` |  | `cm_ExecCommand:83` |
| 3 | 2 Failed or executing | handler-ok |  | 1 Done (or never used) | The handler applied the change and reports success, with a pointer to what it created if anything. Each handler writes result[0] = 1 itself. The cited line is the simplest case, cm_ChkCommandType. | `kind = result_kind`<br>`has_result = result_kind != 0 && result_kind != 8` |  | `cm_ChkCommandType:10` |
| 4 | 2 Failed or executing | handler-fail |  | 2 Failed or executing | The handler refused the command. The handle keeps the failure mark. Some handlers set a kind byte on failure, for example cm_ExProdObjekt writes 8 or 6 into byte 1. |  |  | `cm_ExecCommand:117` |
| 5 | 2 Failed or executing | handler-ok-2 |  | 2 Failed or executing | The handler succeeded but writes status 2, kind and result itself, so the slot looks the same as a refusal and cm_AreQueuedCommandsDone reports -1. Handlers doing this: commands 0x2e, 0x30, 0x31, 0x32, 0x33, 0x34 (kind 7), 0x36, 0x37 and 0x3e (kind 1). | `kind = result_kind`<br>`has_result = result_kind != 0` |  | `cm_SetCharacterPosition:13` |
| 6 | 0 Pending | connection-closed |  | 2 Failed or executing | The connection broke while the request was under way. It will never be answered, so it counts as failed. | `kind = 0`<br>`has_result = 0` |  | `cm_ExecCommand:21` |
| 7 | 1 Done (or never used) | connection-closed |  | 2 Failed or executing | The connection broke. All handles are forced to 'failed' so that no caller waits forever. The drain loop writes 2 into every slot, used or not. |  |  | `cm_ExecCommand:30` |
| 8 | 0 Pending | reset |  | 1 Done (or never used) | A new session starts and old handles are cleared. |  |  | `cm_InitCommandQueue:27` |
| 9 | 2 Failed or executing | reset |  | 1 Done (or never used) | A new session starts and old failures are forgotten. |  |  | `cm_InitCommandQueue:27` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enqueue` | request queued | A request is queued and takes this handle. |
| `exec-begin` | cm_ExecCommand reaches the reply | The request has come back and is about to run. |
| `handler-ok` | handler writes status 1 | The handler applied the change. |
| `handler-ok-2` | handler succeeds with status 2 | A character or scene handler did its work but writes 2 into the status byte, as cm_SetCharacterPosition and the other character commands do. |
| `handler-fail` | handler returns without status 1 | The handler refused the command. |
| `connection-closed` | connection lost | The connection to the server is lost. |
| `reset` | queues reset | A new session clears all handles. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `result_kind` | input | int | 0 | 0 = no object, 1 = Spieler or character record, 2 = Gebaeude record, 3 = Objekt record, 4 = Handlung record, 5 = plant record, 6 = Straftat record, 7 = character scene instance, a heap pointer (commands 0x34 cm_ExSpawnBuildingCharacter with status 2 and 0x35 cm_ExChrGotoBuilding with status 1), 8 = cutscene reply; the pointer is 0 except for cm_ExSendCutInfo, which returns the participant slot, 9 = cutscene record | Byte 1 the handler writes into the slot. |
| `kind` | output | int | 0 |  | Slot byte 1 (f1). |
| `has_result` | output | bool | 0 |  | Slot result pointer at +6 is nonzero. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_EnqueueClientPacket` | C source | RELOC | GOLDTL `0x004c4330` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExecCommand` | C source | RELOC | GOLDTL `0x004c4b00` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_InitCommandQueue` | C source | RELOC | GOLDTL `0x004c3e30` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_GetCommandStatus` | C source | RELOC | GOLDTL `0x004c4450` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_GetCommandResult` | C source | RELOC | GOLDTL `0x004c4480` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_AreQueuedCommandsDone` | C source | RELOC | GOLDTL `0x004c44c0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_FlushPendingDataPackets` | C source | RELOC | GOLDTL `0x004c4090` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ChkCommandType` | C source | EXACT | GOLDTL `0x004c75b0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_SetCharacterPosition` | C source | RELOC | GOLDTL `0x004ca830` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- cm_GetCommandStatus returns the status byte, or -1 for a handle outside 0 to 0x7fff. cm_GetCommandResult returns the pointer at +6, or 0.
- Result kinds were collected from the handlers in command.c and the client handler files.
- Status 2 is ambiguous for a reader: it is written before the handler runs and stays when the handler fails.
- cm_EnqueueClientPacket returns -1 and takes no slot when the connection is closed, or when the packet buffer of the next handle is still in the send buffer or still queued (cm_EnqueueClientPacket:9-22). cm_FlushPendingDataPackets gives every 128 byte fragment of a long payload its own handle with status 0.
