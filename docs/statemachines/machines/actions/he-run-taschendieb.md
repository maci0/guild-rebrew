# Taschendieb (pickpocket) round

Generated from [`data/actions/he-run-taschendieb.json`](../../data/actions/he-run-taschendieb.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 97. Up to six thieves of a building roam the town for 0x1e0 minutes. Every six minutes one thief, chosen by a rotating cursor, may pick a pocket and walks to another building. After the time is over all thieves walk home, the loot is paid to the owner and the record is freed. action_state is recomputed from the elapsed time on every call. Kind 0x61 is HE_TASCHENDIEB (pickpocket) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-taschendieb)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 9 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Taschendieb (pickpocket) round](../../svg/actions/he-run-taschendieb.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Roaming" as s1
    state "1 Return and pay out" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s3: create [thieves == 0]
    s0 --> s1: create
    s1 --> s2: step [abort || !owner_ok]
    s1 --> s1: step [!thief_found]
    s1 --> s2: step [time_over]
    s1 --> s1: step [attempts ＞ 0]
    s1 --> s1: step
    s2 --> s3: [building_ok && owner_ok]
    s2 --> s3
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The pickpocket order was accepted and the record exists, but the create handler has not counted the thieves yet. |  |
| 0 Roaming | `0` | normal | The thieves are out in town picking pockets. Due every six minutes. | [Taschendieb thief cursor](he-run-taschendieb-thief-cursor.md) |
| 1 Return and pay out | `1` | choice | The round is over: thieves go home and the owner gets the loot. Written and handled in the same call. |  |
| Freed |  | final | The action is over: he_FreeHandlungsEinheit released the record and its slot can be reused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `thieves == 0` | Freed | No thief is assigned to the order, so there is nothing to run. |  | `he_FreeHandlungsEinheit` | `he_StartTaschendieb:14` |
| 1 | Record allocated | create |  | 0 Roaming | The thieves are counted and start their round in two minutes. The six target ids at +0xac and the cursor at +0xd2 are cleared and the start time is stored at +0xc4. | `attempts = thieves` | `gm_AddTime` | `he_StartTaschendieb:23` |
| 2 | 0 Roaming | step | `abort \|\| !owner_ok` | 1 Return and pay out | The order was aborted or the building's owner no longer exists: the round ends at once. |  |  | `he_RunTaschendieb:54` |
| 3 | 0 Roaming | step | `!thief_found` | 0 Roaming | Cursor reached 6 without a thief: it is reset to 0 and the call returns before the time check and without moving the due time. If none of the six actor ids resolves any more, every call ends here, so the round never reaches state 1; only an abort (-2) or a missing owner ends it. |  |  | `he_RunTaschendieb:38` |
| 4 | 0 Roaming | step | `time_over` | 1 Return and pay out | Eight game hours (0x1e0 minutes) of roaming are over: time to go home and count the loot. |  | `gm_AddTime` | `he_RunTaschendieb:48` |
| 5 | 0 Roaming | step | `attempts > 0` | 0 Roaming | If the thief is idle and has a previous target: up to 0x20 random slots are tried for a victim. A victim whose skill byte +0x82 exceeds the thief's by more than a roll below 0x7e notices the attempt (text 0x19f3), otherwise the amount is taken from it and goes to nobody (cm_RequestTransferCurrencyNoKill with destination -1; text 0x19f2). Only a victim of slot kind 6 or 7 gets the text. The attempt counter drops even when no victim was found in the 0x20 tries. The thief then walks to a random building of type 10, 5, 7, 0x16 or 0xf. | `attempts--` | `gm_RandomMod` `gm_ConvertUnitsToAmount` `gm_AccumulateTyped2` `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` `gm_StartFilteredEntitySearch` `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` | `he_RunTaschendieb:107` |
| 6 | 0 Roaming | step |  | 0 Roaming | No attempts left, or first walk of this thief: only the walk to the next building. |  | `gm_StartFilteredEntitySearch` `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` | `he_RunTaschendieb:175` |
| 7 | 1 Return and pay out | automatic | `building_ok && owner_ok` | Freed | Each thief rolls 3 to 6 takes, walks home and is released. The sum, raised by building tech effect 1, goes to the owner and is added to the building field +0x4d. For a human owner (state 6) it is also added to field +0x18 of his entity table entry, and he gets text 0x19f4 unless gm_FindBuildingOwner returns a record with bit 0x01 at +0x1b4 set. | `paid = 1` | `gm_SetupEntityQuery` `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `gm_ConvertUnitsToAmount` `gm_RandomMod` `gm_GetBuildingTechEffect` `cm_RequestTransferCurrencyNoKill` `gm_GetEntityTableEntry` `gm_FindBuildingOwner` `io_sprintf` `he_PostEntityMessage` `he_FreeHandlungsEinheit` | `he_RunTaschendieb:262` |
| 8 | 1 Return and pay out | automatic |  | Freed | Building or owner is gone: the record is released without paying anything out. |  | `he_FreeHandlungsEinheit` | `he_RunTaschendieb:262` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartTaschendieb() | Create handler, called once. |
| `step` | he_RunTaschendieb() | One call of the run handler for this action record. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `thieves` | input | int | 3 | 0..6 | Actor ids at +0x8c that are not -1 when the action is created. |
| `owner_ok` | input | bool | 1 |  | The acting entity resolves: the owner slot of building f_10, or the entity f_d4. |
| `building_ok` | input | bool | 1 |  | The thieves' building f_10 resolves. |
| `thief_found` | input | bool | 1 |  | The cursor scan found a live thief before index 6. |
| `time_over` | input | bool | 0 |  | More than 0x1e0 minutes passed since the start time at +0xc4. |
| `abort` | input | bool | 0 |  | action_state is -2. |
| `attempts` | internal | int | 0 | 0..6 | Byte +0xd8: pickpocket attempts left, seeded with the thief count. |
| `paid` | output | bool | 0 |  | The loot was transferred to the owner. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunTaschendieb` | C source | EXACT | GOLDTL `0x00552a60` | [`he_events.c`](../../../../src/Develop/DieGildeAddOn/messages/he_events.c) |
| `he_StartTaschendieb` | C source | EXACT | GOLDTL `0x005529a0` | [`he_events.c`](../../../../src/Develop/DieGildeAddOn/messages/he_events.c) |

## Sub-machines

- [Taschendieb thief cursor](he-run-taschendieb-thief-cursor.md): Byte +0xd2 of the Taschendieb action selects which of the six actor ids acts on a call. The scan starts at the cursor, skips ids that do not resolve and stops at the first live thief. Reaching 6 without a thief resets the cursor to 0 and ends the call. Kind 0x61 is HE_TASCHENDIEB (pickpocket) in he_ActionNames.

## Notes

- A cancel request (-1) has no special handling: he_RunTaschendieb:48 overwrites action_state with 0 or 1 on the next call.
- In state 0 the thief acts only if the field at +0x128 of its character instance is 0 (he_RunTaschendieb:59). A busy thief skips the turn; this is folded into the last transition.
- The victim search loop at he_RunTaschendieb:82-106 is one compound condition. Since he_RunTaschendieb is RELOC in GOLDTL (0x00552a60) and GOLDDETL, its order is the native one: a random slot of 0x300 is accepted, ending the loop, when it is in use (+0 != 0xffff), +8 > 0, +2 < 10, +0x165 is neither 1 nor 2, it is not the thief's own house and its wealth (gm_AccumulateTyped2) is at least the amount to steal; a slot that passes every test but is too poor is rejected and the victim cleared; any other slot is skipped. At most 0x20 slots are tried per attempt.
