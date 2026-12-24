# Soeldner (mercenary) amount prompt

Generated from [`data/ui/ui-d2-soeldner-amount-prompt.json`](../../data/ui/ui-d2-soeldner-amount-prompt.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal prompt with a value control used when hiring Soeldner (mercenaries). The player's store must hold at least 320 units of one goods type, otherwise a message box appears and 0 is returned. Accept shows a message box and returns the control value; cancel, key code 1 or right click return 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-soeldner-amount-prompt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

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
| Stock check |  | choice | Hiring Soeldner (mercenaries) needs at least 0x140 (320) units of the goods id passed as gm_ActiveTownIndex in the player's store list. d2_RunAblassDialog passes the same id with its price to gm_CheckEntityStock and to cm_RequestMoveCredits, so it is the stock the game pays prices from. |  |
| Prompt open |  | normal | The player sees a value control to choose how much to spend on mercenaries, with accept and cancel buttons. |  |
| Returned |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Stock check | The player asks to hire mercenaries from the Soeldnerbuch (d2_RunSoeldnerbuchDialog:165) or the Personalbuch (d2_ShowPersonalbuch:277). |  |  | `d2_PromptSoeldnerAmountDialog:11` |
| 1 | Stock check | automatic | `!stock_ok` | Returned | The store holds too little: gm_CheckEntityStock shows message 0x75 with the goods id in a message box, no prompt appears and 0 is returned. | `ret = 0` | `gm_CheckEntityStock` `gm_QueryEntitySum` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_PromptSoeldnerAmountDialog:11` |
| 2 | Stock check | automatic |  | Prompt open | The stock suffices. The prompt appears; the control's maximum is the stock of the town's goods type, capped at 0x12c0 (4800), divided by 32. |  | `gm_CheckEntityStock` `d2_LoadForm` `io_AppendText` `d2_GetWindowListItem` `gm_AccumulateTyped2` `d2_SetElementValue` `d2_CenterDialogWindows` `main_RunFrameLoop` | `d2_PromptSoeldnerAmountDialog:14` |
| 3 | Prompt open | accept |  | Prompt open | The player accepts. A message box confirms the hiring and the chosen amount is returned to the roster book. | `ret = amount`<br>`close_requested = 1` | `d2_ShowModalMessageBox` `d2_GetControlValue` | `d2_PromptSoeldnerAmountDialog:31` |
| 4 | Prompt open | cancel |  | Prompt open | The player presses cancel or Escape. Nothing is spent and 0 is returned. | `ret = 0`<br>`close_requested = 1` |  | `d2_PromptSoeldnerAmountDialog:25` |
| 5 | Prompt open | right-click |  | Prompt open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_PromptSoeldnerAmountDialog:35` |
| 6 | Prompt open | automatic | `close_requested` | Returned | The frame loop sees the close request. The dialog is removed from the screen and control returns to the caller. |  | `d2_DestroyForm` | `d2_PromptSoeldnerAmountDialog:38` |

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
| `stock_ok` | input | bool | 1 |  | gm_CheckEntityStock(player, 0x140, gm_ActiveTownIndex) returned nonzero: the player's store list (player +0x178) holds at least 0x140 (320) units of the goods id passed as gm_ActiveTownIndex (gm_QueryEntitySum). |
| `amount` | input | int | 0 | 10..150 | d2_GetControlValue of the amount control. d2_SetElementValue(ctl, 0xa, v / 32, 0xa) gives it the range 10 to v / 32 and the start value 10, with v = min(gm_AccumulateTyped2(player), 0x12c0); gm_AccumulateTyped2 sums the quantity of the active town's goods type in the player's store list. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `ret` | output | int | 0 |  | Return value: the control value the player accepted, or 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_PromptSoeldnerAmountDialog` | C source | RELOC | GOLDTL `0x005b5750` | [`d2_PromptSoeldnerAmountDialog.c`](../../../../src/Develop/Units/d2.v1/d2_PromptSoeldnerAmountDialog.c) |

## Notes

- A right click after an accept in the same frame keeps the accepted value: d2_PromptSoeldnerAmountDialog:35 only sets the close flag.
- GOLD is at 0x005aa0d0 and compares the button action with 0 instead of 2 (d2_PromptSoeldnerAmountDialog:24).
