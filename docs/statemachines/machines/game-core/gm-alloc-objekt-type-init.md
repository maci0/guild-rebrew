# gm_AllocObjekt type specific init

Generated from [`data/game-core/gm-alloc-objekt-type-init.json`](../../data/game-core/gm-alloc-objekt-type-init.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Objekt (object) record lifecycle](gm-objekt-lifecycle.md)

After the common fields are written and the 0x1f data bytes at +0x1c are zeroed, gm_AllocObjekt switches on the object type id to preset the type data. A final test on the prototype kind zeroes the first data dword for kinds 0x17, 0x20 and 0x25.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-alloc-objekt-type-init)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 11 | 18 |  |

Reviewed: a second reader compared every transition with the code.

![gm_AllocObjekt type specific init](../../svg/game-core/gm-alloc-objekt-type-init.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Common fields written" as s0
    state "0x12c" as s1
    state "0x12d" as s2
    state "0xb8" as s3
    state "0x134..0x136 Karren (cart)" as s4
    state "0x15e, 0x160" as s5
    state "0x174, 0x176" as s6
    state "0x24b, 0x256, 0x266" as s7
    state "default" as s8
    state "Kind fix-up" as s9
    state "Return record" as s10
    [*] --> s0
    s0 --> s1: dispatch [type == 0x12c]
    s0 --> s2: dispatch [type == 0x12d]
    s0 --> s3: dispatch [type == 0xb8]
    s0 --> s4: dispatch [type ≥ 0x134 && type ≤ 0x136]
    s0 --> s5: dispatch [type == 0x15e || type == 0x160]
    s0 --> s6: dispatch [type == 0x174 || type == 0x176]
    s0 --> s7: dispatch [type == 0x24b || type == 0x256 || type == 0x266]
    s0 --> s8: dispatch
    s1 --> s9
    s2 --> s9
    s3 --> s9
    s4 --> s9
    s5 --> s9
    s6 --> s9
    s7 --> s9
    s8 --> s9
    s9 --> s10: [kind == 0x17 || kind == 0x20 || kind == 0x25]
    s9 --> s10
    s10 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Common fields written |  | initial | extra = record + 0x1c, 0x1f bytes zeroed. |  |
| 0x12c | `0x12c` | normal | Object 0x12c: three empty selections (-1) and a year stamp of last year. What the object is cannot be told from this file. |  |
| 0x12d | `0x12d` | normal | Object 0x12d: four empty selections (-1). What the object is cannot be told from this file. |  |
| 0xb8 | `0xb8` | normal | Object 0xb8 starts with the value 6 in its first data byte. The meaning of the 6 is unknown here. |  |
| 0x134..0x136 Karren (cart) | `0x134` | normal | Small, medium and large cart. | [Karren (cart) object setup](gm-alloc-karren-spawn.md) |
| 0x15e, 0x160 | `0x15e` | normal | Objects 0x15e and 0x160 start with 15 in their second data field. Both are market products in gm_ProducerInitDataTable, the meaning of the 15 is unknown here. |  |
| 0x174, 0x176 | `0x174` | normal | Objects 0x174 and 0x176 start with 6 in their second data field. Both are market products in gm_ProducerInitDataTable, the meaning of the 6 is unknown here. |  |
| 0x24b, 0x256, 0x266 | `0x24b` | normal | Objects 0x24b, 0x256 and 0x266 have their first two data fields cleared explicitly. |  |
| default |  | normal | All other objects keep zeroed type data. |  |
| Kind fix-up |  | choice | A last rule that depends on the prototype kind, not the type id. |  |
| Return record |  | final | The object is ready and its record is returned to the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Common fields written | dispatch | `type == 0x12c` | 0x12c | The object is of type 0x12c and gets its empty selections and year stamp. | `f1c = -1`<br>`f20 = -1`<br>`f24 = -1`<br>`f28 = year - 1` |  | `gm_AllocObjekt:141` |
| 1 | Common fields written | dispatch | `type == 0x12d` | 0x12d | The object is of type 0x12d and gets its empty selections. | `f1c = -1`<br>`f20 = -1`<br>`f24 = -1`<br>`f28 = -1` |  | `gm_AllocObjekt:147` |
| 2 | Common fields written | dispatch | `type == 0xb8` | 0xb8 | The object is of type 0xb8 and starts with the value 6 in its first data byte (+0x1c). The meaning is unknown. | `f1c = 6` |  | `gm_AllocObjekt:153` |
| 3 | Common fields written | dispatch | `type >= 0x134 && type <= 0x136` | 0x134..0x136 Karren (cart) | The object is a cart (Karren). It is tied to its building and gets a load object and, on clients, a visible model. | `f1c = building_id`<br>`f24 = 0` | `gm_ResolveParentEntity` `gm_ResolveEntityById` `gm_AllocObjekt` | `gm_AllocObjekt:156` |
| 4 | Common fields written | dispatch | `type == 0x15e \|\| type == 0x160` | 0x15e, 0x160 | The object is of type 0x15e or 0x160. | `f20 = 0xf` |  | `gm_AllocObjekt:300` |
| 5 | Common fields written | dispatch | `type == 0x174 \|\| type == 0x176` | 0x174, 0x176 | The object is of type 0x174 or 0x176. | `f20 = 6` |  | `gm_AllocObjekt:304` |
| 6 | Common fields written | dispatch | `type == 0x24b \|\| type == 0x256 \|\| type == 0x266` | 0x24b, 0x256, 0x266 | The object is of type 0x24b, 0x256 or 0x266. | `f1c = 0`<br>`f20 = 0` |  | `gm_AllocObjekt:308` |
| 7 | Common fields written | dispatch |  | default | No special setup for this type. |  |  | `gm_AllocObjekt:314` |
| 8 | 0x12c | automatic |  | Kind fix-up | The case is finished and control leaves the switch. |  |  | `gm_AllocObjekt:146` |
| 9 | 0x12d | automatic |  | Kind fix-up | The case is finished and control leaves the switch. |  |  | `gm_AllocObjekt:152` |
| 10 | 0xb8 | automatic |  | Kind fix-up | The case is finished and control leaves the switch. |  |  | `gm_AllocObjekt:155` |
| 11 | 0x134..0x136 Karren (cart) | automatic |  | Kind fix-up | The case is finished and control leaves the switch. |  |  | `gm_AllocObjekt:299` |
| 12 | 0x15e, 0x160 | automatic |  | Kind fix-up | The case is finished and control leaves the switch. |  |  | `gm_AllocObjekt:303` |
| 13 | 0x174, 0x176 | automatic |  | Kind fix-up | The case is finished and control leaves the switch. |  |  | `gm_AllocObjekt:307` |
| 14 | 0x24b, 0x256, 0x266 | automatic |  | Kind fix-up | The case is finished and control leaves the switch. |  |  | `gm_AllocObjekt:313` |
| 15 | default | automatic |  | Kind fix-up | The case is finished and control leaves the switch. |  |  | `gm_AllocObjekt:315` |
| 16 | Kind fix-up | automatic | `kind == 0x17 \|\| kind == 0x20 \|\| kind == 0x25` | Return record | Objects of kind 0x17, 0x20 and 0x25 always start with a zero first data field, overriding the switch. Kinds 0x17 and 0x25 are the ones the storage code counts as products. | `f1c = 0` |  | `gm_AllocObjekt:318` |
| 17 | Kind fix-up | automatic |  | Return record | Other kinds keep what the switch set. |  |  | `gm_AllocObjekt:321` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `dispatch` | switch (type) | gm_AllocObjekt reaches its switch on the object type id. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `type` | input | int | 300 |  | Object type id (index into lpObjektePROT). |
| `kind` | input | int | 0 |  | Prototype kind byte lpObjektePROT[type].kind. |
| `year` | input | int | 0 |  | gm_CurrentYear. |
| `building_id` | input | int | -1 |  | Id of the building found by walking up the parent chain, or -1. |
| `f1c` | output | int | 0 |  | Data dword at +0x1c. |
| `f20` | output | int | 0 |  | Data dword at +0x20. |
| `f24` | output | int | 0 |  | Data dword at +0x24. |
| `f28` | output | int | 0 |  | Data dword at +0x28. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AllocObjekt` | C source | RELOC | SERVER `0x10016760` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocObjekt` | native disassembly | RELOC | GOLDTL `0x00502fe0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Sub-machines

- [Karren (cart) object setup](gm-alloc-karren-spawn.md): Case 0x134, 0x135, 0x136 of gm_AllocObjekt. Fixes the owner id, finds the building the cart stands in, allocates the cart's load object and, on the clients, creates the puller character and the cart model in the building's scene.

## Notes

- Native check on GOLDTL: type 0x160 is tested directly at 0x00503183. Types 0xb8..0x15e go through the byte map at 0x0050360c and the jump table at 0x005035f4, types 0x174..0x266 through the byte map at 0x005036c0 and the jump table at 0x005036b4. The case sets and stores equal the C switch. The kind fix-up is at 0x005035c1.
- The meaning of the individual type ids other than the carts is not visible in this file, so states are labelled by value.
