# Angriff (attack on a building) action (kind 0x49)

Generated from [`data/actions/action-angriff.json`](../../data/actions/action-angriff.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs an Angriff (armed attack on a building), kind 0x49. Up to 8 attacker entities (+0x8c) walk to the target building (+0xac). When all have arrived a roll of attack strength against the target's defence decides: repelled, plundered at once when one side has no fighters, or a fight cutscene. Afterwards the attackers walk back to their home building (+0xb0) and the record is freed. Kind 0x49 is HE_ANGRIFF (attack) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-angriff)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 10 | 18 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Angriff (attack on a building) action (kind 0x49)](../../svg/actions/action-angriff.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Send attackers" as s1
    state "1 Wait for arrival" as s2
    state "2 Resolve attack" as s3
    state "3 Wait for cutscene command" as s4
    state "4 Fight cutscene running" as s5
    state "5 Send attackers home" as s6
    state "-1 Cancelled" as s7
    state "-2 Owner invalid" as s8
    state "Record freed" as s9
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create
    any_state --> s8: cancel
    any_state --> s7: abort
    s1 --> s9: tick [!buildings_found]
    s1 --> s2: tick
    s2 --> s2: tick [walking]
    s2 --> s3: tick
    s3 --> s7: tick [!target_found]
    s3 --> s6: tick [!attack_wins]
    s3 --> s4: tick [both_have_fighters]
    s3 --> s6: tick
    s4 --> s4: tick [!cmd_done]
    s4 --> s5: tick
    s5 --> s5: tick [cutscene_running]
    s5 --> s6: tick
    s6 --> s9: tick
    s7 --> s9: tick
    s8 --> s9: tick
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled; the create handler of this action kind is about to run once. |  |
| 0 Send attackers | `0` | normal | The attack order was just given. The attackers have not been sent yet. |  |
| 1 Wait for arrival | `1` | normal | The attackers are walking to the target building. The action checks every 10 minutes whether all have arrived. |  |
| 2 Resolve attack | `2` | normal | Everyone has arrived. The attack is decided here: repelled, plundered, or a fight. |  |
| 3 Wait for cutscene command | `3` | normal | A fight was requested. The action waits until the fight cutscene has been created. |  |
| 4 Fight cutscene running | `4` | normal | The fight cutscene between attackers and defenders is playing. The action waits for it to end. |  |
| 5 Send attackers home | `5` | normal | The attack is over. The attackers are sent back to their home building. |  |
| -1 Cancelled | `-1` | normal | The action was cancelled or has finished and asked for its own removal. The next dispatch cleans up. |  |
| -2 Owner invalid | `-2` | normal | The framework found the owner entity gone or replaced and marked the action for removal. |  |
| Record freed |  | final | The record slot is zeroed and free for a new action. Nothing of this action remains. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create |  | 0 Send attackers | Due time = now + 1 second. |  | `gm_AddTime` | `he_InitAngriff:4` |
| 1 | any state | cancel |  | -2 Owner invalid | The owner entity of the action no longer exists or was replaced. The framework marks the record so the handler removes it on this dispatch. Kind 0x49 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 2 | any state | abort |  | -1 Cancelled | Another part of the game cancels this action. The handler sees the cancel value on its next dispatch. |  |  | `cm_ExSetHE:19` |
| 3 | 0 Send attackers | tick | `!buildings_found` | Record freed | Jumps to the shared he_FreeAction at 0x0056c8af. |  | `he_FreeAction` | `0x0056c02c` |
| 4 | 0 Send attackers | tick |  | 1 Wait for arrival | For each of the 8 actor ids that is not -1: cancel its actions, walk to the target building, assign this record to its entity slot. Due time = now + 10 minutes. |  | `gm_LookupEntityRecordById` `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `gm_AddTime` | `0x0056c0cf` |
| 5 | 1 Wait for arrival | tick | `walking` | 1 Wait for arrival | Due time = now + 10 minutes. |  | `gm_AddTime` | `0x0056c190` |
| 6 | 1 Wait for arrival | tick |  | 2 Resolve attack | Due time = now + 1 second. |  | `gm_AddTime` | `0x0056c14d` |
| 7 | 2 Resolve attack | tick | `!target_found` | -1 Cancelled | The building under attack is gone, so there is nothing left to attack. action_state = -1 is written directly; the next dispatch runs the cleanup and sends the attackers home. |  |  | `0x0056c1bc` |
| 8 | 2 Resolve attack | tick | `!attack_wins` | 5 Send attackers home | Branch at 0x0056c2ce. Text 0x114b to the attacker's owner; text 0x1c56 to the target's owner when that owner has entity type 6 or 7. | `result = 1` | `gm_GetBuildingTechEffect` `gm_QueryEntities` `gm_RandomMod` `cut_GetBuildingCombatType` `io_FormatTextBuffer` `he_MessageBoxQuickjump` | `0x0056c6ed` |
| 9 | 2 Resolve attack | tick | `both_have_fighters` | 3 Wait for cutscene command | Attackers and defenders are both on the spot, so the attack becomes a fight shown as a cutscene in 30 minutes. The packet (byte 8 = 3, byte 0x26 = 0xa2) takes up to 6 defenders and 6 attackers; +0xb4 = command id. Due time = now + 1 second. The linked object that gave the bonus is used up and removed from the home building. | `result = 3` | `cm_EnqueueStagedPacket` `gm_AddTime` `cm_SendRemoveLinkedObject` | `0x0056c468` |
| 10 | 2 Resolve attack | tick |  | 5 Send attackers home | Branch at 0x0056c3d8. gm_TransferAndSellAssets moves the loot; its value is added to home building+0x4d. Text 0x1c54 to the victim's owner, 0x1c55 to the attacker's owner. | `result = 2` | `gm_TransferAndSellAssets` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `gm_AddTime` `cm_SendRemoveLinkedObject` | `0x0056c5b2` |
| 11 | 3 Wait for cutscene command | tick | `!cmd_done` | 3 Wait for cutscene command | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `0x0056c710` |
| 12 | 3 Wait for cutscene command | tick |  | 4 Fight cutscene running | The fight cutscene has been created and the action now follows it. +0xb8 = cutscene id from the command result. Due time = now + 1 minute. |  | `cm_GetCommandResult` `gm_AddTime` | `0x0056c761` |
| 13 | 4 Fight cutscene running | tick | `cutscene_running` | 4 Fight cutscene running | The fight is still going on. The attackers stay where they are and the action looks again in 5 minutes (due time = now + 5 minutes). |  | `gm_AddTime` | `0x0056c7b5` |
| 14 | 4 Fight cutscene running | tick |  | 5 Send attackers home | Due time = now + 1 second. |  | `gm_AddTime` | `0x0056c7ff` |
| 15 | 5 Send attackers home | tick |  | Record freed | Every remaining attacker: cancel actions, walk to the home building (+0xb0) when it exists, clear the slot assignment. |  | `gm_StartFilteredEntitySearch` `gm_SetupEntityQuery` `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `he_FreeAction` | `0x0056c8b0` |
| 16 | -1 Cancelled | tick |  | Record freed | Jump table at 0x0056c8c4 sends -1, -2 and 5 to the same block at 0x0056c811. |  | `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `he_FreeAction` | `0x0056c8b0` |
| 17 | -2 Owner invalid | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `he_FreeAction` | `0x0056c8b0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_CreateEventFromRequest | The create handler runs once when the record is allocated, with action_state = 0. |
| `tick` | dispatch from he_RunDueActions | One call of the dispatch handler. he_RunDueActions calls it when the record's due time (+0x52) has passed. |
| `cancel` | he_CancelInvalidBuildingAction writes -2 | Before a dispatch the framework sets action_state = -2 and due time = now when the owner entity slot no longer matches, is type 0xf, or (for listed kinds) has health <= 0. |
| `abort` | cm_SendSetHE(-1) from another function | Another function sets action_state = -1 through cm_SendSetHE(-1, rec), for example he_AssignActionSlot when the last attacker is assigned elsewhere (0x00529434). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `buildings_found` | input | bool | 1 |  | State 0: gm_StartFilteredEntitySearch found both +0xac and +0xb0. |
| `walking` | input | bool | 0 |  | State 1: some attacker has a character with +0x128 != 0. |
| `target_found` | input | bool | 1 |  | State 2: the building at +0xac exists. |
| `attack_wins` | input | bool | 1 |  | gm_RandomMod(0x4b) + value * 100 > prob * 125, with prob = gm_GetBuildingTechEffect(target, 5, 1) * 0.01 + 1 and value = (byte 0x37 of the linked object + 100) * 0.01, or 10 when gm_AllEntitiesControllable is set. |
| `both_have_fighters` | input | bool | 1 |  | At least one attacker id and at least one entity assigned to the target building (up to 6 each). |
| `cmd_done` | input | bool | 1 |  | State 3: cm_GetCommandStatus(+0xb4) != 0. |
| `cutscene_running` | input | bool | 0 |  | State 4: cut_FindCutsceneById(+0xb8) != 0. |
| `result` | output | int | 0 | 0 = none, 1 = repelled, 2 = plundered without a fight, 3 = fight cutscene staged | Outcome of state 2. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAngriff` | native disassembly | RELOC | GOLDTL `0x0056bfd0` | [`he_RunAngriff.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAngriff.c) |
| `he_InitAngriff` | C source | RELOC | GOLDTL `0x0056bf90` | [`he_InitAngriff.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitAngriff.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- he_RunAngriff was SIZE_MISMATCH at the time in all three clients. The machine was read from GoldTL 0x0056bfd0: the jump table at 0x0056c8c4 (index = action_state + 2, 8 entries), every write to +0x70 and every call were compared with he_RunAngriff.
- The fight result itself (who wins the cutscene, loot after a fight) is not decided in this function. After the cutscene the handler only sends the attackers home.
- Float constants of the roll, read from the GOLDTL image: prob = tech effect * [0x6640e8] (double 0.01) + [0x6629c8] (double 1.0) at 0x0056c21b; value = (byte 0x37 + [0x662c38] (double 100.0)) * 0.01 at 0x0056c279, or 10.0 (0x41200000) when gm_AllEntitiesControllable is set; the test at 0x0056c2b5 to 0x0056c2ce compares gm_RandomMod(0x4b) + value * [0x662cf8] (float 100.0) with prob * [0x665e88] (float 125.0) and takes the repelled branch unless the attack side is greater. This agrees with he_RunAngriff:94-108.
- GOLD 0x00563c60 and GoldDETL 0x00551fd0 were disassembled and compared with GOLDTL instruction by instruction, ignoring absolute addresses: both are identical. The 8-entry jump tables have the same targets relative to the function start.
- When an attacker gets another assignment, he_AssignActionSlot does not free this record as its C body says (he_AssignActionSlot:174). The native jump table sends kind 73 to 0x00529424: once no actor is left it sends cm_SendSetHE(-1), so the abort event reaches this handler and state -1 runs the same send-home block as state 5 (0x0056c811). See also action-slot-assignment.
- All state changes are direct writes; no cm_SendSetHE and no replica check.
