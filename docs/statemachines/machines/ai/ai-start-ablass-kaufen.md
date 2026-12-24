# AI method 0x26 Ablass Kaufen (pick)

Generated from [`data/ai/ai-start-ablass-kaufen.json`](../../data/ai/ai-start-ablass-kaufen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x26: buy an indulgence (Ablass) at a church to clear crimes. It runs only in the time slot derived from the entity id, needs enough crime severity and a church owned by someone else, and pays either money or action points.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-ablass-kaufen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x26 Ablass Kaufen (pick)](../../svg/ai/ai-start-ablass-kaufen.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level and own time slot?" as s2
    state "Crime severity high enough?" as s3
    state "Foreign church available?" as s4
    state "Pay with money or action points?" as s5
    state "Amount within 44% of funds?" as s6
    state "Selected (returns 0x26)" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s7 --> s2: start
    s2 --> s1: [busy != 0 || !slot_match]
    s2 --> s3
    s3 --> s1: [rnd8 + 8 ＞ severity]
    s3 --> s4
    s4 --> s1: [churches == 0]
    s4 --> s5
    s5 --> s6: [x194 ＜ 4]
    s5 --> s7
    s6 --> s1: [amount ＞ funds * 44 / 100]
    s6 --> s7
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level and own time slot? |  | choice | Each entity may think about indulgences only in the time slot given by its entity id, which spreads the purchases over the day. |  |
| Crime severity high enough? |  | choice | The actor only cares once its crimes weigh at least 8 to 15 severity points (random threshold). |  |
| Foreign church available? |  | choice | The indulgence is bought at a church (building category 7) owned by someone else. |  |
| Pay with money or action points? |  | choice | An actor with fewer than 4 action points (+0x194) pays in money, others pay in action points (pay kind 0xf). |  |
| Amount within 44% of funds? |  | choice | The money price grows with crime severity, the actor's wealth and how little the church owner likes the actor. The actor spends at most 44% of its funds. |  |
| Selected (returns 0x26) | `0x26` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level and own time slot? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartAblassKaufen.c:24` |
| 1 | Rejected (returns 0) | start |  | Top-level and own time slot? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartAblassKaufen.c:24` |
| 2 | Selected (returns 0x26) | start |  | Top-level and own time slot? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartAblassKaufen.c:24` |
| 3 | Top-level and own time slot? | automatic | `busy != 0 \|\| !slot_match` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartAblassKaufen.c:37` |
| 4 | Top-level and own time slot? | automatic |  | Crime severity high enough? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartAblassKaufen.c:37` |
| 5 | Crime severity high enough? | automatic | `rnd8 + 8 > severity` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_SumStraftatSeverity` `gm_CountStraftatenForEntity` `gm_RandomMod` | `ai_StartAblassKaufen.c:41` |
| 6 | Crime severity high enough? | automatic |  | Foreign church available? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartAblassKaufen.c:41` |
| 7 | Foreign church available? | automatic | `churches == 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` | `ai_StartAblassKaufen.c:53` |
| 8 | Foreign church available? | automatic |  | Pay with money or action points? | A random church from the list becomes the target. |  | `gm_RandomMod` | `ai_StartAblassKaufen.c:54` |
| 9 | Pay with money or action points? | automatic | `x194 < 4` | Amount within 44% of funds? | The actor is short of points and has to pay with money. |  | `gm_GetSeasonTreasury` `gm_CalcPersonWealth` `gm_CalcEntityFavor` `gm_HasActiveSpecialObject` | `ai_StartAblassKaufen.c:56` |
| 10 | Pay with money or action points? | automatic |  | Selected (returns 0x26) | h = action points (+0x194) / 2 rounded up to even; clears h / 2 crimes, capped at the crime count. | `price = (x194 / 2 + ((x194 / 2) & 1)) / 2 > crimes ? crimes * 2 : x194 / 2 + ((x194 / 2) & 1)`<br>`cleared = min((x194 / 2 + ((x194 / 2) & 1)) / 2, crimes)`<br>`pay_kind = 0xf`<br>`ret = 0x26`<br>returns `0x26` |  | `ai_StartAblassKaufen.c:80` |
| 11 | Amount within 44% of funds? | automatic | `amount > funds * 44 / 100` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartAblassKaufen.c:67` |
| 12 | Amount within 44% of funds? | automatic |  | Selected (returns 0x26) | The price is acceptable: the actor will buy the indulgence with money and have its crimes cleared. | `price = amount`<br>`cleared = max(crimes, 1)`<br>`pay_kind = 0x12`<br>`ret = 0x26`<br>returns `0x26` |  | `ai_StartAblassKaufen.c:71` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartAblassKaufen() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `slot_match` | input | bool | 1 |  | (entity id & 3) == game time % 4 and (entity id & 7) == game hour % 8. |
| `severity` | input | int | 20 |  | gm_SumStraftatSeverity(entity id). |
| `crimes` | input | int | 2 |  | gm_CountStraftatenForEntity(entity id). |
| `rnd8` | input | int | 0 | 0..7 | gm_RandomMod(8). |
| `churches` | input | int | 1 | 0.. | Number of category 7 buildings with an owner other than the entity and without flag bit 1 at +0x5a. They are stored in an 8 entry stack array with no bound check (ai_StartAblassKaufen.c:48), so a ninth eligible church writes past it. |
| `x194` | input | int | 0 |  | Action points of the actor (field +0x194). Below 4 selects the money path. |
| `amount` | input | int | 3200 |  | Money path: clamp(severity * (200 - favor) * 0.01 * wealth * 0.005 * 0.01, 3200, 320000), halved when special object 0x2c6 is active. |
| `funds` | input | int | 20000 |  | gm_GetSeasonTreasury(entity, active town). |
| `pay_kind` | output | int | 0 | 15 = 0xf action points, 18 = 0x12 money | Byte written to *kind. |
| `price` | output | int | 0 |  | Value written to out+0x10. |
| `cleared` | output | int | 0 |  | Value written to out+0x14 (float): crimes to clear. |
| `ret` | output | int | 0 |  | Return value of ai_StartAblassKaufen. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartAblassKaufen` | C source | RELOC | GOLDTL `0x0049c310` | [`ai_StartAblassKaufen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartAblassKaufen.c) |

## Notes

- ai_StartAblassKaufen: GOLD 0x0049c8d0, GOLDDE 0x0049c8e0, GOLDTL 0x0049c310 and GOLDDETL 0x0048ad50. The run callback ai_RunAblassKaufen is outside this slice part.
