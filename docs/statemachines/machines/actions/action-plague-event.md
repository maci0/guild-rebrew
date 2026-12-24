# Plague event (action 89)

Generated from [`data/actions/action-plague-event.json`](../../data/actions/action-plague-event.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 89 (0x59), the Pest (plague). At the start time it picks a random building of category 7 as the origin, announces the outbreak and spawns four PEST characters there. The group then walks from building to building; at each stop residents can be infected. After f_ac stops the group walks back to the origin and the event ends. Kind 0x59 is HE_EVT_PEST (event: plague) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-plague-event)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 8 | 25 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Plague event (action 89)](../../svg/actions/action-plague-event.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "5 Outbreak pending" as s1
    state "0 Collect spawned characters" as s2
    state "1 Pick next building" as s3
    state "2 Walk to building and infect" as s4
    state "3 Walk back to origin" as s5
    state "-1 / -2 Ended" as s6
    state "Freed" as s7
    [*] --> s0
    s0 --> s0: start [suspended]
    s0 --> s6: start [duplicate]
    s0 --> s1: start
    s1 --> s1: tick [suspended || cmd_pending]
    s2 --> s2: tick [suspended || cmd_pending]
    s3 --> s3: tick [suspended || cmd_pending]
    s4 --> s4: tick [suspended || cmd_pending]
    s5 --> s5: tick [suspended || cmd_pending]
    s1 --> s2: tick [origin_found]
    s1 --> s6: tick [!origin_found]
    s2 --> s3: tick
    s3 --> s6: tick [!target_found]
    s3 --> s4: tick [target_found]
    s4 --> s6: tick [!target_alive]
    s4 --> s4: tick [!all_arrived]
    s4 --> s3: tick [stops_left ＞ 1]
    s4 --> s5: tick [stops_left ≤ 1]
    s5 --> s6: tick [!target_alive || all_arrived]
    s5 --> s5: tick
    s6 --> s7: tick
    s1 --> s6: cancel
    s2 --> s6: cancel
    s3 --> s6: cancel
    s4 --> s6: cancel
    s5 --> s6: cancel
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | A plague has been scheduled for the town but has not been set up yet. |  |
| 5 Outbreak pending | `5` | normal | The plague is on its way but has not broken out. he_AllocPlagueEvent sets this state. The tick calls he_RunPlagueSpread; the switch itself has no case 5. |  |
| 0 Collect spawned characters | `0` | normal | Replaces the four spawn command ids in +0xbc..+0xc8 by the created entity ids, or -1. |  |
| 1 Pick next building | `1` | normal | The plague group needs its next victim building. The next tick chooses one and sends the group there. |  |
| 2 Walk to building and infect | `2` | normal | The plague group is on its way to a building. Once all of them are there, the people inside can catch the plague. |  |
| 3 Walk back to origin | `3` | normal | The plague has visited all its buildings and the group walks back to where the outbreak began. |  |
| -1 / -2 Ended | `-1` | normal | The plague is over or was called off. The next tick removes the plague figures if the record still owns them and releases it. |  |
| Freed |  | final | The plague is over or never broke out. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `suspended` | Created | The record is on hold when it is created, so the plague is not set up. What sets the hold flag was not traced. |  |  | `he_AllocPlagueEvent.c:16` |
| 1 | Created | start | `duplicate` | -1 / -2 Ended | Only one plague at a time: cm_SendSetHE(-1). |  | `he_StartHandlungSearch` `cm_SendSetHE` | `he_AllocPlagueEvent.c:22` |
| 2 | Created | start |  | 5 Outbreak pending | No other plague is active, so this one is set to break out at its start time. State 5, due time = start time (+0x44). |  | `cm_SendSetHE` | `he_AllocPlagueEvent.c:26` |
| 3 | 5 Outbreak pending | tick | `suspended \|\| cmd_pending` | 5 Outbreak pending | Gate: suspended or command not finished. |  |  | `he_RunPlagueEvent.c:68` |
| 4 | 0 Collect spawned characters | tick | `suspended \|\| cmd_pending` | 0 Collect spawned characters | Gate: suspended or command not finished. |  |  | `he_RunPlagueEvent.c:68` |
| 5 | 1 Pick next building | tick | `suspended \|\| cmd_pending` | 1 Pick next building | Gate: suspended or command not finished. |  |  | `he_RunPlagueEvent.c:68` |
| 6 | 2 Walk to building and infect | tick | `suspended \|\| cmd_pending` | 2 Walk to building and infect | Gate: suspended or command not finished. |  |  | `he_RunPlagueEvent.c:68` |
| 7 | 3 Walk back to origin | tick | `suspended \|\| cmd_pending` | 3 Walk back to origin | Gate: suspended or command not finished. |  |  | `he_RunPlagueEvent.c:68` |
| 8 | 5 Outbreak pending | tick | `origin_found` | 0 Collect spawned characters | The plague breaks out at a building and every player house is told. he_RunPlagueSpread sets f_b0 (random start slot, gm_RandomMod(0x100)) and f_b4 (slot step, ai_SmallCellSearchSteps[gm_RandomMod(0x10)]), sends message kind 0x78 code 9 to every player house, spawns four characters (type 0xe, model PEST) at the origin and stores the origin in f_d0. cm_SendSetHE(0), due in 1 minute. |  | `he_RunPlagueSpread` `gm_RandomMod` `cm_SendCopyEntityData` `cm_SendAllocCharacter` `gm_AddTime` `cm_SendSetHE` `he_BroadcastPlagueOutbreak` | `he_RunPlagueSpread.c:143` |
| 9 | 5 Outbreak pending | tick | `!origin_found` | -1 / -2 Ended | No category 7 building: cm_SendSetHE(-1). |  | `he_RunPlagueSpread` `cm_SendSetHE` | `he_RunPlagueSpread.c:150` |
| 10 | 0 Collect spawned characters | tick |  | 1 Pick next building | The four plague characters have been collected and can start their round. cm_SendSetHE(1), due in 1 minute. |  | `cm_GetCommandStatus` `cm_GetCommandResult` `gm_AddTime` `cm_SendSetHE` | `he_RunPlagueEvent.c:92` |
| 11 | 1 Pick next building | tick | `!target_found` | -1 / -2 Ended | No owned building of a suitable kind is left to visit, so the plague ends early. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunPlagueEvent.c:119` |
| 12 | 1 Pick next building | tick | `target_found` | 2 Walk to building and infect | Sends the living characters to the building, stores its id in f_cc. Due in 5 minutes, or 0x14 when no character is left. |  | `io_FormatTextBuffer` `gm_LookupEntityRecordById` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` `cm_SendSetHE` | `he_RunPlagueEvent.c:134` |
| 13 | 2 Walk to building and infect | tick | `!target_alive` | -1 / -2 Ended | The building the group was walking to no longer exists, so the plague ends early. |  | `gm_ResolveEntityById` `cm_SendSetHE` | `he_RunPlagueEvent.c:140` |
| 14 | 2 Walk to building and infect | tick | `!all_arrived` | 2 Walk to building and infect | Someone is still walking: state written as 2, cm_SendSetHE(2), check again in 5 minutes. |  | `gm_IsEntityAtBuilding` `gm_AddTime` `cm_SendSetHE` | `he_RunPlagueEvent.c:146` |
| 15 | 2 Walk to building and infect | tick | `stops_left > 1` | 1 Pick next building | Infection step, then cm_SendSetHE(1). | `stops_left--`<br>`visits++` | `gm_RandomFloat01Squared` `gm_ApplyPlagueInfection` `he_NotifyPlagueInfection` `he_ResolveAccidentOutcome` `cm_SendSetHE` | `he_RunPlagueEvent.c:244` |
| 16 | 2 Walk to building and infect | tick | `stops_left <= 1` | 3 Walk back to origin | Last stop: the group is sent back to the origin (f_d0). cm_SendSetHE(3), or cm_SendSetHE(-1) when the origin no longer resolves. | `stops_left--`<br>`visits++` | `gm_ApplyPlagueInfection` `he_NotifyPlagueInfection` `he_ResolveAccidentOutcome` `gm_ResolveEntityById` `ch_StartMovement` `gm_AddTime` `cm_SendSetHE` | `he_RunPlagueEvent.c:241` |
| 17 | 3 Walk back to origin | tick | `!target_alive \|\| all_arrived` | -1 / -2 Ended | Origin gone or everyone is back: cm_SendSetHE(-1). |  | `gm_AddTime` `gm_ResolveEntityById` `gm_IsEntityAtBuilding` `cm_SendSetHE` | `he_RunPlagueEvent.c:262` |
| 18 | 3 Walk back to origin | tick |  | 3 Walk back to origin | Some plague characters are still walking back to where the outbreak began. State written as 3, cm_SendSetHE(3), check again in 5 minutes. |  | `gm_IsEntityAtBuilding` `gm_AddTime` `cm_SendSetHE` | `he_RunPlagueEvent.c:256` |
| 19 | -1 / -2 Ended | tick |  | Freed | With flag mask 2 the four characters are cancelled and killed first. | `actors_killed = has_actors` | `gm_LookupEntityRecordById` `cm_SendCancelCharacterActions` `cm_RequestKillSpieler` `he_FreeAction` | `he_RunPlagueEvent.c:65` |
| 20 | 5 Outbreak pending | cancel |  | -1 / -2 Ended | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunPlagueEvent.c:55` |
| 21 | 0 Collect spawned characters | cancel |  | -1 / -2 Ended | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunPlagueEvent.c:55` |
| 22 | 1 Pick next building | cancel |  | -1 / -2 Ended | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunPlagueEvent.c:55` |
| 23 | 2 Walk to building and infect | cancel |  | -1 / -2 Ended | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunPlagueEvent.c:55` |
| 24 | 3 Walk back to origin | cancel |  | -1 / -2 Ended | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunPlagueEvent.c:55` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_AllocPlagueEvent(action) | The start handler registered for this action kind runs once when the record is created. |
| `tick` | he_RunPlagueEvent(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `suspended` | input | bool | 0 |  | Mask 4 (bit 2) of the flags byte at +0x78 is set. The function returns without doing anything. |
| `cmd_pending` | input | bool | 0 |  | pending_command_id (+0x84) is not -1 and cm_GetCommandStatus still returns 0. The function waits. |
| `duplicate` | input | bool | 0 |  | he_AllocPlagueEvent found another kind 0x59 action. |
| `origin_found` | input | bool | 1 |  | he_RunPlagueSpread found a building whose prototype category is 7 (up to 256 slots tried from a random start). |
| `target_found` | input | bool | 1 |  | State 1 found an owned building of an allowed category (mask 0x807c4110, or category 0x20) while stepping through the 256 building slots by f_b4. |
| `target_alive` | input | bool | 1 |  | The stored building id (f_cc in state 2, f_d0 in states 2 and 3) still resolves. |
| `all_arrived` | input | bool | 0 |  | Every living plague character is at the building (gm_IsEntityAtBuilding). |
| `stops_left` | internal | int | 3 | 0.. | f_ac: buildings still to visit. Neither he_AllocPlagueEvent nor he_RunPlagueSpread writes it, so it comes from the record's creator (not traced); 3 is a simulator default. |
| `has_actors` | input | bool | 1 |  | Mask 2 (bit 1) of the flags byte: the record owns the four characters, so a cancelled event kills them. |
| `visits` | output | int | 0 |  | Buildings where the infection step ran. |
| `actors_killed` | output | bool | 0 |  | cm_RequestKillSpieler was sent for the plague characters. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunPlagueEvent` | C source | RELOC | GOLDTL `0x005522d0` | [`he_RunPlagueEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunPlagueEvent.c) |
| `he_RunPlagueSpread` | C source | RELOC | GOLDTL `0x00551f90` | [`he_RunPlagueSpread.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunPlagueSpread.c) |
| `he_AllocPlagueEvent` | C source | RELOC | GOLDTL `0x00552220` | [`he_AllocPlagueEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocPlagueEvent.c) |

## Notes

- cm_SendSetHE(n, action) queues client packet 0x1d with the new state, the three timestamps and the payload at +0xac. This machine shows the state as changed at once; in the game it changes when that queued command is applied (the applying code is outside these files).
- Infection step in state 2 (only when the building has an owner slot): the residents of kind 0 in the building are listed (16 at most); a random share of them, at least one, goes through gm_ApplyPlagueInfection; a kind 1 entity in the building is infected with chance 1 in 8 and the owner with 1 in 256; he_NotifyPlagueInfection runs when anyone was hit and he_ResolveAccidentOutcome for each score below the global at g_6640b4.
- The 's2 -> s3' transition folds the case 'origin does not resolve' (cm_SendSetHE(-1)) into the following s3 tick.
- The function writes -1 itself; -2 and outside writes of -1 are the cancel event.
- GOLDTL 0x005522d0 is RELOC. GOLDDETL 0x00538680 has the same size (1740 bytes) but status SIZE_MISMATCH; disassembled, its 575 instructions equal GOLDTL apart from addresses and the _ftol call, and its constants 0.8, 1.0 and 1000.0 have the same values, so the machine holds for GOLDDETL too. No GOLD entry for he_RunPlagueEvent; he_RunPlagueSpread exists in all three editions with 652 bytes.
