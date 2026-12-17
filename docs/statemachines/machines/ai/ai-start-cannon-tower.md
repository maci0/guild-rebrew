# AI method 0x42 Cannon Tower (pick)

Generated from [`data/ai/ai-start-cannon-tower.json`](../../data/ai/ai-start-cannon-tower.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0x42: fire the cannon tower of the residence. It buys object 0x256 when missing, requests the tower slot once, and otherwise picks a disliked building as target and checks the shot.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-cannon-tower)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 10 | 17 | `entity+0x1cc bit 0x80000000` |

Not yet reviewed by a second reader.

![AI method 0x42 Cannon Tower (pick)](../../svg/ai/ai-start-cannon-tower.svg)

```mermaid
stateDiagram-v2
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Not kind 3, parent 0 or 0x42?" as s2
    state "Category 0x1e building?" as s3
    state "Object 0x256 present?" as s4
    state "Delegate∶ buy object 0x256" as s5
    state "Tower slot registered?" as s6
    state "Target found?" as s7
    state "Shot possible?" as s8
    state "Selected (returns 0x42 or sub-method id)" as s9
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s9 --> s2: start
    s2 --> s1: [kind3 || (a0 != 0x42 && a0 != 0)]
    s2 --> s3
    s3 --> s1: [!building_found]
    s3 --> s4
    s4 --> s5: [!has_0x256]
    s4 --> s6
    s5 --> s9: [sub_ret != 0]
    s5 --> s1
    s6 --> s1: [!slot_exists && !flag_31]
    s6 --> s7
    s7 --> s1: [!target_found]
    s7 --> s8
    s8 --> s1: [!shot_ok]
    s8 --> s9
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Not kind 3, parent 0 or 0x42? |  | choice | The cannon tower serves only itself and is not available to entity kind 3 (the meaning of kind 3 is not established; such entities have no residence and use flag bits at +0x1e8 instead). |  |
| Category 0x1e building? |  | choice | The tower belongs to the actor's category 0x1e building (the residence). |  |
| Object 0x256 present? |  | choice | Object 0x256 is the cannon tower. Without it the actor first has to buy it. |  |
| Delegate: buy object 0x256 |  | choice | m1 = {type 2, 0x256, 1, f 0.22}, m2 = {type 4, building id, 1}, request code 1. |  |
| Tower slot registered? |  | choice | A built tower must be registered in the slot table once before it can fire. |  |
| Target found? |  | choice | The actor aims at a building of an entity it dislikes. |  |
| Shot possible? |  | choice | The shot is computed in advance. It must be possible from the tower to the target. |  |
| Selected (returns 0x42 or sub-method id) |  | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Not kind 3, parent 0 or 0x42? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`slot_requested = 0` |  | `ai_StartCannonTower.c:42` |
| 1 | Rejected (returns 0) | start |  | Not kind 3, parent 0 or 0x42? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`slot_requested = 0` |  | `ai_StartCannonTower.c:42` |
| 2 | Selected (returns 0x42 or sub-method id) | start |  | Not kind 3, parent 0 or 0x42? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0`<br>`slot_requested = 0` |  | `ai_StartCannonTower.c:42` |
| 3 | Not kind 3, parent 0 or 0x42? | automatic | `kind3 \|\| (a0 != 0x42 && a0 != 0)` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `ai_StartCannonTower.c:53` |
| 4 | Not kind 3, parent 0 or 0x42? | automatic |  | Category 0x1e building? | This test is passed and the evaluation moves on to the next question. |  |  | `ai_StartCannonTower.c:53` |
| 5 | Category 0x1e building? | automatic | `!building_found` | Rejected (returns 0) | The actor does not own the building this action needs. | returns `0` | `gm_StartFilteredEntitySearch` | `ai_StartCannonTower.c:60` |
| 6 | Category 0x1e building? | automatic |  | Object 0x256 present? | This test is passed and the evaluation moves on to the next question. |  | `gm_QueryEntities` | `ai_StartCannonTower.c:63` |
| 7 | Object 0x256 present? | automatic | `!has_0x256` | Delegate: buy object 0x256 | The tower is not built yet, so the actor plans to buy it. |  |  | `ai_StartCannonTower.c:64` |
| 8 | Object 0x256 present? | automatic |  | Tower slot registered? | The residence already has its cannon (object 0x256), so the character need not buy one. |  | `gm_LookupSlot170ByKey` | `ai_StartCannonTower.c:79` |
| 9 | Delegate: buy object 0x256 | automatic | `sub_ret != 0` | Selected (returns 0x42 or sub-method id) | Another method can provide the prerequisite. That method and its request records are returned in place of this one. | `ret = sub_ret` | `ai_SelectBestMethod` | `ai_StartCannonTower.c:71` |
| 10 | Delegate: buy object 0x256 | automatic |  | Rejected (returns 0) | r is 0 here and is returned through the result label. | returns `0` |  | `ai_StartCannonTower.c:77` |
| 11 | Tower slot registered? | automatic | `!slot_exists && !flag_31` | Rejected (returns 0) | Requests bit 0x80000000 at offset 0x1e8 with width 4 and sends the slot add request. Returns 0 this turn. | `slot_requested = 1`<br>returns `0` | `cm_RequestChangeBits` `cm_SendSlotAddNCta` | `ai_StartCannonTower.c:80` |
| 12 | Tower slot registered? | automatic |  | Target found? | The tower is registered and ready. |  |  | `ai_StartCannonTower.c:85` |
| 13 | Target found? | automatic | `!target_found` | Rejected (returns 0) | No suitable target exists among the entities the actor knows, so the plan is dropped. | returns `0` | `ai_FindEntityInFavorRange` `gm_RandomMod` `gm_ResolveEntityById` | `ai_StartCannonTower.c:88` |
| 14 | Target found? | automatic |  | Shot possible? | A target building is chosen. |  |  | `ai_StartCannonTower.c:88` |
| 15 | Shot possible? | automatic | `!shot_ok` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` | `gm_ComputeCannonShot` | `ai_StartCannonTower.c:95` |
| 16 | Shot possible? | automatic |  | Selected (returns 0x42 or sub-method id) | The character will fire its cannon at the disliked owner's building. first = {type 4, tower id}, second = {type 4, target building id}. | `ret = 0x42` |  | `ai_StartCannonTower.c:98` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartCannonTower() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind3` | input | bool | 0 |  | entity+2 == 3. |
| `a0` | input | int | 0 |  | First argument (parent method id). Must be 0 or 0x42. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(2, 5, 0x1e, 4, entity) finds the building. |
| `has_0x256` | input | bool | 1 |  | The building contains object 0x256. |
| `sub_ret` | input | int | 11 |  | Return value of ai_SelectBestMethod(0x42, entity, 1, ...). |
| `slot_exists` | input | bool | 0 |  | gm_LookupSlot170ByKey(building id) != 0. |
| `flag_31` | input | bool | 0 |  | Bit 0x80000000 of entity+0x1cc. Nothing sets it (the request goes to +0x1e8), so it is always 0. |
| `target_found` | input | bool | 1 |  | ai_FindEntityInFavorRange(kind 6, filter 0xe07c43b4/1, 0..gm_RandomMod(0x20)+0x20) finds a target that resolves. |
| `shot_ok` | input | bool | 1 |  | gm_ComputeCannonShot(entity, tower, target) != 0. |
| `slot_requested` | output | bool | 0 |  | The call sent the slot request (cm_RequestChangeBits and cm_SendSlotAddNCta). |
| `ret` | output | int | 0 |  | Return value of ai_StartCannonTower. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartCannonTower` | C source | RELOC | GOLDTL `0x0048e5b0` | [`ai_StartCannonTower.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartCannonTower.c) |

## Notes

- The guard reads bit 0x80000000 at +0x1cc but the request sets it at +0x1e8 (ai_StartCannonTower.c:79, 80). The native code has the same offsets (GOLDTL 0x0048e69e reads [edi+0x1cc], 0x0048e6b4 pushes 0x1e8; RELOC), so this is original behaviour. No C source sets bit 31 of +0x1cc (all cm_RequestChangeBits on 0x1cc and direct writes were checked), and gm_RunRoundUpdate.c:111 clears it every round (mask 0x3d31ffc7). +0x1e8 is the NPC action flags word (ai_RollNpcActionFlags.c:33, bits 0x100, 0x200, 0x400 from ai_RunPamphlete, ai_RunAnschwaerzen, ai_RunBestechung) and no C source reads its bit 31. flag_31 is therefore always 0: whenever the building has no slot the routine sends the request again.
- The third argument is not tested in this callback.
