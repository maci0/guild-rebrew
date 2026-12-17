# Goods list row

Generated from [`data/ui/ui-d2-goods-list-row.json`](../../data/ui/ui-d2-goods-list-row.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Trade and inventory dialogs](map-ui-goods.md)

One of the 16 rows of the goods list that the money exchange, Geldleihe exchange, money info and player stats dialogs keep for a goods store. Each row holds an icon element with an amount slider, a label element, the goods type (key), the amount chosen on the slider and the amount in store. d2_PopulateInventoryGrid claims a free row for every goods type in the store, refreshes the amount and label, frees a row when its goods are gone, and in selection mode lets only one row hold a chosen amount. After any row was claimed or freed d2_LayoutEntityList sorts the rows by name.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-goods-list-row)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 7 | `row.key == 0 ? 0 : (row.ent != 0 ? 2 : 1)` |

Reviewed: a second reader compared every transition with the code.

![Goods list row](../../svg/ui/ui-d2-goods-list-row.svg)

```mermaid
stateDiagram-v2
    state "Free" as s0
    state "Shown" as s1
    state "Amount chosen" as s2
    [*] --> s0
    s0 --> s1: populate [new_type]
    s1 --> s1: populate [in_store != 0 && ent == 0]
    s1 --> s2: populate [in_store != 0 && ent != 0]
    s2 --> s2: populate [in_store != 0 && ent != 0]
    s2 --> s1: populate [in_store != 0 && ent == 0]
    s1 --> s0: populate [in_store == 0]
    s2 --> s0: populate [in_store == 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free | `0` | initial | key is 0 and both element ids are -1. |  |
| Shown | `1` | normal | The row shows a goods type with its amount and name; no amount is chosen. |  |
| Amount chosen | `2` | normal | The slider of the row is not 0. In selection mode the row's goods go on the cursor counter, every other row is disabled and the pass returns this row's index. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free | populate | `new_type` | Shown | The row is claimed for the goods type: an icon field (image key + 0xdf) and a label are created at row height 76, the icon is disabled in selection mode until the enable pass, and the list is re-sorted. | `key = 1` | `d2_AddWindowField` `d2_ShowTxt` `d2_SetElementFont` `d2_LayoutEntityList` | `d2_PopulateInventoryGrid.c:85` |
| 1 | Shown | populate | `in_store != 0 && ent == 0` | Shown | The slider range is set to 0 to the stored amount and the label to amount and goods name. |  | `d2_SetElementValue` `d2_SetLabelText` | `d2_PopulateInventoryGrid.c:132` |
| 2 | Shown | populate | `in_store != 0 && ent != 0` | Amount chosen | The player moved the slider. In selection mode the goods are shown at the cursor with the chosen amount and all other rows are disabled. |  | `d2_SetElementValue` `d2_SetLabelText` `d2_AddDisplayCounter` `d2_SetElementEnabled` | `d2_PopulateInventoryGrid.c:149` |
| 3 | Amount chosen | populate | `in_store != 0 && ent != 0` | Amount chosen | The chosen amount stays; in selection mode the other rows stay disabled after the enable pass at the start re-enabled them. |  |  | `d2_PopulateInventoryGrid.c:149` |
| 4 | Amount chosen | populate | `in_store != 0 && ent == 0` | Shown | The slider is back at 0; in selection mode every row is enabled again. |  | `d2_SetElementEnabled` | `d2_PopulateInventoryGrid.c:118` |
| 5 | Shown | populate | `in_store == 0` | Free | The goods are gone from the store: label and icon are destroyed, the row is cleared and the list is re-sorted. | `key = 0` | `d2_DestroyElement` `d2_LayoutEntityList` | `d2_PopulateInventoryGrid.c:141` |
| 6 | Amount chosen | populate | `in_store == 0` | Free | The row is freed, but the slider value read before the destroy is still used: in selection mode a counter with image 0xdf (key 0) and the old amount is added and the freed row's index is returned. | `key = 0` | `d2_DestroyElement` `d2_AddDisplayCounter` `d2_LayoutEntityList` | `d2_PopulateInventoryGrid.c:141` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `populate` | d2_PopulateInventoryGrid(list, rows, form, page, sel) | Called by the dialog loops each frame or after a change; returns the index of the selected row or -1. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `key` | internal | int | 0 |  | Row +0xc, the goods type shown, 0 for a free row. |
| `ent` | input | int | 0 |  | Row +0x14, the amount chosen on the icon's slider, read each pass with d2_GetControlValue. Freeing a row does not clear it. |
| `in_store` | input | int | 0 | 0.. | Trade units of this goods type in the store (gm_AmountToTradeUnits of the stored quantity), 0 when the store has none. |
| `new_type` | input | bool | 0 |  | The store holds a goods type no row shows yet and this is the first free row. |
| `sel` | input | bool | 0 |  | Selection mode argument: only one row may hold a chosen amount and its goods are put on the cursor counter. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_PopulateInventoryGrid` | C source | RELOC | GOLDTL `0x005a5440` | [`d2_PopulateInventoryGrid.c`](../../../../src/Develop/Units/d2.v1/d2_PopulateInventoryGrid.c) |
| `d2_LayoutEntityList` | C source | SIZE_MISMATCH | GOLDTL `0x005a51c0` | [`d2_LayoutEntityList.c`](../../../../src/Develop/Units/d2.v1/d2_LayoutEntityList.c) |

## Notes

- When all 16 rows are in use a new goods type gets no row, but the pass still counts as changed and re-sorts the list.
- d2_LayoutEntityList is a SIZE_MISMATCH match; the sort order (the town's own good first as "AAAAAAAAA", empty rows last as "ZZZZZZZZZ", others ascending by name, swap when the inlined strcmp returns 1) was checked in GOLDTL native code at 0x005a5256, 0x005a527d and 0x005a5351, and the rows are then placed 0x4c apart by d2_PositionControl (0x005a53f3).
- Callers: d2_RunGeldleiheWechselDialog, d2_ShowMoneyExchangeDialog, d2_RunGeldInfoDialog and d2_OpenPlayerStats.
