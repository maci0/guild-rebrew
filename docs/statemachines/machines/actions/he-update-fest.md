# Fest (dinner party) action

Generated from [`data/actions/he-update-fest.json`](../../data/actions/he-update-fest.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 55. he_StartFest schedules the Fest (feast) 24 hours ahead and, when +0xc0 is 1, sends an invitation (kind 0x36) to each of the four guests. he_UpdateFest then resolves the party with gm_ResolveDinnerParty, reports the result to a player host and asks for the end of the action. Kind 0x37 is HE_FEST (feast) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-update-fest)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 7 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Fest (dinner party) action](../../svg/actions/he-update-fest.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Party scheduled" as s1
    state "-1 / -2 End requested" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: start [hold]
    s0 --> s1: start
    s1 --> s1: step [hold]
    s1 --> s2: step [room_missing]
    s1 --> s2: step
    s2 --> s3: step
    any_state --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | The action record exists but its start handler has not run yet. |  |
| 0 Party scheduled | `0` | normal | The Fest (dinner party) is announced and the guests are invited. The party itself takes place when the due time is reached. |  |
| -1 / -2 End requested | `-1, -2` | normal | End or cancel was requested. The next handler call cleans up and frees the record. |  |
| Freed |  | final | The party is over or was cancelled. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `hold` | 0 Party scheduled | The Fest (dinner party) is on hold when it is created, so no date is set and no guest is invited. Only action_state = 0 is written. |  |  | `he_StartFest.c:32` |
| 1 | Created | start |  | 0 Party scheduled | The party is set for the next day at 20:00 and the guests are invited. Due time is now plus 24 hours, +0x56 = 0x14, +0x58 = 0. Invitations go out when send_invites, then cm_SendSetHE(0). |  | `gm_AddTime` `cm_SendCopyEntityData` `cm_SendSetHE` | `he_StartFest.c:58` |
| 2 | 0 Party scheduled | step | `hold` | 0 Party scheduled | The record is on hold (flag 4 at +0x78), so the handler leaves it untouched this call. |  |  | `he_UpdateFest.c:113` |
| 3 | 0 Party scheduled | step | `room_missing` | -1 / -2 End requested | The host's home has no room object for the party (object 0x17), so it does not take place. Due now, cm_SendSetHE(-1). |  | `cm_SendSetHE` | `he_UpdateFest.c:120` |
| 4 | 0 Party scheduled | step |  | -1 / -2 End requested | Builds the party from the room object 0x17 (or from the record's own guest ids) and resolves it. If the result is 0 and the host is a player (type 6 or 7) a summary message 0x1787 with one line per guest is posted. Then cm_SendSetHE(-1). | `resolved = 1` | `gm_ResolveDinnerParty` `he_PostEntityMessage` `cm_SendSetHE` | `he_UpdateFest.c:207` |
| 5 | -1 / -2 End requested | step |  | Freed | The party is over (or was cancelled) and its record is removed. |  | `he_FreeAction` | `he_UpdateFest.c:109` |
| 6 | any state | cancel |  | -1 / -2 End requested | Another part of the game cancels the action (the record owner died, the building is gone or the player aborted). The handler sees -1 or -2 on its next call. |  |  | `he_UpdateFest.c:108` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | start handler | The start handler runs once when the record is created. |
| `step` | handler call | One call of the run handler, made when the due time at +0x52 is reached. |
| `cancel` | cancel (-1 / -2) | action_state is set to -1 or -2 from outside (cm_ExSetHE or a cancel request). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hold` | input | bool | 0 |  | flags & 4 at +0x78. |
| `room_missing` | input | bool | 0 |  | The owner (+0x0c) resolves but its home has no object 0x17. |
| `send_invites` | input | bool | 1 |  | +0xc0 equals 1 when the start handler runs. |
| `resolved` | output | bool | 0 |  | gm_ResolveDinnerParty was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_UpdateFest` | C source | RELOC | GOLDTL `0x0054b940` | [`he_UpdateFest.c`](../../../../src/Develop/DieGildeAddOn/game/he_UpdateFest.c) |
| `he_StartFest` | C source | RELOC | GOLDTL `0x0054b820` | [`he_StartFest.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartFest.c) |

## Notes

- he_UpdateFest also has a case 1 (line 190) that only sends cm_SendSetHE(-1). No code in the two source files sets action_state to 1, so the state is left out.
- In the branch where the room object is missing (g == 0, line 165) the C reads g->ids[i]; this matches the recompiled bytes and is kept as is.
- The source file carries an ADDRESS annotation for GOLDDETL only; functions.tsv lists GOLDTL 0x0054b940 as RELOC.
- Registered in he_RegisterEventHandlers.c:168 as kind 55.
