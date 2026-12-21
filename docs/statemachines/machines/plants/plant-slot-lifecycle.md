# Plant slot lifecycle (Pflanzen map)

Generated from [`data/plants/plant-slot-lifecycle.json`](../../data/plants/plant-slot-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [plants](README.md) / [All systems of the game](../app/game-systems.md) / [Plants overview](plants-overview.md)

One of the 64 plant slots (0x18 bytes each) in a garden building's Pflanzen map (plant map). The byte at +0xd is 0xff for a free slot and otherwise the growth stage. The stage starts at 1 when a plant is set, rises by one per round update up to the plant's maximum, and returns to 0xff when the slot is cleared.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/plant-slot-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 3 | 17 | `PLANT_SLOT.state (+0xd)` |

Reviewed: a second reader compared every transition with the code.

![Plant slot lifecycle (Pflanzen map)](../../svg/plants/plant-slot-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "0xff Free slot" as s0
    state "1..max-1 Growing" as s1
    state "max Fully grown" as s2
    [*] --> s0
    s0 --> s2: set-plant [max_stage ≤ 1]
    s0 --> s1: set-plant
    s0 --> s0: set-mode
    s0 --> s0: set-empty
    s1 --> s2: set-plant [max_stage ≤ 1]
    s1 --> s1: set-plant
    s2 --> s1: set-plant [max_stage ＞ 1]
    s2 --> s2: set-plant
    s1 --> s0: set-empty
    s2 --> s0: set-empty
    s1 --> s1: set-mode [owner == -1]
    s2 --> s2: set-mode [owner == -1]
    s1 --> s1: release [owner == worker]
    s2 --> s2: release [owner == worker]
    s1 --> s2: round-update [stage + 1 ≥ max_stage]
    s1 --> s1: round-update
    s2 --> s2: round-update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0xff Free slot | `0xff` | initial | The slot is skipped by every lookup and by plt_UpdatePlantStages. |  |
| 1..max-1 Growing |  | normal | stage is below PlantInfo[0x44]. |  |
| max Fully grown |  | normal | stage has reached PlantInfo[0x44]. Round updates no longer change it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0xff Free slot | set-plant | `max_stage <= 1` | max Fully grown | A plant type that has only one growth stage is planted on an empty garden cell and is fully grown at once. | `stage = 1`<br>`owner = -1`<br>`next_slot_id++` |  | `plt_SetPlantMapSlot.c:57` |
| 1 | 0xff Free slot | set-plant |  | 1..max-1 Growing | A seedling is planted in an empty garden cell. First free slot is taken and gets a new slot id. The stage is set to 1 at line 66. No object is loaded here. Returns 0 without a change when all 64 slots are used (line 54). | `stage = 1`<br>`owner = -1`<br>`next_slot_id++` |  | `plt_SetPlantMapSlot.c:57` |
| 2 | 0xff Free slot | set-mode |  | 0xff Free slot | A worker claims an empty garden cell before anything grows on it. A free slot is allocated but line 63 skips the stage write, so +0xd stays 0xff while id, cell and object are set. plt_ExecutePlantSlotCommand.c:106 then stores the owner. | `next_slot_id++`<br>`has_object = 1`<br>`fall_model = 1`<br>`owner = worker` | `init_SetPflanzenMap` | `plt_SetPlantMapSlot.c:81` |
| 3 | 0xff Free slot | set-empty |  | 0xff Free slot | A free slot is allocated and immediately marked 0xff again. Only the slot id counter advances. | `next_slot_id++` |  | `plt_SetPlantMapSlot.c:69` |
| 4 | 1..max-1 Growing | set-plant | `max_stage <= 1` | max Fully grown | A one-stage plant type replaces a growing plant. Its stage 1 is already its last stage, so it counts as fully grown. | `stage = 1`<br>`owner = -1` |  | `plt_SetPlantMapSlot.c:66` |
| 5 | 1..max-1 Growing | set-plant |  | 1..max-1 Growing | Another plant is put where one already grows. The cell already has a slot (lines 33 to 42). The plant id is replaced and the stage restarts at 1. The old object is kept. | `stage = 1`<br>`owner = -1` |  | `plt_SetPlantMapSlot.c:66` |
| 6 | max Fully grown | set-plant | `max_stage > 1` | 1..max-1 Growing | The player plants a new plant on a cell that already holds a fully grown one. The new plant starts again as a seedling. | `stage = 1`<br>`owner = -1` |  | `plt_SetPlantMapSlot.c:66` |
| 7 | max Fully grown | set-plant |  | max Fully grown | Replanting a one-stage plant type: it stays fully grown. | `stage = 1`<br>`owner = -1` |  | `plt_SetPlantMapSlot.c:66` |
| 8 | 1..max-1 Growing | set-empty |  | 0xff Free slot | The cell is cleared (plant removed or harvested away). The 3D plant disappears and the slot can be reused. | `stage = 255`<br>`owner = -1`<br>`has_object = 0`<br>`fall_model = 0` | `d3_DestroyObject` | `plt_SetPlantMapSlot.c:69` |
| 9 | max Fully grown | set-empty |  | 0xff Free slot | A fully grown plant is removed from the garden. The 3D plant disappears and the slot can be reused. | `stage = 255`<br>`owner = -1`<br>`has_object = 0`<br>`fall_model = 0` | `d3_DestroyObject` | `plt_SetPlantMapSlot.c:69` |
| 10 | 1..max-1 Growing | set-mode | `owner == -1` | 1..max-1 Growing | A worker claims a plant that nobody else is working on. plt_ExecutePlantSlotCommand.c:55 returns 1 before this call when the slot already has an owner. | `has_object = 1`<br>`fall_model = 1`<br>`owner = worker` | `d3_DestroyObject` `init_SetPflanzenMap` | `plt_SetPlantMapSlot.c:81` |
| 11 | max Fully grown | set-mode | `owner == -1` | max Fully grown | A worker claims the fully grown plant: the plant shows its _FALL model, the tree while it is being felled, and the worker is recorded as its owner so no second worker takes it. | `has_object = 1`<br>`fall_model = 1`<br>`owner = worker` | `d3_DestroyObject` `init_SetPflanzenMap` | `plt_SetPlantMapSlot.c:81` |
| 12 | 1..max-1 Growing | release | `owner == worker` | 1..max-1 Growing | The worker that held the growing plant lets go of it. The plant shows its normal model again and can be claimed by another worker. | `owner = -1`<br>`has_object = 1`<br>`fall_model = 0` | `d3_DestroyObject` `init_SetPflanzenMap` | `plt_ExecutePlantSlotCommand.c:74` |
| 13 | max Fully grown | release | `owner == worker` | max Fully grown | The worker that held the fully grown plant lets go of it. The plant shows its normal model again. | `owner = -1`<br>`has_object = 1`<br>`fall_model = 0` | `d3_DestroyObject` `init_SetPflanzenMap` | `plt_ExecutePlantSlotCommand.c:74` |
| 14 | 1..max-1 Growing | round-update | `stage + 1 >= max_stage` | max Fully grown | A game round passes and the plant reaches its last growth stage. Its 3D model is reloaded for the new stage. | `stage++`<br>`has_object = 1`<br>`fall_model = 0` | `d3_DestroyObject` `d3_ShowPflanzenMapEntries` | `plt_UpdatePlantStages.c:37` |
| 15 | 1..max-1 Growing | round-update |  | 1..max-1 Growing | Every used slot loses its object and d3_ShowPflanzenMapEntries reloads it with mode 0, so the normal model comes back even when the slot showed the _FALL model. | `stage++`<br>`has_object = 1`<br>`fall_model = 0` | `d3_DestroyObject` `d3_ShowPflanzenMapEntries` | `plt_UpdatePlantStages.c:37` |
| 16 | max Fully grown | round-update |  | max Fully grown | A game round passes for a fully grown plant. It does not grow further; only its 3D model is reloaded. | `has_object = 1`<br>`fall_model = 0` | `d3_DestroyObject` `d3_ShowPflanzenMapEntries` | `plt_UpdatePlantStages.c:36` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set-plant` | plt_SetPlantMapSlot(id != 0, mode 0) | A plant of the given type is put into a cell of the plant map. |
| `set-empty` | plt_SetPlantMapSlot(id 0, mode 0) | A cell of the plant map is cleared, so nothing grows there any more. |
| `set-mode` | plt_SetPlantMapSlot(mode != 0) | Rebuild the slot object as the _FALL model and let the command store the worker as owner. |
| `release` | plt_ExecutePlantSlotCommand(mode 0, owner match) | The command names the worker that owns the slot. The normal model is restored and the owner cleared. |
| `round-update` | plt_UpdatePlantStages() | Called once per round for every building of type 0x1e by gm_RunRoundUpdate. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `max_stage` | input | int | 4 | 1..127 | PlantInfo byte +0x44: the highest growth stage of this plant type. |
| `stage` | output | int | 255 | 0..255 | Slot byte +0xd. 255 (0xff) means the slot is free. |
| `owner` | output | int | -1 |  | Slot dword +0x10. -1 means no worker holds the plant. plt_ExecutePlantSlotCommand writes the worker id here. |
| `worker` | input | int | 7 | 0.. | Owner id carried by the command (cmd+0x1d). |
| `has_object` | output | bool | 0 |  | The plant in this map cell has a loaded 3D model (slot +0x14), so it can be seen and clicked. |
| `fall_model` | output | bool | 0 |  | The loaded object is the _FALL model variant (init_SetPflanzenMap mode != 0), the tree while it is being felled. |
| `next_slot_id` | internal | int | 1 |  | plt_NextPlantSlotId. Incremented each time a free slot is taken. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `plt_SetPlantMapSlot` | C source | RELOC | GOLDTL `0x004bcda0` | [`plt_SetPlantMapSlot.c`](../../../../src/Develop/DieGildeAddOn/auxillary/plt_SetPlantMapSlot.c) |
| `plt_UpdatePlantStages` | C source | RELOC | GOLDTL `0x004bceb0` | [`plt_UpdatePlantStages.c`](../../../../src/Develop/DieGildeAddOn/auxillary/plt_UpdatePlantStages.c) |
| `plt_ExecutePlantSlotCommand` | C source | RELOC | GOLDTL `0x004ca0c0` | [`plt_ExecutePlantSlotCommand.c`](../../../../src/Develop/DieGildeAddOn/auxillary/plt_ExecutePlantSlotCommand.c) |
| `d3_ShowPflanzenMapEntries` | C source | RELOC | GOLDTL `0x004bd150` | [`d3_ShowPflanzenMapEntries.c`](../../../../src/Develop/Units/d3/d3_ShowPflanzenMapEntries.c) |
| `plt_SetPlantMap` | C source | EXACT | SERVER `0x100150a0` | [`plant.c`](../../../../src/Develop/DieGildeAddOn/auxillary/plant.c) |

## Sub-machines

- [Plant model load (init_SetPflanzenMap)](plant-model-select.md): init_SetPflanzenMap loads the 3D object for one plant slot. The file name is built from the plant name and the model stage, with the _FALL suffix when the mode argument is nonzero, and the object is placed on the floor cell of the slot.
- [Plant slot command executor](plant-slot-command.md): plt_ExecutePlantSlotCommand applies one plant command record to the plant map of the target building. The mode byte (cmd+0x1c) and the owner field (cmd+0x1d) select between claim, release and plain set, and the result record gets status 1 (done) or 2 (failed).
- [plt_SetPlantMapSlot slot search and write](plant-slot-set.md): One call of plt_SetPlantMapSlot. It looks for a used slot at the map cell, falls back to the first free slot, then writes the plant id and applies the mode. The result is the slot pointer or 0.

## Notes

- The owner field is modelled as a variable, not as states, because it is independent of the growth stage.
- plt_ExecutePlantSlotCommand is the only caller of plt_SetPlantMapSlot. With mode 0 and a known plant type it calls it only when plt_CheckZoneAvailability returns 1, which needs the cell unused (plant.c:175), so the set-plant transitions from growing and grown are not reached through the command; they describe plt_SetPlantMapSlot alone.
- Two more writers set the stage outside these transitions: building creation for type 0x1e (gm_CreateBuildingEntity.c:224-228, gm_AllocGebaeude) allocates the 64 slots and marks them all free (0xff), and ls_LoadClientBuildingEntityState.c:183 reads the stage of every slot from the save game and clears +0x14, so d3_ShowPflanzenMapEntries reloads the objects.
- has_object assumes d3_LoadObjectFile succeeds. On failure init_SetPflanzenMap leaves +0x14 at 0 (see plant-model-select).
- d2_HandleErnten (harvest click, GOLDDETL 0x005a7c10) only offers the harvest order when stage > 1 or gm_AllEntitiesControllable is set. It reads the slot and does not write it.
- GOLD has the same plt_SetPlantMapSlot body at 0x004bc7c0. The SERVER and SERVERDE builds have no 3D object: plt_SetPlantMap in plant.c performs the same slot search and the same stage writes (1 or 0xff) with the separate counter plt_NextDynamicMapEntryId and skips the stage write when its last argument is nonzero.
- The _FALL model (mode != 0) is the tree while it is being felled. The command stores a worker id as owner at the same time.
