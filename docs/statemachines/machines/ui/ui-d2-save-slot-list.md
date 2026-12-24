# Savegame slot list fill

Generated from [`data/ui/ui-d2-save-slot-list.json`](../../data/ui/ui-d2-save-slot-list.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Fills the 16 rows of the load and save screens. First every .SAV file is read and placed in its slot with title, preview picture, date and dynasty data. Then every slot still free gets a placeholder row with an 'empty' label.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-save-slot-list)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Savegame slot list fill](../../svg/ui/ui-d2-save-slot-list.svg)

```mermaid
stateDiagram-v2
    state "List empty" as s0
    state "Reading savegames" as s1
    state "Filling free slots" as s2
    state "List complete" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: next-file [!file_opens]
    s1 --> s1: next-file [!header_ok]
    s1 --> s1: next-file [!slot_assigned]
    s1 --> s1: next-file
    s1 --> s2: files-done
    s2 --> s2: next-slot [slot_filled]
    s2 --> s2: next-slot [!slot_assigned]
    s2 --> s2: next-slot
    s2 --> s3: slots-done
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| List empty |  | initial | All 16 items are cleared and have no row window. |  |
| Reading savegames |  | normal | Each savegame file found in the directory is checked and, if valid, shown in its slot. |  |
| Filling free slots |  | normal | Slots without a savegame get a row so the player can still pick them for saving. |  |
| List complete |  | final | Every slot has a row. The caller's dialog loop handles clicks. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | List empty | enter |  | Reading savegames | The screen opens. The directory is searched for .SAV files. |  | `memset` `vfs_ListFilesByExtension` | `d2_PopulateSaveSlotList.c:213` |
| 1 | Reading savegames | next-file | `!file_opens` | Reading savegames | The file cannot be opened and is skipped. |  | `vfs_Tfopen` | `d2_PopulateSaveSlotList.c:220` |
| 2 | Reading savegames | next-file | `!header_ok` | Reading savegames | The file is not a readable savegame or has mask 2 set in header byte 4 (hidden from the list, exact meaning unknown). It is skipped. |  | `vfs_Tfopen` `ls_LoadSavegameHeader` `CloseVfsStream` | `d2_PopulateSaveSlotList.c:224` |
| 3 | Reading savegames | next-file | `!slot_assigned` | Reading savegames | The slot number stored in the savegame is already taken or invalid. The file is skipped. |  | `vfs_Tfopen` `ls_LoadSavegameHeader` `CloseVfsStream` `ls_AssignSavegameSlot` | `d2_PopulateSaveSlotList.c:229` |
| 4 | Reading savegames | next-file |  | Reading savegames | A row is created for the savegame: clickable title, the 160x120 preview picture for newer saves, the date line and the dynasty line with money and difficulty. | `rows = rows + 1`<br>`used_rows = used_rows + 1` | `vfs_Tfopen` `ls_LoadSavegameHeader` `CloseVfsStream` `ls_AssignSavegameSlot` `d2_SetForm` `d2_CreateChildWindow` `d2_ShowTxt` `d2_SetElementFont` `d2_AddWindowBitmapElement` `sprintf` `io_AppendText` | `d2_PopulateSaveSlotList.c:240` |
| 5 | Reading savegames | files-done |  | Filling free slots | All files are placed. The preview buffer is blanked for the placeholder rows. |  | `memset` | `d2_PopulateSaveSlotList.c:289` |
| 6 | Filling free slots | next-slot | `slot_filled` | Filling free slots | This slot already shows a savegame. |  |  | `d2_PopulateSaveSlotList.c:292` |
| 7 | Filling free slots | next-slot | `!slot_assigned` | Filling free slots | No row index can be assigned for this slot. It is skipped. |  | `sprintf` `ls_AssignSavegameSlot` | `d2_PopulateSaveSlotList.c:298` |
| 8 | Filling free slots | next-slot |  | Filling free slots | The free slot gets a row with a numbered 'empty slot' label (text 0x1cc8), a black preview with icon 0x4fb and the text 0x1cc7. | `rows = rows + 1` | `sprintf` `ls_AssignSavegameSlot` `d2_SetForm` `d2_CreateChildWindow` `d2_ShowTxt` `d2_SetElementFont` `d2_AddWindowBitmapElement` `d2_AddElementToWindow` `io_AppendText` | `d2_PopulateSaveSlotList.c:310` |
| 9 | Filling free slots | slots-done |  | List complete | All 16 slots now show a savegame or an empty placeholder, so the list is complete. |  |  | `d2_PopulateSaveSlotList.c:331` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_PopulateSaveSlotList(form, window, items, records, path, mode) | The load or save screen opens. |
| `next-file` | Next .SAV file | The file loop advances. At most 16 files are looked at. |
| `files-done` | All files handled | The file loop ran out of savegames. |
| `next-slot` | Next slot index | The second loop walks the slots 0 to 15. |
| `slots-done` | All slots handled | The slot loop passed index 15. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `file_opens` | input | bool | 1 |  | vfs_Tfopen opened the savegame. |
| `header_ok` | input | bool | 1 |  | ls_LoadSavegameHeader succeeded and header byte 4 has mask 2 clear. |
| `slot_assigned` | input | bool | 1 |  | ls_AssignSavegameSlot returned a row index other than -1. |
| `slot_filled` | input | bool | 0 |  | The slot already has a row window from the file pass. |
| `rows` | output | int | 0 | 0..16 | Rows created so far. |
| `used_rows` | output | int | 0 | 0..16 | Rows that hold a real savegame. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_PopulateSaveSlotList` | C source | RELOC | GOLDTL `0x005e0140` | [`d2_PopulateSaveSlotList.c`](../../../../src/Develop/Units/d2.v1/d2_PopulateSaveSlotList.c) |

## Notes

- Preview pictures are only drawn when ls_SaveVersion is 0x10028 or newer (line 92).
- GOLD (GOLD.d2_PopulateSaveSlotList.c, 0x005d3c00, RELOC) has the same control flow and constants; only the window and control table layouts differ.
- The savegame dialog that uses this list is documented by another machine (ui-d2-save-game-dialog).
