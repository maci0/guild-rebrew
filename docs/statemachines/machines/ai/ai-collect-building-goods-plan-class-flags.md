# Goods plan class flags

Generated from [`data/ai/ai-collect-building-goods-plan-class-flags.json`](../../data/ai/ai-collect-building-goods-plan-class-flags.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md) / [Goods plan table build](ai-collect-building-goods-plan.md)

Bits of ai_ProductionGoodsPlans[i].flags (+0x54) that describe what kind of good a plan row is, as opposed to the per pass marks 8 and 0x10. They are reset on every table build and set again by the build, by ai_RunResourceMaster and by ai_PlanGoodIngredients.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-collect-building-goods-plan-class-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 3 | `ai_ProductionGoodsPlans[i].flags & 0x666` |

Reviewed: a second reader compared every transition with the code.

![Goods plan class flags](../../svg/ai/ai-collect-building-goods-plan-class-flags.svg)

```mermaid
stateDiagram-v2
    state "Flags zero" as s0
    state "Class bits set" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: collect
    s1 --> s1: mark-intermediate [is_ingredient]
    s1 --> s1: plan-ingredients [is_ingredient && good_class == 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Flags zero | `0` | initial | The row was just created with flags 0 and nothing is known about the good yet. |  |
| Class bits set |  | normal | The row carries the class bits for this pass. They stay until the next table build. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | collect |  | Class bits set | The row is created with flags 0, then tagged from the goods id lists and, when the good is also an ingredient here, with 0x40. | `bit2 = 0`<br>`bit20 = building_class == 1 && good_class == 1`<br>`bit200 = building_class == 1 && good_class == 2`<br>`bit400 = building_class == 2 && good_class == 3`<br>`bit4 = bit20 \|\| bit200 \|\| bit400`<br>`bit40 = is_ingredient`<br>`flags = (bit4 << 2) \| (bit20 << 5) \| (bit40 << 6) \| (bit200 << 9) \| (bit400 << 10)` |  | `ai_CollectBuildingGoodsPlan.c:86` |
| 1 | Class bits set | mark-intermediate | `is_ingredient` | Class bits set | The resource Meister marks goods that feed another local product, so they are made on demand and not picked as the product of the day. | `bit4 = 1`<br>`flags \|= 4` |  | `0x0047f78e` |
| 2 | Class bits set | plan-ingredients | `is_ingredient && good_class == 0` | Class bits set | A chosen product needs this locally made good, so the row is marked as wanted. Goods of the three special id lists take another branch (0x0048698b) that only sets bit 2 on the request, never on the plan row. | `bit2 = 1`<br>`flags \|= 2` |  | `0x00486a3a` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `collect` | table build | ai_CollectBuildingGoodsPlan rebuilds the row. |
| `mark-intermediate` | ai_RunResourceMaster ingredient scan | The resource pass walks every plan row's ingredients. |
| `plan-ingredients` | ai_PlanGoodIngredients on a consumer | The ingredients of a chosen product are planned. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `good_class` | input | int | 0 | 0 = ordinary good, 1 = 0x1c4 to 0x1c7, 0x2af, 0x2b0, 2 = 0x1c1 to 0x1c3, 3 = 0x225 to 0x227, 0x293 to 0x295 | Which fixed goods id list the good is in. |
| `building_class` | input | int | 0 | 0 = other category, 1 = category 0x0e, 0x08 or 0x20, 2 = category 0x1d or 0x1f | Building category group of the Meister's home building. |
| `is_ingredient` | input | bool | 0 |  | The good is an ingredient of another good made in the same building. |
| `bit2` | internal | bool | 0 |  | 0x02: a chosen product needs this good as an ingredient. No reader was found in the five functions covered here. |
| `bit4` | internal | bool | 0 |  | 0x04: not a direct product. ai_RunResourceMaster skips such rows in its ranked scan (0x0047f9fe) and fallback scan (0x0047fc80). |
| `bit20` | internal | bool | 0 |  | 0x20: first special group. On requests ai_PlanResourceRestock skips them (ai_PlanResourceRestock.c:36). |
| `bit40` | internal | bool | 0 |  | 0x40: the good is both made here and used here as an ingredient. No reader was found in the five functions covered here. |
| `bit200` | internal | bool | 0 |  | 0x200: second special group. ai_PlanResourceRestock skips such requests as well. |
| `bit400` | internal | bool | 0 |  | 0x400: special goods of the graveyard group. ai_PlanMasterProduction never picks them (0x004838b4), strips flag 8 from them (0x00483bd9) and fetches them with action 0x8c (0x00483e1a). |
| `flags` | output | int | 0 |  | The class bits as they appear in the flag word. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_CollectBuildingGoodsPlan` | C source | RELOC | GOLDTL `0x004849b0` | [`ai_CollectBuildingGoodsPlan.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CollectBuildingGoodsPlan.c) |
| `ai_RunResourceMaster` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0047f6b0` | [`ai_RunResourceMaster.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunResourceMaster.c) |
| `ai_PlanGoodIngredients` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004868d0` | [`ai_PlanGoodIngredients.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlanGoodIngredients.c) |
| `ai_PlanMasterProduction` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00483480` | [`ai_PlanMasterProduction.c`](../../../../src/Develop/DieGildeAddOn/game/ai_PlanMasterProduction.c) |

## Notes

- ai_ResourceRequests[i].flags (+0x3c) uses the same bit values for the same goods. The build sets them side by side (lines 132, 162, 196, 368).
- Readers checked natively: ai_StartMeisterProduction (GOLDTL 0x0047ebc0) skips plan rows with bit 0x20 or 0x200 in each of its product scans (test al,0x20 / test ah,2 on 0x0100d114 + row * 0x58 at 0x0047efdd/0x0047efe5, 0x0047f153/0x0047f15b, 0x0047f323/0x0047f327, 0x0047f34e/0x0047f352 and 0x0047f56f/0x0047f5c0), as ai_StartMeisterProduction.c:246 says. ai_RunWorkshopMaster (GOLDTL 0x00483f20) skips rows with bit 0x400 (test ah,4 at 0x0048433d, 0x004844b0, 0x00484620, 0x00484647, 0x004848a9).
- ai_MeisterTrade.c:535 tests bit 2 of an ai_ResourceRequests record (GOLDTL 0x0100b0c0, stride 0x40, flags at +0x3c), not of a plan row: the search loop at 0x0048a263..0x0048a281 walks that table and 0x0048a295 tests byte +0x3c with 2. On requests the bit is set by ai_PlanGoodIngredients (0x00486919, an ingredient a chosen product needs) and by ai_PlanMeisterSupplies (ai_PlanMeisterSupplies.c:34, 51, 69, RELOC: weapons and armour for the building's workers). Goods without it are not unloaded into the building.
