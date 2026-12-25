# Save game dialog

Generated from [`data/ui/ui-d2-save-game-dialog.json`](../../data/ui/ui-d2-save-game-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal save game dialog. A left click on one of the save slots 2 to 15 opens an inline name editor. A confirmed name leads to an overwrite question when the slot file exists, then to ls_SaveGame, which closes the dialog. A right click closes without saving.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-save-game-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Save game dialog](../../svg/ui/ui-d2-save-game-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Slot list loop" as s1
    state "Editing slot name" as s2
    state "Overwrite question" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click
    s1 --> s2: click-slot [!list_busy]
    s2 --> s1: name-cancelled
    s2 --> s3: name-entered [file_exists]
    s2 --> s1: name-entered
    s3 --> s1: overwrite-yes
    s3 --> s1: overwrite-no
    s1 --> s4: frame [close_requested]
    s1 --> s1: frame
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Slot list loop |  | normal | The player sees the list of save slots and can pick one to save into. Frame mask is the saved main_LoopFlags. Header text 0x1c58, scrollbar on window 1, rows filled by d2_PopulateSaveSlotList. |  |
| Editing slot name |  | normal | The player types the name of the save directly in the chosen row. The slot row is hidden and d2_EditSlotTextInput runs at the row position. |  |
| Overwrite question |  | normal | The chosen slot already holds a save, so the game asks whether to replace it. Message box with text txt_TextEntries[0x1ccb] and flags 0x101. |  |
| Closed |  | final | The save screen is gone. The function always returns 0, whether or not a save was written. d2_DestroyForm, returns 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Slot list loop | The save screen is built: title, scrollable slot list and the existing saves. The first two rows are greyed out, so the player cannot save into them. Why these two are reserved is not visible here. | `close_requested = 0`<br>`saved_slot = -1` | `d2_LoadForm` `d2_PositionFormWindows` `d2_CenterForm` `d2_SetForm` `d2_InitWindowBounds` `io_AppendText` `d2_PopulateSaveSlotList` `d2_SetElementEnabled` | `d2_RunSaveGameDialog.c:109` |
| 1 | Slot list loop | right-click |  | Slot list loop | The player dismisses the dialog with the right mouse button. Nothing is sent. | `close_requested = 1` |  | `d2_RunSaveGameDialog.c:134` |
| 2 | Slot list loop | click-slot | `!list_busy` | Editing slot name | The player clicks a free or used slot row. The row text is replaced by an input field for the save name. Clicks are ignored while the list is being scrolled. |  | `vfs_LookupPath` `d2_SetSlotVisibility` `d2_EditSlotTextInput` | `d2_RunSaveGameDialog.c:137` |
| 3 | Editing slot name | name-cancelled |  | Slot list loop | The player aborts typing; the row gets its old text back and nothing is saved. The row is shown again and the slot scan stops. |  | `d2_SetSlotVisibility` | `d2_RunSaveGameDialog.c:158` |
| 4 | Editing slot name | name-entered | `file_exists` | Overwrite question | A save file for this slot already exists, so the player must confirm before it is replaced. |  | `d2_ConfirmTextIdMessageBox` | `d2_RunSaveGameDialog.c:161` |
| 5 | Editing slot name | name-entered |  | Slot list loop | The slot was empty: a wait box appears, the game is written to the slot with the typed name, and the screen is marked to close. | `saved_slot = slot`<br>`close_requested = 1` | `d2_OpenMessageBox` `ls_SaveGame` `d2_DestroyForm` `d2_SetSlotVisibility` | `d2_RunSaveGameDialog.c:162` |
| 6 | Overwrite question | overwrite-yes |  | Slot list loop | The player accepted the overwrite: a wait box appears, the old save is replaced, and the screen is marked to close. | `saved_slot = slot`<br>`close_requested = 1` | `d2_OpenMessageBox` `ls_SaveGame` `d2_DestroyForm` `d2_SetSlotVisibility` | `d2_RunSaveGameDialog.c:162` |
| 7 | Overwrite question | overwrite-no |  | Slot list loop | The player kept the old save. The row is shown again and the list stays open. |  | `d2_SetSlotVisibility` | `d2_RunSaveGameDialog.c:170` |
| 8 | Slot list loop | frame | `close_requested` | Closed | The close request takes effect: the form is removed and the caller continues. |  | `d2_DestroyForm` | `d2_RunSaveGameDialog.c:169` |
| 9 | Slot list loop | frame |  | Slot list loop | Nothing was decided in this frame, so the dialog stays open. |  |  | `d2_RunSaveGameDialog.c:133` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSaveGameDialog(src) | The game opens the save game screen and passes the screenshot preview that will be stored with the save. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the standard way to dismiss a dialog. |
| `click-slot` | Left button pressed on a slot row | d2_CurrentElementId or d2_HoveredWindow, or the parent of the hovered window, belongs to slots[i]. |
| `name-entered` | d2_EditSlotTextInput returns nonzero | The player finished typing the save name and confirmed it. |
| `name-cancelled` | d2_EditSlotTextInput returns 0 | The player aborted the name entry. |
| `overwrite-yes` | d2_ConfirmTextIdMessageBox returns nonzero | The player agrees to overwrite the existing save in this slot. |
| `overwrite-no` | d2_ConfirmTextIdMessageBox returns 0 | The player declines to overwrite the existing save. |
| `frame` | main_RunFrameLoop returns | Returns 0 once d2_DialogCloseRequested is set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot` | input | int | 2 | 2..15 | Index of the clicked slot row. Rows 0 and 1 are disabled on entry. |
| `list_busy` | input | bool | 0 |  | Window state field of the slot list window is nonzero (scrollbar interaction). Blocks slot clicks. |
| `file_exists` | input | bool | 0 |  | vfs_LookupPath found the save file for the slot name. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `saved_slot` | output | int | -1 |  | ls_SaveSlotIndex written by the save, -1 when nothing was saved. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSaveGameDialog` | C source | RELOC | GOLDTL `0x005e0c50` | [`d2_RunSaveGameDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSaveGameDialog.c) |

## Notes

- After a save or a declined overwrite the for loop over slots 2 to 15 continues with the next index instead of breaking. Only a cancelled name edit breaks out.
- The save copies the 0x9600 byte preview blob from the argument to ls_SavePreviewPixels and names the file with format s_6ad004 and the slot index.
- GOLD uses d2_DestroyForm and d2_SetSlotVisibility in place of d2_DestroyForm and d2_SetSlotVisibility, and its own window and control table layout, according to the REBREW_GOLD macros in the C file. GOLD is 839 bytes, GOLDTL and GOLDDETL 823 bytes, all RELOC.
