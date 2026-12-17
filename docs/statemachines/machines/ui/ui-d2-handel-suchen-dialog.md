# Handel suchen (search for trade) dialog

Generated from [`data/ui/ui-d2-handel-suchen-dialog.json`](../../data/ui/ui-d2-handel-suchen-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Dialog HANDEL\HANDEL_SUCHEN of a trading building with three buttons, one per good (object ids 0x1c1, 0x1c2, 0x1c3). Each button shows how many search actions (Handlung type 0x15) already run for that good. A click sends the marked people of the entity table, at most six, on a new search.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-handel-suchen-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 6 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Handel suchen (search for trade) dialog](../../svg/ui/ui-d2-handel-suchen-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not open" as s0
    state "Owner blocked?" as s1
    state "Three goods shown" as s2
    state "Anyone to send?" as s3
    state "Waiting for command" as s4
    state "Closed" as s5
    [*] --> s0
    s0 --> s1: open
    s1 --> s5: [owner_blocked]
    s1 --> s2
    s2 --> s3: click-good
    s3 --> s4: [marked ＞ 0]
    s3 --> s2
    s4 --> s2: command-done
    s2 --> s5: right-click
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Owner blocked? |  | choice | The dialog is refused when the owner check fails. |  |
| Three goods shown |  | normal | Button texts are refreshed each frame: text 0x1807 for one running search, 0x1808 for several, the plain good name for none. |  |
| Anyone to send? |  | choice | The entity table is scanned for marked slots. |  |
| Waiting for command |  | normal | A nested frame loop with flags 0x20007 runs until the command is processed. |  |
| Closed |  | final | Selection cleared, HUD restored, form destroyed, camera mode ended; or the owner check refused the dialog. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Owner blocked? | The player opens the trade search in the building. |  | `gm_QueryEntities` `d2_CheckOwnerBlocked` | `0x0059ecfc` |
| 1 | Owner blocked? | automatic | `owner_blocked` | Closed | The building owner has mask 1 set in field +0x1b4, so d2_CheckOwnerBlocked shows text 0x78 in a message box and the function returns before any form is loaded. |  | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x0059ed06` |
| 2 | Owner blocked? | automatic |  | Three goods shown | The form opens with title text 0x1806 and the three good buttons. | `sent = 0` | `he_StartHandlungSearch` `d2_LoadForm` `d2_AddElementToWindow` `d2_SyncWareProduktionSlotGrid` `d2_RefreshWorkshopInventoryGrids` | `0x0059ed6d` |
| 3 | Three goods shown | click-good |  | Anyone to send? | A request of kind 0x15 for the clicked good is filled in. |  |  | `0x0059f013` |
| 4 | Anyone to send? | automatic | `marked > 0` | Waiting for command | The marked people acknowledge with a voice line and the order is sent. | `sent++` | `d3snd_PlayWorkerOrderVoice` `sv_ClearObjectSelection` `cm_SendCopyEntityData` | `0x0059f0e7` |
| 5 | Anyone to send? | automatic |  | Three goods shown | Nobody is marked; a message box (text pointer 0x14ab324) says so. |  | `d2_ShowModalMessageBox` | `0x0059f127` |
| 6 | Waiting for command | command-done |  | Three goods shown | The order is registered and the dialog continues. |  | `cm_GetCommandResult` | `0x0059f115` |
| 7 | Three goods shown | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  | `sv_ClearObjectSelection` `d2_RestoreHudAfterDialog` `d2_DestroyForm` `d3_EndCameraAndUiMode` | `0x0059f13a` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunHandelSuchenDialog(building, a1) | The game calls this function. |
| `click-good` | Click one of the three good buttons | The player clicks this control of the dialog. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `command-done` | cm_GetCommandStatus nonzero | The network command for the new Handlung was processed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_blocked` | input | bool | 0 |  | d2_CheckOwnerBlocked returned nonzero: the building's master runs the business and the player is told 'X is taking care of that!' (see character-script-flag). |
| `marked` | input | int | 1 | 0..6 | Selected entities (selection mark at entity byte +0x188), counted up to 6. |
| `sent` | output | int | 0 |  | Search orders sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunHandelSuchenDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x0059ecc0` | [`d2_RunHandelSuchenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunHandelSuchenDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Status SIZE_MISMATCH in GoldTL and GoldDETL (GOLD is RELOC with its own body). The native control flow of GoldTL 0x0059ecc0..0x0059f187 was compared with the C body and agrees in call order, constants and branches.
- The byte at offset 0x184 from 0x7f4ca4 is entity byte +0x188 (slot table base 0x7f4ca0), the selection mark: sv_ClearObjectSelection (GOLDTL 0x005305a0, EXACT) clears the same bytes 0x7f4e28..0x85a228, and this dialog calls it right after collecting the ids (0x0059f0dd). So the order goes to the selected units, at most 6 (scan 0x0059f091..0x0059f0b6). With none selected it shows txt_TextEntries[0x1801] (global 0x14ab324, 0x0059f11f), 'You must select a worker first...' in the game's text data (key _MN_KRAEUTER_KEIN_ARBEITER).
- The running searches are counted per good from Handlung field 0xae (good id) and byte 0xac (count).
- Loop flags 0x677c7.
