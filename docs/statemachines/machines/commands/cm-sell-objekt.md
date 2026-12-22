# Object sale and transfer (command 0x11)

Generated from [`data/commands/cm-sell-objekt.json`](../../data/commands/cm-sell-objekt.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x11 moves a number of objects of one prototype from a source owner to a target owner and, when a unit price is given, moves credits the other way. Either side may be -1 for 'none'. The handler validates the source, then the target, then the sale limit and capacity, and only then changes anything.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-sell-objekt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 26 |  |

Reviewed: a second reader compared every transition with the code.

![Object sale and transfer (command 0x11)](../../svg/commands/cm-sell-objekt.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Validate source" as s1
    state "Validate target" as s2
    state "Sale limit and capacity" as s3
    state "Take from source" as s4
    state "Give to target" as s5
    state "Done, status 1" as s6
    state "Rejected, returns 1" as s7
    [*] --> s0
    s0 --> s1: exec
    s1 --> s2: [!has_src]
    s1 --> s7: [!src_found]
    s1 --> s7: [!src_owner]
    s1 --> s7: [!obj_found]
    s1 --> s7: [!enough]
    s1 --> s2
    s2 --> s3: [!has_dst]
    s2 --> s7: [!dst_found]
    s2 --> s7: [!storage_room]
    s2 --> s7: [!dst_credits]
    s2 --> s3
    s3 --> s7: [!limit_ok]
    s3 --> s7: [!inv_room]
    s3 --> s4
    s4 --> s5: [!has_src]
    s4 --> s7: [src_emptied && room_kind && !src_is_geb]
    s4 --> s5
    s5 --> s6: [!has_dst]
    s5 --> s6: [dst_has_obj]
    s5 --> s7: [room_kind && !dst_is_geb]
    s5 --> s7: [room_kind && !alloc_ok]
    s5 --> s7: [!alloc_ok]
    s5 --> s6
    s6 --> s0: return
    s7 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No trade is being handled. |  |
| Validate source |  | choice | Checks the seller's side: does the giver exist and hold enough of the ware. |  |
| Validate target |  | choice | Checks the buyer's side: does the receiver exist, has room, and can pay. |  |
| Sale limit and capacity |  | choice | Checks rules that concern both sides: how much a storage may sell and how much a character can carry. |  |
| Take from source |  | choice | The wares leave the seller and the seller is paid. Decrements the source count. A count of 0 removes the object. With a price, credits are added to the source owner and its sales statistics are updated. |  |
| Give to target |  | choice | The wares arrive at the buyer and the buyer pays. Adds to the existing object or allocates one. With a price, credits are taken from the target owner. |  |
| Done, status 1 |  | normal | The trade is complete. With a target, the result kind is 3 and the pointer is the target object. |  |
| Rejected, returns 1 |  | normal | The trade does not happen. On the server the reason is logged; the player's request ends as failed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec |  | Validate source | A trade or hand-over command arrives. | `reason = 0` |  | `command.c:3638` |
| 1 | Validate source | automatic | `!has_src` | Validate target | There is no giver: the wares come from nowhere, as when goods are granted. |  |  | `command.c:3730` |
| 2 | Validate source | automatic | `!src_found` | Rejected, returns 1 | The seller does not exist, so there is no trade. | `reason = 1`<br>`ret = 1` |  | `command.c:3654` |
| 3 | Validate source | automatic | `!src_owner` | Rejected, returns 1 | The ware to sell belongs to nobody. | `reason = 2`<br>`ret = 1` |  | `command.c:3681` |
| 4 | Validate source | automatic | `!obj_found` | Rejected, returns 1 | The giver does not have this ware. | `reason = 3`<br>`ret = 1` |  | `command.c:3698` |
| 5 | Validate source | automatic | `!enough` | Rejected, returns 1 | The giver has fewer than asked for. Also command.c:3712 for storage sources, which count through gm_GetMsgField. | `reason = 4`<br>`ret = 1` |  | `command.c:3724` |
| 6 | Validate source | automatic |  | Validate target | The seller exists and has enough of the ware. Now the buyer is checked. |  | `gm_GetFieldByType` `gm_ResolveEntityById` `gm_ResolveParentEntity` `gm_ff_Objekt` `gm_GetMsgField` `gm_QueryEntitySum` | `command.c:3730` |
| 7 | Validate target | automatic | `!has_dst` | Sale limit and capacity | There is no receiver: the wares are simply removed, as when goods are consumed. |  |  | `command.c:3802` |
| 8 | Validate target | automatic | `!dst_found` | Rejected, returns 1 | The receiver does not exist. | `reason = 5`<br>`ret = 1` |  | `command.c:3746` |
| 9 | Validate target | automatic | `!storage_room` | Rejected, returns 1 | The receiver's Lager (storage) is full. | `reason = 6`<br>`ret = 1` |  | `command.c:3772` |
| 10 | Validate target | automatic | `!dst_credits` | Rejected, returns 1 | The receiver cannot afford the price. | `reason = 7`<br>`ret = 1` |  | `command.c:3798` |
| 11 | Validate target | automatic |  | Sale limit and capacity | The receiver's side is fine. |  | `gm_GetFieldByType` `gm_ResolveEntityById` `gm_eval_SlotVoll` `gm_ResolveParentEntity` `gm_ff_Objekt` `gm_QueryEntitySum` | `command.c:3802` |
| 12 | Sale limit and capacity | automatic | `!limit_ok` | Rejected, returns 1 | The storage would sell more than its Verkaufslimit (sale limit) allows. | `reason = 8`<br>`ret = 1` |  | `command.c:3817` |
| 13 | Sale limit and capacity | automatic | `!inv_room` | Rejected, returns 1 | The receiving character cannot carry any of this ware. | `reason = 9`<br>`ret = 1` | `gm_CheckInventoryCapacity` | `command.c:3834` |
| 14 | Sale limit and capacity | automatic |  | Take from source | All checks passed. From here on the world changes. For a character target the amount was cut to what fits in his inventory (command.c:3832), so he may receive and pay for fewer pieces than requested. |  | `gm_ResolveParentEntity` `gm_GetMsgField` `compute_size` `gm_CheckInventoryCapacity` `gm_FindSlotById` | `command.c:3852` |
| 15 | Take from source | automatic | `!has_src` | Give to target | Nothing to take, there is no giver. |  |  | `command.c:3901` |
| 16 | Take from source | automatic | `src_emptied && room_kind && !src_is_geb` | Rejected, returns 1 | The last piece of a room-bound item left a giver that is not a building. This is an inconsistent state and the command stops. | `reason = 10`<br>`ret = 1` |  | `command.c:3868` |
| 17 | Take from source | automatic |  | Give to target | The giver's stock is reduced and the proceeds are credited. |  | `gm_RemoveObjectWrapper` `gm_RemoveObjectByType` `gm_AddObjekt` | `command.c:3875` |
| 18 | Give to target | automatic | `!has_dst` | Done, status 1 | Nothing to give, there is no receiver. | `ret = 0` |  | `command.c:3978` |
| 19 | Give to target | automatic | `dst_has_obj` | Done, status 1 | The receiver already has a stack of this ware, which grows. | `ret = 0` | `gm_SubObjekt` | `command.c:3902` |
| 20 | Give to target | automatic | `room_kind && !dst_is_geb` | Rejected, returns 1 | A room-bound item cannot go to a receiver that is not a building. | `reason = 12`<br>`ret = 1` |  | `command.c:3927` |
| 21 | Give to target | automatic | `room_kind && !alloc_ok` | Rejected, returns 1 | The room for the item could not be created. | `reason = 11`<br>`ret = 1` |  | `command.c:3917` |
| 22 | Give to target | automatic | `!alloc_ok` | Rejected, returns 1 | The new stack could not be created. | `reason = 13`<br>`ret = 1` |  | `command.c:3940` |
| 23 | Give to target | automatic |  | Done, status 1 | The receiver gets a new stack and pays. | `ret = 0` | `gm_AllocRaum` `gm_AllocObjekt` `gm_SubObjekt` | `command.c:3956` |
| 24 | Done, status 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `command.c:3986` |
| 25 | Rejected, returns 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `command.c:3654` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | handler called | The command reaches the front of the execute queue and its handler is called. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_src` | input | bool | 1 |  | Source id at +0x14 is not -1. |
| `has_dst` | input | bool | 1 |  | Target id at +0x10 is not -1. |
| `src_found` | input | bool | 1 |  | The giver id resolves to a record. |
| `src_owner` | input | bool | 1 |  | A dynamic source object has a parent owner. |
| `obj_found` | input | bool | 1 |  | The prototype is in the source's object list. |
| `enough` | input | bool | 1 |  | The source holds at least the requested amount. |
| `dst_found` | input | bool | 1 |  | The receiver id resolves to a record. |
| `storage_room` | input | bool | 1 |  | gm_eval_SlotVoll leaves room for the amount. |
| `dst_credits` | input | bool | 1 |  | Target owner can pay amount times unit price. |
| `limit_ok` | input | bool | 1 |  | The sale limit test for storage sources passes. |
| `inv_room` | input | bool | 1 |  | For a character target gm_CheckInventoryCapacity returns how many of the ware still fit: all of a category 9 ware; 0 for wares 0x179 and 0x17a, for categories outside its list (8, 0xc, 0x12, 0x19, 0x22, 0x20, 0x27) and, for kinds 6 and 7, for wares in the ahm table; otherwise up to 3 per stack, a new stack only while fewer than 6 other objects are carried. 0 rejects; any other value replaces the amount. |
| `src_emptied` | input | bool | 0 |  | The source count drops to 0. |
| `room_kind` | input | bool | 0 |  | Prototype category 2 or 6, an object that lives in a building. |
| `src_is_geb` | input | bool | 1 |  | The giver is a Gebaeude (building). |
| `dst_is_geb` | input | bool | 1 |  | The receiver is a Gebaeude (building). |
| `dst_has_obj` | input | bool | 0 |  | The target already holds the prototype. |
| `alloc_ok` | input | bool | 1 |  | Creating the room or the new stack of wares succeeded. |
| `reason` | output | int | 0 | 1 = source owner id invalid (log 0x2c05), 2 = source object has no owner (log 0x2c2f), 3 = object not at source (log 0x2c53), 4 = not enough objects at source, 5 = target owner id invalid (log 0x2cdd), 6 = Lager voll, storage full (log 0x2d1b), 7 = not enough credits at target (log 0x2d4f), 8 = Verkaufslimit, sale limit exceeded (log 0x2d79), 9 = target inventory has no room, 10 = source is not a building (log 0x2def), 11 = room allocation failed (log 0x2e39), 12 = target is not a building (log 0x2e45), 13 = object allocation failed (log 0x2e5d) | Why the command was rejected. Numbers are for this page only. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExSellObjekt` | C source | NEAR_MATCHING | SERVER `0x1000d930` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ChkSellObjekt` | C source | EXACT | SERVER `0x1000cbd0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- The transitions follow the server body, which is EXACT in SERVER. The client twin (command.c:3987-4324) is NEAR_MATCHING in GOLDTL, GOLD and GOLDDETL. Its GOLDTL body (0x004c7c50) was compared with the C by call sequence, log strings, the storage type tests (0x2a, 0x1db, 0x1dc, 0x116, 0x1dd at 0x004c7d1c and 0x004c7ee7) and the statistics fields, and agrees apart from block order: the same tests as the server without log calls, plus, for the local seller from a storage of type 0x2a or 0x116, a status banner with text 0x7c and the voice line RollenKurz_s_01 (0x004c83ae to 0x004c8424, command.c:4301-4316). Register level details of the client twin were not compared.
- With a price, the seller is credited through gm_AddObjekt on source_owner_entity + 2 without a null test (command.c:3875-3877), although a building source with no owner (+0x27 = 0xffff) leaves that pointer 0.
- Rejections 10 to 13 happen after the source was already decremented or credited. The command is not atomic at that point.
- Storage types are object prototypes 0x2a, 0x1db, 0x1dc, 0x116 and 0x1dd. For a source in a storage (command.c:3802-3818) the sale is rejected when stock - reserve < amount, compared unsigned. Stock is the object's count at +0xe, minus 1 for storage types 0x2a, 0x116, 0x1db and 0x1dc (gm_GetMsgField). Reserve is (slot capacity * object field +0x1c) >> 2, so +0x1c holds the kept share in quarters of a slot; it is only tested when nonzero. Slot capacity comes from compute_size (GOLDTL gm_GetStorageSlotCapacity 0x0050dfd0, EXACT) on the storage's level at +0xe: (level + 2) * 5 for type 0x1dd, 80 for level 3, otherwise level * 20. A new stack of item category 0x17 or 0x25 that a human puts into storage 0x2a or 0x116 gets +0x1c = 4, a full slot kept (client body, command.c:4266-4273). A reserve above the stock makes the difference wrap to a large unsigned value, so the test then passes.
- The group check cm_ChkSellObjekt (command.c:2477) repeats the source, storage and credit tests so that a group fails before any member runs. Client check: cm_ChkClientSellObjekt.c.
- Sales into or out of the market types 0x1db and 0x1dc update separate statistics; those lines were not modelled.
