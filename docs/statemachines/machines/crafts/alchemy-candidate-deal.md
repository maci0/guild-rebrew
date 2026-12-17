# Alchemist candidate draw

Generated from [`data/crafts/alchemy-candidate-deal.json`](../../data/crafts/alchemy-candidate-deal.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md) / [Alchemist laboratory lifecycle](alchemy-lab-lifecycle.md)

The game offers three alchemist candidates at a time in ahm_DrawSlots. They are dealt from a shuffled list of player prototypes at the start of a player turn. When the list is used up it is reshuffled with a new seed. The seed is saved so a loaded game rebuilds the same order.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/alchemy-candidate-deal)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 9 | `ahm_PlayerPrototypeDrawIdx, ahm_DrawSlots[i].is_active` |

Reviewed: a second reader compared every transition with the code.

![Alchemist candidate draw](../../svg/crafts/alchemy-candidate-deal.svg)

```mermaid
stateDiagram-v2
    state "No candidates" as s0
    state "Candidates on offer" as s1
    state "List used up" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: turn [count == 0]
    any_state --> s2: turn [draw_idx + 3 ≥ count]
    any_state --> s1: turn
    s2 --> s1
    s1 --> s1: hire [recipe_known && order_ok && offered ＞ 1]
    s1 --> s0: hire [recipe_known && order_ok]
    s1 --> s1: hire
    s0 --> s0: load
    s1 --> s1: load
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No candidates |  | initial | No candidate is on offer, either before the first turn or because the alchemy data has no prototypes. |  |
| Candidates on offer |  | normal | Up to three candidates are offered. Each has a first name and a last name, picked as indexes 0 to 24 into two name tables of 25 text entries (screen_y and screen_x of the draw slot, shown by d2_RunAlchemyDialog and in text 0x4044). |  |
| List used up |  | choice | The deal reached the end of the shuffled list. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | turn | `count == 0` | No candidates | Without candidate prototypes nothing is dealt. |  |  | `ahm_DealPlayerPrototypes.c:17` |
| 1 | any state | turn | `draw_idx + 3 >= count` | List used up | Three new candidates replace the old offer. The list position wraps around with a modulo, and this deal reached the end of the list. | `draw_idx += 3`<br>`offered = 3` |  | `ahm_DealPlayerPrototypes.c:21` |
| 2 | any state | turn |  | Candidates on offer | Three new candidates replace the old offer. Each gets its first and last name index from the two cursors, which advance by fixed steps modulo 25. | `draw_idx += 3`<br>`offered = 3` |  | `ahm_DealPlayerPrototypes.c:22` |
| 3 | List used up | automatic |  | Candidates on offer | A new seed is taken from the system clock, the list is shuffled again and the two name cursors and their steps are drawn anew. | `draw_idx = 0`<br>`reseeds++` | `timeGetTime` `srand` `ahm_ShufflePlayerPrototypes` `gm_RandomMod` | `ahm_alchemy_recipe_state.c:39` |
| 4 | Candidates on offer | hire | `recipe_known && order_ok && offered > 1` | Candidates on offer | The player hires a candidate. The hire command is sent with the candidate's essences, recipe and two name indexes, and the candidate disappears from the offer. | `offered--` | `cm_SendAllocAlchemist` `ahm_ClearDrawSlot` `cm_RequestMoveCredits` | `ahm_ClearDrawSlot.c:10` |
| 5 | Candidates on offer | hire | `recipe_known && order_ok` | No candidates | The last candidate on offer is hired. | `offered = 0` | `cm_SendAllocAlchemist` `ahm_ClearDrawSlot` `cm_RequestMoveCredits` | `ahm_ClearDrawSlot.c:10` |
| 6 | Candidates on offer | hire |  | Candidates on offer | The candidate's recipe is not in the recipe table, or the order is refused (not enough money, the workshop already has an alchemist, the player says no, or the server rejects it), so the candidate stays. |  |  | `ahm_DispatchAlchemistCommand.c:30` |
| 7 | No candidates | load |  | No candidates | Loading reseeds with the saved seed and shuffles, which rebuilds the same candidate order as before the save. Cursors and list position come from the save. |  | `srand` `ahm_ShufflePlayerPrototypes` | `ahm_alchemy_recipe_state.c:32` |
| 8 | Candidates on offer | load |  | Candidates on offer | Loading reseeds with the saved seed and shuffles, which rebuilds the same candidate order as before the save. |  | `srand` `ahm_ShufflePlayerPrototypes` | `ahm_alchemy_recipe_state.c:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `turn` | gm_BeginPlayerTurn -> ahm_DealPlayerPrototypes() | A player turn begins and new candidates are dealt. |
| `hire` | d2_DispatchAlchemyOrder -> ahm_DispatchAlchemistCommand | The player hires the candidate shown in one draw slot. |
| `load` | ls_LoadAlchemyDrawSlots -> ahm_ResetAlchemyState(0) | A saved game is loaded: the three draw slots, the name cursors, the list position and the seed are read from the save, then the list is shuffled again with the saved seed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | input | int | 12 | 0..64 | ahm_PlayerPrototypeCount: number of candidate prototypes loaded from the alchemy data. |
| `recipe_known` | input | bool | 1 |  | ahm_FindRecipePrototypeByKey finds the candidate's recipe. |
| `order_ok` | input | bool | 1 |  | d2_DispatchAlchemyOrder goes ahead: the player holds the cost in the town currency (gm_CheckEntityStock), the workshop has no alchemist yet (ahm_GetWorkshopOwner returns 0), the player answers yes to text 0x4044 and the server reports command status 1. |
| `draw_idx` | internal | int | 0 |  | ahm_PlayerPrototypeDrawIdx: next position in the shuffled list. |
| `offered` | output | int | 0 | 0..3 | Number of draw slots with is_active set. |
| `reseeds` | output | int | 0 |  | How often a new random seed was taken. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ahm_DealPlayerPrototypes` | C source | RELOC | GOLDTL `0x004ec9e0` | [`ahm_DealPlayerPrototypes.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_DealPlayerPrototypes.c) |
| `ahm_ResetAlchemyState` | C source | RELOC | GOLDTL `0x004ecaa0` | [`ahm_alchemy_recipe_state.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_alchemy_recipe_state.c) |
| `ahm_ShufflePlayerPrototypes` | C source | RELOC | GOLDTL `0x004ecb40` | [`ahm_alchemy_recipe_state.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_alchemy_recipe_state.c) |
| `ahm_ClearDrawSlot` | C source | RELOC | GOLDTL `0x004ee080` | [`ahm_ClearDrawSlot.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_ClearDrawSlot.c) |
| `ahm_DispatchAlchemistCommand` | C source | RELOC | GOLDTL `0x004ee220` | [`ahm_DispatchAlchemistCommand.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_DispatchAlchemistCommand.c) |

## Notes

- d2_DispatchAlchemyOrder (GOLDTL 0x00584f00, RELOC, d2_DispatchAlchemyOrder.c) hires only when all of these hold: gm_CheckEntityStock finds the cost in the local player's town currency (else it shows text 0x75), ahm_GetWorkshopOwner returns 0 (else the busy message), the player confirms text 0x4044 "Do you want to engage >%s %s<?", ahm_DispatchAlchemistCommand sends the command and cm_GetCommandStatus returns 1. Then it clears the draw slot and moves the cost from the player with cm_RequestMoveCredits.
- The shuffle swaps two random list positions 2 * count times.
- ahm_PickRandomUnknownRecipe (same file) picks a recipe the alchemist does not know yet by walking the recipe table with a random step. It keeps no state.
