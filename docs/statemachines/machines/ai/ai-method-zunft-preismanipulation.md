# AI method 0x36 Zunft Preismanipulation

Generated from [`data/ai/ai-method-zunft-preismanipulation.json`](../../data/ai/ai-method-zunft-preismanipulation.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Computer player method 0x36: a guild master manipulates prices (Preismanipulation). The pick callback rates up to seven trades by workshop levels in town and by the price ratio of their goods, takes the trade with the lowest score as target and decides the direction (-1 or +1). The run callback forwards the order to gm_ExecZunftPreismanipulation.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-method-zunft-preismanipulation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 11 | 22 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x36 Zunft Preismanipulation](../../svg/ai/ai-method-zunft-preismanipulation.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call by an entitled guild master?" as s2
    state "Two rated trades?" as s3
    state "Is the low trade weak ground?" as s4
    state "Is the high trade attractive?" as s5
    state "Roll the direction" as s6
    state "Selected (returns 0x36)" as s7
    state "Record type 0x15?" as s8
    state "Executed" as s9
    state "Run failed (returns 0)" as s10
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s7 --> s2: start
    s9 --> s2: start
    s10 --> s2: start
    s7 --> s8: run
    s2 --> s1: [parent != 0 || mode != 0 || !allowed]
    s2 --> s3
    s3 --> s1: [!pair_found]
    s3 --> s4
    s4 --> s1: [(k_avg_gt1 || k_own == 0) && (best_avg_lt1 || !…]
    s4 --> s5: [k_avg_gt1 || k_own == 0]
    s4 --> s5
    s5 --> s6: [!best_avg_lt1 && best_minor]
    s5 --> s1: [k_avg_gt1 || k_own == 0]
    s5 --> s7
    s6 --> s7: [tie == -1]
    s6 --> s7: [rnd4 == 0]
    s6 --> s7: [rnd4 == 2]
    s6 --> s1
    s8 --> s9: [rec_type == 0x15]
    s8 --> s10
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call by an entitled guild master? |  | choice | Only the top-level loop may start this, and the guild rules must allow the actor to manipulate prices. |  |
| Two rated trades? |  | choice | All owned workshops in town (category mask 0x744180) are grouped into guild slots 1 to 7. Each slot with buildings and price data gets a score from the actor's share and the price ratio. The lowest and the highest scoring slots must differ. |  |
| Is the low trade weak ground? |  | choice | When the low scoring trade has prices above normal, or the actor owns nothing in it, acting there only makes sense against the strong trade. |  |
| Is the high trade attractive? |  | choice | A high trade with good prices where the actor is a minor player leaves the direction open. Otherwise the actor supports its own low trade. |  |
| Roll the direction |  | choice | With no fixed direction a four sided roll gives -1, 0, 1 or 2. Only -1 and 1 lead to an order. |  |
| Selected (returns 0x36) | `0x36` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |
| Record type 0x15? |  | choice | The stored request must be the price order written by the pick callback. |  |
| Executed |  | normal | The run callback reported success, so ai_RunSelectedMethod applies the desire effects of the method. |  |
| Run failed (returns 0) |  | normal | The run callback returned 0, so no desire effects are applied this turn. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call by an entitled guild master? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `0x0049f6d0` |
| 1 | Rejected (returns 0) | start |  | Top-level call by an entitled guild master? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `0x0049f6d0` |
| 2 | Selected (returns 0x36) | start |  | Top-level call by an entitled guild master? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `0x0049f6d0` |
| 3 | Executed | start |  | Top-level call by an entitled guild master? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `0x0049f6d0` |
| 4 | Run failed (returns 0) | start |  | Top-level call by an entitled guild master? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `0x0049f6d0` |
| 5 | Selected (returns 0x36) | run |  | Record type 0x15? | The decision loop executes the stored method for the entity. |  |  | `ai_RunZunftPreismanipulation:1` |
| 6 | Top-level call by an entitled guild master? | automatic | `parent != 0 \|\| mode != 0 \|\| !allowed` | Rejected (returns 0) | The call is a nested request, or the guild rules do not let the actor manipulate prices, so the method is refused. | returns `0` | `gm_CheckZunftPreismanipulation` | `0x0049f6d0` |
| 7 | Top-level call by an entitled guild master? | automatic |  | Two rated trades? | This test is passed and the evaluation moves on to the next question. |  | `gm_CheckZunftPreismanipulation` | `0x0049f6d0` |
| 8 | Two rated trades? | automatic | `!pair_found` | Rejected (returns 0) | Fewer than two trades could be rated, or the lowest and highest scoring slot are the same, so there is nothing to play off. | returns `0` | `gm_MapBuildingCatToGuildSlot` `ai_EvalRecipePriceRatios` | `0x0049f6d0` |
| 9 | Two rated trades? | automatic |  | Is the low trade weak ground? | This test is passed and the evaluation moves on to the next question. | `tie = 0` | `gm_MapBuildingCatToGuildSlot` `ai_EvalRecipePriceRatios` | `0x0049f6d0` |
| 10 | Is the low trade weak ground? | automatic | `(k_avg_gt1 \|\| k_own == 0) && (best_avg_lt1 \|\| !best_minor)` | Rejected (returns 0) | The actor has no stake in the low trade and the high trade is not one where it is a minor player with good prices. | returns `0` |  | `0x0049f6d0` |
| 11 | Is the low trade weak ground? | automatic | `k_avg_gt1 \|\| k_own == 0` | Is the high trade attractive? | The direction is fixed to -1. | `tie = -1` |  | `0x0049f6d0` |
| 12 | Is the low trade weak ground? | automatic |  | Is the high trade attractive? | The actor has a stake in the low trade and its prices are not above normal. |  |  | `0x0049f6d0` |
| 13 | Is the high trade attractive? | automatic | `!best_avg_lt1 && best_minor` | Roll the direction | The direction is taken from the earlier decision or rolled. |  |  | `0x0049f6d0` |
| 14 | Is the high trade attractive? | automatic | `k_avg_gt1 \|\| k_own == 0` | Rejected (returns 0) | Supporting the low trade is pointless without a stake or with prices already high. | returns `0` |  | `0x0049f6d0` |
| 15 | Is the high trade attractive? | automatic |  | Selected (returns 0x36) | The guild master will push the prices of his own weaker trade in direction +1. The order is {type 0x15, slot k + 1, +0x10 direction}. | `direction = 1`<br>`ret = 0x36`<br>returns `0x36` |  | `0x0049f6d0` |
| 16 | Roll the direction | automatic | `tie == -1` | Selected (returns 0x36) | Direction -1 was fixed earlier. | `direction = -1`<br>`ret = 0x36`<br>returns `0x36` |  | `0x0049f6d0` |
| 17 | Roll the direction | automatic | `rnd4 == 0` | Selected (returns 0x36) | The roll gives direction -1. | `direction = -1`<br>`ret = 0x36`<br>returns `0x36` | `gm_RandomMod` | `0x0049f6d0` |
| 18 | Roll the direction | automatic | `rnd4 == 2` | Selected (returns 0x36) | The roll gives direction +1. | `direction = 1`<br>`ret = 0x36`<br>returns `0x36` | `gm_RandomMod` | `0x0049f6d0` |
| 19 | Roll the direction | automatic |  | Rejected (returns 0) | The roll gives direction 0 or 2 (gm_RandomMod result 1 or 3), so the actor leaves prices alone this turn. | returns `0` | `gm_RandomMod` | `0x0049f6d0` |
| 20 | Record type 0x15? | automatic | `rec_type == 0x15` | Executed | The order {3, guild slot, direction} is executed by the guild code. | `run_ret = 0x36`<br>returns `0x36` | `gm_ExecZunftPreismanipulation` | `ai_RunZunftPreismanipulation:6` |
| 21 | Record type 0x15? | automatic |  | Run failed (returns 0) | The stored request is not a price order. | returns `0` |  | `ai_RunZunftPreismanipulation:12` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartZunftPreismanipulation() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |
| `run` | ai_RunZunftPreismanipulation() | ai_RunSelectedMethod calls the run callback with the entity and the two stored 0x18 byte argument records (entity+0x134, entity+0x14c). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `parent` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `mode` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `allowed` | input | bool | 1 |  | gm_CheckZunftPreismanipulation(actor) == 1. |
| `pair_found` | input | bool | 1 |  | Two different trades were rated: a lowest scoring one (k) and a highest scoring one (best). |
| `k_avg_gt1` | input | bool | 0 |  | Average price ratio of trade k is above 1.0. |
| `k_own` | input | int | 1 | 0..15 | Summed levels of the actor's own workshops in trade k (capped at 15). |
| `best_avg_lt1` | input | bool | 0 |  | Average price ratio of trade best is below 1.0. |
| `best_minor` | input | bool | 0 |  | In trade best the actor's own levels * 2 + 1 are below the total levels: the actor is a minor player there. |
| `rnd4` | input | int | 0 | 0..3 | gm_RandomMod(4). |
| `rec_type` | input | int | 21 |  | Run: first byte of the stored record. |
| `tie` | internal | int | 0 |  | Working direction value. |
| `direction` | output | int | 0 |  | Value written to order+0x10: -1 or 1. Which sign raises prices is not established. |
| `ret` | output | int | 0 |  | Return value of ai_StartZunftPreismanipulation. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |
| `run_ret` | output | int | 0 |  | Return value of ai_RunZunftPreismanipulation. Nonzero makes ai_RunSelectedMethod apply the desire effects. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartZunftPreismanipulation` | native disassembly | RELOC | GOLDTL `0x0049f6d0` | [`ai_StartZunftPreismanipulation.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartZunftPreismanipulation.c) |
| `ai_RunZunftPreismanipulation` | C source | RELOC | GOLDTL `0x0049fa80` | [`ai_StartZunftAufruhr.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartZunftAufruhr.c) |

## Notes

- ai_StartZunftPreismanipulation was SIZE_MISMATCH at the time in GOLDTL and GOLDDETL. The transitions were read from the GOLDTL decompile at 0x0049f6d0, which agrees with ai_StartZunftPreismanipulation:25-190.
- When a later trade scores below the current lowest one, the code stores index 1 in k, not the loop index (native 0x0049f6d0, ai_StartZunftPreismanipulation:204). The machine treats k as given.
- Score per trade: (total + 1 - own) / total * (16 - own) / 15 * average price ratio, with total and own capped at 15.
- ai_RunZunftPreismanipulation is in ai_StartZunftAufruhr and has status RELOC.
