# Trade transport dialog (import/export pages)

Generated from [`data/ui/ui-d2-transport-dialog.json`](../../data/ui/ui-d2-transport-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Trade post dialog with an import page and an export page. The local sel holds the wanted page and shown the built page; when they differ the form is destroyed and rebuilt. Each frame syncs and draws the production slot grid of the page.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-transport-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 12 | `sel (local), compared with shown` |

Reviewed: a second reader compared every transition with the code.

![Trade transport dialog (import/export pages)](../../svg/ui/ui-d2-transport-dialog.svg)

```mermaid
stateDiagram-v2
    state "Entry check" as s0
    state "Returned∶ record is not a building" as s1
    state "Page change pending" as s2
    state "Import page shown" as s3
    state "Export page shown" as s4
    state "Returned from inside the loop" as s5
    state "Form destroyed" as s6
    [*] --> s0
    s0 --> s1: call [!isG]
    s0 --> s2: call
    s2 --> s5: frame [(sel == 1 && !hasImport) || (sel == 0 && !hasEx…]
    s2 --> s3: frame [sel == 1]
    s2 --> s4: frame [sel == 0]
    s3 --> s2: btn-export
    s4 --> s2: btn-import
    s3 --> s3: frame
    s4 --> s4: frame
    s3 --> s6: rmb
    s4 --> s6: rmb
    s2 --> s6: rmb
    s1 --> [*]
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Entry check |  | initial | The player opens the trade post goods dialog. |  |
| Returned: record is not a building |  | final | The object is not a building, so nothing opens. |  |
| Page change pending |  | normal | sel differs from shown. The next frame destroys the old form and loads Handel\Handel_Transport again. |  |
| Import page shown | `1` | normal | Text 0x1c47. The Import button is disabled. |  |
| Export page shown | `0` | normal | Text 0x1c48. The Export button is disabled. |  |
| Returned from inside the loop |  | final | The slot group query returned 0. The function returns without destroying the form it just loaded. |  |
| Form destroyed |  | final | The import and export dialog of the trade post is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Entry check | call | `!isG` | Returned: record is not a building | The record is not a building record. |  |  | `d2_RunTransportDialog.c:80` |
| 1 | Entry check | call |  | Page change pending | The dialog starts on the import page. | `sel = 1`<br>`shown = -1` |  | `d2_RunTransportDialog.c:83` |
| 2 | Page change pending | frame | `(sel == 1 && !hasImport) \|\| (sel == 0 && !hasExport)` | Returned from inside the loop | The trade post has no goods slots for the wanted direction, so the dialog gives up. |  | `d2_LoadForm` `gm_QueryEntities` | `d2_RunTransportDialog.c:110` |
| 3 | Page change pending | frame | `sel == 1` | Import page shown | The import page is built: goods this trade post brings in from the partner town. | `shown = 1`<br>`textId = 0x1c47` | `d2_DestroyForm` `d2_LoadForm` `d2_CenterDialogWindows` `d2_DrawPanelFrame` `d2_SetBackgroundTexture` `d2_CreateButtonRow` `d2_SetSlotVisibility` `gm_QueryEntities` `io_AppendText` `d2_ResetBuildingUiSlots` `d2_SyncProduktionSlotGrid` `d2_DrawProduktionSlotGrid` | `d2_RunTransportDialog.c:108` |
| 4 | Page change pending | frame | `sel == 0` | Export page shown | The export page is built: goods this trade post sends to the partner town. | `shown = 0`<br>`textId = 0x1c48` | `d2_DestroyForm` `d2_LoadForm` `d2_CenterDialogWindows` `d2_DrawPanelFrame` `d2_SetBackgroundTexture` `d2_CreateButtonRow` `d2_SetSlotVisibility` `gm_QueryEntities` `io_AppendText` `d2_ResetBuildingUiSlots` `d2_SyncProduktionSlotGrid` `d2_DrawProduktionSlotGrid` | `d2_RunTransportDialog.c:116` |
| 5 | Import page shown | btn-export |  | Page change pending | The player switches to the export page. | `sel = 0` |  | `d2_RunTransportDialog.c:142` |
| 6 | Export page shown | btn-import |  | Page change pending | The player switches to the import page. | `sel = 1` |  | `d2_RunTransportDialog.c:139` |
| 7 | Import page shown | frame |  | Import page shown | The import slots are kept up to date and drawn. |  | `d2_SyncProduktionSlotGrid` `d2_DrawProduktionSlotGrid` | `d2_RunTransportDialog.c:136` |
| 8 | Export page shown | frame |  | Export page shown | The export slots are kept up to date and drawn. |  | `d2_SyncProduktionSlotGrid` `d2_DrawProduktionSlotGrid` | `d2_RunTransportDialog.c:136` |
| 9 | Import page shown | rmb |  | Form destroyed | The player right clicks to close the trade post dialog. |  | `d2_DestroyForm` | `d2_RunTransportDialog.c:87` |
| 10 | Export page shown | rmb |  | Form destroyed | The player right clicks to close the trade post dialog. |  | `d2_DestroyForm` | `d2_RunTransportDialog.c:87` |
| 11 | Page change pending | rmb |  | Form destroyed | The close request is raised before the rebuild of the same frame. |  | `d2_DestroyForm` | `d2_RunTransportDialog.c:87` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `frame` | Frame | One pass of the frame loop. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `btn-import` | Button "Import" (action 2) | The player presses the Import button. |
| `btn-export` | Button "Export" (action 2) | The player presses the Export button. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `isG` | input | bool | 1 |  | First byte of the building record is the letter G. |
| `hasImport` | input | bool | 1 |  | gm_QueryEntities(building, 2, 0, 0x1db, 6) != 0. |
| `hasExport` | input | bool | 1 |  | gm_QueryEntities(building, 2, 0, 0x1dc, 6) != 0. |
| `sel` | internal | int | 1 |  | Wanted page: 1 import, 0 export. |
| `shown` | internal | int | -1 |  | Built page, -1 before the first build. |
| `textId` | output | int | 0 |  | Title text id of the built page. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTransportDialog` | C source | RELOC | GOLDTL `0x0059e090` | [`d2_RunTransportDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunTransportDialog.c) |

## Notes

- The form background fades in: window alpha = min(0.25, (gm_GameTicks - t0) * 0.00133) with t0 taken at each rebuild.
- The button row has three buttons; the first (text txt_TextEntries[0xd3]) is hidden, the second is Import and the third Export.
- The source file has no ADDRESS annotation; functions.tsv lists GOLDTL 0x0059e090 only.
