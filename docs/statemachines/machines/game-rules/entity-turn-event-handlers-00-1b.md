# Random turn event handlers 0x00 to 0x1b

Generated from [`data/game-rules/entity-turn-event-handlers-00-1b.json`](../../data/game-rules/entity-turn-event-handlers-00-1b.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md) / [Random turn event dispatcher](entity-turn-event-dispatch.md)

Outcome of each random turn event (Zufallsereignis) handler in this opcode range. Every handler looks up the entity, tests its preconditions and returns 1 (entity missing), 0x400 (declined) or 0 (applied).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/entity-turn-event-handlers-00-1b)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 32 | 117 | `msg->op` |

Reviewed: a second reader compared every transition with the code.

![Random turn event handlers 0x00 to 0x1b](../../svg/game-rules/entity-turn-event-handlers-00-1b.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Route by opcode" as s1
    state "0x00 Tax refund" as s2
    state "0x01 Speculation gain" as s3
    state "0x02 Bribe from an office applicant" as s4
    state "0x03 Card game win" as s5
    state "0x04 Church tithe refund" as s6
    state "0x09 Customs duty refund" as s7
    state "0x0a Smuggling profit" as s8
    state "0x0b Antique shards sold" as s9
    state "0x0c Back-tax demand" as s10
    state "0x0d Mining speculation loss" as s11
    state "0x0e Pickpocket steals money" as s12
    state "0x11 Fine for smutty songs" as s13
    state "0x14 Estates in Atlantis" as s14
    state "0x15 Attack prevented" as s15
    state "0x16 Advice on loose trousers" as s16
    state "0x17 Rescue from footpads" as s17
    state "0x18 Orphanage donation" as s18
    state "0x19 Fraternity exhibition" as s19
    state "0x1a Remark on clothes" as s20
    state "0x1b Cat's tail" as s21
    state "0x05 Inheritance" as s22
    state "0x06 Purse from a stranger" as s23
    state "0x07 Purse dropped by a drunkard" as s24
    state "0x08 Purse found in the street" as s25
    state "0x0f Church tithe arrears" as s26
    state "0x10 Charitable donation" as s27
    state "0x12 Dowry for a relative" as s28
    state "0x13 Education of poor children" as s29
    state "Handler outside this machine" as s30
    state "Returned" as s31
    [*] --> s0
    s0 --> s1: handle
    s31 --> s1: handle
    s1 --> s2: [op == 0x00]
    s2 --> s31: [!entity_found]
    s2 --> s31
    s1 --> s3: [op == 0x01]
    s3 --> s31: [!entity_found]
    s3 --> s31: [!cond]
    s3 --> s31
    s1 --> s4: [op == 0x02]
    s4 --> s31: [!entity_found]
    s4 --> s31: [!cond]
    s4 --> s31
    s1 --> s5: [op == 0x03]
    s5 --> s31: [!entity_found]
    s5 --> s31: [!cond]
    s5 --> s31
    s1 --> s6: [op == 0x04]
    s6 --> s31: [!entity_found]
    s6 --> s31: [!cond]
    s6 --> s31
    s1 --> s7: [op == 0x09]
    s7 --> s31: [!entity_found]
    s7 --> s31
    s1 --> s8: [op == 0x0a]
    s8 --> s31: [!entity_found]
    s8 --> s31
    s1 --> s9: [op == 0x0b]
    s9 --> s31: [!entity_found]
    s9 --> s31
    s1 --> s10: [op == 0x0c]
    s10 --> s31: [!entity_found]
    s10 --> s31: [!cond]
    s10 --> s31: [shielded]
    s10 --> s31
    s1 --> s11: [op == 0x0d]
    s11 --> s31: [!entity_found]
    s11 --> s31: [shielded]
    s11 --> s31
    s1 --> s12: [op == 0x0e]
    s12 --> s31: [!entity_found]
    s12 --> s31: [shielded]
    s12 --> s31
    s1 --> s13: [op == 0x11]
    s13 --> s31: [!entity_found]
    s13 --> s31: [shielded]
    s13 --> s31: [!cond]
    s13 --> s31
    s1 --> s14: [op == 0x14]
    s14 --> s31: [!entity_found]
    s14 --> s31: [shielded]
    s14 --> s31
    s1 --> s15: [op == 0x15]
    s15 --> s31: [!entity_found]
    s15 --> s31: [!cond]
    s15 --> s31
    s1 --> s16: [op == 0x16]
    s16 --> s31: [!entity_found]
    s16 --> s31: [!cond]
    s16 --> s31
    s1 --> s17: [op == 0x17]
    s17 --> s31: [!entity_found]
    s17 --> s31: [!cond]
    s17 --> s31
    s1 --> s18: [op == 0x18]
    s18 --> s31: [!entity_found]
    s18 --> s31: [shielded]
    s18 --> s31: [!cond]
    s18 --> s31
    s1 --> s19: [op == 0x19]
    s19 --> s31: [!entity_found]
    s19 --> s31: [!cond]
    s19 --> s31: [shielded]
    s19 --> s31
    s1 --> s20: [op == 0x1a]
    s20 --> s31: [!entity_found]
    s20 --> s31: [shielded]
    s20 --> s31: [!cond]
    s20 --> s31
    s1 --> s21: [op == 0x1b]
    s21 --> s31: [!entity_found]
    s21 --> s31: [shielded]
    s21 --> s31: [!cond]
    s21 --> s31
    s1 --> s22: [op == 0x05]
    s22 --> s31: [!entity_found]
    s22 --> s31
    s1 --> s23: [op == 0x06]
    s23 --> s31: [!entity_found]
    s23 --> s31
    s1 --> s24: [op == 0x07]
    s24 --> s31: [!entity_found]
    s24 --> s31: [!cond]
    s24 --> s31
    s1 --> s25: [op == 0x08]
    s25 --> s31: [!entity_found]
    s25 --> s31
    s1 --> s26: [op == 0x0f]
    s26 --> s31: [!entity_found]
    s26 --> s31: [shielded]
    s26 --> s31: [!cond]
    s26 --> s31
    s1 --> s27: [op == 0x10]
    s27 --> s31: [!entity_found]
    s27 --> s31: [!cond]
    s27 --> s31: [shielded]
    s27 --> s31
    s1 --> s28: [op == 0x12]
    s28 --> s31: [!entity_found]
    s28 --> s31: [shielded]
    s28 --> s31
    s1 --> s29: [op == 0x13]
    s29 --> s31: [!entity_found]
    s29 --> s31: [shielded]
    s29 --> s31
    s1 --> s30
    s30 --> s31
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No random event is being applied. |  |
| Route by opcode |  | choice | The event number selects which random event (Zufallsereignis) happens to the entity. |  |
| 0x00 Tax refund | `0x00` | normal | A windfall: the entity gains 1 to 3 percent of its wealth. |  |
| 0x01 Speculation gain | `0x01` | normal | A money gain that holders of office 0x0e never get. |  |
| 0x02 Bribe from an office applicant | `0x02` | normal | An applicant for an office (the rank 3 holder of the entity's office group) gives the entity money and asks for its vote. |  |
| 0x03 Card game win | `0x03` | normal | A second money gain that holders of office 0x0e never get. |  |
| 0x04 Church tithe refund | `0x04` | normal | A money gain for every occupation group except group 7. |  |
| 0x09 Customs duty refund | `0x09` | normal | A windfall of 2 to 4 percent of the entity's wealth. |  |
| 0x0a Smuggling profit | `0x0a` | normal | A small bonus of 1.25 or 2.5 percent of the entity's wealth. |  |
| 0x0b Antique shards sold | `0x0b` | normal | A small bonus of a few 120ths of the entity's wealth. |  |
| 0x0c Back-tax demand | `0x0c` | normal | A loss of 1 to 3 percent of wealth that holders of office 0x0e never suffer. |  |
| 0x0d Mining speculation loss | `0x0d` | normal | A money loss. |  |
| 0x0e Pickpocket steals money | `0x0e` | normal | A loss of 1 or 2 percent of wealth. |  |
| 0x11 Fine for smutty songs | `0x11` | normal | A loss of 1 to 3 percent of wealth in a story that involves another person. |  |
| 0x14 Estates in Atlantis | `0x14` | normal | A travelling salesman sells the entity estates in Atlantis: it loses 1 to 3 percent of its wealth for 2 to 16 hectares. |  |
| 0x15 Attack prevented | `0x15` | normal | A random person comes to like the entity more. |  |
| 0x16 Advice on loose trousers | `0x16` | normal | Someone already friendly comes to like the entity more. |  |
| 0x17 Rescue from footpads | `0x17` | normal | Someone already friendly comes to like the entity more, by a wider random amount. |  |
| 0x18 Orphanage donation | `0x18` | normal | The entity donates to the orphanage and wins the favor of the clergy, the owners of all class 7 buildings (Church, Abbey, Cathedral). |  |
| 0x19 Fraternity exhibition | `0x19` | normal | A person of imperial rank spends money and wins favor with everyone of the same occupation group. |  |
| 0x1a Remark on clothes | `0x1a` | normal | A random person comes to like the entity less. |  |
| 0x1b Cat's tail | `0x1b` | normal | A random person comes to like the entity much less. |  |
| 0x05 Inheritance | `0x05` | normal | An inheritance from a distant relative: the entity gains 2 to 5 percent of its wealth. |  |
| 0x06 Purse from a stranger | `0x06` | normal | A windfall: the entity gains 1 to 3 percent of its wealth. |  |
| 0x07 Purse dropped by a drunkard | `0x07` | normal | A drunkard at the market drops a purse; it needs a tavern (class 0x16: Tavern, Public House, Inn) in town. The entity gains 2 to 6 percent of its wealth. |  |
| 0x08 Purse found in the street | `0x08` | normal | A windfall: the entity gains 1 to 3 percent of its wealth, 2 to 4 percent in GOLD. |  |
| 0x0f Church tithe arrears | `0x0f` | normal | A loss that spares one group of occupations: the entity loses 1 to 4 percent of its wealth. |  |
| 0x10 Charitable donation | `0x10` | normal | A loss that only hits office holders: the entity loses 1 to 4 percent of its wealth. |  |
| 0x12 Dowry for a relative | `0x12` | normal | A small loss: the entity loses 1 or 2 percent of its wealth. |  |
| 0x13 Education of poor children | `0x13` | normal | A small loss with another text than event 0x12: the entity loses 1 or 2 percent of its wealth. |  |
| Handler outside this machine |  | normal | The event number belongs to a handler documented in a sibling machine. |  |
| Returned |  | normal | The handler has answered: applied, declined or target missing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | handle |  | Route by opcode | A random turn event arrives for one entity. |  |  | `gm_entity_turn_events.c:47` |
| 1 | Returned | handle |  | Route by opcode | The next random turn event arrives. |  |  | `gm_entity_turn_events.c:47` |
| 2 | Route by opcode | automatic | `op == 0x00` | 0x00 Tax refund | Event 0x00 is handled by gm_HandleMsg00DebitWealth. A windfall: the entity gains 1 to 3 percent of its wealth. |  |  | `0x006811b8` |
| 3 | 0x00 Tax refund | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg00DebitWealth.c:29` |
| 4 | 0x00 Tax refund | automatic |  | Returned | The event happens. The entity receives (rand(3) + 1) percent of its own wealth from nowhere (source -1). The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleMsg00DebitWealth.c:35` |
| 5 | Route by opcode | automatic | `op == 0x01` | 0x01 Speculation gain | Event 0x01 is handled by gm_HandleMsg01DebitWealth. A money gain that holders of office 0x0e never get. |  |  | `0x006811bc` |
| 6 | 0x01 Speculation gain | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg01DebitWealth.c:28` |
| 7 | 0x01 Speculation gain | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when the entity does not hold office 0x0e (Amt byte +0x166). | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg01DebitWealth.c:31` |
| 8 | 0x01 Speculation gain | automatic |  | Returned | The event happens. The entity receives (rand(3) + 2) percent of its wealth, 2 to 4 percent, from nowhere (source -1). The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleMsg01DebitWealth.c:39` |
| 9 | Route by opcode | automatic | `op == 0x02` | 0x02 Bribe from an office applicant | Event 0x02 is handled by gm_HandleMsg02PayOfficeHolder. An applicant for an office (the rank 3 holder of the entity's office group) gives the entity money and asks for its vote. |  |  | `0x006811c0` |
| 10 | 0x02 Bribe from an office applicant | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg02PayOfficeHolder.c:40` |
| 11 | 0x02 Bribe from an office applicant | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when the entity holds an office of group 1 to 6 and a person of kind 3 or 4 holds a rank 3 office of that group. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg02PayOfficeHolder.c:43` |
| 12 | 0x02 Bribe from an office applicant | automatic |  | Returned | The event happens. The rank 3 office holder of the entity's office group pays the entity (rand(4) + 2) percent of the holder's wealth. The entity is told by a message. | `ret = 0`<br>returns `0` | `amt_GetOfficeGroup` `amt_FindOfficeSlotsByKind` `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleMsg02PayOfficeHolder.c:93` |
| 13 | Route by opcode | automatic | `op == 0x03` | 0x03 Card game win | Event 0x03 is handled by gm_HandleMsg03DebitWealth. A second money gain that holders of office 0x0e never get. |  |  | `0x006811c4` |
| 14 | 0x03 Card game win | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg03DebitWealth.c:27` |
| 15 | 0x03 Card game win | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when the entity does not hold office 0x0e. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg03DebitWealth.c:30` |
| 16 | 0x03 Card game win | automatic |  | Returned | The event happens. The entity receives (rand(3) + 1) percent of its wealth, 1 to 3 percent, from nowhere (source -1); the 1 is the double dbl_1_0_alt at GoldTL 0x006629c8. The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleMsg03DebitWealth.c:38` |
| 17 | Route by opcode | automatic | `op == 0x04` | 0x04 Church tithe refund | Event 0x04 is handled by gm_HandleMsg04DebitWealth. A money gain for every occupation group except group 7. |  |  | `0x006811c8` |
| 18 | 0x04 Church tithe refund | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg04DebitWealth.c:25` |
| 19 | 0x04 Church tithe refund | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when the entity's occupation is not in stat range 7 (gm_MapEntityStatRange). | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg04DebitWealth.c:28` |
| 20 | 0x04 Church tithe refund | automatic |  | Returned | The event happens. The entity receives (rand(4) + 1) percent of its wealth, 1 to 4 percent, from nowhere (source -1). The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleMsg04DebitWealth.c:35` |
| 21 | Route by opcode | automatic | `op == 0x09` | 0x09 Customs duty refund | Event 0x09 is handled by gm_HandleDebitPercentMsg. A windfall of 2 to 4 percent of the entity's wealth. |  |  | `0x006811dc` |
| 22 | 0x09 Customs duty refund | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleDebitPercentMsg.c:29` |
| 23 | 0x09 Customs duty refund | automatic |  | Returned | The event happens. The entity receives (rand(3) + 2) percent of its wealth (source -1). The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleDebitPercentMsg.c:37` |
| 24 | Route by opcode | automatic | `op == 0x0a` | 0x0a Smuggling profit | Event 0x0a is handled by gm_HandleMsg0aGrantBonus. A small bonus of 1.25 or 2.5 percent of the entity's wealth. |  |  | `0x006811e0` |
| 25 | 0x0a Smuggling profit | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg0aGrantBonus.c:26` |
| 26 | 0x0a Smuggling profit | automatic |  | Returned | The event happens. The entity receives (rand(2) + 1) * 1.25 percent of its wealth (source -1). The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleMsg0aGrantBonus.c:33` |
| 27 | Route by opcode | automatic | `op == 0x0b` | 0x0b Antique shards sold | Event 0x0b is handled by gm_HandleMsg0bGrantBonus. A small bonus of a few 120ths of the entity's wealth. |  |  | `0x006811e4` |
| 28 | 0x0b Antique shards sold | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg0bGrantBonus.c:26` |
| 29 | 0x0b Antique shards sold | automatic |  | Returned | The event happens. The entity receives wealth * (rand(3) + 2) / 120, 2 to 4 120ths of its wealth (source -1). The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleMsg0bGrantBonus.c:33` |
| 30 | Route by opcode | automatic | `op == 0x0c` | 0x0c Back-tax demand | Event 0x0c is handled by gm_HandleEntityMsg0c. A loss of 1 to 3 percent of wealth that holders of office 0x0e never suffer. |  |  | `0x006811e8` |
| 31 | 0x0c Back-tax demand | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleEntityMsg0c.c:28` |
| 32 | 0x0c Back-tax demand | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when the entity does not hold office 0x0e. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleEntityMsg0c.c:31` |
| 33 | 0x0c Back-tax demand | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleEntityMsg0c.c:34` |
| 34 | 0x0c Back-tax demand | automatic |  | Returned | The event happens. The entity loses (rand(3) + 1) percent of its wealth (destination -1). The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleEntityMsg0c.c:42` |
| 35 | Route by opcode | automatic | `op == 0x0d` | 0x0d Mining speculation loss | Event 0x0d is handled by gm_HandleMsg0dGrantBonus. A money loss. |  |  | `0x006811ec` |
| 36 | 0x0d Mining speculation loss | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg0dGrantBonus.c:27` |
| 37 | 0x0d Mining speculation loss | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg0dGrantBonus.c:30` |
| 38 | 0x0d Mining speculation loss | automatic |  | Returned | The event happens. The entity loses (rand(3) + 2) percent of its wealth, 2 to 4 percent (destination -1). The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleMsg0dGrantBonus.c:37` |
| 39 | Route by opcode | automatic | `op == 0x0e` | 0x0e Pickpocket steals money | Event 0x0e is handled by gm_HandleMsg0eGrantBonus. A loss of 1 or 2 percent of wealth. |  |  | `0x006811f0` |
| 40 | 0x0e Pickpocket steals money | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg0eGrantBonus.c:29` |
| 41 | 0x0e Pickpocket steals money | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg0eGrantBonus.c:32` |
| 42 | 0x0e Pickpocket steals money | automatic |  | Returned | The event happens. The entity loses (rand(2) + 1) percent of its wealth and is told by a message. If the amount exceeds the wealth (possible only with negative wealth) it returns 0 without a transfer and without a message (line 35). | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleMsg0eGrantBonus.c:40` |
| 43 | Route by opcode | automatic | `op == 0x11` | 0x11 Fine for smutty songs | Event 0x11 is handled by gm_HandleMsg11GrantBonus. A loss of 1 to 3 percent of wealth in a story that involves another person. |  |  | `0x006811fc` |
| 44 | 0x11 Fine for smutty songs | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg11GrantBonus.c:51` |
| 45 | 0x11 Fine for smutty songs | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg11GrantBonus.c:54` |
| 46 | 0x11 Fine for smutty songs | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when ai_FindEntityInFavorRange finds another person and gm_ResolveEntityById resolves it. The message names that person. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg11GrantBonus.c:60` |
| 47 | 0x11 Fine for smutty songs | automatic |  | Returned | The event happens. The entity loses (rand(3) + 1) percent of its wealth. The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleMsg11GrantBonus.c:70` |
| 48 | Route by opcode | automatic | `op == 0x14` | 0x14 Estates in Atlantis | Event 0x14 is handled by gm_HandleMsg14FineEntity. A travelling salesman sells the entity estates in Atlantis: it loses 1 to 3 percent of its wealth for 2 to 16 hectares. |  |  | `0x00681208` |
| 49 | 0x14 Estates in Atlantis | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg14FineEntity.c:29` |
| 50 | 0x14 Estates in Atlantis | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg14FineEntity.c:32` |
| 51 | 0x14 Estates in Atlantis | automatic |  | Returned | The event happens. The entity loses (rand(3) + 1) percent of its wealth. The text also gets rand(15) + 2, the hectares bought. The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleMsg14FineEntity.c:37` |
| 52 | Route by opcode | automatic | `op == 0x15` | 0x15 Attack prevented | Event 0x15 is handled by gm_HandleMsg15BoostFavor. A random person comes to like the entity more. |  |  | `0x0068120c` |
| 53 | 0x15 Attack prevented | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg15BoostFavor.c:35` |
| 54 | 0x15 Attack prevented | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when gm_FindEntityCandidatesInRange finds one other person. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg15BoostFavor.c:39` |
| 55 | 0x15 Attack prevented | automatic |  | Returned | The event happens. The favor between the entity and that person rises by rand(4) * 2 + 4. The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestCopyEntityData` `he_PostEntityMessage` | `gm_HandleMsg15BoostFavor.c:44` |
| 56 | Route by opcode | automatic | `op == 0x16` | 0x16 Advice on loose trousers | Event 0x16 is handled by gm_HandleMsg16BoostFavor. Someone already friendly comes to like the entity more. |  |  | `0x00681210` |
| 57 | 0x16 Advice on loose trousers | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg16BoostFavor.c:31` |
| 58 | 0x16 Advice on loose trousers | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when gm_FindEntityCandidatesInRange finds a person whose favor is between 33 and 100. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg16BoostFavor.c:35` |
| 59 | 0x16 Advice on loose trousers | automatic |  | Returned | The event happens. The favor between the two rises by 2 * rand(5) + 6. The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestCopyEntityData` `he_PostEntityMessage` | `gm_HandleMsg16BoostFavor.c:40` |
| 60 | Route by opcode | automatic | `op == 0x17` | 0x17 Rescue from footpads | Event 0x17 is handled by gm_HandleEntityMsg17. Someone already friendly comes to like the entity more, by a wider random amount. |  |  | `0x00681214` |
| 61 | 0x17 Rescue from footpads | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleEntityMsg17.c:33` |
| 62 | 0x17 Rescue from footpads | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when gm_FindEntityCandidatesInRange finds a person whose favor is between 33 and 100. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleEntityMsg17.c:37` |
| 63 | 0x17 Rescue from footpads | automatic |  | Returned | The event happens. The favor between the two rises by 2 * rand(7) + 6. The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestCopyEntityData` `he_PostEntityMessage` | `gm_HandleEntityMsg17.c:42` |
| 64 | Route by opcode | automatic | `op == 0x18` | 0x18 Orphanage donation | Event 0x18 is handled by gm_HandleEntityMsg18. The entity donates to the orphanage and wins the favor of the clergy, the owners of all class 7 buildings (Church, Abbey, Cathedral). |  |  | `0x00681218` |
| 65 | 0x18 Orphanage donation | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleEntityMsg18.c:42` |
| 66 | 0x18 Orphanage donation | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleEntityMsg18.c:45` |
| 67 | 0x18 Orphanage donation | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when at least one church (class 7: Church, Abbey, Cathedral) has an owner. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleEntityMsg18.c:61` |
| 68 | 0x18 Orphanage donation | automatic |  | Returned | The event happens. Favor with each distinct owner of a church (class 7) rises by rand(4) * 2 + 6, and the entity pays (rand(4) + 2) percent of its wealth. The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestCopyEntityData` `he_PostEntityMessage` `cm_RequestTransferCurrencyNoKill` | `gm_HandleEntityMsg18.c:75` |
| 69 | Route by opcode | automatic | `op == 0x19` | 0x19 Fraternity exhibition | Event 0x19 is handled by gm_HandleMsg19GrantBonusAndFavor. A person of imperial rank spends money and wins favor with everyone of the same occupation group. |  |  | `0x0068121c` |
| 70 | 0x19 Fraternity exhibition | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg19GrantBonusAndFavor.c:39` |
| 71 | 0x19 Fraternity exhibition | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when byte +0x169 is in 0x1e to 0x21 (the range the imperial rank privilege tests) and the occupation maps to a stat range. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg19GrantBonusAndFavor.c:42` |
| 72 | 0x19 Fraternity exhibition | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg19GrantBonusAndFavor.c:49` |
| 73 | 0x19 Fraternity exhibition | automatic |  | Returned | The event happens. Favor with every AI person of the same occupation group rises by rand(8) + 1, and the entity pays (rand(4) + 1) percent of its wealth, 1 to 4 percent; the 1 is the double dbl_1_0_alt at GoldTL 0x006629c8. The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestCopyEntityData` `he_PostEntityMessage` `cm_RequestTransferCurrencyNoKill` | `gm_HandleMsg19GrantBonusAndFavor.c:59` |
| 74 | Route by opcode | automatic | `op == 0x1a` | 0x1a Remark on clothes | Event 0x1a is handled by gm_HandleMsg1aDropFavor. A random person comes to like the entity less. |  |  | `0x00681220` |
| 75 | 0x1a Remark on clothes | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg1aDropFavor.c:38` |
| 76 | 0x1a Remark on clothes | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg1aDropFavor.c:41` |
| 77 | 0x1a Remark on clothes | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when gm_FindEntityCandidatesInRange finds one other person. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg1aDropFavor.c:45` |
| 78 | 0x1a Remark on clothes | automatic |  | Returned | The event happens. The favor between the entity and that person drops by rand(5) * 2 + 6. The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestCopyEntityData` `he_PostEntityMessage` | `gm_HandleMsg1aDropFavor.c:52` |
| 79 | Route by opcode | automatic | `op == 0x1b` | 0x1b Cat's tail | Event 0x1b is handled by gm_HandleMsg1bDropFavor. A random person comes to like the entity much less. |  |  | `0x00681224` |
| 80 | 0x1b Cat's tail | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg1bDropFavor.c:38` |
| 81 | 0x1b Cat's tail | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg1bDropFavor.c:41` |
| 82 | 0x1b Cat's tail | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when gm_FindEntityCandidatesInRange finds one other person whose record resolves. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg1bDropFavor.c:45` |
| 83 | 0x1b Cat's tail | automatic |  | Returned | The event happens. The favor between the entity and that person drops by 2 * rand(15) + 10. The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestCopyEntityData` `he_PostEntityMessage` | `gm_HandleMsg1bDropFavor.c:53` |
| 84 | Route by opcode | automatic | `op == 0x05` | 0x05 Inheritance | Event 0x05 is handled by gm_ApplyEntityPercentDebit. An inheritance from a distant relative: the entity gains 2 to 5 percent of its wealth. |  |  | `0x006811cc` |
| 85 | 0x05 Inheritance | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_ApplyEntityPercentDebit.c:31` |
| 86 | 0x05 Inheritance | automatic |  | Returned | The event happens. The entity receives (rand(4) + 2) percent of its own wealth from nowhere (source -1). The message also names a number from 3 to 8, the degree of kinship of the relative ("%i time removed"). | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_ApplyEntityPercentDebit.c:38` |
| 87 | Route by opcode | automatic | `op == 0x06` | 0x06 Purse from a stranger | Event 0x06 is handled by gm_HandleEntityMsg06. A windfall: the entity gains 1 to 3 percent of its wealth. |  |  | `0x006811d0` |
| 88 | 0x06 Purse from a stranger | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_entity_money_messages.c:28` |
| 89 | 0x06 Purse from a stranger | automatic |  | Returned | The event happens. The entity receives (rand(3) + 1) percent of its own wealth from nowhere (source -1) and is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_entity_money_messages.c:36` |
| 90 | Route by opcode | automatic | `op == 0x07` | 0x07 Purse dropped by a drunkard | Event 0x07 is handled by gm_ApplyType16PercentDebit. A drunkard at the market drops a purse; it needs a tavern (class 0x16: Tavern, Public House, Inn) in town. The entity gains 2 to 6 percent of its wealth. |  |  | `0x006811d4` |
| 91 | 0x07 Purse dropped by a drunkard | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_ApplyType16PercentDebit.c:41` |
| 92 | 0x07 Purse dropped by a drunkard | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when the town has a tavern (class 0x16: Tavern, Public House, Inn; search filter 5). | `ret = 0x400`<br>returns `0x400` |  | `gm_ApplyType16PercentDebit.c:55` |
| 93 | 0x07 Purse dropped by a drunkard | automatic |  | Returned | The event happens. One of up to 12 taverns (class 0x16) is looked up at random and its result is not used. The entity receives (rand(5) + 2) percent of its own wealth from nowhere (source -1) and is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_ApplyType16PercentDebit.c:64` |
| 94 | Route by opcode | automatic | `op == 0x08` | 0x08 Purse found in the street | Event 0x08 is handled by gm_HandleEntityMsg08. A windfall: the entity gains 1 to 3 percent of its wealth, 2 to 4 percent in GOLD. |  |  | `0x006811d8` |
| 95 | 0x08 Purse found in the street | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_entity_money_messages.c:28` |
| 96 | 0x08 Purse found in the street | automatic |  | Returned | The event happens. The entity receives (rand(3) + 1) percent of its own wealth, or (rand(3) + 2) percent in GOLD, from nowhere (source -1) and is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_entity_money_messages.c:36` |
| 97 | Route by opcode | automatic | `op == 0x0f` | 0x0f Church tithe arrears | Event 0x0f is handled by gm_ApplyEntityPercentCredit. A loss that spares one group of occupations: the entity loses 1 to 4 percent of its wealth. |  |  | `0x006811f4` |
| 98 | 0x0f Church tithe arrears | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_ApplyEntityPercentCredit.c:25` |
| 99 | 0x0f Church tithe arrears | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. | `ret = 0x400`<br>returns `0x400` |  | `gm_ApplyEntityPercentCredit.c:28` |
| 100 | 0x0f Church tithe arrears | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when gm_MapEntityStatRange of the occupation is not 7. | `ret = 0x400`<br>returns `0x400` |  | `gm_ApplyEntityPercentCredit.c:31` |
| 101 | 0x0f Church tithe arrears | automatic |  | Returned | The event happens. The entity loses (rand(4) + 1) percent of its own wealth to nobody (destination -1) and is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_ApplyEntityPercentCredit.c:37` |
| 102 | Route by opcode | automatic | `op == 0x10` | 0x10 Charitable donation | Event 0x10 is handled by gm_ApplyOfficePercentCredit. A loss that only hits office holders: the entity loses 1 to 4 percent of its wealth. |  |  | `0x006811f8` |
| 103 | 0x10 Charitable donation | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_ApplyOfficePercentCredit.c:29` |
| 104 | 0x10 Charitable donation | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when the entity holds an office (byte +0x166 or the grade byte is not 0). | `ret = 0x400`<br>returns `0x400` |  | `gm_ApplyOfficePercentCredit.c:32` |
| 105 | 0x10 Charitable donation | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. | `ret = 0x400`<br>returns `0x400` |  | `gm_ApplyOfficePercentCredit.c:35` |
| 106 | 0x10 Charitable donation | automatic |  | Returned | The event happens. The office holder loses (rand(4) + 1) percent of its own wealth to nobody (destination -1) and is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_ApplyOfficePercentCredit.c:41` |
| 107 | Route by opcode | automatic | `op == 0x12` | 0x12 Dowry for a relative | Event 0x12 is handled by gm_ApplyWealthPercentCredit. A small loss: the entity loses 1 or 2 percent of its wealth. |  |  | `0x00681200` |
| 108 | 0x12 Dowry for a relative | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_ApplyWealthPercentCredit.c:30` |
| 109 | 0x12 Dowry for a relative | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. | `ret = 0x400`<br>returns `0x400` |  | `gm_ApplyWealthPercentCredit.c:33` |
| 110 | 0x12 Dowry for a relative | automatic |  | Returned | The event happens. The entity loses (rand(2) + 1) percent of its own wealth to nobody (destination -1) and is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_ApplyWealthPercentCredit.c:39` |
| 111 | Route by opcode | automatic | `op == 0x13` | 0x13 Education of poor children | Event 0x13 is handled by gm_ApplyWealthPercentDebit. A small loss with another text than event 0x12: the entity loses 1 or 2 percent of its wealth. |  |  | `0x00681204` |
| 112 | 0x13 Education of poor children | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_ApplyWealthPercentDebit.c:28` |
| 113 | 0x13 Education of poor children | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. | `ret = 0x400`<br>returns `0x400` |  | `gm_ApplyWealthPercentDebit.c:31` |
| 114 | 0x13 Education of poor children | automatic |  | Returned | The event happens. The entity loses (rand(2) + 1) percent of its own wealth to nobody (destination -1) and is told by a message. | `ret = 0`<br>returns `0` | `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_ApplyWealthPercentDebit.c:37` |
| 115 | Route by opcode | automatic |  | Handler outside this machine | Any other event number is handled elsewhere in the same table. |  |  | `0x006811b8` |
| 116 | Handler outside this machine | automatic |  | Returned | The other handler's answer is passed through unchanged. | `ret = other_ret` |  | `gm_entity_turn_events.c:47` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `handle` | handler(msg) | gm_DispatchEntityMessage calls the table entry. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `op` | input | int | 0 | 0..68 | Event opcode. |
| `entity_found` | input | bool | 1 |  | gm_LookupEntityRecordById(request.id) returned a record. |
| `shielded` | input | bool | 0 |  | gm_HasActiveSpecialObject(entity, 0x290) is nonzero: the entity holds an active Crystal Ball (object 0x290). Only some handlers test it. |
| `cond` | input | bool | 1 |  | The handler specific precondition holds. Each decline transition documents it. |
| `other_ret` | input | int | 0 |  | Return value of a handler outside this machine. |
| `ret` | output | int | 0 | 0 = applied, 1 = entity missing, 1024 = 0x400 declined | Handler return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_DispatchEntityMessage` | C source | RELOC | GOLDTL `0x004bbbd0` | [`gm_entity_turn_events.c`](../../../../src/Develop/DieGildeAddOn/game/gm_entity_turn_events.c) |
| `gm_HandleMsg00DebitWealth` | C source | RELOC | GOLDTL `0x004b6650` | [`gm_HandleMsg00DebitWealth.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg00DebitWealth.c) |
| `gm_HandleMsg01DebitWealth` | C source | RELOC | GOLDTL `0x004b6740` | [`gm_HandleMsg01DebitWealth.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg01DebitWealth.c) |
| `gm_HandleMsg02PayOfficeHolder` | C source | RELOC | GOLDTL `0x004b6830` | [`gm_HandleMsg02PayOfficeHolder.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg02PayOfficeHolder.c) |
| `gm_HandleMsg03DebitWealth` | C source | RELOC | GOLDTL `0x004b6a00` | [`gm_HandleMsg03DebitWealth.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg03DebitWealth.c) |
| `gm_HandleMsg04DebitWealth` | C source | RELOC | GOLDTL `0x004b6af0` | [`gm_HandleMsg04DebitWealth.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg04DebitWealth.c) |
| `gm_HandleDebitPercentMsg` | C source | RELOC | GOLDTL `0x004b6fe0` | [`gm_HandleDebitPercentMsg.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleDebitPercentMsg.c) |
| `gm_HandleMsg0aGrantBonus` | C source | RELOC | GOLDTL `0x004b70c0` | [`gm_HandleMsg0aGrantBonus.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg0aGrantBonus.c) |
| `gm_HandleMsg0bGrantBonus` | C source | RELOC | GOLDTL `0x004b71a0` | [`gm_HandleMsg0bGrantBonus.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg0bGrantBonus.c) |
| `gm_HandleEntityMsg0c` | C source | RELOC | GOLDTL `0x004b7280` | [`gm_HandleEntityMsg0c.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleEntityMsg0c.c) |
| `gm_HandleMsg0dGrantBonus` | C source | RELOC | GOLDTL `0x004b73b0` | [`gm_HandleMsg0dGrantBonus.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg0dGrantBonus.c) |
| `gm_HandleMsg0eGrantBonus` | C source | RELOC | GOLDTL `0x004b74b0` | [`gm_HandleMsg0eGrantBonus.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg0eGrantBonus.c) |
| `gm_HandleMsg11GrantBonus` | C source | RELOC | GOLDTL `0x004b7800` | [`gm_HandleMsg11GrantBonus.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg11GrantBonus.c) |
| `gm_HandleMsg14FineEntity` | C source | RELOC | GOLDTL `0x004b7b60` | [`gm_HandleMsg14FineEntity.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg14FineEntity.c) |
| `gm_HandleMsg15BoostFavor` | C source | RELOC | GOLDTL `0x004b7c70` | [`gm_HandleMsg15BoostFavor.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg15BoostFavor.c) |
| `gm_HandleMsg16BoostFavor` | C source | RELOC | GOLDTL `0x004b7d70` | [`gm_HandleMsg16BoostFavor.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg16BoostFavor.c) |
| `gm_HandleEntityMsg17` | C source | RELOC | GOLDTL `0x004b7e70` | [`gm_HandleEntityMsg17.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleEntityMsg17.c) |
| `gm_HandleEntityMsg18` | C source | RELOC | GOLDTL `0x004b7f70` | [`gm_HandleEntityMsg18.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleEntityMsg18.c) |
| `gm_HandleMsg19GrantBonusAndFavor` | C source | RELOC | GOLDTL `0x004b8130` | [`gm_HandleMsg19GrantBonusAndFavor.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg19GrantBonusAndFavor.c) |
| `gm_HandleMsg1aDropFavor` | C source | RELOC | GOLDTL `0x004b82f0` | [`gm_HandleMsg1aDropFavor.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg1aDropFavor.c) |
| `gm_HandleMsg1bDropFavor` | C source | RELOC | GOLDTL `0x004b8410` | [`gm_HandleMsg1bDropFavor.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg1bDropFavor.c) |
| `gm_ApplyEntityPercentDebit` | C source | RELOC |  | [`gm_ApplyEntityPercentDebit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ApplyEntityPercentDebit.c) |
| `gm_HandleEntityMsg06` | C source | RELOC |  | [`gm_entity_money_messages.c`](../../../../src/Develop/DieGildeAddOn/game/gm_entity_money_messages.c) |
| `gm_ApplyType16PercentDebit` | C source | RELOC |  | [`gm_ApplyType16PercentDebit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ApplyType16PercentDebit.c) |
| `gm_HandleEntityMsg08` | C source | RELOC |  | [`gm_entity_money_messages.c`](../../../../src/Develop/DieGildeAddOn/game/gm_entity_money_messages.c) |
| `gm_ApplyEntityPercentCredit` | C source | RELOC |  | [`gm_ApplyEntityPercentCredit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ApplyEntityPercentCredit.c) |
| `gm_ApplyOfficePercentCredit` | C source | RELOC |  | [`gm_ApplyOfficePercentCredit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ApplyOfficePercentCredit.c) |
| `gm_ApplyWealthPercentCredit` | C source | RELOC |  | [`gm_ApplyWealthPercentCredit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ApplyWealthPercentCredit.c) |
| `gm_ApplyWealthPercentDebit` | C source | RELOC |  | [`gm_ApplyWealthPercentDebit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ApplyWealthPercentDebit.c) |

## Notes

- Routing transitions cite the slot of the handler table at GoldTL 0x006811b8. The handler bodies are byte matched (RELOC or EXACT) in GoldTL.
- All handlers format their text with id request.f4 + 0x12e7, where f4 is the event number. The message kind is 0x603 unless a transition names another. The event names in the state labels were read from the game's text data (keys _ZF_PERS_*, 0x12e7 + event number).
- cm_RequestTransferCurrencyNoKill takes (destination, source, town, amount). The docs state the direction from that argument order. Several function names in the repository (DebitWealth, GrantBonus) read the other way round. Only handlers that take money or favor from the entity test the protective object 0x290, which supports this reading.
- Where a handler has several decline tests they are folded into cond; the transition cites the first one.
- Building categories come from gm_GetBuildingTypeCategory (spiel.c:3396), which maps the class byte (+0) of the building type prototype. With the names from the building prototype data and the game's text data: category 1 = production businesses (classes 8 Tinctury line, 0xe Boilery line, 0x12 Foundry line, 0x14 Bricklayer line, 0x15 Joiner line, 0x16 Tavern line, 0x1d Graveyard line, 0x1f Vagabonds' Camp line, 0x20 Sewing-Room line); category 2 = raw material sites (0xb Woodland Area, 0xc Quarry, 0xd Mine). Search filter 5 compares the class byte directly: class 7 is Church, Abbey, Cathedral and class 0x16 is Tavern, Public House, Inn. Object 0x290, the protective object, is named Crystal Ball (Kristallkugel, prototype kind 0); the Crystal Ball sold at the occult market stall is the separate object 0x29b (Kristallkugel_Objekt).
