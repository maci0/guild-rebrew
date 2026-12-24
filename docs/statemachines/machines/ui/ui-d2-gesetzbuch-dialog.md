# Gesetzbuch (law book) dialog

Generated from [`data/ui/ui-d2-gesetzbuch-dialog.json`](../../data/ui/ui-d2-gesetzbuch-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

One of three law books in the town hall: Strafrecht (criminal law), Steuern (taxes) or Verfassung (constitution). The book lists its laws on two pages; a click on a law opens an info box with its current setting.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-gesetzbuch-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Gesetzbuch (law book) dialog](../../svg/ui/ui-d2-gesetzbuch-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not open" as s0
    state "Known book?" as s1
    state "Book open" as s2
    state "d2_RunGesetzbuchInfoDialog" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [cmd ≥ 0x111 && cmd ≤ 0x113]
    s1 --> s4
    s2 --> s3: click-law
    s3 --> s2: sub-closed
    s2 --> s4: right-click
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Known book? |  | choice | Only the three book commands open anything. |  |
| Book open |  | normal | Law names are listed on the left and right page; d2_UpdatePagedPanel runs each frame. |  |
| d2_RunGesetzbuchInfoDialog |  | normal | The info box for the clicked law is open. | [Gesetzbuch law info box](ui-d2-gesetzbuch-info-dialog.md) |
| Closed |  | final | The book pager is closed and the camera mode ended, or nothing was opened. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Known book? | The player clicks a law book. |  |  | `d2_RunGesetzbuchDialog:17` |
| 1 | Known book? | automatic | `cmd >= 0x111 && cmd <= 0x113` | Book open | The book opens with its title and law list. |  | `d2_OpenJournalBook` `gm_FormatLawName` `d2_GetWindowListItem` | `d2_RunGesetzbuchDialog:19` |
| 2 | Known book? | automatic |  | Closed | Any other command value is ignored. |  |  | `d2_RunGesetzbuchDialog:43` |
| 3 | Book open | click-law |  | d2_RunGesetzbuchInfoDialog | The law's text id is base + 5 * line index; the value shown depends on law_kind. |  | `gm_GetLawEntry` `d2_RunGesetzbuchInfoDialog` | `d2_RunGesetzbuchDialog:72` |
| 4 | d2_RunGesetzbuchInfoDialog | sub-closed |  | Book open | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunGesetzbuchDialog:89` |
| 5 | Book open | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  | `d3_CloseBookPagerDialog` `d3_EndCameraAndUiMode` | `d2_RunGesetzbuchDialog:90` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunGesetzbuchDialog(cmd) | The game calls this function. |
| `click-law` | Click a law line | The player clicks this control of the dialog. |
| `sub-closed` | Info box closes | The dialog opened from the menu has returned. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd` | input | int | 273 | 273 = 0x111 Strafrecht: laws 0x11..0x1c, text base 0x1452, 6 on the left page, 274 = 0x112 Steuern: laws 9..0x10, text base 0x142a, 4 on the left page, 275 = 0x113 Verfassung: laws 0..8, text base 0x13fd, 5 on the left page | Clicked book object. |
| `law_kind` | input | int | 0 | 0 = value passed as a number, 1 = value + text id 0x13dd, 2 = value + text id 0x13e6, 3 = value + text id 0x13ec | Kind byte of the clicked law from gm_GetLawEntry; selects how the value is shown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunGesetzbuchDialog` | C source | RELOC | GOLDTL `0x005ce460` | [`d2_RunGesetzbuchDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunGesetzbuchDialog.c) |

## Sub-machines

- [Gesetzbuch law info box](ui-d2-gesetzbuch-info-dialog.md): Info box for one law: heading and current value (text id + 1) and explanation (text id + 2). It only waits for a right click.

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The per book constants (d2_RunGesetzbuchDialog:18-41) are a lookup embedded in the function.
- A law kind outside 0..3 opens no info box (switch without default, d2_RunGesetzbuchDialog:73).
- Loop flags 0x677c7.
