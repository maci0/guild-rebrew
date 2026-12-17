# AI method 5 Bildung (Beruf) (pick)

Generated from [`data/ai/ai-start-bildung-beruf.json`](../../data/ai/ai-start-bildung-beruf.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 5: education for the profession (Beruf). It trains one of the two talents the actor's profession weighs highest. Without a profession, or when neither talent can be trained, it passes a request to the method table. An actor without a home first asks for one.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-bildung-beruf)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 18 |  |

![AI method 5 Bildung (Beruf) (pick)](../../svg/ai/ai-start-bildung-beruf.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Profession and home present?" as s3
    state "Which key talent can be trained?" as s4
    state "Can the talent be trained at home?" as s5
    state "Delegate to sub-method" as s6
    state "Selected (returns 5 or sub-method id)" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s7 --> s2: start
    s2 --> s1: [phase != 0]
    s2 --> s3
    s3 --> s6: [!has_job]
    s3 --> s6: [!has_home && !kind3]
    s3 --> s1: [training]
    s3 --> s4
    s4 --> s6: [!best_ok && !second_ok]
    s4 --> s5: [best_ok && second_ok && coin == 0]
    s4 --> s5: [best_ok]
    s4 --> s5
    s5 --> s1: [kind3 && pick ≥ 2 && !flag_ok]
    s5 --> s6: [!kind3 && pick ≥ 2 && !item_present]
    s5 --> s7
    s6 --> s7: [sub_ret != 0]
    s6 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Professional education is only evaluated with request code 0. |  |
| Profession and home present? |  | choice | The profession's talent weights (gm_GetStatRecord) decide what to train, and training happens at home. |  |
| Which key talent can be trained? |  | choice | Training a talent costs 1, 2, 4, 6, 9 or 12 points for talent values below 42, 84, 126, 168, 210 and from 210 up. A privilege (ids 0x3a, 0x1a, 0x17, 0x18, 0x19 for talents 0..4) makes it one point cheaper. A talent at 252 is at its maximum. |  |
| Can the talent be trained at home? |  | choice | Talents 2, 3 and 4 need a training item in the home: object 0x14, 0x17 and 0x15. Entities of kind 3 have no home and need a flag bit at +0x1e8 for these talents. |  |
| Delegate to sub-method |  | choice | The request is offered to the method table. The answer of the method that takes it becomes the answer of this callback. |  |
| Selected (returns 5 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x00495fe0` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x00495fe0` |
| 2 | Selected (returns 5 or sub-method id) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x00495fe0` |
| 3 | Top-level call? | automatic | `phase != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `0x00495fe0` |
| 4 | Top-level call? | automatic |  | Profession and home present? | This test is passed and the evaluation moves on to the next question. |  |  | `0x00495fe0` |
| 5 | Profession and home present? | automatic | `!has_job` | Delegate to sub-method | An actor without a profession sends {type 0xe} with code 0 under parent id 5. Which method answers this request was not established. | `request_code = 2` |  | `0x00495fe0` |
| 6 | Profession and home present? | automatic | `!has_home && !kind3` | Delegate to sub-method | Without a home the actor sends an empty request with code 1 under parent id 4 (f 0.66), which lets a housing method answer. | `request_code = 1` | `gm_GetStatRecord` | `0x00495fe0` |
| 7 | Profession and home present? | automatic | `training` | Rejected (returns 0) | The actor is already in training (action 0x60). | returns `0` | `he_StartHandlungSearch` | `0x00495fe0` |
| 8 | Profession and home present? | automatic |  | Which key talent can be trained? | The two talents with the highest weight in the profession record are found and all talents are priced. |  | `gm_RandomMod` `gm_GetCitySkillAverage` `gm_CheckPrivilege` | `0x00495fe0` |
| 9 | Which key talent can be trained? | automatic | `!best_ok && !second_ok` | Delegate to sub-method | Neither key talent can be trained. The actor sends {type 0xf} with code 0 under parent id 5. Which method answers this request was not established. | `request_code = 2` |  | `0x00495fe0` |
| 10 | Which key talent can be trained? | automatic | `best_ok && second_ok && coin == 0` | Can the talent be trained at home? | Both qualify and the coin picks the second talent. | `talent = 2` | `gm_RandomMod` | `0x00495fe0` |
| 11 | Which key talent can be trained? | automatic | `best_ok` | Can the talent be trained at home? | The most important talent is trained. | `talent = 1` |  | `0x00495fe0` |
| 12 | Which key talent can be trained? | automatic |  | Can the talent be trained at home? | Only the second talent qualifies. | `talent = 2` |  | `0x00495fe0` |
| 13 | Can the talent be trained at home? | automatic | `kind3 && pick >= 2 && !flag_ok` | Rejected (returns 0) | A kind 3 entity lacks the flag for this talent. The meaning of the bits at +0x1e8 is not established. | returns `0` |  | `0x00495fe0` |
| 14 | Can the talent be trained at home? | automatic | `!kind3 && pick >= 2 && !item_present` | Delegate to sub-method | The training item is missing. The actor asks the method table to put it into the home: {type 2, item id, 1, f 0.44} and {type 4, home building id, 1}. | `request_code = 1` | `gm_QueryEntities` | `0x00495fe0` |
| 15 | Can the talent be trained at home? | automatic |  | Selected (returns 5 or sub-method id) | The character will train the talent its profession needs. out1 = {type 0xe, talent index, cost in points at +0x10}. | `ret = 5`<br>returns `5` |  | `0x00495fe0` |
| 16 | Delegate to sub-method | automatic | `sub_ret != 0` | Selected (returns 5 or sub-method id) | A method takes the request. Both request records are copied out and its id is returned. | `ret = sub_ret` | `ai_SelectBestMethod` | `0x00495fe0` |
| 17 | Delegate to sub-method | automatic |  | Rejected (returns 0) | No method takes the request. | returns `0` |  | `0x00495fe0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartBildungBeruf() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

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
| `request_code` | output | int | 0 | 0 = none, 1 = put an item or a home in place (code 1), 2 = profession request (code 0) | Request passed to ai_SelectBestMethod. |
| `has_job` | input | bool | 1 |  | The profession byte at actor+0x164 is not 0. |
| `best_ok` | input | bool | 1 |  | The profession's most important talent is affordable and below 252. |
| `second_ok` | input | bool | 1 |  | The profession's second most important talent is affordable and below 252. |
| `coin` | input | int | 0 | 0..1 | gm_RandomMod(2), used when both talents qualify. |
| `talent` | output | int | 0 | 0 = none, 1 = most important, 2 = second | Which key talent was chosen. |
| `ret` | output | int | 0 |  | Return value of ai_StartBildungBeruf. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartBildungBeruf` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00495fe0` | [`ai_StartBildungBeruf.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartBildungBeruf.c) |

## Findings

Native code differs from the recovered C source here.

- ai_StartBildungBeruf.c:195 tests the eligibility of the second talent where the native (0x00495fe0, selection after the pricing loop) tests the first. The machine follows the native: the second talent is used when the first is not eligible.

## Notes

- Status is SIZE_MISMATCH in GOLDTL and GOLDDETL. Transitions were read from the GOLDTL decompile at 0x00495fe0.
- The missing-item request of this callback uses parent id 5; the missing-home request uses parent id 4.
- The point pool is the actor's action points at +0x194.
- The initial best and second indices are random (gm_RandomMod(5) twice), which matters only when the profession record has fewer than two nonzero weights.
