# Stadt statistik dialog

Generated from [`data/ui/ui-d2-stadt-statistik-dialog.json`](../../data/ui/ui-d2-stadt-statistik-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal city statistics panel with five history chart series. The persistent word d2_CityStatsSeriesMask holds one bit per series. Any button action rebuilds the mask from the five check boxes and redraws the charts. A right click closes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-stadt-statistik-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 3 (Component) | 5 | 7 | `d2_CityStatsSeriesMask` |

Reviewed: a second reader compared every transition with the code.

![Stadt statistik dialog](../../svg/ui/ui-d2-stadt-statistik-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Tutorial gate" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "Blocked by tutorial" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!tutorial_allows]
    s1 --> s2
    s2 --> s2: toggle-series
    s2 --> s2: right-click
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen; the game runs normally. |  |
| Tutorial gate |  | choice | The tutorial may forbid the statistics panel at this point. A zero mask is replaced by 1 before the gate. |  |
| Dialog loop |  | normal | The player reads the town's figures and switches chart lines on and off. Form panel\statistik_stadt, frame mask 0x657c7. Part 2 shows population and four summary values from gm_GetCityStatsSummary, part 3 the charts, part 4 five check boxes (texts 0x1f25..0x1f29) with a color bar each. |  |
| Closed |  | final | The statistics panel is gone; the chosen chart lines are remembered for next time. d2_DestroyForm and d2_DispatchTutorialInput(0xc, 0, 1, 0). |  |
| Blocked by tutorial |  | final | The tutorial does not allow the panel yet, so nothing opens. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Tutorial gate | The panel is requested; if no chart line is remembered the first one is switched on. | `mask = mask == 0 ? 1 : mask`<br>`close_requested = 0` |  | `0x005d42e6` |
| 1 | Tutorial gate | automatic | `!tutorial_allows` | Blocked by tutorial | The tutorial blocks the statistics panel. |  | `d2_TutorialAllowsFlag` | `0x005d434e` |
| 2 | Tutorial gate | automatic |  | Dialog loop | The panel opens with the town summary, the history charts and five check boxes. | `charts_drawn = mask` | `d2_DispatchTutorialInput` `d2_LoadForm` `d2_SetOverlayAnimation` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `gm_GetCityStatsSummary` `d2_DrawCityHistoryCharts` `d2_AddElementToWindow` `d2_ShowTxt` `d2_SetElementValue` `d2_DrawLine` | `0x005d44d5` |
| 3 | Dialog loop | toggle-series |  | Dialog loop | The player switches one chart line on or off and the charts are drawn again. The low word is cleared and rebuilt as the OR of 1 << i for every checked box i in 0..4 (0x005d4618), then the charts are redrawn (0x005d466c). | `mask = mask ^ (1 << row)`<br>`charts_drawn = mask` | `d2_GetControlValue` `d2_SetForm` `d2_DrawCityHistoryCharts` | `0x005d4600` |
| 4 | Dialog loop | right-click |  | Dialog loop | The player backs out with the right mouse button. Nothing is sent to the game. | `close_requested = 1` |  | `0x005d467b` |
| 5 | Dialog loop | frame | `close_requested` | Closed | The panel closes and the tutorial is told so. |  | `d2_DestroyForm` `d2_DispatchTutorialInput` | `0x005d46a6` |
| 6 | Dialog loop | frame |  | Dialog loop | Nothing was decided this frame; the dialog stays on screen. |  |  | `0x005d4691` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunStadtStatistikDialog() | The player presses the city statistics button of the HUD. |
| `toggle-series` | Check box of series row clicked | d2_DialogButtonAction is not -1. The code reads all five boxes with d2_GetControlValue. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's general way to back out of a dialog. |
| `frame` | main_RunFrameLoop returns | One pass of the game's frame loop while the dialog is open. The loop reports 0 once a close was requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tutorial_allows` | input | bool | 1 |  | d2_TutorialAllowsFlag(0x10) is nonzero. |
| `row` | input | int | 0 | 0..4 | Check box row that the player toggles. |
| `mask` | internal | int | 0 | 0..31 | Low word of d2_CityStatsSeriesMask (0x775340). Survives the dialog. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `charts_drawn` | output | int | 0 |  | Mask passed to the last d2_DrawCityHistoryCharts call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunStadtStatistikDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005d42e0` | [`d2_RunStadtStatistikDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunStadtStatistikDialog.c) |

## Notes

- All three editions are SIZE_MISMATCH. The GOLDTL listing of 0x005d42e0 was read in full; its control flow agrees with the C body.
- A mask of 0 is allowed while the dialog is open (all boxes off). It is only replaced by 1 at the next call.
- The loop never resets d2_DialogButtonAction itself, so the rebuild and redraw repeat every frame while the frame loop keeps the value. The toggle event models one user click.
- Editions: GOLDDETL 0x005b5b40 has the same instruction sequence as GOLDTL apart from absolute addresses. GOLD 0x005c8050 has the same calls and branches; it uses control record size 0x2ec (checkbox flags at +0x4c and +0x48 instead of +0x5c and +0x58) and a summary buffer 8 bytes lower on the stack. Text 0x1f22 uses the same summary float (index 3) in all editions.
