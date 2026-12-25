# Pakt mit dem Tod (death pact) payment prompt, action 0x8b

Generated from [`data/actions/action-death-pact-prompt.json`](../../data/actions/action-death-pact-prompt.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Asks a human player whether to pay the death pact demand raised by action 0x8a. The request carries flags 9, so the record sits in the popup list (flags & 8) and is stepped by he_RunQueuedActions without a due time gate. The first step opens a popup, later steps wait for a button or for the deadline at +0x52 set by the create handler. Accept transfers the amount and marks the player as having paid, decline and timeout only post a message. The record is freed in every outcome.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-death-pact-prompt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 15 | `((HE_ACTION_RECORD*) u)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Pakt mit dem Tod (death pact) payment prompt, action 0x8b](../../svg/actions/action-death-pact-prompt.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Open popup" as s1
    state "1 Popup open" as s2
    state "-2 Cancelled" as s3
    state "Record freed" as s4
    [*] --> s0
    s0 --> s1: create [hour ≥ 0x17]
    s0 --> s1: create
    s1 --> s3: cancel
    s2 --> s3: cancel
    s3 --> s4: tick
    s1 --> s4: tick [!actor_found || already_paid]
    s1 --> s4: tick [!popup_ok]
    s1 --> s2: tick
    s2 --> s4: tick [!actor_found || already_paid]
    s2 --> s4: tick [timed_out]
    s2 --> s1: tick [popup_lost]
    s2 --> s2: tick [!prompt_active || button == -1]
    s2 --> s4: tick [button == 2]
    s2 --> s4: tick [button == 1]
    s2 --> s2: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled, but the create handler of this action has not run yet. |  |
| 0 Open popup | `0` | normal | The player has not seen the demand yet. The next step opens the message box that asks for the payment. |  |
| 1 Popup open | `1` | normal | The message box is on screen and the game waits for the player to pay, refuse, or let the deadline pass. |  |
| -2 Cancelled | `-2` | normal | The prompt was cancelled because the asked player no longer exists. The next step closes the popup. |  |
| Record freed |  | final | The action is over. Its record slot is empty and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `hour >= 0x17` | 0 Open popup | Late in the day: due = now + 24 hours, then the hour word of the due time is set to 0xc. | `delay_hours = 0x18` | `gm_AddTime` | `he_StartDeathPactPrompt:5` |
| 1 | Record allocated | create |  | 0 Open popup | The player has six hours to answer the demand of the pact with death. due = now + 6 hours. | `delay_hours = 6` | `gm_AddTime` | `he_StartDeathPactPrompt:10` |
| 2 | 0 Open popup | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x8b is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 3 | 1 Popup open | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x8b is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 4 | -2 Cancelled | tick |  | Record freed | The demand is withdrawn and disappears from the screen. Closes the popup if +0x74 is set, then frees the record. | `result = 4` | `d2_CloseActionPopup` `he_FreeAction` | `he_HandleDeathPactPrompt:11` |
| 5 | 0 Open popup | tick | `!actor_found \|\| already_paid` | Record freed | The collector no longer exists or the player has already paid a pact, so the question is withdrawn: the handler writes -2 and frees the record in the same call. | `result = 4` | `he_FreeAction` | `he_HandleDeathPactPrompt:8` |
| 6 | 0 Open popup | tick | `!popup_ok` | Record freed | No popup slot could be created for the demand, so the record is freed without asking. | `result = 4` | `d2_CreateActionPopupSlot` `he_FreeAction` | `he_HandleDeathPactPrompt:24` |
| 7 | 0 Open popup | tick |  | 1 Popup open | Opens the popup with text 0x40fd (collector, amount at +0xb8) and plays NACHRICHTEN_FRIEDHOF_09. |  | `d2_CreateActionPopupSlot` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `d3snd_QueueSound` | `he_HandleDeathPactPrompt:32` |
| 8 | 1 Popup open | tick | `!actor_found \|\| already_paid` | Record freed | The collector vanished or the pact got paid elsewhere while the popup was open; the popup is closed without an answer. | `result = 4` | `d2_CloseActionPopup` `he_FreeAction` | `he_HandleDeathPactPrompt:8` |
| 9 | 1 Popup open | tick | `timed_out` | Record freed | The player did not answer in time. This counts as a refusal and the collector's owner is told so. | `result = 3` | `he_DeclineDeathPactPayment` `d2_CloseActionPopup` `he_FreeAction` | `he_HandleDeathPactPrompt:35` |
| 10 | 1 Popup open | tick | `popup_lost` | 0 Open popup | The popup slot is gone; state 0 recreates it on the next tick. |  |  | `he_HandleDeathPactPrompt:42` |
| 11 | 1 Popup open | tick | `!prompt_active \|\| button == -1` | 1 Popup open | The player has not decided yet, or another popup is active. The demand stays open. |  |  | `he_HandleDeathPactPrompt:45` |
| 12 | 1 Popup open | tick | `button == 2` | Record freed | The player pays and will not be asked for a pact again. cm_RequestTransferCurrencyNoKill pays the amount, cm_RequestChangeBits sets flag bit 0x1 of the payer's byte +0x1cc, message 0x40fe is posted. | `result = 1` | `he_AcceptDeathPactPayment` `d2_CloseActionPopup` `he_FreeAction` | `he_HandleDeathPactPrompt:48` |
| 13 | 1 Popup open | tick | `button == 1` | Record freed | The player refuses and pays nothing. Message 0x40ff reports the refusal. | `result = 2` | `he_DeclineDeathPactPayment` `d2_CloseActionPopup` `he_FreeAction` | `he_HandleDeathPactPrompt:54` |
| 14 | 1 Popup open | tick |  | 1 Popup open | Any other button value is ignored. |  |  | `he_HandleDeathPactPrompt:59` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartDeathPactPrompt() | Create handler, run when the 0x8b request sent by he_RunDeathPact is executed. |
| `tick` | he_HandleDeathPactPrompt() | One dispatch from he_RunQueuedActions (he_RunQueuedActions:10), which steps every record in he_ActiveActions regardless of the due time. |
| `cancel` | he_CancelInvalidBuildingAction() | he_CancelInvalidBuildingAction writes action_state = -2; he_RunQueuedActions calls it before each dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 12 | 0..23 | Hour word (+0x56) of the game time copied into the due time by the create handler. |
| `actor_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the pact collector. |
| `already_paid` | input | bool | 0 |  | Flag bit 0x1 of the byte at +0x1cc of the owner's slot: the pact was paid before. |
| `popup_ok` | input | bool | 1 |  | d2_CreateActionPopupSlot produced a popup slot (+0x74 nonzero). |
| `popup_lost` | input | bool | 0 |  | +0x74 is zero again while waiting in state 1. |
| `timed_out` | input | bool | 0 |  | gm_CompareGameTime(gm_GameTime, +0x52) > 0: the deadline set by the create handler has passed (6 hours after creation, or 12:00 of the next day when created at hour 23). |
| `prompt_active` | input | bool | 1 |  | he_ActivePromptActorId equals the dialog id of this popup. |
| `button` | input | int | -1 | 0 = button 0 (accept in GOLD), 1 = decline, 2 = accept (GoldTL, GoldDETL), -1 = none | d2_DialogButtonAction. |
| `delay_hours` | output | int | 0 |  | Hours until the deadline set by the create handler: 6, or 24 when the hour is 23. |
| `result` | output | int | 0 | 0 = open, 1 = paid, 2 = declined, 3 = declined by timeout, 4 = dropped | Outcome of the prompt. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_HandleDeathPactPrompt` | C source | RELOC | GOLDTL `0x00579460` | [`he_HandleDeathPactPrompt.c`](../../../../src/Develop/DieGildeAddOn/game/he_HandleDeathPactPrompt.c) |
| `he_StartDeathPactPrompt` | C source | RELOC | GOLDTL `0x00579320` | [`he_AcceptDeathPactPayment.c`](../../../../src/Develop/DieGildeAddOn/game/he_AcceptDeathPactPayment.c) |
| `he_AcceptDeathPactPayment` | C source | RELOC | GOLDTL `0x00579390` | [`he_AcceptDeathPactPayment.c`](../../../../src/Develop/DieGildeAddOn/game/he_AcceptDeathPactPayment.c) |
| `he_DeclineDeathPactPayment` | C source | RELOC | GOLDTL `0x00579410` | [`he_DeclineDeathPactPayment.c`](../../../../src/Develop/DieGildeAddOn/game/he_DeclineDeathPactPayment.c) |
| `he_RunQueuedActions` | C source | RELOC | GOLDTL `0x00546d90` | [`he_RunQueuedActions.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunQueuedActions.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- GOLD (0x00570fc0) accepts on d2_DialogButtonAction == 0, GoldTL and GoldDETL on 2 (DEATH_PACT_ACCEPT in the source). The model uses the GoldTL value.
- he_StartDeathPactPrompt is defined in he_AcceptDeathPactPayment.
- The creating request (he_RunDeathPact, 0x005791ca) sets flags to 9. Bit 8 puts the record into he_ActiveActions and excludes it from he_RunDueActions ((flags & 0x18) == 0 test), so +0x52 acts only as the answer deadline.
