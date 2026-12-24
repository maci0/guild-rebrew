# AI method 0x1b UseObject (Military) (pick)

Generated from [`data/ai/ai-start-use-object-military.json`](../../data/ai/ai-start-use-object-military.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x1b: use military object 0x161 on one of the actor's own buildings. The building is chosen through the favor filter and the object is only used when the entities attached to it average a high value in their byte +0x59 (plus a random 0..3, at least 6).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-use-object-military)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x1b UseObject (Military) (pick)](../../svg/ai/ai-start-use-object-military.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Own building found?" as s3
    state "Need high enough?" as s4
    state "Inventory usable?" as s5
    state "Owns object 0x161?" as s6
    state "Selected (returns 0x1b or sub-method id)" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s7 --> s2: start
    s2 --> s1: [busy != 0 || kind != 0]
    s2 --> s3
    s3 --> s1: [!building_found]
    s3 --> s4
    s4 --> s1: [rnd4 + avg_x59 ＜ 6]
    s4 --> s5
    s5 --> s1: [(cnt_total == 6 && cnt_free == 0) || cnt_blocke…]
    s5 --> s6
    s6 --> s7: [cnt_total ＜ 6 && cnt_free == 0 && sub_ret != 0]
    s6 --> s1: [cnt_total ＜ 6 && cnt_free == 0]
    s6 --> s7: [cnt_free != 0]
    s6 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Only the top-level decision loop may start this method. A nested request from another method is refused. |  |
| Own building found? |  | choice | The object is used on a building of the actor selected by the favor filter 0x90010 (the building categories behind the mask are not established). |  |
| Need high enough? |  | choice | The entities attached to the building are polled. Their byte +0x59 (meaning not established) must average high enough. |  |
| Inventory usable? |  | choice | The inventory has six slots. The method is pointless when it is full without one of these objects, or when every one of them is blocked. |  |
| Owns object 0x161? |  | choice | An owned object is used on the building. Otherwise it is bought when a slot is free. |  |
| Selected (returns 0x1b or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseObjectMilitary.c:184` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseObjectMilitary.c:184` |
| 2 | Selected (returns 0x1b or sub-method id) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartUseObjectMilitary.c:184` |
| 3 | Top-level call? | automatic | `busy != 0 \|\| kind != 0` | Rejected (returns 0) | The callback was reached as a nested request (nonzero request code or parent method id), so the method is refused. | returns `0` |  | `ai_StartUseObjectMilitary.c:202` |
| 4 | Top-level call? | automatic |  | Own building found? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartUseObjectMilitary.c:202` |
| 5 | Own building found? | automatic | `!building_found` | Rejected (returns 0) | No own building (owner filter kind 4, category mask 0x90010) was found, or its id does not resolve. | returns `0` | `ai_FindEntityInFavorRange` `gm_ResolveEntityById` | `ai_StartUseObjectMilitary.c:206` |
| 6 | Own building found? | automatic |  | Need high enough? | This test is passed and the evaluation moves on to the next question. |  | `ai_FindEntityInFavorRange` `gm_ResolveEntityById` | `ai_StartUseObjectMilitary.c:206` |
| 7 | Need high enough? | automatic | `rnd4 + avg_x59 < 6` | Rejected (returns 0) | The attached entities average too low a byte +0x59 even with the random bonus of 0..3, so the object is not used. | returns `0` | `gm_RandomMod` | `ai_StartUseObjectMilitary.c:220` |
| 8 | Need high enough? | automatic |  | Inventory usable? | This test is passed and the evaluation moves on to the next question. |  | `gm_RandomMod` | `ai_StartUseObjectMilitary.c:220` |
| 9 | Inventory usable? | automatic | `(cnt_total == 6 && cnt_free == 0) \|\| cnt_blocked == 1` | Rejected (returns 0) | The inventory is full without object 0x161, or the object is blocked, so the method is refused. | returns `0` | `gm_CheckEntityObjectSlots` | `ai_StartUseObjectMilitary.c:224` |
| 10 | Inventory usable? | automatic |  | Owns object 0x161? | This test is passed and the evaluation moves on to the next question. |  | `gm_CheckEntityObjectSlots` | `ai_StartUseObjectMilitary.c:225` |
| 11 | Owns object 0x161? | automatic | `cnt_total < 6 && cnt_free == 0 && sub_ret != 0` | Selected (returns 0x1b or sub-method id) | A purchase method takes the request for object 0x161 (request code 2). | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartUseObjectMilitary.c:235` |
| 12 | Owns object 0x161? | automatic | `cnt_total < 6 && cnt_free == 0` | Rejected (returns 0) | No method can buy the object now. | returns `0` | `ai_SelectBestMethod` | `ai_StartUseObjectMilitary.c:240` |
| 13 | Owns object 0x161? | automatic | `cnt_free != 0` | Selected (returns 0x1b or sub-method id) | The character will use its military object on the chosen building of its own. out1 = {type 1, object id}, out2 = {type 4, building id, d 0x1b}. | `ret = 0x1b`<br>returns `0x1b` |  | `ai_StartUseObjectMilitary.c:252` |
| 14 | Owns object 0x161? | automatic |  | Rejected (returns 0) | Neither the object nor a free slot. | returns `0` |  | `ai_StartUseObjectMilitary.c:261` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartUseObjectMilitary() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `building_found` | input | bool | 1 |  | ai_FindEntityInFavorRange(kind 4, filter 0x90010/0, 0..100) finds a building that resolves. |
| `avg_x59` | input | int | 6 |  | Mean of byte +0x59 over the entities whose first pointer field equals the building. |
| `rnd4` | input | int | 0 | 0..3 | gm_RandomMod(4). |
| `cnt_total` | input | int | 0 | 0..6 | Counts.total. |
| `cnt_blocked` | input | int | 0 | 0..1 | Counts.blocked for object 0x161. |
| `cnt_free` | input | int | 1 |  | Counts.free: the object is owned. |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod(kind, entity, 2, ...). |
| `ret` | output | int | 0 |  | Return value of ai_StartUseObjectMilitary. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartUseObjectMilitary` | C source | RELOC | GOLDTL `0x00499dc0` | [`ai_StartUseObjectMilitary.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartUseObjectMilitary.c) |

## Notes

- A top-level call replaces kind 0 by 0x1c (line 67), the id of UseObject (Ansehen), not 0x1b. The buy request therefore runs under parent id 0x1c. This is the matched code.
- With no entity attached to the building the mean divides by zero in float; the comparison then decides the branch as the FPU reports it.
- Addresses: GOLD 0x0049a380, GOLDDE 0x0049a390, GOLDTL 0x00499dc0 and GOLDDETL 0x00488800.
