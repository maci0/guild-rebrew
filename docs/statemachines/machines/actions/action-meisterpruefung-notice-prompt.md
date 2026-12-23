# Question for the kind 0x7f offer (action 126)

Generated from [`data/actions/action-meisterpruefung-notice-prompt.json`](../../data/actions/action-meisterpruefung-notice-prompt.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Asks a player whether to take the offer made by an action of kind 0x7f (machine action-0x7f-offer): money in exchange for health. Runs action kind 126 (0x7e), which has no name in he_ActionNames. It opens the popup Berufe\Messagebox_Meisterpruefung with text 0x10b9 (city name and house) and waits up to the deadline at +0x52 (creation + 2 hours). Accept looks up the kind 0x7f record by its serial with he_StartHandlungSearch(2, 2, house, 1, f_b0) and sets its f_b0 to 1. What the offer is about in the game is unknown. The Meisterpruefung (master's exam) in the function and popup names does not fit: kinds 0x24 to 0x26 run that exam.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-meisterpruefung-notice-prompt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 11 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Question for the kind 0x7f offer (action 126)](../../svg/actions/action-meisterpruefung-notice-prompt.svg)

```mermaid
stateDiagram-v2
    state "0 Open popup" as s0
    state "1 Wait for answer" as s1
    state "-1 / -2 Cancelled" as s2
    state "Freed" as s3
    [*] --> s0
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
| 0 Open popup | `0` | initial | The player has an offer he has not seen yet. he_StartMeisterpruefungNotice sets state 0 and the deadline two hours ahead. |  |
| 1 Wait for answer | `1` | normal | The popup is on screen and the action waits for the player to press a button. The question lapses two hours after it was created. |  |
| -1 / -2 Cancelled | `-1` | normal | The action has ended or was called off. It has no further effect on the game and the next tick releases its record. |  |
| Freed |  | final | The question was answered or lapsed. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Open popup | tick | `!popup_ok` | Freed | No popup could be opened, so the message is dropped and the action ends without asking the player. |  | `d2_CreateActionPopupSlot` `he_FreeAction` | `he_RunMeisterpruefungNoticePrompt.c:37` |
| 1 | 0 Open popup | tick | `popup_ok` | 1 Wait for answer | The player is shown the offer. |  | `d2_CreateActionPopupSlot` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` | `he_RunMeisterpruefungNoticePrompt.c:44` |
| 2 | 1 Wait for answer | tick | `deadline_passed` | Freed | The player did not answer within two hours. The popup closes and the offer counts as not accepted. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungNoticePrompt.c:47` |
| 3 | 1 Wait for answer | tick | `!slot_alive` | 0 Open popup | The popup window disappeared without an answer, so the action goes back and opens it again. |  |  | `he_RunMeisterpruefungNoticePrompt.c:53` |
| 4 | 1 Wait for answer | tick | `!prompt_active \|\| button == -1` | 1 Wait for answer | The player has not answered this popup yet, or another popup has the input. The action keeps waiting. |  |  | `he_RunMeisterpruefungNoticePrompt.c:56` |
| 5 | 1 Wait for answer | tick | `button == 2` | Freed | The player accepts. The kind 0x7f record that asked is marked as accepted (f_b0 = 1) and pays out when it comes due. | `accepted = 1` | `he_StartHandlungSearch` `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungNoticePrompt.c:59` |
| 6 | 1 Wait for answer | tick | `button == 1` | Freed | The player declines and the popup closes. The kind 0x7f record stays unmarked. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungNoticePrompt.c:66` |
| 7 | 1 Wait for answer | tick |  | 1 Wait for answer | A button value this action does not know is ignored and the popup stays open. |  |  | `he_RunMeisterpruefungNoticePrompt.c:70` |
| 8 | -1 / -2 Cancelled | tick |  | Freed | The ended action is cleaned up: an open popup is closed and the record is released. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungNoticePrompt.c:77` |
| 9 | 0 Open popup | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunMeisterpruefungNoticePrompt.c:30` |
| 10 | 1 Wait for answer | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunMeisterpruefungNoticePrompt.c:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunMeisterpruefungNoticePrompt(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `popup_ok` | input | bool | 1 |  | d2_CreateActionPopupSlot left a popup slot at +0x74. |
| `slot_alive` | input | bool | 1 |  | The popup slot pointer at +0x74 is still nonzero in the wait state. |
| `prompt_active` | input | bool | 0 |  | he_ActivePromptActorId equals the popup's id (slot + 8). |
| `button` | input | int | -1 | 0 = 0, 1 = 1 (decline / close), 2 = 2 (accept), -1 = none | d2_DialogButtonAction: -1 nothing pressed. 2 accepts, 1 declines. |
| `deadline_passed` | input | bool | 0 |  | gm_CompareGameTime(gm_GameTime, action+0x52) > 0. |
| `accepted` | output | bool | 0 |  | The kind 0x7f record's f_b0 was set to 1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunMeisterpruefungNoticePrompt` | C source | RELOC | GOLDTL `0x0055a3d0` | [`he_RunMeisterpruefungNoticePrompt.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunMeisterpruefungNoticePrompt.c) |
| `he_StartMeisterpruefungNotice` | C source | RELOC | GOLDTL `0x0055a380` | [`he_StartMeisterpruefungNotice.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartMeisterpruefungNotice.c) |

## Notes

- In GOLD the accept value is 0 instead of 2 (compile time constant in the source). GOLD 0x005522e0 is 355 bytes, GOLDTL and GOLDDETL 358.
- The accept branch writes through the pointer returned by he_StartHandlungSearch without a null check. he_RunAction0x7f creates this prompt and stores its own serial in f_b0, so the search returns that kind 0x7f record.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
