# AI method 0xb Objekt kaufen (pick)

Generated from [`data/ai/ai-start-buy-objekt.json`](../../data/ai/ai-start-buy-objekt.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Pick callback of computer player method 0xb: buy an object for a room, a building or a person. It only answers a nested purchase request (request code 1), checks that the object fits the target and that its prerequisites are in place, and accepts when the payer's budget covers the season price.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-start-buy-objekt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 8 | 19 |  |

Reviewed: a second reader compared every transition with the code.

![AI method 0xb Objekt kaufen (pick)](../../svg/ai/ai-start-buy-objekt.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not evaluated" as s0
    state "Rejected (returns 0)" as s1
    state "Purchase request?" as s2
    state "Object can be bought this way?" as s3
    state "switch (target type)" as s4
    state "Object fits the building?" as s5
    state "Who pays, and is it enough?" as s6
    state "Selected (returns 0xb)" as s7
    [*] --> s0
    s0 --> s2: start
    s1 --> s2: start
    s7 --> s2: start
    s2 --> s1: [arg != 1 || item_type != 2]
    s2 --> s3
    s3 --> s1: [proto_flag != 0 || proto_kind == 2]
    s3 --> s4
    s4 --> s1: [target_type != 1 && target_type != 4 && target_…]
    s4 --> s1: [!target_found]
    s4 --> s6: [target_type == 7]
    s4 --> s6: [target_type == 1 && container_kind != 2 && cont…]
    s4 --> s5
    s5 --> s1: [already_there]
    s5 --> s1: [!listed]
    s5 --> s1: [!prereq_ok]
    s5 --> s6
    s6 --> s1: [action != 0x39 && !payer_ok]
    s6 --> s1: [budget ＜ price]
    s6 --> s7
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not evaluated |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Rejected (returns 0) |  | normal | The method is not a candidate this turn. |  |
| Purchase request? |  | choice | The method only answers a request to buy a named object (record type 2, request code 1). |  |
| Object can be bought this way? |  | choice | Objects flagged at prototype +0x40 and rooms (kind 2, handled by Raum kaufen) are excluded. |  |
| switch (target type) |  | choice | The second record says where the object goes: into a container object, into a building, or to a person. |  |
| Object fits the building? |  | choice | The building prototype lists which components it may hold and which two other objects each one requires. |  |
| Who pays, and is it enough? |  | choice | A guild house purchase (parent 0x39) is paid from the amount named by the caller. Otherwise the owner of the target pays from its treasury. |  |
| Selected (returns 0xb) | `0xb` | normal | The method is a candidate: its id and the two request records can be stored on the entity (saved_method, +0x134, +0x14c) for the run callback. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not evaluated | start |  | Purchase request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x00497030` |
| 1 | Rejected (returns 0) | start |  | Purchase request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x00497030` |
| 2 | Selected (returns 0xb) | start |  | Purchase request? | A new evaluation of this method starts for the entity and the previous result is discarded. | `ret = 0` |  | `0x00497030` |
| 3 | Purchase request? | automatic | `arg != 1 \|\| item_type != 2` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `0x0049703c` |
| 4 | Purchase request? | automatic |  | Object can be bought this way? | This test is passed and the evaluation moves on to the next question. |  |  | `0x0049704f` |
| 5 | Object can be bought this way? | automatic | `proto_flag != 0 \|\| proto_kind == 2` | Rejected (returns 0) | This test fails, so the action is not available to the actor this turn. | returns `0` |  | `0x00497067` |
| 6 | Object can be bought this way? | automatic |  | switch (target type) | This test is passed and the evaluation moves on to the next question. |  |  | `0x00497076` |
| 7 | switch (target type) | automatic | `target_type != 1 && target_type != 4 && target_type != 7` | Rejected (returns 0) | The purchase is refused, because the request does not say whether the object is for a room, a building or a person (types 1, 4 and 7). | returns `0` |  | `0x004972a4` |
| 8 | switch (target type) | automatic | `!target_found` | Rejected (returns 0) | The target no longer exists. | returns `0` | `gm_FindRecordById` `gm_SearchTable67` `gm_LookupEntityRecordById` | `0x004970a6` |
| 9 | switch (target type) | automatic | `target_type == 7` | Who pays, and is it enough? | A person receives the object and pays for it. |  | `gm_LookupEntityRecordById` | `0x004972b8` |
| 10 | switch (target type) | automatic | `target_type == 1 && container_kind != 2 && container_kind != 6` | Who pays, and is it enough? | The container is neither a room nor kind 6, so no component rules apply. |  | `gm_FindRecordById` | `0x004970c7` |
| 11 | switch (target type) | automatic |  | Object fits the building? | A room or building is the target, so the building type's component list decides. |  | `gm_FindRecordById` `gm_SearchTable67` | `0x004970cd` |
| 12 | Object fits the building? | automatic | `already_there` | Rejected (returns 0) | The object is already installed. | returns `0` | `gm_QueryEntities` `gm_SearchTable67` | `0x004970e3` |
| 13 | Object fits the building? | automatic | `!listed` | Rejected (returns 0) | This building type cannot hold the object. | returns `0` |  | `0x00497147` |
| 14 | Object fits the building? | automatic | `!prereq_ok` | Rejected (returns 0) | An object this one builds on is still missing. | returns `0` | `gm_QueryEntities` | `0x004971a7` |
| 15 | Object fits the building? | automatic |  | Who pays, and is it enough? | The object fits and its prerequisites are present. |  | `gm_QueryEntities` `gm_SearchTable67` | `0x004972c0` |
| 16 | Who pays, and is it enough? | automatic | `action != 0x39 && !payer_ok` | Rejected (returns 0) | Nobody can be charged for the object. | returns `0` | `gm_ResolveEntityOwnerBuilding` | `0x004972f0` |
| 17 | Who pays, and is it enough? | automatic | `budget < price` | Rejected (returns 0) | The budget does not cover the current price. | returns `0` | `gm_GetSeasonTreasury` `gm_GetSeasonPrice` `gm_ResolveEntityOwnerBuilding` | `0x00497384` |
| 18 | Who pays, and is it enough? | automatic |  | Selected (returns 0xb) | The purchase is offered. item+0x10 is set to 0x39 for a guild purchase and 0 otherwise. | `ret = 0xb`<br>returns `0xb` | `gm_ResolveEntityOwnerBuilding` `gm_GetSeasonTreasury` `gm_GetSeasonPrice` | `0x00497384` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | ai_StartBuyObjekt() | ai_SelectEntityMethod or ai_SelectBestMethod calls the pick callback of this method. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `arg` | input | int | 1 |  | Third argument (request code). Must be 1. |
| `item_type` | input | int | 2 |  | Type byte of the item request. Must be 2. |
| `proto_flag` | input | int | 0 |  | Byte +0x40 of the object prototype. Must be 0. |
| `proto_kind` | input | int | 1 |  | Kind byte of the object prototype. Kind 2 (rooms) is refused here. |
| `target_type` | input | int | 4 | 1 = container object, 4 = building, 7 = entity | Type byte of the target request. |
| `target_found` | input | bool | 1 |  | The record named in the target request exists. |
| `container_kind` | input | int | 2 |  | Target type 1: prototype kind of the container object. |
| `already_there` | input | bool | 0 |  | The target already holds the object. |
| `listed` | input | bool | 1 |  | The building type's component list contains the object (for a container: after the container's own entry). For a container the building it belongs to (gm_SearchTable67 of the container's parent id) must also resolve, otherwise the purchase is refused. |
| `prereq_ok` | input | bool | 1 |  | Both prerequisite objects of the component entry (words at +0xa3 and +0xa5), when set, are present. |
| `action` | input | int | 0 |  | First argument (parent method id). 0x39 means the guild fund pays. |
| `payer_ok` | input | bool | 1 |  | A paying entity resolves: owner of the container, owner slot of the building (not 0xffff), or the named entity. |
| `budget` | input | int | 5000 |  | Payer treasury, or the amount in target+0x10 for parent 0x39, multiplied by the request fraction f when 0 < f < 1. |
| `price` | input | int | 1000 |  | gm_GetSeasonPrice(object id, active town). |
| `ret` | output | int | 0 |  | Return value of ai_StartBuyObjekt. 0 rejects the method. Any other value is the method id that ends up in entity.saved_method. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_StartBuyObjekt` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00497030` | [`ai_StartBuyObjekt.c`](../../../../src/Develop/DieGildeAddOn/game/ai_StartBuyObjekt.c) |

## Notes

- Status is SIZE_MISMATCH in GOLDTL and GOLDDETL. The transitions were read from the GOLDTL disassembly at 0x00497030, which agrees with the control flow of ai_StartBuyObjekt.c:28..167.
