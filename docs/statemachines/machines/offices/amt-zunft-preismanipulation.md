# Guild price manipulation

Generated from [`data/offices/amt-zunft-preismanipulation.json`](../../data/offices/amt-zunft-preismanipulation.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Guild master privileges (three tiers)](amt-zunft-privileges.md)

Execution of the tier 1 guild privilege (Preismanipulation). The best building of the chosen guild's trade is found, one or two of its products are picked at random, and their market price in the active town is scaled up or down by an amount that grows with the actor's skill. All players are told.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-zunft-preismanipulation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Guild price manipulation](../../svg/offices/amt-zunft-preismanipulation.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Validate request" as s1
    state "Find building and products" as s2
    state "Change market prices" as s3
    state "Nothing done" as s4
    state "Prices changed" as s5
    [*] --> s0
    s0 --> s1: exec
    s1 --> s4: [request_kind != 3]
    s1 --> s4: [direction != 1 && direction != -1]
    s1 --> s4: [guild ＜ 1 || guild ＞ 7]
    s1 --> s4: [!category_known]
    s1 --> s2
    s2 --> s4: [!building_found]
    s2 --> s4: [!recipe_found]
    s2 --> s4: [products == 0]
    s2 --> s3
    s3 --> s4: [!market_has_first]
    s3 --> s5: [market_has_second && products ＞ 1]
    s3 --> s5
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No manipulation is running. |  |
| Validate request |  | choice | The request must name a guild 1 to 7 and a direction. |  |
| Find building and products |  | choice | The highest level building of the guild's trade decides which goods can be manipulated. |  |
| Change market prices |  | choice | The price factor of the picked goods is scaled in the town market. |  |
| Nothing done |  | final | The function returns 0 and the privilege is not marked as used. |  |
| Prices changed |  | final | The market shows the new prices, the actor lost 3 action points and every player got the news. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec |  | Validate request | The result fields of the request are cleared and the request is checked. | `goods_changed = 0`<br>`marked = 0` |  | `gm_ExecZunftPreismanipulation:24` |
| 1 | Validate request | automatic | `request_kind != 3` | Nothing done | The request is not a price manipulation request. |  |  | `gm_ExecZunftPreismanipulation:26` |
| 2 | Validate request | automatic | `direction != 1 && direction != -1` | Nothing done | The request names neither a price rise nor a price cut. |  |  | `gm_ExecZunftPreismanipulation:29` |
| 3 | Validate request | automatic | `guild < 1 \|\| guild > 7` | Nothing done | The guild number is out of range. |  |  | `gm_ExecZunftPreismanipulation:32` |
| 4 | Validate request | automatic | `!category_known` | Nothing done | The guild has no building category. |  |  | `gm_ExecZunftPreismanipulation:36` |
| 5 | Validate request | automatic |  | Find building and products | The request is valid. The town's buildings of the guild's trade are searched. |  | `gm_MapZunftToBuildingCategory` `gm_StartFilteredEntitySearch` | `gm_ExecZunftPreismanipulation:39` |
| 6 | Find building and products | automatic | `!building_found` | Nothing done | The town has no such building, so the guild has no goods to manipulate. |  |  | `gm_ExecZunftPreismanipulation:51` |
| 7 | Find building and products | automatic | `!recipe_found` | Nothing done | The building type produces nothing according to the recipe table. |  |  | `gm_ExecZunftPreismanipulation:63` |
| 8 | Find building and products | automatic | `products == 0` | Nothing done | The recipe row lists no products. |  |  | `gm_ExecZunftPreismanipulation:77` |
| 9 | Find building and products | automatic |  | Change market prices | The products are shuffled and the first one or two are picked. The factor is 1.2 + (random + 1) * skill * 0.4 for a rise, or 1.0 minus (0.2 + (random + 1) * skill * 0.3) for a cut, with skill number 2 of the actor. |  | `gm_GenerateShuffledIndices` `gm_GetEntitySkill` `gm_RandomFloat01` | `gm_ExecZunftPreismanipulation:80` |
| 10 | Change market prices | automatic | `!market_has_first` | Nothing done | The market does not trade the first product. Nothing changes and the privilege stays unused. |  |  | `gm_ExecZunftPreismanipulation:97` |
| 11 | Change market prices | automatic | `market_has_second && products > 1` | Prices changed | Both goods get the new price factor. The privilege is marked used, the actor loses 3 action points, players get text 0x1655 (rise) or 0x1659 (cut) and the acting local player sees it as a message box. | `goods_changed = 2`<br>`marked = 1` | `cm_SendMarktSlotDelta` `cm_RequestChangeBits` `gm_ModifyHealth` `he_PostEntityMessage` `d2_ShowModalMessageBox` | `gm_ExecZunftPreismanipulation:104` |
| 12 | Change market prices | automatic |  | Prices changed | Only the first product gets the new price factor. The same mark, action point cost and news follow. | `goods_changed = 1`<br>`marked = 1` | `cm_SendMarktSlotDelta` `cm_RequestChangeBits` `gm_ModifyHealth` `he_PostEntityMessage` `d2_ShowModalMessageBox` | `gm_ExecZunftPreismanipulation:101` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | gm_ExecZunftPreismanipulation(actor, packet) | The dialog or the AI action starts the manipulation with a filled request. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `request_kind` | input | int | 3 |  | packet[0]. Must be 3. |
| `guild` | input | int | 1 | 0..8 | packet[1], the guild number 1 to 7. |
| `direction` | input | int | 1 | -1..1 | packet[2]: 1 raise prices, -1 lower prices. |
| `category_known` | input | bool | 1 |  | gm_MapZunftToBuildingCategory returned a building category for the guild. |
| `building_found` | input | bool | 1 |  | A building of that category with a prototype level above 0 exists. |
| `recipe_found` | input | bool | 1 |  | One of the 37 recipe rows belongs to the building type. |
| `products` | input | int | 2 | 0..10 | Nonzero product ids in the recipe row. |
| `market_has_first` | input | bool | 1 |  | The active town's market has a slot for the first product. |
| `market_has_second` | input | bool | 1 |  | The market has a slot for the second product. |
| `goods_changed` | output | int | 0 |  | Number of market prices changed. Their ids are returned in packet[3] and packet[4]. |
| `marked` | output | bool | 0 |  | 1 when the used bit 0x4000000 was requested. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_ExecZunftPreismanipulation` | C source | RELOC | GOLDTL `0x004eb3e0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- The function returns 0 on every path, also after a successful manipulation. Callers read packet[3] and packet[4].
- The news text is built from a random variant (0x1656 to 0x1658 for a rise, 0x165a to 0x165c for a cut) plus the guild name id 0x1648 + guild and the two product name ids. With a single product the second name id is built from product id 0.
- Addresses: GOLD 0x004e9660, GOLDDE 0x004e9660, GOLDTL 0x004eb3e0 and GOLDDETL 0x004d7830.
