# AI method 0x22 UseObject (Sicherheit) (pick)

Generated from [`data/ai/ai-start-use-object-sicherheit.json`](../../data/ai/ai-start-use-object-sicherheit.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x22: use an object that gives safety (Sicherheit). Ten objects are candidates. A missing one is bought through a sub-method. An owned one is used directly, or through a sub-method for the first four slots.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-use-object-sicherheit)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 8 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x22 UseObject (Sicherheit) (pick)](../../svg/ai/ai-start-use-object-sicherheit.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Inventory usable?" as s3
    state "Owns a safety object?" as s4
    state "How is the object used?" as s5
    state "Delegate to sub-method" as s6
    state "Selected (returns 0x22 or sub-method id)" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s7 --> s2: start
    s2 --> s1: [busy != 0 || kind != 0]
    s2 --> s3
    s3 --> s1: [(cnt_total == 6 && cnt_free == 0) || cnt_blocke…]
    s3 --> s4
    s4 --> s6: [cnt_total ＜ 6 && cnt_free == 0]
    s4 --> s5: [cnt_free != 0]
    s4 --> s1
    s5 --> s6: [idx == 0]
    s5 --> s6: [idx ＜ 4]
    s5 --> s7
    s6 --> s7: [sub_ret != 0]
    s6 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Only the top-level decision loop may start this method. A nested request from another method is refused. |  |
| Inventory usable? |  | choice | The inventory has six slots. The method is pointless when it is full without one of these objects, or when every one of them is blocked. |  |
| Owns a safety object? |  | choice | An owned object is used. Otherwise the actor buys a random missing one when a slot is free. |  |
| How is the object used? |  | choice | Object 0x17c (slot 0) and objects 0x171, 0x16f, 0x15c (slots 1 to 3) need a helper method. The other six are used directly. |  |
| Delegate to sub-method |  | choice | The request is offered to the method table under parent id 0x22. |  |
| Selected (returns 0x22 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseObjectSicherheit.c:39` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseObjectSicherheit.c:39` |
| 2 | Selected (returns 0x22 or sub-method id) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseObjectSicherheit.c:39` |
| 3 | Top-level call? | automatic | `busy != 0 \|\| kind != 0` | Rejected (returns 0) | The callback was reached as a nested request (nonzero request code or parent method id), so the method is refused. | returns `0` |  | `ai_StartUseObjectSicherheit.c:50` |
| 4 | Top-level call? | automatic |  | Inventory usable? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartUseObjectSicherheit.c:50` |
| 5 | Inventory usable? | automatic | `(cnt_total == 6 && cnt_free == 0) \|\| cnt_blocked == 10` | Rejected (returns 0) | The inventory is full without one of the ten objects, or every one of them is blocked, so the method is refused. | returns `0` | `gm_CheckEntityObjectSlots` | `ai_StartUseObjectSicherheit.c:63` |
| 6 | Inventory usable? | automatic |  | Owns a safety object? | This test is passed and the evaluation moves on to the next question. |  | `gm_CheckEntityObjectSlots` | `ai_StartUseObjectSicherheit.c:64` |
| 7 | Owns a safety object? | automatic | `cnt_total < 6 && cnt_free == 0` | Delegate to sub-method | The character owns nothing that gives it safety, so it first wants to buy a random missing object. a = {type 2, object id, 1, f 0.05}, b = {type 7, actor id, 1}. | `request_code = 2` | `gm_RandomMod` | `ai_StartUseObjectSicherheit.c:68` |
| 8 | Owns a safety object? | automatic | `cnt_free != 0` | How is the object used? | The actor owns at least one and picks one at random. |  | `gm_RandomMod` | `ai_StartUseObjectSicherheit.c:90` |
| 9 | Owns a safety object? | automatic |  | Rejected (returns 0) | Neither a usable object nor a free slot. | returns `0` |  | `ai_StartUseObjectSicherheit.c:123` |
| 10 | How is the object used? | automatic | `idx == 0` | Delegate to sub-method | Object 0x17c is offered with request code 4, the code the health method uses for its own objects 0x17e and 0x175 and the APS method for 0x173. | `request_code = 4` |  | `ai_StartUseObjectSicherheit.c:102` |
| 11 | How is the object used? | automatic | `idx < 4` | Delegate to sub-method | Slots 1 to 3 are offered with request code 3. | `request_code = 3` |  | `ai_StartUseObjectSicherheit.c:110` |
| 12 | How is the object used? | automatic |  | Selected (returns 0x22 or sub-method id) | The character will use the object that gives it safety. out1 = {type 1, object id}, out2 = {type 0, -1, -1, d 0x22}. | `request_code = 0`<br>`ret = 0x22`<br>returns `0x22` |  | `ai_StartUseObjectSicherheit.c:117` |
| 13 | Delegate to sub-method | automatic | `sub_ret != 0` | Selected (returns 0x22 or sub-method id) | A method takes the request and is returned in place of 0x22. Call sites at lines 79, 102 and 110. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartUseObjectSicherheit.c:79` |
| 14 | Delegate to sub-method | automatic |  | Rejected (returns 0) | No method takes the request. | returns `0` | `ai_SelectBestMethod` | `ai_StartUseObjectSicherheit.c:84` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartUseObjectSicherheit() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `cnt_total` | input | int | 0 | 0..6 | Counts.total. |
| `cnt_blocked` | input | int | 0 | 0..10 | Counts.blocked over the 10 slots. |
| `cnt_free` | input | int | 1 |  | Counts.free: owned usable objects. |
| `idx` | input | int | 5 | 0..9 | Slot index of the owned object reached from the random start. |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod. |
| `request_code` | output | int | 0 | 2 = buy, 3 = use, code 3, 4 = use, code 4 | Request code passed to ai_SelectBestMethod, 0 for direct use. |
| `ret` | output | int | 0 |  | Return value of ai_StartUseObjectSicherheit. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartUseObjectSicherheit` | C source | RELOC | GOLDTL `0x0049b7c0` | [`ai_StartUseObjectSicherheit.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartUseObjectSicherheit.c) |

## Notes

- The C file annotates only GOLDDETL; functions.tsv lists GOLD 0x0049bd80 and GOLDTL 0x0049b7c0 with status RELOC.
- Slot order: 0x17c, 0x171, 0x16f, 0x15c, 0x15a, 0x22e, 0x22a, 0x2b4, 0x2b5, 0x2b3. The run callback is ai_RunSecurityObject, outside this slice part.
