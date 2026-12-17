# Spende (donation) request, kind 0x54 (HE_EVT_SPENDE)

Generated from [`data/actions/action-meisterpruefung-prompt.json`](../../data/actions/action-meisterpruefung-prompt.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

The city asks a house for a donation of 3 percent of its wealth. Kind 0x54 (84), HE_EVT_SPENDE (donation) in he_ActionNames; the function name he_RunMeisterpruefungPrompt does not fit. From the start time at +0x44 on it shows a popup with text 0x10b1. Accept moves the credits from the house to the city and raises the office holders' favor by 8; decline lowers it by 6.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-meisterpruefung-prompt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 11 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Spende (donation) request, kind 0x54 (HE_EVT_SPENDE)](../../svg/actions/action-meisterpruefung-prompt.svg)

```mermaid
stateDiagram-v2
    state "0 Open popup" as s0
    state "1 Wait for answer" as s1
    state "-1 / -2 Cancelled" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s0: tick [!started]
    s1 --> s1: tick [!started]
    s0 --> s1: tick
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
| 0 Open popup | `0` | initial | The donation request is about to be shown: the house is asked for 3 percent of its wealth. |  |
| 1 Wait for answer | `1` | normal | The popup is on screen and the action waits for the player to press a button. There is no deadline. |  |
| -1 / -2 Cancelled | `-1` | normal | The action has ended or was called off. It has no further effect on the game and the next tick releases its record. |  |
| Freed |  | final | The donation request was answered or called off. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Open popup | tick | `!started` | 0 Open popup | It is too early for this action; it does nothing until its time has come. |  |  | `he_RunMeisterpruefungPrompt.c:27` |
| 1 | 1 Wait for answer | tick | `!started` | 1 Wait for answer | It is too early for this action; it does nothing until its time has come. |  |  | `he_RunMeisterpruefungPrompt.c:27` |
| 2 | 0 Open popup | tick |  | 1 Wait for answer | The player is shown the request to donate 3 percent of the house's wealth. |  | `gm_CalcPersonWealth` `d2_CreateActionPopupSlot` `d2_SetForm` `io_AppendText` | `he_RunMeisterpruefungPrompt.c:39` |
| 3 | 1 Wait for answer | tick | `!slot_alive` | 0 Open popup | The popup window disappeared without an answer, so the action goes back and opens it again. |  |  | `he_RunMeisterpruefungPrompt.c:43` |
| 4 | 1 Wait for answer | tick | `!prompt_active \|\| button == -1` | 1 Wait for answer | The player has not answered this popup yet, or another popup has the input. The action keeps waiting. |  |  | `he_RunMeisterpruefungPrompt.c:46` |
| 5 | 1 Wait for answer | tick | `button == 2` | Freed | The player pays: 3 percent of the house wealth, computed again at this moment (it can differ from the sum shown in the popup), goes to the city and the office holders think better of the house. | `paid = 1`<br>`favor_delta = 8` | `gm_CalcPersonWealth` `cm_RequestMoveCredits` `gm_AdjustOfficeHoldersFavor` `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungPrompt.c:49` |
| 6 | 1 Wait for answer | tick | `button == 1` | Freed | The player refuses and the office holders think worse of the house. | `favor_delta = -6` | `gm_AdjustOfficeHoldersFavor` `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungPrompt.c:61` |
| 7 | 1 Wait for answer | tick |  | 1 Wait for answer | A button value this action does not know is ignored and the popup stays open. |  |  | `he_RunMeisterpruefungPrompt.c:66` |
| 8 | -1 / -2 Cancelled | tick |  | Freed | The ended action is cleaned up: an open popup is closed and the record is released. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungPrompt.c:73` |
| 9 | 0 Open popup | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunMeisterpruefungPrompt.c:26` |
| 10 | 1 Wait for answer | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunMeisterpruefungPrompt.c:26` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunMeisterpruefungPrompt(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_alive` | input | bool | 1 |  | The popup slot pointer at +0x74 is still nonzero in the wait state. |
| `prompt_active` | input | bool | 0 |  | he_ActivePromptActorId equals the popup's id (slot + 8). |
| `button` | input | int | -1 | 0 = 0, 1 = 1 (decline / close), 2 = 2 (accept), -1 = none | d2_DialogButtonAction: -1 nothing pressed. 2 pays, 1 declines. |
| `started` | input | bool | 1 |  | gm_CompareGameTime(gm_GameTime, action+0x44) is not -1. |
| `favor_delta` | output | int | 0 |  | Argument of gm_AdjustOfficeHoldersFavor: 8 after paying, -6 after declining. |
| `paid` | output | bool | 0 |  | cm_RequestMoveCredits sent wealth * 0.03 from the house to the city. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunMeisterpruefungPrompt` | C source | RELOC | GOLDTL `0x005507a0` | [`he_RunMeisterpruefungPrompt.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunMeisterpruefungPrompt.c) |
| `he_StartMeisterpruefungPrompt` | C source | EXACT | GOLDTL `0x00550770` | [`he_StartMeisterpruefungPrompt.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartMeisterpruefungPrompt.c) |

## Notes

- State 0 does not check that d2_CreateActionPopupSlot produced a slot before it reads +0x74.
- There is no deadline: the prompt waits until a button is pressed.
- GOLDTL and GOLDDETL (0x00536bd0, 406 bytes) accept on 2. GOLD has the function at 0x005487c0, inside the native ledger row 0x00548600, and pays when d2_DialogButtonAction is 0 (test at 0x00548832); decline is 1 in all editions. The popup buttons are %ia (accept) and %in (decline) text buttons built by d2_RenderMarkupText, which sets flag 0x10 on the %in button. d2_HitTestGui (RELOC in all three editions) returns for such a button (flags & 0x10) >> 4 in GOLD, so 0 for accept and 1 for decline, and 1 for decline or 2 otherwise in GOLDTL and GOLDDETL; d2_ProcessMouseInput copies that into d2_DialogButtonAction (GOLD 0x0047858f). So the GOLD popup does give its accept button the id 0.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
