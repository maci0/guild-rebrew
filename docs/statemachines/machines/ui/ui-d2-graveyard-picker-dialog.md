# Graveyard grave picker

Generated from [`data/ui/ui-d2-graveyard-picker-dialog.json`](../../data/ui/ui-d2-graveyard-picker-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Three pane picker of the Friedhof (cemetery) form Locations\Friedhof\Graves: up to 4 category tabs, up to 16 grave entries of the category and, in mode 0, up to 8 rows for the chosen entry. A final pick is written to the caller's result or handed to a callback while the picker stays open.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-graveyard-picker-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 4 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Graveyard grave picker](../../svg/ui/ui-d2-graveyard-picker-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not open" as s0
    state "Picker shown" as s1
    state "Caller's callback" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: open
    s1 --> s1: click-tab
    s1 --> s1: click-entry
    s1 --> s1: refresh-due
    s1 --> s2: click-row [mode == 0 && has_callback]
    s1 --> s3: click-row [mode == 0 && !has_callback && has_result]
    s1 --> s2: click-button [mode == 1 && has_callback]
    s1 --> s3: click-button [mode == 1 && !has_callback && has_result]
    s2 --> s1: sub-closed
    s1 --> s3: right-click
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Picker shown |  | normal | The player moves through tabs and entries; only the panes whose content changed are rebuilt. |  |
| Caller's callback |  | normal | The picker form is hidden while the caller handles the pick, for example with a confirmation dialog. |  |
| Closed |  | final | The form is destroyed. Without a pick the result keeps item = 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Picker shown | A cemetery action opens the picker with its title text. | `type = 0`<br>`selected = 0`<br>`picked = 0` | `d2_LoadForm` `d2_SetOverlayAnimation` `d2_CenterDialogWindows` `d2_SetForm` `d2_InitWindowBounds` `io_AppendText` `d2_InitGraveyardSelectionList` `d2_PopulateBuildingSlotList` `d2_PopulateHireCandidateRows` | `0x0058bb39` |
| 1 | Picker shown | click-tab |  | Picker shown | Another category is chosen; all three panes are rebuilt (dirty bits 7). The model steps to the next tab, the game takes the clicked one. | `type = (type + 1) % 4`<br>`selected = 0` | `d2_InitGraveyardSelectionList` `d2_PopulateBuildingSlotList` `d2_PopulateHireCandidateRows` | `0x0058bcd0` |
| 2 | Picker shown | click-entry |  | Picker shown | Another grave entry is chosen; entry list and rows are rebuilt (dirty bits 3). The model steps to the next entry, the game takes the clicked one. | `selected = (selected + 1) % 16` | `d2_PopulateBuildingSlotList` `d2_PopulateHireCandidateRows` | `0x0058bd18` |
| 3 | Picker shown | refresh-due |  | Picker shown | Once the deadline has passed all panes are rebuilt every frame, so changes in the cemetery show up. |  | `d2_InitGraveyardSelectionList` `d2_PopulateBuildingSlotList` `d2_PopulateHireCandidateRows` | `0x0058bc8d` |
| 4 | Picker shown | click-row | `mode == 0 && has_callback` | Caller's callback | Entry and row are final; the pick goes to the callback, and also into the result record when one was passed. | `picked++` | `gm_GetEntitySlotIndex` `d2_SetFormVisibility` | `0x0058be10` |
| 5 | Picker shown | click-row | `mode == 0 && !has_callback && has_result` | Closed | Entry and row are written to the result and the picker closes. | `picked++` | `gm_GetEntitySlotIndex` | `0x0058be32` |
| 6 | Picker shown | click-button | `mode == 1 && has_callback` | Caller's callback | The entry alone is final (row pointer 0, row value -1); the pick goes to the callback, and also into the result record when one was passed. | `picked++` | `gm_GetEntitySlotIndex` `d2_SetFormVisibility` | `0x0058bf08` |
| 7 | Picker shown | click-button | `mode == 1 && !has_callback && has_result` | Closed | The entry is written to the result and the picker closes. | `picked++` | `gm_GetEntitySlotIndex` | `0x0058bf1b` |
| 8 | Caller's callback | sub-closed |  | Picker shown | The picker is shown again for another pick. |  | `d2_SetFormVisibility` | `0x0058be1e` |
| 9 | Picker shown | right-click |  | Closed | The player leaves without a further pick. |  |  | `0x0058bf1b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunGraveyardPickerDialog(result, graveyard, titleId, mode, callback) | The game calls this function. |
| `click-tab` | Click another category tab | The player clicks this control of the dialog. |
| `click-entry` | Click another grave entry | The player clicks this control of the dialog. |
| `click-row` | Click a row of the entry | The player clicks this control of the dialog. |
| `click-button` | Click the mode 1 button | The player clicks this control of the dialog. |
| `refresh-due` | Game tick deadline passed | gm_GameTicks is past the tick at opening plus 0x96. |
| `sub-closed` | Callback returns | The caller's callback has returned. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 0 | 0 = pick an entry and then one of its rows, 1 = pick an entry and press the single button | Caller's mode. |
| `has_callback` | input | bool | 0 |  | A callback was passed; it is called for every final pick and the picker stays open. |
| `has_result` | input | bool | 1 |  | A result record was passed; it is filled on a final pick. |
| `type` | internal | int | 0 | 0..3 | Selected category tab, 0..3. |
| `selected` | internal | int | 0 | 0..15 | Selected grave entry, 0..15. |
| `picked` | output | int | 0 |  | Number of final picks delivered. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunGraveyardPickerDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0058bb10` | [`d2_RunGraveyardPickerDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunGraveyardPickerDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Status SIZE_MISMATCH in all editions. The native control flow of GoldTL 0x0058bb10..0x0058bfc4 was compared with the C body branch by branch and agrees: tab scan 0x58bcba, entry scan 0x58bd04, row scan 0x58bd55 (mode 0), button test 0x58be5e (mode 1), rebuild tests for bits 4, 2, 1 at 0x58bf30.
- Pane contents, from the populate functions: d2_InitGraveyardSelectionList (RELOC in all editions) makes the four tabs from the grave object prototypes d2_GraveSlotObjektIds 0x1f6, 0x1f9, 0x1fd, 0x201 (GOLDTL 0x00665f88) and enables tabs 1 to 3 from bytes 0x19 to 0x1b of the cemetery record. d2_PopulateBuildingSlotList lists the graves of the chosen type through FindSlotEntryFiltered, with a free or used icon by slot field +4 == -1 and icon 0x7de when he_HasActiveGrabpflege reports grave care; GOLDTL is SIZE_MISMATCH but the GOLD body (0x00582b80) is RELOC and has the same logic. d2_PopulateHireCandidateRows (rows read natively at 0x0058b5ae..0x0058b7c2) lists the persons of the grave, at most gm_PowerOfTwoMasks[grave type] of them, each with portrait, name, role and five bars (texts 0x16b7 to 0x16bb). Callers: d2_StartGrabpflege, d2_RunLiegeplanDialog, d2_OpenFriedhofGehilfenDialog. The DialogState offsets used by the callees (+0x0c window, +0x138 button id, +0x140 rows) match the native accesses.
- With neither callback nor result a final click has no effect.
- Loop flags 0x677c7.
