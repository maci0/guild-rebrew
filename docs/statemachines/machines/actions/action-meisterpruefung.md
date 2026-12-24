# Grave plot lease renewal, kind 0x92 (he_RunMeisterpruefung)

Generated from [`data/actions/action-meisterpruefung.json`](../../data/actions/action-meisterpruefung.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

The lease of a grave plot is ending and its holder is asked whether to renew it. Action kind 0x92, registered with the Friedhof (graveyard) handlers. The code calls it Meisterpruefung (master craftsman exam), but it has nothing to do with that exam; only the popup Berufe\Messagebox_Meisterpruefung is shared. The popup shows text 0x411c and waits for a button or for the deadline at +0x52. Button 2 renews the lease through gv_SendExtendProductionTime. Button 1 or the deadline gives the plot back: gv_SendSetGraveOwner with no owner. The round update in graveyard-plot-round-update creates the request.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-meisterpruefung)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 11 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Grave plot lease renewal, kind 0x92 (he_RunMeisterpruefung)](../../svg/actions/action-meisterpruefung.svg)

```mermaid
stateDiagram-v2
    state "0 Open popup" as s0
    state "1 Wait for answer" as s1
    state "-2 Cancelled" as s2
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
| 0 Open popup | `0` | initial | The lease of a grave plot is up for renewal and its holder has not been asked yet. he_StartMeisterpruefung sets this state and the deadline: now + 6 hours, or the next day at 12 when the hour word is 0x17 or more. |  |
| 1 Wait for answer | `1` | normal | The popup is on screen and the action waits for the player to press a button. The offer also ends by itself at the deadline. |  |
| -2 Cancelled | `-2` | normal | Only -2 is tested. State -1 matches no branch and the function does nothing. |  |
| Freed |  | final | The grave lease offer was accepted, declined, lapsed or was dropped. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Open popup | tick | `!popup_ok` | Freed | The player cannot be asked about the grave lease, so the offer is dropped and the lease is neither renewed nor ended here. No popup slot is available. |  | `d2_CreateActionPopupSlot` `he_FreeAction` | `he_RunMeisterpruefung.c:73` |
| 1 | 0 Open popup | tick | `popup_ok` | 1 Wait for answer | Popup filled with text 0x411c and f_b8, sound _NACHRICHTEN_FRIEDHOF_07. |  | `d2_CreateActionPopupSlot` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `d3snd_QueueSound` | `he_RunMeisterpruefung.c:81` |
| 2 | 1 Wait for answer | tick | `deadline_passed` | Freed | The player did not answer in time. The lease ends: he_RemoveAction0x92Favor takes the owner off the grave plot and the graveyard owner is told. | `result = 2` | `he_RemoveAction0x92Favor` `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefung.c:42` |
| 3 | 1 Wait for answer | tick | `!slot_alive` | 0 Open popup | The grave lease popup disappeared without an answer, so the player is asked again. The slot pointer at +0x74 is 0 and the popup is reopened. |  |  | `he_RunMeisterpruefung.c:45` |
| 4 | 1 Wait for answer | tick | `!prompt_active \|\| button == -1` | 1 Wait for answer | Not the active prompt or no button yet. |  |  | `he_RunMeisterpruefung.c:48` |
| 5 | 1 Wait for answer | tick | `button == 2` | Freed | The player renews the lease: he_ApplyAction0x92Favor extends the time of the grave plot, and the graveyard owner, if he is another human player, is told his share of the payment. | `result = 1` | `he_ApplyAction0x92Favor` `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefung.c:55` |
| 6 | 1 Wait for answer | tick | `button == 1` | Freed | The player does not renew. The lease ends: he_RemoveAction0x92Favor takes the owner off the grave plot. | `result = 2` | `he_RemoveAction0x92Favor` `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefung.c:64` |
| 7 | 1 Wait for answer | tick |  | 1 Wait for answer | Any other button value is ignored. |  |  | `he_RunMeisterpruefung.c:60` |
| 8 | -2 Cancelled | tick |  | Freed | The grave lease offer was called off, so it disappears from the screen and has no effect. The popup is closed if one exists and the record is freed. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunMeisterpruefung.c:32` |
| 9 | 0 Open popup | cancel |  | -2 Cancelled | The grave lease offer is called off before the player sees it. Code outside this function writes -2; the scheduler does so when the acting house is gone. |  |  | `he_RunMeisterpruefung.c:32` |
| 10 | 1 Wait for answer | cancel |  | -2 Cancelled | The grave lease offer is called off while the player is still deciding. Code outside this function writes -2; the scheduler does so when the acting house is gone. |  |  | `he_RunMeisterpruefung.c:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunMeisterpruefung(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `popup_ok` | input | bool | 1 |  | d2_CreateActionPopupSlot left a popup slot at +0x74. |
| `slot_alive` | input | bool | 1 |  | The popup slot pointer at +0x74 is still nonzero in the wait state. |
| `prompt_active` | input | bool | 0 |  | he_ActivePromptActorId equals the popup's id (slot + 8). |
| `button` | input | int | -1 | 0 = 0, 1 = 1 (decline / close), 2 = 2 (accept), -1 = none | d2_DialogButtonAction: -1 nothing pressed. 2 renews the lease, 1 gives the plot back. |
| `deadline_passed` | input | bool | 0 |  | gm_CompareGameTime(gm_GameTime, action+0x52) > 0. |
| `result` | output | int | 0 | 0 = none, 1 = renewed (he_ApplyAction0x92Favor), 2 = ended (he_RemoveAction0x92Favor) | What happened to the lease before the record was freed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunMeisterpruefung` | C source | RELOC | GOLDTL `0x0057b1f0` | [`he_RunMeisterpruefung.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunMeisterpruefung.c) |
| `he_StartMeisterpruefung` | C source | RELOC | GOLDTL `0x0057b000` | [`he_StartMeisterpruefung.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartMeisterpruefung.c) |

## Notes

- Nothing in this function writes -2; the cancel event stands for an outside writer.
- State -1 is not handled: the action would stay allocated and idle.
- Addresses: GOLD 0x00572ce0, GOLDDE 0x00572a50, GOLDTL 0x0057b1f0 and GOLDDETL 0x00561050.
