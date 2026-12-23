# Player ranking dialog

Generated from [`data/ui/ui-d2-compare-dialog.json`](../../data/ui/ui-d2-compare-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Read-only ranking of the player houses with one gauge per house. Opens only when at least one house is ranked and the tutorial allows flag 4; a right click closes it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-compare-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 5 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Player ranking dialog](../../svg/ui/ui-d2-compare-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Anything to show?" as s1
    state "Returned without dialog" as s2
    state "Ranking shown" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [count == 0 || !tutorial_ok]
    s1 --> s3
    s3 --> s4: right-click
    s2 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Anything to show? |  | choice | Checks whether there is a ranking and whether the tutorial allows it. |  |
| Returned without dialog |  | final | Nothing was shown. |  |
| Ranking shown |  | normal | Header text 0x1f35. The small form is used for up to 6 houses. Gauge colour follows the coat of arms. |  |
| Closed |  | final | Tutorial input 10 is dispatched again with argument 1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Anything to show? | The game calls the function, which starts this dialog. |  | `gm_RankPlayers` | `d2_RunCompareDialog.c:73` |
| 1 | Anything to show? | automatic | `count == 0 \|\| !tutorial_ok` | Returned without dialog | No ranked houses or the tutorial blocks the view. |  |  | `d2_RunCompareDialog.c:74` |
| 2 | Anything to show? | automatic |  | Ranking shown | The ranking list is built and shown. |  | `d2_DispatchTutorialInput` `d2_LoadForm` `d2_AddElementToWindow` `d2_AddWindowValueGauge` | `d2_RunCompareDialog.c:80` |
| 3 | Ranking shown | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  | `d2_DestroyForm` `d2_DispatchTutorialInput` | `d2_RunCompareDialog.c:122` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunCompareDialog() | The game calls this function. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | input | int | 4 | 0..8 | Number of ranked players from gm_RankPlayers. |
| `tutorial_ok` | input | bool | 1 |  | d2_TutorialAllowsFlag(4). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunCompareDialog` | C source | RELOC | GOLD `0x005c8440` | [`d2_RunCompareDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunCompareDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Only the GOLD edition has this function (0x005c8440).
- Loop flags 0x657c7. Buttons are ignored; d2_DialogButtonAction is only reset to -1.
