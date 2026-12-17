# plt_SetPlantMapSlot slot search and write

Generated from [`data/plants/plant-slot-set.json`](../../data/plants/plant-slot-set.json). Do not edit.

[Atlas](../../README.md) / [plants](README.md) / [All systems of the game](../app/game-systems.md) / [Plants overview](plants-overview.md) / [Plant slot lifecycle (Pflanzen map)](plant-slot-lifecycle.md)

One call of plt_SetPlantMapSlot. It looks for a used slot at the map cell, falls back to the first free slot, then writes the plant id and applies the mode. The result is the slot pointer or 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/plant-slot-set)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![plt_SetPlantMapSlot slot search and write](../../svg/plants/plant-slot-set.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Scan for the cell" as s1
    state "Scan for a free slot" as s2
    state "Write id and apply mode" as s3
    state "Slot returned" as s4
    state "Returned 0" as s5
    [*] --> s0
    s0 --> s1: call [tab]
    s0 --> s5: call
    s4 --> s1: call [tab]
    s4 --> s5: call
    s5 --> s1: call [tab]
    s5 --> s5: call
    s1 --> s3: [cell_used]
    s1 --> s2
    s2 --> s3: [free_slot]
    s2 --> s5
    s3 --> s4: [mode == 0 && id != 0]
    s3 --> s4: [mode == 0]
    s3 --> s4
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No call is running. The garden table is unchanged. |  |
| Scan for the cell |  | choice | The plant map is searched for an entry that already describes this garden cell. |  |
| Scan for a free slot |  | choice | The cell has no entry yet, so the first free entry of the plant map is looked for. |  |
| Write id and apply mode |  | choice | The entry is written with the plant type, and depending on the mode its growth stage is set or its 3D model rebuilt. |  |
| Slot returned |  | normal | The garden cell now has its new content and the caller gets the plant entry. map_x, map_y and footprint_width are written. footprint_width is PlantInfo[0x42], or 0 when no info record exists. |  |
| Returned 0 |  | normal | The call changed nothing: the building has no plant table, or all 64 slots are in use. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call | `tab` | Scan for the cell | A caller asks to set the plant at a garden cell and the building has a plant table. | `new_id = 0`<br>`stage_write = 0`<br>`destroyed = 0`<br>`ret = 0` |  | `plt_SetPlantMapSlot.c:31` |
| 1 | Idle | call |  | Returned 0 | The building has no plant table, so nothing can be planted there and the call returns 0. | `ret = 0` |  | `plt_SetPlantMapSlot.c:92` |
| 2 | Slot returned | call | `tab` | Scan for the cell | The next request for the same garden arrives after a successful one. | `new_id = 0`<br>`stage_write = 0`<br>`destroyed = 0`<br>`ret = 0` |  | `plt_SetPlantMapSlot.c:31` |
| 3 | Slot returned | call |  | Returned 0 | A request arrives for a building without a plant table. Nothing can be planted there. | `ret = 0` |  | `plt_SetPlantMapSlot.c:92` |
| 4 | Returned 0 | call | `tab` | Scan for the cell | A new request arrives after a failed one and the building has a plant table. | `new_id = 0`<br>`stage_write = 0`<br>`destroyed = 0`<br>`ret = 0` |  | `plt_SetPlantMapSlot.c:31` |
| 5 | Returned 0 | call |  | Returned 0 | Another request for a building without a plant table fails the same way. | `ret = 0` |  | `plt_SetPlantMapSlot.c:92` |
| 6 | Scan for the cell | automatic | `cell_used` | Write id and apply mode | The cell already holds a plant, so that slot is reused and keeps its slot id. |  |  | `plt_SetPlantMapSlot.c:42` |
| 7 | Scan for the cell | automatic |  | Scan for a free slot | Nothing grows on the cell yet, so the function looks for an unused slot. |  |  | `plt_SetPlantMapSlot.c:45` |
| 8 | Scan for a free slot | automatic | `free_slot` | Write id and apply mode | An unused slot is taken for the cell and gets the next free slot id, which also names its 3D object. | `new_id = 1` |  | `plt_SetPlantMapSlot.c:57` |
| 9 | Scan for a free slot | automatic |  | Returned 0 | The garden is full: all 64 slots hold plants, so the new plant is refused. | `ret = 0` |  | `plt_SetPlantMapSlot.c:54` |
| 10 | Write id and apply mode | automatic | `mode == 0 && id != 0` | Slot returned | Plain planting: the cell gets the plant type as a stage 1 seedling without an owner. | `stage_write = 1`<br>`ret = 1` |  | `plt_SetPlantMapSlot.c:66` |
| 11 | Write id and apply mode | automatic | `mode == 0` | Slot returned | Clearing the cell: the plant is gone, its 3D model is removed and nobody owns the cell any more. | `stage_write = 255`<br>`destroyed = had_object`<br>`ret = 1` | `d3_DestroyObject` | `plt_SetPlantMapSlot.c:69` |
| 12 | Write id and apply mode | automatic |  | Slot returned | Worker claim: the old 3D plant is removed and the _FALL model variant is loaded. The growth stage is left as it is. | `destroyed = had_object`<br>`ret = 1` | `d3_DestroyObject` `init_SetPflanzenMap` | `plt_SetPlantMapSlot.c:81` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | plt_SetPlantMapSlot() | A caller asks to put a plant on one garden cell of a building. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tab` | input | bool | 1 |  | The plant map exists (its table pointer is not null). |
| `cell_used` | input | bool | 0 |  | A slot with the same map_x and map_y and state != 0xff exists. |
| `free_slot` | input | bool | 1 |  | At least one of the 64 slots has state 0xff. |
| `id` | input | int | 1 | 0.. | Plant type to put into the cell; 0 clears the cell. |
| `mode` | input | int | 0 | 0.. | Mode argument. 0 writes the stage, nonzero rebuilds the object. |
| `info` | input | bool | 1 |  | plt_FindPlantInfo(id) returned a record. |
| `had_object` | input | bool | 0 |  | The cell already showed a 3D model before this call, which then has to be removed. |
| `new_id` | output | bool | 0 |  | A new slot id was taken from plt_NextPlantSlotId. |
| `stage_write` | output | int | 0 |  | Value written to slot->state: 1, 255, or 0 for no write. |
| `destroyed` | output | bool | 0 |  | d3_DestroyObject ran on the old object. |
| `ret` | output | bool | 0 |  | 1 when a slot pointer is returned, 0 otherwise. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `plt_SetPlantMapSlot` | C source | RELOC | GOLDTL `0x004bcda0` | [`plt_SetPlantMapSlot.c`](../../../../src/Develop/DieGildeAddOn/auxillary/plt_SetPlantMapSlot.c) |

## Notes

- GOLD.plt_SetPlantMapSlot.c is the same body at GOLD 0x004bc7c0.
