# Chronicle demand change

Generated from [`data/events/history-demand-command.json`](../../data/events/history-demand-command.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Town chronicle reader](history-text-reader.md) / [Chronicle command line](history-command-dispatch.md)

The command NACHFRAGE-PLUS_WAFFEN_20 raises or lowers the demand for one class of goods in the active town. Every traded object of that class gets a new price, the given percentage above or below its base price.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/history-demand-command)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 4 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Chronicle demand change](../../svg/events/history-demand-command.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Normal market" as s0
    state "Weapons" as s1
    state "Books" as s2
    state "Finished goods" as s3
    [*] --> s0
    s0 --> s0: command [!syntax_ok]
    s0 --> s1: command [category == 0]
    s0 --> s2: command [category == 1]
    s0 --> s3: command
    s1 --> s1: slot [traded && in_class]
    s1 --> s1: slot
    s1 --> s0: end
    s2 --> s2: slot [traded && in_class]
    s2 --> s2: slot
    s2 --> s0: end
    s3 --> s3: slot [traded && in_class]
    s3 --> s3: slot
    s3 --> s0: end
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Normal market |  | initial | No demand change is being applied. |  |
| Weapons | `0` | normal | The market is searched for weapons. |  |
| Books | `1` | normal | The market is searched for books. |  |
| Finished goods | `2` | normal | The market is searched for finished goods. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Normal market | command | `!syntax_ok` | Normal market | The command word is written wrongly and changes nothing. | returns `0` |  | `hst_AdjustMarketCategoryPrices.c:42` |
| 1 | Normal market | command | `category == 0` | Weapons | Demand for weapons changes, for example in times of war. | `changed = 0` |  | `hst_AdjustMarketCategoryPrices.c:88` |
| 2 | Normal market | command | `category == 1` | Books | Demand for books changes. | `changed = 0` |  | `hst_AdjustMarketCategoryPrices.c:109` |
| 3 | Normal market | command |  | Finished goods | Demand for finished goods changes. | `changed = 0` |  | `hst_AdjustMarketCategoryPrices.c:130` |
| 4 | Weapons | slot | `traded && in_class` | Weapons | This object is a weapon. Its price and value are recalculated and sent to all players. | `price_percent = 100 + percent`<br>`changed = changed + 1` | `eval_ObjektPreis2Credits` `cm_SendUpdateSlot80` | `hst_AdjustMarketCategoryPrices.c:103` |
| 5 | Weapons | slot |  | Weapons | The place is empty, not traded, or holds something other than a weapon. |  |  | `hst_AdjustMarketCategoryPrices.c:94` |
| 6 | Weapons | end |  | Normal market | All prices of this class are adjusted. | returns `1` |  | `hst_AdjustMarketCategoryPrices.c:107` |
| 7 | Books | slot | `traded && in_class` | Books | This object is a book. Its price and value are recalculated and sent to all players. | `price_percent = 100 + percent`<br>`changed = changed + 1` | `eval_ObjektPreis2Credits` `cm_SendUpdateSlot80` | `hst_AdjustMarketCategoryPrices.c:124` |
| 8 | Books | slot |  | Books | The place is empty, not traded, or holds something other than a book. |  |  | `hst_AdjustMarketCategoryPrices.c:115` |
| 9 | Books | end |  | Normal market | All prices of this class are adjusted. | returns `1` |  | `hst_AdjustMarketCategoryPrices.c:128` |
| 10 | Finished goods | slot | `traded && in_class` | Finished goods | This object is a finished product. Its price and value are recalculated and sent to all players. | `price_percent = 100 + percent`<br>`changed = changed + 1` | `eval_ObjektPreis2Credits` `cm_SendUpdateSlot80` | `hst_AdjustMarketCategoryPrices.c:145` |
| 11 | Finished goods | slot |  | Finished goods | The place is empty, not traded, or holds something other than a finished product. |  |  | `hst_AdjustMarketCategoryPrices.c:136` |
| 12 | Finished goods | end |  | Normal market | All prices of this class are adjusted. | returns `1` |  | `hst_AdjustMarketCategoryPrices.c:153` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `command` | NACHFRAGE | A chronicle entry changes the demand for a class of goods. |
| `slot` | next market place | The next of the 85 market places of the town is examined. |
| `end` | market finished | All 85 market places of the town have been examined. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `syntax_ok` | input | bool | 1 |  | Dash, PLUS or MINUS, a known goods class and the underscores are in place. |
| `category` | input | int | 0 | 0 = WAFFEN (weapons), 1 = BUECHER (books), 2 = ENDPRODUKTE (finished goods) | Class of goods whose demand changes. |
| `percent` | input | int | 20 |  | Change in percent, negative for MINUS. Read with atoi and not limited, so MINUS above 100 gives a negative price. |
| `traded` | input | bool | 1 |  | The market place (one of 85) holds an object and is active. |
| `in_class` | input | bool | 1 |  | The object belongs to the goods class: a weapon table entry, object kind 8 (books) or kind 0x20 (finished goods). |
| `price_percent` | output | int | 100 |  | New price of the last changed object in percent of its base price. |
| `changed` | output | int | 0 | 0..85 | How many traded goods got a new price from this command. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `hst_AdjustMarketCategoryPrices` | C source | RELOC | GOLDTL `0x004b1320` | [`hst_AdjustMarketCategoryPrices.c`](../../../../src/Develop/DieGildeAddOn/game/hst_AdjustMarketCategoryPrices.c) |

## Notes

- The price is always calculated from the base price, so repeated commands do not add up.
- What later brings the price back to normal is not part of this function.
