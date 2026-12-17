# AI method 0x46 Theater (pick)

Generated from [`data/ai/ai-start-theater.json`](../../data/ai/ai-start-theater.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x46: stage a play (Theater). It needs an owned category 0x1f building with object 0x27f and no active action 0xa0, caps the play size by building level and the actor's action points (+0x194), and rolls the size.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-theater)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x46 Theater (pick)](../../svg/ai/ai-start-theater.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Preconditions" as s2
    state "Free theater building?" as s3
    state "Cap by action points" as s4
    state "Roll size" as s5
    state "Selected (returns 0x46)" as s6
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s6 --> s2: start
    s2 --> s1: [(a1 != 0x46 && a1 != 0) || a3 != 0 || stat_leve…]
    s2 --> s3
    s3 --> s1: [best == 0]
    s3 --> s4
    s4 --> s5: [x194 ≥ 4]
    s4 --> s5: [x194 ≥ 3]
    s4 --> s5
    s5 --> s6
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Preconditions |  | choice | A play needs skill 0xe, at least 2 action points (+0x194), a top-level or own call, and is not for entity kind 3 (the meaning of kind 3 is not established; such entities have no residence and use flag bits at +0x1e8 instead). |  |
| Free theater building? |  | choice | The play is staged in an own category 0x1f building with object 0x27f where no play (action 0xa0) is running. A level 2 building allows a bigger play. |  |
| Cap by action points |  | choice | The actor's points limit how big the play may be. |  |
| Roll size |  | choice | The size of the play is rolled below the cap and mapped to a tier. |  |
| Selected (returns 0x46) | `0x46` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Preconditions | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartTheater.c:21` |
| 1 | Rejected (returns 0) | start |  | Preconditions | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartTheater.c:21` |
| 2 | Selected (returns 0x46) | start |  | Preconditions | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartTheater.c:21` |
| 3 | Preconditions | automatic | `(a1 != 0x46 && a1 != 0) \|\| a3 != 0 \|\| stat_level == 0 \|\| kind3 \|\| x194 < 2` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_CheckStatLevel` | `ai_StartTheater.c:34` |
| 4 | Preconditions | automatic |  | Free theater building? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartTheater.c:34` |
| 5 | Free theater building? | automatic | `best == 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_QueryEntities` `he_HasActiveAction0xa0` | `ai_StartTheater.c:66` |
| 6 | Free theater building? | automatic |  | Cap by action points | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartTheater.c:69` |
| 7 | Cap by action points | automatic | `x194 >= 4` | Roll size | With 4 or more points the building alone limits the size. | `cap = min(best, 10)` |  | `ai_StartTheater.c:70` |
| 8 | Cap by action points | automatic | `x194 >= 3` | Roll size | With 3 points the size is capped at 7. | `cap = min(best, 7)` |  | `ai_StartTheater.c:75` |
| 9 | Cap by action points | automatic |  | Roll size | With 2 points the size is capped at 4. | `cap = min(best, 4)` |  | `ai_StartTheater.c:79` |
| 10 | Roll size | automatic |  | Selected (returns 0x46) | The character will stage a play of the rolled size. action = {type 7, +4 building id, +0xc size, +0x10 tier}. | `size = rnd % cap`<br>`tier = size < 4 ? 2 : (size >= 7 ? 4 : 3)`<br>`ret = 0x46`<br>returns `0x46` | `gm_RandomMod` | `ai_StartTheater.c:82` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartTheater() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `a1` | input | int | 0 |  | First argument (parent method id). Must be 0 or 0x46. |
| `a3` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `stat_level` | input | int | 1 |  | gm_CheckStatLevel(entity, 0xe). |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `x194` | input | int | 4 |  | Action points of the actor (field +0x194). |
| `best` | input | int | 7 | 0 = none, 4 = 4, 7 = 7 | Best building value: 7 for prototype level 2, 4 otherwise, 0 when no building qualifies. |
| `rnd` | input | int | 5 | 0..9 | gm_RandomMod(cap). |
| `cap` | internal | int | 0 |  | best limited by the action points: 10 for 4 or more, 7 for 3, 4 below. |
| `size` | output | int | 0 |  | Value written to action+0xc. |
| `tier` | output | int | 0 |  | Value written to action+0x10: 2 for size < 4, 3 for 4..6, 4 for >= 7. |
| `ret` | output | int | 0 |  | Return value of ai_StartTheater. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartTheater` | C source | RELOC | GOLDTL `0x004abbe0` | [`ai_StartTheater.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartTheater.c) |

## Notes

- best is 4 or 7, so the cap of 10 at line 70 never applies and tier 4 (size >= 7) cannot occur.
