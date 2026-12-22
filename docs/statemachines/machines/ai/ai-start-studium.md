# AI method 0x3b Studium (pick)

Generated from [`data/ai/ai-start-studium.json`](../../data/ai/ai-start-studium.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x3b: send a child to university (Studium). It picks the living child with a profession and the highest profession type, rates three study offers and needs ten times the tuition in the treasury.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-studium)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x3b Studium (pick)](../../svg/ai/ai-start-studium.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Partner record allows it?" as s3
    state "Student found?" as s4
    state "Rate the three offers" as s5
    state "Treasury ≥ 10 * tuition?" as s6
    state "Selected (returns 0x3b)" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s7 --> s2: start
    s2 --> s1: [selection_mode != 0 || parent_method != 0]
    s2 --> s3
    s3 --> s1: [partner_blocks]
    s3 --> s4
    s4 --> s1: [!student_found]
    s4 --> s5
    s5 --> s6: [rnd2 != 0]
    s5 --> s6
    s6 --> s1: [treasury ＜ tuition * 10]
    s6 --> s7
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Entry test: the method only starts from the right caller. A request code or parent method id that this callback does not serve is refused. |  |
| Partner record allows it? |  | choice | For a person the partner record at +0x5c is checked: certain partner states block family decisions. |  |
| Student found? |  | choice | Among the children the one with a profession and the highest profession type is sent to study. |  |
| Rate the three offers |  | choice | Ratio per offer: student stat / max(profession stat, 1) for the stat and the goal stat, summed. |  |
| Treasury >= 10 * tuition? |  | choice | The family wants ten times the tuition in its treasury. |  |
| Selected (returns 0x3b) | `0x3b` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartStudium.c:42` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartStudium.c:42` |
| 2 | Selected (returns 0x3b) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartStudium.c:42` |
| 3 | Top-level call? | automatic | `selection_mode != 0 \|\| parent_method != 0` | Rejected (returns 0) | Only the top-level decision loop may start this method. A nested request from another method is refused. | returns `0` |  | `ai_StartStudium.c:59` |
| 4 | Top-level call? | automatic |  | Partner record allows it? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartStudium.c:59` |
| 5 | Partner record allows it? | automatic | `partner_blocks` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_LookupEntityRecordById` `gm_IsNpcEntityState` | `ai_StartStudium.c:68` |
| 6 | Partner record allows it? | automatic |  | Student found? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartStudium.c:68` |
| 7 | Student found? | automatic | `!student_found` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_LookupEntityRecordById` | `ai_StartStudium.c:85` |
| 8 | Student found? | automatic |  | Rate the three offers | This test is passed and the evaluation moves on to the next question. |  | `gm_CalcStudiumOffers` `gm_GetStatRecord` `gm_RandomMod` | `ai_StartStudium.c:88` |
| 9 | Rate the three offers | automatic | `rnd2 != 0` | Treasury >= 10 * tuition? | The coin flip selects the course that builds on the student's strongest stats. | `pick_rule = 1` |  | `ai_StartStudium.c:99` |
| 10 | Rate the three offers | automatic |  | Treasury >= 10 * tuition? | This test is passed and the evaluation moves on to the next question. | `pick_rule = 2` |  | `ai_StartStudium.c:105` |
| 11 | Treasury >= 10 * tuition? | automatic | `treasury < tuition * 10` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_GetSeasonTreasury` | `ai_StartStudium.c:112` |
| 12 | Treasury >= 10 * tuition? | automatic |  | Selected (returns 0x3b) | The family will send the child to university. request = {type 7, student id, tuition}, details = {type 0xe, stat id, goal stat id}. | `ret = 0x3b`<br>returns `0x3b` |  | `ai_StartStudium.c:116` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartStudium() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `selection_mode` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `parent_method` | input | int | 0 |  | First argument. Must be 0. |
| `partner_blocks` | input | bool | 0 |  | Actor is not kind 5 and the record at +0x5c is in state 5, 6 or 7, or has gender byte 0 and gm_IsNpcEntityState != 0. |
| `student_found` | input | bool | 1 |  | A child at +0x68 is alive, has an occupation code and lacks flag 0x10000 at +0x1c8. |
| `rnd2` | input | int | 0 | 0..1 | gm_RandomMod(2): nonzero picks the offer with the highest ratio, zero the lowest. |
| `tuition` | input | int | 500 |  | Tuition cost of the chosen offer. |
| `treasury` | input | int | 10000 |  | gm_GetSeasonTreasury(actor, active town). |
| `pick_rule` | output | int | 0 |  | 1 = highest stat ratio, 2 = lowest stat ratio. |
| `ret` | output | int | 0 |  | Return value of ai_StartStudium. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartStudium` | C source | RELOC | GOLDTL `0x004a0e20` | [`ai_StartStudium.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartStudium.c) |

## Notes

- The C file annotates only GOLDDETL; functions.tsv lists GOLD 0x004a13e0 and GOLDTL 0x004a0e20 with status RELOC.
