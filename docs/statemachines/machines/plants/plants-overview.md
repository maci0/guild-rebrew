# Plants overview

Generated from [`data/plants/plants-overview.json`](../../data/plants/plants-overview.json). Do not edit.

[Atlas](../../README.md) / [plants](README.md) / [All systems of the game](../app/game-systems.md)

Plants in the gardens of buildings, from the seed to the harvest.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/plants-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 2 | 2 |  |

![Plants overview](../../svg/plants/plants-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Garden unchanged" as s0
    state "Plant slot lifecycle" as s1
    [*] --> s0
    s0 --> s1: to-plant-slot-lifecycle
    s1 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Garden unchanged |  | initial | No plant grows or is harvested. |  |
| Plant slot lifecycle |  | normal | One of the 64 plant slots (0x18 bytes each) in a garden building's Pflanzen map (plant map). The byte at +0xd is 0xff for a free slot and otherwise the growth stage. | [Plant slot lifecycle (Pflanzen map)](plant-slot-lifecycle.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Garden unchanged | to-plant-slot-lifecycle |  | Plant slot lifecycle | A plant is set, grows, is harvested or dies. |  |  |  |
| 1 | Plant slot lifecycle | done |  | Garden unchanged | Plant slot lifecycle has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-plant-slot-lifecycle` | Plant slot lifecycle | A plant is set, grows, is harvested or dies: Plant slot lifecycle (Pflanzen map). |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `plt_SetPlantMapSlot` | C source | RELOC | GOLDTL `0x004bcda0` | [`plt_SetPlantMapSlot.c`](../../../../src/Develop/DieGildeAddOn/auxillary/plt_SetPlantMapSlot.c) |

## Sub-machines

- [Plant slot lifecycle (Pflanzen map)](plant-slot-lifecycle.md): One of the 64 plant slots (0x18 bytes each) in a garden building's Pflanzen map (plant map). The byte at +0xd is 0xff for a free slot and otherwise the growth stage. The stage starts at 1 when a plant is set, rises by one per round update up to the plant's maximum, and returns to 0xff when the slot is cleared.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
