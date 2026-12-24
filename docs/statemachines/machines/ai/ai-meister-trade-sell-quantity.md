# Goods plan sell quantity (+0x44)

Generated from [`data/ai/ai-meister-trade-sell-quantity.json`](../../data/ai/ai-meister-trade-sell-quantity.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI Meister trade pass](ai-meister-trade.md)

Field +0x44 of an ai_ProductionGoodsPlans record holds how many units of that good the Meister still wants to put on a trade cart. The goods plan collection zeroes it, the pricing pass sets it, and each cart load subtracts what fitted until it is 0 again.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-trade-sell-quantity)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 5 | `ai_ProductionGoodsPlans[i].unk_44` |

Reviewed: a second reader compared every transition with the code.

![Goods plan sell quantity (+0x44)](../../svg/ai/ai-meister-trade-sell-quantity.svg)

```mermaid
stateDiagram-v2
    state "0, nothing to sell" as s0
    state "Staged for sale" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: collect
    s0 --> s1: stage [stage_amount ＞ 0]
    s1 --> s1: stage [stage_amount ＞ 0]
    s1 --> s0: load [cart_room ≥ qty]
    s1 --> s1: load [cart_room ＞ 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0, nothing to sell | `0` | initial | The master does not want to sell this good at the moment. |  |
| Staged for sale |  | normal | Nonzero. The load step of every later cart in the same and following calls picks it up. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | collect |  | 0, nothing to sell | The goods table is rebuilt; earlier sale plans are forgotten. | `qty = 0` |  | `ai_CollectBuildingGoodsPlan:29` |
| 1 | 0, nothing to sell | stage | `stage_amount > 0` | Staged for sale | The pricing pass puts this good up for sale. | `qty = stage_amount` |  | `0x00489e54` |
| 2 | Staged for sale | stage | `stage_amount > 0` | Staged for sale | A later pricing loop replaces the planned amount. | `qty = stage_amount` |  | `0x00489e54` |
| 3 | Staged for sale | load | `cart_room >= qty` | 0, nothing to sell | A cart takes the whole planned amount. | `qty = 0` | `cm_SendSellObjekt` | `0x0048ad7e` |
| 4 | Staged for sale | load | `cart_room > 0` | Staged for sale | A cart takes what fits; the rest waits for another lane or cart. | `qty -= cart_room` | `cm_SendSellObjekt` | `0x0048ad7e` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `collect` | goods plan rebuilt | ai_CollectBuildingGoodsPlan refills the table. |
| `stage` | pricing pass picks the good | One of the three pricing loops selects this goods plan. |
| `load` | cart lane takes a load | A free cart lane, or one holding the same goods, is found while fewer than 3 sale lines exist. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `stage_amount` | input | int | 12 | 0..999 | Quantity chosen by the pricing pass. |
| `cart_room` | input | int | 8 | 0..999 | gm_GetStorageSlotCapacity of the cart inventory for this good. |
| `qty` | internal | int | 0 |  | Current sell quantity. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_MeisterTrade` | native disassembly | RELOC | GOLDTL `0x00489a70` | [`ai_MeisterTrade.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTrade.c) |
| `ai_CollectBuildingGoodsPlan` | C source | RELOC | GOLDTL `0x004849b0` | [`ai_CollectBuildingGoodsPlan.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CollectBuildingGoodsPlan.c) |

## Notes

- The load loop is at GOLDTL 0x48acaa to 0x48ade1. It tests the field at 0x48acc1, takes amount = min(sell quantity, cart room) (0x48ad22..0x48ad2c, kept at [esp+0x10]), sends it with cm_SendSellObjekt (0x48ad7e), records the good and the town in the cart lane tables, and then subtracts the amount from the field (0x48ada6..0x48adab, sub edx, ecx and store to [esi]). It repeats over the cart lanes while the field is not 0 (0x48adc6) and lanes remain, as the reconstructed C does. The limit of 3 sale lines is tested only after a goods plan is finished (0x48adda); inside the lane loop the line index (ebx) is not checked, so one plan whose quantity exceeds the cart room can fill more than 3 lanes and write sale entries past the third slot of the message tables (0x48ad8d, 0x48ad9f). The cart room is read once per plan (0x48acd3) and not reduced between lanes.
- Other stage sites: margin sale and Notverkauf loops of the pricing pass, and the same loops in ai_MeisterTradeAllgemein. The load step of ai_MeisterTradeAllgemein is at 0x48c039 to 0x48c164.
- ai_ResourceRequests records have a twin field at +0x18. It is set in the surplus staging step (0x489b0b, 0x489b10), reduced by the same kind of cart load loop (0x48adf8 to 0x48affa) and zeroed at 0x48aed7 when the good has no city holder and is sold directly. On every table build ai_CollectBuildingGoodsPlan (RELOC) sets ai_ResourceCount to 0 and creates each request row again with +0x18 = 0 (ai_CollectBuildingGoodsPlan:58), so the twin field is reset like +0x44.
- ai_CollectBuildingGoodsPlan also writes 0 to the field at ai_CollectBuildingGoodsPlan:98,125,159 when it appends further records.
