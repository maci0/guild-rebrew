# Soeldner (mercenary) amount prompt

Generated from [`data/ui/ui-d2-soeldner-amount-prompt.json`](../../data/ui/ui-d2-soeldner-amount-prompt.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal prompt with a value control for the amount spent on mercenaries. Accept shows a message box and returns the control value, cancel, key code 1 or right click return 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-soeldner-amount-prompt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 7 |  |

Not yet reviewed by a second reader.

![Soeldner (mercenary) amount prompt](../../svg/ui/ui-d2-soeldner-amount-prompt.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Stock check" as s1
    state "Prompt open" as s2
    state "Returned" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [!stock_ok]
    s1 --> s2
    s2 --> s2: accept
    s2 --> s2: cancel
    s2 --> s2: right-click
    s2 --> s3: [close_requested]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Stock check |  | choice | Hiring Soeldner (mercenaries) needs at least 0x140 (320) money. The game checks the player's funds before asking for an amount. |  |
| Prompt open |  | normal | The player sees a value control to choose how much to spend on mercenaries, with accept and cancel buttons. |  |
| Returned |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Stock check | The player asks to hire mercenaries from the worker roster book. |  |  | `d2_PromptSoeldnerAmountDialog.c:61` |
| 1 | Stock check | automatic | `!stock_ok` | Returned | The player cannot afford even the smallest mercenary payment, so no prompt appears and 0 is returned. | `ret = 0` |  | `d2_PromptSoeldnerAmountDialog.c:61` |
| 2 | Stock check | automatic |  | Prompt open | The player can pay. The prompt appears with the control limited by the player's funds, capped at 0x12c0 (4800). |  | `d2_LoadForm` `d2_GetWindowListItem` `gm_AccumulateTyped2` | `d2_PromptSoeldnerAmountDialog.c:64` |
| 3 | Prompt open | accept |  | Prompt open | The player accepts. A message box confirms the hiring and the chosen amount is returned to the roster book. | `ret = amount`<br>`close_requested = 1` | `d2_ShowModalMessageBox` `d2_GetControlValue` | `d2_PromptSoeldnerAmountDialog.c:81` |
| 4 | Prompt open | cancel |  | Prompt open | The player presses cancel or Escape. Nothing is spent and 0 is returned. | `ret = 0`<br>`close_requested = 1` |  | `d2_PromptSoeldnerAmountDialog.c:75` |
| 5 | Prompt open | right-click |  | Prompt open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_PromptSoeldnerAmountDialog.c:85` |
| 6 | Prompt open | automatic | `close_requested` | Returned | The frame loop sees the close request. The dialog is removed from the screen and control returns to the caller. |  | `d2_DestroyForm` | `d2_PromptSoeldnerAmountDialog.c:88` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_PromptSoeldnerAmountDialog() | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `accept` | Button action 2 | d2_DialogButtonAction equals SOELDNER_ACCEPT, 2 in GOLDTL and 0 in GOLD. |
| `cancel` | Button action 1 or key scancode 1 | d2_DialogButtonAction is 1 or io_LastKeyScancode is 1 (Escape). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `stock_ok` | input | bool | 1 |  | gm_CheckEntityStock(player, 0x140, town) returned nonzero. |
| `amount` | input | int | 0 | 0..150 | d2_GetControlValue of the amount control. d2_SetElementValue(ctl, 0xa, v / 32, 0xa) sets it up with v = min(gm_AccumulateTyped2(player), 0x12c0). |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `ret` | output | int | 0 |  | Return value: the amount the player agreed to spend on mercenaries, or 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_PromptSoeldnerAmountDialog` | C source | RELOC | GOLDTL `0x005b5750` | [`d2_PromptSoeldnerAmountDialog.c`](../../../../src/Develop/Units/d2.v1/d2_PromptSoeldnerAmountDialog.c) |

## Notes

- A right click after an accept in the same frame keeps the accepted value: line 85 only sets the close flag.
- GOLD is at 0x005aa0d0 and compares the button action with 0 instead of 2 (lines 39 and 46).
