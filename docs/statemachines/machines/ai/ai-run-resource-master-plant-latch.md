# Field planting latch

Generated from [`data/ai/ai-run-resource-master-plant-latch.json`](../../data/ai/ai-run-resource-master-plant-latch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md) / [Raw material Meister production pass](ai-run-resource-master.md)

Bit 0x20 of meister->f_1b4 limits planting in a category 0xb building to one round per odd game hour. Passes in even hours clear the bit. The check is only reached when the pass has free workers and tasks.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-resource-master-plant-latch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 6 | `meister->f_1b4 & 0x20` |

Reviewed: a second reader compared every transition with the code.

![Field planting latch](../../svg/ai/ai-run-resource-master-plant-latch.svg)

```mermaid
stateDiagram-v2
    state "Bit 0x20 clear" as s0
    state "Bit 0x20 set" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: pass [!category_b || !gate_open]
    s1 --> s1: pass [!category_b || !gate_open]
    any_state --> s0: pass [hour % 2 == 0]
    s1 --> s1: pass
    s0 --> s0: pass [!scene_ok]
    s0 --> s1: pass
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Bit 0x20 clear | `0` | initial | The Meister may plant in the next odd hour pass. |  |
| Bit 0x20 set | `0x20` | normal | Planting was done in this odd hour. Further passes in the hour do not plant. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Bit 0x20 clear | pass | `!category_b \|\| !gate_open` | Bit 0x20 clear | The check is not reached or the building has no fields. | `orders_sent = 0`<br>`aborted = 0` |  | `0x0047ffbf` |
| 1 | Bit 0x20 set | pass | `!category_b \|\| !gate_open` | Bit 0x20 set | The check is not reached, so the bit stays set. | `orders_sent = 0`<br>`aborted = 0` |  | `0x0047ff70` |
| 2 | any state | pass | `hour % 2 == 0` | Bit 0x20 clear | Even hour: the bit is cleared. | `orders_sent = 0`<br>`aborted = 0` |  | `0x0047ffed` |
| 3 | Bit 0x20 set | pass |  | Bit 0x20 set | Odd hour and already planted: nothing happens. | `orders_sent = 0`<br>`aborted = 0` |  | `0x0047fffc` |
| 4 | Bit 0x20 clear | pass | `!scene_ok` | Bit 0x20 clear | The scene record is missing. The function returns before setting the bit. | `orders_sent = 0`<br>`aborted = 1` |  | `0x00480024` |
| 5 | Bit 0x20 clear | pass |  | Bit 0x20 set | Odd hour: up to 4 planting orders for one random crop are sent and the bit is set. Without a drawn crop the bit is set with no orders. | `orders_sent = crop_drawn ? min(free_cells, 4) : 0`<br>`aborted = 0` | `plt_FindPlantInfo` `plt_CheckZoneAvailability` `cm_SendChainRecordLookup` | `0x0048017b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pass` | ai_RunResourceMaster pass | One planning pass of the Meister. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `category_b` | input | bool | 1 |  | The building prototype category is 0xb. |
| `gate_open` | input | bool | 1 |  | The pass has at least one free worker and one task, so it reaches the planting check. |
| `hour` | input | int | 9 | 0..23 | Current game hour. |
| `scene_ok` | input | bool | 1 |  | The building has a scene record with its field grid. |
| `free_cells` | input | int | 6 | 0..64 | Free cells of the plantable zone that pass plt_CheckZoneAvailability. |
| `crop_drawn` | input | bool | 1 |  | The random draws hit a plan row of object kind 0x17. |
| `orders_sent` | output | int | 0 |  | Planting orders sent with cm_SendChainRecordLookup in this pass, at most 4. |
| `aborted` | output | bool | 0 |  | The function returned early because the scene record is missing. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunResourceMaster` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0047f6b0` | [`ai_RunResourceMaster.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunResourceMaster.c) |

## Notes

- Bit 0x20 shares the flag word f_1b4 with bit 1 (AI evaluated), bit 0x100 (ai-plan-master-hour-latch) and bit 0x800 (ai_StartGrabpflege).
