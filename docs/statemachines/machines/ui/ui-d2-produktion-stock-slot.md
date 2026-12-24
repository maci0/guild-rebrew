# Produktion stock grid slot

Generated from [`data/ui/ui-d2-produktion-stock-slot.json`](../../data/ui/ui-d2-produktion-stock-slot.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Ownership of one of the 16 stock tiles of the Produktion (production) grids. A stored item type claims the first free slot and keeps it while the type stays in storage. The tile elements of a claimed slot are handled by ui-d2-produktion-slot-tile.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-produktion-stock-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 6 | `d2_StockUiSlots[i].x0` |

Reviewed: a second reader compared every transition with the code.

![Produktion stock grid slot](../../svg/ui/ui-d2-produktion-stock-slot.svg)

```mermaid
stateDiagram-v2
    state "0 Free" as s0
    state "Item type id" as s1
    [*] --> s0
    s0 --> s1: refresh [stored]
    s1 --> s1: refresh
    s0 --> s1: sync [stored && ware_kind]
    s1 --> s0: sync [!stored]
    s1 --> s1: sync [stored]
    s1 --> s0: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Free | `0` | initial | x0 is 0: the tile is unused and may be claimed by a new item type. |  |
| Item type id |  | normal | x0 holds the Objekt type. x30 is the stored amount (gm_GetMsgField) and x34 the capacity (gm_GetStorageSlotCapacity). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Free | refresh | `stored` | Item type id | x2c, x30 and x34 are zeroed, then the second loop fills x30 and x34. | `pending = slider != 0` | `gm_QueryEntities` `gm_GetMsgField` `gm_GetStorageSlotCapacity` | `d2_UpdateProduktionSlotGrid:33` |
| 1 | Item type id | refresh |  | Item type id | Refresh the stored amount and the capacity of the claimed type. | `pending = slider != 0` | `gm_QueryEntities` `gm_GetMsgField` `gm_GetStorageSlotCapacity` | `d2_UpdateProduktionSlotGrid:49` |
| 2 | 0 Free | sync | `stored && ware_kind` | Item type id | The ware grid sync also claims the first free slot for a new stored ware type and fills x2c (capacity times the item's field +0x1c, shifted right by 2), x30 and x34 at once. | `pending = slider != 0` | `gm_QueryEntities` `gm_GetStorageSlotCapacity` `gm_GetMsgField` | `d2_SyncWareProduktionSlotGrid:36` |
| 3 | Item type id | sync | `!stored` | 0 Free | The type is no longer in storage: x0 is cleared. | `pending = 0` | `gm_QueryEntities` | `d2_SyncWareProduktionSlotGrid:82` |
| 4 | Item type id | sync | `stored` | Item type id | The type is still stored: the sync refreshes x2c, x30 and x34. | `pending = slider != 0` | `gm_QueryEntities` `gm_GetStorageSlotCapacity` `gm_GetMsgField` | `d2_SyncWareProduktionSlotGrid:44` |
| 5 | Item type id | reset |  | 0 Free | Dialog setup clears all 16 slots and sets their element ids to -1. | `pending = 0` |  | `d2_ResetBuildingUiSlots:47` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | d2_UpdateProduktionSlotGrid() | One grid refresh. |
| `sync` | d2_SyncWareProduktionSlotGrid() | The ware grid sync, which claims and refreshes slots for ware types and releases slots whose type left the storage. |
| `reset` | d2_ResetBuildingUiSlots() | Dialog setup. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `stored` | input | bool | 0 |  | The storage query (container ep+0x14, filter 5) returns an item of this slot's type, or for a free slot a type that has no slot yet. |
| `ware_kind` | input | bool | 1 |  | Sync only: the stored type's Objekt prototype kind is 0x17, or 0x25 when gm_GetBuildingTypeCategory of the building is not 2. Other types go to the trade cart grid d2_TradeCartUiSlots instead. |
| `slider` | input | int | 0 | 0..99 | Value of the slot's control (x10) when that control has kind 0x41. |
| `pending` | output | bool | 0 |  | Return value of d2_UpdateProduktionSlotGrid: some slot has a kind 0x41 control with a nonzero value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateProduktionSlotGrid` | C source | RELOC | GOLDTL `0x00597bb0` | [`d2_UpdateProduktionSlotGrid.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateProduktionSlotGrid.c) |
| `d2_SyncWareProduktionSlotGrid` | C source | RELOC | GOLDTL `0x00595e20` | [`d2_SyncWareProduktionSlotGrid.c`](../../../../src/Develop/Units/d2.v1/d2_SyncWareProduktionSlotGrid.c) |
| `d2_ResetBuildingUiSlots` | C source | RELOC | GOLDTL `0x00594340` | [`d2_ResetBuildingUiSlots.c`](../../../../src/Develop/Units/d2.v1/d2_ResetBuildingUiSlots.c) |

## Notes

- d2_UpdateProduktionSlotGrid never frees a slot. A slot whose type left the storage keeps its id and its last x30 and x34 until d2_SyncWareProduktionSlotGrid or the reset clears it.
- A new type is dropped silently when all 16 slots are claimed (d2_UpdateProduktionSlotGrid:32).
- The function also fills the four lane kinds g_778d4c[i].kind from a constant 17 by 4 table indexed by the byte ep+0x1c (d2_UpdateProduktionSlotGrid:13). That part is a pure lookup.
- Only GOLDTL has a row for d2_UpdateProduktionSlotGrid (RELOC). d2_BuildProduktionSlotGrid claims slots in the same way and was not modelled.
