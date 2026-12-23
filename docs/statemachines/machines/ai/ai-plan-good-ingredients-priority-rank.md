# Ingredient priority rank

Generated from [`data/ai/ai-plan-good-ingredients-priority-rank.json`](../../data/ai/ai-plan-good-ingredients-priority-rank.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md) / [Ingredient supply planning for one good](ai-plan-good-ingredients.md)

Each ingredient request carries a rank in state_30 (+0x30), and each plan row one in plan_index (+0x48). A table build resets it. ai_PlanGoodIngredients then lowers it to the rank of the best ranked product that needs the ingredient, so lower numbers mean a more profitable consumer.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-plan-good-ingredients-priority-rank)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `ai_ResourceRequests[i].state_30` |

Reviewed: a second reader compared every transition with the code.

![Ingredient priority rank](../../svg/ai/ai-plan-good-ingredients-priority-rank.svg)

```mermaid
stateDiagram-v2
    state "No consumer yet" as s0
    state "Rank of best consumer" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: collect
    any_state --> s0: collect-weapons
    s0 --> s1: consumer-planned [consumer_rank ＜ rank]
    s1 --> s1: consumer-planned [consumer_rank ＜ rank]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No consumer yet | `0x21` | initial | The request was just created. Its rank is worse than any product rank, which run from 0 to 0x1f. |  |
| Rank of best consumer |  | normal | At least one chosen product needs the ingredient and the request carries the best of their ranks. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | collect |  | No consumer yet | A production building's request row starts at 0x21. | `rank = 0x21` |  | `ai_CollectBuildingGoodsPlan.c:117` |
| 1 | any state | collect-weapons |  | No consumer yet | A weapon or armor request starts at 0x81, behind every production ingredient. | `rank = 0x81` |  | `ai_CollectGoodsResources.c:64` |
| 2 | No consumer yet | consumer-planned | `consumer_rank < rank` | Rank of best consumer | The first consumer hands its rank to the ingredient. | `rank = consumer_rank` |  | `0x0048690e` |
| 3 | Rank of best consumer | consumer-planned | `consumer_rank < rank` | Rank of best consumer | A better ranked consumer lowers the rank. A worse one leaves it alone. | `rank = consumer_rank` |  | `0x0048690e` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `collect` | plan table build | ai_CollectBuildingGoodsPlan creates the request row. |
| `collect-weapons` | weapon and armor request | ai_CollectGoodsResources creates the request row. |
| `consumer-planned` | ai_PlanGoodIngredients for a consumer | A chosen product names this ingredient. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `consumer_rank` | input | int | 0 | 0..31 | plan_index of the product whose ingredients are being planned. 0 is the most profitable good. |
| `rank` | output | int | 33 |  | Current rank of the ingredient. 0x21 and 0x81 mean no consumer yet. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_PlanGoodIngredients` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004868d0` | [`ai_PlanGoodIngredients.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlanGoodIngredients.c) |
| `ai_CollectBuildingGoodsPlan` | C source | RELOC | GOLDTL `0x004849b0` | [`ai_CollectBuildingGoodsPlan.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CollectBuildingGoodsPlan.c) |
| `ai_CollectGoodsResources` | C source | RELOC | GOLDTL `0x00485650` | [`ai_CollectGoodsResources.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CollectGoodsResources.c) |

## Notes

- The same minimum is applied to plan_index of a plan row that makes the ingredient (0x00486a2e). ai_CollectBuildingGoodsPlan.c:377 sets plan_index to the row's own rank before that.
- state_30 has no consumer outside these functions. Of the 16 C files that use ai_ResourceRequests, only ai_CollectBuildingGoodsPlan, ai_CollectGoodsResources and ai_PlanGoodIngredients name state_30; ai_CalcMeisterLager.c:157 and ai_CalcMeisterDiebe.c:138 copy whole records into the debug snapshot ai_MeisterDebugState.lights. In the native code of the SIZE_MISMATCH users (GOLDTL 0x0047e270, 0x0047ebc0, 0x0047f6b0, 0x004813b0, 0x00483480, 0x00483f20, 0x00489a70, 0x0048c5b0) the only absolute access to ai_ResourceRequests+0x30 (0x0100b0f0) is the reset at 0x00484b85. The rank only feeds the minimum in ai_PlanGoodIngredients and the debug view.
