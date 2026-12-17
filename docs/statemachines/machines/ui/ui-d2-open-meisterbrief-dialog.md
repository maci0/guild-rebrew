# Meisterbrief dialog dispatch

Generated from [`data/ui/ui-d2-open-meisterbrief-dialog.json`](../../data/ui/ui-d2-open-meisterbrief-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Entry point for the master craftsman certificate (Meisterbrief) of a workshop owned by the local player. It derives a mode from the building prototype, the building owner record and the player's skill level, overrides it when a type 7 action for this building is already queued, and opens the dialog for that mode.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-open-meisterbrief-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 11 | 18 |  |

Reviewed: a second reader compared every transition with the code.

![Meisterbrief dialog dispatch](../../svg/ui/ui-d2-open-meisterbrief-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Derive mode" as s1
    state "Queued action override" as s2
    state "Route by mode" as s3
    state "0x10 Confirm, level reached" as s4
    state "0x20 Confirm, level not listed" as s5
    state "0x30 Production settings" as s6
    state "0x40 Meisterbrief info" as s7
    state "0x50 Request pending" as s8
    state "Returned" as s9
    state "Ignored" as s10
    [*] --> s0
    s0 --> s10: open [!own_building]
    s0 --> s1: open
    s1 --> s2: [proto_class == 5 || proto_class == 9]
    s1 --> s2: [has_owner_record]
    s1 --> s2: [level_listed]
    s1 --> s2
    s2 --> s3: [action_queued]
    s2 --> s3
    s3 --> s4: [mode == 0x10]
    s3 --> s5: [mode == 0x20]
    s3 --> s6: [mode == 0x30]
    s3 --> s7: [mode == 0x40]
    s3 --> s8
    s4 --> s9: dialog-returns
    s5 --> s9: dialog-returns
    s6 --> s9: dialog-returns
    s7 --> s9: dialog-returns
    s8 --> s9: dialog-returns
    s9 --> [*]
    s10 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog function has not been called. Nothing of it is on screen. |  |
| Derive mode |  | choice | The game decides which Meisterbrief screen fits this workshop and this player. |  |
| Queued action override |  | choice | The game looks for a Meisterbrief request that is already under way for this building. |  |
| Route by mode |  | choice | The derived mode selects the dialog function. |  |
| 0x10 Confirm, level reached | `0x10` | normal | d2_ConfirmMeisterbrief(building, 0x10). | [Meisterbrief request dialog](ui-d2-confirm-meisterbrief-dialog.md) |
| 0x20 Confirm, level not listed | `0x20` | normal | d2_ConfirmMeisterbrief(building, 0x20). | [Meisterbrief request dialog](ui-d2-confirm-meisterbrief-dialog.md) |
| 0x30 Production settings | `0x30` | normal | d2_RunProdSettingsDialog(building, owner record). | [Production settings dialog](ui-d2-prod-settings-dialog.md) |
| 0x40 Meisterbrief info | `0x40` | normal | d2_ShowMeisterbriefDialog(building). |  |
| 0x50 Request pending | `0x50` | normal | d2_ShowMeisterbriefPendingDialog(building). |  |
| Returned |  | final | d3_EndCameraAndUiMode. |  |
| Ignored |  | final | The building does not belong to the local player. Nothing opens. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open | `!own_building` | Ignored | Workshops of other players have no Meisterbrief screen for the local player. |  |  | `d2_OpenMeisterbriefDialog.c:41` |
| 1 | Not running | open |  | Derive mode | The player opened the Meisterbrief option of an own workshop. | `mode = 0` | `gm_FindBuildingOwner` | `d2_OpenMeisterbriefDialog.c:44` |
| 2 | Derive mode | automatic | `proto_class == 5 \|\| proto_class == 9` | Queued action override | Banks (class 5) and storehouses (class 9) always get the plain information screen. | `mode = 0x40` |  | `d2_OpenMeisterbriefDialog.c:47` |
| 3 | Derive mode | automatic | `has_owner_record` | Queued action override | The workshop already has an owner record, so the production settings open instead of a request. | `mode = 0x30` |  | `d2_OpenMeisterbriefDialog.c:50` |
| 4 | Derive mode | automatic | `level_listed` | Queued action override | The player's skill level is one of the levels the workshop accepts. The request can be confirmed with a single button. | `mode = 0x10` | `gm_MapEntityStatRange` `gm_CheckStatLevel` | `d2_OpenMeisterbriefDialog.c:60` |
| 5 | Derive mode | automatic |  | Queued action override | The player's skill level is not listed for this workshop. The request dialog offers confirm and decline. | `mode = 0x20` | `gm_MapEntityStatRange` `gm_CheckStatLevel` | `d2_OpenMeisterbriefDialog.c:54` |
| 6 | Queued action override | automatic | `action_queued` | Route by mode | A request for this building is already queued, so the player only sees the pending notice. | `mode = 0x50` | `he_StartHandlungSearch` `he_fn_Handlung` | `d2_OpenMeisterbriefDialog.c:67` |
| 7 | Queued action override | automatic |  | Route by mode | No request is queued. The mode from the previous step stands. |  | `he_StartHandlungSearch` `he_fn_Handlung` | `d2_OpenMeisterbriefDialog.c:66` |
| 8 | Route by mode | automatic | `mode == 0x10` | 0x10 Confirm, level reached | Opens the one button request dialog. |  | `d2_ConfirmMeisterbrief` | `d2_OpenMeisterbriefDialog.c:73` |
| 9 | Route by mode | automatic | `mode == 0x20` | 0x20 Confirm, level not listed | Opens the two button request dialog. |  | `d2_ConfirmMeisterbrief` | `d2_OpenMeisterbriefDialog.c:74` |
| 10 | Route by mode | automatic | `mode == 0x30` | 0x30 Production settings | Opens the production settings of the workshop. |  | `d2_RunProdSettingsDialog` | `d2_OpenMeisterbriefDialog.c:77` |
| 11 | Route by mode | automatic | `mode == 0x40` | 0x40 Meisterbrief info | Opens the Meisterbrief information screen. |  | `d2_ShowMeisterbriefDialog` | `d2_OpenMeisterbriefDialog.c:80` |
| 12 | Route by mode | automatic |  | 0x50 Request pending | Opens the notice that the request is still pending. |  | `d2_ShowMeisterbriefPendingDialog` | `d2_OpenMeisterbriefDialog.c:83` |
| 13 | 0x10 Confirm, level reached | dialog-returns |  | Returned | The request dialog returned. The interior camera and UI mode end. |  | `d3_EndCameraAndUiMode` | `d2_OpenMeisterbriefDialog.c:87` |
| 14 | 0x20 Confirm, level not listed | dialog-returns |  | Returned | The request dialog returned. The interior camera and UI mode end. |  | `d3_EndCameraAndUiMode` | `d2_OpenMeisterbriefDialog.c:87` |
| 15 | 0x30 Production settings | dialog-returns |  | Returned | The production settings returned. The interior camera and UI mode end. |  | `d3_EndCameraAndUiMode` | `d2_OpenMeisterbriefDialog.c:87` |
| 16 | 0x40 Meisterbrief info | dialog-returns |  | Returned | The information screen returned. The interior camera and UI mode end. |  | `d3_EndCameraAndUiMode` | `d2_OpenMeisterbriefDialog.c:87` |
| 17 | 0x50 Request pending | dialog-returns |  | Returned | The pending notice returned. The interior camera and UI mode end. |  | `d3_EndCameraAndUiMode` | `d2_OpenMeisterbriefDialog.c:87` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_OpenMeisterbriefDialog(building) | The player clicks the Meisterbrief (master craftsman certificate) object in a workshop. |
| `dialog-returns` | The opened dialog returns | The dialog that was opened for this workshop state has ended. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `own_building` | input | bool | 1 |  | The record exists and its owner slot (+0x27) is the local player. |
| `proto_class` | input | int | 0 |  | First byte of the building prototype row. 5 (banking line: Money Exchange, Money Lender, Banking House) and 9 (storage line: Storage Shed, Storage House, Storage Hall) select mode 0x40. |
| `has_owner_record` | input | bool | 0 |  | gm_FindBuildingOwner returned a record. |
| `level_listed` | input | bool | 0 |  | gm_CheckStatLevel is nonzero and equals one of the six prototype levels (+0x223). |
| `action_queued` | input | bool | 0 |  | A type 7 action for this building with byte +0xac equal to 0 exists. |
| `mode` | output | int | 0 | 0 = none, 16 = 0x10, 32 = 0x20, 48 = 0x30, 64 = 0x40, 80 = 0x50 | Dialog mode. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenMeisterbriefDialog` | C source | RELOC | GOLDTL `0x005cf560` | [`d2_OpenMeisterbriefDialog.c`](../../../../src/Develop/DieGildeAddOn/game/d2_OpenMeisterbriefDialog.c) |

## Sub-machines

- [Meisterbrief request dialog](ui-d2-confirm-meisterbrief-dialog.md): Asks the player to request the master craftsman certificate for a workshop. Mode 0x20 shows text 0x1938 with a confirm and a decline entry, mode 0x10 shows texts 0x1949 and 0x194b with one confirm entry. Confirming sends a type 7 action packet unless one is already queued, then shows a notice.

## Notes

- Same code in GOLD 0x005c3350 and GOLDDETL 0x005b0f80 (all RELOC, 437 bytes).
- Mode names 0x10 to 0x50 are the native constants. The labels describe the called dialog. Classes 5 and 9 are building prototype categories (byte 0 of the lpGebaeudePROT record, the field other code reads as category). Other code treats them specially (start buildings in gm_InitStartingBuildingsAndWorkers, category 9 goods query 0x116 Storage Area in d2_ShowRoutingChooseGoodDialog, a sale of object 0x136 Horse Cart in init_SetupBetriebWorkers). The building prototype data and the game's text data name them: class 5 holds Money Exchange, Money Lender and Banking House (types 0xe to 0x10), class 9 holds Storage Shed, Storage House and Storage Hall (types 0x1a to 0x1c).
