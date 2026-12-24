# AI method 0x3e Handle Grave (pick)

Generated from [`data/ai/ai-start-handle-grave.json`](../../data/ai/ai-start-handle-grave.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x3e: buy or upgrade a family grave. In its time slot the entity either upgrades its existing grave to a better free slot or, when old enough, buys a first grave on a random graveyard, each within 22% of the treasury.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-handle-grave)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 10 | 21 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x3e Handle Grave (pick)](../../svg/ai/ai-start-handle-grave.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Word +0x50 valid?" as s3
    state "Own time slot?" as s4
    state "Partner record allows it?" as s5
    state "Existing grave?" as s6
    state "Better free slot?" as s7
    state "Free slot and affordable?" as s8
    state "Selected (returns 0x3e)" as s9
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s9 --> s2: start
    s2 --> s1: [busy != 0 || a0 != 0]
    s2 --> s3
    s3 --> s1: [x50_7fff]
    s3 --> s4
    s4 --> s1: [!slot_match]
    s4 --> s5
    s5 --> s1: [partner_blocks]
    s5 --> s6
    s6 --> s7: [grave_grade ≥ 0]
    s6 --> s8: [graveyards != 0 && rnd8 + age ≥ 0x23]
    s6 --> s1
    s7 --> s1: [grave_grade ≥ 3]
    s7 --> s1: [better_grade ≤ grave_grade]
    s7 --> s1: [treasury * 22 / 100 ≤ price]
    s7 --> s9
    s8 --> s1: [!free_slot]
    s8 --> s1: [treasury * 22 / 100 ＜ price]
    s8 --> s9
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Word +0x50 valid? |  | choice | Word +0x50 with value 0x7fff marks an entity that takes no part in family matters (exact meaning not established). |  |
| Own time slot? |  | choice | Each entity thinks about graves only in the time slot given by its entity id. |  |
| Partner record allows it? |  | choice | For a person the partner record at +0x5c is checked: a kind 5 partner or a partner in an NPC state blocks the decision. |  |
| Existing grave? |  | choice | The graveyards (building category 0x1d) are searched for a grave that already belongs to the entity. |  |
| Better free slot? |  | choice | A family with a grave below the best grade looks for a free grave of a higher grade on the same graveyard. |  |
| Free slot and affordable? |  | choice | A family without a grave buys one on a random graveyard when a slot is free and affordable. |  |
| Selected (returns 0x3e) | `0x3e` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartHandleGrave.c:18` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartHandleGrave.c:18` |
| 2 | Selected (returns 0x3e) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartHandleGrave.c:18` |
| 3 | Top-level call? | automatic | `busy != 0 \|\| a0 != 0` | Rejected (returns 0) | Only the top-level decision loop may start this method. A nested request from another method is refused. | returns `0` |  | `ai_StartHandleGrave.c:30` |
| 4 | Top-level call? | automatic |  | Word +0x50 valid? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartHandleGrave.c:30` |
| 5 | Word +0x50 valid? | automatic | `x50_7fff` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartHandleGrave.c:36` |
| 6 | Word +0x50 valid? | automatic |  | Own time slot? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartHandleGrave.c:36` |
| 7 | Own time slot? | automatic | `!slot_match` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartHandleGrave.c:39` |
| 8 | Own time slot? | automatic |  | Partner record allows it? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartHandleGrave.c:39` |
| 9 | Partner record allows it? | automatic | `partner_blocks` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_LookupEntityRecordById` `gm_IsNpcEntityState` | `ai_StartHandleGrave.c:48` |
| 10 | Partner record allows it? | automatic |  | Existing grave? | Scans the building table for graveyards and stops at the first one that holds a grave slot of the entity (gv_MatchEntityGraveyardSlot). |  | `gv_FindSlotEntryFiltered` | `ai_StartHandleGrave.c:62` |
| 11 | Existing grave? | automatic | `grave_grade >= 0` | Better free slot? | The family already owns a grave and considers a better one. |  |  | `ai_StartHandleGrave.c:78` |
| 12 | Existing grave? | automatic | `graveyards != 0 && rnd8 + age >= 0x23` | Free slot and affordable? | The family has no grave and the actor is old enough (age plus a random 0..7 reaches 35) to think about one. |  | `gm_RandomMod` | `ai_StartHandleGrave.c:108` |
| 13 | Existing grave? | automatic |  | Rejected (returns 0) | No grave, and no graveyard or the actor is still too young. | returns `0` |  | `ai_StartHandleGrave.c:125` |
| 14 | Better free slot? | automatic | `grave_grade >= 3` | Rejected (returns 0) | The grave already has the best grade. | returns `0` |  | `ai_StartHandleGrave.c:80` |
| 15 | Better free slot? | automatic | `better_grade <= grave_grade` | Rejected (returns 0) | No free grave of a higher grade exists there. | returns `0` | `gv_FindSlotEntryFiltered` | `ai_StartHandleGrave.c:93` |
| 16 | Better free slot? | automatic | `treasury * 22 / 100 <= price` | Rejected (returns 0) | The upgrade costs more than 22% of the treasury allows. | returns `0` | `gv_CalcGraveUpgradePrice` `gm_GetSeasonTreasury` | `ai_StartHandleGrave.c:97` |
| 17 | Better free slot? | automatic |  | Selected (returns 0x3e) | The upgrade is affordable and is requested. | `op = 5`<br>`ret = 0x3e`<br>returns `0x3e` | `gm_GetEntitySlotIndex` | `ai_StartHandleGrave.c:99` |
| 18 | Free slot and affordable? | automatic | `!free_slot` | Rejected (returns 0) | The graveyard has no free grave. | returns `0` | `gm_RandomMod` `gv_FindSlotEntryFiltered` | `ai_StartHandleGrave.c:111` |
| 19 | Free slot and affordable? | automatic | `treasury * 22 / 100 < price` | Rejected (returns 0) | The grave costs more than 22% of the treasury. | returns `0` | `gv_CalcGravePrice` `gm_GetSeasonTreasury` | `ai_StartHandleGrave.c:116` |
| 20 | Free slot and affordable? | automatic |  | Selected (returns 0x3e) | The grave is affordable and is requested. | `op = 4`<br>`ret = 0x3e`<br>returns `0x3e` |  | `ai_StartHandleGrave.c:118` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartHandleGrave() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `a0` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `x50_7fff` | input | bool | 0 |  | Entity word +0x50 == 0x7fff. |
| `slot_match` | input | bool | 1 |  | game hour % 6 == entity id % 6 and game time % 3 == entity id % 3. |
| `partner_blocks` | input | bool | 0 |  | Entity is not kind 5 and the record at +0x5c is kind 5, or has byte +9 == 0 and gm_IsNpcEntityState != 0. |
| `graveyards` | input | int | 1 | 0.. | Number of category 0x1d buildings without flag 1 at +0x5a seen before the scan stops (at most 8 kept). |
| `grave_grade` | input | int | -1 | -1..3 | Grade of the entity's existing grave slot, -1 when it has none. |
| `better_grade` | input | int | 3 | 0..3 | Highest grade above the current one (3 downwards) with a free slot on that graveyard, 0 when none. |
| `age` | input | int | 40 |  | Entity word +0xa. |
| `rnd8` | input | int | 0 | 0..7 | gm_RandomMod(8). |
| `free_slot` | input | bool | 1 |  | The random graveyard has a free grave slot. |
| `price` | input | int | 1000 |  | gv_CalcGraveUpgradePrice or gv_CalcGravePrice result. |
| `treasury` | input | int | 20000 |  | gm_GetSeasonTreasury(entity, active town). |
| `op` | output | int | 0 | 4 = buy grave, 5 = upgrade grave | Value written to out1[4]. |
| `ret` | output | int | 0 |  | Return value of ai_StartHandleGrave. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartHandleGrave` | C source | RELOC | GOLDTL `0x0048fe70` | [`ai_StartHandleGrave.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartHandleGrave.c) |

## Notes

- ai_StartHandleGrave: GOLD 0x004908c0, GOLDDE 0x004908d0, GOLDTL 0x0048fe70 and GOLDDETL 0x0047ed40.
- The upgrade path tolerates a price equal to the budget less than the buy path does: <= at line 95, < at line 114.
