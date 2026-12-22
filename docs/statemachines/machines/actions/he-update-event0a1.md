# Zigeuner Betteln (begging tour), action 0xa1: travelling circus troupe

Generated from [`data/actions/he-update-event0a1.json`](../../data/actions/he-update-event0a1.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A begging tour ordered at contact_BETTELN (begging) in the camp of the Zigeuner (travelling people). Run handler of action kind 0xa1. Up to four actors walk to a target building, perform there, collect a yield and move on while the time budget in +0xb0 lasts, then walk home and the yield is paid out.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-update-event0a1)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 14 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Zigeuner Betteln (begging tour), action 0xa1: travelling circus troupe](../../svg/actions/he-update-event0a1.svg)

```mermaid
stateDiagram-v2
    state "0 Pick target and send troupe" as s0
    state "1 Walk to target" as s1
    state "2 Perform" as s2
    state "-1 / -2 End requested" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s4: step [actors == 0]
    s1 --> s4: step [actors == 0]
    s2 --> s4: step [actors == 0]
    s3 --> s4: step
    s0 --> s3: step [!target_found]
    s0 --> s1: step [remaining ＞ 0]
    s0 --> s1: step
    s1 --> s3: step [!target_found]
    s1 --> s1: step [!all_arrived]
    s1 --> s3: step [remaining ≤ 0]
    s1 --> s2: step
    s2 --> s3: step [!target_found]
    s2 --> s0: step
    any_state --> s3: cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Pick target and send troupe | `0` | initial | The circus troupe is between performances. It either picks the next building to perform at or, when its time is used up, heads home. |  |
| 1 Walk to target | `1` | normal | The troupe members are walking to the chosen building. The game waits until all of them have arrived. |  |
| 2 Perform | `2` | normal | The troupe performs its tricks in front of the building. After the show the takings are added up. |  |
| -1 / -2 End requested | `-1, -2` | normal | End or cancel was requested. The next handler call cleans up and frees the record. |  |
| Freed |  | final | The troupe's tour is over. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Pick target and send troupe | step | `actors == 0` | Freed | None of the four actor ids at +0x8c resolves. |  | `he_FreeAction` | `he_UpdateEvent0a1.c:62` |
| 1 | 1 Walk to target | step | `actors == 0` | Freed | None of the four actor ids at +0x8c resolves. |  | `he_FreeAction` | `he_UpdateEvent0a1.c:62` |
| 2 | 2 Perform | step | `actors == 0` | Freed | None of the four actor ids at +0x8c resolves. |  | `he_FreeAction` | `he_UpdateEvent0a1.c:62` |
| 3 | -1 / -2 End requested | step |  | Freed | Releases the action slot of every remaining actor. |  | `he_AssignActionSlot` `he_FreeAction` | `he_UpdateEvent0a1.c:62` |
| 4 | 0 Pick target and send troupe | step | `!target_found` | -1 / -2 End requested | The troupe has no building to go to, so the tour ends. action_state = -1, due now. |  |  | `he_UpdateEvent0a1.c:83` |
| 5 | 0 Pick target and send troupe | step | `remaining > 0` | 1 Walk to target | Next performance place. All actors walk there (movement name Bettler). Next call after 10 minutes. | `visits++` | `gm_LookupEntityRecordById` `he_FindNextTargetBuilding0a1` `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` | `he_UpdateEvent0a1.c:94` |
| 6 | 0 Pick target and send troupe | step |  | 1 Walk to target | Time budget used up: each actor is bound to the record again, stops what it does and walks back to the building in +0x10. Next call after 10 minutes. |  | `gm_LookupEntityRecordById` `gm_ResolveEntityById` `gm_SetupEntityQuery` `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` | `he_UpdateEvent0a1.c:94` |
| 7 | 1 Walk to target | step | `!target_found` | -1 / -2 End requested | The target id in +0xd0 no longer resolves. |  |  | `he_UpdateEvent0a1.c:101` |
| 8 | 1 Walk to target | step | `!all_arrived` | 1 Walk to target | Checks again after 5 minutes. |  | `gm_LookupEntityRecordById` `gm_ResolveEntityById` `gm_IsEntityAtBuilding` `gm_AddTime` | `he_UpdateEvent0a1.c:121` |
| 9 | 1 Walk to target | step | `remaining <= 0` | -1 / -2 End requested | The troupe is back home and the owner gets the takings of the tour. The actors are released, the collected yield is paid out and action_state = -1. |  | `gm_LookupEntityRecordById` `gm_ResolveEntityById` `gm_IsEntityAtBuilding` `he_AssignActionSlot` `he_AwardEvent0a1Yield` | `he_UpdateEvent0a1.c:132` |
| 10 | 1 Walk to target | step |  | 2 Perform | Each actor with a character instance queues eight random zirkus/* animations. Next call after 2 hours. |  | `gm_LookupEntityRecordById` `gm_ResolveEntityById` `gm_IsEntityAtBuilding` `gm_AddTime` `gm_RandomMod` `cm_RequestPlayAnimation` | `he_UpdateEvent0a1.c:138` |
| 11 | 2 Perform | step | `!target_found` | -1 / -2 End requested | The building the troupe performs at was removed during the show, so the tour ends. |  |  | `he_UpdateEvent0a1.c:101` |
| 12 | 2 Perform | step |  | 0 Pick target and send troupe | The show is over: the members stop their animations, the takings of this stop are added and the tour time is reduced. | `remaining -= 0x78` | `gm_LookupEntityRecordById` `gm_ResolveEntityById` `cm_SendCancelCharacterActions` `he_AccumulateEvent0a1Yield` | `he_UpdateEvent0a1.c:162` |
| 13 | any state | cancel |  | -1 / -2 End requested | Another part of the game cancels the action (the record owner no longer exists, the building is gone or the player aborted). The handler sees -1 or -2 on its next call. |  |  | `he_UpdateEvent0a1.c:58` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | handler call | One call of the run handler, made when the due time at +0x52 is reached. |
| `cancel` | cancel (-1 / -2) | action_state is set to -1 or -2 from outside (cm_ExSetHE or a cancel request). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `actors` | input | int | 2 | 0..4 | Number of actor ids at +0x8c that still resolve. |
| `target_found` | input | bool | 1 |  | The target building lookup succeeds. |
| `all_arrived` | input | bool | 1 |  | gm_IsEntityAtBuilding is nonzero for every actor. |
| `remaining` | internal | int | 240 |  | Time budget at +0xb0. he_InitEvent0a1 sets 0xf0; each performance costs 0x78. |
| `visits` | output | int | 0 |  | Counter at +0xbc, incremented for every performance place picked. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_UpdateEvent0a1` | C source | RELOC | GOLDTL `0x0057d0d0` | [`he_UpdateEvent0a1.c`](../../../../src/Develop/DieGildeAddOn/game/he_UpdateEvent0a1.c) |

## Notes

- The function writes action_state directly and sets the due time at +0x52 itself; it does not use cm_SendSetHE.
- Start handler he_InitEvent0a1 (he_RegisterZigeunerHandlers.c:24) belongs to another part.
