# Heimsuchung (haunting) action

Generated from [`data/actions/action-heimsuchung.json`](../../data/actions/action-heimsuchung.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x88, Heimsuchung (a Friedhof character haunts a building). State changes go through cm_SendSetHE and each call first waits for the pending command. The haunter walks to the target building (0 to 2), the haunting is announced and a wait is scheduled (2 to 3), the haunter walks home (3 to 4), is released (4 to 5) and the action ends (5 to -1).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-heimsuchung)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 8 | 25 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Heimsuchung (haunting) action](../../svg/actions/action-heimsuchung.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Depart" as s1
    state "2 Walking to target" as s2
    state "3 Haunting" as s3
    state "4 Walking home" as s4
    state "5 Done" as s5
    state "-1 / -2 Ending" as s6
    state "Freed" as s7
    state "any state" as any_state
    [*] --> s0
    s0 --> s6: start [duplicate]
    s0 --> s6: start [!duplicate && !haunter_found]
    s0 --> s1: start [!duplicate && haunter_found]
    any_state --> s7: tick [!haunter_found]
    s6 --> s7: tick
    s1 --> s1: tick [blocked]
    s2 --> s2: tick [blocked]
    s3 --> s3: tick [blocked]
    s4 --> s4: tick [blocked]
    s5 --> s5: tick [blocked]
    s1 --> s6: tick [!target_found]
    s1 --> s2: tick [target_found]
    s2 --> s2: tick [moving]
    s2 --> s3: tick [!moving && target_found]
    s2 --> s6: tick [!moving && !target_found]
    s3 --> s6: tick [!has_home]
    s3 --> s4: tick [has_home]
    s4 --> s6: tick [!has_home]
    s4 --> s4: tick [has_home && moving]
    s4 --> s5: tick [has_home && !moving]
    s5 --> s6: tick
    s1 --> s6: cancel
    s2 --> s6: cancel
    s3 --> s6: cancel
    s4 --> s6: cancel
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | Record allocated, start handler not yet run. |  |
| 0 Depart | `0` | normal | The haunter is about to leave for the target building. |  |
| 2 Walking to target | `2` | normal | The haunter is on the way to the target building. |  |
| 3 Haunting | `3` | normal | Entered with +0x52 = now + 24 hours when the victim exists, otherwise now. |  |
| 4 Walking home | `4` | normal | The haunting is over and the haunter walks back to its home building. |  |
| 5 Done | `5` | normal | The haunter is back home and released; the next call ends the action. |  |
| -1 / -2 Ending | `-1` | normal | The haunting is finished or was cancelled; the next call releases the haunter and frees the record. |  |
| Freed |  | final | The haunting is over or was never started, and the action no longer exists. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `duplicate` | -1 / -2 Ending | Duplicate haunting: cm_SendSetHE(-1) and message 0x5fa with text 0x4096 to the house. |  | `he_StartHandlungSearch` `cm_SendSetHE` `io_FormatTextBuffer` `he_PostEntityMessage` | `he_StartAction0x88.c:29` |
| 1 | Created | start | `!duplicate && !haunter_found` | -1 / -2 Ending | No haunting character was chosen, so the haunting ends before it begins. +0xb4 is -1: cm_SendSetHE(-1). |  | `cm_SendSetHE` | `he_StartAction0x88.c:45` |
| 2 | Created | start | `!duplicate && haunter_found` | 0 Depart | First call at now + 1 minute, cm_SendSetHE(0), and the house entity pays action points: gm_ModifyHealth(house entity, -(+0xb8)). |  | `gm_AddTime` `cm_SendSetHE` `gm_ModifyHealth` | `he_StartAction0x88.c:48` |
| 3 | any state | tick | `!haunter_found` | Freed | Checked first on every call, in every state. |  | `gm_LookupEntityRecordById` `he_FreeAction` | `he_RunHeimsuchung.c:40` |
| 4 | -1 / -2 Ending | tick |  | Freed | The record is freed, but the haunter is not released: he_AssignActionSlot(0, 0, haunter, action) gets this action pointer, not 0, and returns at once when the haunter is still assigned to this action (GOLDTL 0x00529193). A haunter that is no longer assigned to it (released in state 4 or taken off the action) is assigned to it again just before he_FreeAction zeroes the record. |  | `he_AssignActionSlot` `he_FreeAction` | `he_RunHeimsuchung.c:46` |
| 5 | 0 Depart | tick | `blocked` | 0 Depart | A state change sent earlier has not been confirmed yet, so this call does nothing. |  |  | `he_RunHeimsuchung.c:50` |
| 6 | 2 Walking to target | tick | `blocked` | 2 Walking to target | A state change sent earlier has not been confirmed yet, so this call does nothing. |  |  | `he_RunHeimsuchung.c:50` |
| 7 | 3 Haunting | tick | `blocked` | 3 Haunting | A state change sent earlier has not been confirmed yet, so this call does nothing. |  |  | `he_RunHeimsuchung.c:50` |
| 8 | 4 Walking home | tick | `blocked` | 4 Walking home | A state change sent earlier has not been confirmed yet, so this call does nothing. |  |  | `he_RunHeimsuchung.c:50` |
| 9 | 5 Done | tick | `blocked` | 5 Done | A state change sent earlier has not been confirmed yet, so this call does nothing. |  |  | `he_RunHeimsuchung.c:50` |
| 10 | 0 Depart | tick | `!target_found` | -1 / -2 Ending | The target building no longer exists, so the haunting is called off before the haunter leaves. | `slot_held = 1` | `he_AssignActionSlot` `gm_StartFilteredEntitySearch` `cm_SendSetHE` | `he_RunHeimsuchung.c:67` |
| 11 | 0 Depart | tick | `target_found` | 2 Walking to target | Assign the haunter to the action, start the walk to the target (tag "HEIMSUCHUNG", movement id kept at +0xbc), cm_SendSetHE(2). The command id is not stored on this path. | `slot_held = 1` | `he_AssignActionSlot` `ch_StartMovement` `cm_SendSetHE` | `he_RunHeimsuchung.c:72` |
| 12 | 2 Walking to target | tick | `moving` | 2 Walking to target | Still walking: retry in 4 minutes, cm_SendSetHE(2). |  | `gm_AddTime` `cm_SendSetHE` | `he_RunHeimsuchung.c:79` |
| 13 | 2 Walking to target | tick | `!moving && target_found` | 3 Haunting | Arrived. With a victim: +0x52 = now + 24 hours and he_NotifyHeimsuchung(house slot, victim, end time). cm_SendSetHE(3). | `notified = victim_found` | `gm_StartFilteredEntitySearch` `gm_LookupEntityRecordById` `gm_AddTime` `he_NotifyHeimsuchung` `cm_SendSetHE` | `he_RunHeimsuchung.c:93` |
| 14 | 2 Walking to target | tick | `!moving && !target_found` | -1 / -2 Ending | The haunter arrived but the target building is gone, so the haunting is called off. |  | `cm_SendSetHE` | `he_RunHeimsuchung.c:97` |
| 15 | 3 Haunting | tick | `!has_home` | -1 / -2 Ending | The haunter has no home building to return to, so the action ends here. |  | `cm_SendSetHE` | `he_RunHeimsuchung.c:102` |
| 16 | 3 Haunting | tick | `has_home` | 4 Walking home | Walk to the home building, cm_SendSetHE(4). |  | `ch_StartMovement` `cm_SendSetHE` | `he_RunHeimsuchung.c:113` |
| 17 | 4 Walking home | tick | `!has_home` | -1 / -2 Ending | The haunter lost its home building while walking back, so the action ends. |  | `cm_SendSetHE` | `he_RunHeimsuchung.c:118` |
| 18 | 4 Walking home | tick | `has_home && moving` | 4 Walking home | Still walking: retry in 4 minutes. |  | `gm_AddTime` | `he_RunHeimsuchung.c:123` |
| 19 | 4 Walking home | tick | `has_home && !moving` | 5 Done | Release the haunter, cm_SendSetHE(5), and add max(1, (+0xb8) >> 1) + 1 to the day field of the +0x52 time. | `slot_held = 0` | `he_AssignActionSlot` `cm_SendSetHE` | `he_RunHeimsuchung.c:128` |
| 20 | 5 Done | tick |  | -1 / -2 Ending | Nothing is left to do; the action asks to be ended. |  | `cm_SendSetHE` | `he_RunHeimsuchung.c:136` |
| 21 | 0 Depart | cancel |  | -1 / -2 Ending | The haunting is called off before the haunter sets out. Code outside this function writes -1 or -2: he_AssignActionSlot sends -1 when the haunter is taken off the action, the scheduler writes -2 when the acting house is gone. |  |  | `he_RunHeimsuchung.c:44` |
| 22 | 2 Walking to target | cancel |  | -1 / -2 Ending | The haunting is called off while the haunter walks to the target building. Code outside this function writes -1 (haunter taken off the action) or -2 (acting house gone). |  |  | `he_RunHeimsuchung.c:44` |
| 23 | 3 Haunting | cancel |  | -1 / -2 Ending | The haunting is cut short while it is under way. Code outside this function writes -1 (haunter taken off the action) or -2 (acting house gone). |  |  | `he_RunHeimsuchung.c:44` |
| 24 | 4 Walking home | cancel |  | -1 / -2 Ending | The action is cancelled while the haunter walks home. Code outside this function writes -1 (haunter taken off the action) or -2 (acting house gone). |  |  | `he_RunHeimsuchung.c:44` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_StartAction0x88(action) | Start handler of kind 0x88. |
| `tick` | he_RunHeimsuchung(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled or aborted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `haunter_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xb4) finds the haunting character. |
| `blocked` | input | bool | 0 |  | Bit 2 (value 4) of action->flags (+0x78) is set, or pending_command_id is not -1 and its command has not completed. Not checked in the ending state. |
| `target_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xac) finds the target building. |
| `moving` | input | bool | 0 |  | Field +0x128 of the haunter's character instance is nonzero (still walking). |
| `has_home` | input | bool | 1 |  | The haunter has a home building. |
| `victim_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xb0) finds the victim. |
| `duplicate` | input | bool | 0 |  | Start only: another kind 0x88 action of the same house targets the same victim (+0xb0). |
| `notified` | output | bool | 0 |  | he_NotifyHeimsuchung was called. |
| `slot_held` | output | bool | 0 |  | The haunter is assigned to this action through he_AssignActionSlot. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunHeimsuchung` | C source | RELOC | GOLDTL `0x005784d0` | [`he_RunHeimsuchung.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunHeimsuchung.c) |
| `he_StartAction0x88` | C source | RELOC | GOLDTL `0x00578380` | [`he_StartAction0x88.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x88.c) |
| `he_NotifyHeimsuchung` | C source | RELOC | GOLDTL `0x005b2ee0` | [`he_NotifyHeimsuchung.c`](../../../../src/Develop/DieGildeAddOn/game/he_NotifyHeimsuchung.c) |

## Sub-machines

- [Heimsuchung: create decision (kind 0x88)](he-start-action0x88.md): Create handler of the Heimsuchung (haunting) action. A house may haunt a given target only once at a time; otherwise the acting house pays f_b8 action points and the action is armed. Create step of the parent machine action-heimsuchung.

## Notes

- cm_SendSetHE(n, action) is a network command; the new action_state arrives when the command completes. The machine applies it at once and folds the wait into the blocked input.
- State value 1 is never written or handled.
- State 0 calls cm_GetCommandStatus(-1) and returns when it is 0 (he_RunHeimsuchung.c:60). cm_GetCommandStatus (RELOC, GOLDTL 0x004c4450) returns -1 for any id outside 0..0x7fff, so the test never returns and state 0 always goes on.
- he_StartAction0x88 returns without doing anything when bit 4 of flags is set.
- In the ending state he_AssignActionSlot(0, 0, haunter, action) is called with the action pointer, as in state 0, before the free (line 35).
- The shared body also binds GOLD 0x00570030; its behavior has not been compared with this machine. GOLDDETL 0x0055e3a0 and GOLDTL 0x005784d0 are RELOC.
