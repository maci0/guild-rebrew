# Alchemy recipe slot

Generated from [`data/crafts/alchemy-recipe-slot.json`](../../data/crafts/alchemy-recipe-slot.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md) / [Alchemist laboratory lifecycle](alchemy-lab-lifecycle.md)

One of the six recipe slots of a laboratory record (8 bytes at +0xc + i*8: recipe object id and a float). The float is the research progress of the recipe from 0.0 to 1.0. A slot is filled when a recipe is learned and emptied when it is dropped or the alchemist is fired.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/alchemy-recipe-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 11 | `record + 0xc + i*8 (recipe id), + 0x10 + i*8 (progress float)` |

Reviewed: a second reader compared every transition with the code.

![Alchemy recipe slot](../../svg/crafts/alchemy-recipe-slot.svg)

```mermaid
stateDiagram-v2
    state "0 Empty" as s0
    state "Recipe in research" as s1
    state "Recipe fully researched" as s2
    [*] --> s0
    s0 --> s0: learn [!capacity]
    s0 --> s2: learn [start_pct ≥ 100]
    s0 --> s1: learn
    s1 --> s2: set-progress [new_pct ≥ 100]
    s1 --> s1: set-progress
    s2 --> s1: set-progress [new_pct ＜ 100]
    s2 --> s2: set-progress
    s1 --> s0: forget
    s2 --> s0: forget
    s1 --> s0: fire
    s2 --> s0: fire
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Empty | `0` | initial | The slot holds no recipe (object id 0). |  |
| Recipe in research |  | normal | The recipe is known but its progress is below 1.0. ahm_CalcResearchStep still returns work to do for it. |  |
| Recipe fully researched | `>= 1.0` | normal | Progress reached 1.0. ahm_CalcResearchStep returns 0, so no more research time is spent on it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Empty | learn | `!capacity` | 0 Empty | The alchemist cannot hold more recipes: the third essence limits how many of the six slots may be used. The request is not even sent. |  |  | `ahm_UnlockSlotRecipe.c:33` |
| 1 | 0 Empty | learn | `start_pct >= 100` | Recipe fully researched | A recipe is learned that needs no research. It is added to the laboratory's product list at once. | `progress = start_pct` | `gm_AddObjekt` `gm_RefreshLocalMarketStock` | `alchemistry_logic.c:704` |
| 2 | 0 Empty | learn |  | Recipe in research | The first free slot takes the recipe id and its starting progress. The recipe's product is added to the laboratory's product list and the market stock is refreshed. | `progress = start_pct` | `gm_AddObjekt` `gm_RefreshLocalMarketStock` | `alchemistry_logic.c:703` |
| 3 | Recipe in research | set-progress | `new_pct >= 100` | Recipe fully researched | Research finished: the recipe reaches full progress. | `progress = new_pct` |  | `ahm_SetMatchingSlotValue.c:10` |
| 4 | Recipe in research | set-progress |  | Recipe in research | Research advanced. The new fraction replaces the old one. | `progress = new_pct` |  | `ahm_SetMatchingSlotValue.c:10` |
| 5 | Recipe fully researched | set-progress | `new_pct < 100` | Recipe in research | The handler stores whatever fraction is sent, so progress can also be lowered. No caller that does this was identified. | `progress = new_pct` |  | `ahm_SetMatchingSlotValue.c:10` |
| 6 | Recipe fully researched | set-progress |  | Recipe fully researched | Full progress is written again. Nothing changes for the player. | `progress = new_pct` |  | `ahm_SetMatchingSlotValue.c:10` |
| 7 | Recipe in research | forget |  | 0 Empty | The recipe is dropped while still in research. Its product leaves the laboratory's product list and the slot is free again. | `progress = 0` | `gm_RemoveObjectByType` | `alchemistry_logic.c:741` |
| 8 | Recipe fully researched | forget |  | 0 Empty | A finished recipe is dropped. Its product leaves the laboratory's product list and the slot is free again. | `progress = 0` | `gm_RemoveObjectByType` | `alchemistry_logic.c:741` |
| 9 | Recipe in research | fire |  | 0 Empty | The alchemist is dismissed and takes the unfinished recipe along. | `progress = 0` | `gm_RemoveObjectByType` | `ahm_HandleFireCommand.c:31` |
| 10 | Recipe fully researched | fire |  | 0 Empty | The alchemist is dismissed and the laboratory loses the finished recipe. | `progress = 0` | `gm_RemoveObjectByType` | `ahm_HandleFireCommand.c:31` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `learn` | ahm_ALLOCATE_ENTITY_SLOT | The alchemist takes up work on a new recipe. |
| `set-progress` | ahm_SET_MATCHING_SLOT_VALUE | Research on the recipe has moved on and the new progress is stored. |
| `forget` | ahm_SLOT_CLEAR_MATCH | The player drops the recipe and its place becomes free. |
| `fire` | ahm_FIRE | The alchemist is dismissed and the recipe places of the laboratory are cleared. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `new_pct` | input | int | 100 | 0..100 | Fraction sent with the set value command, in percent. The request clamps it to 0..100. |
| `start_pct` | input | int | 0 | 0..100 | Initial progress taken from the recipe prototype when the recipe is learned, in percent. |
| `capacity` | input | bool | 1 |  | ahm_HasRecipeSlotCapacity: essence 2 times 6, rounded down, is greater than the number of used slots. |
| `progress` | output | int | 0 | 0..100 | How far the alchemist has got with this recipe, in percent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ahm_AllocateEntitySlot` | C source | RELOC | GOLDTL `0x004ee8c0` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |
| `ahm_SlotClearMatch` | C source | RELOC | GOLDTL `0x004ee9c0` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |
| `ahm_SetMatchingSlotValue` | C source | EXACT | GOLDTL `0x004eeb10` | [`ahm_SetMatchingSlotValue.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_SetMatchingSlotValue.c) |
| `ahm_HandleFireCommand` | C source | RELOC | GOLDTL `0x004eec60` | [`ahm_HandleFireCommand.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_HandleFireCommand.c) |
| `ahm_CalcResearchStep` | C source | RELOC | GOLDTL `0x004ecd50` | [`ahm_CalcResearchStep.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_CalcResearchStep.c) |
| `ahm_HasRecipeSlotCapacity` | C source | RELOC | GOLDTL `0x004ec9a0` | [`ahm_HasRecipeSlotCapacity.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_HasRecipeSlotCapacity.c) |
| `ahm_UnlockSlotRecipe` | C source | RELOC | GOLDTL `0x004ee830` | [`ahm_UnlockSlotRecipe.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_UnlockSlotRecipe.c) |
| `ahm_RequestSetMatchingSlotValue` | C source | RELOC | GOLDTL `0x004eea30` | [`ahm_RequestSetMatchingSlotValue.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_RequestSetMatchingSlotValue.c) |

## Notes

- Research time: ahm_CalcResearchDuration gives 14400 plus (1 - recipe prototype +4) * 14400, so 14400 to 28800 for a prototype value from 1 down to 0, then reduced by up to half through essence 0 (constants 1.0, -14400.0 and 0.5 at 0x6628a0, 0x665280, 0x6628cc). ahm_CalcResearchStep scales it by (1 - essence2 * 0.5) and by the remaining progress and returns the progress gained for the time available.
- The unit of the 14400 base is not stated in the code.
- The percent variables stand for floats. The game stores 0.0 to 1.0.
- The learn request (ahm_UnlockSlotRecipe) also returns -1 without sending when ahm_CheckFlag fails or the recipe prototype is not found. The handler returns 0 when all six slots are taken. The SERVER twin of ahm_AllocateEntitySlot (alchemistry_logic.c:665) calls gm_ObjectsAvailble where the client calls gm_RefreshLocalMarketStock.
