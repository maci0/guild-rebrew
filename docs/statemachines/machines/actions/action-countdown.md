# Countdown action, kind 0x80

Generated from [`data/actions/action-countdown.json`](../../data/actions/action-countdown.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A repeat counter at +0xac that the driving peer decrements once per dispatch, moving the due time 24 hours ahead and broadcasting the record with cm_SendSetHE(0). The record is freed on the first dispatch that finds the counter at zero or below, or a negative action_state. The record stands for the days during which the guild seats lie fallow (history command GILDENSITZE_BRACH).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-countdown)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 8 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Countdown action, kind 0x80](../../svg/actions/action-countdown.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Counting" as s1
    state "-2 Cancelled" as s2
    state "Record freed" as s3
    [*] --> s0
    s0 --> s1: create [replica]
    s0 --> s1: create
    s1 --> s2: cancel
    s2 --> s3: tick
    s1 --> s3: tick [remaining ≤ 0]
    s1 --> s1: tick [replica]
    s1 --> s1: tick
    s1 --> s1: sync [replica && remaining ＞ 0]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled, but the create handler of this action has not run yet. |  |
| 0 Counting | `0` | normal | The countdown is running. Each due step uses up one of the remaining repeats and schedules the next step. |  |
| -2 Cancelled | `-2` | normal | Any negative action_state takes this path. |  |
| Record freed |  | final | The action is over. Its record slot is empty and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `replica` | 0 Counting | This peer only holds a copy of the countdown and gets the counter from the driving peer. Nothing is done. |  |  | `he_StartCountdownAction:3` |
| 1 | Record allocated | create |  | 0 Counting | The fallow period of the guild seats starts and all peers are told. due time = time at +0x44, pending_command_id = cm_SendSetHE(0). | `broadcasts++` | `cm_SendSetHE` | `he_StartCountdownAction:5` |
| 2 | 0 Counting | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x80 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 3 | -2 Cancelled | tick |  | Record freed | Cleanup of a cancelled action: the record is released without further effect. |  | `he_FreeAction` | `he_RunCountdownAction:4` |
| 4 | 0 Counting | tick | `remaining <= 0` | Record freed | All repeats are used up, so the action ends. |  | `he_FreeAction` | `he_RunCountdownAction:4` |
| 5 | 0 Counting | tick | `replica` | 0 Counting | Replica waits for the driver. |  |  | `he_RunCountdownAction:7` |
| 6 | 0 Counting | tick |  | 0 Counting | One day is counted off and the next follows in 24 hours. due = now + 24 hours, pending_command_id = cm_SendSetHE(0). | `remaining--`<br>`broadcasts++` | `gm_AddTime` `cm_SendSetHE` | `he_RunCountdownAction:11` |
| 7 | 0 Counting | sync | `replica && remaining > 0` | 0 Counting | The broadcast payload carries the driver's decremented counter. | `remaining--` |  | `cm_ExSetHE:19` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartCountdownAction() | Create handler. |
| `tick` | he_RunCountdownAction() | One dispatch from he_RunDueActions. |
| `sync` | cm_ExSetHE() | A replica receives the driver's broadcast: due time and the payload at +0xac are overwritten, action_state is set to 0. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework writes action_state = -2 when the owner slot is no longer valid. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4: this peer does not drive the action. |
| `remaining` | internal | int | 3 |  | +0xac, set by the request. On a replica it changes only through the payload copied by cm_ExSetHE. |
| `broadcasts` | output | int | 0 |  | Number of cm_SendSetHE(0) calls. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunCountdownAction` | C source | RELOC | GOLDTL `0x0055a860` | [`he_RunCountdownAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunCountdownAction.c) |
| `he_StartCountdownAction` | C source | RELOC | GOLDTL `0x0055a820` | [`he_StartCountdownAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartCountdownAction.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- The counter is the number of days the guild seats lie fallow. The only creator is hst_HandleGildensitzeBrach (history command GILDENSITZE_BRACH with a '-' argument, RELOC): it removes the holders of the four Zunft offices 0x1e to 0x21 and requests a kind 0x80 record owned by the town with +0xac = 4, due today at 8:00 (hst_HandleGildensitzeBrach:7-31). The readers only test whether such a record exists: the office reconcile pass skips amt_calc_zuenfte for the four guild kinds while it lives (amt_UpdateAllOffices:78, amt_UpdateAllOffices:78), while amt_CheckZunftTaxLaw runs amt_calc_zuenfte for them and returns 0 when such a record exists (amt_CheckZunftTaxLaw:6).
- The handler does not test pending_command_id.
- GOLD 0x00552770 and GOLDDETL 0x00540b50 are the same function (119 bytes each).
