# Plant slot command executor

Generated from [`data/plants/plant-slot-command.json`](../../data/plants/plant-slot-command.json). Do not edit.

[Atlas](../../README.md) / [plants](README.md) / [All systems of the game](../app/game-systems.md) / [Plants overview](plants-overview.md) / [Plant slot lifecycle (Pflanzen map)](plant-slot-lifecycle.md)

plt_ExecutePlantSlotCommand applies one plant command record to the plant map of the target building. The mode byte (cmd+0x1c) and the owner field (cmd+0x1d) select between claim, release and plain set, and the result record gets status 1 (done) or 2 (failed).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/plant-slot-command)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 7 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Plant slot command executor](../../svg/plants/plant-slot-command.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Route by mode and owner" as s1
    state "Set slot" as s2
    state "Slot already owned" as s3
    state "Owner released or no match" as s4
    state "Status 1" as s5
    state "Status 2" as s6
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: command [entity]
    any_state --> s6: command
    s1 --> s3: [mode != 0 && rec && rec_owner != -1]
    s1 --> s4: [mode == 0 && cmd_owner != -1]
    s1 --> s2
    s2 --> s5: [(!info || mode != 0 || zone_ok) && slot]
    s2 --> s6
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No plant command is being executed. |  |
| Route by mode and owner |  | choice | The garden building exists. The mode byte and the owner field decide whether a worker claims a plant, releases one, or a plant is set or removed. |  |
| Set slot |  | choice | The plant is written into the map cell named by the command. A known plant type without a claim gets here only when plt_CheckZoneAvailability found the cell and its footprint unused, so planting never replaces a used cell; an unknown type (id 0, clearing) or a claim skips that check. |  |
| Slot already owned |  | normal | Another worker already holds the plant, so the command is turned away. Returns 1 and leaves the result record untouched. |  |
| Owner released or no match |  | normal | Status 1 is reported whether or not a slot matched the owner. |  |
| Status 1 |  | normal | The command took effect. The reply tells the sender it is done and carries the slot. |  |
| Status 2 |  | normal | The command could not be carried out. The reply tells the sender it failed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | command | `entity` | Route by mode and owner | A plant command for an existing garden building arrives from the command queue. | `status = 0`<br>`ret = 0` |  | `plt_ExecutePlantSlotCommand.c:37` |
| 1 | any state | command |  | Status 2 | The building whose garden the command names does not exist, so the command fails. | `status = 2`<br>`ret = 0` |  | `plt_ExecutePlantSlotCommand.c:114` |
| 2 | Route by mode and owner | automatic | `mode != 0 && rec && rec_owner != -1` | Slot already owned | A worker tries to claim a plant that another worker already holds. The command is rejected so the caller can retry later. | `ret = 1` |  | `plt_ExecutePlantSlotCommand.c:57` |
| 3 | Route by mode and owner | automatic | `mode == 0 && cmd_owner != -1` | Owner released or no match | A worker gives up his claim. If the plant really belongs to him its model is rebuilt and it has no owner afterwards. | `status = 1` | `d3_DestroyObject` `init_SetPflanzenMap` | `plt_ExecutePlantSlotCommand.c:82` |
| 4 | Route by mode and owner | automatic |  | Set slot | Neither a blocked claim nor a release: the command plants, removes or claims the plant at the cell. |  |  | `plt_ExecutePlantSlotCommand.c:87` |
| 5 | Set slot | automatic | `(!info \|\| mode != 0 \|\| zone_ok) && slot` | Status 1 | The plant stands in its cell and belongs to the building. When the command claims it, the named worker becomes its owner. | `status = 1` | `plt_SetPlantMapSlot` | `plt_ExecutePlantSlotCommand.c:104` |
| 6 | Set slot | automatic |  | Status 2 | Cell not available for a known plant type, or the table is full. | `status = 2` |  | `plt_ExecutePlantSlotCommand.c:114` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `command` | plt_ExecutePlantSlotCommand(cmd, result) | One plant command is executed for a building's garden. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `entity` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, cmd+0x14) found the building. |
| `info` | input | bool | 1 |  | plt_FindPlantInfo(cmd+0x1a) found the plant type. |
| `zone_ok` | input | bool | 1 |  | plt_CheckZoneAvailability returned nonzero for the cell and footprint. |
| `mode` | input | int | 0 | 0..255 | What the command does with the plant (command byte +0x1c): 0 releases it or sets it without a worker, nonzero claims it for a worker. |
| `cmd_owner` | input | int | -1 |  | Worker named in the command as owner of the plant (cmd+0x1d); -1 means none is named. |
| `rec` | input | bool | 0 |  | plt_FindRecord found a used slot at the cell. |
| `rec_owner` | input | int | -1 |  | Worker who owns the plant now (slot field +0x10). |
| `slot` | input | bool | 1 |  | plt_SetPlantMapSlot found or created a plant entry for the map cell. |
| `status` | output | int | 0 |  | result[0]: 1 done, 2 failed. 0 here means the result was not written. |
| `ret` | output | int | 0 |  | Function result. 1 only on the busy exit. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `plt_ExecutePlantSlotCommand` | C source | RELOC | GOLDTL `0x004ca0c0` | [`plt_ExecutePlantSlotCommand.c`](../../../../src/Develop/DieGildeAddOn/auxillary/plt_ExecutePlantSlotCommand.c) |

## Notes

- GOLD 0x004c9520 and GOLDDETL 0x004b78a0 share this body.
- The d3 scene context of the building is selected around each object change and the previous context (g_633444) restored afterwards.
