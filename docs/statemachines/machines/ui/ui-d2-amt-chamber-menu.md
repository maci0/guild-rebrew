# Amt (office) chamber overview menu

Generated from [`data/ui/ui-d2-amt-chamber-menu.json`](../../data/ui/ui-d2-amt-chamber-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal overview with seven office building buttons (form of d2_OpenTargetPicker without the first and last building). A click hides the overview, calls the caller's callback with the office group number and shows the overview again.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-amt-chamber-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Amt (office) chamber overview menu](../../svg/ui/ui-d2-amt-chamber-menu.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Overview open" as s1
    state "Callback dialog" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: office-button [has_callback && (sel != 0 || enable_first)]
    s2 --> s1: callback-returned
    s1 --> s1: right-click
    s1 --> s3: [close_requested]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Overview open |  | normal | The player sees a picture of seven office buildings of the town and clicks one to look inside. |  |
| Callback dialog |  | normal | d2_RunAmtCandidatesMenu and d2_ShowAmtInfo pass d2_RunAmtCandidatesDialog, d2_OpenTagesordnungDialog passes d2_RunTagesordnungDialog, d2_RunAmtChamberMenuEntry passes d2_RunAmtChamberDialog, d2_RunHighOfficePrivilegeDialog passes d2_RunOfficeDiscordDialog or d2_RunOfficeFeudDialog. | [Amt (office) candidates dialog](ui-d2-amt-candidates-dialog.md) |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Overview open | The player opens the office overview, for example to see candidates or the Tagesordnung (agenda). |  | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `d2_AddElementToWindow` `d2_ShowCenteredText` `d2_SetOverlayAnimation` | `d2_RunAmtChamberMenu.c:48` |
| 1 | Overview open | office-button | `has_callback && (sel != 0 \|\| enable_first)` | Callback dialog | The player clicks an office building. The overview is hidden and the caller's dialog for that office group opens. | `office = sel == 0 ? 8 : sel == 1 ? 6 : sel == 2 ? 4 : sel == 3 ? 5 : sel == 4 ? 1 : sel == 5 ? 2 : 3` | `d2_SetFormVisibility` | `d2_RunAmtChamberMenu.c:111` |
| 2 | Callback dialog | callback-returned |  | Overview open | The office dialog closed. The overview is shown again so another building can be chosen. |  | `d2_SetFormVisibility` | `d2_RunAmtChamberMenu.c:114` |
| 3 | Overview open | right-click |  | Overview open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_RunAmtChamberMenu.c:100` |
| 4 | Overview open | automatic | `close_requested` | Closed | The overview is removed from the screen and the caller restores the camera. |  | `d2_DestroyForm` | `d2_RunAmtChamberMenu.c:117` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunAmtChamberMenu(cb, textId, enableFirst) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `office-button` | Office button pressed | Player input: office button pressed. |
| `callback-returned` | Callback returns | The nested dialog ended and control is back in this loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_callback` | input | bool | 1 |  | The caller passed a function that shows the content of an office building. |
| `enable_first` | input | bool | 1 |  | Third argument. 0 leaves button 0 unclickable. |
| `sel` | input | int | 0 | 0..6 | Which of the seven office building pictures the player clicked. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `office` | output | int | 0 |  | Office group passed to the callback: 8, 6, 4, 5, 1, 2, 3 for buttons 0..6. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunAmtChamberMenu` | C source | RELOC | GOLDTL `0x005cde50` | [`d2_RunAmtChamberMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunAmtChamberMenu.c) |
| `d2_RunAmtCandidatesMenu` | C source | RELOC | GOLDTL `0x005cde30` | [`d2_RunAmtCandidatesMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunAmtCandidatesMenu.c) |
| `d2_OpenTagesordnungDialog` | C source | RELOC | GOLDTL `0x005ce0f0` | [`d2_OpenTagesordnungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenTagesordnungDialog.c) |

## Sub-machines

- [Amt (office) candidates dialog](ui-d2-amt-candidates-dialog.md): Shows up to eight holders or candidates of one office group as person cards with status texts. Holding the right button on a card redraws the grid from that person's point of view, releasing it switches back. The info element opens the office info dialog.

## Notes

- Button 0 gets its clickable fields only when enableFirst is nonzero (line 65). d2_RunAmtCandidatesMenu, d2_OpenTagesordnungDialog, d2_ShowAmtInfo and d2_RunAmtChamberMenuEntry pass 1; d2_RunHighOfficePrivilegeDialog passes 0 with d2_RunOfficeDiscordDialog (levels 0x1f, 0x21) or d2_RunOfficeFeudDialog as callback (d2_RunHighOfficePrivilegeDialog.c:59-62). The title text is the second argument, or text 0xa2 when it is 0 (line 50).
- d2_RunAmtCandidatesMenu (d2_RunAmtCandidatesMenu.c:10) and d2_OpenTagesordnungDialog (d2_OpenTagesordnungDialog.c:12) call d3_EndCameraAndUiMode after the menu returns.
- The callback state links to the candidates dialog. With d2_RunTagesordnungDialog as callback another dialog runs in that state.
