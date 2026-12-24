# Office candidate spawn slot

Generated from [`data/actions/action-daily-council-candidate-slot.json`](../../data/actions/action-daily-council-candidate-slot.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Daily office candidate event (action 0x86)](action-daily-council-event.md)

One of the two candidate command slots (+0xb4, +0xb8) of the daily office candidate event. A slot holds the id of an amt_SpawnOfficeCandidate command until the command finishes, then files the application and returns to -1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-daily-council-candidate-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `e->b4 or e->b8 (-1 = empty)` |

Reviewed: a second reader compared every transition with the code.

![Office candidate spawn slot](../../svg/actions/action-daily-council-candidate-slot.svg)

```mermaid
stateDiagram-v2
    state "-1 Empty" as s0
    state "Command id stored" as s1
    [*] --> s0
    s0 --> s1: fill [spawn]
    s1 --> s0: poll [status == 1]
    s1 --> s0: poll [status == 2]
    s1 --> s1: poll [status == 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 Empty | `-1` | initial | Counts as resolved in the n == 2 test. |  |
| Command id stored |  | normal | A candidate character was requested for the office and the spawn command has not been answered yet. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -1 Empty | fill | `spawn` | Command id stored | he_RunDailyCouncilEvent:42 for +0xb4, he_RunDailyCouncilEvent:43 for +0xb8. |  | `amt_SpawnOfficeCandidate` | `he_RunDailyCouncilEvent:42` |
| 1 | Command id stored | poll | `status == 1` | -1 Empty | he_RunDailyCouncilEvent:49-53 for +0xb4, 106-110 for +0xb8. | `applied++` | `cm_GetCommandResult` `amt_PurchaseOfficeApplication` | `he_RunDailyCouncilEvent:53` |
| 2 | Command id stored | poll | `status == 2` | -1 Empty | Failed spawn: slot cleared without an application (he_RunDailyCouncilEvent:56, he_RunDailyCouncilEvent:72). |  |  | `he_RunDailyCouncilEvent:56` |
| 3 | Command id stored | poll | `status == 0` | Command id stored | Still running: the slot keeps its id and the event stays in state 1. |  |  | `he_RunDailyCouncilEvent:48` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `fill` | state 0 found an office | he_RunDailyCouncilEvent case 0 stores the spawn command id. |
| `poll` | state 1 dispatch | he_RunDailyCouncilEvent case 1 polls the command. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `spawn` | input | bool | 1 |  | Slot gets a spawn command this round: +0xb4 always asks, +0xb8 only when gm_RandomMod(3) != 0. amt_SpawnOfficeCandidate (amt_SpawnOfficeCandidate:8) returns -1 when amt_GetRankLimits fails for the office, and the slot then stays empty. |
| `status` | input | int | 1 | 0 = pending, 1 = done, 2 = failed | cm_GetCommandStatus(slot). |
| `applied` | output | int | 0 |  | amt_PurchaseOfficeApplication calls made for this slot. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunDailyCouncilEvent` | C source | RELOC | GOLDTL `0x0055aca0` | [`he_RunDailyCouncilEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunDailyCouncilEvent.c) |
