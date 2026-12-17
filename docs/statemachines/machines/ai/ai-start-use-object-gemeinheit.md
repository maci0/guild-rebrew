# AI method 0x21 UseObject (Gemeinheit) (pick)

Generated from [`data/ai/ai-start-use-object-gemeinheit.json`](../../data/ai/ai-start-use-object-gemeinheit.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x21: use an object that does someone a mean turn (Gemeinheit). Twelve objects are candidates. A missing one is bought through a sub-method. An owned one needs a victim (a rival character, or a building for two of the objects) and is then used directly or through a sub-method.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-use-object-gemeinheit)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 9 | 19 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x21 UseObject (Gemeinheit) (pick)](../../svg/ai/ai-start-use-object-gemeinheit.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call?" as s2
    state "Inventory usable?" as s3
    state "Owns a Gemeinheit object?" as s4
    state "Which victim does the object need?" as s5
    state "How is the object used?" as s6
    state "Delegate to sub-method" as s7
    state "Selected (returns 0x21 or sub-method id)" as s8
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s8 --> s2: start
    s2 --> s1: [busy != 0 || kind != 0]
    s2 --> s3
    s3 --> s1: [(cnt_total == 6 && cnt_free == 0) || cnt_blocke…]
    s3 --> s4
    s4 --> s7: [cnt_total ＜ 6 && cnt_free == 0]
    s4 --> s5: [cnt_free != 0]
    s4 --> s1
    s5 --> s6: [idx == 3 && feud_target_ok]
    s5 --> s6: [idx == 3 && victim_found]
    s5 --> s6: [idx == 2 && victim_found]
    s5 --> s6: [idx != 3 && victim_found]
    s5 --> s1
    s6 --> s8: [idx ≤ 1]
    s6 --> s7
    s7 --> s8: [sub_ret != 0]
    s7 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call? |  | choice | Only the top-level decision loop may start this method. A nested request from another method is refused. |  |
| Inventory usable? |  | choice | The inventory has six slots. The method is pointless when it is full without one of these objects, or when every one of them is blocked. |  |
| Owns a Gemeinheit object? |  | choice | An owned object is used. Otherwise the actor buys a random missing one when an inventory slot is free. |  |
| Which victim does the object need? |  | choice | Object 0x178 (slot 3) targets a building, preferably one of the current feud enemy. All other objects target one rival character, objects 0x169 and 0x16d (slots 0 and 5) two. |  |
| How is the object used? |  | choice | The first two slots (objects 0x169 and 0x16a) are used directly. The other ten go through a helper method with request code 4. |  |
| Delegate to sub-method |  | choice | The request is offered to the method table under parent id 0x1c (the id this callback substitutes for a top-level call). |  |
| Selected (returns 0x21 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x0049b1f0` |
| 1 | Rejected (returns 0) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x0049b1f0` |
| 2 | Selected (returns 0x21 or sub-method id) | start |  | Top-level call? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x0049b1f0` |
| 3 | Top-level call? | automatic | `busy != 0 \|\| kind != 0` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `0x0049b1f0` |
| 4 | Top-level call? | automatic |  | Inventory usable? | This test is passed and the evaluation moves on to the next question. |  |  | `0x0049b1f0` |
| 5 | Inventory usable? | automatic | `(cnt_total == 6 && cnt_free == 0) \|\| cnt_blocked == 0xc` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_CheckEntityObjectSlots` | `0x0049b1f0` |
| 6 | Inventory usable? | automatic |  | Owns a Gemeinheit object? | This test is passed and the evaluation moves on to the next question. |  |  | `0x0049b1f0` |
| 7 | Owns a Gemeinheit object? | automatic | `cnt_total < 6 && cnt_free == 0` | Delegate to sub-method | The character has nothing to play a mean trick with, so it first wants to buy a random missing object. a = {type 2, object id, 1, f 0.05}, b = {type 7, actor id, 1}. | `request_code = 2`<br>`target_kind = 7` | `gm_RandomMod` | `0x0049b1f0` |
| 8 | Owns a Gemeinheit object? | automatic | `cnt_free != 0` | Which victim does the object need? | The actor owns at least one and picks one at random, starting from a random slot. |  | `gm_RandomMod` | `0x0049b1f0` |
| 9 | Owns a Gemeinheit object? | automatic |  | Rejected (returns 0) | The inventory is full and none of the twelve objects is in it. | returns `0` |  | `0x0049b1f0` |
| 10 | Which victim does the object need? | automatic | `idx == 3 && feud_target_ok` | How is the object used? | The feud enemy owns a suitable building, which becomes the target of object 0x178. | `target_kind = 4` | `ai_FindEntityInFavorRange` | `0x0049b1f0` |
| 11 | Which victim does the object need? | automatic | `idx == 3 && victim_found` | How is the object used? | Without a feud target the actor looks for a building of anyone it dislikes, with a random favor limit below 64. | `target_kind = 4` | `ai_FindEntityInFavorRange` `gm_RandomMod` | `0x0049b1f0` |
| 12 | Which victim does the object need? | automatic | `idx == 2 && victim_found` | How is the object used? | Object 0x177 is aimed at the home building (pointer at +0x16c) of the chosen rival character. | `target_kind = 4` | `ai_SelectRankedCandidates` `gm_RandomMod` | `0x0049b1f0` |
| 13 | Which victim does the object need? | automatic | `idx != 3 && victim_found` | How is the object used? | A rival character is chosen from the ranked candidate list (two for objects 0x169 and 0x16d). Object 0x29a uses the candidate filter 0xf00d00, the others 0xf00500. | `target_kind = 7` | `ai_SelectRankedCandidates` `gm_RandomMod` | `0x0049b1f0` |
| 14 | Which victim does the object need? | automatic |  | Rejected (returns 0) | No suitable victim exists, so the mean turn is dropped for this turn. | returns `0` |  | `0x0049b1f0` |
| 15 | How is the object used? | automatic | `idx <= 1` | Selected (returns 0x21 or sub-method id) | The character will play the mean trick on its victim with its own object. out1 = {type 1, object entity id, 1, f 0.05}, out2 = {victim record, d 0x21}. | `request_code = 0`<br>`ret = 0x21`<br>returns `0x21` |  | `0x0049b1f0` |
| 16 | How is the object used? | automatic |  | Delegate to sub-method | The use is offered to the method table so that a helper method can deliver the object. | `request_code = 4` |  | `0x0049b1f0` |
| 17 | Delegate to sub-method | automatic | `sub_ret != 0` | Selected (returns 0x21 or sub-method id) | A method takes the request and its id is returned. On the use path it replaces the 0x21 stored there; the buy path sets no such value. | `ret = sub_ret` | `ai_SelectBestMethod` | `0x0049b1f0` |
| 18 | Delegate to sub-method | automatic |  | Rejected (returns 0) | No method takes the request. | returns `0` |  | `0x0049b1f0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartUseObjectGemeinheit() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 0 |  | First argument (parent method id). Must be 0. |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `cnt_total` | input | int | 0 | 0..6 | Counts.total from gm_CheckEntityObjectSlots. |
| `cnt_blocked` | input | int | 0 | 0..12 | Counts.blocked over the 12 slots. |
| `cnt_free` | input | int | 1 |  | Counts.free: owned usable objects. |
| `idx` | input | int | 5 | 0..11 | Slot index of the owned object reached from the random start. |
| `feud_target_ok` | input | bool | 0 |  | ai_FeudTargetEntity is set and ai_FindEntityInFavorRange finds a building of it (kind 4 search). |
| `victim_found` | input | bool | 1 |  | The victim search for the chosen object succeeds: ai_SelectRankedCandidates for characters, ai_FindEntityInFavorRange (kind 6 search) for object 0x178. |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod. |
| `request_code` | output | int | 0 | 2 = buy, 4 = use, code 4 | Request code passed to ai_SelectBestMethod, 0 for direct use. |
| `target_kind` | output | int | 0 | 4 = building, 7 = character(s) | Type byte of the second request record. |
| `ret` | output | int | 0 |  | Return value of ai_StartUseObjectGemeinheit. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartUseObjectGemeinheit` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0049b1f0` | [`ai_StartUseObjectGemeinheit.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartUseObjectGemeinheit.c) |

## Notes

- GOLDTL status is SIZE_MISMATCH. Transitions were read from the GOLDTL decompile at 0x0049b1f0; ai_StartUseObjectGemeinheit.c agrees with it, including the parent id 0x1c passed to ai_SelectBestMethod although the method's own id is 0x21.
- Slot order (A_Obj.dat names, English from Text_E_Objekte.res via id*2+0x9a8): 0x169 Hasstirade "Tirade of Hatred", 0x16a Brief_aus_Rom "Letter from Rome", 0x177 Kroetenschleim "Toad Slime", 0x178 Unkendunk "Stink Bomb", 0x17d Schaedelbrand "Skullfire", 0x16d Blume_der_Zwietracht "Bloom of Discord", 0x17b Starkbier "Strong Beer", 0x22c Dunkler_Verfall "Powder of Dark Decline", 0x22b Hexerdokument_I "Sorcerer's Document I", 0x22d Hexerdokument_II "Sorcerer's Document II", 0x29a Dornroeschenspindel "Sleeping Beauty Spindle", 0x29c Voodoopuppe "Voodoo Doll".
- The per-object switch was checked in the native code (GOLDTL 0x0049b4ed..0x0049b5ef). Ids 0x169..0x178 go through the index bytes at 0x0049b66c and the jump table at 0x0049b658: 0x169 and 0x16d to 0x0049b517 (type 7, two victims), 0x16a to 0x0049b5ce (type 7, one victim), 0x177 to 0x0049b556 (type 4, the victim's home building), 0x178 to 0x0049b581 (type 4, the found building); 0x17b, 0x17d, 0x22b..0x22d, 0x29a and 0x29c are compared directly and also reach 0x0049b5ce; any other id returns 0. This matches ai_StartUseObjectGemeinheit.c:172..204.
