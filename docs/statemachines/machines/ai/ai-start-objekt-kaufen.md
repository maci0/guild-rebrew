# AI method 0xc Objekt Kaufen (Markt) (pick)

Generated from [`data/ai/ai-start-objekt-kaufen.json`](../../data/ai/ai-start-objekt-kaufen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0xc: buy an object at the market. It only answers a nested request of type 2 with request code 2 and accepts when a city holder stocks the object and the (optionally scaled) treasury covers the season price.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-objekt-kaufen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 7 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0xc Objekt Kaufen (Markt) (pick)](../../svg/ai/ai-start-objekt-kaufen.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Request type 2, code 2?" as s2
    state "City holder?" as s3
    state "In stock?" as s4
    state "Budget covers price?" as s5
    state "Selected (returns 0xc)" as s6
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s6 --> s2: start
    s2 --> s1: [k != 2 || req_type != 2]
    s2 --> s3
    s3 --> s1: [!holder_found]
    s3 --> s4
    s4 --> s1: [!in_stock]
    s4 --> s5
    s5 --> s1: [budget ＜ price]
    s5 --> s6
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Request type 2, code 2? |  | choice | The market purchase only answers a method that asks for an object to be bought (record type 2, request code 2). |  |
| City holder? |  | choice | Some holder in town must trade the object. |  |
| In stock? |  | choice | The holder must have at least one in stock. |  |
| Budget covers price? |  | choice | The buyer's treasury, limited to the budget share named in the request, must cover the current price. |  |
| Selected (returns 0xc) | `0xc` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Request type 2, code 2? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `am_PssblObjektKaufenMarkt:1` |
| 1 | Rejected (returns 0) | start |  | Request type 2, code 2? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `am_PssblObjektKaufenMarkt:1` |
| 2 | Selected (returns 0xc) | start |  | Request type 2, code 2? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `am_PssblObjektKaufenMarkt:1` |
| 3 | Request type 2, code 2? | automatic | `k != 2 \|\| req_type != 2` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `am_PssblObjektKaufenMarkt:7` |
| 4 | Request type 2, code 2? | automatic |  | City holder? | This test is passed and the evaluation moves on to the next question. |  |  | `am_PssblObjektKaufenMarkt:7` |
| 5 | City holder? | automatic | `!holder_found` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_FindCityItemHolder` | `am_PssblObjektKaufenMarkt:9` |
| 6 | City holder? | automatic |  | In stock? | This test is passed and the evaluation moves on to the next question. |  |  | `am_PssblObjektKaufenMarkt:9` |
| 7 | In stock? | automatic | `!in_stock` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_ff_Objekt` `gm_GetMsgField` | `am_PssblObjektKaufenMarkt:11` |
| 8 | In stock? | automatic |  | Budget covers price? | This test is passed and the evaluation moves on to the next question. |  |  | `am_PssblObjektKaufenMarkt:11` |
| 9 | Budget covers price? | automatic | `budget < price` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_GetSeasonTreasury` `gm_GetSeasonPrice` | `am_PssblObjektKaufenMarkt:16` |
| 10 | Budget covers price? | automatic |  | Selected (returns 0xc) | The character will buy the object from the trader in town who stocks it. out = {type 1, holder entity id, 1}. | `ret = 0xc` |  | `am_PssblObjektKaufenMarkt:17` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | am_PssblObjektKaufenMarkt() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `k` | input | int | 2 |  | Third argument (request code). Must be 2. |
| `req_type` | input | int | 2 |  | Type byte of the request record. Must be 2. |
| `holder_found` | input | bool | 1 |  | gm_FindCityItemHolder(object id) returns a holder. |
| `in_stock` | input | bool | 1 |  | The holder has the object and gm_GetMsgField(holder, slot) >= 1. |
| `budget` | input | int | 5000 |  | Treasury, multiplied by the request fraction f when 0 < f < 1. |
| `price` | input | int | 1000 |  | gm_GetSeasonPrice(object id, active town). |
| `ret` | output | int | 0 |  | Return value of am_PssblObjektKaufenMarkt. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `am_PssblObjektKaufenMarkt` | C source | EXACT | GOLDTL `0x0049c1c0` | [`ai_methoden.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_methoden.c) |
