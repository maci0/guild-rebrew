# Random turn event handlers 0x1c and 0x2d to 0x44

Generated from [`data/game-rules/entity-turn-event-handlers-2d-44.json`](../../data/game-rules/entity-turn-event-handlers-2d-44.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md) / [Random turn event dispatcher](entity-turn-event-dispatch.md)

Outcome of each random turn event handler in this range. Every handler looks up the entity, tests its preconditions and returns 1 (entity missing), 0x400 (declined) or 0 (applied).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/entity-turn-event-handlers-2d-44)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 25 | 89 | `msg->op` |

Reviewed: a second reader compared every transition with the code.

![Random turn event handlers 0x1c and 0x2d to 0x44](../../svg/game-rules/entity-turn-event-handlers-2d-44.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Route by op" as s1
    state "0x1c Toilet water" as s2
    state "0x2e Journeyman applies" as s3
    state "0x2f Master's talent improves" as s4
    state "0x30 Master's talent drops" as s5
    state "0x32 Imperial patrol confiscates goods" as s6
    state "0x33 Goods spoiled" as s7
    state "0x34 Goods stolen" as s8
    state "0x39 Pickpocket caught" as s9
    state "0x3a Talent improves" as s10
    state "0x3b Talent drops" as s11
    state "0x3c Quack doctor's potion" as s12
    state "0x3d Relaxing walk" as s13
    state "0x3e Infected by a sick girl" as s14
    state "0x3f Coming down with a disease" as s15
    state "0x40 Healed by faith" as s16
    state "0x41 Healed by an old lady" as s17
    state "0x42 Socks instead of stockings" as s18
    state "0x43 Ribbons on the hat" as s19
    state "0x44 Cheese on toast" as s20
    state "0x2d Staff riot" as s21
    state "0x35 Employees add storage slots" as s22
    state "Opcode handled elsewhere" as s23
    state "Returned" as s24
    [*] --> s0
    s0 --> s1: handle
    s24 --> s1: handle
    s1 --> s2: [op == 0x1c]
    s2 --> s24: [!entity_found]
    s2 --> s24: [shielded]
    s2 --> s24: [!cond]
    s2 --> s24
    s1 --> s3: [op == 0x2e]
    s3 --> s24: [!entity_found]
    s3 --> s24: [!cond]
    s3 --> s24
    s1 --> s4: [op == 0x2f]
    s4 --> s24: [!entity_found]
    s4 --> s24: [!cond]
    s4 --> s24
    s1 --> s5: [op == 0x30]
    s5 --> s24: [!entity_found]
    s5 --> s24: [shielded]
    s5 --> s24: [!cond]
    s5 --> s24
    s1 --> s6: [op == 0x32]
    s6 --> s24: [!entity_found]
    s6 --> s24: [shielded]
    s6 --> s24: [!cond]
    s6 --> s24
    s1 --> s7: [op == 0x33]
    s7 --> s24: [!entity_found]
    s7 --> s24: [shielded]
    s7 --> s24: [!cond]
    s7 --> s24
    s1 --> s8: [op == 0x34]
    s8 --> s24: [!entity_found]
    s8 --> s24: [shielded]
    s8 --> s24: [!cond]
    s8 --> s24
    s1 --> s9: [op == 0x39]
    s9 --> s24: [!entity_found]
    s9 --> s24: [!cond]
    s9 --> s24
    s1 --> s10: [op == 0x3a]
    s10 --> s24: [!entity_found]
    s10 --> s24: [!cond]
    s10 --> s24
    s1 --> s11: [op == 0x3b]
    s11 --> s24: [!entity_found]
    s11 --> s24: [shielded]
    s11 --> s24: [!cond]
    s11 --> s24
    s1 --> s12: [op == 0x3c]
    s12 --> s24: [!entity_found]
    s12 --> s24: [!cond]
    s12 --> s24
    s1 --> s13: [op == 0x3d]
    s13 --> s24: [!entity_found]
    s13 --> s24: [!cond]
    s13 --> s24
    s1 --> s14: [op == 0x3e]
    s14 --> s24: [!entity_found]
    s14 --> s24: [shielded]
    s14 --> s24: [!cond]
    s14 --> s24
    s1 --> s15: [op == 0x3f]
    s15 --> s24: [!entity_found]
    s15 --> s24: [shielded]
    s15 --> s24: [!cond]
    s15 --> s24
    s1 --> s16: [op == 0x40]
    s16 --> s24: [!entity_found]
    s16 --> s24: [!cond]
    s16 --> s24
    s1 --> s17: [op == 0x41]
    s17 --> s24: [!entity_found]
    s17 --> s24: [!cond]
    s17 --> s24
    s1 --> s18: [op == 0x42]
    s18 --> s24: [!entity_found]
    s18 --> s24
    s1 --> s19: [op == 0x43]
    s19 --> s24: [!entity_found]
    s19 --> s24
    s1 --> s20: [op == 0x44]
    s20 --> s24: [!entity_found]
    s20 --> s24
    s1 --> s21: [op == 0x2d]
    s21 --> s24
    s1 --> s22: [op == 0x35]
    s22 --> s24
    s1 --> s23
    s23 --> s24
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No event handler is running. |  |
| Route by op |  | choice | Picks the handler for the event number. |  |
| 0x1c Toilet water | `0x1c` | choice | Random event that needs: gm_FindEntityCandidatesInRange finds one person matching query flags 0x600c00 (the feud target ai_FeudTargetEntity first when it matches); the favor bounds 0 and 100 switch the favor filter off. Effect: Favor of the found person toward the entity drops by 2 * rand(8) + 4. |  |
| 0x2e Journeyman applies | `0x2e` | choice | Random event that needs: The entity owns a workshop or raw material site (category 1 or 2), and in one randomly chosen such building at least 2 and fewer than slots_a + slots_b workers (entity type 0) live there, each with favor of at least rand(20) + 25. Effect: Sends action 0x4a (HE_RANDOM_GESELLE) for the chosen building with text id request.f4 + 0x12e7. |  |
| 0x2f Master's talent improves | `0x2f` | choice | Random event that needs: The entity owns a workshop (category 1), a type 1 entity is bound to one randomly picked such building, and slot_name byte 1 of that entity is below 0xfc. Effect: Raises skill 1 of that worker by rand(10) + 5 and posts message 0x603. The cap 0xfc - skill is compared with one roll but a second roll is applied, so the skill can pass 0xfc. |  |
| 0x30 Master's talent drops | `0x30` | choice | Random event that needs: The entity owns a workshop (category 1), a type 1 entity is bound to one randomly picked such building, and that entity has slot_name byte 1 above 0. Effect: Lowers skill 1 of that worker by rand(10) + 5 and posts message 0x603. When the skill is below a first roll the whole skill is taken; otherwise a second roll is applied, which can exceed the skill. |  |
| 0x32 Imperial patrol confiscates goods | `0x32` | choice | Random event that needs: the entity owns a workshop or raw material site (category 1 or 2) whose object of kind 0x2a holds at least one ware. Effect: from the chosen category 1 or 2 building's object of kind 0x2a every ware stack (up to 12) with more than 1 unit loses (rand(13) + 13) percent of its units, at least 1 (cm_SendSellObjekt with buyer -1). Posts message 0x603 naming the building and the percentage. If the building search after the deduction fails, the goods are already gone and 0x400 is still returned. |  |
| 0x33 Goods spoiled | `0x33` | choice | Random event that needs: the entity owns a workshop or raw material site (category 1 or 2) whose object of kind 0x2a holds at least one ware. Effect: from the chosen category 1 or 2 building's object of kind 0x2a every ware stack (up to 12) with more than 1 unit loses (rand(15) + 5) percent of its units, at least 1 (cm_SendSellObjekt with buyer -1). Shows a quick jump message box (0x603) that points at the building. If the building search after the deduction fails, the goods are already gone and 0x400 is still returned. |  |
| 0x34 Goods stolen | `0x34` | choice | Random event that needs: the entity owns a workshop or raw material site (category 1 or 2) whose object of kind 0x2a holds at least one ware. Effect: from the chosen category 1 or 2 building's object of kind 0x2a every ware stack (up to 12) with more than 1 unit loses (rand(0x14) + dbl_5_0) percent of its units, at least 1 (cm_SendSellObjekt with buyer -1). Shows a quick jump message box (0x603) that points at the building. If the building search after the deduction fails, the goods are already gone and 0x400 is still returned. |  |
| 0x39 Pickpocket caught | `0x39` | choice | Random event that needs: rand(0x100) is not above entity byte +0x82. Effect: The entity receives (rand(3) + dbl_1_0_alt) percent of gm_CalcPersonWealth, source -1. |  |
| 0x3a Talent improves | `0x3a` | choice | Random event that needs: Skill byte +0x80 + rand(5) is below 0xfc. Effect: Raises that skill by rand(17) + 8. MIN(room, roll) evaluates gm_RandomMod twice, so the cap 0xfc - skill is compared with one roll and a second roll is applied; the skill can pass 0xfc. |  |
| 0x3b Talent drops | `0x3b` | choice | Random event that needs: Skill byte +0x80 + rand(5) is above 0. Effect: Lowers that skill by rand(12) + 6. When the skill is below a first roll the whole skill is taken; otherwise a second roll is applied, which can exceed the skill. |  |
| 0x3c Quack doctor's potion | `0x3c` | choice | A quack doctor sells the entity a potion: it pays (rand(4) + 1) percent of gm_CalcPersonWealth. Needs affliction_flags nonzero. |  |
| 0x3d Relaxing walk | `0x3d` | choice | Random event that needs: affliction_flags is nonzero. Effect: Posts message 0x603 with the season text id gm_GetSeasonFromDate + 0x4c. |  |
| 0x3e Infected by a sick girl | `0x3e` | choice | The entity gives money to a sick girl and catches a disease (gm_ApplyRandomEntityDefect); it pays gm_ConvertUnitsToAmount(rand(5) + 1). |  |
| 0x3f Coming down with a disease | `0x3f` | choice | Random event that needs: gm_ApplyRandomAffliction succeeds. Effect: Posts message 0x603. |  |
| 0x40 Healed by faith | `0x40` | choice | Random event that needs: gm_ConsumeRandomEntitySlotBit succeeds. Effect: Posts message 0x603. |  |
| 0x41 Healed by an old lady | `0x41` | choice | Random event that needs: gm_ClearRandomSicknessBit succeeds. Effect: Posts message 0x603. |  |
| 0x42 Socks instead of stockings | `0x42` | choice | Random event: Posts message 0x603 with text id request.f4 + 0x12e7. |  |
| 0x43 Ribbons on the hat | `0x43` | choice | Random event: Posts message 0x603 with text id request.f4 + 0x12e7. |  |
| 0x44 Cheese on toast | `0x44` | choice | Random event: Posts message 0x603 with text id request.f4 + 0x12e7. |  |
| 0x2d Staff riot | `0x2d` | choice | Staff riot event. The handler is empty, so the event has no effect and reports success. |  |
| 0x35 Employees add storage slots | `0x35` | choice | Unused event slot. The handler always declines with 0x400. |  |
| Opcode handled elsewhere |  | choice | Opcodes 0x00 to 0x1b, 0x1d to 0x2c, 0x31, 0x36, 0x37 and 0x38 are in entity-turn-event-handlers-00-1b and entity-turn-event-handlers-1d-38. |  |
| Returned |  | normal | The handler finished and reported applied, entity missing or declined. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | handle |  | Route by op | A random event that passed the dispatcher checks is handed to its handler. |  |  | `gm_entity_turn_events.c:48` |
| 1 | Returned | handle |  | Route by op | The next random event is handed to its handler. |  |  | `gm_entity_turn_events.c:48` |
| 2 | Route by op | automatic | `op == 0x1c` | 0x1c Toilet water | Event number 0x1c selects gm_HandleStenchFavorLoss from the handler table. |  |  | `0x006811b8` |
| 3 | 0x1c Toilet water | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleStenchFavorLoss.c:38` |
| 4 | 0x1c Toilet water | automatic | `shielded` | Returned | The person holds an active special object 0x290, an item that protects against this misfortune, so the event is declined. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleStenchFavorLoss.c:41` |
| 5 | 0x1c Toilet water | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: gm_FindEntityCandidatesInRange finds a person matching query flags 0x600c00; with bounds 0 and 100 no favor test is made. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleStenchFavorLoss.c:45` |
| 6 | 0x1c Toilet water | automatic |  | Returned | The event takes effect and the player is told. Favor of the found person toward the entity drops by 2 * rand(8) + 4. | `ret = 0`<br>returns `0` | `gm_FindEntityCandidatesInRange` `cm_RequestCopyEntityData` `he_PostEntityMessage` | `gm_HandleStenchFavorLoss.c:50` |
| 7 | Route by op | automatic | `op == 0x2e` | 0x2e Journeyman applies | Event number 0x2e selects gm_HandleMsg2eSendAction4a from the handler table. |  |  | `0x006811b8` |
| 8 | 0x2e Journeyman applies | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg2eSendAction4a.c:55` |
| 9 | 0x2e Journeyman applies | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: The entity owns a workshop or raw material site (category 1 or 2), and in one randomly chosen such building at least 2 and fewer than slots_a + slots_b workers (entity type 0) live there, each with favor of at least rand(20) + 25. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg2eSendAction4a.c:64` |
| 10 | 0x2e Journeyman applies | automatic |  | Returned | The event takes effect and the player is told. Sends action 0x4a (HE_RANDOM_GESELLE) for the chosen building with text id request.f4 + 0x12e7. | `ret = 0`<br>returns `0` | `gm_StartFilteredEntitySearch` `gm_CalcEntityFavor` `gm_FindBuildingPrimarySlot` `cm_SendCopyEntityData` | `gm_HandleMsg2eSendAction4a.c:96` |
| 11 | Route by op | automatic | `op == 0x2f` | 0x2f Master's talent improves | Event number 0x2f selects gm_BoostRandomBuildingLevel from the handler table. |  |  | `0x006811b8` |
| 12 | 0x2f Master's talent improves | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_BoostRandomBuildingLevel.c:49` |
| 13 | 0x2f Master's talent improves | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: The entity owns a workshop (category 1), a type 1 entity is bound to one randomly picked such building, and slot_name byte 1 of that entity is below 0xfc. | `ret = 0x400`<br>returns `0x400` |  | `gm_BoostRandomBuildingLevel.c:59` |
| 14 | 0x2f Master's talent improves | automatic |  | Returned | The event takes effect and the player is told. Raises skill 1 of that worker by a second rand(10) + 5 roll unless 0xfc - skill is below the first roll, in which case by 0xfc - skill. | `ret = 0`<br>returns `0` | `gm_StartFilteredEntitySearch` `cm_RequestModifyEntityLevel` `he_PostEntityMessage` | `gm_BoostRandomBuildingLevel.c:76` |
| 15 | Route by op | automatic | `op == 0x30` | 0x30 Master's talent drops | Event number 0x30 selects gm_HandleMsg30DamageWorker from the handler table. |  |  | `0x006811b8` |
| 16 | 0x30 Master's talent drops | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg30DamageWorker.c:39` |
| 17 | 0x30 Master's talent drops | automatic | `shielded` | Returned | The person holds an active special object 0x290, an item that protects against this misfortune, so the event is declined. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg30DamageWorker.c:42` |
| 18 | 0x30 Master's talent drops | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: The entity owns a workshop (category 1), a type 1 entity is bound to one randomly picked such building, and that entity has slot_name byte 1 above 0. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg30DamageWorker.c:98` |
| 19 | 0x30 Master's talent drops | automatic |  | Returned | The event takes effect and the player is told. Lowers skill 1 of that worker by the whole skill when it is below a first rand(10) + 5 roll, else by a second roll. | `ret = 0`<br>returns `0` | `gm_StartFilteredEntitySearch` `cm_RequestModifyEntityLevel` `he_PostEntityMessage` | `gm_HandleMsg30DamageWorker.c:75` |
| 20 | Route by op | automatic | `op == 0x32` | 0x32 Imperial patrol confiscates goods | Event number 0x32 selects gm_HandleMsg32DeductGood from the handler table. |  |  | `0x006811b8` |
| 21 | 0x32 Imperial patrol confiscates goods | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg32DeductGood.c:28` |
| 22 | 0x32 Imperial patrol confiscates goods | automatic | `shielded` | Returned | The person holds an active special object 0x290, an item that protects against this misfortune, so the event is declined. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg32DeductGood.c:31` |
| 23 | 0x32 Imperial patrol confiscates goods | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: gm_DeductRandomBuildingGood finds a category 1 or 2 building with a kind 0x2a object holding wares, and gm_StartFilteredEntitySearch then finds that building. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg32DeductGood.c:34` |
| 24 | 0x32 Imperial patrol confiscates goods | automatic |  | Returned | The event takes effect and the player is told. Posts message 0x603 naming the building and the percentage. | `ret = 0`<br>returns `0` | `gm_DeductRandomBuildingGood` `cm_SendSellObjekt` `gm_StartFilteredEntitySearch` `he_PostEntityMessage` | `gm_HandleMsg32DeductGood.c:40` |
| 25 | Route by op | automatic | `op == 0x33` | 0x33 Goods spoiled | Event number 0x33 selects gm_HandleMsg33DeductBuildingGood from the handler table. |  |  | `0x006811b8` |
| 26 | 0x33 Goods spoiled | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg33DeductBuildingGood.c:47` |
| 27 | 0x33 Goods spoiled | automatic | `shielded` | Returned | The person holds an active special object 0x290, an item that protects against this misfortune, so the event is declined. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg33DeductBuildingGood.c:50` |
| 28 | 0x33 Goods spoiled | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: gm_DeductRandomBuildingGood finds a category 1 or 2 building with a kind 0x2a object holding wares, and gm_StartFilteredEntitySearch then finds that building. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg33DeductBuildingGood.c:51` |
| 29 | 0x33 Goods spoiled | automatic |  | Returned | The event takes effect and the player is told. Shows a quick jump message box (0x603) that points at the building. | `ret = 0`<br>returns `0` | `gm_DeductRandomBuildingGood` `cm_SendSellObjekt` `gm_StartFilteredEntitySearch` `he_MessageBoxQuickjump` | `gm_HandleMsg33DeductBuildingGood.c:56` |
| 30 | Route by op | automatic | `op == 0x34` | 0x34 Goods stolen | Event number 0x34 selects gm_NotifyEntityEventTarget from the handler table. |  |  | `0x006811b8` |
| 31 | 0x34 Goods stolen | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_NotifyEntityEventTarget.c:38` |
| 32 | 0x34 Goods stolen | automatic | `shielded` | Returned | The person holds an active special object 0x290, an item that protects against this misfortune, so the event is declined. | `ret = 0x400`<br>returns `0x400` |  | `gm_NotifyEntityEventTarget.c:41` |
| 33 | 0x34 Goods stolen | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: gm_DeductRandomBuildingGood finds a category 1 or 2 building with a kind 0x2a object holding wares, and gm_StartFilteredEntitySearch then finds that building. | `ret = 0x400`<br>returns `0x400` |  | `gm_NotifyEntityEventTarget.c:42` |
| 34 | 0x34 Goods stolen | automatic |  | Returned | The event takes effect and the player is told. Shows a quick jump message box (0x603) that points at the building. | `ret = 0`<br>returns `0` | `gm_DeductRandomBuildingGood` `cm_SendSellObjekt` `gm_StartFilteredEntitySearch` `he_MessageBoxQuickjump` | `gm_NotifyEntityEventTarget.c:51` |
| 35 | Route by op | automatic | `op == 0x39` | 0x39 Pickpocket caught | Event number 0x39 selects gm_HandleMsg39DebitWealth from the handler table. |  |  | `0x006811b8` |
| 36 | 0x39 Pickpocket caught | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg39DebitWealth.c:34` |
| 37 | 0x39 Pickpocket caught | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: rand(0x100) is not above entity byte +0x82. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg39DebitWealth.c:37` |
| 38 | 0x39 Pickpocket caught | automatic |  | Returned | The event takes effect and the player is told. The entity receives (rand(3) + 1) percent of its wealth, 1 to 3 percent, from nowhere: it is the destination and -1 the source of cm_RequestTransferCurrencyNoKill, and the handler has no test for the protective object 0x290. | `ret = 0`<br>returns `0` | `gm_CalcPersonWealth` `he_PostEntityMessage` `cm_RequestTransferCurrencyNoKill` | `gm_HandleMsg39DebitWealth.c:45` |
| 39 | Route by op | automatic | `op == 0x3a` | 0x3a Talent improves | Event number 0x3a selects gm_HandleMsg3aBoostSkill from the handler table. |  |  | `0x006811b8` |
| 40 | 0x3a Talent improves | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg3aBoostSkill.c:27` |
| 41 | 0x3a Talent improves | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: Skill byte +0x80 + rand(5) is below 0xfc. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg3aBoostSkill.c:31` |
| 42 | 0x3a Talent improves | automatic |  | Returned | The event takes effect and the player is told. Raises that skill by 0xfc - skill when that is below a first rand(17) + 8 roll, else by a second roll. | `ret = 0`<br>returns `0` | `cm_RequestModifyEntityLevel` `he_PostEntityMessage` | `gm_HandleMsg3aBoostSkill.c:34` |
| 43 | Route by op | automatic | `op == 0x3b` | 0x3b Talent drops | Event number 0x3b selects gm_HandleMsg3bReduceSkill from the handler table. |  |  | `0x006811b8` |
| 44 | 0x3b Talent drops | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg3bReduceSkill.c:27` |
| 45 | 0x3b Talent drops | automatic | `shielded` | Returned | The person holds an active special object 0x290, an item that protects against this misfortune, so the event is declined. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg3bReduceSkill.c:31` |
| 46 | 0x3b Talent drops | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: Skill byte +0x80 + rand(5) is above 0. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg3bReduceSkill.c:34` |
| 47 | 0x3b Talent drops | automatic |  | Returned | The event takes effect and the player is told. Lowers that skill by the whole skill when it is below a first rand(12) + 6 roll, else by a second roll. | `ret = 0`<br>returns `0` | `cm_RequestModifyEntityLevel` `he_PostEntityMessage` | `gm_HandleMsg3bReduceSkill.c:43` |
| 48 | Route by op | automatic | `op == 0x3c` | 0x3c Quack doctor's potion | Event number 0x3c selects gm_HandleMsgGrantPercentWealth from the handler table. |  |  | `0x006811b8` |
| 49 | 0x3c Quack doctor's potion | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsgGrantPercentWealth.c:28` |
| 50 | 0x3c Quack doctor's potion | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: affliction_flags is nonzero. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsgGrantPercentWealth.c:31` |
| 51 | 0x3c Quack doctor's potion | automatic |  | Returned | The event takes effect and the player is told. The entity pays (rand(4) + 1) percent of gm_CalcPersonWealth for the potion: -1 is the destination and the entity the source of cm_RequestTransferCurrencyNoKill. | `ret = 0`<br>returns `0` | `gm_CalcPersonWealth` `he_PostEntityMessage` `cm_RequestTransferCurrencyNoKill` | `gm_HandleMsgGrantPercentWealth.c:40` |
| 52 | Route by op | automatic | `op == 0x3d` | 0x3d Relaxing walk | Event number 0x3d selects gm_HandlePostSpouseSeasonMsg from the handler table. |  |  | `0x006811b8` |
| 53 | 0x3d Relaxing walk | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandlePostSpouseSeasonMsg.c:35` |
| 54 | 0x3d Relaxing walk | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: affliction_flags is nonzero. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandlePostSpouseSeasonMsg.c:38` |
| 55 | 0x3d Relaxing walk | automatic |  | Returned | The event takes effect and the player is told. Posts message 0x603 with the season text id gm_GetSeasonFromDate + 0x4c. | `ret = 0`<br>returns `0` | `gm_PackGameTime` `gm_GetSeasonFromDate` `he_PostEntityMessage` | `gm_HandlePostSpouseSeasonMsg.c:44` |
| 56 | Route by op | automatic | `op == 0x3e` | 0x3e Infected by a sick girl | Event number 0x3e selects gm_HandleMsg3eGrantBonus from the handler table. |  |  | `0x006811b8` |
| 57 | 0x3e Infected by a sick girl | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg3eGrantBonus.c:29` |
| 58 | 0x3e Infected by a sick girl | automatic | `shielded` | Returned | The person holds an active special object 0x290, an item that protects against this misfortune, so the event is declined. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg3eGrantBonus.c:32` |
| 59 | 0x3e Infected by a sick girl | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: gm_ApplyRandomEntityDefect succeeds. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg3eGrantBonus.c:35` |
| 60 | 0x3e Infected by a sick girl | automatic |  | Returned | The event takes effect and the player is told. The entity pays gm_ConvertUnitsToAmount(rand(5) + 1) to the sick girl: -1 is the destination and the entity the source of cm_RequestTransferCurrencyNoKill. | `ret = 0`<br>returns `0` | `gm_ApplyRandomEntityDefect` `he_PostEntityMessage` `cm_RequestTransferCurrencyNoKill` | `gm_HandleMsg3eGrantBonus.c:40` |
| 61 | Route by op | automatic | `op == 0x3f` | 0x3f Coming down with a disease | Event number 0x3f selects gm_HandleMsg3fCheckState from the handler table. |  |  | `0x006811b8` |
| 62 | 0x3f Coming down with a disease | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg3fCheckState.c:24` |
| 63 | 0x3f Coming down with a disease | automatic | `shielded` | Returned | The person holds an active special object 0x290, an item that protects against this misfortune, so the event is declined. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg3fCheckState.c:27` |
| 64 | 0x3f Coming down with a disease | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: gm_ApplyRandomAffliction succeeds. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg3fCheckState.c:30` |
| 65 | 0x3f Coming down with a disease | automatic |  | Returned | The event takes effect and the player is told. Posts message 0x603. | `ret = 0`<br>returns `0` | `gm_ApplyRandomAffliction` `he_PostEntityMessage` | `gm_HandleMsg3fCheckState.c:34` |
| 66 | Route by op | automatic | `op == 0x40` | 0x40 Healed by faith | Event number 0x40 selects gm_HandleMsg40ConsumeSlotBit from the handler table. |  |  | `0x006811b8` |
| 67 | 0x40 Healed by faith | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg40ConsumeSlotBit.c:22` |
| 68 | 0x40 Healed by faith | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: gm_ConsumeRandomEntitySlotBit succeeds. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg40ConsumeSlotBit.c:25` |
| 69 | 0x40 Healed by faith | automatic |  | Returned | The event takes effect and the player is told. Posts message 0x603. | `ret = 0`<br>returns `0` | `gm_ConsumeRandomEntitySlotBit` `he_PostEntityMessage` | `gm_HandleMsg40ConsumeSlotBit.c:30` |
| 70 | Route by op | automatic | `op == 0x41` | 0x41 Healed by an old lady | Event number 0x41 selects gm_HandleMsg41ClearSickness from the handler table. |  |  | `0x006811b8` |
| 71 | 0x41 Healed by an old lady | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg41ClearSickness.c:21` |
| 72 | 0x41 Healed by an old lady | automatic | `!cond` | Returned | The event does not fit the situation and is declined. Required: gm_ClearRandomSicknessBit succeeds. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg41ClearSickness.c:24` |
| 73 | 0x41 Healed by an old lady | automatic |  | Returned | The event takes effect and the player is told. Posts message 0x603. | `ret = 0`<br>returns `0` | `gm_ClearRandomSicknessBit` `he_PostEntityMessage` | `gm_HandleMsg41ClearSickness.c:28` |
| 74 | Route by op | automatic | `op == 0x42` | 0x42 Socks instead of stockings | Event number 0x42 selects gm_HandleMsg42PostNews from the handler table. |  |  | `0x006811b8` |
| 75 | 0x42 Socks instead of stockings | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg42PostNews.c:21` |
| 76 | 0x42 Socks instead of stockings | automatic |  | Returned | The event takes effect and the player is told. Posts message 0x603 with text id request.f4 + 0x12e7. | `ret = 0`<br>returns `0` | `he_PostEntityMessage` | `gm_HandleMsg42PostNews.c:27` |
| 77 | Route by op | automatic | `op == 0x43` | 0x43 Ribbons on the hat | Event number 0x43 selects gm_HandleMsg43PostNews from the handler table. |  |  | `0x006811b8` |
| 78 | 0x43 Ribbons on the hat | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg43PostNews.c:15` |
| 79 | 0x43 Ribbons on the hat | automatic |  | Returned | The event takes effect and the player is told. Posts message 0x603 with text id request.f4 + 0x12e7. | `ret = 0`<br>returns `0` | `he_PostEntityMessage` | `gm_HandleMsg43PostNews.c:20` |
| 80 | Route by op | automatic | `op == 0x44` | 0x44 Cheese on toast | Event number 0x44 selects gm_HandleMsg44PostNews from the handler table. |  |  | `0x006811b8` |
| 81 | 0x44 Cheese on toast | automatic | `!entity_found` | Returned | The person named in the event no longer exists, so nothing happens and code 1 is reported. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg44PostNews.c:15` |
| 82 | 0x44 Cheese on toast | automatic |  | Returned | The event takes effect and the player is told. Posts message 0x603 with text id request.f4 + 0x12e7. | `ret = 0`<br>returns `0` | `he_PostEntityMessage` | `gm_HandleMsg44PostNews.c:20` |
| 83 | Route by op | automatic | `op == 0x2d` | 0x2d Staff riot | Event number 0x2d selects the empty staff riot handler. |  |  | `0x006811b8` |
| 84 | 0x2d Staff riot | automatic |  | Returned | Nothing happens; the event counts as applied. | `ret = 0`<br>returns `0` |  | `gm_HandleStaffRiot.c:4` |
| 85 | Route by op | automatic | `op == 0x35` | 0x35 Employees add storage slots | Event number 0x35 selects the handler that always declines. |  |  | `0x006811b8` |
| 86 | 0x35 Employees add storage slots | automatic |  | Returned | The event is declined without any effect. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsgReturnUnsupported.c:7` |
| 87 | Route by op | automatic |  | Opcode handled elsewhere | Any other event number belongs to a handler documented elsewhere. |  |  | `0x006811b8` |
| 88 | Opcode handled elsewhere | automatic |  | Returned | That handler runs and its result is passed through unchanged. | `ret = other_ret` |  | `0x006811b8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `handle` | handler(msg) | gm_DispatchEntityMessage calls the table entry. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `op` | input | int | 46 | 0..68 | Event opcode. |
| `entity_found` | input | bool | 1 |  | gm_LookupEntityRecordById(request.id) returned a record. |
| `shielded` | input | bool | 0 |  | gm_HasActiveSpecialObject(entity, 0x290) is nonzero: the entity holds an active Crystal Ball (object 0x290). Only some handlers test it. |
| `cond` | input | bool | 1 |  | The handler specific precondition holds. Each opcode state documents it. |
| `other_ret` | input | int | 0 |  | Return value of a handler outside this machine. |
| `ret` | output | int | 0 | 0 = applied, 1 = entity missing, 1024 = 0x400 declined | Handler return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_DispatchEntityMessage` | C source | RELOC | GOLDTL `0x004bbbd0` | [`gm_entity_turn_events.c`](../../../../src/Develop/DieGildeAddOn/game/gm_entity_turn_events.c) |
| `gm_HandleStenchFavorLoss` | C source | RELOC | GOLDTL `0x004b8550` | [`gm_HandleStenchFavorLoss.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleStenchFavorLoss.c) |
| `gm_HandleMsg2eSendAction4a` | C source | RELOC | GOLDTL `0x004ba480` | [`gm_HandleMsg2eSendAction4a.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg2eSendAction4a.c) |
| `gm_BoostRandomBuildingLevel` | C source | RELOC | GOLDTL `0x004ba690` | [`gm_BoostRandomBuildingLevel.c`](../../../../src/Develop/DieGildeAddOn/game/gm_BoostRandomBuildingLevel.c) |
| `gm_HandleMsg30DamageWorker` | C source | RELOC | GOLDTL `0x004ba830` | [`gm_HandleMsg30DamageWorker.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg30DamageWorker.c) |
| `gm_HandleMsg32DeductGood` | C source | RELOC | GOLDTL `0x004bad30` | [`gm_HandleMsg32DeductGood.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg32DeductGood.c) |
| `gm_HandleMsg33DeductBuildingGood` | C source | RELOC | GOLDTL `0x004bae40` | [`gm_HandleMsg33DeductBuildingGood.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg33DeductBuildingGood.c) |
| `gm_NotifyEntityEventTarget` | C source | RELOC | GOLDTL `0x004baf60` | [`gm_NotifyEntityEventTarget.c`](../../../../src/Develop/DieGildeAddOn/game/gm_NotifyEntityEventTarget.c) |
| `gm_HandleMsg39DebitWealth` | C source | RELOC | GOLDTL `0x004bb210` | [`gm_HandleMsg39DebitWealth.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg39DebitWealth.c) |
| `gm_HandleMsg3aBoostSkill` | C source | RELOC | GOLDTL `0x004bb320` | [`gm_HandleMsg3aBoostSkill.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg3aBoostSkill.c) |
| `gm_HandleMsg3bReduceSkill` | C source | RELOC | GOLDTL `0x004bb420` | [`gm_HandleMsg3bReduceSkill.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg3bReduceSkill.c) |
| `gm_HandleMsgGrantPercentWealth` | C source | RELOC | GOLDTL `0x004bb540` | [`gm_HandleMsgGrantPercentWealth.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsgGrantPercentWealth.c) |
| `gm_HandlePostSpouseSeasonMsg` | C source | RELOC | GOLDTL `0x004bb640` | [`gm_HandlePostSpouseSeasonMsg.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandlePostSpouseSeasonMsg.c) |
| `gm_HandleMsg3eGrantBonus` | C source | RELOC | GOLDTL `0x004bb720` | [`gm_HandleMsg3eGrantBonus.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg3eGrantBonus.c) |
| `gm_HandleMsg3fCheckState` | C source | RELOC | GOLDTL `0x004bb820` | [`gm_HandleMsg3fCheckState.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg3fCheckState.c) |
| `gm_HandleMsg40ConsumeSlotBit` | C source | RELOC | GOLDTL `0x004bb8e0` | [`gm_HandleMsg40ConsumeSlotBit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg40ConsumeSlotBit.c) |
| `gm_HandleMsg41ClearSickness` | C source | RELOC | GOLDTL `0x004bb980` | [`gm_HandleMsg41ClearSickness.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg41ClearSickness.c) |
| `gm_HandleMsg42PostNews` | C source | RELOC | GOLDTL `0x004bba20` | [`gm_HandleMsg42PostNews.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg42PostNews.c) |
| `gm_HandleMsg43PostNews` | C source | RELOC | GOLDTL `0x004bbab0` | [`gm_HandleMsg43PostNews.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg43PostNews.c) |
| `gm_HandleMsg44PostNews` | C source | RELOC | GOLDTL `0x004bbb40` | [`gm_HandleMsg44PostNews.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg44PostNews.c) |
| `gm_HandleStaffRiot` | C source | EXACT | GOLDTL `0x004ba470` | [`gm_HandleStaffRiot.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleStaffRiot.c) |
| `gm_HandleMsgReturnUnsupported` | C source | EXACT | GOLDTL `0x004bb080` | [`gm_HandleMsgReturnUnsupported.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsgReturnUnsupported.c) |
| `gm_EntityTurnEventHandlers` | native disassembly | UNKNOWN | GOLDTL `0x006811b8` |  |

## Notes

- Routing transitions cite the handler table at GoldTL 0x006811b8. Every handler body is byte matched (RELOC or EXACT) in GoldTL.
- All handlers format their text with id request.f4 + 0x12e7, where f4 is the event number. The message kind is 0x603 unless a transition names another. The event names in the state labels were read from the game's text data (keys _ZF_PERS_*, 0x12e7 + event number).
- In handler 0x2e a worker with favor below the limit or a full building aborts with 0x400 before the count test; the machine folds these into cond.
- In handler 0x39 the percentage base dbl_1_0_alt is the double 1.0 at GoldTL 0x006629c8 (fadd at 0x004bb281), so the amount is (rand(3) + 1) percent of gm_CalcPersonWealth.
- gm_HandleMsg30DamageWorker, gm_HandleMsg33DeductBuildingGood, gm_HandleMsg39DebitWealth and gm_HandleMsg3eGrantBonus have rows in all four clients. gm_HandleMsg43PostNews (0x004bbab0) and gm_HandleMsg44PostNews (0x004bbb40) have rows in GOLDTL only.
- Building categories come from gm_GetBuildingTypeCategory (spiel.c:5365), which maps the class byte (+0) of the building type prototype. With the names from the building prototype data and the game's text data: category 1 = production businesses (classes 8 Tinctury line, 0xe Boilery line, 0x12 Foundry line, 0x14 Bricklayer line, 0x15 Joiner line, 0x16 Tavern line, 0x1d Graveyard line, 0x1f Vagabonds' Camp line, 0x20 Sewing-Room line); category 2 = raw material sites (0xb Woodland Area, 0xc Quarry, 0xd Mine). Search filter 5 compares the class byte directly: class 7 is Church, Abbey, Cathedral and class 0x16 is Tavern, Public House, Inn. Object 0x290, the protective object, is named Crystal Ball (Kristallkugel, prototype kind 0); the Crystal Ball sold at the occult market stall is the separate object 0x29b (Kristallkugel_Objekt).
