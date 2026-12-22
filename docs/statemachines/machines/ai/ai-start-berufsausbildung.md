# AI method 0x3a Berufsausbildung (pick)

Generated from [`data/ai/ai-start-berufsausbildung.json`](../../data/ai/ai-start-berufsausbildung.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x3a: give a child a vocational training (Berufsausbildung). It picks the oldest eligible child, checks the treasury against six times the fee and chooses the profession.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-berufsausbildung)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x3a Berufsausbildung (pick)](../../svg/ai/ai-start-berufsausbildung.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Partner record allows it?" as s3
    state "Eligible child?" as s4
    state "Treasury ≥ 6 * fee?" as s5
    state "Choose profession" as s6
    state "Selected (returns 0x3a)" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s7 --> s2: start
    s2 --> s1: [pending != 0 || busy != 0]
    s2 --> s3
    s3 --> s1: [spouse_blocks]
    s3 --> s4
    s4 --> s1: [!child_found]
    s4 --> s5
    s5 --> s1: [treasury ＜ fee * 6]
    s5 --> s6
    s6 --> s7: [kind5]
    s6 --> s7: [own_prof != 0]
    s6 --> s7
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Partner record allows it? |  | choice | For a person the partner record at +0x5c is checked: certain partner states (kinds 5, 6, 7, or an NPC state) block family decisions. |  |
| Eligible child? |  | choice | The oldest living child that is old enough, has no profession yet and is not already in training is chosen. |  |
| Treasury >= 6 * fee? |  | choice | The training fee is 1.5% of the actor's wealth. The actor wants six times that in its treasury. |  |
| Choose profession |  | choice | The profession follows the parent: a dynasty picks a profession slot it does not hold yet, a person passes on its own profession, otherwise it is random. |  |
| Selected (returns 0x3a) | `0x3a` | normal | out1 = {type 7, child entity id}, out2 = {type 0x17, stat id, +0x10 fee}. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBerufsausbildung.c:19` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBerufsausbildung.c:19` |
| 2 | Selected (returns 0x3a) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartBerufsausbildung.c:19` |
| 3 | Top-level call? | automatic | `pending != 0 \|\| busy != 0` | Rejected (returns 0) | Only the top-level decision loop may start this method. A nested request from another method is refused. | returns `0` |  | `ai_StartBerufsausbildung.c:30` |
| 4 | Top-level call? | automatic |  | Partner record allows it? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartBerufsausbildung.c:30` |
| 5 | Partner record allows it? | automatic | `spouse_blocks` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_LookupEntityRecordById` `gm_IsNpcEntityState` | `ai_StartBerufsausbildung.c:39` |
| 6 | Partner record allows it? | automatic |  | Eligible child? | This test is passed and the evaluation moves on to the next question. |  | `gm_LookupEntityRecordById` `gm_IsNpcEntityState` | `ai_StartBerufsausbildung.c:39` |
| 7 | Eligible child? | automatic | `!child_found` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_LookupEntityRecordById` `he_StartHandlungSearch` | `ai_StartBerufsausbildung.c:68` |
| 8 | Eligible child? | automatic |  | Treasury >= 6 * fee? | This test is passed and the evaluation moves on to the next question. |  | `gm_LookupEntityRecordById` `he_StartHandlungSearch` | `ai_StartBerufsausbildung.c:68` |
| 9 | Treasury >= 6 * fee? | automatic | `treasury < fee * 6` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_CalcPersonWealth` `gm_GetSeasonTreasury` | `ai_StartBerufsausbildung.c:72` |
| 10 | Treasury >= 6 * fee? | automatic |  | Choose profession | This test is passed and the evaluation moves on to the next question. |  | `gm_RandomMod` `gm_CalcPersonWealth` `gm_GetSeasonTreasury` | `ai_StartBerufsausbildung.c:75` |
| 11 | Choose profession | automatic | `kind5` | Selected (returns 0x3a) | Probes 16 slots at table entry +0x74 from a random start for a nonzero index with a zero byte; keeps the random 1..15 value when none is found. | `prof_source = 2`<br>`ret = 0x3a`<br>returns `0x3a` | `gm_GetEntityTableEntry` `gm_RandomMod` `gm_GetRangeStatId` | `ai_StartBerufsausbildung.c:77` |
| 12 | Choose profession | automatic | `own_prof != 0` | Selected (returns 0x3a) | The parent has a profession and the child is trained in the same field. | `prof_source = 3`<br>`ret = 0x3a`<br>returns `0x3a` | `gm_MapEntityStatRange` `gm_GetRangeStatId` | `ai_StartBerufsausbildung.c:89` |
| 13 | Choose profession | automatic |  | Selected (returns 0x3a) | The parent has no profession, so a random one is chosen. | `prof_source = 1`<br>`ret = 0x3a`<br>returns `0x3a` | `gm_GetRangeStatId` | `ai_StartBerufsausbildung.c:92` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartBerufsausbildung() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `pending` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `busy` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `kind5` | input | bool | 0 |  | Entity byte +2 == 5. |
| `spouse_blocks` | input | bool | 0 |  | Entity is not kind 5 and the record at +0x5c is kind 5, 6 or 7, or has byte +9 == 0 and gm_IsNpcEntityState != 0. |
| `child_found` | input | bool | 1 |  | One of the five children at +0x68 is alive, has age + 4 >= float +0x20, has no profession (+0x164 == 0) and no active action 0x5e. |
| `fee` | input | int | 300 |  | wealth * 0.015 (flt_0_015). |
| `treasury` | input | int | 5000 |  | gm_GetSeasonTreasury(entity, active town). |
| `own_prof` | input | int | 0 |  | Entity byte +0x164 (own profession). Nonzero maps the child to the same range. |
| `prof_source` | output | int | 0 | 1 = random 1..15, 2 = free slot of the kind 5 table entry, 3 = parent profession range | How the profession index was chosen. |
| `ret` | output | int | 0 |  | Return value of ai_StartBerufsausbildung. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartBerufsausbildung` | C source | RELOC | GOLDTL `0x004a0bb0` | [`ai_StartBerufsausbildung.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartBerufsausbildung.c) |
