# Bonus amount dialog

Generated from [`data/ui/ui-d2-bonus-amount-dialog.json`](../../data/ui/ui-d2-bonus-amount-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal message box with a slider that asks the local player for a bonus amount. Opens only when the player can pay 0x140, and returns the chosen slider value or 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-bonus-amount-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 5 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Bonus amount dialog](../../svg/ui/ui-d2-bonus-amount-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Stock check" as s1
    state "Slider shown" as s2
    state "Amount returned" as s3
    state "Returned 0" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s4: [!can_pay]
    s1 --> s2
    s2 --> s3: click-accept
    s2 --> s4: click-cancel
    s2 --> s4: key-esc
    s2 --> s4: right-click
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Stock check |  | choice | Decides whether the player can afford a bonus at all. |  |
| Slider shown |  | normal | Form misc\Messagebox with text 0x4141 and one slider list item. |  |
| Amount returned |  | final | Message box txt_TextEntries[0x4142] (style 4) is shown before the form is destroyed. |  |
| Returned 0 |  | final | No bonus is paid; the caller gets 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Stock check | The game calls the function, which starts this dialog. | `ret = 0` | `gm_CheckEntityStock` | `d2_RunBonusAmountDialog:10` |
| 1 | Stock check | automatic | `!can_pay` | Returned 0 | The player holds less than 0x140 of the town currency. gm_CheckEntityStock shows text 0x75 (not enough money) in a message box, no form is created and 0 is returned. |  |  | `d2_RunBonusAmountDialog:11` |
| 2 | Stock check | automatic |  | Slider shown | The player has enough money, so the slider box appears. |  | `d2_LoadForm` `d2_SetElementValue` `d2_CenterDialogWindows` `main_RunFrameLoop` | `d2_RunBonusAmountDialog:14` |
| 3 | Slider shown | click-accept |  | Amount returned | The player confirms the amount shown on the slider. | `ret = slider` | `d2_ShowModalMessageBox` `d2_GetControlValue` `d2_DestroyForm` | `d2_RunBonusAmountDialog:51` |
| 4 | Slider shown | click-cancel |  | Returned 0 | The player presses the cancel button. | `ret = 0` | `d2_DestroyForm` | `d2_RunBonusAmountDialog:40` |
| 5 | Slider shown | key-esc |  | Returned 0 | The player presses Esc (key byte at io_RightButtonReleased + 0x1070 equals scancode 1). The dialog closes and no bonus is paid. | `ret = 0` | `d2_DestroyForm` | `d2_RunBonusAmountDialog:43` |
| 6 | Slider shown | right-click |  | Returned 0 | The player right clicks, which dismisses the dialog. |  | `d2_DestroyForm` | `d2_RunBonusAmountDialog:55` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunBonusAmountDialog() | The game calls this function. |
| `click-accept` | Accept button (action 2) | d2_DialogButtonAction is -1 when idle, 2 for the accept button (0 in the GOLD build) and 1 for the cancel button. |
| `click-cancel` | Cancel button (action 1) | The player presses the cancel button. d2_DialogButtonAction is 1. |
| `key-esc` | Esc (scancode 1) | The player presses Esc. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock(local player, 0x140, town) result. |
| `slider` | input | int | 10 | 10..150 | Value of the slider control. It starts at 10, its lowest value is 10 and its range ends at min(gm_AccumulateTyped2, 0x12c0) / 32. |
| `ret` | output | int | 0 |  | Return value: the bonus amount. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBonusAmountDialog` | C source | RELOC | GOLDTL `0x005b8760` | [`d2_gauge_controls.c`](../../../../src/Develop/Units/d2.v1/d2_gauge_controls.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- GOLD tests the accept action against 0 instead of 2 (d2_RunBonusAmountDialog:34).
- If the first main_RunFrameLoop call returns 0 the form is destroyed at once and 0 is returned (d2_RunBonusAmountDialog:25).
