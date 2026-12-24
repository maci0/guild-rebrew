# Karren (cart) object setup

Generated from [`data/game-core/gm-alloc-karren-spawn.json`](../../data/game-core/gm-alloc-karren-spawn.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Objekt (object) record lifecycle](gm-objekt-lifecycle.md) / [gm_AllocObjekt type specific init](gm-alloc-objekt-type-init.md)

Case 0x134, 0x135, 0x136 of gm_AllocObjekt. Fixes the owner id, finds the building the cart stands in, allocates the cart's load object and, on the clients, creates the puller character and the cart model in the building's scene.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-alloc-karren-spawn)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 9 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Karren (cart) object setup](../../svg/game-core/gm-alloc-karren-spawn.svg)

```mermaid
stateDiagram-v2
    state "Set owner id" as s0
    state "Walk up to building" as s1
    state "Alloc load object 0x1dd" as s2
    state "Select building scene" as s3
    state "Create puller character" as s4
    state "Create cart model" as s5
    state "Set visibility and location" as s6
    state "Endless walk" as s7
    state "Break" as s8
    [*] --> s0
    s0 --> s1: step
    s1 --> s7: step [char_ancestor]
    s1 --> s2: step
    s2 --> s3: step [is_client]
    s2 --> s8: step [!is_client]
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step
    s6 --> s8: step
    s7 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Set owner id |  | initial | The cart is given to its owner. +0xa becomes the entity id of the building's slot (+0x27), of the parent object's resolved owner, or of the character slot. |  |
| Walk up to building |  | normal | Follows parent ids (+6) through objects until a building record resolves or an id resolves to nothing. A character slot as ancestor does not advance the walk id, so the loop never ends. |  |
| Alloc load object 0x1dd |  | normal | The cart gets its load space, larger for larger carts. Child object 0x1dd gets amount type - 0x133 (1, 2, 3 for the small, medium and large cart) and the same value in its byte +0x1c. On the cart itself byte +0x28 = 0, +0x31 = 2 and +0x1c = building id or -1. |  |
| Select building scene |  | normal | Client. Scene slot from init_AllocateGebaeudeSceneSlot when the building passes gm_CheckEntityType, else 0. |  |
| Create puller character |  | normal | Client. Position from the scene node 'dummy_TRANSPORTER' or the building node. Types 0x134 and 0x135 pick one of arbeiter_KARREN, holzfaeller_KARREN, handwerker_KARREN by gm_RandomMod(3). Type 0x136 uses pferd_PFERD. Motion 'bewegung/karren_ziehen' is preloaded and the scene node is named sp_<object id>. |  |
| Create cart model |  | normal | Client. ob_KARREN_klein, ob_KARREN_mittel or ob_KARREN_GROSS, attached with ch_AttachTransport. For an owner slot in state 5, 6 or 7 with a colour index at +0x54 the texture set index is that byte + 0x67. |  |
| Set visibility and location |  | normal | Client. Inside a non indoor type building the puller is hidden. Model +0x2c is the building id for indoor types, else -1. +0x30 is -1. |  |
| Endless walk |  | final | The walk resolves the same character id again and again. The servers log 'Karren in Spieler erzeugt?!?' on every pass; the clients loop silently. The game hangs. |  |
| Break |  | final | The cart exists as an object and, on the clients, as a visible puller with a cart in the scene. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Set owner id | step |  | Walk up to building | The cart is credited to the dynasty that owns the building or object it was created in. |  | `gm_ResolveParentEntity` | `gm_AllocObjekt:159` |
| 1 | Walk up to building | step | `char_ancestor` | Endless walk | A cart created under a character: the walk id is not changed for a character slot and the loop repeats forever. |  | `gm_ResolveEntityById` | `gm_AllocObjekt:177` |
| 2 | Walk up to building | step |  | Alloc load object 0x1dd | The game finds the building the cart stands in, so the cart knows its home. If an id resolves to nothing the walk stops and the cart's +0x1c is -1. |  | `gm_ResolveEntityById` | `gm_AllocObjekt:170` |
| 3 | Alloc load object 0x1dd | step | `is_client` | Select building scene | The cart gets its load space. Small, medium and large carts get capacity 1, 2 or 3. The client then builds the visible cart. | `load_amount = type - 0x133` | `gm_AllocObjekt` | `gm_AllocObjekt:196` |
| 4 | Alloc load object 0x1dd | step | `!is_client` | Break | The cart gets its load space. Servers have no scene, so they are done. | `load_amount = type - 0x133` | `gm_AllocObjekt` | `gm_AllocObjekt:196` |
| 5 | Select building scene | step |  | Create puller character | The client switches to the scene the cart will appear in: the building's interior or the town. |  | `gm_StartFilteredEntitySearch` `gm_CheckEntityType` `init_AllocateGebaeudeSceneSlot` `d3_SelectSceneContext` | `0x005032db` |
| 6 | Create puller character | step |  | Create cart model | The puller appears at the building's transporter spot: a random worker type for hand carts, a horse for the large cart. |  | `d3_FindSceneObject` `d3_TransformPoint` `gm_RandomMod` `ch_CreateAtPosition` `ch_PreloadCharacterMotions` `d3_BindEntitySceneObject` | `0x00503337` |
| 7 | Create cart model | step |  | Set visibility and location | The cart model matching the size is attached to the puller and coloured in the owner's dynasty colour. |  | `d3_CreateSceneModelObject` `ch_AttachTransport` `SelectTextureSet` `d3_BindEntitySceneObject` | `0x0050341a` |
| 8 | Set visibility and location | step |  | Break | A cart inside a normal building is hidden until it leaves. The previous scene is restored. | `visible = !in_building \|\| indoor_type` | `gm_CheckEntityType` `ch_SetVisible` `d3_SelectSceneContext` | `0x00503532` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | next step | One step of the routine. The code runs all steps in one call, the event only lets the simulator walk them. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `type` | input | int | 308 | 308..310 | 0x134 small, 0x135 medium, 0x136 large. |
| `is_client` | input | bool | 1 |  | Client build (not REBREW_SERVER). |
| `in_building` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, parent id) finds a building, that is the cart's direct parent is a building record. When it is not, the client reads field +0x61 of a null record (gm_AllocObjekt:213, 0x00503333). |
| `char_ancestor` | input | bool | 0 |  | The walk up the parent ids meets an id that gm_ResolveEntityById resolves to a character slot. |
| `indoor_type` | input | bool | 0 |  | gm_CheckEntityType(building) is true. |
| `load_amount` | output | int | 0 |  | Amount of the 0x1dd child object. |
| `visible` | output | bool | 1 |  | Puller character visible. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AllocObjekt` | C source | RELOC | SERVER `0x10016760` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocObjekt` | native disassembly | RELOC | GOLDTL `0x00502fe0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Notes

- The client steps were read from the GOLDTL bytes (0x005032db..0x00503583). Call order and string arguments match the C body at gm_AllocObjekt:203-297. The exact flag bits set on the cart model (gm_AllocObjekt:258-264, different for GOLD) were not rechecked against the bytes.
- GOLD uses d3_FindSceneObject and d3_CreateSceneModelObject and binds through a raw function address (the OBJ_ macros above gm_AllocKarren).
