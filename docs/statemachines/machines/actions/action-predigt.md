# Gottesdienst (church service) with Predigt (sermon)

Generated from [`data/actions/action-predigt.json`](../../data/actions/action-predigt.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 43, one per church building (+0x10). Each morning at 7 it checks whether a Predigt (sermon) is set up on the building's sermon object (object type 0x1b5): for a player church the flag byte +0x22 of that object, for an AI church the result of ai_SelectThemaPredigt. One hour later the sermon starts, lasts 1 or 2 hours, and then the collection is paid out and the sermon object is reset. Kind 0x2b is HE_GOTTESDIENST (church service) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-predigt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 23 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Gottesdienst (church service) with Predigt (sermon)](../../svg/actions/action-predigt.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Morning check" as s1
    state "1 Sermon starts" as s2
    state "2 Sermon ends" as s3
    state "-1 / -2 Ended" as s4
    state "Freed" as s5
    [*] --> s0
    s0 --> s0: start [suspended]
    s0 --> s4: start [!building_found]
    s0 --> s1: start
    s1 --> s1: tick [suspended || cmd_pending]
    s2 --> s2: tick [suspended || cmd_pending]
    s3 --> s3: tick [suspended || cmd_pending]
    s1 --> s4: tick [!building_found]
    s2 --> s4: tick [!building_found]
    s3 --> s4: tick [!building_found]
    s1 --> s1: tick [!has_owner]
    s2 --> s1: tick [!has_owner]
    s3 --> s1: tick [!has_owner]
    s1 --> s2: tick [player_owned && sermon_object && sermon_set]
    s1 --> s1: tick [player_owned]
    s1 --> s2: tick [sermon_object && ai_picks]
    s1 --> s1: tick
    s2 --> s3: tick
    s3 --> s1: tick [sermon_object && sermon_set]
    s3 --> s1: tick
    s4 --> s5: tick
    s1 --> s4: cancel
    s2 --> s4: cancel
    s3 --> s4: cancel
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | A church has been given its sermon cycle; the first morning check is not scheduled yet. |  |
| 0 Morning check | `0` | normal | Due daily at hour 7. |  |
| 1 Sermon starts | `1` | normal | Due one hour after the check. |  |
| 2 Sermon ends | `2` | normal | Due 1 or 2 hours later (gm_RandomMod(2) + 1). |  |
| -1 / -2 Ended | `-1` | normal | The sermon cycle has ended because the church is gone or the action was called off. The next tick releases the record. |  |
| Freed |  | final | The church no longer has a sermon cycle. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `suspended` | Created | The record is on hold when it is created, so no sermon cycle is set up. What sets the hold flag was not traced. |  |  | `he_AllocPredigt.c:32` |
| 1 | Created | start | `!building_found` | -1 / -2 Ended | The church building does not exist, so the sermon cycle ends before it begins. |  | `gm_ResolveEntityById` `cm_SendSetHE` | `he_AllocPredigt.c:41` |
| 2 | Created | start |  | 0 Morning check | Due the next day at 7. Creates the sermon object when the church has none. cm_SendSetHE(0). |  | `gm_AddTime` `gm_QueryEntities` `cm_RequestAllocThemaPredigt` `cm_SendSetHE` | `he_AllocPredigt.c:51` |
| 3 | 0 Morning check | tick | `suspended \|\| cmd_pending` | 0 Morning check | Gate at 0x0054a6cc (flag) and 0x0054a6e2 (command status). |  |  | `0x0054a6cc` |
| 4 | 1 Sermon starts | tick | `suspended \|\| cmd_pending` | 1 Sermon starts | Gate at 0x0054a6cc (flag) and 0x0054a6e2 (command status). |  |  | `0x0054a6cc` |
| 5 | 2 Sermon ends | tick | `suspended \|\| cmd_pending` | 2 Sermon ends | Gate at 0x0054a6cc (flag) and 0x0054a6e2 (command status). |  |  | `0x0054a6cc` |
| 6 | 0 Morning check | tick | `!building_found` | -1 / -2 Ended | Church gone: cm_SendSetHE(-1). |  | `gm_ResolveEntityById` `cm_SendSetHE` | `0x0054a71a` |
| 7 | 1 Sermon starts | tick | `!building_found` | -1 / -2 Ended | Church gone: cm_SendSetHE(-1). |  | `gm_ResolveEntityById` `cm_SendSetHE` | `0x0054a71a` |
| 8 | 2 Sermon ends | tick | `!building_found` | -1 / -2 Ended | Church gone: cm_SendSetHE(-1). |  | `gm_ResolveEntityById` `cm_SendSetHE` | `0x0054a71a` |
| 9 | 0 Morning check | tick | `!has_owner` | 0 Morning check | Unowned church: Due time + 0x18 hours, hour 7, cm_SendSetHE(0). |  | `gm_AddTime` `cm_SendSetHE` | `0x0054a735` |
| 10 | 1 Sermon starts | tick | `!has_owner` | 0 Morning check | Unowned church: Due time + 0x18 hours, hour 7, cm_SendSetHE(0). |  | `gm_AddTime` `cm_SendSetHE` | `0x0054a735` |
| 11 | 2 Sermon ends | tick | `!has_owner` | 0 Morning check | Unowned church: Due time + 0x18 hours, hour 7, cm_SendSetHE(0). |  | `gm_AddTime` `cm_SendSetHE` | `0x0054a735` |
| 12 | 0 Morning check | tick | `player_owned && sermon_object && sermon_set` | 1 Sermon starts | Player church with a sermon set: due in 1 hour, cm_SendSetHE(1). |  | `gm_QueryEntities` `gm_AddTime` `cm_SendSetHE` | `0x0054aa10` |
| 13 | 0 Morning check | tick | `player_owned` | 0 Morning check | No sermon today. Due time + 0x18 hours, hour 7, cm_SendSetHE(0). |  | `gm_AddTime` `cm_SendSetHE` | `0x0054aa39` |
| 14 | 0 Morning check | tick | `sermon_object && ai_picks` | 1 Sermon starts | AI church chose a topic: due in 1 hour, cm_SendSetHE(1). |  | `ai_SelectThemaPredigt` `gm_AddTime` `cm_SendSetHE` | `0x0054a9be` |
| 15 | 0 Morning check | tick |  | 0 Morning check | AI church without object (0x0054a9d6) or without a topic (0x0054a9d1). Due time + 0x18 hours, hour 7, cm_SendSetHE(0). |  | `gm_AddTime` `cm_SendSetHE` | `0x0054a9e0` |
| 16 | 1 Sermon starts | tick |  | 2 Sermon ends | The Predigt (sermon) has started and lasts 1 or 2 hours. cm_SendSetHE(2). |  | `gm_RandomMod` `gm_AddTime` `cm_SendSetHE` | `0x0054a973` |
| 17 | 2 Sermon ends | tick | `sermon_object && sermon_set` | 0 Morning check | The sermon ends, the players hear about it and the church collects its donations. he_NotifyThemaPredigt sends the messages and the sermon object is reset (+0x22 = 0, +0x1c and +0x1d = 0xff, +0x1e = -1). When the collection succeeds the owner gets the credits, a player owner also message 0x19a7 (icon 0x5ff), and the total goes to building field 0x69. The next morning check: due time + 0x18 hours, hour 7, cm_SendSetHE(0). | `sermons_held++`<br>`paid_out = collection_ok` | `gm_LookupEntityRecordById` `he_NotifyThemaPredigt` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `gm_ApplyPredigtCollection` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_RequestMoveCredits` `gm_AddTime` `cm_SendSetHE` | `0x0054a78f` |
| 18 | 2 Sermon ends | tick |  | 0 Morning check | No sermon object or no sermon set. Due time + 0x18 hours, hour 7, cm_SendSetHE(0). |  | `gm_AddTime` `cm_SendSetHE` | `0x0054a925` |
| 19 | -1 / -2 Ended | tick |  | Freed | The ended action is cleaned up and its record is released. |  | `he_FreeAction` | `0x0054aa54` |
| 20 | 0 Morning check | cancel |  | -1 / -2 Ended | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `0x0054a6ba` |
| 21 | 1 Sermon starts | cancel |  | -1 / -2 Ended | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `0x0054a6ba` |
| 22 | 2 Sermon ends | cancel |  | -1 / -2 Ended | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `0x0054a6ba` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_AllocPredigt(action) | The start handler registered for this action kind runs once when the record is created. |
| `tick` | he_RunPredigt(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `suspended` | input | bool | 0 |  | Mask 4 (bit 2) of the flags byte at +0x78 is set. The function returns without doing anything. |
| `cmd_pending` | input | bool | 0 |  | pending_command_id (+0x84) is not -1 and cm_GetCommandStatus still returns 0. The function waits. |
| `building_found` | input | bool | 1 |  | gm_ResolveEntityById(+0x10) finds the church. |
| `has_owner` | input | bool | 1 |  | The building's slot_index (+0x27) is not 0xffff. |
| `player_owned` | input | bool | 1 |  | The owner's kind byte is 6 or 7. |
| `sermon_object` | input | bool | 1 |  | gm_QueryEntities(objects, 1, 0, 0x1b5) finds the sermon object. |
| `sermon_set` | input | bool | 0 |  | Byte +0x22 of the sermon object is nonzero (a sermon topic was chosen). |
| `ai_picks` | input | bool | 0 |  | ai_SelectThemaPredigt(owner, object) returns nonzero for an AI church. |
| `collection_ok` | input | bool | 1 |  | gm_ApplyPredigtCollection returns nonzero. |
| `sermons_held` | output | int | 0 |  | Sermons completed with the object reset. |
| `paid_out` | output | bool | 0 |  | cm_RequestMoveCredits paid the collection total to the church owner. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunPredigt` | C source | RELOC | GOLDTL `0x0054a6a0` | [`he_RunPredigt.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunPredigt.c) |
| `he_AllocPredigt` | C source | RELOC | GOLDTL `0x0054a5a0` | [`he_AllocPredigt.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocPredigt.c) |

## Notes

- cm_SendSetHE(n, action) queues client packet 0x1d with the new state, the three timestamps and the payload at +0xac. This machine shows the state as changed at once; in the game it changes when that queued command is applied (the applying code is outside these files).
- he_RunPredigt was NEAR_MATCHING at the time in GOLDTL and GOLDDETL (965 bytes each); states, guards and state writes were read from GOLDTL 0x0054a6a0 and agree with the C body. Addresses: GOLD 0x005427d0, GOLDDE 0x00542590, GOLDTL 0x0054a6a0 and GOLDDETL 0x00530b80.
- The function writes -1 itself; -2 and outside writes of -1 are the cancel event.
- Choosing the sermon topic (ai_SelectThemaPredigt.c, the player's dialog) and the collection (gm_ApplyPredigtCollection.c) are outside this machine.
- Creation: he_EnsureCityBuilding0x2bActions (GOLDTL 0x005471c0, GOLD 0x0053f3f0, GOLDDETL 0x0052d7b0, all RELOC), called from gm_InitStartingEntitiesAndRelations and he_RunDailyActionMaintenance, walks the church buildings (filter 1, 5, 7) and sends a kind 0x2b create (cm_SendCopyEntityData, owner the city) for each church without a kind 0x2b action. Its found flag (ebp) is cleared once before the loop (0x005471dc) and set at 0x0054728b, never reset per building: once one church in the walk has its action, no later church in the same walk gets one. A church that comes earlier in the walk than every church with an action still gets its action, so the daily pass fills the gaps only up to the first church that already has one.
