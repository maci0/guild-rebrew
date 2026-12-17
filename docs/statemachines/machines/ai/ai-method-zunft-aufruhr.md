# AI method 0x37 Zunft Aufruhr

Generated from [`data/ai/ai-method-zunft-aufruhr.json`](../../data/ai/ai-method-zunft-aufruhr.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Computer player method 0x37: incite a guild riot (Zunftaufruhr) at a building of a disliked owner. The pick callback checks guild rank and treasury and picks the target. The run callback forwards to gm_ExecZunftAufruhr.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-method-zunft-aufruhr)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 12 | 20 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x37 Zunft Aufruhr](../../svg/ai/ai-method-zunft-aufruhr.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Guild rank allows it?" as s3
    state "Cost within 22% of treasury?" as s4
    state "Target found?" as s5
    state "Target record resolved?" as s6
    state "Any entity belongs to the target?" as s7
    state "Selected (returns 0x37)" as s8
    state "Record type 4?" as s9
    state "Executed" as s10
    state "Run failed (returns 0)" as s11
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s8 --> s2: start
    s10 --> s2: start
    s11 --> s2: start
    s8 --> s9: run
    s2 --> s1: [busy != 0 || a1 != 0]
    s2 --> s3
    s3 --> s1: [!tier2_ok]
    s3 --> s4
    s4 --> s1: [max(wealth / 100, 160) ＞ treasury * 22 / 100]
    s4 --> s5
    s5 --> s1: [!target_found]
    s5 --> s6
    s6 --> s1: [!target_resolved]
    s6 --> s7
    s7 --> s1: [members == 0]
    s7 --> s8
    s9 --> s10: [rec_type == 4]
    s9 --> s11
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Guild rank allows it? |  | choice | Only a guild member of sufficient rank can stir up the guild. The rank test is shared with the tier 2 building upgrade. |  |
| Cost within 22% of treasury? |  | choice | Stirring up a riot costs 1% of the actor's wealth, at least 160. The actor spends at most 22% of its treasury on it. |  |
| Target found? |  | choice | The actor looks for a building whose owner it dislikes as place for the riot. Ownership mode 6 of the building filter accepts only buildings that have an owner other than the actor. |  |
| Target record resolved? |  | choice | The id found by the favor search must belong to a live building record. |  |
| Any entity belongs to the target? |  | choice | A riot needs people: at least one entity must work in the building (workplace pointer +0x16c). |  |
| Selected (returns 0x37) | `0x37` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |
| Record type 4? |  | choice | The stored request must be the building target record (type 4) written by the pick callback. |  |
| Executed |  | normal | The run callback reported success, so ai_RunSelectedMethod applies the desire effects of the method. |  |
| Run failed (returns 0) |  | normal | The run callback returned 0, so no desire effects are applied this turn. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartZunftAufruhr.c:47` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartZunftAufruhr.c:47` |
| 2 | Selected (returns 0x37) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartZunftAufruhr.c:47` |
| 3 | Executed | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartZunftAufruhr.c:47` |
| 4 | Run failed (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`run_ret = 0` |  | `ai_StartZunftAufruhr.c:47` |
| 5 | Selected (returns 0x37) | run |  | Record type 4? | The decision loop executes the stored method for the entity. |  |  | `ai_RunZunftAufruhr.c:6` |
| 6 | Top-level call? | automatic | `busy != 0 \|\| a1 != 0` | Rejected (returns 0) | Only the top-level decision loop may start this method. A nested request from another method is refused. | returns `0` |  | `ai_StartZunftAufruhr.c:56` |
| 7 | Top-level call? | automatic |  | Guild rank allows it? | The call is top-level, so the actor checks its guild rank. |  |  | `ai_StartZunftAufruhr.c:56` |
| 8 | Guild rank allows it? | automatic | `!tier2_ok` | Rejected (returns 0) | The actor's guild rank is too low. | returns `0` | `amt_CanUpgradeBuildingTier2` | `ai_StartZunftAufruhr.c:62` |
| 9 | Guild rank allows it? | automatic |  | Cost within 22% of treasury? | The rank is sufficient. Next is the price. |  | `amt_CanUpgradeBuildingTier2` | `ai_StartZunftAufruhr.c:62` |
| 10 | Cost within 22% of treasury? | automatic | `max(wealth / 100, 160) > treasury * 22 / 100` | Rejected (returns 0) | The riot would cost more than the actor is willing to spend. | returns `0` | `gm_CalcPersonWealth` `gm_GetSeasonTreasury` | `ai_StartZunftAufruhr.c:66` |
| 11 | Cost within 22% of treasury? | automatic |  | Target found? | The actor can afford it and looks for a target. |  | `gm_CalcPersonWealth` `gm_GetSeasonTreasury` | `ai_StartZunftAufruhr.c:66` |
| 12 | Target found? | automatic | `!target_found` | Rejected (returns 0) | No suitable target exists among the entities the actor knows, so the plan is dropped. | returns `0` | `ai_FindEntityInFavorRange` `gm_RandomMod` | `ai_StartZunftAufruhr.c:72` |
| 13 | Target found? | automatic |  | Target record resolved? | A target id was found and is now resolved to its record. |  | `ai_FindEntityInFavorRange` `gm_RandomMod` | `ai_StartZunftAufruhr.c:72` |
| 14 | Target record resolved? | automatic | `!target_resolved` | Rejected (returns 0) | The target no longer exists. | returns `0` | `gm_ResolveEntityById` | `ai_StartZunftAufruhr.c:76` |
| 15 | Target record resolved? | automatic |  | Any entity belongs to the target? | The target exists. The actor checks that someone belongs to it. |  | `gm_ResolveEntityById` | `ai_StartZunftAufruhr.c:76` |
| 16 | Any entity belongs to the target? | automatic | `members == 0` | Rejected (returns 0) | Nobody belongs to the target, so a riot would hit no one. | returns `0` |  | `ai_StartZunftAufruhr.c:85` |
| 17 | Any entity belongs to the target? | automatic |  | Selected (returns 0x37) | The character will stir up a riot at the chosen building, where people work who can riot. out = {type 4, +4 target id, +0x10 cost}. | `cost = max(wealth / 100, 160)`<br>`ret = 0x37` |  | `ai_StartZunftAufruhr.c:88` |
| 18 | Record type 4? | automatic | `rec_type == 4` | Executed | Message {2, target id, cost}. | `run_ret = 0x37`<br>returns `0x37` | `gm_ExecZunftAufruhr` | `ai_RunZunftAufruhr.c:11` |
| 19 | Record type 4? | automatic |  | Run failed (returns 0) | The stored request is not a riot target, so nothing is done. | returns `0` |  | `ai_RunZunftAufruhr.c:17` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartZunftAufruhr() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |
| `run` | ai_RunZunftAufruhr() | ai_RunSelectedMethod calls the run callback with the entity and the two stored 0x18 byte argument records (entity+0x134, entity+0x14c). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `a1` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `tier2_ok` | input | bool | 1 |  | amt_CanUpgradeBuildingTier2(entity) == 1: the actor byte +0x169 is 0x1e..0x21, the matching guild building (kind 0x17..0x1a) exists, is not flagged (mask 1 at +0x5a) and has level 2 or more, the actor has no mask 0x8000000 at +0x1c8, and its value at +0x194 is at least 5. The results 0, -1 and -2 all reject. |
| `wealth` | input | int | 20000 |  | gm_CalcPersonWealth(entity). |
| `treasury` | input | int | 5000 |  | gm_GetSeasonTreasury(entity, active town). |
| `target_found` | input | bool | 1 |  | ai_FindEntityInFavorRange(kind 6, filter 0x807d4190/1, range 0..gm_RandomMod(0x20)+0x20) finds an entity. |
| `target_resolved` | input | bool | 1 |  | gm_ResolveEntityById returns a record. |
| `members` | input | int | 1 | 0.. | Number of entity slots whose +0x16c pointer equals the target. |
| `rec_type` | input | int | 4 |  | First byte of the stored argument record at run time. |
| `cost` | output | int | 0 |  | max(wealth * 0.01, 160), written to out+0x10. |
| `ret` | output | int | 0 |  | Return value of ai_StartZunftAufruhr. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |
| `run_ret` | output | int | 0 |  | Return value of ai_RunZunftAufruhr. Nonzero makes ai_RunSelectedMethod apply the desire effects. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartZunftAufruhr` | C source | RELOC | GOLDTL `0x0049fad0` | [`ai_StartZunftAufruhr.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartZunftAufruhr.c) |
| `ai_RunZunftAufruhr` | C source | RELOC | GOLDTL `0x0049fc30` | [`ai_RunZunftAufruhr.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunZunftAufruhr.c) |

## Notes

- ai_StartZunftAufruhr.c also contains ai_RunZunftPreismanipulation, modelled in ai-method-zunft-preismanipulation.
- The guards use integer arithmetic in place of the float products 0.01f and 0.22f.
