# Meisterpruefung (master craftsman exam), kind 0x24 (HE_MEISTER_PRUEFUNG): delayed promotion

Generated from [`data/actions/action-delayed-entity-demotion.json`](../../data/actions/action-delayed-entity-demotion.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A character has taken the Meisterpruefung (master craftsman exam) and moves up one professional rank when the delay is over. Kind 0x24, HE_MEISTER_PRUEFUNG in he_ActionNames. The handler counts down the field at +0xb8 once per dispatch. When it drops below zero, cm_RequestSetEntityLevel(id, occupation_code - 1) gives the character at +0xac the next rank; lower codes are higher ranks. A human player first gets request 0x26 (HE_MEISTER_BESTANDEN, exam passed), which shows the certificate. The file is named he_RunMeisterpruefungFinish, the function he_RunMeisterpruefungFinish.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-delayed-entity-demotion)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 6 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Meisterpruefung (master craftsman exam), kind 0x24 (HE_MEISTER_PRUEFUNG): delayed promotion](../../svg/actions/action-delayed-entity-demotion.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Counting down" as s1
    state "-2 Cancelled" as s2
    state "Record freed" as s3
    [*] --> s0
    s0 --> s1: create
    s1 --> s2: cancel
    s2 --> s3: tick
    s1 --> s1: tick [counter - 1 ≥ 0 || !entity_found]
    s1 --> s3: tick [is_player]
    s1 --> s3: tick
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled, but the create handler of this action has not run yet. |  |
| 0 Counting down | `0` | normal | The promotion is pending. Each dispatch takes one off the counter at +0xb8. |  |
| -2 Cancelled | `-2` | normal | -1 is handled by the same case. |  |
| Record freed |  | final | The action is over. Its record slot is empty and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create |  | 0 Counting down | The character's promotion is scheduled for the time given in the request. Copies the 14-byte time at +0x44 to the due time at +0x52. |  |  | `he_ResetActionEndTime:3` |
| 1 | 0 Counting down | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x24 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 2 | -2 Cancelled | tick |  | Record freed | Cleanup of a cancelled action: the record is released without further effect. |  | `he_FreeAction` | `he_RunMeisterpruefungFinish:9` |
| 3 | 0 Counting down | tick | `counter - 1 >= 0 \|\| !entity_found` | 0 Counting down | Not expired yet, or the character no longer exists. In the second case the record is never freed by this handler. | `counter--` |  | `he_RunMeisterpruefungFinish:14` |
| 4 | 0 Counting down | tick | `is_player` | Record freed | The delay is over for a human player's character: the certificate popup (request 0x26) is ordered and the character gets the next higher rank. | `counter--`<br>`notified = 1`<br>`promoted = 1` | `cm_SendCopyEntityData` `cm_RequestSetEntityLevel` `he_FreeAction` | `he_RunMeisterpruefungFinish:23` |
| 5 | 0 Counting down | tick |  | Record freed | The delay is over for a computer controlled character: it gets the next higher rank without a notice. | `counter--`<br>`promoted = 1` | `cm_RequestSetEntityLevel` `he_FreeAction` | `he_RunMeisterpruefungFinish:25` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_ResetActionEndTime() | Create handler registered for kind 0x24. |
| `tick` | he_RunMeisterpruefungFinish() | One dispatch from he_RunDueActions. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework writes action_state = -2 when the owner slot is no longer valid. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `counter` | internal | int | 2 |  | +0xb8, set by the request. Decremented on every dispatch in state 0. |
| `entity_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the character. |
| `is_player` | input | bool | 0 |  | entity_state is 6 or 7 (human player). |
| `promoted` | output | bool | 0 |  | cm_RequestSetEntityLevel(id, occupation_code - 1) was sent: the character gets the next higher rank. |
| `notified` | output | bool | 0 |  | Request 0x26 (HE_MEISTER_BESTANDEN, exam passed, flags 9) was sent with cm_SendCopyEntityData. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunMeisterpruefungFinish` | C source | RELOC | GOLDTL `0x00564fc0` | [`he_RunMeisterpruefungFinish.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunMeisterpruefungFinish.c) |
| `he_ResetActionEndTime` | C source | EXACT | GOLDTL `0x00564f90` | [`he_ResetActionEndTime.c`](../../../../src/Develop/DieGildeAddOn/game/he_ResetActionEndTime.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- The handler never changes the due time, so after the first due dispatch it runs on every he_RunDueActions pass until the counter is below zero.
- If the character lookup fails the counter keeps decreasing and the record stays allocated until a cancel value is written.
- GOLD 0x0055cd50 and GOLDDETL 0x0054b140 are the same function (262 bytes each).
- occupation_code - 1 is a promotion: he_RunMeisterpruefungPassed sets the same code - 1 while it shows the popup Berufe\Meisterpruefung_BESTANDEN (exam passed), and gm_SetEntityLevel keeps the lowest code reached as the best rank per profession. The word demotion in the file name is wrong.
