# Objekt (object) record lifecycle

Generated from [`data/game-core/gm-objekt-lifecycle.json`](../../data/game-core/gm-objekt-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md)

Life of one record in lpObjekteINST (0x5008 records of 0x43 bytes). Objekte are goods, rooms, storage areas, carts and other things that hang in a tree below a building, a character slot or another object. The record's type word is 0 while free. Amount changes go through gm_AddObjekt, gm_SubObjekt and gm_SubObjectNoKill.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-objekt-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 4 | 16 | `*(unsigned short*) record (type id, 0 = free)` |

Reviewed: a second reader compared every transition with the code.

![Objekt (object) record lifecycle](../../svg/game-core/gm-objekt-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Free" as s0
    state "Type specific init" as s1
    state "Linked" as s2
    state "Unlinked, type kept" as s3
    [*] --> s0
    s0 --> s0: alloc [!parent_found]
    s0 --> s0: alloc [!slot_free]
    s0 --> s1: alloc
    s0 --> s2: add [parent_found && slot_free]
    s0 --> s2: sub-no-kill [parent_found && slot_free && req != 0]
    s1 --> s2
    s2 --> s2: add
    s2 --> s2: sub [amount ＜ req]
    s2 --> s2: sub [amount - req ＞ 0]
    s2 --> s0: sub
    s2 --> s0: sub-no-kill [amount - req == 0]
    s2 --> s2: sub-no-kill
    s2 --> s0: remove
    s2 --> s3: free-list
    s2 --> s0: wipe
    s3 --> s0: wipe
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free | `0` | initial | Type word is 0. |  |
| Type specific init |  | choice | The object exists and receives the data only its type needs. | [gm_AllocObjekt type specific init](gm-alloc-objekt-type-init.md) |
| Linked |  | normal | Type word set, record linked at the tail of the parent's child list. Fields: +2 object id, +6 parent id, +0xa owner entity id, +0xe amount, +0x12 = 0x64, +0x14 child list head, +0x1c 0x1f bytes of type data, +0x3f next sibling. |  |
| Unlinked, type kept |  | normal | The object no longer lies in any building, cart or pocket, but its record was not given back. gm_FreeObjectListRecursive unlinks the record and its children but leaves the type word set and does not lower gm_ActiveObjectCount. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free | alloc | `!parent_found` | Free | Also when the parent id is -1 or lpObjektePROT is null. Servers log the reason. | `ret = 0` |  | `gm_AllocObjekt:57` |
| 1 | Free | alloc | `!slot_free` | Free | Servers log 'Kein Platz mehr'. | `ret = 0` |  | `gm_AllocObjekt:83` |
| 2 | Free | alloc |  | Type specific init | List head is building +0x5d, object +0x14 or character slot +0x178. The id comes from gm_NextEntityId, which is then incremented. | `amount = req`<br>`count++`<br>`ret = 1` | `gm_ResolveEntityById` `gm_AllocateObjectSlot` | `gm_AllocObjekt:114` |
| 3 | Free | add | `parent_found && slot_free` | Linked | No entry of this type in the parent list: gm_AddObjekt falls through to gm_AllocObjekt. Type 0 is rejected. | `amount = req`<br>`count++`<br>`ret = 1` | `gm_AllocObjekt` | `SERVER.gm_AddObjekt:32` |
| 4 | Free | sub-no-kill | `parent_found && slot_free && req != 0` | Linked | A missing entry is created with amount 0 and then lowered, so the amount goes negative. | `amount = 0 - req`<br>`count++`<br>`ret = 1` | `gm_AllocObjekt` | `gm_SubObjectNoKill:33` |
| 5 | Type specific init | automatic |  | Linked | The object is fully set up and usable. |  |  | `gm_AllocObjekt:321` |
| 6 | Linked | add |  | Linked | The stock of an existing entry grows by the given amount. | `amount += req`<br>`ret = 1` |  | `SERVER.gm_AddObjekt:34` |
| 7 | Linked | sub | `amount < req` | Linked | Not enough stock: nothing is taken and the caller is told so. | `ret = 0` |  | `SERVER.gm_SubObjekt:28` |
| 8 | Linked | sub | `amount - req > 0` | Linked | The stock shrinks and some is left. | `amount -= req`<br>`ret = 1` |  | `SERVER.gm_SubObjekt:31` |
| 9 | Linked | sub |  | Free | The last units are taken and the entry disappears from the store. | `amount = 0`<br>`count--`<br>`ret = 1` | `gm_RemoveObjectByType` | `SERVER.gm_SubObjekt:33` |
| 10 | Linked | sub-no-kill | `amount - req == 0` | Free | The stock reaches exactly zero and the entry disappears. | `amount = 0`<br>`count--`<br>`ret = 1` | `gm_RemoveObjectByType` | `gm_SubObjectNoKill:38` |
| 11 | Linked | sub-no-kill |  | Linked | No lower bound test. The entry survives with a negative amount. | `amount -= req`<br>`ret = 1` |  | `gm_SubObjectNoKill:36` |
| 12 | Linked | remove |  | Free | Children are unlinked first. Returns -1 for an empty list and -2 when the type or id is not in the list. | `amount = 0`<br>`count--` | `gm_FreeObjectListRecursive` `gm_ClearObjektResources` | `gm_RemoveObjectByType:35` |
| 13 | Linked | free-list |  | Unlinked, type kept | The parent's whole inventory is dropped. The record is unlinked but not yet marked free. |  | `gm_ClearObjektResources` | `gm_FreeObjectListRecursive:12` |
| 14 | Linked | wipe |  | Free | The world reset deletes the object. | `amount = 0`<br>`count--` |  | `gm_CleanupObjectEntities:25` |
| 15 | Unlinked, type kept | wipe |  | Free | A record whose parent no longer resolves is cleared directly. The final memset zeroes the whole table in any case. | `amount = 0`<br>`count--` |  | `gm_CleanupObjectEntities:28` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `alloc` | gm_AllocObjekt(parent, type, amount) | A new object is created inside a building, character or other object. |
| `add` | gm_AddObjekt(parent, type, amount) | Goods are added to a store or inventory, for example after production or a purchase. |
| `sub` | gm_SubObjekt(parent, type, amount) | Goods are taken from a store or inventory, for example on a sale or when used up. |
| `sub-no-kill` | gm_SubObjectNoKill(parent, type, amount) | Goods are taken without checking the stock first, the client side variant. |
| `remove` | gm_RemoveObjectByType / gm_RemoveLinkedNodeById | One object is deleted from its parent. |
| `free-list` | gm_FreeObjectListRecursive(parent list) | A whole list of objects is dropped, for example when its building or character goes away. |
| `wipe` | gm_CleanupObjectEntities() | All objects are removed, for example before a new game is loaded. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `parent_found` | input | bool | 1 |  | gm_ResolveEntityById finds the parent id as building, object or character slot. |
| `slot_free` | input | bool | 1 |  | gm_AllocateObjectSlot finds a record with type 0. |
| `req` | input | int | 1 |  | Amount argument of the call. |
| `amount` | internal | int | 0 |  | Record field +0xe. |
| `count` | output | int | 0 |  | gm_ActiveObjectCount contribution of this record. |
| `ret` | output | int | 0 |  | 1 success, 0 failure (pointer results shown as 1). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AllocObjekt` | C source | RELOC | SERVER `0x10016760` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocObjekt` | native disassembly | RELOC | GOLDTL `0x00502fe0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocateObjectSlot` | C source | RELOC | GOLDTL `0x00502e00` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AddObjekt` | C source | RELOC | GOLDTL `0x005037c0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_SubObjekt` | C source | RELOC | SERVER `0x10016de0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_SubObjectNoKill` | C source | RELOC | GOLDTL `0x00503930` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_RemoveObjectByType` | C source | RELOC | GOLDTL `0x00502e30` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_RemoveLinkedNodeById` | C source | RELOC | GOLDTL `0x00502f00` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_FreeObjectListRecursive` | C source | RELOC | GOLDTL `0x00502f80` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_CleanupObjectEntities` | C source | RELOC | GOLDTL `0x005012f0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Sub-machines

- [gm_AllocObjekt type specific init](gm-alloc-objekt-type-init.md): After the common fields are written and the 0x1f data bytes at +0x1c are zeroed, gm_AllocObjekt switches on the object type id to preset the type data. A final test on the prototype kind zeroes the first data dword for kinds 0x17, 0x20 and 0x25.
- [gm_QueryEntities object query iterator](gm-objekt-query-iterator.md): One global iterator over object records. gm_QueryEntities resets the filter globals, parses the tagged arguments, stores the start cursor and returns the first match. gm_NextEntityQueryMatch returns each further match. A new start overwrites a running query, so nested queries are not possible.

## Notes

- The GOLDTL bytes of gm_AllocObjekt at 0x00502fe0 were read: early exits, list append, field stores and both jump tables agree with the C body. The client only cart spawn block is covered in gm-alloc-karren-spawn.
- gm_ClearObjektResources frees the route points at +0x29 of kind 0x1d objects on the clients (rt_FreeRoutePoints). On the servers the body is empty.
- Clients and servers have both functions. gm_SubObjekt: GOLD 0x00500a40, GOLDDE 0x00500a40, GOLDTL 0x00503890, GOLDDETL 0x004eec10, SERVER 0x10016de0 and SERVERDE 0x100155c0. gm_SubObjectNoKill: GOLD 0x00500ae0, GOLDDE 0x00500ae0, GOLDTL 0x00503930, GOLDDETL 0x004eecb0, SERVER 0x10016ea0 and SERVERDE 0x10015660.
- gm_RemoveObjectByType matches on the type word, gm_RemoveLinkedNodeById on the object id at +2. Both set the type to 0 and decrement gm_ActiveObjectCount.
