# Worker equipment dialog

Generated from [`data/ui/ui-d2-equipment-dialog.json`](../../data/ui/ui-d2-equipment-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Hands weapons from a building's store to its workers and takes them back. The left side shows the store grid, the right side one row per worker. A right click first clears pending selections and only then closes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-equipment-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 6 | 12 | `CountDisplayCounters() != 0` |

Reviewed: a second reader compared every transition with the code.

![Worker equipment dialog](../../svg/ui/ui-d2-equipment-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "May open?" as s1
    state "Not opened" as s2
    state "Nothing selected" as s3
    state "Selection pending" as s4
    state "Closed" as s5
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [owner_blocked || !has_store]
    s1 --> s3
    s3 --> s4: mark-item
    s4 --> s4: mark-item
    s4 --> s4: click-worker [!item_is_weapon]
    s4 --> s4: click-worker [worker_armed]
    s4 --> s4: click-worker [!fits_worker]
    s4 --> s4: click-worker
    s4 --> s4: click-take-back
    s4 --> s3: right-click
    s3 --> s5: right-click
    s2 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| May open? |  | choice | The owner must be free to act and the building needs a weapon store. |  |
| Not opened |  | final | The dialog does not open. Either d2_CheckOwnerBlocked has shown its message 0x78 (the master takes care of it) or message txt_TextEntries[0x19de] says that no store exists. |  |
| Nothing selected |  | normal | Store grid and worker rows are shown and redrawn every frame. No tick is pending. |  |
| Selection pending |  | normal | At least one item or gear slot is ticked. The next click on a worker or into the list acts on it. |  |
| Closed |  | final | The form is destroyed and the camera mode ends. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | May open? | The owner opens the equipment view of a building. |  | `d2_CheckOwnerBlocked` `gm_QueryEntities` | `d2_RunEquipmentDialog.c:81` |
| 1 | May open? | automatic | `owner_blocked \|\| !has_store` | Not opened | The owner is blocked, or there is no store and message txt_TextEntries[0x19de] says so. |  | `d2_ShowModalMessageBox` | `d2_RunEquipmentDialog.c:90` |
| 2 | May open? | automatic |  | Nothing selected | The dialog opens with header text 0x19db. |  | `d2_LoadForm` `d2_ResetTrainingRows` `d2_ResetBuildingUiSlots` `d2_CreateWindowScrollbar` | `d2_RunEquipmentDialog.c:94` |
| 3 | Nothing selected | mark-item |  | Selection pending | The player ticks a weapon in the store or a gear slot of a worker. The next click decides who gets it or where it goes. |  | `d2_SyncProduktionSlotGrid` `d2_UpdateTrainingRows` | `d2_RunEquipmentDialog.c:124` |
| 4 | Selection pending | mark-item |  | Selection pending | The player ticks something else as well. |  | `d2_UpdateTrainingRows` | `d2_RunEquipmentDialog.c:221` |
| 5 | Selection pending | click-worker | `!item_is_weapon` | Selection pending | The ticked item is not a weapon; message txt_TextEntries[0x19dd]. |  | `d2_ShowModalMessageBox` | `d2_RunEquipmentDialog.c:168` |
| 6 | Selection pending | click-worker | `worker_armed` | Selection pending | The worker already carries a weapon; message txt_TextEntries[0x19df]. The scan goes on with the next ticked store slot (continue, not break), so each further ticked weapon slot shows the message again, and the trade cart slots are still scanned. |  | `d2_ShowModalMessageBox` | `d2_RunEquipmentDialog.c:141` |
| 7 | Selection pending | click-worker | `!fits_worker` | Selection pending | This kind of worker may not carry the item; message txt_TextEntries[0x19e0]. |  | `d2_ShowModalMessageBox` | `d2_RunEquipmentDialog.c:164` |
| 8 | Selection pending | click-worker |  | Selection pending | One piece moves from the first ticked store slot to the worker and that slot's count drops by one. The same click then also scans the trade cart slots and can hand out one more piece from the first ticked cart slot, without the armed check. The worker model is updated once the server has answered. | `handed_out++` | `cm_BeginCommandSync` `cm_SendSellObjekt` `d2_SetElementValue` `cm_EndCommandSync` `ch_UpdateHeldObjectAttachment` | `d2_RunEquipmentDialog.c:147` |
| 9 | Selection pending | click-take-back |  | Selection pending | Every ticked gear slot of every worker goes back to the store. | `taken_back++` | `cm_BeginCommandSync` `cm_SendSellObjekt` `cm_EndCommandSync` `ch_UpdateHeldObjectAttachment` | `d2_RunEquipmentDialog.c:222` |
| 10 | Selection pending | right-click |  | Nothing selected | The first right click only clears all ticks. |  | `CountDisplayCounters` `ResetDisplayCounters` `d2_SetElementValue` | `d2_RunEquipmentDialog.c:270` |
| 11 | Nothing selected | right-click |  | Closed | With nothing ticked the right click closes the dialog. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunEquipmentDialog.c:266` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunEquipmentDialog(building) | The game calls this function. |
| `mark-item` | Tick an item in the store grid | The player ticks a store item or a worker's gear slot; a display counter goes up. |
| `click-worker` | Click a worker row | The player clicks the row button of a worker while an item is ticked. |
| `click-take-back` | Left click in the worker window | The player clicks into the worker list after ticking gear slots there (d2_UpdateTrainingRows returned nonzero). |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_blocked` | input | bool | 0 |  | d2_CheckOwnerBlocked(building) is nonzero: the building's master runs the business and the player is told 'X is taking care of that!' (see character-script-flag). |
| `has_store` | input | bool | 1 |  | The building has a container entity of kind 0x2a or 0x116. |
| `item_is_weapon` | input | bool | 1 |  | gm_LookupWeaponSpec(selected item) is nonzero. |
| `worker_armed` | input | bool | 0 |  | gm_GetEquippedCombatGear(worker) reports gear already. |
| `fits_worker` | input | bool | 1 |  | gm_CheckBuildingCategoryForItem(worker, item) is nonzero. |
| `handed_out` | output | int | 0 |  | Weapons moved from the store to a worker. |
| `taken_back` | output | int | 0 |  | Take back requests sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunEquipmentDialog` | C source | RELOC | GOLDTL `0x005c72f0` | [`d2_RunEquipmentDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunEquipmentDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The worker rows and display counters are shared with the Diebesgilde training dialog (d2_TrainingRows, d2_UpdateTrainingRows).
- The trade cart slots are scanned after the store slots with the same rules, except that the armed check is skipped (lines 174 to 206).
- Whether the store grid or the ware grid is drawn depends on the container type and the item definition class 0x11 or 0x05 (lines 118 to 127).
- Loop flags are 0x7d6c6 when mask 0x10000 of main_LoopFlags is set, otherwise 0x677c7. GoldTL and GoldDETL only.
