# Meisterpruefung passed diploma (action 0x26)

Generated from [`data/actions/action-meisterpruefung-passed.json`](../../data/actions/action-meisterpruefung-passed.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 0x26. Runs only on the client of the owning house while the world HUD is shown and after the time at +0x44. Opens the diploma popup Berufe\Meisterpruefung_BESTANDEN, sets the character's new job level, tells the other player houses, plays the spoken diploma, then waits for the popup to be closed. Kind 0x26 is HE_MEISTER_BESTANDEN (master exam passed) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-meisterpruefung-passed)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 18 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Meisterpruefung passed diploma (action 0x26)](../../svg/actions/action-meisterpruefung-passed.svg)

```mermaid
stateDiagram-v2
    state "0 Open diploma" as s0
    state "1 Speak diploma" as s1
    state "2 Wait for close" as s2
    state "-1 / -2 Cancelled" as s3
    state "Freed" as s4
    [*] --> s0
    s0 --> s0: tick [!local_ready]
    s1 --> s1: tick [!local_ready]
    s2 --> s2: tick [!local_ready]
    s3 --> s3: tick [!local_ready]
    s0 --> s4: tick [!popup_ok]
    s0 --> s1: tick [popup_ok]
    s1 --> s2: tick
    s2 --> s0: tick [!slot_alive]
    s2 --> s2: tick [!prompt_active && !(modal && hud_is_slot)]
    s2 --> s2: tick [button == -1 && !(modal && hud_is_slot)]
    s2 --> s4: tick [button == 2]
    s2 --> s4: tick [button == 1]
    s2 --> s4: tick [modal]
    s2 --> s2: tick
    s3 --> s4: tick
    s0 --> s3: cancel
    s1 --> s3: cancel
    s2 --> s3: cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Open diploma | `0` | initial | A character has passed the master exam and the diploma is about to be shown. he_InitMeisterpruefungPassed sets +0x52 to now and cancels a pending training notice (action 0x25) of the house. |  |
| 1 Speak diploma | `1` | normal | Queues the fanfare (short, medium or long by level) and the spoken diploma lines. |  |
| 2 Wait for close | `2` | normal | The diploma is on screen and its text has been spoken. The action waits for the player to close it. |  |
| -1 / -2 Cancelled | `-1` | normal | The action has ended or was called off. It has no further effect on the game and the next tick releases its record. |  |
| Freed |  | final | The diploma was closed or could not be shown. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Open diploma | tick | `!local_ready` | 0 Open diploma | Only the owning player sees the diploma, and only in the world view after the scheduled time. Until then nothing happens. |  |  | `he_RunMeisterpruefungPassed.c:54` |
| 1 | 1 Speak diploma | tick | `!local_ready` | 1 Speak diploma | Only the owning player sees the diploma, and only in the world view. Until then nothing happens. |  |  | `he_RunMeisterpruefungPassed.c:54` |
| 2 | 2 Wait for close | tick | `!local_ready` | 2 Wait for close | Only the owning player sees the diploma, and only in the world view. Until then nothing happens. |  |  | `he_RunMeisterpruefungPassed.c:54` |
| 3 | -1 / -2 Cancelled | tick | `!local_ready` | -1 / -2 Cancelled | The gates run before the state switch. |  |  | `he_RunMeisterpruefungPassed.c:54` |
| 4 | 0 Open diploma | tick | `!popup_ok` | Freed | No popup could be opened, so the diploma is not shown and the action ends. The new job level is not set in this case. |  | `d2_CreateActionPopupSlot` `he_FreeAction` | `he_RunMeisterpruefungPassed.c:74` |
| 5 | 0 Open diploma | tick | `popup_ok` | 1 Speak diploma | Text 0x15c3. If the character's entity_state is 5, 6 or 7, every other house of kind 6 or 7 gets message 0x1c1f and bit 31 of the character's f_1c8 is cleared. | `level_set = 1` | `d2_CreateActionPopupSlot` `d2_SetForm` `d2_CenterDialogWindows` `io_AppendText` `cm_RequestSetEntityLevel` `io_FormatTextBuffer` `he_PostEntityMessage` | `he_RunMeisterpruefungPassed.c:111` |
| 6 | 1 Speak diploma | tick |  | 2 Wait for close | The diploma is read aloud: a fanfare, the new job title, the workshop name and the guild's signature. |  | `sb_FindBankByName` `d3snd_QueueSound` | `he_RunMeisterpruefungPassed.c:156` |
| 7 | 2 Wait for close | tick | `!slot_alive` | 0 Open diploma | Popup slot lost: state written to 0, the diploma opens again. |  |  | `he_RunMeisterpruefungPassed.c:170` |
| 8 | 2 Wait for close | tick | `!prompt_active && !(modal && hud_is_slot)` | 2 Wait for close | Another popup has the input and no menu forces this one shut, so the diploma stays open. |  |  | `he_RunMeisterpruefungPassed.c:173` |
| 9 | 2 Wait for close | tick | `button == -1 && !(modal && hud_is_slot)` | 2 Wait for close | The player has not pressed anything yet, so the diploma stays open. |  |  | `he_RunMeisterpruefungPassed.c:181` |
| 10 | 2 Wait for close | tick | `button == 2` | Freed | The player confirms the diploma and it closes. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungPassed.c:190` |
| 11 | 2 Wait for close | tick | `button == 1` | Freed | The player closes the diploma with the other button; a menu action that was waiting behind it is cleared too. | `modal_cleared = 1` | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungPassed.c:195` |
| 12 | 2 Wait for close | tick | `modal` | Freed | A modal UI action is active: the diploma is closed. | `modal_cleared = 1` | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungPassed.c:207` |
| 13 | 2 Wait for close | tick |  | 2 Wait for close | The pressed button is not one the diploma knows and no menu action is waiting, so it stays open. |  |  | `he_RunMeisterpruefungPassed.c:202` |
| 14 | -1 / -2 Cancelled | tick |  | Freed | The ended action is cleaned up: an open popup is closed and the record is released. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefungPassed.c:160` |
| 15 | 0 Open diploma | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunMeisterpruefungPassed.c:160` |
| 16 | 1 Speak diploma | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunMeisterpruefungPassed.c:160` |
| 17 | 2 Wait for close | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunMeisterpruefungPassed.c:160` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunMeisterpruefungPassed(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `popup_ok` | input | bool | 1 |  | d2_CreateActionPopupSlot left a popup slot at +0x74. |
| `slot_alive` | input | bool | 1 |  | The popup slot pointer at +0x74 is still nonzero in the wait state. |
| `prompt_active` | input | bool | 0 |  | he_ActivePromptActorId equals the popup's id (slot + 8). |
| `button` | input | int | -1 | 0 = 0, 1 = 1 (decline / close), 2 = 2 (accept), -1 = none | d2_DialogButtonAction: -1 nothing pressed. 2 and 1 both close the diploma; 1 also clears d2_UiActionModalActive. |
| `local_ready` | input | bool | 1 |  | gm_LocalPlayerSlot is the action's house, gm_InWorldHud is set and the time at +0x44 is not in the future. |
| `modal` | input | bool | 0 |  | d2_UiActionModalActive. |
| `hud_is_slot` | input | bool | 0 |  | tp_d2_ActiveHudSlot equals the popup slot. |
| `level_set` | output | bool | 0 |  | cm_RequestSetEntityLevel sent the level byte +0xb1. |
| `modal_cleared` | output | bool | 0 |  | The function reset d2_UiActionModalActive to 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunMeisterpruefungPassed` | C source | RELOC | GOLDTL `0x00565350` | [`he_RunMeisterpruefungPassed.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunMeisterpruefungPassed.c) |
| `he_InitMeisterpruefungPassed` | C source | RELOC | GOLDTL `0x005652f0` | [`he_InitMeisterpruefungPassed.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitMeisterpruefungPassed.c) |

## Notes

- In GOLD the accept value is 0 instead of 2 (compile time constant in the source). GOLD 0x0055d0e0 is 1192 bytes, GOLDTL and GOLDDETL 1196.
- Before the switch, when byte +0xb1 is 0, the function copies the character's level byte (+0x164) into +0xb0 and level - 1 into +0xb1.
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
