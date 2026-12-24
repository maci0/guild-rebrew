# AI method 0xe Raum kaufen (pick)

Generated from [`data/ai/ai-start-raum-kaufen.json`](../../data/ai/ai-start-raum-kaufen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0xe: buy a room extension (Raum) for a building. It only answers a nested request (code 1) for an object of prototype kind 2 in a named building and accepts when the owner can pay and the room limit, counting pending actions 0x1f, is not reached.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-raum-kaufen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 12 | 21 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0xe Raum kaufen (pick)](../../svg/ai/ai-start-raum-kaufen.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Not kind 3?" as s2
    state "Request code 1?" as s3
    state "Item request type 2?" as s4
    state "Prototype kind 2?" as s5
    state "Building request type 4?" as s6
    state "Building with owner?" as s7
    state "Budget covers price?" as s8
    state "Rooms below limit?" as s9
    state "Rooms plus pending below limit?" as s10
    state "Selected (returns 0xe)" as s11
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s11 --> s2: start
    s2 --> s1: [kind3]
    s2 --> s3
    s3 --> s1: [mode != 1]
    s3 --> s4
    s4 --> s1: [item_type != 2]
    s4 --> s5
    s5 --> s1: [proto_kind != 2]
    s5 --> s6
    s6 --> s1: [bld_type != 4]
    s6 --> s7
    s7 --> s1: [!building_ok]
    s7 --> s8
    s8 --> s1: [budget ＜ price]
    s8 --> s9
    s9 --> s1: [rooms ≥ limit]
    s9 --> s10
    s10 --> s1: [rooms + pending ≥ limit]
    s10 --> s11
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Not kind 3? |  | choice | Rooms are not bought for entity kind 3 (the meaning of kind 3 is not established; such entities have no residence and use flag bits at +0x1e8 instead). |  |
| Request code 1? |  | choice | The method only answers a request to put an item into a building (request code 1). |  |
| Item request type 2? |  | choice | The first record must name an object to buy. |  |
| Prototype kind 2? |  | choice | The object must be a room (object prototype kind 2). |  |
| Building request type 4? |  | choice | The second record must name the building. |  |
| Building with owner? |  | choice | The building must exist and have an owner. |  |
| Budget covers price? |  | choice | The owner's treasury, limited to the budget share in the request, must cover the price. |  |
| Rooms below limit? |  | choice | Each building type allows a fixed number of rooms. |  |
| Rooms plus pending below limit? |  | choice | Rooms already ordered (action 0x1f, HE_GEB_RAUM_UPGRADEN) count against the limit too. |  |
| Selected (returns 0xe) | `0xe` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Not kind 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartRaumKaufen.c:26` |
| 1 | Rejected (returns 0) | start |  | Not kind 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartRaumKaufen.c:26` |
| 2 | Selected (returns 0xe) | start |  | Not kind 3? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartRaumKaufen.c:26` |
| 3 | Not kind 3? | automatic | `kind3` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartRaumKaufen.c:35` |
| 4 | Not kind 3? | automatic |  | Request code 1? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartRaumKaufen.c:35` |
| 5 | Request code 1? | automatic | `mode != 1` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartRaumKaufen.c:38` |
| 6 | Request code 1? | automatic |  | Item request type 2? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartRaumKaufen.c:38` |
| 7 | Item request type 2? | automatic | `item_type != 2` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartRaumKaufen.c:41` |
| 8 | Item request type 2? | automatic |  | Prototype kind 2? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartRaumKaufen.c:41` |
| 9 | Prototype kind 2? | automatic | `proto_kind != 2` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartRaumKaufen.c:44` |
| 10 | Prototype kind 2? | automatic |  | Building request type 4? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartRaumKaufen.c:44` |
| 11 | Building request type 4? | automatic | `bld_type != 4` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartRaumKaufen.c:47` |
| 12 | Building request type 4? | automatic |  | Building with owner? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartRaumKaufen.c:47` |
| 13 | Building with owner? | automatic | `!building_ok` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_SearchTable67` | `ai_StartRaumKaufen.c:51` |
| 14 | Building with owner? | automatic |  | Budget covers price? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartRaumKaufen.c:51` |
| 15 | Budget covers price? | automatic | `budget < price` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_GetSeasonTreasury` `gm_GetSeasonPrice` | `ai_StartRaumKaufen.c:62` |
| 16 | Budget covers price? | automatic |  | Rooms below limit? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartRaumKaufen.c:62` |
| 17 | Rooms below limit? | automatic | `rooms >= limit` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_QueryEntities` `gm_NextEntityQueryMatch` | `ai_StartRaumKaufen.c:74` |
| 18 | Rooms below limit? | automatic |  | Rooms plus pending below limit? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartRaumKaufen.c:74` |
| 19 | Rooms plus pending below limit? | automatic | `rooms + pending >= limit` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `he_StartHandlungSearch` `he_fn_Handlung` | `ai_StartRaumKaufen.c:82` |
| 20 | Rooms plus pending below limit? | automatic |  | Selected (returns 0xe) | There is still space for one more room, so the purchase is offered. | `ret = 0xe` |  | `ai_StartRaumKaufen.c:82` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartRaumKaufen() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `mode` | input | int | 1 |  | Third argument (request code). Must be 1. |
| `item_type` | input | int | 2 |  | Type byte of the item request. Must be 2. |
| `proto_kind` | input | int | 2 |  | Kind of the object prototype. Must be 2. |
| `bld_type` | input | int | 4 |  | Type byte of the building request. Must be 4. |
| `building_ok` | input | bool | 1 |  | gm_SearchTable67(building id) finds a building with an owner slot other than 0xffff. |
| `budget` | input | int | 5000 |  | Owner treasury, multiplied by the request fraction f when 0 < f < 1. |
| `price` | input | int | 1000 |  | gm_GetSeasonPrice(object id, active town). |
| `rooms` | input | int | 0 | 0.. | Objects of kind 4/2 in the building whose id is not 0xfd. |
| `pending` | input | int | 0 | 0.. | Active actions 0x1f for this building. |
| `limit` | input | int | 3 |  | Prototype byte +0x21: room limit of the building type. |
| `ret` | output | int | 0 |  | Return value of ai_StartRaumKaufen. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartRaumKaufen` | C source | RELOC | GOLDTL `0x004974e0` | [`ai_StartRaumKaufen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartRaumKaufen.c) |

## Notes

- ai_StartRaumKaufen: GOLD 0x00497ae0, GOLDDE 0x00497af0, GOLDTL 0x004974e0 and GOLDDETL 0x00485f60. The request records are not modified.
