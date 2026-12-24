# Production step (command 0x12)

Generated from [`data/commands/cm-prod-objekt.json`](../../data/commands/cm-prod-objekt.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x12 produces goods in a storage (Lager). The requested count is cut down to what the raw materials and the free storage space allow, the materials are consumed, the product is added and the owner's statistics are updated.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-prod-objekt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Production step (command 0x12)](../../svg/commands/cm-prod-objekt.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Resolve storage and owner" as s1
    state "Limit the count" as s2
    state "Consume raw materials" as s3
    state "Add product" as s4
    state "Produced, status 1" as s5
    state "Rejected, returns 1" as s6
    [*] --> s0
    s0 --> s1: exec
    s1 --> s6: [!lager_found]
    s1 --> s6: [!lager_type_ok]
    s1 --> s6: [!has_owner]
    s1 --> s2
    s2 --> s6: [qty == 0]
    s2 --> s3
    s3 --> s6: [material_gone]
    s3 --> s4
    s4 --> s6: [!alloc_ok]
    s4 --> s5
    s5 --> s0: return
    s6 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No production command is being handled. |  |
| Resolve storage and owner |  | choice | Finds the workshop storage and its owner. |  |
| Limit the count |  | choice | Works out how many units can really be made with the materials and space at hand. |  |
| Consume raw materials |  | choice | Takes the raw materials out of the storage. |  |
| Add product |  | choice | Puts the finished goods into the storage. |  |
| Produced, status 1 |  | normal | The goods are in the storage and the owner's production figures are updated. |  |
| Rejected, returns 1 |  | normal | Nothing was produced. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec |  | Resolve storage and owner | A workshop finishes a production cycle and asks for the goods. | `kind = 0` |  | `SERVER.cm_ExProdObjekt:18` |
| 1 | Resolve storage and owner | automatic | `!lager_found` | Rejected, returns 1 | The storage does not exist. Log: "cm_ExProdObjekt() Invalid 'lager_id'". | `ret = 1` |  | `SERVER.cm_ExProdObjekt:28` |
| 2 | Resolve storage and owner | automatic | `!lager_type_ok` | Rejected, returns 1 | The target is not a production storage. | `ret = 1` |  | `SERVER.cm_ExProdObjekt:37` |
| 3 | Resolve storage and owner | automatic | `!has_owner` | Rejected, returns 1 | The storage belongs to nobody, so nothing is produced there. | `ret = 1` |  | `SERVER.cm_ExProdObjekt:47` |
| 4 | Resolve storage and owner | automatic |  | Limit the count | The storage and owner are valid. A material missing from the storage makes the count 0. | `qty = min(want, min(by_materials, by_space))` | `cm_ResolveSpecialEntityId` `gm_ResolveEntityById` `gm_ResolveParentEntity` `gm_QueryEntities` `gm_GetMsgField` `gm_eval_SlotVoll` | `SERVER.cm_ExProdObjekt:54` |
| 5 | Limit the count | automatic | `qty == 0` | Rejected, returns 1 | Raw materials or space allow not even one unit. Log: 'Nicht genuegend Rohstoffe' (not enough raw materials). | `kind = 8`<br>`ret = 1` |  | `SERVER.cm_ExProdObjekt:90` |
| 6 | Limit the count | automatic |  | Consume raw materials | At least one unit can be made. |  |  | `SERVER.cm_ExProdObjekt:94` |
| 7 | Consume raw materials | automatic | `material_gone` | Rejected, returns 1 | A raw material that was counted a moment ago is gone. Log: 'Rohstoff verschwunden' (raw material vanished). The first pass already set the count to 0 for a missing material, so this is reached only when the recipe names the same prototype twice and an earlier slot used it up and removed it. The materials of earlier slots stay consumed. | `kind = 8`<br>`ret = 1` |  | `SERVER.cm_ExProdObjekt:107` |
| 8 | Consume raw materials | automatic |  | Add product | The raw materials are used up and the finished goods can be stored. |  | `gm_QueryEntities` `gm_FindSlotById` `gm_RemoveObjectByType` | `SERVER.cm_ExProdObjekt:119` |
| 9 | Add product | automatic | `!alloc_ok` | Rejected, returns 1 | The product could not be created although the materials are already used up. | `kind = 6`<br>`ret = 1` |  | `SERVER.cm_ExProdObjekt:134` |
| 10 | Add product | automatic |  | Produced, status 1 | The product is added and valued for the statistics. | `kind = 3`<br>`ret = 0` | `gm_QueryEntities` `gm_AllocObjekt` `eval_ObjektPreis2Credits` `gm_EntityAccumulate` `gm_FindSlotById` `gm_GetEntityTableEntry` | `SERVER.cm_ExProdObjekt:157` |
| 11 | Produced, status 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `SERVER.cm_ExProdObjekt:161` |
| 12 | Rejected, returns 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `SERVER.cm_ExProdObjekt:28` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | handler called | The command reaches the front of the execute queue and its handler is called. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `lager_found` | input | bool | 1 |  | The Lager (storage) id resolves to an object. |
| `lager_type_ok` | input | bool | 1 |  | Storage prototype is 0x2a or 0x116. |
| `has_owner` | input | bool | 1 |  | The storage belongs to an owner record. |
| `want` | input | int | 4 | 0..1000 | Requested count at +0x16. |
| `by_materials` | input | int | 4 | 0..1000 | Count the scarcest raw material allows. |
| `by_space` | input | int | 4 | 0..1000 | Count the free storage space allows. |
| `material_gone` | input | bool | 0 |  | A raw material disappeared between the two passes. |
| `alloc_ok` | input | bool | 1 |  | Creating the product object succeeded. |
| `qty` | output | int | 0 |  | Count actually produced. |
| `kind` | output | int | 0 |  | Result byte 1: 8 for missing materials, 6 for a failed allocation, 3 on success. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExProdObjekt` | C source | RELOC | SERVER `0x1000e140` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- The recipe is the item definition of the product: up to four material prototypes with per unit amounts, and an output count per unit at +0x36 (SERVER.cm_ExProdObjekt:49-76).
- An allocation failure happens after the materials were consumed.
- Client handler: the client branch of cm_ExProdObjekt in command.c (GOLDTL 0x004c8460), not a candidate of this slice.
