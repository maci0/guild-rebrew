# Streife (patrol) selection redirect scan

Generated from [`data/actions/action-streife-redirect-scan.json`](../../data/actions/action-streife-redirect-scan.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

One pass over the 768 entity rows that redirects the selected patrol members to the group in he_StreifeTargetGroup. A local scan state starts at 0 and switches to 0x43 at the first selected row that has an assigned action and a group. From then on only rows of the same group and action are handled. Members already in the target group are sent walking to it; members of another group are collected, up to four, into one kind 0x43 (Streife) request. Kind 0x43 is HE_STREIFE (patrol) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-streife-redirect-scan)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 13 | `local scan state in he_RedirectStreifeSelection` |

Reviewed: a second reader compared every transition with the code.

![Streife (patrol) selection redirect scan](../../svg/actions/action-streife-redirect-scan.svg)

```mermaid
stateDiagram-v2
    state "0 Looking for first member" as s0
    state "0x43 Collecting same group" as s1
    state "Send results" as s2
    state "Done" as s3
    [*] --> s0
    s0 --> s0: row [!selected]
    s0 --> s0: row [!has_action || !has_group]
    s0 --> s1: row [!kind_is_streife]
    s0 --> s1: row [in_target_group]
    s0 --> s1: row
    s1 --> s1: row [!selected]
    s1 --> s1: row [!same_as_first]
    s1 --> s1: row [in_target_group]
    s1 --> s2: row [count ≥ 3]
    s1 --> s1: row
    s0 --> s2: end
    s1 --> s2: end
    s2 --> s3
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Looking for first member | `0` | initial | No patrol member has been found among the selected characters yet. |  |
| 0x43 Collecting same group | `0x43` | normal | Entered at the first selected row with an action and a group, even when that action is not kind 0x43. |  |
| Send results |  | choice | After the loop. |  |
| Done |  | final | The pass is finished and the selection flags of the handled characters are cleared. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Looking for first member | row | `!selected` | 0 Looking for first member | This character is not part of the player's selection and is skipped. |  |  | `0x0053136a` |
| 1 | 0 Looking for first member | row | `!has_action \|\| !has_group` | 0 Looking for first member | A selected character without a task or a group cannot be a patrol member. It is dropped from the selection. |  |  | `0x0053137d` |
| 2 | 0 Looking for first member | row | `!kind_is_streife` | 0x43 Collecting same group | The first selected character is busy with something other than a Streife (patrol), so he is not redirected, and patrol members after him are missed too. State and action pointer are stored before the kind test, so the scan locks onto this action although nothing is done for the row. | `action_found = 1` |  | `0x0053139c` |
| 3 | 0 Looking for first member | row | `in_target_group` | 0x43 Collecting same group | Removes the entity id from the action's four member slots (+0xc4), calls he_AssignActionSlot(target group, 0, entity index, 0), cancels the character's actions and starts movement to the target group. | `action_found = 1`<br>`walk_orders++` | `gm_QueryEntities` `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` | `0x00531439` |
| 4 | 0 Looking for first member | row |  | 0x43 Collecting same group | The first member of a patrol is taken out of his group to join the target group. The request starts with kind 0x43, flag +0x36 = 2, owner = local player entity id, +0x58 = target group id, +0x5c = this group's id, ids[0] = entity id, remaining ids = -1. The id is removed from the action's member slots. | `action_found = 1`<br>`first_set = 1`<br>`count = 1` |  | `0x005313aa` |
| 5 | 0x43 Collecting same group | row | `!selected` | 0x43 Collecting same group | This character is not selected, so it is skipped. |  |  | `0x0053136a` |
| 6 | 0x43 Collecting same group | row | `!same_as_first` | 0x43 Collecting same group | Row of another group or action. |  |  | `0x005314cf` |
| 7 | 0x43 Collecting same group | row | `in_target_group` | 0x43 Collecting same group | Same walk order as in state 0. | `walk_orders++` | `gm_QueryEntities` `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` | `0x0053153a` |
| 8 | 0x43 Collecting same group | row | `count >= 3` | Send results | The fourth patrol member is collected. A request holds at most four, so the pass stops looking. | `count++` |  | `0x0053152d` |
| 9 | 0x43 Collecting same group | row |  | 0x43 Collecting same group | Another member of the same patrol joins the move to the target group. Appends the entity id to the request and removes it from the action's member slots. | `count++` |  | `0x005314e2` |
| 10 | 0 Looking for first member | end |  | Send results | All characters have been looked at. The pass goes on to send what it collected. |  |  | `0x005315de` |
| 11 | 0x43 Collecting same group | end |  | Send results | All characters have been looked at. The pass goes on to send what it collected. |  |  | `0x005315de` |
| 12 | Send results | automatic |  | Done | If an action was found: cm_SendSetHE(action->action_state, action) to publish its changed member slots. If the request kind byte was set: cm_SendCopyEntityData(request). | `set_he_sent = action_found`<br>`request_sent = first_set` | `cm_SendSetHE` `cm_SendCopyEntityData` | `0x005315e4` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `row` | next entity row | The loop reaches the next row of the entity table. |
| `end` | end of table | The row pointer passed the last entity row. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `selected` | input | bool | 1 |  | Row flag at +0x1c of the scan view is nonzero. It is cleared after the row is handled. |
| `has_action` | input | bool | 1 |  | Row's assigned action pointer (+0x10 of the view) is not 0. |
| `has_group` | input | bool | 1 |  | Row's group field (+0 of the view) is not 0. |
| `kind_is_streife` | input | bool | 1 |  | First byte of the assigned action is 0x43. |
| `in_target_group` | input | bool | 0 |  | Row's group equals he_StreifeTargetGroup. |
| `same_as_first` | input | bool | 1 |  | State 0x43 only: row's group equals the stored first group and its action equals the stored action. |
| `first_set` | internal | bool | 0 |  | The first group was stored (only the collecting branch of state 0 stores it). |
| `action_found` | internal | bool | 0 |  | An assigned action pointer was stored (set on leaving state 0). |
| `count` | internal | int | 0 | 0..4 | Entity ids collected into the request. |
| `walk_orders` | output | int | 0 |  | Members sent walking to the target group. |
| `set_he_sent` | output | bool | 0 |  | cm_SendSetHE(action_state, action) was sent for the found action. |
| `request_sent` | output | bool | 0 |  | The kind 0x43 request was sent with cm_SendCopyEntityData. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RedirectStreifeSelection` | native disassembly | RELOC | GOLDTL `0x00531320` | [`he_RedirectStreifeSelection.c`](../../../../src/Develop/DieGildeAddOn/game/he_RedirectStreifeSelection.c) |

## Notes

- he_RedirectStreifeSelection was SIZE_MISMATCH at the time in all three client editions. The GOLDTL native code at 0x00531320 (757 bytes) was read in full and agrees with the C body in every branch. GOLD (0x0052bbf0) and GOLDDETL (0x00519ca0) were disassembled too: all 217 instructions equal GOLDTL apart from absolute addresses (the scan tables and callees), so the machine holds for all three editions.
- The scan state is a local variable; nothing persists between calls except the cleared selection flags and the edited member slots of the Streife action.
- In state 0x43 a row must have the stored first group. That group is only stored by the collecting branch, where it differs from the target group, so the walk branch of state 0x43 (0x0053153a) can only run when the stored group is still 0 and he_StreifeTargetGroup is 0 too. The machine keeps the branch because the code has it.
- The Streife action itself (kind 0x43, he_InitStreife and he_UpdateRobberyAction) is documented by its own machine.
