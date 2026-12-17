# Meister trade pricing pass

Generated from [`data/ai/ai-meister-trade-price-pass.json`](../../data/ai/ai-meister-trade-price-pass.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI Meister trade pass](ai-meister-trade.md)

Three loops over ai_ProductionGoodsPlans that decide how much of each produced good the Meister offers for sale. They write the sell quantity (+0x44) of each goods plan: a margin sale, a Notverkauf (emergency sale) that tops the planned sales up to 32000, and a dump of lanes that are more than three quarters full. Runs once per odd game hour.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-trade-price-pass)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 7 |  |

![Meister trade pricing pass](../../svg/ai/ai-meister-trade-price-pass.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Margin sale loop" as s1
    state "Need a Notverkauf?" as s2
    state "Notverkauf (emergency sale) loop" as s3
    state "Overfull lane dump" as s4
    [*] --> s0
    s0 --> s1: run
    s1 --> s2
    s2 --> s4: [budget ≥ 0xc80 && owner_total ≥ 0x1f40]
    s2 --> s4: [min(budget, owner_total) ≥ 0x7d00]
    s2 --> s3
    s3 --> s4
    s4 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | No pricing is under way; the sale amounts of the last pass stand. |  |
| Margin sale loop |  | normal | For each goods plan with (flags & 6) == 0, skipping a plan with bit 8 set and stock (+0x3c) <= 3. If the owner's entity table byte at 0x7f4ca2 is 6, hp_GetProdSellPriceFactor is compared with gm_GetSeasonPrice / eval_ObjektPreis2Credits(id, 100). Otherwise the ratio eval_ObjektPreis2Credits / gm_GetSeasonPrice must be below 1.0 and pass a gm_RandomFloat01 test. On success sell quantity = stock. |  |
| Need a Notverkauf? |  | choice | The master's budget and the owner's wealth show whether money is short enough for an emergency sale. |  |
| Notverkauf (emergency sale) loop |  | normal | Starts from acc = min(budget, owner_total). For each goods plan with (flags & 6) == 0 while acc < 0x7d00: price = gm_GetSeasonPrice as integer, n = max(0x7d00 / price, 1), sell quantity = min(n, stock), acc += price * n. |  |
| Overfull lane dump |  | normal | For each goods plan with (flags & 6) == 0 whose stock is above gm_GetStorageSlotCapacity * 3 / 4: sell quantity = max(stock / 4, 5). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | run |  | Margin sale loop | The odd hour's pricing starts with goods that sell at a good margin. | `fill_ran = 0` |  | `0x00489b4e` |
| 1 | Margin sale loop | automatic |  | Need a Notverkauf? | Goods with a good margin are up for sale; now the cash position is checked. |  | `hp_GetProdSellPriceFactor` `gm_GetSeasonPrice` `eval_ObjektPreis2Credits` `gm_RandomFloat01` | `0x00489cb7` |
| 2 | Need a Notverkauf? | automatic | `budget >= 0xc80 && owner_total >= 0x1f40` | Overfull lane dump | Budget is at least 3200 and the owner has at least 8000: no emergency sale is needed. |  | `gm_AccumulateTyped2` | `0x00489ced` |
| 3 | Need a Notverkauf? | automatic | `min(budget, owner_total) >= 0x7d00` | Overfull lane dump | Money is above the 32000 target already. |  |  | `0x00489d56` |
| 4 | Need a Notverkauf? | automatic |  | Notverkauf (emergency sale) loop | Money is short: stock is sold regardless of margin (Notverkauf). | `fill_ran = 1` |  | `0x00489d5c` |
| 5 | Notverkauf (emergency sale) loop | automatic |  | Overfull lane dump | The planned sales reach the target or all goods were considered; now full lanes are checked. |  | `gm_GetSeasonPrice` | `0x00489e01` |
| 6 | Overfull lane dump | automatic |  | Not running | Part of every overfull lane is up for sale. The pricing is done. |  | `gm_GetStorageSlotCapacity` | `0x00489ea6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | pricing pass starts | Odd hour and the pricing latch is clear. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `budget` | input | int | 1000 | 0..100000 | ai_spending_budget of the Meister entity (+0x1b8). |
| `owner_total` | input | int | 1000 | 0..100000 | gm_AccumulateTyped2 of the owner's entity table record (0x7f4ca0 + owner slot * 0x21c). |
| `fill_ran` | output | bool | 0 |  | The Notverkauf loop ran. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_MeisterTrade` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00489a70` | [`ai_MeisterTrade.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTrade.c) |
| `ai_MeisterTradeAllgemein` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0048b220` | [`ai_MeisterTradeAllgemein.c`](../../../../src/Develop/DieGildeAddOn/game/ai_MeisterTradeAllgemein.c) |

## Findings

Native code differs from the recovered C source here.

- In the overfull dump native code stores max(stock / 4, 5) at 0x489e54 before it compares the value with the stock. The clamp at 0x489e57 only changes the copy used for the debug line, so the stored sell quantity can exceed the stock. The C body of ai_MeisterTrade clamps the stored value.

## Notes

- Branch structure, loop bounds, integer thresholds (3, 0xc80, 0x1f40, 0x7d00, 5, capacity * 3 / 4) and call targets were read from GOLDTL 0x489b4e to 0x489ea6. The senses of the float comparisons in the margin sale loop (0x489bd0 to 0x489bdb and 0x489c41 to 0x489c62) and the random test formula (random * 1.25 + 0.25 >= ratio) are taken from the reconstructed C and were not decoded from the flag tests.
- ai_MeisterTradeAllgemein runs the same three loops at 0x48b2c0 to 0x48b5c7 with two differences: the margin sale has no owner byte 6 branch, and the bit 8 skip compares stock with gm_GetStorageSlotCapacity / 3 (0x48b2f1 to 0x48b30d) instead of the constant 3. Its overfull threshold is also capacity * 3 / 4 (0x48b541), where the reconstructed C has capacity / 4.
- The debug lines built with sprintf ("Verkauf wegen guter Gewinnspanne", "Notverkauf von %li Einheiten %s") are only formatted when the Meister equals ai_CurrentMeisterBuilding (0x100e748). They are not sent anywhere in these functions.
