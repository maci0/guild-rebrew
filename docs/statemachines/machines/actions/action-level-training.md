# Berufsausbildung (vocational training), kind 0x5e (HE_BERUFSAUSBILDUNG)

Generated from [`data/actions/action-level-training.json`](../../data/actions/action-level-training.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A character learns a profession in three daily sessions. Kind 0x5e, HE_BERUFSAUSBILDUNG (vocational training) in he_ActionNames. Each session books the fee at +0xb4 as a money entry for the entity at +0xac. After the third the trainee (the house of the record) gains 16 to 31 in two job attributes, receives the new rank and the action ends. Every tick is gated by the suspend flag and by the pending command.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-level-training)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 12 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Berufsausbildung (vocational training), kind 0x5e (HE_BERUFSAUSBILDUNG)](../../svg/actions/action-level-training.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Training sessions" as s1
    state "1 Apply level" as s2
    state "-1 / -2 Ended" as s3
    state "Freed" as s4
    [*] --> s0
    s0 --> s3: start [duplicate]
    s0 --> s1: start [!duplicate]
    s1 --> s1: tick [suspended || cmd_pending]
    s2 --> s2: tick [suspended || cmd_pending]
    s1 --> s3: tick [!payer_found]
    s1 --> s2: tick [sessions ≥ 2]
    s1 --> s1: tick [sessions ＜ 2]
    s2 --> s3: tick [payer_found]
    s2 --> s3: tick [!payer_found]
    s3 --> s4: tick
    s1 --> s3: cancel
    s2 --> s3: cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | Record allocated, start handler not run yet. |  |
| 0 Training sessions | `0` | normal | The trainee attends one session per day. Each tick counts one session, books the fee and moves the due hour (+0x56) forward by 0x18 (24 hours). |  |
| 1 Apply level | `1` | normal | Raises the two job attributes by 16 to 31 each and sets the level. |  |
| -1 / -2 Ended | `-1` | normal | The next tick frees the record. |  |
| Freed |  | final | The training is finished or was called off. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `duplicate` | -1 / -2 Ended | Another level training of this house exists: cm_SendSetHE(-1). |  | `he_StartHandlungSearch` `cm_SendSetHE` | `he_AllocLevelTraining.c:19` |
| 1 | Created | start | `!duplicate` | 0 Training sessions | The character starts a new job level training; the session counter begins at zero. | `sessions = 0` | `cm_SendSetHE` | `he_AllocLevelTraining.c:24` |
| 2 | 0 Training sessions | tick | `suspended \|\| cmd_pending` | 0 Training sessions | Gate: suspended or command not finished. |  |  | `he_RunLevelTraining.c:45` |
| 3 | 1 Apply level | tick | `suspended \|\| cmd_pending` | 1 Apply level | Gate: suspended or command not finished. |  |  | `he_RunLevelTraining.c:45` |
| 4 | 0 Training sessions | tick | `!payer_found` | -1 / -2 Ended | The person who pays no longer exists, so the training is called off: due time = now, cm_SendSetHE(-1). |  | `gm_LookupEntityRecordById` `cm_SendSetHE` | `he_RunLevelTraining.c:81` |
| 5 | 0 Training sessions | tick | `sessions >= 2` | 1 Apply level | The character finishes the third and last day of training, so the new level comes next. cm_SendSetHE((unsigned char) t[0xb8] >= 3) sends state 1. he_RegisterApEvent books -f_b4 as a money entry for the payer with text 0x1a9b. | `sessions++`<br>`message_id = 0x1a9b` | `io_FormatTextBuffer` `cm_SendSetHE` `he_RegisterApEvent` | `he_RunLevelTraining.c:87` |
| 6 | 0 Training sessions | tick | `sessions < 2` | 0 Training sessions | The character finishes the first or second day of training and returns tomorrow. cm_SendSetHE(0), due hour += 0x18. he_RegisterApEvent books -f_b4 as a money entry for the payer with text 0x1a9b. | `sessions++`<br>`message_id = 0x1a9b` | `io_FormatTextBuffer` `cm_SendSetHE` `he_RegisterApEvent` | `he_RunLevelTraining.c:87` |
| 7 | 1 Apply level | tick | `payer_found` | -1 / -2 Ended | The trainee's two job attributes and the new rank are sent, the payer gets message 0x1a9c (icon 0x5f4), cm_SendSetHE(-1). | `level_set = 1`<br>`message_id = 0x1a9c` | `gm_GetJobTrainingAttributes` `gm_RandomMod` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `cm_RequestSetEntityLevel` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` | `he_RunLevelTraining.c:74` |
| 8 | 1 Apply level | tick | `!payer_found` | -1 / -2 Ended | The new rank and the two attributes are still set, but the payer at +0xac can no longer be found, so nobody is told. The due time is set to now and cm_SendSetHE(-1) ends the action. | `level_set = 1` | `gm_GetJobTrainingAttributes` `gm_RandomMod` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `cm_RequestSetEntityLevel` `gm_LookupEntityRecordById` `cm_SendSetHE` | `he_RunLevelTraining.c:67` |
| 9 | -1 / -2 Ended | tick |  | Freed | The ended action is cleaned up and its record is released. |  | `he_FreeAction` | `he_RunLevelTraining.c:42` |
| 10 | 0 Training sessions | cancel |  | -1 / -2 Ended | The training is called off before all three days are done, so no level is gained. he_ClearEntityActions sends -1 when the trainee's actions are cleared; the scheduler writes -2 when the acting house is gone or dead. |  |  | `he_RunLevelTraining.c:41` |
| 11 | 1 Apply level | cancel |  | -1 / -2 Ended | The training is called off after the last day but before the new level is applied. he_ClearEntityActions sends -1 when the trainee's actions are cleared; the scheduler writes -2 when the acting house is gone or dead. |  |  | `he_RunLevelTraining.c:41` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_AllocLevelTraining(action) | The start handler registered for this action kind runs once when the record is created. |
| `tick` | he_RunLevelTraining(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `suspended` | input | bool | 0 |  | Bit 2 (value 4) of the flags byte at +0x78 is set. The function returns without doing anything. |
| `cmd_pending` | input | bool | 0 |  | pending_command_id (+0x84) is not -1 and cm_GetCommandStatus still returns 0. The function waits. |
| `duplicate` | input | bool | 0 |  | he_AllocLevelTraining found another kind 0x5e action for the same house. |
| `payer_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the person who pays for the training and gets the messages. The trainee is the entity slot in the house field. |
| `sessions` | internal | int | 0 | 0..3 | Byte at +0xb8: sessions done. Reset to 0 by he_AllocLevelTraining. |
| `level_set` | output | bool | 0 |  | cm_RequestSetEntityLevel was sent for the trainee with the rank at +0xb0. |
| `message_id` | output | int | 0 | 0 = none, 6811 = 0x1a9b, 6812 = 0x1a9c | Text id of the last notification to the payer: 0x1a9b per session (money entry), 0x1a9c on completion. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunLevelTraining` | C source | RELOC | GOLDTL `0x005516e0` | [`he_RunLevelTraining.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunLevelTraining.c) |
| `he_AllocLevelTraining` | C source | RELOC | GOLDTL `0x00551650` | [`he_AllocLevelTraining.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocLevelTraining.c) |

## Notes

- cm_SendSetHE(n, action) queues client packet 0x1d with the new state, the three timestamps and the payload at +0xac. This machine shows the state as changed at once; in the game it changes when that queued command is applied (the applying code is outside these files).
- The function writes -1 itself through cm_SendSetHE; -2 is only written from outside (cancel event).
- Creators: ai_ScheduleLevelTraining (GOLDTL 0x00493f80, read in source and native 0x00494200-0x00494245), ai_RunBerufsausbildung.c:10-17 and d2_ShowChooseProfessionDialog2.c:125/259. ai_ScheduleLevelTraining looks at computer houses whose partner (+0x5a) is not a player; of the up to five ids at +0x66 that resolve, have +8 > 0, +0xa + 3 >= float +0x20, byte +0x164 == 0 and no kind 0x5e action, it trains the one with the highest +0xa. Its request has flags 0x11, +8 = trainee, +0xc = -1, +0x58 = payer (record +0xac, the house or its partner, chosen by job stat range and state), +0x5c = gm_GetRangeStatId(range, 1) (record +0xb0, the new rank) and +0x60 = max(0x320, wealth * 0.015f) (record +0xb4, the fee per session). ai_RunBerufsausbildung sends the same layout with flags 0x12.
- GOLD 0x00549680 and GOLDDETL 0x00537a90 have the same size (697 bytes), status RELOC.
