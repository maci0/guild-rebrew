# Neue Vorkommen suchen (new deposit found) message

Generated from [`data/actions/action-neue-vorkommen-suchen.json`](../../data/actions/action-neue-vorkommen-suchen.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 0xa. Shows the popup Misc\EventMessagebox with a placeholder text ("HE_NEUE_VORKOMMEN_SUCHEN_MSG: Ich bin ein Bug !!! %s gefunden!!"), passing the integer (+0xac) * 2 + 0x9a8 for %s, and waits for the dismiss button.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-neue-vorkommen-suchen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 6 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Neue Vorkommen suchen (new deposit found) message](../../svg/actions/action-neue-vorkommen-suchen.svg)

```mermaid
stateDiagram-v2
    state "0 Open popup" as s0
    state "1 Wait for dismiss" as s1
    state "-1 / -2 Cancelled" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s1: tick
    s1 --> s3: tick [prompt_active && button == 2]
    s1 --> s1: tick
    s2 --> s3: tick
    s0 --> s2: cancel
    s1 --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Open popup | `0` | initial | A new resource deposit was found and the message for the player is about to be shown. |  |
| 1 Wait for dismiss | `1` | normal | The popup is on screen and the action waits for the player to press a button. |  |
| -1 / -2 Cancelled | `-1` | normal | The action has ended or was called off. It has no further effect on the game and the next tick releases its record. |  |
| Freed |  | final | The message about the new deposit was dismissed or dropped. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Open popup | tick |  | 1 Wait for dismiss | The player is shown the message that a deposit of the named resource was found. |  | `d2_CreateActionPopupSlot` `d2_SetForm` `io_AppendText` | `he_RunNeueVorkommenSuchen.c:26` |
| 1 | 1 Wait for dismiss | tick | `prompt_active && button == 2` | Freed | The player pressed button 2, so the popup closes and the record is released in the same tick, by the same code as the cancel case. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunNeueVorkommenSuchen.c:37` |
| 2 | 1 Wait for dismiss | tick |  | 1 Wait for dismiss | The player has not dismissed the message yet, so it stays open. |  |  | `he_RunNeueVorkommenSuchen.c:29` |
| 3 | -1 / -2 Cancelled | tick |  | Freed | The ended action is cleaned up: an open popup is closed and the record is released. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunNeueVorkommenSuchen.c:34` |
| 4 | 0 Open popup | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunNeueVorkommenSuchen.c:34` |
| 5 | 1 Wait for dismiss | cancel |  | -1 / -2 Cancelled | Code outside this function calls the action off by writing an end value into its state. Which code does that was not traced for this action. |  |  | `he_RunNeueVorkommenSuchen.c:34` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunNeueVorkommenSuchen(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `prompt_active` | input | bool | 0 |  | he_ActivePromptActorId equals the popup's id (slot + 8). |
| `button` | input | int | -1 | 0 = 0, 1 = 1 (decline / close), 2 = 2 (accept), -1 = none | d2_DialogButtonAction: -1 nothing pressed. 2 dismisses the popup. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunNeueVorkommenSuchen` | C source | RELOC | GOLDTL `0x00572da0` | [`he_RunNeueVorkommenSuchen.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunNeueVorkommenSuchen.c) |
| `he_StartVorkommenGefundenMsg` | C source | EXACT | GOLDTL `0x00572d90` | [`he_StartVorkommenGefundenMsg.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartVorkommenGefundenMsg.c) |

## Notes

- GOLD compares the button with 0 instead of 2; GOLD 0x0056a9b0 is 156 bytes, GOLDTL and GOLDDETL 160.
- State 0 does not check the popup slot before it reads +0x74.
- The registered start handler he_StartVorkommenGefundenMsg is an empty function (1 byte).
- Nothing in this function writes -1 or -2; the cancel event stands for an outside writer.
