# Beteiligung (share in a venture): offer, kind 0x55 (HE_EVT_BETEILIGUNG_MSG)

Generated from [`data/actions/action-meisterpruefung-exam.json`](../../data/actions/action-meisterpruefung-exam.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

The player is asked to put 5 percent of the house's wealth into a venture. Kind 0x55 (85), HE_EVT_BETEILIGUNG_MSG (message about taking a share) in he_ActionNames. The code calls the handler Meisterpruefung (master craftsman exam), but the exam runs in kinds 0x24 to 0x26. Once the start time at +0x44 is reached it shows the popup Berufe\Messagebox_Meisterpruef with text 0x10b4. Accept moves the stake from the house to the city and creates the kind 0x56 action that later pays out twice or half the stake. Decline or the deadline at +0x52 (start + 3 hours) ends the action without payment.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-meisterpruefung-exam)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 13 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Beteiligung (share in a venture): offer, kind 0x55 (HE_EVT_BETEILIGUNG_MSG)](../../svg/actions/action-meisterpruefung-exam.svg)

```mermaid
stateDiagram-v2
    state "0 Open popup" as s0
    state "1 Wait for answer" as s1
    state "-1 / -2 Cancelled" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s0: tick [!started]
    s1 --> s1: tick [!started]
    s0 --> s3: tick [!popup_ok]
    s0 --> s1: tick [popup_ok]
    s1 --> s3: tick [deadline_passed]
    s1 --> s0: tick [!slot_alive]
    s1 --> s1: tick [!prompt_active || button == -1]
    s1 --> s3: tick [button == 2]
    s1 --> s3: tick [button == 1]
    s1 --> s1: tick
    s2 --> s3: tick
    s0 --> s2: cancel
    s1 --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Open popup | `0` | initial | The offer is due or waits for its start time. Computes the stake (wealth * 0.05) into f_b0. |  |
| 1 Wait for answer | `1` | normal | The popup is on screen and the action waits for the player to press a button. The offer lapses three hours after it started. |  |
| -1 / -2 Cancelled | `-1` | normal | The action has ended or was called off. It has no further effect on the game and the next tick releases its record. |  |
| Freed |  | final | The offer was accepted, refused or lapsed. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Open popup | tick | `!started` | 0 Open popup | The offer is not shown yet because the start time at +0x44 has not come. |  |  | `he_RunMeisterpruefungExam.c:57` |
| 1 | 1 Wait for answer | tick | `!started` | 1 Wait for answer | The popup is not serviced because the start time at +0x44 has not come. |  |  | `he_RunMeisterpruefungExam.c:57` |
| 2 | 0 Open popup | tick | `!popup_ok` | Freed | No popup could be opened, so the message is dropped and the action ends without asking the player. |  | `gm_CalcPersonWealth` `d2_CreateActionPopupSlot` `he_FreeAction` | `he_RunMeisterpruefungExam.c:69` |
| 3 | 0 Open popup | tick | `popup_ok` | 1 Wait for answer | The player is offered a share in a venture for 5 percent of the house's wealth. |  | `gm_CalcPersonWealth` `d2_CreateActionPopupSlot` `d2_SetForm` `io_AppendText` | `he_RunMeisterpruefungExam.c:75` |
| 4 | 1 Wait for answer | tick | `deadline_passed` | Freed | The player did not answer within three hours. The offer is withdrawn and nothing is paid. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungExam.c:78` |
| 5 | 1 Wait for answer | tick | `!slot_alive` | 0 Open popup | The offer popup disappeared without an answer, so the player is asked again. The slot pointer at +0x74 is 0 and the popup is reopened. |  |  | `he_RunMeisterpruefungExam.c:84` |
| 6 | 1 Wait for answer | tick | `!prompt_active \|\| button == -1` | 1 Wait for answer | The player has not answered this popup yet, or another popup has the input. The action keeps waiting. |  |  | `he_RunMeisterpruefungExam.c:87` |
| 7 | 1 Wait for answer | tick | `button == 2` | Freed | The player takes the share: the stake goes from the house to the city and a kind 0x56 action (HE_EVT_BETEILIGUNG, counter 4, code 0x11) is requested that pays out the result later. | `paid = 1` | `cm_RequestTransferCurrencyNoKill` `cm_SendCopyEntityData` `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungExam.c:90` |
| 8 | 1 Wait for answer | tick | `button == 1` | Freed | The player declines the offer. The popup closes and nothing else happens here. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungExam.c:110` |
| 9 | 1 Wait for answer | tick |  | 1 Wait for answer | Other button values are ignored. |  |  | `he_RunMeisterpruefungExam.c:115` |
| 10 | -1 / -2 Cancelled | tick |  | Freed | The ended action is cleaned up: an open popup is closed and the record is released. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungExam.c:50` |
| 11 | 0 Open popup | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunMeisterpruefungExam.c:50` |
| 12 | 1 Wait for answer | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunMeisterpruefungExam.c:50` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunMeisterpruefungExam(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `popup_ok` | input | bool | 1 |  | d2_CreateActionPopupSlot left a popup slot at +0x74. |
| `slot_alive` | input | bool | 1 |  | The popup slot pointer at +0x74 is still nonzero in the wait state. |
| `prompt_active` | input | bool | 0 |  | he_ActivePromptActorId equals the popup's id (slot + 8). |
| `button` | input | int | -1 | 0 = 0, 1 = 1 (decline / close), 2 = 2 (accept), -1 = none | d2_DialogButtonAction: -1 nothing pressed. 2 pays the stake, 1 declines. |
| `started` | input | bool | 1 |  | gm_CompareGameTime(gm_GameTime, action+0x44) is not -1: the start time is reached. |
| `deadline_passed` | input | bool | 0 |  | gm_CompareGameTime(gm_GameTime, action+0x52) > 0. he_InitMeisterpruefDialog sets +0x52 to the start time plus 3 hours. |
| `paid` | output | bool | 0 |  | cm_RequestTransferCurrencyNoKill sent f_b0 (the stake) from the house to the city. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunMeisterpruefungExam` | C source | RELOC | GOLDTL `0x00550980` | [`he_RunMeisterpruefungExam.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunMeisterpruefungExam.c) |
| `he_InitMeisterpruefDialog` | C source | RELOC | GOLDTL `0x00550940` | [`he_InitMeisterpruefDialog.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitMeisterpruefDialog.c) |

## Notes

- In GOLD the accept value is 0 instead of 2 (compile time constant in the source). GOLD 0x005489a0 is 534 bytes, GOLDTL and GOLDDETL 537.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
