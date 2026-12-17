# Law target select dialog

Generated from [`data/ui/ui-d2-law-target-select-dialog.json`](../../data/ui/ui-d2-law-target-select-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal picker in the form Gesetze\Auswahl2 that lists up to 16 entity slots tied to a building: its two owner words, then slots whose field +0x170 or +0x16c points at the building, depending on the building category. A row click either calls the caller's callback and rebuilds the rows, or closes and returns the slot pointer.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-law-target-select-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 10 | `flag (esp+0x14)` |

Reviewed: a second reader compared every transition with the code.

![Law target select dialog](../../svg/ui/ui-d2-law-target-select-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Collect candidates" as s1
    state "Rows shown" as s2
    state "Rows dirty" as s3
    state "Closed" as s4
    state "Null record, returns 0" as s5
    [*] --> s0
    s0 --> s1: enter
    s1 --> s5: [!rec_valid]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s3: pick-row [candidates ＞ 0 && has_callback]
    s2 --> s2: pick-row [candidates ＞ 0]
    s2 --> s4: frame [close_requested]
    s2 --> s2: frame
    s3 --> s4: frame [close_requested]
    s3 --> s2: frame
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not open. The player has not triggered it yet. |  |
| Collect candidates |  | choice | The game gathers the people tied to the building: its owners and, depending on the building type, residents or workers. |  |
| Rows shown | `flag = 0` | normal | The player sees the candidates with portrait, name and a favor gauge and can click one. |  |
| Rows dirty | `flag = 1` | normal | A candidate was just handled by the caller and the rows will be rebuilt on the next frame. The loop top clears window 2 and builds the rows again: button 0x5db, portrait, name text, favor gauge from gm_CalcEntityFavor. Rows rejected by gm_MatchesTargetFilter are skipped or shown disabled. |  |
| Closed |  | final | The picker is gone. The caller gets the chosen person or nothing. Radio group cleared, d2_DestroyForm, returns the stored slot pointer or 0. |  |
| Null record, returns 0 |  | final | No building was given, so there is nobody to choose from. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Collect candidates | A caller, for example a law or accusation screen, asks the player to pick a person connected to a building. | `callbacks = 0`<br>`result_set = 0`<br>`close_requested = 0`<br>`scroll_buttons = 0` |  | `0x005cff36` |
| 1 | Collect candidates | automatic | `!rec_valid` | Null record, returns 0 | The caller passed no building record. The function gives up. |  |  | `0x005cff4c` |
| 2 | Collect candidates | automatic |  | Rows shown | The picker opens and shows the candidates. Scroll buttons appear when more than two people are listed. flag starts at 1, so the first loop pass builds the rows before the first frame. | `scroll_buttons = candidates > 2` | `d2_LoadForm` `d2_SetOverlayAnimation` `d2_CenterDialogWindows` `io_AppendText` `d2_AddWindowScrollButtons` `gm_MatchesTargetFilter` `gm_CalcEntityFavor` `d2_CreateRadioGroup` | `0x005d0109` |
| 3 | Rows shown | right-click |  | Rows shown | The player right clicks to dismiss the dialog. Nothing is sent; the loop ends on the next frame. | `close_requested = 1` |  | `0x005d0394` |
| 4 | Rows shown | pick-row | `candidates > 0 && has_callback` | Rows dirty | The player picks a person and the caller's callback acts on that person at once. The picker stays open for further picks. Indirect call cb(slot pointer, rec), then flag = 1 and the radio group handle is reset to -1. | `callbacks++`<br>`result_set = 1` | `d2_ClearRadioGroup` | `0x005d03f3` |
| 5 | Rows shown | pick-row | `candidates > 0` | Rows shown | The player picks a person. The picker closes and returns that person. | `result_set = 1`<br>`close_requested = 1` |  | `0x005d0413` |
| 6 | Rows shown | frame | `close_requested` | Closed | The frame loop sees the close request and ends. The form is removed and the player is back in the game view. |  | `d2_ClearRadioGroup` `d2_DestroyForm` | `0x005d042d` |
| 7 | Rows shown | frame |  | Rows shown | A frame passes with no close request. The dialog stays on screen. |  |  | `0x005d0423` |
| 8 | Rows dirty | frame | `close_requested` | Closed | The frame loop sees the close request and ends. The form is removed and the player is back in the game view. |  | `d2_ClearRadioGroup` `d2_DestroyForm` | `0x005d042d` |
| 9 | Rows dirty | frame |  | Rows shown | The rows are built again so they reflect what the callback changed. |  | `d2_SetForm` `d2_ClearWindowChildren` `d2_AddElementToWindow` `d2_ShowTxt` `d2_AddWindowValueGauge` | `0x005d0109` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunLawTargetSelectDialog(rec, filter, titleText, cb) | The game calls this function to open the screen. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the common way to dismiss a dialog. io_RightButtonReleased is nonzero. |
| `pick-row` | Row button pressed | d2_DialogButtonAction is not -1 and d2_CurrentElementId equals a row button. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop: the game draws a frame, reads input and reports whether the dialog should go on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `rec_valid` | input | bool | 1 |  | First argument is not null. |
| `has_callback` | input | bool | 0 |  | Fourth argument cb is not null. |
| `candidates` | input | int | 2 | 0..16 | Slots collected into the row array. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 after it is set. |
| `scroll_buttons` | output | bool | 0 |  | d2_AddWindowScrollButtons was called because more than 2 candidates exist. |
| `callbacks` | output | int | 0 |  | Number of cb(slot, rec) calls. |
| `result_set` | output | bool | 0 |  | The return value holds a slot pointer instead of 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunLawTargetSelectDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x005cff20` | [`d2_RunLawTargetSelectDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunLawTargetSelectDialog.c) |

## Findings

Native code differs from the recovered C source here.

- d2_RunLawTargetSelectDialog.c:271 passes the uninitialized register variable chosen as the first callback argument; native GOLDTL 0x005d03dd..0x005d03f3 passes the picked slot pointer (gm_EntitySlotTable + id * 0x21c), the same value it stores as the result.

## Notes

- The slot pointer is stored at 0x005d03e4 before the callback test, so the function also returns the last picked slot when a callback is used and the dialog is later closed by a right click.
- Candidate collection read from native: word rec+0x25 (0x005cff5e), word rec+0x27 if different (0x005cff7c), category 1 or 2 slots with field +0x170 equal to rec (0x005cffde), categories 4 to 9, 11 to 14, 16 and 18 to 22 slots with field +0x16c equal to rec (0x005d004d). The row construction between 0x005d0158 and 0x005d036d was checked by its calls and branches, not every operand.
- Disabled rows (filter failed but filter word 0 nonzero) stay outside the radio group and get control field +0x5c = 0 (d2_RunLawTargetSelectDialog.c:229). d2_HitTestGui only makes a control current when +0x5c, +0x58, kind 0x41 or the aux field is set, and d2_ProcessMouseInput only sets d2_DialogButtonAction for a control with +0x58 or +0x5c set; d2_CreateElementCore does not set +0x58. So a click on a disabled row produces no button action.
- GOLDDETL 0x005b1930 was read: its 413 instructions equal GOLDTL after masking addresses. GOLD has the same dialog at 0x005c3d00 (1357 bytes, no inventory entry; called from d2_DispatchLawTargetDialog at 0x005c4291) with the same call order, using the GOLD counterparts d2_CenterTopLevelWindows, d2_AddWindowSlider, d2_SetElementEnabledVisibility, d2_MoveElement and d2_FreeWindowSlot.
