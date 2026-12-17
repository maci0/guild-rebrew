# Plant model load (init_SetPflanzenMap)

Generated from [`data/plants/plant-model-select.json`](../../data/plants/plant-model-select.json). Do not edit.

[Atlas](../../README.md) / [plants](README.md) / [All systems of the game](../app/game-systems.md) / [Plants overview](plants-overview.md) / [Plant slot lifecycle (Pflanzen map)](plant-slot-lifecycle.md)

init_SetPflanzenMap loads the 3D object for one plant slot. The file name is built from the plant name and the model stage, with the _FALL suffix when the mode argument is nonzero, and the object is placed on the floor cell of the slot.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/plant-model-select)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 6 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Plant model load (init_SetPflanzenMap)](../../svg/plants/plant-model-select.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Build file name" as s1
    state "Load object" as s2
    state "Load failed" as s3
    state "Loaded, not placed" as s4
    state "Loaded and placed" as s5
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: call
    s1 --> s2: [mode == 0]
    s1 --> s2
    s2 --> s3: [!load_ok]
    s2 --> s4: [!floor]
    s2 --> s5
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No model load is running for the slot. |  |
| Build file name |  | choice | The plant's model file is chosen from its name, its growth stage and whether the normal or the _FALL look is wanted. |  |
| Load object |  | choice | The 3D object file is loaded from the vegetation group directory. |  |
| Load failed |  | normal | Reports "init_SetPflanzenMap(): Could not load 3D-Objekt-roup '%s'..." through ReportClientMessage. Slot +0x14 is not written. |  |
| Loaded, not placed |  | normal | The plant model is loaded, but it stays at its default position. Slot +0x14 is set, the object name gets the suffix _ID<slot id> and object +0x224 is set to 1. No floor is active, so no position is set. |  |
| Loaded and placed |  | normal | Position is the floor origin (+0x50) plus map_x times the +0x60 axis, map_y times the +0x70 axis and the floor height byte of the cell times the +0x80 axis. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | call |  | Build file name | A plant needs its 3D object: after planting, after a round update, or when a worker claims or releases it. The growth stage is divided by the plant's stage divisor to pick one of the model files, never below model 1. | `model_stage = max(1, stage / divisor)` |  | `0x004bcf50` |
| 1 | Build file name | automatic | `mode == 0` | Load object | "%svegetation/*pfl_%s_0%i.ogr" | `fall = 0` |  | `0x004bcf6d` |
| 2 | Build file name | automatic |  | Load object | "%svegetation/*pfl_%s_0%i_FALL.ogr" | `fall = 1` |  | `0x004bcf8a` |
| 3 | Load object | automatic | `!load_ok` | Load failed | The model file is missing or broken. The player gets an error message and the plant stays invisible. |  | `d3_LoadObjectFile` `ReportClientMessage` | `0x004bcfbf` |
| 4 | Load object | automatic | `!floor` | Loaded, not placed | The model loaded but no building floor is active, so the plant object is not moved to its cell. |  | `d3_LoadObjectFile` | `0x004bd037` |
| 5 | Load object | automatic |  | Loaded and placed | The model loaded and is placed on its garden cell at the height of the floor there. It becomes clickable (pick mask 1). |  | `d3_LoadObjectFile` `d3_SetNodePosition` | `0x004bd12f` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | init_SetPflanzenMap(slot, mode) | The game needs the 3D object of one plant refreshed, after planting, growth, or a change of worker. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 0 | 0.. | Second argument. Nonzero selects the _FALL file. |
| `stage` | input | int | 1 | -1..127 | Growth stage of the plant (slot byte +0xd, signed). |
| `divisor` | input | int | 1 | 1..255 | Growth stages that share one 3D model (plant info byte +0x43). |
| `load_ok` | input | bool | 1 |  | The 3D model file of the plant could be loaded. |
| `floor` | input | bool | 1 |  | The floor pointer at 0x6b8300 is not null. |
| `model_stage` | output | int | 0 |  | Digit used in the file name: max(1, stage / divisor). |
| `fall` | output | bool | 0 |  | The model with the _FALL suffix is used. What this variant shows was not established from the code. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `init_SetPflanzenMap` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004bcf20` | [`init_SetPflanzenMap.c`](../../../../src/Develop/DieGildeAddOn/auxillary/init_SetPflanzenMap.c) |

## Notes

- The C body has status SIZE_MISMATCH, so the transitions were read from GOLDTL 0x004bcf20. The native control flow agrees with the C body.
- GOLDDETL 0x004aada0 is the German twin. It reads the floor pointer from 0x661620.
- The function does not check the PlantInfo pointer before reading +0x43.
