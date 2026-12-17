# Goods plan flag 0x10: fetch job

Generated from [`data/ai/ai-run-resource-master-flag-fetch.json`](../../data/ai/ai-run-resource-master-flag-fetch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md) / [Raw material Meister production pass](ai-run-resource-master.md)

Flag 0x10 in ai_ProductionGoodsPlans[i].flags marks a good that a worker must go and get before it can be used. The resource pass sets it for crops (object kind 0x17) and dispatches action 8. The graveyard pass sets it for special goods (class flag 0x400) and dispatches action 0x8c. The table build clears it on every pass.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-resource-master-flag-fetch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 11 | `ai_ProductionGoodsPlans[i].flags & 0x10` |

Reviewed: a second reader compared every transition with the code.

![Goods plan flag 0x10: fetch job](../../svg/ai/ai-run-resource-master-flag-fetch.svg)

```mermaid
stateDiagram-v2
    state "No fetch job" as s0
    state "Fetch job wanted" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: collect
    s0 --> s1: crop-missing [pass_kind == 1 || pass_kind == 2]
    s0 --> s1: crop-on-farm [pass_kind == 2]
    s0 --> s1: special-short [pass_kind == 0]
    s1 --> s1: count [pass_kind == 0]
    s1 --> s1: count [pass_kind == 1]
    s1 --> s1: count
    s1 --> s1: dispatch [pass_kind == 0 && special]
    s1 --> s1: dispatch [pass_kind == 0]
    s1 --> s1: dispatch [pass_kind == 1]
    s1 --> s1: dispatch
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No fetch job | `0` | initial | Nothing has to be fetched for this good in the current pass. |  |
| Fetch job wanted | `0x10` | normal | A worker should fetch this good. The mark lasts until the next table build. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | collect |  | No fetch job | Every pass starts from a fresh row without marks. | `counted = 0`<br>`action = 0` |  | `ai_CollectBuildingGoodsPlan.c:86` |
| 1 | No fetch job | crop-missing | `pass_kind == 1 \|\| pass_kind == 2` | Fetch job wanted | Fallback scan: a better ranked crop is missing from the store (0x0047fd3a). Prune step: a flag 8 crop outside category 0xb has no batch in the store, so flag 8 is swapped for 0x10 (0x0047fdfb). |  |  | `0x0047fd3a` |
| 2 | No fetch job | crop-on-farm | `pass_kind == 2` | Fetch job wanted | In a category 0xb building a chosen crop keeps flag 8 and gets 0x10 as well. |  |  | `0x0047fdb9` |
| 3 | No fetch job | special-short | `pass_kind == 0` | Fetch job wanted | The request for a special good is urgent and has a plan row, so that row is marked. |  |  | `0x00483c15` |
| 4 | Fetch job wanted | count | `pass_kind == 0` | Fetch job wanted | Graveyard pass: every flag 0x10 row counts as a task. | `counted = 1` |  | `0x00483dbd` |
| 5 | Fetch job wanted | count | `pass_kind == 1` | Fetch job wanted | Resource pass outside category 0xb: the row counts as a task. | `counted = 1` |  | `0x0047ff59` |
| 6 | Fetch job wanted | count |  | Fetch job wanted | Category 0xb: flag 0x10 rows are not counted. | `counted = 0` |  | `0x0047ff57` |
| 7 | Fetch job wanted | dispatch | `pass_kind == 0 && special` | Fetch job wanted | Graveyard pass, special good: kind 0x8c is dispatched. | `action = 0x8c` | `ai_DispatchMeisterAction` | `0x00483e2b` |
| 8 | Fetch job wanted | dispatch | `pass_kind == 0` | Fetch job wanted | Graveyard pass, row without class flag 0x400: nothing is dispatched, and flag 8 on the same row is ignored too. | `action = 0` |  | `0x00483e1d` |
| 9 | Fetch job wanted | dispatch | `pass_kind == 1` | Fetch job wanted | Resource pass outside category 0xb: kind 8 is dispatched. | `action = 8` | `ai_DispatchMeisterAction` | `0x004801cc` |
| 10 | Fetch job wanted | dispatch |  | Fetch job wanted | Category 0xb: no fetch action. The crop is handled through flag 8 and kind 0x28. | `action = 0` |  | `0x004801c6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `collect` | plan table build | ai_CollectBuildingGoodsPlan recreates the row with flags 0. |
| `crop-missing` | crop not in store | The resource pass finds a wanted crop without a batch in the third store. |
| `crop-on-farm` | crop chosen in category 0xb | The prune step sees a flag 8 crop in a building with fields. |
| `special-short` | special good short | The graveyard pass finds a request with flags 0x400 and 0x10. |
| `count` | task count | The pass counts its tasks. |
| `dispatch` | dispatch loop | The pass walks the plan table and dispatches actions. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `pass_kind` | input | int | 1 | 0 = graveyard pass, 1 = resource pass, building not category 0xb, 2 = resource pass, category 0xb | Which pass and building is running. |
| `special` | input | bool | 0 |  | The plan row has class flag 0x400. |
| `counted` | output | bool | 0 |  | The row was counted as a task for the worker clamp. |
| `action` | output | int | 0 | 0 = none, 8 = kind 8, 140 = kind 0x8c | Action kind dispatched for the row. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunResourceMaster` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0047f6b0` | [`ai_RunResourceMaster.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunResourceMaster.c) |
| `ai_PlanMasterProduction` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00483480` | [`ai_PlanMasterProduction.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlanMasterProduction.c) |
| `ai_CollectBuildingGoodsPlan` | C source | RELOC | GOLDTL `0x004849b0` | [`ai_CollectBuildingGoodsPlan.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CollectBuildingGoodsPlan.c) |

## Notes

- ai_ResourceRequests[i].flags uses bit 0x10 as well, set by ai_PlanGoodIngredients (0x004869d8) for a short special ingredient. The graveyard pass copies it to the plan row at 0x00483c15.
- What a worker does for kinds 8 and 0x8c is defined in ai-meister-action-dispatch.
- ai_RunWorkshopMaster.c also tests plan flag 0x10 with 0x400 (C lines 390 to 396). That function is outside this assignment.
