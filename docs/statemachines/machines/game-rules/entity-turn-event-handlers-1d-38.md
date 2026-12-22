# Random turn event handlers 0x1d to 0x2c, 0x31 and 0x36 to 0x38

Generated from [`data/game-rules/entity-turn-event-handlers-1d-38.json`](../../data/game-rules/entity-turn-event-handlers-1d-38.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md) / [Random turn event dispatcher](entity-turn-event-dispatch.md)

Outcome of each random turn event (Zufallsereignis) handler in this opcode range. Every handler looks up the entity, tests its preconditions and returns 1 (entity missing), 0x400 (declined) or 0 (applied).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/entity-turn-event-handlers-1d-38)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 24 | 88 | `msg->op` |

Reviewed: a second reader compared every transition with the code.

![Random turn event handlers 0x1d to 0x2c, 0x31 and 0x36 to 0x38](../../svg/game-rules/entity-turn-event-handlers-1d-38.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Route by opcode" as s1
    state "0x1d Iron bar on a worker's foot" as s2
    state "0x1e Worker killed by a colleague" as s3
    state "0x1f Broom in the eye" as s4
    state "0x20 Thundering voice" as s5
    state "0x21 Prayer at a wayside cross" as s6
    state "0x24 Fugitive under a cart" as s7
    state "0x25 Broken axle" as s8
    state "0x26 Broken cart wheel" as s9
    state "0x27 Good roads" as s10
    state "0x29 Drivers lose their way" as s11
    state "0x2b Worker leaves" as s12
    state "0x2c Gift to a worker" as s13
    state "0x31 Cart won in a bet" as s14
    state "0x38 Object stolen by a pickpocket" as s15
    state "0x28 Theft from a regional transport" as s16
    state "0x36 Storeroom tidied up" as s17
    state "0x37 Fire" as s18
    state "0x22 Storm hits a cart" as s19
    state "0x23 Cart breaks down" as s20
    state "0x2a Tail wind" as s21
    state "Handler outside this machine" as s22
    state "Returned" as s23
    [*] --> s0
    s0 --> s1: handle
    s23 --> s1: handle
    s1 --> s2: [op == 0x1d]
    s2 --> s23: [!entity_found]
    s2 --> s23: [shielded]
    s2 --> s23: [!cond]
    s2 --> s23
    s1 --> s3: [op == 0x1e]
    s3 --> s23: [!entity_found]
    s3 --> s23: [shielded]
    s3 --> s23: [!cond]
    s3 --> s23
    s1 --> s4: [op == 0x1f]
    s4 --> s23: [!entity_found]
    s4 --> s23: [shielded]
    s4 --> s23: [!cond]
    s4 --> s23
    s1 --> s5: [op == 0x20]
    s5 --> s23: [!entity_found]
    s5 --> s23: [shielded]
    s5 --> s23: [!cond]
    s5 --> s23
    s1 --> s6: [op == 0x21]
    s6 --> s23: [!entity_found]
    s6 --> s23
    s1 --> s7: [op == 0x24]
    s7 --> s23: [!entity_found]
    s7 --> s23: [!cond]
    s7 --> s23
    s1 --> s8: [op == 0x25]
    s8 --> s23: [!entity_found]
    s8 --> s23: [shielded]
    s8 --> s23: [!cond]
    s8 --> s23
    s1 --> s9: [op == 0x26]
    s9 --> s23: [!entity_found]
    s9 --> s23: [shielded]
    s9 --> s23: [!cond]
    s9 --> s23
    s1 --> s10: [op == 0x27]
    s10 --> s23: [!entity_found]
    s10 --> s23: [!cond]
    s10 --> s23
    s1 --> s11: [op == 0x29]
    s11 --> s23: [!entity_found]
    s11 --> s23: [shielded]
    s11 --> s23: [!cond]
    s11 --> s23
    s1 --> s12: [op == 0x2b]
    s12 --> s23: [!entity_found]
    s12 --> s23: [shielded]
    s12 --> s23: [!cond]
    s12 --> s23
    s1 --> s13: [op == 0x2c]
    s13 --> s23: [!entity_found]
    s13 --> s23: [!cond]
    s13 --> s23
    s1 --> s14: [op == 0x31]
    s14 --> s23: [!entity_found]
    s14 --> s23: [!cond]
    s14 --> s23
    s1 --> s15: [op == 0x38]
    s15 --> s23: [!entity_found]
    s15 --> s23: [!cond]
    s15 --> s23: [shielded]
    s15 --> s23
    s1 --> s16: [op == 0x28]
    s16 --> s23
    s1 --> s17: [op == 0x36]
    s17 --> s23
    s1 --> s18: [op == 0x37]
    s18 --> s23
    s1 --> s19: [op == 0x22]
    s19 --> s23: [!entity_found]
    s19 --> s23: [shielded]
    s19 --> s23: [!cond]
    s19 --> s23
    s1 --> s20: [op == 0x23]
    s20 --> s23: [!entity_found]
    s20 --> s23: [shielded]
    s20 --> s23: [!cond]
    s20 --> s23
    s1 --> s21: [op == 0x2a]
    s21 --> s23: [!entity_found]
    s21 --> s23: [!cond]
    s21 --> s23
    s1 --> s22
    s22 --> s23
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No random event is being applied. |  |
| Route by opcode |  | choice | The event number selects which random event (Zufallsereignis) happens to the entity. |  |
| 0x1d Iron bar on a worker's foot | `0x1d` | normal | An accident or illness hits a worker in one of the entity's workshops. |  |
| 0x1e Worker killed by a colleague | `0x1e` | normal | A worker in one of the entity's workshops is killed by a blow from a colleague. |  |
| 0x1f Broom in the eye | `0x1f` | normal | An incident in the entity's workshop that can cost the owner health. |  |
| 0x20 Thundering voice | `0x20` | normal | Something costs the entity 2 to 4 action points this round. |  |
| 0x21 Prayer at a wayside cross | `0x21` | normal | The entity prays at a wayside cross and gains 3 to 5 action points (gm_ModifyHealth, field +0x194). |  |
| 0x24 Fugitive under a cart | `0x24` | normal | A fugitive hides under one of the entity's carts on a trade route; the text says he hands over his possessions, but only the message is posted. |  |
| 0x25 Broken axle | `0x25` | normal | An axle breaks on a trade transport and the blacksmith charges 1 or 2 percent of the entity's wealth. |  |
| 0x26 Broken cart wheel | `0x26` | normal | A cart wheel breaks on a regional transport; the message names a repair time of 2 to 4 hours. The effect beyond the message was not found in this handler. |  |
| 0x27 Good roads | `0x27` | normal | Good road conditions: the message says a regional transport arrives 2 to 4 hours early. |  |
| 0x29 Drivers lose their way | `0x29` | normal | The drivers of a long distance transport lose their way; the message gives the later arrival date. |  |
| 0x2b Worker leaves | `0x2b` | normal | A workshop loses a worker who dislikes the owner: he is dismissed (action 0x31, HE_ENTLASSEN). |  |
| 0x2c Gift to a worker | `0x2c` | normal | News about the workers of one of the entity's workshops. |  |
| 0x31 Cart won in a bet | `0x31` | normal | The entity wins a cart in a bet: a Cart (object 0x134) or Trading Cart (0x135) is added to one of its workshops. |  |
| 0x38 Object stolen by a pickpocket | `0x38` | normal | The entity loses one of the objects it carries. |  |
| 0x28 Theft from a regional transport | `0x28` | normal | Strangers steal part of a regional transport's load. The handler is an empty stub, so this event never happens in this build. |  |
| 0x36 Storeroom tidied up | `0x36` | normal | Grateful employees tidy up the storeroom so it holds more goods. The handler is an empty stub, so this event never happens in this build. |  |
| 0x37 Fire | `0x37` | normal | A fire damages the storeroom of a building. The handler is an empty stub, so this event never happens in this build. |  |
| 0x22 Storm hits a cart | `0x22` | normal | A cart of the entity is damaged on the way between two towns. |  |
| 0x23 Cart breaks down | `0x23` | normal | A cart of the entity is lost with its whole load on the way between two towns. |  |
| 0x2a Tail wind | `0x2a` | normal | News about a trip of one of the carts of the entity. Nothing in the world changes. |  |
| Handler outside this machine |  | normal | The event number belongs to a handler documented in a sibling machine. |  |
| Returned |  | normal | The handler has answered: applied, declined or target missing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | handle |  | Route by opcode | A random turn event arrives for one entity. |  |  | `gm_entity_turn_events.c:47` |
| 1 | Returned | handle |  | Route by opcode | The next random turn event arrives. |  |  | `gm_entity_turn_events.c:47` |
| 2 | Route by opcode | automatic | `op == 0x1d` | 0x1d Iron bar on a worker's foot | Event 0x1d is handled by gm_HandleDrainWorkerHealthMsg. An accident or illness hits a worker in one of the entity's workshops. |  |  | `0x0068122c` |
| 3 | 0x1d Iron bar on a worker's foot | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleDrainWorkerHealthMsg.c:40` |
| 4 | 0x1d Iron bar on a worker's foot | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleDrainWorkerHealthMsg.c:43` |
| 5 | 0x1d Iron bar on a worker's foot | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when the entity owns a workshop or raw material site (category 1 or 2) and a worker lives in the randomly chosen one. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleDrainWorkerHealthMsg.c:54` |
| 6 | 0x1d Iron bar on a worker's foot | automatic |  | Returned | On one coin side (rand(2) nonzero) the message is posted and the chosen worker loses rand(30 percent of his health, field +0x1c) plus 10 percent of it; on the other side nothing is posted or changed. Both sides return 0. | `ret = 0`<br>returns `0` | `gm_StartFilteredEntitySearch` `he_PostEntityMessage` `gm_ApplyEntityHealthDelta` | `gm_HandleDrainWorkerHealthMsg.c:73` |
| 7 | Route by opcode | automatic | `op == 0x1e` | 0x1e Worker killed by a colleague | Event 0x1e is handled by gm_HandleMsg1eDamageWorker. A worker in one of the entity's workshops is killed by a blow from a colleague. |  |  | `0x00681230` |
| 8 | 0x1e Worker killed by a colleague | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg1eDamageWorker.c:41` |
| 9 | 0x1e Worker killed by a colleague | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg1eDamageWorker.c:44` |
| 10 | 0x1e Worker killed by a colleague | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when the entity owns a workshop or raw material site (category 1 or 2) and more than 2 workers live in the chosen one. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg1eDamageWorker.c:54` |
| 11 | 0x1e Worker killed by a colleague | automatic |  | Returned | The event happens. Two different workers of the workshop are picked. On one coin side (rand(2) nonzero) the message is posted and the first worker loses his health plus 1, which kills him; on the other nothing is posted or changed. | `ret = 0`<br>returns `0` | `gm_StartFilteredEntitySearch` `he_PostEntityMessage` `gm_ApplyEntityHealthDelta` | `gm_HandleMsg1eDamageWorker.c:80` |
| 12 | Route by opcode | automatic | `op == 0x1f` | 0x1f Broom in the eye | Event 0x1f is handled by gm_HandleMsg1fDrainHealth. An incident in the entity's workshop that can cost the owner health. |  |  | `0x00681234` |
| 13 | 0x1f Broom in the eye | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg1fDrainHealth.c:38` |
| 14 | 0x1f Broom in the eye | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg1fDrainHealth.c:41` |
| 15 | 0x1f Broom in the eye | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when the entity owns a workshop or raw material site (category 1 or 2) with a worker in the chosen one. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg1fDrainHealth.c:51` |
| 16 | 0x1f Broom in the eye | automatic |  | Returned | On one coin side (rand(2) nonzero) the message is posted and the entity itself loses rand(25 percent of its health, field +0x1c) plus 5 percent of it; on the other side nothing is posted or changed. Both sides return 0. | `ret = 0`<br>returns `0` | `he_PostEntityMessage` `gm_ApplyEntityHealthDelta` | `gm_HandleMsg1fDrainHealth.c:65` |
| 17 | Route by opcode | automatic | `op == 0x20` | 0x20 Thundering voice | Event 0x20 is handled by gm_HandleMsg20SpendActionPts. Something costs the entity 2 to 4 action points this round. |  |  | `0x00681238` |
| 18 | 0x20 Thundering voice | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg20SpendActionPts.c:25` |
| 19 | 0x20 Thundering voice | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg20SpendActionPts.c:28` |
| 20 | 0x20 Thundering voice | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when the entity has at least rand(3) + 2 action points (field +0x194). | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg20SpendActionPts.c:31` |
| 21 | 0x20 Thundering voice | automatic |  | Returned | The event happens. The entity loses the rolled 2 to 4 action points. The entity is told by a message. | `ret = 0`<br>returns `0` | `he_PostEntityMessage` `gm_ModifyHealth` | `gm_HandleMsg20SpendActionPts.c:35` |
| 22 | Route by opcode | automatic | `op == 0x21` | 0x21 Prayer at a wayside cross | Event 0x21 is handled by gm_HandleMsg21ModifyHealth. The entity prays at a wayside cross and gains 3 to 5 action points (gm_ModifyHealth, field +0x194). |  |  | `0x0068123c` |
| 23 | 0x21 Prayer at a wayside cross | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg21ModifyHealth.c:24` |
| 24 | 0x21 Prayer at a wayside cross | automatic |  | Returned | The event happens. The entity gains rand(3) + 3 action points. The text names one currency unit (gm_ConvertUnitsToAmount(1)) as the offering, but no money is moved. The entity is told by a message. | `ret = 0`<br>returns `0` | `gm_ConvertUnitsToAmount` `he_PostEntityMessage` `gm_ModifyHealth` | `gm_HandleMsg21ModifyHealth.c:33` |
| 25 | Route by opcode | automatic | `op == 0x24` | 0x24 Fugitive under a cart | Event 0x24 is handled by gm_HandleMsg24PostHandlungNews. A fugitive hides under one of the entity's carts on a trade route; the text says he hands over his possessions, but only the message is posted. |  |  | `0x00681248` |
| 26 | 0x24 Fugitive under a cart | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg24PostHandlungNews.c:42` |
| 27 | 0x24 Fugitive under a cart | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when a trade transport (action type 0x0f) of the entity has an endpoint of type 'G'. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg24PostHandlungNews.c:67` |
| 28 | 0x24 Fugitive under a cart | automatic |  | Returned | The event happens. News of kind 0x5ef names the town of the chosen trade route. Nothing else changes, although the text speaks of a gift. The entity is told by a message. | `ret = 0`<br>returns `0` | `he_StartHandlungSearch` `he_PostEntityMessage` | `gm_HandleMsg24PostHandlungNews.c:98` |
| 29 | Route by opcode | automatic | `op == 0x25` | 0x25 Broken axle | Event 0x25 is handled by gm_HandleMsg24FineWorkshop. An axle breaks on a trade transport and the blacksmith charges 1 or 2 percent of the entity's wealth. |  |  | `0x0068124c` |
| 30 | 0x25 Broken axle | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg24FineWorkshop.c:64` |
| 31 | 0x25 Broken axle | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg24FineWorkshop.c:67` |
| 32 | 0x25 Broken axle | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when a trade transport (action type 0x0f) of the entity has an endpoint of type 'G'. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg24FineWorkshop.c:87` |
| 33 | 0x25 Broken axle | automatic |  | Returned | The event happens. The entity loses (rand(2) + 1) percent of its wealth. News of kind 0x5ef follows only when both ends of the chosen trip still resolve; the money is taken either way. | `ret = 0`<br>returns `0` | `he_StartHandlungSearch` `gm_CalcPersonWealth` `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `gm_HandleMsg24FineWorkshop.c:92` |
| 34 | Route by opcode | automatic | `op == 0x26` | 0x26 Broken cart wheel | Event 0x26 is handled by gm_HandleEntityMsg26. A cart wheel breaks on a regional transport; the message names a repair time of 2 to 4 hours. The effect beyond the message was not found in this handler. |  |  | `0x00681250` |
| 35 | 0x26 Broken cart wheel | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleEntityMsg26.c:37` |
| 36 | 0x26 Broken cart wheel | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleEntityMsg26.c:40` |
| 37 | 0x26 Broken cart wheel | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when a trade transport of the entity matches the endpoint filter. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleEntityMsg26.c:57` |
| 38 | 0x26 Broken cart wheel | automatic |  | Returned | The event happens. News of kind 0x5ef with the repair time rand(3) + 2 hours is posted. The entity is told by a message. | `ret = 0`<br>returns `0` | `he_StartHandlungSearch` `he_PostEntityMessage` | `gm_HandleEntityMsg26.c:68` |
| 39 | Route by opcode | automatic | `op == 0x27` | 0x27 Good roads | Event 0x27 is handled by gm_HandleMsg27PostTradeNews. Good road conditions: the message says a regional transport arrives 2 to 4 hours early. |  |  | `0x00681254` |
| 40 | 0x27 Good roads | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg27PostTradeNews.c:36` |
| 41 | 0x27 Good roads | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when a trade transport of the entity matches the endpoint filter. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg27PostTradeNews.c:53` |
| 42 | 0x27 Good roads | automatic |  | Returned | The event happens. News of kind 0x5ef says the transport arrives rand(3) + 2 hours early. The entity is told by a message. | `ret = 0`<br>returns `0` | `he_StartHandlungSearch` `he_PostEntityMessage` | `gm_HandleMsg27PostTradeNews.c:64` |
| 43 | Route by opcode | automatic | `op == 0x29` | 0x29 Drivers lose their way | Event 0x29 is handled by gm_HandleLostLongDistanceTransport. The drivers of a long distance transport lose their way; the message gives the later arrival date. |  |  | `0x0068125c` |
| 44 | 0x29 Drivers lose their way | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleLostLongDistanceTransport.c:45` |
| 45 | 0x29 Drivers lose their way | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleLostLongDistanceTransport.c:48` |
| 46 | 0x29 Drivers lose their way | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when a trade transport of the entity has an endpoint of type 'G'. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleLostLongDistanceTransport.c:65` |
| 47 | 0x29 Drivers lose their way | automatic |  | Returned | The event happens. For a random matching route the message (kind 0x5ef) names the date one unit after the current game time as the new arrival; it is posted only when both ends of the trip resolve. Nothing else changes. | `ret = 0`<br>returns `0` | `he_StartHandlungSearch` `he_PostEntityMessage` | `gm_HandleLostLongDistanceTransport.c:96` |
| 48 | Route by opcode | automatic | `op == 0x2b` | 0x2b Worker leaves | Event 0x2b is handled by gm_HandleMsg2aSendAction31. A workshop loses a worker who dislikes the owner: he is dismissed (action 0x31, HE_ENTLASSEN). |  |  | `0x00681264` |
| 49 | 0x2b Worker leaves | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg2aSendAction31.c:76` |
| 50 | 0x2b Worker leaves | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg2aSendAction31.c:79` |
| 51 | 0x2b Worker leaves | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when the entity owns a workshop (category 1), more than 2 workers live in the chosen one, and rand(50) exceeds the favor of a random worker toward the owner. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg2aSendAction31.c:83` |
| 52 | 0x2b Worker leaves | automatic |  | Returned | The event happens. The owner gets a message and action 0x31 (HE_ENTLASSEN) is started for the building with the worker's id, so he leaves. The entity is told by a message. | `ret = 0`<br>returns `0` | `gm_CalcEntityFavor` `he_PostEntityMessage` `cm_SendCopyEntityData` | `gm_HandleMsg2aSendAction31.c:129` |
| 53 | Route by opcode | automatic | `op == 0x2c` | 0x2c Gift to a worker | Event 0x2c is handled by gm_HandleMsg2cPostWorkerNews. News about the workers of one of the entity's workshops. |  |  | `0x00681268` |
| 54 | 0x2c Gift to a worker | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleMsg2cPostWorkerNews.c:40` |
| 55 | 0x2c Gift to a worker | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when the entity owns a workshop or raw material site (category 1 or 2) and more than one worker lives in the chosen one. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleMsg2cPostWorkerNews.c:50` |
| 56 | 0x2c Gift to a worker | automatic |  | Returned | The event happens. A news message about the workers is posted. Nothing else changes. The entity is told by a message. | `ret = 0`<br>returns `0` | `gm_StartFilteredEntitySearch` `he_PostEntityMessage` | `gm_HandleMsg2cPostWorkerNews.c:79` |
| 57 | Route by opcode | automatic | `op == 0x31` | 0x31 Cart won in a bet | Event 0x31 is handled by gm_DamageRandomBuilding. The entity wins a cart in a bet: a Cart (object 0x134) or Trading Cart (0x135) is added to one of its workshops. |  |  | `0x0068127c` |
| 58 | 0x31 Cart won in a bet | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_DamageRandomBuilding.c:137` |
| 59 | 0x31 Cart won in a bet | automatic | `!cond` | Returned | The event is declined with code 0x400 when the entity owns no workshop or raw material site (category 1 or 2) or no character is found. The search covers slots 0 to 0x17f or 0x180 to 0x2ff and skips kinds 6, 7 and 10 and above. A second rand(2) picks a downward search (start 0x180, end 0, step -1) half of the time, but the loop runs only while the index is below the end, so that search finds nobody and the event is always declined. | `ret = 0x400`<br>returns `0x400` |  | `gm_DamageRandomBuilding.c:190` |
| 60 | 0x31 Cart won in a bet | automatic |  | Returned | The event happens. One Cart (0x134) or Trading Cart (0x135) is delivered to the chosen building (cm_SendSellObjekt with source -1) and the owner gets a message with a jump to the place. | `ret = 0`<br>returns `0` | `cm_SendSellObjekt` `he_MessageBoxQuickjump` | `gm_DamageRandomBuilding.c:192` |
| 61 | Route by opcode | automatic | `op == 0x38` | 0x38 Object stolen by a pickpocket | Event 0x38 is handled by gm_HandleEntityMsg38. The entity loses one of the objects it carries. |  |  | `0x00681298` |
| 62 | 0x38 Object stolen by a pickpocket | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_HandleEntityMsg38.c:36` |
| 63 | 0x38 Object stolen by a pickpocket | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when rand(0x100) is not below byte 2 of the slot name field (a per entity chance value) and the entity carries a matching object. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleEntityMsg38.c:39` |
| 64 | 0x38 Object stolen by a pickpocket | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. Object 0x290 is the Crystal Ball. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleEntityMsg38.c:42` |
| 65 | 0x38 Object stolen by a pickpocket | automatic |  | Returned | The event happens. One random matching object of the entity is taken away (buyer -1). The entity is told by a message. | `ret = 0`<br>returns `0` | `cm_SendSellObjekt` `he_PostEntityMessage` | `gm_HandleEntityMsg38.c:57` |
| 66 | Route by opcode | automatic | `op == 0x28` | 0x28 Theft from a regional transport | Event 0x28 is handled by gm_HandleLocalTransportTheft, a stub.. Strangers steal part of a regional transport's load. The handler is an empty stub, so this event never happens in this build. |  |  | `0x00681258` |
| 67 | 0x28 Theft from a regional transport | automatic |  | Returned | The stub always declines with code 0x400, so the sender never sees this event applied. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleLocalTransportTheft.c:4` |
| 68 | Route by opcode | automatic | `op == 0x36` | 0x36 Storeroom tidied up | Event 0x36 is handled by gm_HandleLeisureBuildingStockEvent, a stub.. Grateful employees tidy up the storeroom so it holds more goods. The handler is an empty stub, so this event never happens in this build. |  |  | `0x00681290` |
| 69 | 0x36 Storeroom tidied up | automatic |  | Returned | The stub always declines with code 0x400, so the sender never sees this event applied. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleLeisureBuildingStockEvent.c:4` |
| 70 | Route by opcode | automatic | `op == 0x37` | 0x37 Fire | Event 0x37 is handled by gm_HandleBuildingFireEvent, a stub.. A fire damages the storeroom of a building. The handler is an empty stub, so this event never happens in this build. |  |  | `0x00681294` |
| 71 | 0x37 Fire | automatic |  | Returned | The stub always declines with code 0x400, so the sender never sees this event applied. | `ret = 0x400`<br>returns `0x400` |  | `gm_HandleBuildingFireEvent.c:4` |
| 72 | Route by opcode | automatic | `op == 0x22` | 0x22 Storm hits a cart | Event 0x22 is handled by gm_SabotageHandlungItem. A cart of the entity is damaged on the way between two towns. |  |  | `0x00681240` |
| 73 | 0x22 Storm hits a cart | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_SabotageHandlungItem.c:55` |
| 74 | 0x22 Storm hits a cart | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. | `ret = 0x400`<br>returns `0x400` |  | `gm_SabotageHandlungItem.c:58` |
| 75 | 0x22 Storm hits a cart | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when a transport action (kind 0xf) with a cart of this entity is on the way and at least one end of the trip is of type 0x47, the type whose text argument is the name of another town. | `ret = 0x400`<br>returns `0x400` |  | `gm_SabotageHandlungItem.c:75` |
| 76 | 0x22 Storm hits a cart | automatic |  | Returned | The event happens. One of up to 8 such carts is chosen at random and its condition byte at +0x12 falls to 60 to 94 percent of its value. The message names the two ends of the trip. | `ret = 0`<br>returns `0` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `he_PostEntityMessage` | `gm_SabotageHandlungItem.c:85` |
| 77 | Route by opcode | automatic | `op == 0x23` | 0x23 Cart breaks down | Event 0x23 is handled by gm_SabotageHandlungShipment. A cart of the entity is lost with its whole load on the way between two towns. |  |  | `0x00681244` |
| 78 | 0x23 Cart breaks down | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_SabotageHandlungShipment.c:55` |
| 79 | 0x23 Cart breaks down | automatic | `shielded` | Returned | The entity owns the active special object 0x290, which wards off harmful random events. Code 0x400 tells the sender the event did not happen. | `ret = 0x400`<br>returns `0x400` |  | `gm_SabotageHandlungShipment.c:58` |
| 80 | 0x23 Cart breaks down | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when a transport action (kind 0xf) with a cart of this entity is on the way and at least one end of the trip is of type 0x47, the type whose text argument is the name of another town. | `ret = 0x400`<br>returns `0x400` |  | `gm_SabotageHandlungShipment.c:75` |
| 81 | 0x23 Cart breaks down | automatic |  | Returned | The event happens. One of up to 8 such carts is chosen at random and removed from the world. Its transport action becomes due at once. The message (kind 0x5ef) names the two ends of the trip and the value of cart and load. | `ret = 0`<br>returns `0` | `eval_ObjektPreis2Credits` `cm_SendRemoveLinkedObject` `cm_SendSetHE` `he_PostEntityMessage` | `gm_SabotageHandlungShipment.c:89` |
| 82 | Route by opcode | automatic | `op == 0x2a` | 0x2a Tail wind | Event 0x2a is handled by gm_PostRepairBuildingMessage. News about a trip of one of the carts of the entity. Nothing in the world changes. |  |  | `0x00681260` |
| 83 | 0x2a Tail wind | automatic | `!entity_found` | Returned | The entity the event was aimed at no longer exists. Code 1 tells the sender the target is gone. | `ret = 1`<br>returns `1` |  | `gm_PostRepairBuildingMessage.c:40` |
| 84 | 0x2a Tail wind | automatic | `!cond` | Returned | The event does not fit this entity and is declined with code 0x400. It only happens when a transport action (kind 0xf) with a cart of this entity is on the way and at least one end of the trip is of type 0x47, the type whose text argument is the name of another town. | `ret = 0x400`<br>returns `0x400` |  | `gm_PostRepairBuildingMessage.c:57` |
| 85 | 0x2a Tail wind | automatic |  | Returned | The entity only receives a message (kind 0x5ef) that the transport arrives rand(3) + 2 hours early thanks to a tail wind. The handler changes nothing else, despite its name. | `ret = 0`<br>returns `0` | `he_PostEntityMessage` | `gm_PostRepairBuildingMessage.c:85` |
| 86 | Route by opcode | automatic |  | Handler outside this machine | Any other event number is handled elsewhere in the same table. |  |  | `0x006811b8` |
| 87 | Handler outside this machine | automatic |  | Returned | The other handler's answer is passed through unchanged. | `ret = other_ret` |  | `gm_entity_turn_events.c:47` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `handle` | handler(msg) | gm_DispatchEntityMessage calls the table entry. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `op` | input | int | 29 | 0..68 | Event opcode. |
| `entity_found` | input | bool | 1 |  | gm_LookupEntityRecordById(request.id) returned a record. |
| `shielded` | input | bool | 0 |  | gm_HasActiveSpecialObject(entity, 0x290) is nonzero: the entity holds an active Crystal Ball (object 0x290). Only some handlers test it. |
| `cond` | input | bool | 1 |  | The handler specific precondition holds. Each decline transition documents it. |
| `other_ret` | input | int | 0 |  | Return value of a handler outside this machine. |
| `ret` | output | int | 0 | 0 = applied, 1 = entity missing, 1024 = 0x400 declined | Handler return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_DispatchEntityMessage` | C source | RELOC | GOLDTL `0x004bbbd0` | [`gm_entity_turn_events.c`](../../../../src/Develop/DieGildeAddOn/game/gm_entity_turn_events.c) |
| `gm_HandleDrainWorkerHealthMsg` | C source | RELOC | GOLDTL `0x004b8670` | [`gm_HandleDrainWorkerHealthMsg.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleDrainWorkerHealthMsg.c) |
| `gm_HandleMsg1eDamageWorker` | C source | RELOC | GOLDTL `0x004b8860` | [`gm_HandleMsg1eDamageWorker.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg1eDamageWorker.c) |
| `gm_HandleMsg1fDrainHealth` | C source | RELOC | GOLDTL `0x004b8a70` | [`gm_HandleMsg1fDrainHealth.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg1fDrainHealth.c) |
| `gm_HandleMsg20SpendActionPts` | C source | RELOC | GOLDTL `0x004b8c20` | [`gm_HandleMsg20SpendActionPts.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg20SpendActionPts.c) |
| `gm_HandleMsg21ModifyHealth` | C source | RELOC | GOLDTL `0x004b8d00` | [`gm_HandleMsg21ModifyHealth.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg21ModifyHealth.c) |
| `gm_HandleMsg24PostHandlungNews` | C source | RELOC | GOLDTL `0x004b9320` | [`gm_HandleMsg24PostHandlungNews.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg24PostHandlungNews.c) |
| `gm_HandleMsg24FineWorkshop` | C source | RELOC | GOLDTL `0x004b9530` | [`gm_HandleMsg24FineWorkshop.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg24FineWorkshop.c) |
| `gm_HandleEntityMsg26` | C source | RELOC | GOLDTL `0x004b97d0` | [`gm_HandleEntityMsg26.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleEntityMsg26.c) |
| `gm_HandleMsg27PostTradeNews` | C source | RELOC | GOLDTL `0x004b99e0` | [`gm_HandleMsg27PostTradeNews.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg27PostTradeNews.c) |
| `gm_HandleLostLongDistanceTransport` | C source | RELOC | GOLDTL `0x004b9bd0` | [`gm_HandleLostLongDistanceTransport.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleLostLongDistanceTransport.c) |
| `gm_HandleMsg2aSendAction31` | C source | RELOC | GOLDTL `0x004ba080` | [`gm_HandleMsg2aSendAction31.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg2aSendAction31.c) |
| `gm_HandleMsg2cPostWorkerNews` | C source | RELOC | GOLDTL `0x004ba2e0` | [`gm_HandleMsg2cPostWorkerNews.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleMsg2cPostWorkerNews.c) |
| `gm_DamageRandomBuilding` | C source | RELOC | GOLDTL `0x004ba9f0` | [`gm_DamageRandomBuilding.c`](../../../../src/Develop/DieGildeAddOn/game/gm_DamageRandomBuilding.c) |
| `gm_HandleEntityMsg38` | C source | RELOC | GOLDTL `0x004bb0b0` | [`gm_HandleEntityMsg38.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleEntityMsg38.c) |
| `gm_HandleLocalTransportTheft` | C source | EXACT | GOLDTL `0x004b9bc0` | [`gm_HandleLocalTransportTheft.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleLocalTransportTheft.c) |
| `gm_HandleLeisureBuildingStockEvent` | C source | EXACT | GOLDTL `0x004bb090` | [`gm_HandleLeisureBuildingStockEvent.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleLeisureBuildingStockEvent.c) |
| `gm_HandleBuildingFireEvent` | C source | EXACT | GOLDTL `0x004bb0a0` | [`gm_HandleBuildingFireEvent.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleBuildingFireEvent.c) |
| `gm_SabotageHandlungItem` | C source | RELOC |  | [`gm_SabotageHandlungItem.c`](../../../../src/Develop/DieGildeAddOn/game/gm_SabotageHandlungItem.c) |
| `gm_SabotageHandlungShipment` | C source | RELOC |  | [`gm_SabotageHandlungShipment.c`](../../../../src/Develop/DieGildeAddOn/game/gm_SabotageHandlungShipment.c) |
| `gm_PostRepairBuildingMessage` | C source | RELOC |  | [`gm_PostRepairBuildingMessage.c`](../../../../src/Develop/DieGildeAddOn/game/gm_PostRepairBuildingMessage.c) |

## Notes

- Routing transitions cite the slot of the handler table at GoldTL 0x006811b8. The handler bodies are byte matched (RELOC or EXACT) in GoldTL.
- All handlers format their text with id request.f4 + 0x12e7, where f4 is the event number. The message kind is 0x603 unless a transition names another. The event names in the state labels were read from the game's text data (keys _ZF_PERS_*, 0x12e7 + event number).
- cm_RequestTransferCurrencyNoKill takes (destination, source, town, amount). The docs state the direction from that argument order. Several function names in the repository (DebitWealth, GrantBonus) read the other way round. In this range only handlers of harmful events test the protective object 0x290 (0x1d to 0x20, 0x22, 0x23, 0x25, 0x26, 0x29, 0x2b, 0x38); the handlers of good or neutral events (0x21, 0x24, 0x27, 0x2a, 0x2c, 0x31) do not, which fits this reading.
- Where a handler has several decline tests they are folded into cond; the transition cites the first one.
- Building categories come from gm_GetBuildingTypeCategory (spiel.c:3396), which maps the class byte (+0) of the building type prototype. With the names from the building prototype data and the game's text data: category 1 = production businesses (classes 8 Tinctury line, 0xe Boilery line, 0x12 Foundry line, 0x14 Bricklayer line, 0x15 Joiner line, 0x16 Tavern line, 0x1d Graveyard line, 0x1f Vagabonds' Camp line, 0x20 Sewing-Room line); category 2 = raw material sites (0xb Woodland Area, 0xc Quarry, 0xd Mine). Search filter 5 compares the class byte directly: class 7 is Church, Abbey, Cathedral and class 0x16 is Tavern, Public House, Inn. Object 0x290, the protective object, is named Crystal Ball (Kristallkugel, prototype kind 0); the Crystal Ball sold at the occult market stall is the separate object 0x29b (Kristallkugel_Objekt).
- gm_DamageRandomBuilding has a separate Gold body in the same file (lines 18 to 110) with the same tests; line numbers cite the GoldTL body.
- The file gm_HandleMsg24FineWorkshop.c holds the handler of opcode 0x25, and gm_HandleMsg2aSendAction31.c the handler of opcode 0x2b. The names carry the wrong opcode.
- Opcode 0x1c and the remaining opcodes from 0x2d are in entity-turn-event-handlers-2d-44.
