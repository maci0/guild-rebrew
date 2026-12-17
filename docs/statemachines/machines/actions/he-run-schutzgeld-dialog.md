# Schutzgeld (protection money) answer dialog

Generated from [`data/actions/he-run-schutzgeld-dialog.json`](../../data/actions/he-run-schutzgeld-dialog.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 99, the message box that asks a human building owner to pay or refuse a Schutzgeld (protection money) demand. State 0 opens the popup and sets a three hour deadline, state 1 waits for the button and writes the answer into the demanding Schutzgeld action (kind 98). Kind 0x63 is HE_SCHUTZGELD_MSG (protection money message) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-schutzgeld-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 11 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Schutzgeld (protection money) answer dialog](../../svg/actions/he-run-schutzgeld-dialog.svg)

```mermaid
stateDiagram-v2
    state "0 Open popup" as s0
    state "1 Wait for answer" as s1
    state "-1/-2 Cancel requested" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s2: cancel
    s2 --> s3: step
    s0 --> s3: step [!demand_ok]
    s0 --> s3: step [!popup_ok]
    s0 --> s1: step
    s1 --> s3: step [!demand_ok]
    s1 --> s3: step [deadline_passed]
    s1 --> s1: step [!prompt_active || button == -1]
    s1 --> s3: step [button == 2]
    s1 --> s3: step [button == 1]
    s1 --> s3: step
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Open popup | `0` | initial | A collector demands protection money from a human owner; the message box has not been shown yet. The start handler he_StartSchutzgeldDialog only sets the due time two minutes ahead. |  |
| 1 Wait for answer | `1` | normal | The owner sees the demand and can pay or refuse. Popup Berufe\Messagebox_SCHUTZGELD is open. The deadline is three hours after opening. |  |
| -1/-2 Cancel requested | `-1, -2` | normal | A cancel or abort request is stored in action_state and is handled on the next call. Handled at the top of the next call: close the popup if one is open, free the record. |  |
| Freed |  | final | The action is over: he_FreeAction released the record and its slot can be reused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | cancel |  | -1/-2 Cancel requested | Someone outside the handler asks the action to stop: the game cancels it (-1) or the entity's actions are cleared (-2). |  |  | `he_RunSchutzgeldDialog.c:49` |
| 1 | -1/-2 Cancel requested | step |  | Freed | The demand was withdrawn while the owner had not answered: the message box disappears and the dialog action ends. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunSchutzgeldDialog.c:49` |
| 2 | 0 Open popup | step | `!demand_ok` | Freed | The demanding action or its building is gone. |  | `he_FreeAction` | `he_RunSchutzgeldDialog.c:49` |
| 3 | 0 Open popup | step | `!popup_ok` | Freed | No popup slot could be created. |  | `d2_CreateActionPopupSlot` `he_FreeAction` | `he_RunSchutzgeldDialog.c:113` |
| 4 | 0 Open popup | step |  | 1 Wait for answer | Text 0x1a8c names the collector's house, the amount (f_b4 of the demand) and the building. Sound _NACHRICHTEN_HS_34. |  | `d2_CreateActionPopupSlot` `d2_SetForm` `io_AppendText` `gm_AddTime` `d3snd_QueueSound` | `he_RunSchutzgeldDialog.c:130` |
| 5 | 1 Wait for answer | step | `!demand_ok` | Freed | The collector's demand or the building vanished while the player was reading: the message box is closed without an answer. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunSchutzgeldDialog.c:49` |
| 6 | 1 Wait for answer | step | `deadline_passed` | Freed | No answer within three hours. Nothing is written to the demand. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunSchutzgeldDialog.c:68` |
| 7 | 1 Wait for answer | step | `!prompt_active \|\| button == -1` | 1 Wait for answer | The owner has not answered the demand yet, or another popup has the input. |  |  | `he_RunSchutzgeldDialog.c:73` |
| 8 | 1 Wait for answer | step | `button == 2` | Freed | The owner pays and the building is protected. The demand gets f_b8 = 1 and state 3, the protection bit 0x100 is set and the amount goes from the building owner to the collector's house. If the demand has a home building (f_bc, where the collector returns) its round activity value grows by the amount. | `answer = 1`<br>`demand_state_sent = 3` | `cm_SendSetHE` `cm_RequestChangeBits` `cm_RequestTransferCurrencyNoKill` `d2_CloseActionPopup` `he_FreeAction` | `he_RunSchutzgeldDialog.c:84` |
| 9 | 1 Wait for answer | step | `button == 1` | Freed | The owner refuses to pay and no money moves. The demand gets f_b8 = 0 and state 3. | `answer = 0`<br>`demand_state_sent = 3` | `cm_SendSetHE` `d2_CloseActionPopup` `he_FreeAction` | `he_RunSchutzgeldDialog.c:101` |
| 10 | 1 Wait for answer | step |  | Freed | Any other button value closes the popup without an answer. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunSchutzgeldDialog.c:107` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_RunSchutzgeldDialog() | One call of the run handler for this action record. |
| `cancel` | action_state = -1 or -2 | A cancel (-1) or abort (-2) request is written to action_state from outside, for example by cm_SendSetHE(-1) or by the code that clears an entity's actions. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `demand_ok` | input | bool | 1 |  | The demanding action (he_StartHandlungSearch on f_ac) and its target building (f_b0 of that action) both still exist. |
| `popup_ok` | input | bool | 1 |  | d2_CreateActionPopupSlot filled the slot pointer at +0x74. |
| `deadline_passed` | input | bool | 0 |  | gm_CompareGameTime(now, due at +0x52) > 0. |
| `prompt_active` | input | bool | 0 |  | he_ActivePromptActorId equals the id of this popup. |
| `button` | input | int | -1 | 1 = refuse, 2 = pay, -1 = none yet | d2_DialogButtonAction. |
| `answer` | output | int | -1 | 0 = refused, 1 = paid, -1 = no answer written | f_b8 written to the demanding action. |
| `demand_state_sent` | output | int | 0 |  | State sent to the demanding action with cm_SendSetHE. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunSchutzgeldDialog` | C source | RELOC | GOLDTL `0x00553110` | [`he_RunSchutzgeldDialog.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunSchutzgeldDialog.c) |
| `he_StartSchutzgeldDialog` | C source | RELOC | GOLDTL `0x005530d0` | [`he_StartSchutzgeldDialog.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartSchutzgeldDialog.c) |

## Notes

- The cancel and missing-demand path at line 49 calls he_FreeAction and then falls into the switch without a return. With state -1 or -2 the switch default returns. With a missing demand and state 0 or 1 the code would continue on the freed record; the machine models the free only.
- Line 85 and 102 write action_state = 3 on the dialog record itself just before it is freed. The value has no handler.
- In single player (nt_ClientSocket == -1) the due time copied to the demand is the current game time with word +4 set to 6 and the dword at +6 cleared.
- The demanding action is modeled in action-schutzgeld and action-schutzgeld-answer.
- GOLD has this function at 0x0054b0b0, inside the native ledger row 0x0054aa00. It pays when d2_DialogButtonAction is 0 (test at 0x0054b1c3) where GOLDTL pays on 2; the rest of the code matches. The popup buttons are %ia (accept) and %in (decline) text buttons built by d2_RenderMarkupText, which sets flag 0x10 on the %in button. d2_HitTestGui (RELOC in all three editions) returns for such a button (flags & 0x10) >> 4 in GOLD, so 0 for accept and 1 for decline, and 1 for decline or 2 otherwise in GOLDTL and GOLDDETL; d2_ProcessMouseInput copies that into d2_DialogButtonAction (GOLD 0x0047858f). So the GOLD popup does give its accept button the id 0. The texts are 0x1a8b and 0x1a8c.
