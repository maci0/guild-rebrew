# Rohstoffsuchen dialog

Generated from [`data/ui/ui-d2-rohstoffsuchen-dialog.json`](../../data/ui/ui-d2-rohstoffsuchen-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog HANDEL_SUCHEN that sends workers out to search for a raw material (Rohstoff). It offers two or three goods buttons, relabels them every frame with the number of workers already out searching for each good, and on a click sends action 0x8c and waits for the command status before the loop continues.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-rohstoffsuchen-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Rohstoffsuchen dialog](../../svg/ui/ui-d2-rohstoffsuchen-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Owner check" as s1
    state "Dialog loop" as s2
    state "Build order" as s3
    state "Wait for command status" as s4
    state "Closed" as s5
    state "Rejected" as s6
    [*] --> s0
    s0 --> s1: enter
    s1 --> s6: [owner_blocked]
    s1 --> s2
    s2 --> s3: press-good-0
    s2 --> s3: press-good-1
    s2 --> s3: press-good-2 [level_ge_2]
    s3 --> s2: [!has_workers]
    s3 --> s2: [!send_ok]
    s3 --> s4
    s4 --> s2: frame [cmd_done]
    s4 --> s4: frame
    s2 --> s2: right-click
    s2 --> s5: frame [close_requested]
    s2 --> s2: frame
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The raw material search dialog is not shown. |  |
| Owner check |  | choice | The game checks whether the player may give orders in this building. |  |
| Dialog loop |  | normal | The player sees the building's stock and one button per raw material that workers can be sent to look for. Each button tells how many workers are already out searching for that good. Each frame: d2_SyncWareProduktionSlotGrid, d2_RefreshWorkshopInventoryGrids, recount per good of the worker id slots other than -1 in this building's action 0x8c records, button labels from the counts (one, several, none). |  |
| Build order |  | choice | The player picked a raw material and the game looks for workers to send. Packet: type 0x8c, flag 1, owner entity id, building id, game time, good id, up to four worker ids. The padding loop writes -1 to every second free slot (i += 2), so with one or two workers one free slot stays 0. |  |
| Wait for command status |  | normal | The order is on its way to the server. The dialog is frozen until the server acknowledges it. Inner loop main_RunFrameLoop(0, 0x20007) until cm_GetCommandStatus is nonzero. |  |
| Closed |  | final | The dialog is gone and the normal building view and HUD are back. sv_ClearObjectSelection, d2_RestoreHudAfterDialog, d2_DestroyForm, then a tail jump to d3_EndCameraAndUiMode. |  |
| Rejected |  | final | The player is not allowed to give orders here, so the dialog never opened. Returns before a form is loaded. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Owner check | The dialog starts and looks up the building's storage. | `good = -1`<br>`sent = 0`<br>`msgbox = 0`<br>`close_requested = 0` | `gm_QueryEntities` | `0x0058d5f0` |
| 1 | Owner check | automatic | `owner_blocked` | Rejected | The owner check failed, for example because the building is not under the player's control. |  | `d2_CheckOwnerBlocked` | `0x0058d69d` |
| 2 | Owner check | automatic |  | Dialog loop | The dialog opens with two or three raw material buttons, depending on the building level. |  | `he_StartHandlungSearch` `he_fn_Handlung` `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `d2_DrawPanelFrame` `io_AppendText` `d2_InitPlayerBar` `d2_ResetBuildingUiSlots` `d2_AddElementToWindow` `d2_SetControlText` `d2_SetElementEnabled` `d2_SetOverlayAnimation` | `0x0058d713` |
| 3 | Dialog loop | press-good-0 |  | Build order | The player orders a search for the first raw material. | `good = 0` |  | `0x0058da56` |
| 4 | Dialog loop | press-good-1 |  | Build order | The player orders a search for the second raw material. | `good = 1` |  | `0x0058da56` |
| 5 | Dialog loop | press-good-2 | `level_ge_2` | Build order | The player orders a search for the third raw material. | `good = 2` |  | `0x0058da56` |
| 6 | Build order | automatic | `!has_workers` | Dialog loop | No worker is free to go, so the player gets a message and nothing is sent. | `msgbox = 1` | `d2_ShowModalMessageBox` `sv_ClearObjectSelection` | `0x0058db1d` |
| 7 | Build order | automatic | `!send_ok` | Dialog loop | The order was handed over but no acknowledgement can be awaited, so the dialog continues at once. Handle -1 skips the wait. main_LoopFlags is still set to 0x677c7. | `sent++` | `cm_SendCopyEntityData` `sv_ClearObjectSelection` | `0x0058db30` |
| 8 | Build order | automatic |  | Wait for command status | The search order with up to four workers is sent to the server. | `sent++` | `cm_SendCopyEntityData` | `0x0058db24` |
| 9 | Wait for command status | frame | `cmd_done` | Dialog loop | The server acknowledged the order and the player can use the dialog again. main_LoopFlags is set back to 0x677c7. |  | `cm_GetCommandStatus` `sv_ClearObjectSelection` | `0x0058db3d` |
| 10 | Wait for command status | frame |  | Wait for command status | The acknowledgement is still missing, so the game keeps running frames without dialog input. |  | `cm_GetCommandStatus` `main_RunFrameLoop` | `0x0058db45` |
| 11 | Dialog loop | right-click |  | Dialog loop | The player dismisses the dialog. | `close_requested = 1` |  | `0x0058db7f` |
| 12 | Dialog loop | frame | `close_requested` | Closed | The dialog is destroyed, the HUD is restored and the camera mode ends. |  | `sv_ClearObjectSelection` `d2_RestoreHudAfterDialog` `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x0058dba3` |
| 13 | Dialog loop | frame |  | Dialog loop | Nothing asked for a close, so the dialog stays on screen for another frame. |  |  | `0x0058dba3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRohstoffsuchenDialog(gebaeude) | The player chose Rohstoffe suchen (search for raw materials) in a building. |
| `press-good-0` | First goods button pressed | The player picks the first raw material. |
| `press-good-1` | Second goods button pressed | The player picks the second raw material. |
| `press-good-2` | Third goods button pressed | The player picks the third raw material, which only higher level buildings offer. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the general cancel gesture of the 2D UI. Only tested in a frame without a button action. |
| `frame` | main_RunFrameLoop returns | One frame of the game ran (input, rendering, network) and control came back to the dialog. Frame mask 0x677c7 in the dialog loop, 0x20007 while waiting for the command. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_blocked` | input | bool | 0 |  | d2_CheckOwnerBlocked(building) is nonzero: the building's master runs the business and the player is told 'X is taking care of that!' (see character-script-flag). |
| `category_1f` | input | bool | 0 |  | Building prototype category byte equals 0x1f. Goods are then 0x293, 0x294, 0x295 instead of 0x225, 0x226, 0x227, and the texts 0x421e to 0x4220 replace 0x4128 to 0x412a. |
| `level_ge_2` | input | bool | 0 |  | Prototype byte +0x247 is 2 or more. Adds the third goods button. |
| `has_workers` | input | bool | 1 |  | At least one entity slot has a nonzero byte at id field +0x184. Up to four of their ids go into the packet. |
| `send_ok` | input | bool | 1 |  | cm_SendCopyEntityData returned a command handle other than -1. |
| `cmd_done` | input | bool | 0 |  | cm_GetCommandStatus(handle) is nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `good` | output | int | -1 | -1..2 | Index of the goods button that was sent last. |
| `sent` | output | int | 0 |  | Number of search orders sent. |
| `msgbox` | output | bool | 0 |  | The message box with text g_14b556c (no worker available) was shown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRohstoffsuchenDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0058d5f0` | [`d2_RunRohstoffsuchenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunRohstoffsuchenDialog.c) |

## Notes

- GOLDTL and GOLDDETL are SIZE_MISMATCH. All transitions were read from the GOLDTL listing of 0x0058d5f0 (0x0058d5f0 to 0x0058dbcb). The C body was used for names only.
- The status poll is tested before the first inner frame, so a command that is already done costs no frame. The model needs one frame event for it.
- The per frame label refresh (0x0058d92a to 0x0058da2d) changes no control flow. A button stays enabled while searches for its good are running.
- GOLDDETL 0x005732b0 (1510 bytes) has the same instruction sequence as GOLDTL apart from absolute addresses. In GOLD the same dialog (form HANDEL\HANDEL_SUCHEN, string 0x62a634) is d2_RunRohstoffsuchenDialog at 0x00585030 (RELOC, src/Develop/Units/d2.v1/d2_OpenTradeSearch.c). Its listing has the same calls and conditional branches in the same order; only the GOLD names of the helpers and the control record offsets differ.
- The label count treats every worker slot other than -1 as a worker (0x0058d907), so a 0 left by the stride 2 padding (0x0058db0c to 0x0058db19) would count too if the action record keeps the packet list as sent. Whether the server copies it unchanged was not checked.
