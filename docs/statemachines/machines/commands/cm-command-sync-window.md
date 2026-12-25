# Batch completion window

Generated from [`data/commands/cm-command-sync-window.json`](../../data/commands/cm-command-sync-window.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md)

Lets a caller queue several commands and wait for all of them. cm_BeginCommandSync and cm_EndCommandSync record the tick range, cm_AreQueuedCommandsDone scans the status slots of that range.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-command-sync-window)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 5 | 10 | `cm_CommandSyncStart, cm_CommandSyncEnd` |

Reviewed: a second reader compared every transition with the code.

![Batch completion window](../../svg/commands/cm-command-sync-window.svg)

```mermaid
stateDiagram-v2
    state "No window" as s0
    state "Window open" as s1
    state "Window sealed, waiting" as s2
    state "All done" as s3
    state "Done, at least one failed" as s4
    [*] --> s0
    s0 --> s1: begin
    s3 --> s1: begin
    s4 --> s1: begin
    s1 --> s1: request
    s1 --> s2: end
    s2 --> s2: reply-ok [pending ＞ 0]
    s2 --> s2: reply-fail [pending ＞ 0]
    s2 --> s2: query [pending ＞ 0]
    s2 --> s4: query [failed]
    s2 --> s3: query
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No window |  | initial | No batch is being tracked. |  |
| Window open |  | normal | The caller is issuing a batch of commands. Everything queued from now on belongs to it. cm_CommandSyncStart = cm_CommandTick + 1. |  |
| Window sealed, waiting |  | normal | The batch is complete and on its way. The caller polls until all of it has come back. cm_CommandSyncEnd = cm_CommandTick + 1. |  |
| All done | `1` | normal | Every command of the batch was applied. |  |
| Done, at least one failed | `-1` | normal | The batch has finished and at least one command was refused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No window | begin |  | Window open | Game code starts a batch of commands and wants to know when all of them are done. | `pending = 0`<br>`failed = 0` |  | `cm_BeginCommandSync:3` |
| 1 | All done | begin |  | Window open | A caller starts the next batch. | `pending = 0`<br>`failed = 0` |  | `cm_BeginCommandSync:3` |
| 2 | Done, at least one failed | begin |  | Window open | A caller starts a new batch after a failed one. | `pending = 0`<br>`failed = 0` |  | `cm_BeginCommandSync:3` |
| 3 | Window open | request |  | Window open | A command is queued inside the batch. | `pending++` |  | `cm_EnqueueClientPacket:33` |
| 4 | Window open | end |  | Window sealed, waiting | The caller has queued everything and closes the batch. |  |  | `cm_EndCommandSync:3` |
| 5 | Window sealed, waiting | reply-ok | `pending > 0` | Window sealed, waiting | One command of the batch came back and was applied. | `pending--` |  | `cm_ExecCommand:117` |
| 6 | Window sealed, waiting | reply-fail | `pending > 0` | Window sealed, waiting | One command of the batch came back refused. | `pending--`<br>`failed = 1` |  | `cm_ExecCommand:83` |
| 7 | Window sealed, waiting | query | `pending > 0` | Window sealed, waiting | The caller asks and is told to keep waiting. | `ret = 0` |  | `cm_AreQueuedCommandsDone:15` |
| 8 | Window sealed, waiting | query | `failed` | Done, at least one failed | The caller asks. Everything is back but something was refused. | `ret = -1` |  | `cm_AreQueuedCommandsDone:18` |
| 9 | Window sealed, waiting | query |  | All done | The caller asks. Everything is back and was applied. | `ret = 1` |  | `cm_AreQueuedCommandsDone:25` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `begin` | cm_BeginCommandSync() | A caller starts a batch of commands it wants to wait for. |
| `request` | command queued | A command is queued inside the batch. |
| `end` | cm_EndCommandSync() | The caller has queued the whole batch. |
| `reply-ok` | a command finishes with status 1 | A command of the batch came back and succeeded. |
| `reply-fail` | a command finishes with status 2 | A command of the batch came back refused. |
| `query` | cm_AreQueuedCommandsDone() | The caller asks whether the batch is finished. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `pending` | internal | int | 0 |  | Slots of the window with status 0. |
| `failed` | internal | bool | 0 |  | Some slot of the window has status 2. |
| `ret` | output | int | 0 |  | Last result of cm_AreQueuedCommandsDone. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_BeginCommandSync` | C source | RELOC | GOLDTL `0x004c44a0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_EndCommandSync` | C source | RELOC | GOLDTL `0x004c44b0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_AreQueuedCommandsDone` | C source | RELOC | GOLDTL `0x004c44c0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_EnqueueClientPacket` | C source | RELOC | GOLDTL `0x004c4330` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExecCommand` | C source | RELOC | GOLDTL `0x004c4b00` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- The scan returns 0 at the first pending slot it meets, so a failed slot before a pending one is not reported until everything has finished.
- Replies can also arrive while the window is still open. The simulator only counts them after the seal.
- Status 2 is also what several character command handlers write on success (see cm-command-status-slot), so a batch containing such a command ends as -1 although it worked. The callers read here (gm_CreateSetupFamily:30, GOLD.cut_SetupBattleArena:229) only wait for a nonzero result and do not test for -1.
- cm_BeginCommandSync can be called again at any time and simply moves the start; an empty window (start equal to end) or a start above the end makes the scan return 1 at once, since the ticks are compared unsigned.
