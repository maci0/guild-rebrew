# gm_AllocGebaeude setup sequence

Generated from [`data/game-core/gm-alloc-gebaeude-sequence.json`](../../data/game-core/gm-alloc-gebaeude-sequence.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Gebaeude (building) record lifecycle](gm-gebaeude-lifecycle.md)

Steps gm_AllocGebaeude runs on a free building record: common defaults, on the clients a name pick, the walk over the prototype's component list, the interior object id, the per type init switch and finally worker limits and starting goods.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-alloc-gebaeude-sequence)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![gm_AllocGebaeude setup sequence](../../svg/game-core/gm-alloc-gebaeude-sequence.svg)

```mermaid
stateDiagram-v2
    state "Find free record" as s0
    state "Common defaults" as s1
    state "Pick building name" as s2
    state "Walk component list" as s3
    state "Set interior object id" as s4
    state "Per type init" as s5
    state "Worker limits and starting goods" as s6
    state "Record returned" as s7
    state "Null returned" as s8
    [*] --> s0
    s0 --> s8: step [!has_tables || !slot_free]
    s0 --> s1: step
    s1 --> s2: step [is_client]
    s1 --> s3: step [!is_client]
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step
    s6 --> s7: step
    s7 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Find free record |  | initial | A new building is requested, for example when a map is set up or a player builds. The game first needs a free building record. |  |
| Common defaults |  | normal | id = next id (gm_NextObjectId on the servers, gm_NextEntityId on the clients), counter incremented. +0x25 and +0x27 = owner. +0x39 = 0x7d00, +0x3d = 100, +0x41 = 2, +0x45 = 100, +0x49 = 1.0f, +0x5c = 100, +0x95 = -1, +0xa5 = -1, +0x99 \|= 1. +0x65..+0x94 zeroed. The client header names these ai_budget_allowance, wage_percent, work_intensity_level, goods_price_percent, trade_price_multiplier, condition_percent and smoke_script_id. |  |
| Pick building name |  | normal | Client only. Copies the default name of the prototype's name row when the row's first alias is not empty, otherwise leaves the name empty (0x00504545). Then collects the row's twelve alias names that no existing building uses and are shorter than 0x20, and picks one by gm_RandomMod(n). Longer names only format 'Building name too long: %s'. |  |
| Walk component list |  | normal | The building gets its rooms and furnishings as listed in its prototype. | [Component walk room flag](gm-alloc-gebaeude-room-mode.md) |
| Set interior object id |  | normal | The game decides which room of the building counts as its inside. Field +0x29 first gets the type id of the first kind 2 object that is not 0xfd, then the result of gm_SetupEntityQuery when that is non-null. Buildings for which gm_CheckEntityType is true also get +0x30 = 0x1388. |  |
| Per type init |  | normal | The building gets the data only its kind needs, for example the graves of a graveyard or the plant map of planting plots. | [gm_AllocGebaeude per type init](gm-alloc-gebaeude-type-init.md) |
| Worker limits and starting goods |  | normal | Prototype index 0x26 forces +0x29 = 0x10e. gm_SetBuildingWorkerLimits copies the prototype's slot limits (+0x23d, +0x23e, +0x23f) into the 0x2a and 0x116 storage objects. The starting goods come from gm_AllocBuildingDefaults on the servers and gm_InitBuildingStartingGoods on the clients. |  |
| Record returned |  | final | The building exists with rooms, storage limits and starting goods. The caller gets its record. |  |
| Null returned |  | final | No building was created: the world tables are not loaded or all 256 building records are in use. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Find free record | step | `!has_tables \|\| !slot_free` | Null returned | The building cannot be created because the tables are missing or the building table is full. | `ret = 0` |  | `spiel.c:3105` |
| 1 | Find free record | step |  | Common defaults | A free record was found and becomes the new building. |  | `gm_SearchStruct` | `spiel.c:3109` |
| 2 | Common defaults | step | `is_client` | Pick building name | The client calls hp_AddProdSetting here when the owner slot's state byte is 6 (0x005044c6). |  | `hp_AddProdSetting` | `gm_AllocGebaeude.c:125` |
| 3 | Common defaults | step | `!is_client` | Walk component list | Servers have no display names, so they go straight to creating the building's contents. |  |  | `spiel.c:3138` |
| 4 | Pick building name | step |  | Walk component list | The building has its display name, a random unused one from the prototype's list when there is one. |  | `gm_RandomMod` | `gm_AllocGebaeude.c:207` |
| 5 | Walk component list | step |  | Set interior object id | All rooms and loose objects exist. Next the game records which object represents the building's interior. |  | `gm_AllocRaum` `gm_AllocObjekt` | `spiel.c:3215` |
| 6 | Set interior object id | step |  | Per type init | The interior object is recorded. Buildings of an indoor category also get a start value of 5000 in field +0x30, whose game meaning is not visible here. | `f30 = indoor_type ? 0x1388 : 0` | `gm_ff_Objekt` `gm_NextEntityQueryMatch` `gm_SetupEntityQuery` `gm_CheckEntityType` | `spiel.c:3250` |
| 7 | Per type init | step |  | Worker limits and starting goods | The kind specific fields are set. |  |  | `spiel.c:3267` |
| 8 | Worker limits and starting goods | step |  | Record returned | Worker and storage limits are copied from the prototype and the building receives its starting goods. | `ret = 1` | `gm_SetBuildingWorkerLimits` `gm_GetBuildingTypeCategory` `gm_AllocBuildingDefaults` `gm_InitBuildingStartingGoods` | `spiel.c:3354` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | next step | One step of the routine. The code runs all steps in one call, the event only lets the simulator walk them. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_tables` | input | bool | 1 |  | lpGebaeudePROT is loaded. |
| `slot_free` | input | bool | 1 |  | A free record exists. |
| `is_client` | input | bool | 1 |  | Client build. |
| `indoor_type` | input | bool | 0 |  | gm_CheckEntityType: prototype category 0xb, 0xc, 0xd, 0x10, 0x1c, 0x1d or 0x1f. |
| `f30` | output | int | 0 |  | Record field +0x30. |
| `ret` | output | bool | 0 |  | 1 when the record is returned. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AllocGebaeude` | C source | SIZE_MISMATCH | SERVER `0x100174d0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocGebaeude` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005043d0` | [`gm_AllocGebaeude.c`](../../../../src/Develop/DieGildeAddOn/game/spiel_c/gm_AllocGebaeude.c) |
| `gm_SetBuildingWorkerLimits` | C source | RELOC | GOLDTL `0x00504300` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocBuildingDefaults` | C source | EXACT | SERVER `0x10017330` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_SetupEntityQuery` | C source | RELOC | GOLDTL `0x00504b30` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Sub-machines

- [Component walk room flag](gm-alloc-gebaeude-room-mode.md): While gm_AllocGebaeude walks the up to 0x40 component words of the building prototype, one local flag records that a room component (object kind 2 or 6) has been seen. Before that, components marked 0x8000 are created directly in the building. After that only rooms are created here, and gm_AllocRaum creates the components that follow each room inside it.
- [gm_AllocGebaeude per type init](gm-alloc-gebaeude-type-init.md): Switch on the building prototype index inside gm_AllocGebaeude. It presets the type specific fields at +0x65..+0x71 and for some types allocates extra data. Prototype index 0x26 is patched after the switch.
- [gm_AllocRaum room setup](gm-alloc-raum-sequence.md): Creates one room object (Raum) in a building and fills it: the components that follow the room in the prototype list, the storage slot limits, and for market stalls the product objects.

## Notes

- The client body in spiel_c/gm_AllocGebaeude.c is SIZE_MISMATCH. The GOLDTL bytes at 0x005043d0 were read: the call order (gm_SearchStruct, hp_AddProdSetting, gm_RandomMod, gm_AllocObjekt, gm_AllocRaum, gm_QueryEntities, gm_NextEntityQueryMatch, gm_SetupEntityQuery, gm_CheckEntityType, the switch, gm_SetBuildingWorkerLimits, gm_GetBuildingTypeCategory, gm_InitBuildingStartingGoods) and the field stores agree with the C body. The name loop between 0x005044fb and 0x0050469b was checked only for its calls and strings, not instruction by instruction.
- GOLD compiles the spiel.c body (REBREW_GOLD) and has no row for gm_AllocGebaeude in functions.tsv.
- gm_SetupEntityQuery returns object 0xfd for indoor types, object 0x54 for prototype category 4, else the first kind 2 object that is not 0xfd (spiel.c:3376).
