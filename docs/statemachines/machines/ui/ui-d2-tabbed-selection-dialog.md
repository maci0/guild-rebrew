# Tabbed building or person list dialog

Generated from [`data/ui/ui-d2-tabbed-selection-dialog.json`](../../data/ui/ui-d2-tabbed-selection-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

List dialog panel\geb_liste with eight tabs. Each tab has a function that builds up to 16 rows of entities and one that draws them. The loop keeps a small work code for the next frame: rebuild everything, switch tab, handle a picked row, or redraw the favour bars for a person the player holds the right button on.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tabbed-selection-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 6 | 13 | `state (local)` |

Reviewed: a second reader compared every transition with the code.

![Tabbed building or person list dialog](../../svg/ui/ui-d2-tabbed-selection-dialog.svg)

```mermaid
stateDiagram-v2
    state "Dialog closed" as s0
    state "3 Rebuild all tabs" as s1
    state "0 Idle" as s2
    state "1 Switch tab" as s3
    state "2 Row picked" as s4
    state "4 Update favour bars" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: open
    s1 --> s2
    s3 --> s2
    s4 --> s2
    s5 --> s2
    s2 --> s3: tab-click
    s2 --> s0: row-click [!has_callback]
    s2 --> s4: row-click [has_callback]
    s2 --> s5: right-hold-row [row_valid]
    s2 --> s2: right-hold-row [!row_valid]
    s2 --> s5: right-release
    s2 --> s1: refresh-due
    any_state --> s0: right-click
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Dialog closed |  | initial | The list is not on screen. |  |
| 3 Rebuild all tabs | `3` | normal | Every tab is counted again, empty tabs are disabled, and the active tab's rows are rebuilt and drawn. |  |
| 0 Idle | `0` | normal | The list is shown and the loop waits for input or the refresh timer. |  |
| 1 Switch tab | `1` | normal | The clicked tab is counted. If it has rows it becomes the active tab and is drawn. |  |
| 2 Row picked | `2` | normal | A row was chosen. The refresh timer is cleared so the list is rebuilt on the next idle frame. |  |
| 4 Update favour bars | `4` | normal | The favour bars of the rows are recomputed relative to a reference person. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Dialog closed | open |  | 3 Rebuild all tabs | The tab group is cleared, all eight tabs are counted, the first tab with rows is chosen if the wanted one is empty, and the tab buttons are laid out. | `result = 0` | `d2_ClearTabGroups` `d2_LoadForm` `d2_AddWindowTextButton` | `d2_ShowTabbedSelectionDialog.c:94` |
| 1 | 3 Rebuild all tabs | automatic |  | 0 Idle | All tabs are recounted and the active list is redrawn. It scrolls to the top only when its row count changed. |  | `d2_SetElementEnabled` `d2_UpdateMatchAttitudeBars` `d2_ClearAndScrollSubform` | `d2_ShowTabbedSelectionDialog.c:143` |
| 2 | 1 Switch tab | automatic |  | 0 Idle | A tab with rows becomes active and its rows are drawn from the top. A tab that turned out empty is disabled instead. |  | `d2_SetElementEnabled` | `d2_ShowTabbedSelectionDialog.c:191` |
| 3 | 2 Row picked | automatic |  | 0 Idle | The refresh timer is set to 0, which makes the next idle frame rebuild the lists. |  |  | `d2_ShowTabbedSelectionDialog.c:220` |
| 4 | 4 Update favour bars | automatic |  | 0 Idle | The bars show the favour between the reference person and each row. |  | `d2_UpdateMatchAttitudeBars` | `d2_ShowTabbedSelectionDialog.c:217` |
| 5 | 0 Idle | tab-click |  | 1 Switch tab | The player wants another tab. |  |  | `d2_ShowTabbedSelectionDialog.c:260` |
| 6 | 0 Idle | row-click | `!has_callback` | Dialog closed | No callback was given: the picked entity is the result and the dialog closes. | `result = 1` | `d2_DestroyForm` | `d2_ShowTabbedSelectionDialog.c:270` |
| 7 | 0 Idle | row-click | `has_callback` | 2 Row picked | The dialog hides while the caller's callback handles the picked entity, then shows again and stays open. | `result = callback_ok` | `d2_SetFormVisibility` | `d2_ShowTabbedSelectionDialog.c:275` |
| 8 | 0 Idle | right-hold-row | `row_valid` | 4 Update favour bars | The held row's person becomes the reference, so the bars show how everybody stands toward that person. |  |  | `d2_ShowTabbedSelectionDialog.c:236` |
| 9 | 0 Idle | right-hold-row | `!row_valid` | 0 Idle | No live entity is under the cursor: the reference pointer is cleared to 0 and the bars are not redrawn. While the button stays down the frames go to the normal click handling; the release then restores the local player as reference. |  |  | `d2_ShowTabbedSelectionDialog.c:231` |
| 10 | 0 Idle | right-release |  | 4 Update favour bars | The reference returns to the local player and the bars are recomputed. |  |  | `d2_ShowTabbedSelectionDialog.c:249` |
| 11 | 0 Idle | refresh-due |  | 3 Rebuild all tabs | Time for the periodic rebuild. The next one is due 0xd8 ticks later. |  |  | `d2_ShowTabbedSelectionDialog.c:287` |
| 12 | any state | right-click |  | Dialog closed | The dialog closes without a pick. | `result = 0` | `d2_DestroyForm` | `d2_ShowTabbedSelectionDialog.c:225` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_ShowTabbedSelectionDialog(ent, title, tab, callback) | A caller opens the list, optionally forcing a tab 0 to 7. |
| `tab-click` | click on a tab button | The player clicks one of the eight tab buttons. |
| `row-click` | click on a row | The player clicks a list row (row key1 matches the clicked element). |
| `right-hold-row` | right button held on a row | The player keeps the right mouse button down over a row. |
| `right-release` | right button released | The player lets go of the right mouse button after a hold. |
| `refresh-due` | 0xd8 ticks passed and the list is not scrolling | The periodic refresh timer ran out while no button is pressed. |
| `right-click` | right mouse button released | The player dismisses the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tab_has_rows` | input | bool | 1 |  | The clicked tab's builder reports at least one row. |
| `has_callback` | input | bool | 0 |  | The caller passed a callback that handles a picked row. |
| `callback_ok` | input | bool | 1 |  | The callback returned nonzero for the picked row. |
| `row_valid` | input | bool | 1 |  | The row under the cursor has a live entity (pointer set, id not 0xffff). |
| `result` | output | int | 0 |  | Return value: 1 stands for the picked entity pointer, 0 for none. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowTabbedSelectionDialog` | C source | RELOC | GOLDTL `0x005ccca0` | [`d2_ShowTabbedSelectionDialog.c`](../../../../src/Develop/Units/d2.v1/d2_ShowTabbedSelectionDialog.c) |

## Notes

- The work code is the local variable state. It is consumed at the top of each loop pass and set at the bottom, before main_RunFrameLoop(handler, 0x657c7).
- With a callback the result is overwritten with 0 on the next pass, so a nonzero return needs the callback itself to request the close.
- The code name io_MiddleButtonHeld is misleading: io_UpdateMouseClickState sets it when the right button is held.
- A right button hold while another person is already the reference goes to the normal click handling.
- d2_SelectionDialogActiveTab keeps the last tab between calls; 8 means no tab has rows.
- GOLD differs in struct layout only (1972 against 1952 bytes).
