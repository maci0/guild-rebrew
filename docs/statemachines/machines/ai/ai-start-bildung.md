# AI method 4 Bildung (pick)

Generated from [`data/ai/ai-start-bildung.json`](../../data/ai/ai-start-bildung.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 4: education (Bildung), training one of the five talents stored at actor+0x80..0x84. It picks a random talent the actor can afford from its action points, makes sure the home holds the training item, and otherwise orders the item. An actor without a home first asks for one.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-bildung)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 18 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 4 Bildung (pick)](../../svg/ai/ai-start-bildung.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Has a home to learn in?" as s3
    state "Named talent trainable?" as s4
    state "Any talent affordable?" as s5
    state "Can the talent be trained at home?" as s6
    state "Delegate to sub-method" as s7
    state "Selected (returns 4 or sub-method id)" as s8
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s8 --> s2: start
    s2 --> s1: [phase != 0]
    s2 --> s3
    s3 --> s7: [!has_home && !kind3]
    s3 --> s1: [training]
    s3 --> s4: [req_type == 0xe]
    s3 --> s5
    s4 --> s8: [req_cost_ok && !req_maxed]
    s4 --> s1
    s5 --> s1: [affordable == 0]
    s5 --> s6
    s6 --> s1: [kind3 && pick ≥ 2 && !flag_ok]
    s6 --> s7: [!kind3 && pick ≥ 2 && !item_present]
    s6 --> s8
    s7 --> s8: [sub_ret != 0]
    s7 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Education is only evaluated with request code 0. |  |
| Has a home to learn in? |  | choice | Training happens in the residence. Entity kind 3 (the meaning of kind 3 is not established; such entities have no residence and use flag bits at +0x1e8 instead) are exempt. |  |
| Named talent trainable? |  | choice | Training a talent costs 1, 2, 4, 6, 9 or 12 points for talent values below 42, 84, 126, 168, 210 and from 210 up. A privilege (ids 0x3a, 0x1a, 0x17, 0x18, 0x19 for talents 0..4) makes it one point cheaper. A talent at 252 is at its maximum. |  |
| Any talent affordable? |  | choice | Training a talent costs 1, 2, 4, 6, 9 or 12 points for talent values below 42, 84, 126, 168, 210 and from 210 up. A privilege (ids 0x3a, 0x1a, 0x17, 0x18, 0x19 for talents 0..4) makes it one point cheaper. A talent at 252 is at its maximum. |  |
| Can the talent be trained at home? |  | choice | Talents 2, 3 and 4 need a training item in the home: object 0x14, 0x17 and 0x15. Entities of kind 3 have no home and need a flag bit at +0x1e8 for these talents. |  |
| Delegate to sub-method |  | choice | The request is offered to the method table. The answer of the method that takes it becomes the answer of this callback. |  |
| Selected (returns 4 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x00495a80` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x00495a80` |
| 2 | Selected (returns 4 or sub-method id) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x00495a80` |
| 3 | Top-level call? | automatic | `phase != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `0x00495ac8` |
| 4 | Top-level call? | automatic |  | Has a home to learn in? | This test is passed and the evaluation moves on to the next question. |  |  | `0x00495ad7` |
| 5 | Has a home to learn in? | automatic | `!has_home && !kind3` | Delegate to sub-method | Without a home the actor sends an empty request with code 1 under parent id 4 (f 0.66), which lets a housing method answer. | `request_code = 1` |  | `0x00495b22` |
| 6 | Has a home to learn in? | automatic | `training` | Rejected (returns 0) | The actor is already in training (action 0x60). | returns `0` | `he_StartHandlungSearch` | `0x00495b3e` |
| 7 | Has a home to learn in? | automatic | `req_type == 0xe` | Named talent trainable? | The incoming record already names a talent, so only that talent is priced. |  | `gm_CheckPrivilege` `he_StartHandlungSearch` | `0x00495b57` |
| 8 | Has a home to learn in? | automatic |  | Any talent affordable? | All five talents are priced against the action points. |  | `gm_GetCitySkillAverage` `gm_CheckPrivilege` `he_StartHandlungSearch` | `0x00495c68` |
| 9 | Named talent trainable? | automatic | `req_cost_ok && !req_maxed` | Selected (returns 4 or sub-method id) | The cost is written to the request (+0x10) and the method is accepted. | `ret = 4`<br>returns `4` |  | `0x00495c4e` |
| 10 | Named talent trainable? | automatic |  | Rejected (returns 0) | The talent is at its maximum or fails the cost test. In the native this test passes when the cost is at least the action points, the opposite of the test in the main loop; the reason is not established. | returns `0` |  | `0x00495c17` |
| 11 | Any talent affordable? | automatic | `affordable == 0` | Rejected (returns 0) | The actor has too few action points for every talent, or all are at the maximum. | returns `0` |  | `0x00495de3` |
| 12 | Any talent affordable? | automatic |  | Can the talent be trained at home? | A random affordable talent is chosen, starting from a random index. |  | `gm_RandomMod` | `0x00495df2` |
| 13 | Can the talent be trained at home? | automatic | `kind3 && pick >= 2 && !flag_ok` | Rejected (returns 0) | A kind 3 entity lacks the flag for this talent. The meaning of the bits at +0x1e8 is not established. | returns `0` |  | `0x00495e35` |
| 14 | Can the talent be trained at home? | automatic | `!kind3 && pick >= 2 && !item_present` | Delegate to sub-method | The training item is missing. The actor asks the method table to put it into the home: {type 2, item id, 1, f 0.44} and {type 4, home building id, 1}. | `request_code = 1` | `gm_QueryEntities` | `0x00495ecd` |
| 15 | Can the talent be trained at home? | automatic |  | Selected (returns 4 or sub-method id) | The character will train the chosen talent at home. out1 = {type 0xe, talent index, cost in points at +0x10}. | `ret = 4`<br>returns `4` | `gm_QueryEntities` | `0x00495f52` |
| 16 | Delegate to sub-method | automatic | `sub_ret != 0` | Selected (returns 4 or sub-method id) | A method takes the request. Both request records are copied out and its id is returned. | `ret = sub_ret` | `ai_SelectBestMethod` | `0x00495f21` |
| 17 | Delegate to sub-method | automatic |  | Rejected (returns 0) | No method takes the request. | returns `0` | `ai_SelectBestMethod` | `0x00495f21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartBildung() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `phase` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `has_home` | input | bool | 1 |  | The home building pointer at actor+0x170 is set. |
| `kind3` | input | bool | 0 |  | Entity kind byte (+2) is 3. |
| `training` | input | bool | 0 |  | An action 0x60 (training in progress) of the actor exists. |
| `pick` | input | int | 0 | 0..4 | Index of the talent chosen for training (0..4). |
| `flag_ok` | input | bool | 1 |  | For kind 3 entities: the bit of actor+0x1e8 for the chosen talent is set (2 for talent 2, 8 for talent 3, 4 for talent 4). Talents 0 and 1 need no bit. |
| `item_present` | input | bool | 1 |  | gm_QueryEntities finds the training item for the chosen talent in the home inventory (home+0x5d). |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod. |
| `request_code` | output | int | 0 | 0 = none, 1 = put an item or a home in place (code 1) | Request passed to ai_SelectBestMethod. |
| `req_type` | input | int | 0 | 0..15 | Type byte of the incoming first record. 0xe means a training request for a named talent. |
| `req_cost_ok` | input | bool | 1 |  | For a preset request: the cost of the named talent is not below the action points at +0x194. |
| `req_maxed` | input | bool | 0 |  | For a preset request: the named talent is at 252. |
| `affordable` | input | int | 3 | 0..5 | Number of talents whose cost fits the action points at +0x194 and that are below 252. |
| `ret` | output | int | 0 |  | Return value of ai_StartBildung. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartBildung` | native disassembly | NEAR_MATCHING | GOLDTL `0x00495a80` | [`ai_StartBildung.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartBildung.c) |

## Notes

- Status is SIZE_MISMATCH in GOLDTL and GOLDDETL. Transitions were read from the GOLDTL decompile at 0x00495a80; ai_StartBildung.c agrees with it.
- The point pool is the actor's action points at +0x194.
- The loop also computes talent / city average ratios (gm_GetCitySkillAverage, 0xfc when the average is 0). They are not used for the choice.
