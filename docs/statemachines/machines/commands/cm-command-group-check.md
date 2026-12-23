# Command group hold and all-or-nothing check

Generated from [`data/commands/cm-command-group-check.json`](../../data/commands/cm-command-group-check.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md)

Commands between a type 5 packet and a type 6 packet form a group. The queue walker holds the group until the type 6 packet is present, then runs every member's check handler. The result is written into the type bytes: 1 for accepted, 2 for rejected.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-command-group-check)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 8 | `held / node->cmd` |

Reviewed: a second reader compared every transition with the code.

![Command group hold and all-or-nothing check](../../svg/commands/cm-command-group-check.svg)

```mermaid
stateDiagram-v2
    state "No group open" as s0
    state "Group open, members held" as s1
    state "Run member checks" as s2
    state "Accepted" as s3
    state "Rejected" as s4
    [*] --> s0
    s0 --> s1: packet [type == 5]
    s0 --> s0: packet [type != 5]
    s1 --> s2: packet [type == 6]
    s1 --> s1: packet [type != 6]
    s2 --> s4: [check_failed]
    s2 --> s3
    s3 --> s0: resume
    s4 --> s0: resume
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No group open |  | initial | Commands run one by one as they arrive. held == 0. |  |
| Group open, members held |  | normal | A group has started. Its members wait until the whole group has arrived. held points at the type 5 packet. Every later packet is skipped, so nothing after the group start runs either. |  |
| Run member checks |  | choice | The whole group is here. Every member is tested before any of them is allowed to change the world. Walks from the packet after the head until a packet of type 6. The loop stops early on the first failing check. | [Group check handler dispatch](cm-chain-check-dispatch.md) |
| Accepted | `1` | normal | Every member passed. The group will now run in order. Head and terminator get type 1. The members keep their command ids. |  |
| Rejected | `2` | normal | One member would fail, so the whole group is cancelled. The player's combined action (for example pay and receive) does not happen at all. Head, every member and the terminator get type 2. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No group open | packet | `type == 5` | Group open, members held | A group start arrives. From here on commands are held back. Server twin: server.c:1652. |  |  | `cm_IsQueuedCommandComplete.c:111` |
| 1 | No group open | packet | `type != 5` | No group open | An ordinary command outside any group. It runs on its own. |  |  | `cm_IsQueuedCommandComplete.c:127` |
| 2 | Group open, members held | packet | `type == 6` | Run member checks | The group end arrives, so the group is complete and can be judged. Server twin: server.c:1657. |  | `cm_CheckCommandGroup` | `cm_IsQueuedCommandComplete.c:116` |
| 3 | Group open, members held | packet | `type != 6` | Group open, members held | One more command of the group arrives and waits, because the group runs as a whole or not at all. pass = 0. Server twin: server.c:1666. |  |  | `cm_IsQueuedCommandComplete.c:125` |
| 4 | Run member checks | automatic | `check_failed` | Rejected | A member's precondition does not hold. | `head_mark = 2`<br>`member_mark = 2` |  | `command.c:1972` |
| 5 | Run member checks | automatic |  | Accepted | Every command of the group may run, so the whole group is accepted. | `head_mark = 1`<br>`member_mark = 1` |  | `command.c:1962` |
| 6 | Accepted | resume |  | No group open | The walker resumes at the head. Type 1 dispatches to cm_MarkAndReturn, then each member runs through its normal handler, then the terminator (type 1). |  |  | `cm_IsQueuedCommandComplete.c:122` |
| 7 | Rejected | resume |  | No group open | Every packet of the group now dispatches to slot 2, cm_RejectCommand, which returns 1. On the server that sends the packet back to its sender only (server.c:1730). |  |  | `cm_IsQueuedCommandComplete.c:122` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `packet` | walker visits a packet | The queue walker comes to the next packet in the queue. |
| `resume` | walker continues after the check | The verdict is written. The walker goes back to the head of the group. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `type` | input | int | 5 | 0..255 | Type byte of the packet the walker is looking at. |
| `check_failed` | input | bool | 0 |  | Some member's check handler returned nonzero. |
| `head_mark` | output | int | 5 |  | Type byte of the group's first packet after the check. |
| `member_mark` | output | int | 0 |  | 1 when the members keep their ids and will run, 2 when every member was overwritten with 2. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_CheckCommandGroup` | C source | RELOC | GOLDTL `0x004c4d30` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExecCommand` | C source | RELOC | GOLDTL `0x004c4b00` | [`cm_IsQueuedCommandComplete.c`](../../../../src/Develop/DieGildeAddOn/command/cm_IsQueuedCommandComplete.c) |
| `cm_ProcessCommandQueue` | C source | EXACT | SERVER `0x1000aac0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |

## Sub-machines

- [Group check handler dispatch](cm-chain-check-dispatch.md): Routes each member of a command group to its precondition check by command id. Ten ids have a real check, all others map to a no-op. cm_CheckCommandGroup calls the table once per member before any member runs.

## Notes

- cm_CheckCommandGroup returns 1 on both paths, so the 'returned 0' branch of the callers never runs.
- If a check fails, the loop in cm_CheckCommandGroup exits through its condition and jumps to the error path without visiting the remaining members.
- The checks run before any member executes, so a later member is validated against the state before the earlier members changed it.
