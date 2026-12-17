# Ware lane header of the stock grid

Generated from [`data/ui/ui-d2-produktion-ware-lane-header.json`](../../data/ui/ui-d2-produktion-ware-lane-header.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

The stock grid of the Produktion, trade and equipment panels is split into lanes: four input lanes (d2_WareInputLanes) and two output lanes (d2_WareOutputLanes). Each lane record of 0x14 bytes keeps its position (+0, +4), the slot count last shown (+8), the slot count wanted (+0xc) and the id of its header element (+0x10). d2_SyncWareProduktionSlotGrid sets the wanted count from the building's lane layout; every grid pass creates a missing header with image 0x743, re-images it to 0x741 + count when the count changed, and shows it only while the lane has at least two slots.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-produktion-ware-lane-header)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 9 | `lane.header_id == -1 ? 0 : (lane.shown >= 2 ? 2 : 1)` |

Reviewed: a second reader compared every transition with the code.

![Ware lane header of the stock grid](../../svg/ui/ui-d2-produktion-ware-lane-header.svg)

```mermaid
stateDiagram-v2
    state "No header element" as s0
    state "Header hidden" as s1
    state "Header shown" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: sync
    s0 --> s2: pass [wanted ≥ 2]
    s0 --> s1: pass [wanted ＜ 2]
    s1 --> s2: pass [wanted ≥ 2]
    s1 --> s1: pass [wanted ＜ 2]
    s2 --> s1: pass [wanted ＜ 2]
    s2 --> s2: pass [wanted ≥ 2]
    s1 --> s0: reset
    s2 --> s0: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No header element | `0` | initial | header_id is -1; the next grid pass creates the element. |  |
| Header hidden | `1` | normal | The header exists but the lane holds fewer than two slots, so the element's hide flag is set. |  |
| Header shown | `2` | normal | The lane holds two or more slots. The header is centered over the window and placed in the lane's row, showing image 0x741 + count. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | sync |  | same state | The wanted count is written from the layout tables; the header changes only on the next pass. |  |  | `d2_SyncWareProduktionSlotGrid.c:50` |
| 1 | No header element | pass | `wanted >= 2` | Header shown | The header is created with image 0x743, re-imaged for the lane count because the shown count differs, positioned and shown. | `header_id = 1`<br>`shown = wanted` | `d2_AddElementToWindow` `d2_SetElementImage` | `d2_DrawProduktionSlotGrid.c:61` |
| 2 | No header element | pass | `wanted < 2` | Header hidden | The header is created but hidden because the lane has at most one slot. | `header_id = 1`<br>`shown = wanted` | `d2_AddElementToWindow` | `d2_DrawProduktionSlotGrid.c:61` |
| 3 | Header hidden | pass | `wanted >= 2` | Header shown | The lane grew to two or more slots: the image is set to 0x741 + count and the header is shown. | `shown = wanted` | `d2_SetElementImage` | `d2_DrawProduktionSlotGrid.c:73` |
| 4 | Header hidden | pass | `wanted < 2` | Header hidden | The header stays hidden; its image is still updated when the count changed. | `shown = wanted` |  | `d2_DrawProduktionSlotGrid.c:97` |
| 5 | Header shown | pass | `wanted < 2` | Header hidden | The lane shrank below two slots and the header is hidden. | `shown = wanted` | `d2_SetElementImage` | `d2_DrawProduktionSlotGrid.c:97` |
| 6 | Header shown | pass | `wanted >= 2` | Header shown | The header is repositioned; it is re-imaged only when the count differs from the shown one. | `shown = wanted` |  | `d2_DrawProduktionSlotGrid.c:92` |
| 7 | Header hidden | reset |  | No header element | A panel opens: the lane forgets its header id so the next pass creates a new element in the new form. | `header_id = -1`<br>`shown = -1` |  | `d2_ResetBuildingUiSlots.c:48` |
| 8 | Header shown | reset |  | No header element | Same as from hidden; the old element is not destroyed here. | `header_id = -1`<br>`shown = -1` |  | `d2_ResetBuildingUiSlots.c:48` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `reset` | d2_ResetBuildingUiSlots() | Called when the trade, trade inventory or equipment panel opens. |
| `sync` | d2_SyncWareProduktionSlotGrid(building, storage) | Copies the lane layout of the current storage object into the wanted counts. |
| `pass` | grid pass | d2_DrawProduktionSlotGrid, d2_LayoutProduktionSlotGrid (input lanes) or d2_RefreshWorkshopInventoryGrids (input and output lanes) runs. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `header_id` | internal | int | -1 |  | Lane +0x10, the GUI element id of the lane header, -1 while none exists. |
| `shown` | internal | int | -1 |  | Lane +8, the slot count the header image was last set for. The reset writes -1 for input lanes and 0 for output lanes. |
| `wanted` | input | int | 0 | 0..4 | Lane +0xc, the slot count of the lane, taken from the building's input layout (+0x1c) or output layout (+0x1d) by d2_SyncWareProduktionSlotGrid. The tables hold 0, 2, 3 or 4. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_DrawProduktionSlotGrid` | C source | RELOC | GOLDTL `0x00597940` | [`d2_DrawProduktionSlotGrid.c`](../../../../src/Develop/Units/d2.v1/d2_DrawProduktionSlotGrid.c) |
| `d2_LayoutProduktionSlotGrid` | C source | RELOC | GOLDTL `0x00596b10` | [`d2_LayoutProduktionSlotGrid.c`](../../../../src/Develop/Units/d2.v1/d2_LayoutProduktionSlotGrid.c) |
| `d2_RefreshWorkshopInventoryGrids` | C source | SIZE_MISMATCH | GOLDTL `0x005963f0` | [`d2_RefreshWorkshopInventoryGrids.c`](../../../../src/Develop/Units/d2.v1/d2_RefreshWorkshopInventoryGrids.c) |
| `d2_DrawProduktionSlotGrid` | C source | RELOC | GOLD `0x0058f370` | [`GOLD.d2_DrawProduktionSlotGrid.c`](../../../../src/Develop/Units/d2.v1/GOLD.d2_DrawProduktionSlotGrid.c) |
| `d2_SyncWareProduktionSlotGrid` | C source | RELOC | GOLDTL `0x00595e20` | [`d2_SyncWareProduktionSlotGrid.c`](../../../../src/Develop/Units/d2.v1/d2_SyncWareProduktionSlotGrid.c) |
| `d2_ResetBuildingUiSlots` | C source | RELOC | GOLDTL `0x00594340` | [`d2_ResetBuildingUiSlots.c`](../../../../src/Develop/Units/d2.v1/d2_ResetBuildingUiSlots.c) |

## Notes

- The input lane pass in d2_DrawProduktionSlotGrid and d2_LayoutProduktionSlotGrid uses a row pitch of resource height + 0x23 and + 0x16; d2_RefreshWorkshopInventoryGrids uses + 0x16 and places the output lanes 0xb6 pixels lower.
- d2_ResetBuildingUiSlots sets the shown count of output lanes to 0 and of input lanes to -1, so a new output header with a wanted count of 0 keeps image 0x743 while an input header is re-imaged to 0x741.
- The reset only overwrites the header id; destroying the old element is left to the form teardown. That the form teardown destroys it was not traced.
- The tile placement after the lane pass walks the 16 stock tiles lane by lane, skipping lanes with fewer than one slot (d2_DrawProduktionSlotGrid.c:107).
