# Yearly town price update

Generated from [`data/game-rules/town-season-price-update.json`](../../data/game-rules/town-season-price-update.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md) / [Round change update](round-update.md)

gm_UpdateTownSeasonPrices refreshes the goods table of one town. It reads the size of the town for the current date from a curve of yearly points, then moves basis stock, supply and price of all 85 goods, and on the host refreshes what is on offer.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/town-season-price-update)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![Yearly town price update](../../svg/game-rules/town-season-price-update.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Find the year on the curve" as s1
    state "Apply the town factor" as s2
    state "Going through the goods" as s3
    state "Where does the supply come from?" as s4
    state "Produced in town?" as s5
    state "Refresh the offer?" as s6
    state "Town updated" as s7
    [*] --> s0
    s0 --> s1: town
    s7 --> s1: town
    s1 --> s2: [curve_pos == 0]
    s1 --> s2: [curve_pos == 1]
    s1 --> s2: [curve_pos == 2]
    s1 --> s2
    s2 --> s3
    s3 --> s4: good [kind != 0x17 && kind != 0x25]
    s3 --> s4: good
    s4 --> s5: [active_town]
    s4 --> s5
    s5 --> s3: [supply_fixed]
    s5 --> s3
    s3 --> s6: goods-end
    s6 --> s7: [host]
    s6 --> s7
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No town is being updated. |  |
| Find the year on the curve |  | choice | The curve lists town values with the years in which they are reached: inhabitants per year from the town's city file (section A - EINWOHNER). The current year selects the part to use. |  |
| Apply the town factor |  | choice | The curve value is multiplied by the factor of the town in thousandths. |  |
| Going through the goods |  | normal | The 85 goods slots of the town are refreshed one after the other. |  |
| Where does the supply come from? |  | choice | In the active town the supply is what its businesses can produce; elsewhere a stored figure is used. |  |
| Produced in town? |  | choice | For a good with known producers the basis stock is the supply itself. |  |
| Refresh the offer? |  | choice | Only the host decides which goods are on sale. |  |
| Town updated |  | normal | Prices and stocks of the town are current. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | town |  | Find the year on the curve | The update of a town starts with the current date. |  | `gm_PackGameTime` | `0x005020f1` |
| 1 | Town updated | town |  | Find the year on the curve | The update of the next town starts. |  | `gm_PackGameTime` | `0x005020f1` |
| 2 | Find the year on the curve | automatic | `curve_pos == 0` | Apply the town factor | The year is at or past the last segment: the last value stays in force. | `town_size = value_b` |  | `0x00502156` |
| 3 | Find the year on the curve | automatic | `curve_pos == 1` | Apply the town factor | The year equals a point: the value moves from that point toward the next one, month by month. | `town_size = months * (value_b - value_a) / span + value_a` |  | `0x00502185` |
| 4 | Find the year on the curve | automatic | `curve_pos == 2` | Apply the town factor | The year lies between two points: the value is interpolated by months. | `town_size = months * (value_b - value_a) / span + value_a` |  | `0x005021d7` |
| 5 | Find the year on the curve | automatic |  | Apply the town factor | The year is before the first point: the value of the second entry is used. | `town_size = value_b` |  | `0x00502233` |
| 6 | Apply the town factor | automatic |  | Going through the goods | The town factor is applied. A second curve with the same rules, the town's splendour (Prunk, wealth in percent) from its city file, fills row field +8 with factor +0xc. | `town_size = town_size * scale / 1000` |  | `0x0050225b` |
| 7 | Going through the goods | good | `kind != 0x17 && kind != 0x25` | Where does the supply come from? | The basis stock moves halfway toward the demand of the town. | `basis = (target + basis) / 2` | `gm_CalcTownSlotTargetStock` | `0x005023ae` |
| 8 | Going through the goods | good |  | Where does the supply come from? | Goods of kind 0x17 and 0x25 keep their basis stock. |  |  | `0x005023cd` |
| 9 | Where does the supply come from? | automatic | `active_town` | Produced in town? | The output of the producing buildings in town is added up, then the price is recomputed. | `supply = production` | `gm_CalcTownSlotProductionSupply` `gm_CalcMarketSlotPrice` | `0x005023da` |
| 10 | Where does the supply come from? | automatic |  | Produced in town? | Another town uses its stored supply figure (slot +0x30), then the price is recomputed. | `supply = production` | `gm_CalcMarketSlotPrice` | `0x005023e7` |
| 11 | Produced in town? | automatic | `supply_fixed` | Going through the goods | The good has known producers, so its basis stock becomes the supply. The four trade counters of the slot are cleared. | `basis = supply` |  | `0x00502400` |
| 12 | Produced in town? | automatic |  | Going through the goods | The basis stock stays. The four trade counters of the slot are cleared. |  |  | `0x00502406` |
| 13 | Going through the goods | goods-end |  | Refresh the offer? | The town has new prices and stocks for all 85 goods. The last question is which of them are on offer. |  |  | `0x00502422` |
| 14 | Refresh the offer? | automatic | `host` | Town updated | The host refreshes the list of goods on sale. cm_SendRandomMarktSlotDelta then, with chance 1 in 4, halves the price factor and price of one random slot 0 to 83 of the active town if that slot is on offer; its 1.5 branch never runs because gm_RandomMod(1) is always 0. It is called for every town, but always changes the active town. |  | `gm_UpdateMarketStockSlots` `cm_SendRandomMarktSlotDelta` | `0x0050242c` |
| 15 | Refresh the offer? | automatic |  | Town updated | A network client receives the offer from the host. |  |  | `0x0050243a` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `town` | gm_UpdateTownSeasonPrices(town, time) | The round update calls it for each town. |
| `good` | Next good | The loop reaches the next of the 85 goods slots. |
| `goods-end` | All goods done | The loop over the 85 slots is finished. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `curve_pos` | input | int | 2 | 0 = at or past the last segment, 1 = exactly the year of a point, 2 = between two points, 3 = before the first point | Where the current year lies on the curve. |
| `value_a` | input | int | 1000 | 0..100000 | Curve value at the start of the segment. |
| `value_b` | input | int | 2000 | 0..100000 | Curve value at the end of the segment, or the single value used outside the segments. |
| `months` | input | int | 6 | 0..1200 | Months since the start of the segment. |
| `span` | input | int | 120 | 1..1200 | Length of the segment in months. |
| `scale` | input | int | 1000 | 0..10000 | Town factor in thousandths (row field +4). |
| `kind` | input | int | 1 | 0..255 | Prototype kind byte of the good. 0x17 and 0x25 have no basis stock. |
| `target` | input | int | 40 | 0..100000 | gm_CalcTownSlotTargetStock: demand of the town for the good, from its size. |
| `active_town` | input | bool | 1 |  | The town is gm_ActiveTownIndex, the one the game is played in. |
| `supply_fixed` | input | bool | 0 |  | The good lists a building kind that produces it (entry kind at slot +0x40 is nonzero). |
| `production` | input | int | 30 | 0..100000 | Supply from the production buildings of the active town, or the stored supply of another town. |
| `host` | input | bool | 1 |  | There is no client socket, so this machine owns the market. |
| `town_size` | output | int | 0 |  | Town row field +0, the population from the Einwohner curve, used when demand is computed for towns other than 0. |
| `basis` | internal | int | 20 |  | Basis stock of the good (slot +0x20), the reference amount for its price. |
| `supply` | output | int | 0 |  | Supply of the good (slot +0x34). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateTownSeasonPrices` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005020e0` | [`gm_UpdateTownSeasonPrices.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateTownSeasonPrices.c) |
| `gm_UpdateAllTownSeasonPrices` | C source | RELOC | GOLDTL `0x005016c0` | [`gm_UpdateAllTownSeasonPrices.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateAllTownSeasonPrices.c) |
| `gm_UpdateMarketStockSlots` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005017a0` | [`gm_UpdateMarketStockSlots.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateMarketStockSlots.c) |

## Notes

- gm_UpdateTownSeasonPrices is SIZE_MISMATCH in GoldTL and GOLDDETL. The GoldTL native code (0x005020e0, 866 bytes) was read in full and agrees with the C body.
- Reading row field +0 as the town size comes from gm_CalcTownSlotTargetStock, which uses it where town 0 uses gm_CityPopulation. Row field +8 (GoldTL 0x0085ab88 plus town times 0x2a90) is written here from the second curve and read back by ls_LoadTownData (0x00524088). A byte search of the GoldTL executable finds the absolute address 0x0085ab88 only in this function (0x005022b9 to 0x00502383) and in ls_LoadTownData; a reader through a row pointer plus 8 was not found. The curves are the town's yearly points from its gamedata/cities/<town>.ini, loaded by gm_LoadCityIniData into gm_TownTable rows of 0x2f4 bytes (gm_LoadCityIniData.c:78-91): the first curve is section A - EINWOHNER (year, inhabitants), the second section A - PRUNK, commented in the game's city files as year and Reichtum (wealth) in percent. Row field +0 is therefore the population and row field +8 the town's splendour (Prunk) percent scaled by factor +0xc. Which code reads field +8 later was not found.
- The price is computed before the basis stock is replaced by the supply, so a new basis affects the price one round later.
- How the offer of a foreign town changes is in market-foreign-slot. For the active town gm_UpdateMarketStockSlots marks a good when a building of the town holds it or a good made from it, then adds or removes it at the market stands.
- The Gold edition has the same function under the name gm_UpdateCityMarketAndPrices.
