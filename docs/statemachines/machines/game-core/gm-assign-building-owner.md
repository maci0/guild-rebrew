# gm_AssignBuildingOwner steps

Generated from [`data/game-core/gm-assign-building-owner.json`](../../data/game-core/gm-assign-building-owner.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Gebaeude (building) record lifecycle](gm-gebaeude-lifecycle.md)

Binds a building to an owner and a character slot. It updates the slot's residence pointer, releases the master figure of the building, re-owns the building's carts and, on the clients, updates production settings, cart textures and the ownership pennant.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-assign-building-owner)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![gm_AssignBuildingOwner steps](../../svg/game-core/gm-assign-building-owner.svg)

```mermaid
stateDiagram-v2
    state "Write owner field" as s0
    state "Move production settings" as s1
    state "Clear old slot's residence pointer" as s2
    state "Update residence pointer" as s3
    state "Release master figure" as s4
    state "Re-own carts" as s5
    state "Update pennant" as s6
    state "Returned" as s7
    [*] --> s0
    s0 --> s7: step [!has_slot]
    s0 --> s1: step [is_client]
    s0 --> s2: step [!is_client]
    s1 --> s2: step
    s2 --> s3: step [is_residence]
    s2 --> s4: step [!is_residence]
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step [is_client]
    s5 --> s7: step [!is_client]
    s6 --> s7: step
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Write owner field |  | initial | The routine writes +0x25. GoldTL uses the slot argument at this offset. The server body uses the owner argument. |  |
| Move production settings |  | normal | Client only, when the slot changes: hp_RemoveProdEntry(building id) if the old slot's state byte is 6, hp_AddProdSetting(building) if the new slot's state byte is 6. |  |
| Clear old slot's residence pointer |  | normal | If the old slot's +0x170 points at this building it is zeroed. Then +0x27 = slot. |  |
| Update residence pointer |  | normal | Category 2 only. The slot's +0x170 takes this building when it is empty or its building has a prototype index less than or equal to this one. The client first calls gm_UpdateResidenceOwnerDecor. |  |
| Release master figure |  | normal | When the new slot's state byte is 6 or 7 and a figure working here is found (gm_FindEntityByOwner on the servers, gm_FindBuildingOwner on the clients): byte +0x165 = 0, flags +0x1b4 lose bit 0 (the master stops running the business, see character-script-flag), and for categories 5 and 9 the workplace pointer +0x16c is zeroed. |  |
| Re-own carts |  | normal | Every object of prototype kind 0x1d whose +0x1c is this building's id gets the new slot's entity id at +0xa, as does its first child. The client also selects the cart model's texture set from the slot's colour (+0x54 - 0x599 for states 5, 6, 7, else 0). |  |
| Update pennant |  | normal | Client only. The old pennant nodes are destroyed. A new one is created when the slot is not the town entity, the building is placed and the slot state is 5, 6 or 7. |  |
| Returned |  | final | The building belongs to its new owner and all dependent data follows. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Write owner field | step | `!has_slot` | Returned | With slot 0xffff, the function returns after writing +0x25. GoldTL leaves +0x27 untouched and has written 0xffff to +0x25. |  |  | `0x005059e1` |
| 1 | Write owner field | step | `is_client` | Move production settings | Clients also keep the player's production settings list in step with ownership. |  |  | `spiel.c:3747` |
| 2 | Write owner field | step | `!is_client` | Clear old slot's residence pointer | Servers have no production settings list. |  |  | `spiel.c:3580` |
| 3 | Move production settings | step |  | Clear old slot's residence pointer | A building leaving the local player's hands drops out of the production overview, one coming in is added. |  | `hp_RemoveProdEntry` `hp_AddProdSetting` | `spiel.c:3755` |
| 4 | Clear old slot's residence pointer | step | `is_residence` | Update residence pointer | The building is a residence, so it may become the owner's main residence. |  |  | `spiel.c:3759` |
| 5 | Clear old slot's residence pointer | step | `!is_residence` | Release master figure | Workshops and other buildings do not affect the owner's residence. |  |  | `spiel.c:3768` |
| 6 | Update residence pointer | step |  | Release master figure | The owner's main residence is the residence with the highest prototype index, so a better house replaces a worse one. | `best_set = !current_better` | `gm_UpdateResidenceOwnerDecor` | `spiel.c:3762` |
| 7 | Release master figure | step |  | Re-own carts | The master who ran the building is released from duty when a player dynasty takes over. |  | `gm_FindBuildingOwner` `gm_FindEntityByOwner` | `spiel.c:3779` |
| 8 | Re-own carts | step | `is_client` | Update pennant | Carts based at this building now belong to the new owner and are repainted in the owner's colour. |  | `d3_SelectSceneContext` `ch_EnsureCharacterMeshes` `SelectTextureSet` | `spiel.c:3806` |
| 9 | Re-own carts | step | `!is_client` | Returned | Carts based at this building now belong to the new owner. |  |  | `spiel.c:3616` |
| 10 | Update pennant | step |  | Returned | The building's old pennant is always removed. A new pennant in the owner's colours is raised only for a placed building owned by a slot in state 5, 6 or 7 that is not the town entity (gm_CityEntity). The model approximates the state test with slot_is_dynasty and does not model the town entity test. | `pennant = placed && slot_is_dynasty` | `d3_DestroyEntityWimpelNodes` `d3_CreateEntityFlagPennant` | `spiel.c:3807` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | next step | One step of the routine. The code runs all steps in one call, the event only lets the simulator walk them. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_slot` | input | bool | 1 |  | The slot argument is not 0xffff. |
| `is_client` | input | bool | 1 |  | Client build. |
| `is_residence` | input | bool | 0 |  | Prototype category is 2. |
| `slot_is_dynasty` | input | bool | 0 |  | State byte of the new slot is 6 or 7. |
| `current_better` | input | bool | 0 |  | The slot already has a residence with a higher prototype index. |
| `placed` | input | bool | 1 |  | Building field +0x61 (scene object) is set. |
| `best_set` | output | bool | 0 |  | The slot's residence pointer (+0x170) now points at this building. |
| `pennant` | output | bool | 0 |  | An ownership pennant (Wimpel) was created. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AssignBuildingOwner` | C source | RELOC | GOLDTL `0x005059b0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AssignBuildingOwner` | C source | RELOC | SERVER `0x10017b00` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Findings

Native code differs from the recovered C source here.

- spiel.c:3762 writes the second argument to +0x25. GoldTL loads the third argument at 0x005059dc and stores its low word at 0x005059e1. The same slot argument goes to +0x27 at 0x00505a68 when it is not 0xffff.

## Notes

- Server body: spiel.c:3567..3571. Client body: spiel.c:3731..3772. The server has no production setting, texture or pennant step.
