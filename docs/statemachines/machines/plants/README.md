# plants: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

5 machines, 24 states, 44 transitions. 5 of 5 source files ruled on.

## Hierarchy

- [Plants overview](plants-overview.md) (dispatcher, level 1, 2 states)
  - [Plant slot lifecycle (Pflanzen map)](plant-slot-lifecycle.md) (lifecycle, level 2, 3 states)
    - [Plant slot command executor](plant-slot-command.md) (dispatcher, level 3, 7 states)
    - [plt_SetPlantMapSlot slot search and write](plant-slot-set.md) (sequence, level 3, 6 states)
    - [Plant model load (init_SetPflanzenMap)](plant-model-select.md) (sequence, level 4, 6 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [Plant model load (init_SetPflanzenMap)](plant-model-select.md) | sequence | 4 | 6 | 6 | native | init_SetPflanzenMap loads the 3D object for one plant slot. The file name is built from the plant name and the model stage, with the _FALL suffix when the mode argument is nonzero, and the object is placed on the floor cell of the slot. |
| [Plant slot command executor](plant-slot-command.md) | dispatcher | 3 | 7 | 7 | source | plt_ExecutePlantSlotCommand applies one plant command record to the plant map of the target building. The mode byte (cmd+0x1c) and the owner field (cmd+0x1d) select between claim, release and plain set, and the result record gets status 1 (done) or 2 (failed). |
| [Plant slot lifecycle (Pflanzen map)](plant-slot-lifecycle.md) | lifecycle | 2 | 3 | 16 | source | One of the 64 plant slots (0x18 bytes each) in a garden building's Pflanzen map (plant map). The byte at +0xd is 0xff for a free slot and otherwise the growth stage. The stage starts at 1 when a plant is set, rises by one per round update up to the plant's maximum, and returns to 0xff when the slot is cleared. |
| [Plants overview](plants-overview.md) | dispatcher | 1 | 2 | 2 | source | Plants in the gardens of buildings, from the seed to the harvest. |
| [plt_SetPlantMapSlot slot search and write](plant-slot-set.md) | sequence | 3 | 6 | 13 | source | One call of plt_SetPlantMapSlot. It looks for a used slot at the map cell, falls back to the first free slot, then writes the plant id and applies the mode. The result is the slot pointer or 0. |
