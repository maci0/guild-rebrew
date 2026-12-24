# Zunft Preismanipulation (guild price manipulation) dialog

Generated from [`data/ui/ui-d2-zunft-preismanipulation-dialog.json`](../../data/ui/ui-d2-zunft-preismanipulation-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Shows seven goods icons, one selected, and three buttons: raise the price, lower the price, cancel. Raise and lower call gm_ExecZunftPreismanipulation with kind 3, the selected index plus 1 and direction 1 or -1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-zunft-preismanipulation-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Zunft Preismanipulation (guild price manipulation) dialog](../../svg/ui/ui-d2-zunft-preismanipulation-dialog.svg)

```mermaid
stateDiagram-v2
    state "Eligibility check" as s0
    state "Message box∶ check returned -1" as s1
    state "d2_CheckActionBlocker(player, 3) shown" as s2
    state "Returned without a form" as s3
    state "Form open" as s4
    state "Form destroyed" as s5
    [*] --> s0
    s0 --> s1: call [check == -1]
    s1 --> s3: ok
    s0 --> s2: call [check != 1]
    s0 --> s4: call
    s4 --> s5: rmb
    s4 --> s5: btn-cancel
    s4 --> s5: btn-up
    s4 --> s5: btn-down
    s4 --> s4: icon [clicked != cur]
    s2 --> [*]
    s3 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Eligibility check |  | initial | A guild member wants to manipulate the price of a good. |  |
| Message box: check returned -1 |  | normal | The player is told that the price manipulation is not available. |  |
| d2_CheckActionBlocker(player, 3) shown |  | final | Any check result other than 1 and -1. |  |
| Returned without a form |  | final | The manipulation is not possible and no dialog is shown. |  |
| Form open |  | normal | Text 0x1643, description 0x1644 with goods text 0x1649 + cur. Loop flags 0x677c7. |  |
| Form destroyed |  | final | The Zunft (guild) dialog for Preismanipulation (price manipulation) is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Eligibility check | call | `check == -1` | Message box: check returned -1 | The guild rule check reports a hard refusal. |  | `d2_ShowModalMessageBox` | `d2_RunZunftPreismanipulationDialog.c:75` |
| 1 | Message box: check returned -1 | ok |  | Returned without a form | The player closes the notice. |  |  | `d2_RunZunftPreismanipulationDialog.c:77` |
| 2 | Eligibility check | call | `check != 1` | d2_CheckActionBlocker(player, 3) shown | The check returned 0 (rank byte +0x169 outside 0x1e to 0x21) or -2 (fewer than 3 points in +0x194). d2_CheckActionBlocker shows the not enough points notice 0x74 only when +0x194 is below 3, so for result 0 with enough points the call returns with nothing shown. |  | `d2_CheckActionBlocker` | `d2_RunZunftPreismanipulationDialog.c:79` |
| 3 | Eligibility check | call |  | Form open | The player may manipulate a price and sees the seven goods. | `cur = 0` | `d2_LoadForm` `d2_AddElementToWindow` `d2_CreateButtonRow` | `d2_RunZunftPreismanipulationDialog.c:82` |
| 4 | Form open | rmb |  | Form destroyed | The player right clicks to leave. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunZunftPreismanipulationDialog.c:112` |
| 5 | Form open | btn-cancel |  | Form destroyed | The player cancels, so no price is changed. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunZunftPreismanipulationDialog.c:117` |
| 6 | Form open | btn-up |  | Form destroyed | The player manipulates the price of the selected good in the positive direction. | `dir = 1`<br>`good = cur + 1` | `gm_ExecZunftPreismanipulation` `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunZunftPreismanipulationDialog.c:120` |
| 7 | Form open | btn-down |  | Form destroyed | The player manipulates the price of the selected good in the negative direction. | `dir = -1`<br>`good = cur + 1` | `gm_ExecZunftPreismanipulation` `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunZunftPreismanipulationDialog.c:128` |
| 8 | Form open | icon | `clicked != cur` | Form open | The player selects a different good and its description is shown. | `cur = clicked` | `io_AppendText` | `d2_RunZunftPreismanipulationDialog.c:138` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `btn-up` | Button 1 (direction 1) | The player presses the first button. |
| `btn-down` | Button 2 (direction -1) | The player presses the second button. |
| `btn-cancel` | Button 3 (cancel) | The player presses the third button. |
| `icon` | Icon clicked | The player clicks one of the seven goods icons. |
| `ok` | Message box dismissed | The player acknowledges the message box. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `check` | input | int | 1 | -1..1 | gm_CheckZunftPreismanipulation(player). |
| `cur` | internal | int | 0 | 0..6 | Selected icon 0 to 6. |
| `clicked` | input | int | 1 | 0..6 | Index of the icon being clicked. |
| `dir` | output | int | 0 |  | Direction passed: 1 or -1. |
| `good` | output | int | 0 |  | cur + 1 passed to the exec call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunZunftPreismanipulationDialog` | C source | RELOC | GOLDTL `0x005aa480` | [`d2_RunZunftPreismanipulationDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunZunftPreismanipulationDialog.c) |

## Notes

- The button texts are macros per edition (ZUNFT_BUTTON1..3); the labels raise and lower are inferred from the direction values 1 and -1, not from the texts.
- GOLD is 998 bytes, GOLDTL and GOLDDETL 982.
