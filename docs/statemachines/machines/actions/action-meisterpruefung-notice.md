# Meisterpruefung training notice (action 0x25)

Generated from [`data/actions/action-meisterpruefung-notice.json`](../../data/actions/action-meisterpruefung-notice.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 0x25. When the time at +0x52 is reached it opens a popup (text 0x159a) with a spoken line that tells the player a character can train for the next job level. Accept enters the character's current building (object 0x13); decline closes the popup. Kind 0x25 is HE_MEISTER_PRUEFUNG_MSG (master's exam message) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-meisterpruefung-notice)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 12 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Meisterpruefung training notice (action 0x25)](../../svg/actions/action-meisterpruefung-notice.svg)

```mermaid
stateDiagram-v2
    state "0 Open popup" as s0
    state "1 Wait for answer" as s1
    state "-1 / -2 Cancelled" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s0: tick [!due]
    s1 --> s1: tick [!due]
    s2 --> s2: tick [!due]
    s0 --> s3: tick [!popup_ok]
    s0 --> s1: tick [popup_ok]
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
| 0 Open popup | `0` | initial | The notice is about to be shown: a character of the house can now train for the next job level. |  |
| 1 Wait for answer | `1` | normal | The popup is on screen and the action waits for the player to press a button. There is no deadline. |  |
| -1 / -2 Cancelled | `-1` | normal | The training notice is out of date because the same house has received its diploma. he_InitMeisterpruefungPassed writes -1 into the pending notice; the next call removes it. |  |
| Freed |  | final | The training notice was answered, closed or withdrawn. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Open popup | tick | `!due` | 0 Open popup | It is too early for this action; it does nothing until its time has come. |  |  | `he_RunMeisterpruefungNotice.c:38` |
| 1 | 1 Wait for answer | tick | `!due` | 1 Wait for answer | It is too early for this action; it does nothing until its time has come. |  |  | `he_RunMeisterpruefungNotice.c:38` |
| 2 | -1 / -2 Cancelled | tick | `!due` | -1 / -2 Cancelled | The time gate runs before the state switch. |  |  | `he_RunMeisterpruefungNotice.c:38` |
| 3 | 0 Open popup | tick | `!popup_ok` | Freed | No popup could be opened, so the message is dropped and the action ends without asking the player. |  | `d2_CreateActionPopupSlot` `he_FreeAction` | `he_RunMeisterpruefungNotice.c:45` |
| 4 | 0 Open popup | tick | `popup_ok` | 1 Wait for answer | Sound bank by gender and job range (BERUF_TRAINING_SPIELER_MAENNLICH / WEIBLICH, ADDON_ prefix for job index above 12). |  | `d2_CreateActionPopupSlot` `gm_LookupEntityRecordById` `sb_FindBankByName` `d3snd_QueueSound` `io_AppendText` | `he_RunMeisterpruefungNotice.c:73` |
| 5 | 1 Wait for answer | tick | `!prompt_active \|\| button == -1` | 1 Wait for answer | The player has not answered this popup yet, or another popup has the input. The action keeps waiting. |  |  | `he_RunMeisterpruefungNotice.c:76` |
| 6 | 1 Wait for answer | tick | `button == 2` | Freed | The player accepts and is taken into the building where the character is, to start the training there. | `entered = in_building` | `gm_LookupEntityRecordById` `gm_QueryEntities` `d2_EnterBuildingObjekt` `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungNotice.c:79` |
| 7 | 1 Wait for answer | tick | `button == 1` | Freed | Falls through into the -1 / -2 case. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungNotice.c:92` |
| 8 | 1 Wait for answer | tick |  | 1 Wait for answer | A button value this action does not know is ignored and the popup stays open. |  |  | `he_RunMeisterpruefungNotice.c:89` |
| 9 | -1 / -2 Cancelled | tick |  | Freed | The ended action is cleaned up: an open popup is closed and the record is released. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungNotice.c:92` |
| 10 | 0 Open popup | cancel |  | -1 / -2 Cancelled | The house has just received a master diploma, so the unread notice about training is withdrawn. he_InitMeisterpruefungPassed finds it with he_StartHandlungSearch(2, 2, house, 0, 0x25) and sets action_state = -1. |  | `he_InitMeisterpruefungPassed` | `he_InitMeisterpruefungPassed.c:18` |
| 11 | 1 Wait for answer | cancel |  | -1 / -2 Cancelled | The house receives its diploma while the notice is on screen, so the notice is withdrawn. he_InitMeisterpruefungPassed finds the first matching kind 0x25 record of the house and sets action_state = -1; the next call closes the popup. |  | `he_InitMeisterpruefungPassed` | `he_InitMeisterpruefungPassed.c:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunMeisterpruefungNotice(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `popup_ok` | input | bool | 1 |  | d2_CreateActionPopupSlot left a popup slot at +0x74. |
| `slot_alive` | input | bool | 1 |  | The popup slot pointer at +0x74 is still nonzero in the wait state. |
| `prompt_active` | input | bool | 0 |  | he_ActivePromptActorId equals the popup's id (slot + 8). |
| `button` | input | int | -1 | 0 = 0, 1 = 1 (decline / close), 2 = 2 (accept), -1 = none | d2_DialogButtonAction: -1 nothing pressed. 2 enters the building, 1 closes the popup. |
| `due` | input | bool | 1 |  | gm_CompareGameTime(gm_GameTime, action+0x52) >= 0. he_InitMeisterpruefungNotice sets +0x52 to the creation time. |
| `in_building` | input | bool | 1 |  | The character's current_building pointer is nonzero when accept is pressed. |
| `entered` | output | bool | 0 |  | d2_EnterBuildingObjekt was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunMeisterpruefungNotice` | C source | RELOC | GOLDTL `0x00565100` | [`he_RunMeisterpruefungNotice.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunMeisterpruefungNotice.c) |
| `he_InitMeisterpruefungNotice` | C source | RELOC | GOLDTL `0x005650d0` | [`he_InitMeisterpruefungNotice.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitMeisterpruefungNotice.c) |
| `he_InitMeisterpruefungPassed` | C source | RELOC | GOLDTL `0x005652f0` | [`he_InitMeisterpruefungPassed.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitMeisterpruefungPassed.c) |

## Notes

- In GOLD the accept value is 0 instead of 2 (compile time constant in the source).
- State 1 reads the slot pointer at +0x74 without a null check. On accept it also uses the character record and the object 0x13 query result without null checks (he_RunMeisterpruefungNotice.c:80-83).
- When the character at +0xac is not found in state 0 the popup is still opened and action_state still becomes 1, but no sound plays and no text is added (he_RunMeisterpruefungNotice.c:49-73).
- Hand-off: creating the passed diploma (action 0x26, machine action-meisterpruefung-passed) cancels a pending notice.
- GOLD 0x0055ce90 and GOLDDETL 0x0054b250 have the same size (492 bytes).
