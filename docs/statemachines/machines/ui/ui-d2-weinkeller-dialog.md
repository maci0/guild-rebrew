# Weinkeller (wine cellar) money dialog

Generated from [`data/ui/ui-d2-weinkeller-dialog.json`](../../data/ui/ui-d2-weinkeller-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Slider dialog that moves money between the local player and the selected building. Button 2 compares the slider amount with the current building stock and requests a transfer in the needed direction.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-weinkeller-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 2 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Weinkeller (wine cellar) money dialog](../../svg/ui/ui-d2-weinkeller-dialog.svg)

```mermaid
stateDiagram-v2
    state "Form open with slider" as s0
    state "Form destroyed" as s1
    [*] --> s0
    s0 --> s1: rmb
    s0 --> s1: btn1
    s0 --> s1: btn2 [stock ＜ slider]
    s0 --> s1: btn2
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Form open with slider |  | initial | Slider range 0 to stock plus player money, start value stock. Loop flags 0x677c7. |  |
| Form destroyed |  | final | The money dialog of the Weinkeller (wine cellar) is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Form open with slider | rmb |  | Form destroyed | The player right clicks to back out. The dialog closes and nothing is sent or changed. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunWeinkellerDialog.c:71` |
| 1 | Form open with slider | btn1 |  | Form destroyed | The player declines. The dialog closes without doing anything. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunWeinkellerDialog.c:71` |
| 2 | Form open with slider | btn2 | `stock < slider` | Form destroyed | The player raised the amount above what is stored, so the difference is paid in from the player's money. | `deposit = slider - stock` | `cm_RequestMoveCredits` `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunWeinkellerDialog.c:76` |
| 3 | Form open with slider | btn2 |  | Form destroyed | Also taken when the slider equals the stock; the request then carries amount 0. | `withdraw = stock - slider` | `cm_RequestMoveCredits` `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunWeinkellerDialog.c:85` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `btn1` | Button action 1 (cancel) | The player presses the cancel button (dialog button action 1). |
| `btn2` | Button action 2 (accept) | The player presses the confirm button (dialog button action 2). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `stock` | input | int | 100 | 0..100000 | gm_SumContainerCredits of the selected building. |
| `slider` | input | int | 100 | 0..100000 | Slider value converted back with gm_ConvertUnitsToAmount. |
| `deposit` | output | int | 0 |  | Amount moved from the player to the building. |
| `withdraw` | output | int | 0 |  | Amount moved from the building to the player. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunWeinkellerDialog` | C source | RELOC | GOLDTL `0x005a3e10` | [`d2_RunWeinkellerDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunWeinkellerDialog.c) |
