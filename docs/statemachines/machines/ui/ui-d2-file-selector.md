# File selector dialog

Generated from [`data/ui/ui-d2-file-selector.json`](../../data/ui/ui-d2-file-selector.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal file list (form menu\fileselector). In pick mode (mode bit 0) a click on a file row returns that path at once. Otherwise a click copies the name into an edit field and the OK button returns the typed name.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-file-selector)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![File selector dialog](../../svg/ui/ui-d2-file-selector.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Open, pick mode" as s1
    state "Open, name field and OK" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter [pick_mode]
    s0 --> s2: enter
    s1 --> s1: click-file
    s2 --> s2: click-file
    s2 --> s2: ok
    s1 --> s1: right-click
    s2 --> s2: right-click
    s1 --> s3: [close_requested]
    s2 --> s3: [close_requested]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Open, pick mode |  | normal | The player sees a list of files and picks one with a single click. Every caller uses this mode to pick a city INI file for a new game. |  |
| Open, name field and OK |  | normal | The player would see the file list plus a name field and an OK button. No caller uses this mode: all four callers (d2_AddStatusTextButton.c:719 and 742, d2_AddStatusTextButton.c:295 and 318) pass mode 1 to pick a city INI file. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter | `pick_mode` | Open, pick mode | The caller asked for pick mode. The list of files with the requested extension is shown without a name field. |  | `d2_LoadForm` `vfs_ListFilesByExtension` | `d2_OpenFileSelector.c:233` |
| 1 | Not running | enter |  | Open, name field and OK | The caller asked for name entry. The file list is shown together with an edit field and an OK button. |  | `d2_LoadForm` `vfs_ListFilesByExtension` `d2_GetWindowListItem` | `d2_OpenFileSelector.c:234` |
| 2 | Open, pick mode | click-file |  | Open, pick mode | The player clicks a file in pick mode. That file's path is returned to the caller and the dialog closes. | `result = 1`<br>`close_requested = 1` | `sprintf` | `d2_OpenFileSelector.c:259` |
| 3 | Open, name field and OK | click-file |  | Open, name field and OK | The player clicks a file in name mode. Its name is copied into the edit field so it can be reused or edited. | `field_set = 1` | `d2_SetElementValue` | `d2_OpenFileSelector.c:265` |
| 4 | Open, name field and OK | ok |  | Open, name field and OK | The player presses OK. The text in the name field becomes the returned path and the dialog closes. | `result = 1`<br>`close_requested = 1` | `d2_GetControlValue` `sprintf` | `d2_OpenFileSelector.c:271` |
| 5 | Open, pick mode | right-click |  | Open, pick mode | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenFileSelector.c:253` |
| 6 | Open, name field and OK | right-click |  | Open, name field and OK | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenFileSelector.c:253` |
| 7 | Open, pick mode | automatic | `close_requested` | Closed | The frame loop sees the close request. The dialog is removed from the screen and control returns to the caller. |  | `d2_DestroyForm` | `d2_OpenFileSelector.c:252` |
| 8 | Open, name field and OK | automatic | `close_requested` | Closed | The frame loop sees the close request. The dialog is removed from the screen and control returns to the caller. |  | `d2_DestroyForm` | `d2_OpenFileSelector.c:252` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenFileSelector(wait, mode, title, dir, ext, out) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `click-file` | Left press on a file row | io_LeftButtonPressed and d2_CurrentElementId is a row text id. |
| `ok` | OK button pressed | Only exists when mode bit 0 is clear. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `pick_mode` | input | bool | 0 |  | Mode bit 0 of the caller: 1 means a click on a file picks it at once, 0 means the player may type a name and press OK. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `field_set` | output | bool | 0 |  | The name field was filled from a clicked row. |
| `result` | output | bool | 0 |  | Return value. 1 when a path was written to out. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenFileSelector` | C source | RELOC | GOLDTL `0x005dfb40` | [`d2_OpenFileSelector.c`](../../../../src/Develop/Units/d2.v1/d2_OpenFileSelector.c) |

## Notes

- The loop tests main_RunFrameLoop before the body, so inputs are read one frame after they occur.
- GOLD (0x005d3600, lines 48-124) has the same flow. It centers with d2_CenterTopLevelWindows, reads g_14673a0 for the right button and frees the form with d2_FreeWindowSlot.
