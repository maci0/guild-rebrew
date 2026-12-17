# Office list dialog

Generated from [`data/ui/ui-d2-office-list-dialog.json`](../../data/ui/ui-d2-office-list-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal person picker for an office kind (Amt). Each rebuild collects up to 8 rows for the office kind, computes four status texts per person and draws the grid. The loop has a list mode and a detail mode (sel) that is active while the input flag at 0x14ce8e8 is held on a row. A left click on a row returns the person, or runs the caller's callback when one was passed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-office-list-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 20 | `sel (esp+0x1c, ebx)` |

Reviewed: a second reader compared every transition with the code.

![Office list dialog](../../svg/ui/ui-d2-office-list-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Rebuild rows" as s1
    state "List mode" as s2
    state "Detail mode" as s3
    state "Closed" as s4
    state "Rejected" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: enter
    s1 --> s5: [office_kind ＜ 0 || office_kind ＞ 8]
    s1 --> s5: [count == 0]
    s1 --> s3: [sel]
    s1 --> s2
    any_state --> s2: right-click [!sel]
    any_state --> s3: right-click [sel]
    s2 --> s1: hold-on-row [count ＞ 0 && row_has_ent]
    s2 --> s2: hold-on-row
    s3 --> s1: release
    s2 --> s1: click-row [count ＞ 0 && has_cb && row_valid]
    s2 --> s1: click-row [count ＞ 0 && row_valid]
    s2 --> s1: click-row
    s3 --> s1: click-row [has_cb && row_valid]
    s3 --> s1: click-row [row_valid]
    s3 --> s1: click-row
    s2 --> s4: frame [close_requested]
    s3 --> s4: frame [close_requested]
    s2 --> s2: frame
    s3 --> s3: frame
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen and the function has not been called. |  |
| Rebuild rows |  | choice | The list of people for the office is collected again and the grid of person cards is redrawn. Runs when the redraw flag (esi) is set: headers on pages 2 and 3, clear page 1, collect rows, compute texts, draw d2_DrawOfficeCandidateGrid (kinds 1 to 6 and 8) or d2_DrawPersonCardGrid (kinds 0 and 7). | [Office list row status icons](ui-d2-office-list-dialog-row-status.md) |
| List mode | `0` | normal | The player sees the people tied to the office and can pick one. sel = 0. Frame mask 0x657c7. |  |
| Detail mode | `1` | normal | The player is holding the button on one person, and the header names that person instead of the office. sel = 1 while the flag stays held. |  |
| Closed |  | final | The picker is gone and the caller receives the picked person, or nothing. d2_DestroyForm, returns the result. |  |
| Rejected |  | final | There was nobody to list, so the picker closes at once without a pick. Sets d2_DialogCloseRequested, runs main_RunFrameLoop once, destroys the form and returns null. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Rebuild rows | A caller needs the player to pick a person tied to an office (Amt), and the picker opens. | `sel = 0`<br>`result = 0`<br>`close_requested = 0` | `d2_LoadForm` `d2_CenterDialogWindows` | `0x005caddf` |
| 1 | Rebuild rows | automatic | `office_kind < 0 \|\| office_kind > 8` | Rejected | The office kind is outside the known kinds 0 to 8, so there is no list to show. The shared fail exit requests a close, runs one frame and destroys the form. | `result = 0` | `main_RunFrameLoop` `d2_DestroyForm` | `0x005cafa5` |
| 2 | Rebuild rows | automatic | `count == 0` | Rejected | Nobody was found for this office kind, so there is nothing to pick. | `result = 0` | `main_RunFrameLoop` `d2_DestroyForm` | `0x005caff1` |
| 3 | Rebuild rows | automatic | `sel` | Detail mode | The grid is drawn with the inspected person's name in the header. |  | `io_AppendText` `d2_DrawOfficeCandidateGrid` `d2_DrawPersonCardGrid` | `0x005cae1f` |
| 4 | Rebuild rows | automatic |  | List mode | The grid is drawn with the office title in the header. |  | `io_AppendText` `d2_DrawOfficeCandidateGrid` `d2_DrawPersonCardGrid` | `0x005cae1f` |
| 5 | any state | right-click | `!sel` | List mode | The player cancels the picker with the right mouse button. | `close_requested = 1` |  | `0x005cb265` |
| 6 | any state | right-click | `sel` | Detail mode | The player cancels the picker with the right mouse button while inspecting a person. | `close_requested = 1` |  | `0x005cb265` |
| 7 | List mode | hold-on-row | `count > 0 && row_has_ent` | Rebuild rows | The player holds the button on a person card to inspect that person. A row whose record starts with 0xffff still forces a redraw but stays in list mode. | `sel = row_valid`<br>`result = 0` |  | `0x005cb2db` |
| 8 | List mode | hold-on-row |  | List mode | The button is held but not on a usable card, so nobody is inspected. The result is cleared whenever the flag is held in list mode. | `result = 0` |  | `0x005cb282` |
| 9 | Detail mode | release |  | Rebuild rows | The player lets go and the header returns to the office title. | `sel = 0` |  | `0x005cb306` |
| 10 | List mode | click-row | `count > 0 && has_cb && row_valid` | Rebuild rows | The player picks a person and the caller's follow-up dialog runs for that person. The form is hidden around the callback. The dialog stays open. | `result = cb_result` | `d2_SetFormVisibility` `cb` | `0x005cb3a9` |
| 11 | List mode | click-row | `count > 0 && row_valid` | Rebuild rows | The player picks a person. The picker closes and hands that person to the caller. | `result = 1`<br>`close_requested = 1` |  | `0x005cb38a` |
| 12 | List mode | click-row |  | Rebuild rows | The clicked card has no real person behind it (a vacant seat), so nothing is picked. Row record starts with 0xffff: sel and the detail person are cleared. | `result = 0` |  | `0x005cb371` |
| 13 | Detail mode | click-row | `has_cb && row_valid` | Rebuild rows | The player picks the inspected person and the caller's follow-up dialog runs for that person. | `result = cb_result` | `d2_SetFormVisibility` `cb` | `0x005cb3a9` |
| 14 | Detail mode | click-row | `row_valid` | Rebuild rows | The player picks a person while inspecting. The picker closes and hands that person to the caller. | `result = 1`<br>`close_requested = 1` |  | `0x005cb38a` |
| 15 | Detail mode | click-row |  | Rebuild rows | The clicked card has no real person behind it, so nothing is picked and inspection ends. | `result = 0`<br>`sel = 0` |  | `0x005cb371` |
| 16 | List mode | frame | `close_requested` | Closed | A pick or cancel happened, so the picker window is removed. |  | `d2_DestroyForm` | `0x005cb3da` |
| 17 | Detail mode | frame | `close_requested` | Closed | A pick or cancel happened during inspection, so the picker window is removed. |  | `d2_DestroyForm` | `0x005cb3da` |
| 18 | List mode | frame |  | List mode | Nothing ended the picker this frame; the list stays on screen. |  |  | `0x005cb3da` |
| 19 | Detail mode | frame |  | Detail mode | Nothing ended the picker this frame; the inspected view stays on screen. |  |  | `0x005cb3da` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunOfficeListDialog(officeKind, arg1, titleId, fallbackTitleId, cb) | The game calls the function and the screen or dialog opens. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. 0x14ce8e0 is nonzero. Tested first, skips all other input. |
| `hold-on-row` | Flag 0x14ce8e8 held on a row | The player holds the right mouse button on a person card (longer than 0x0f timer ticks or dragged) to inspect that person. The C source names the flag io_MiddleButtonHeld, but it is the right button hold flag. d2_CurrentElementId equals the row's h2 handle. |
| `release` | Flag 0x14ce8e8 clear | The player lets go of the right button that was held on a person card. |
| `click-row` | Left press on a row | The player left clicks a person card to pick that person. io_LeftButtonPressed (0x14ce8d8) is set, d2_DialogButtonAction (0x100f1dc) is not -1 and d2_CurrentElementId equals the row's h1 handle. |
| `frame` | main_RunFrameLoop returns | One pass of the game's frame loop has finished: input was read and the screen drawn. The loop reports whether the dialog should stay open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `office_kind` | input | int | 1 | 0 = slots with kind byte 5, 6 or 7, 1 = amt_FindOfficeSlotsByKind(kind, 6), 7 = amt_CollectOfficeGroup7(0, 6), 8 = amt_FindOfficeSlotsByKind(8, 5), 9 = invalid | First argument. Selects the row source. |
| `count` | input | int | 3 | 0..8 | Rows found by the rebuild. |
| `row_has_ent` | input | bool | 1 |  | The row under the cursor has a person record pointer. |
| `row_valid` | input | bool | 1 |  | The first word of that person record is not 0xffff. |
| `has_cb` | input | bool | 0 |  | The fifth argument (callback) is not null. |
| `cb_result` | input | bool | 1 |  | Return value of the callback. |
| `sel` | internal | bool | 0 |  | Detail mode. The header shows text 0xa0 with the person instead of the office title (officeKind + 0x12b2). |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `result` | output | int | 0 | 0 = null, 1 = clicked person record | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunOfficeListDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005cadc0` | [`d2_RunOfficeListDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunOfficeListDialog.c) |

## Sub-machines

- [Office list row status icons](ui-d2-office-list-dialog-row-status.md): For each listed person the rebuild picks the fourth status icon (row field +0x28, drawn in the lower right corner of the portrait tile): icon 0x6cb when the local player has a running action 0x45, HE_ERPRESSUNG (blackmail), against the person, otherwise one of four icons by gm_GetEntityHealth thresholds.

## Notes

- GOLDTL 0x005cadc0 and GOLDDETL 0x005ac850 are SIZE_MISMATCH. All transitions were read from the GOLDTL listing. The C body shows the same branches.
- In list mode a click is only handled while flag 0x14ce8e8 is clear. In detail mode it is only handled while the flag is held, because a clear flag leaves detail mode first (0x005cb302).
- A click whose element matches no row handle still sets the redraw flag (0x005cb3cb). This is modeled only through the click-row transitions.
- 0x14ce8e8 (C name io_MiddleButtonHeld) is a right button hold flag, not the middle button. io_PopQueuedInputState (0x00412709) copies it from dword 10 of the queued copy of the raw mouse state at 0x14ce920; that dword (0x14ce948) is written only by io_ClearInputState and io_UpdateMouseClickState, which sets it while the right button (raw dword 9, DirectInput button 1) is down and either more than 0x0f timer ticks have passed since the press (0x00411d2a) or the cursor moved more than 3 pixels from the press point (0x00411d6b). A right release after that is swallowed and the flag cleared (0x00411d8b, 0x00411d91). The middle button (DirectInput button 2) uses raw dwords 12, 13 and 15.
- The exit condition of main_RunFrameLoop is modeled as d2_DialogCloseRequested being set.
