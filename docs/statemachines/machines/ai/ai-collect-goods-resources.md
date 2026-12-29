# Weapon and armor request list

Generated from [`data/ai/ai-collect-goods-resources.json`](../../data/ai/ai-collect-goods-resources.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md)

ai_CollectGoodsResources adds one ai_ResourceRequests row for every weapon and armor good the Meister of a guard house, thieves' or robbers' building should stock, then counts goods already on the way. The callers empty both planning tables first and run the trade pass afterwards.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-collect-goods-resources)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 3 | `ai_ResourceCount` |

Reviewed: a second reader compared every transition with the code.

![Weapon and armor request list](../../svg/ai/ai-collect-goods-resources.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Weapon requests added" as s1
    state "Armor requests added" as s2
    [*] --> s0
    s0 --> s1: call
    s1 --> s2: step
    s2 --> s0: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The caller has just set ai_ProductionGoodsCount and ai_ResourceCount to 0, or the function has returned. |  |
| Weapon requests added |  | normal | Each weapon good has a request row with the season price, the stock in the store and the capacity figure. |  |
| Armor requests added |  | normal | Each armor good has a request row as well. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | call |  | Weapon requests added | The weapon list is walked. A good without a request row gets one: no supplier, nothing requested, rank 0x81, flags 0. | `request_count = new_weapon_ids`<br>`incoming_counted = 0` | `gm_GetSeasonPrice` `gm_GetMsgObjektField` `gm_eval_SlotVoll` | `ai_CollectGoodsResources:13` |
| 1 | Weapon requests added | step |  | Armor requests added | The armor list is walked the same way. | `request_count += new_armor_ids` | `gm_GetSeasonPrice` `gm_GetMsgObjektField` `gm_eval_SlotVoll` | `ai_CollectGoodsResources:39` |
| 2 | Armor requests added | step |  | Not running | For each running kind 0x0b action of the building, the carrier's cargo (except goods listed at +0xd0) and the ordered goods at +0xd6 are added to the allocated amount of the matching request. | `incoming_counted = 1` | `he_ff_Handlung` `he_fn_Handlung` `gm_FindObjektById` `gm_CalcEntityInventoryStats` | `ai_CollectGoodsResources:65` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ai_CollectGoodsResources(meister, store) | A security Meister starts his supply planning. |
| `step` | next phase | The function moves on to its next loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `new_weapon_ids` | input | int | 2 | 0..8 | Entries of the zero terminated list ai_WeaponGoodsIds that have no request row yet. |
| `new_armor_ids` | input | int | 2 | 0..8 | Entries of the zero terminated list ai_ArmorGoodsIds that have no request row yet. |
| `request_count` | output | int | 0 |  | ai_ResourceCount after the step. |
| `incoming_counted` | output | bool | 0 |  | Goods carried or ordered by running trade actions were added to the allocated amounts. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_CollectGoodsResources` | C source | EXACT | GOLDTL `0x00485650` | [`ai_meister.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_meister.c) |
| `ai_CalcMeisterWache` | native disassembly | EXACT | GOLDTL `0x00480330` | [`ai_meister.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_meister.c) |
| `ai_CalcMeisterDiebe` | native disassembly | EXACT | GOLDTL `0x004813b0` | [`ai_meister.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_meister.c) |
| `ai_CalcMeisterRaeuber` | C source | EXACT | GOLDTL `0x004823c0` | [`ai_meister.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_meister.c) |

## Notes

- RELOC match, so the C source is the evidence. Addresses: GOLD 0x00486180, GOLDDE 0x00486190, GOLDTL 0x00485650 and GOLDDETL 0x00474600.
- ai_CollectGoodsResources:53 prices an armor request with ai_WeaponGoodsIds[j], the weapon id at the same index, not with the armor id.
- The function does not reset ai_ResourceCount and does not check the 0x80 row limit of ai_ResourceRequests.
- Callers confirmed natively: ai_CalcMeisterWache 0x00480370 (after zeroing both counters at 0x00480364 and 0x0048036a, followed by ai_PlanMeisterSupplies, ai_ArmMeisterWorkers, ai_MeisterCollectTrans and ai_MeisterTrade at 0x00480395), ai_CalcMeisterDiebe 0x0048144b and ai_CalcMeisterRaeuber 0x00482407. Only these call sites were read; the rest of the three callers is not covered here.
- Both DirectDraw editions now verify ai_CalcMeisterDiebe and ai_CalcMeisterRaeuber as RELOC. Restoring the original office header at the thief routine boundary and sequencing the robber grid setup reproduce the native object code.
- ai_PlanMeisterSupplies rewrites entries of ai_WeaponGoodsIds (ai_PlanMeisterSupplies:32), so the lists are not constant. That function is outside this assignment.
