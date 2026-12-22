# AI method 0x48 Alchemistry Items (pick)

Generated from [`data/ai/ai-start-alchemistry-items.json`](../../data/ai/ai-start-alchemistry-items.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x48: obtain or use one of 15 alchemy objects (ids 0x2b8..0x2c6). With none owned it requests one; with one owned it uses a random owned object and picks a target that depends on the slot index.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-alchemistry-items)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 8 | 21 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0x48 Alchemistry Items (pick)](../../svg/ai/ai-start-alchemistry-items.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Top-level call for 0x48?" as s2
    state "Inventory usable?" as s3
    state "Owns an alchemy object?" as s4
    state "Allowed to acquire now?" as s5
    state "Target by slot index" as s6
    state "Selected (returns 0x48)" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s7 --> s2: start
    s2 --> s1: [busy != 0 || (kind != 0x48 && kind != 0)]
    s2 --> s3
    s3 --> s1: [(cnt_total == 6 && cnt_free == 0) || cnt_blocke…]
    s3 --> s4
    s4 --> s5: [cnt_total ＜ 6 && cnt_free == 0]
    s4 --> s1: [cnt_total ≥ 6 && cnt_free == 0]
    s4 --> s6
    s5 --> s1: [game_time ＜ 0x14]
    s5 --> s1: [xd ≤ 4]
    s5 --> s1: [!slot_match]
    s5 --> s1: [flag_30]
    s5 --> s7
    s6 --> s7: [idx ＜ 6 && victim_found]
    s6 --> s1: [idx ＜ 6]
    s6 --> s7: [idx == 6 && favor_found]
    s6 --> s1: [idx == 6]
    s6 --> s1: [idx == 7 && x194 ＜ 3]
    s6 --> s7
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Top-level call for 0x48? |  | choice | The alchemy method serves only itself. |  |
| Inventory usable? |  | choice | The inventory must have room or already hold a usable alchemy object, and not every alchemy object may be blocked. |  |
| Owns an alchemy object? |  | choice | With no alchemy object in the inventory the actor tries to get one. Otherwise it uses one it owns. |  |
| Allowed to acquire now? |  | choice | Getting a new alchemy object is limited: not in the first 20 time units, only from title level 5, only in the actor's own time slot, and not while flag 0x40000000 is set (meaning not established). |  |
| Target by slot index |  | choice | a = {type 1, object entity id of a random owned slot, 1, f 0.05, d 3}; b = {type 0, -1, -1}. |  |
| Selected (returns 0x48) | `0x48` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Top-level call for 0x48? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartAlchemistryItems.c:63` |
| 1 | Rejected (returns 0) | start |  | Top-level call for 0x48? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartAlchemistryItems.c:63` |
| 2 | Selected (returns 0x48) | start |  | Top-level call for 0x48? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `ai_StartAlchemistryItems.c:63` |
| 3 | Top-level call for 0x48? | automatic | `busy != 0 \|\| (kind != 0x48 && kind != 0)` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartAlchemistryItems.c:70` |
| 4 | Top-level call for 0x48? | automatic |  | Inventory usable? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartAlchemistryItems.c:70` |
| 5 | Inventory usable? | automatic | `(cnt_total == 6 && cnt_free == 0) \|\| cnt_blocked == 0xf` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_CheckEntityObjectSlots` | `ai_StartAlchemistryItems.c:93` |
| 6 | Inventory usable? | automatic |  | Owns an alchemy object? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartAlchemistryItems.c:94` |
| 7 | Owns an alchemy object? | automatic | `cnt_total < 6 && cnt_free == 0` | Allowed to acquire now? | The actor owns none and has a free slot, so it considers acquiring one. |  |  | `ai_StartAlchemistryItems.c:95` |
| 8 | Owns an alchemy object? | automatic | `cnt_total >= 6 && cnt_free == 0` | Rejected (returns 0) | The inventory holds 6 or more items (kind 9 not counted) and none is a usable alchemy object. The earlier check only rejects exactly 6; this one also catches more than 6. Whether an inventory can hold more than 6 such items was not checked. | returns `0` |  | `ai_StartAlchemistryItems.c:122` |
| 9 | Owns an alchemy object? | automatic |  | Target by slot index | The actor owns at least one usable alchemy object and picks one at random to use. |  | `gm_RandomMod` | `ai_StartAlchemistryItems.c:124` |
| 10 | Allowed to acquire now? | automatic | `game_time < 0x14` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartAlchemistryItems.c:97` |
| 11 | Allowed to acquire now? | automatic | `xd <= 4` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartAlchemistryItems.c:100` |
| 12 | Allowed to acquire now? | automatic | `!slot_match` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartAlchemistryItems.c:103` |
| 13 | Allowed to acquire now? | automatic | `flag_30` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartAlchemistryItems.c:106` |
| 14 | Allowed to acquire now? | automatic |  | Selected (returns 0x48) | The character will get itself an alchemy object it does not have yet. a = {type 2, id of a random slot with availability 0, count 1, f 0.05, d 1}. | `request = 1`<br>`target_type = 0`<br>`ret = 0x48`<br>returns `0x48` | `gm_RandomMod` | `ai_StartAlchemistryItems.c:108` |
| 15 | Target by slot index | automatic | `idx < 6 && victim_found` | Selected (returns 0x48) | The first six objects are used against a disliked rival, who becomes the target. | `request = 3`<br>`target_type = 7`<br>`ret = 0x48`<br>returns `0x48` | `ai_SelectRankedCandidates` `gm_RandomMod` | `ai_StartAlchemistryItems.c:141` |
| 16 | Target by slot index | automatic | `idx < 6` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartAlchemistryItems.c:177` |
| 17 | Target by slot index | automatic | `idx == 6 && favor_found` | Selected (returns 0x48) | Object 0x2bd is used on a building: that of the feud target, or one found through the favor filter. | `request = 3`<br>`target_type = 4`<br>`ret = 0x48`<br>returns `0x48` | `ai_FindEntityInFavorRange` `gm_RandomMod` | `ai_StartAlchemistryItems.c:162` |
| 18 | Target by slot index | automatic | `idx == 6` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartAlchemistryItems.c:168` |
| 19 | Target by slot index | automatic | `idx == 7 && x194 < 3` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartAlchemistryItems.c:171` |
| 20 | Target by slot index | automatic |  | Selected (returns 0x48) | The remaining objects need no target and are simply used. | `request = 3`<br>`target_type = 0`<br>`ret = 0x48`<br>returns `0x48` |  | `ai_StartAlchemistryItems.c:173` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartAlchemistryItems() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | input | int | 0 |  | Third argument (request code). Must be 0. |
| `kind` | input | int | 0 |  | First argument (parent method id). Must be 0 or 0x48. |
| `cnt_total` | input | int | 0 | 0..6 | Counts.total from gm_CheckEntityObjectSlots. |
| `cnt_blocked` | input | int | 0 | 0..15 | Counts.blocked over the 15 slots. |
| `cnt_free` | input | int | 0 |  | Counts.free: number of owned usable alchemy objects. |
| `game_time` | input | int | 24 |  | First dword of gm_GameTime. |
| `xd` | input | int | 5 |  | Entity byte +0xd. |
| `slot_match` | input | bool | 1 |  | game time % 8 == (entity id & 7). |
| `flag_30` | input | bool | 0 |  | Bit 0x40000000 of entity+0x1cc. |
| `idx` | input | int | 0 | 0..14 | Slot index reached after the random start and linear probe. |
| `victim_found` | input | bool | 1 |  | Slots 0..5: ai_SelectRankedCandidates(mask 0xf00500, gm_RandomMod(0x20)+10) finds a target. |
| `favor_found` | input | bool | 1 |  | Slot 6: a target is found through the feud target (range 0..100) or the entity itself (kind 6, gm_RandomMod(0x20)+16). |
| `x194` | input | int | 5 |  | Action points of the actor (field +0x194). |
| `request` | output | int | 0 | 1 = acquire object, 3 = use object | a.d written to the first record. |
| `target_type` | output | int | 0 | 0 = none, 4 = favor target, 7 = entity | b.type written to the second record. |
| `ret` | output | int | 0 |  | Return value of ai_StartAlchemistryItems. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartAlchemistryItems` | C source | RELOC | GOLDTL `0x0048eba0` | [`ai_StartAlchemistryItems.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartAlchemistryItems.c) |

## Notes

- Slot order: 0x2b8, 0x2bb, 0x2bc, 0x2bf, 0x2c2, 0x2c3 (slots 0..5, need a victim), 0x2bd (slot 6, favor target), 0x2c1 (slot 7, needs 3 action points, +0x194), 0x2c4, 0x2c5, 0x2c6, 0x2ba, 0x2c0, 0x2be, 0x2b9.
- The header comment in the C file (execution scene slot chooser) describes a different routine; the body is the alchemy pick callback registered in ai_RegisterDomizilMethods.c:279.
