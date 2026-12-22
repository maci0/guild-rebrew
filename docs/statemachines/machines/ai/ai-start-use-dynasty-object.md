# AI method 0x20 UseObject (Dynastie) (pick)

Generated from [`data/ai/ai-start-use-dynasty-object.json`](../../data/ai/ai-start-use-dynasty-object.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x20: use an object that serves the family (Dynastie). Parents of a young child use objects 0x162..0x164 (Spinning Top, Stone Soldier, Slate Board) on the child, an unmarried actor uses 0x167 (Poem) on the person it is courting or 0x170 (Musk Scent) to find a partner. Missing objects are bought through a sub-method.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-use-dynasty-object)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 9 | 20 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x20 UseObject (Dynastie) (pick)](../../svg/ai/ai-start-use-dynasty-object.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Family situation" as s3
    state "Inventory usable?" as s4
    state "Delegate∶ buy a candidate object" as s5
    state "switch (object id)" as s6
    state "Delegate∶ partner search" as s7
    state "Selected (returns 0x20 or sub-method id)" as s8
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s8 --> s2: start
    s2 --> s1: [busy != 0 || kind != 0]
    s2 --> s3
    s3 --> s4: [young_child]
    s3 --> s1: [!single]
    s3 --> s1: [courting && !partner_ok]
    s3 --> s4: [courting]
    s3 --> s4
    s4 --> s1: [(cnt_total == 6 && cnt_free == 0) || cnt_blocke…]
    s4 --> s5: [cnt_total ＜ 6 && cnt_free == 0]
    s4 --> s6
    s5 --> s8: [sub_ret != 0]
    s5 --> s1
    s6 --> s7: [object == 0x170]
    s6 --> s8: [object == 0x167 || object == 0x162]
    s6 --> s1
    s7 --> s8: [sub_ret != 0]
    s7 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Only the top-level decision loop may start this method. A nested request from another method is refused. |  |
| Family situation |  | choice | The actor's family decides which objects make sense: a young child, a running courtship, or no partner at all. |  |
| Inventory usable? |  | choice | The inventory has six slots. The method is pointless when it is full without one of these objects, or when every one of them is blocked. |  |
| Delegate: buy a candidate object |  | choice | a = {type 2, object id, 1, f 0.05}, b = {type 7, actor id, 1}, request code 2. |  |
| switch (object id) |  | choice | The owned object decides the target: none for 0x170, the courted person for 0x167, the child for 0x162..0x164. |  |
| Delegate: partner search |  | choice | The use of object 0x170 is offered to the method table (the perfume method answers request code 3). |  |
| Selected (returns 0x20 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseDynastyObject.c:41` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseDynastyObject.c:41` |
| 2 | Selected (returns 0x20 or sub-method id) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseDynastyObject.c:41` |
| 3 | Top-level call? | automatic | `busy != 0 \|\| kind != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartUseDynastyObject.c:62` |
| 4 | Top-level call? | automatic |  | Family situation | This test is passed and the evaluation moves on to the next question. |  | `gm_LookupEntityRecordById` | `ai_StartUseDynastyObject.c:78` |
| 5 | Family situation | automatic | `young_child` | Inventory usable? | There is a young child (or a fifth child, see young_child), so the three child objects are candidates for use on that child. | `n = 3`<br>`object = 0x162` |  | `ai_StartUseDynastyObject.c:87` |
| 6 | Family situation | automatic | `!single` | Rejected (returns 0) | A married actor without a young child has no use for family objects. | returns `0` |  | `ai_StartUseDynastyObject.c:114` |
| 7 | Family situation | automatic | `courting && !partner_ok` | Rejected (returns 0) | The first courtship action naming the actor points to a person that no longer exists; the search stops there. | returns `0` | `he_StartHandlungSearch` `he_fn_Handlung` | `ai_StartUseDynastyObject.c:98` |
| 8 | Family situation | automatic | `courting` | Inventory usable? | The actor is courting someone (action 0x41), so the courting object is the candidate. | `n = 1`<br>`object = 0x167` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_LookupEntityRecordById` | `ai_StartUseDynastyObject.c:100` |
| 9 | Family situation | automatic |  | Inventory usable? | The actor is single and not courting, so the partner search object is the candidate. | `n = 1`<br>`object = 0x170` | `he_StartHandlungSearch` `he_fn_Handlung` | `ai_StartUseDynastyObject.c:108` |
| 10 | Inventory usable? | automatic | `(cnt_total == 6 && cnt_free == 0) \|\| cnt_blocked == n` | Rejected (returns 0) | No room for the object, or all candidates are blocked. | returns `0` | `gm_CheckEntityObjectSlots` | `ai_StartUseDynastyObject.c:119` |
| 11 | Inventory usable? | automatic | `cnt_total < 6 && cnt_free == 0` | Delegate: buy a candidate object | The actor owns none of the candidates and has a free slot. |  | `gm_CheckEntityObjectSlots` `gm_RandomMod` | `ai_StartUseDynastyObject.c:129` |
| 12 | Inventory usable? | automatic |  | switch (object id) | The actor owns a candidate and picks one at random. |  | `gm_CheckEntityObjectSlots` `gm_RandomMod` | `ai_StartUseDynastyObject.c:156` |
| 13 | Delegate: buy a candidate object | automatic | `sub_ret != 0` | Selected (returns 0x20 or sub-method id) | A purchase method takes the request and is returned in place of 0x20. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartUseDynastyObject.c:140` |
| 14 | Delegate: buy a candidate object | automatic |  | Rejected (returns 0) | No method can buy the object now. | returns `0` |  | `ai_StartUseDynastyObject.c:143` |
| 15 | switch (object id) | automatic | `object == 0x170` | Delegate: partner search | The partner search object has no target and is handed to a sub-method with request code 3. |  |  | `ai_StartUseDynastyObject.c:188` |
| 16 | switch (object id) | automatic | `object == 0x167 \|\| object == 0x162` | Selected (returns 0x20 or sub-method id) | The object is used on the courted person or on the child (record type 7). | `ret = 0x20`<br>returns `0x20` |  | `ai_StartUseDynastyObject.c:197` |
| 17 | switch (object id) | automatic |  | Rejected (returns 0) | Default case for an unexpected object id. | returns `0` |  | `ai_StartUseDynastyObject.c:183` |
| 18 | Delegate: partner search | automatic | `sub_ret != 0` | Selected (returns 0x20 or sub-method id) | A method takes the use request. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartUseDynastyObject.c:189` |
| 19 | Delegate: partner search | automatic |  | Rejected (returns 0) | No method takes the use request. | returns `0` |  | `ai_StartUseDynastyObject.c:191` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartUseDynastyObject() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `young_child` | input | bool | 0 |  | The child loop over the five child ids (+0x68..+0x78) stops at a record whose word +0xa is below 0x28. When no record stops it, the last lookup (fifth child, +0x78) is kept, so a resolvable fifth child also sets this, whatever its word +0xa. The kept record is the target of the child objects. |
| `single` | input | bool | 1 |  | Partner id at +0x5c is -1. |
| `courting` | input | bool | 0 |  | An active action 0x41 names the actor (+0xac). |
| `partner_ok` | input | bool | 1 |  | The other party of that action resolves. |
| `cnt_total` | input | int | 0 | 0..6 | Counts.total from gm_CheckEntityObjectSlots. |
| `cnt_blocked` | input | int | 0 | 0..3 | Counts.blocked. |
| `cnt_free` | input | int | 1 |  | Counts.free: owned usable objects. |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod. |
| `n` | internal | int | 0 |  | Number of candidate objects. |
| `object` | internal | int | 0 | 354 = 0x162..0x164 Spinning Top, Stone Soldier, Slate Board, 359 = 0x167 Poem, 368 = 0x170 Musk Scent | First candidate object id. |
| `ret` | output | int | 0 |  | Return value of ai_StartUseDynastyObject. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartUseDynastyObject` | C source | RELOC | GOLDTL `0x0049adb0` | [`ai_StartUseDynastyObject.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartUseDynastyObject.c) |

## Notes

- Because the second child loop keeps its last lookup when no child matches (lines 78..85), an actor whose fifth child id (+0x78) resolves always takes the child branch with that child as target, even when no child has word +0xa below 0x28.
- The first loop at lines 71..76 tests the age word +0xa and its result is overwritten by the second loop.
- Object names are from the object prototype data (A_Obj.dat, English name text id * 2 + 0x9a8): 0x162 Spinning Top, 0x163 Stone Soldier, 0x164 Slate Board, 0x167 Poem, 0x170 Musk Scent, all of class 32. They match the targets the code assigns.
