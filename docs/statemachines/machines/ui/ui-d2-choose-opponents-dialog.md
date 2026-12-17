# New game: opponent starting bonus

Generated from [`data/ui/ui-d2-choose-opponents-dialog.json`](../../data/ui/ui-d2-choose-opponents-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [New game: choose city](ui-d2-choose-city-dialog.md)

Shows one five step gauge per opponent slot, preset from cm_StartingBonusChoices. Any close writes the gauge values back.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-opponents-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![New game: opponent starting bonus](../../svg/ui/ui-d2-choose-opponents-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Gauges shown" as s1
    state "Values stored" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-ok
    s1 --> s2: key-esc
    s1 --> s2: right-click
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Gauges shown |  | normal | Header text 0x42c5. Gauge labels are g_14b5e38 plus the letters A, B, C and so on. |  |
| Values stored |  | final | The gauge positions are kept as the opponents' starting bonus. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Gauges shown | The game calls the function, which starts this dialog. |  | `d2_LoadForm` `d2_AddWindowValueGauge` `d2_SetElementValue` `d2_SetValueGaugeStepLabels` | `d2_RunChooseOpponentsDialog.c:73` |
| 1 | Gauges shown | click-ok |  | Values stored | The player confirms the opponent settings. | `stored = n` | `d2_GetControlValue` `d2_DestroyForm` | `d2_RunChooseOpponentsDialog.c:94` |
| 2 | Gauges shown | key-esc |  | Values stored | The player presses Esc to leave the dialog. | `stored = n` | `d2_GetControlValue` `d2_DestroyForm` | `d2_RunChooseOpponentsDialog.c:93` |
| 3 | Gauges shown | right-click |  | Values stored | The player right clicks, which dismisses the dialog. | `stored = n` | `d2_GetControlValue` `d2_DestroyForm` | `d2_RunChooseOpponentsDialog.c:93` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChooseOpponentsDialog(n) | The game calls this function. |
| `click-ok` | OK list item (text 0x7d) | The player presses the OK entry. |
| `key-esc` | Esc (scancode 1) | The player presses Esc. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `n` | input | int | 3 | 0..16 | Argument: number of opponent gauges. |
| `stored` | output | int | 0 |  | Entries of cm_StartingBonusChoices written on exit. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChooseOpponentsDialog` | C source | RELOC | GOLDTL `0x0053eb60` | [`d2_RunChooseOpponentsDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunChooseOpponentsDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- There is no cancel path: every exit stores the values (lines 98 to 100).
- GOLD has status SIZE_MISMATCH and uses accept action 0; this machine follows the GoldTL and GoldDETL body (RELOC).
