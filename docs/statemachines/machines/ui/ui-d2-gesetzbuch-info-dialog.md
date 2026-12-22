# Gesetzbuch law info box

Generated from [`data/ui/ui-d2-gesetzbuch-info-dialog.json`](../../data/ui/ui-d2-gesetzbuch-info-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Gesetzbuch (law book) dialog](ui-d2-gesetzbuch-dialog.md)

Info box for one law: heading and current value (text id + 1) and explanation (text id + 2). It only waits for a right click.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-gesetzbuch-info-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Gesetzbuch law info box](../../svg/ui/ui-d2-gesetzbuch-info-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Info shown" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: right-click
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Info shown |  | normal | Form Gesetze\Gesetzbuch_Info with the two texts. |  |
| Closed |  | final | The form is destroyed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Info shown | A law line was clicked in the law book. |  | `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` | `d2_RunGesetzbuchInfoDialog.c:20` |
| 1 | Info shown | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  | `d2_DestroyForm` | `d2_RunGesetzbuchInfoDialog.c:27` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunGesetzbuchInfoDialog(textId, value) | The game calls this function. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunGesetzbuchInfoDialog` | C source | RELOC | GOLDTL `0x005ce710` | [`d2_RunGesetzbuchInfoDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunGesetzbuchInfoDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Loop flags 0x677c7.
