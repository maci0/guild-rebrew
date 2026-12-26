# gm_AllocGebaeude per type init

Generated from [`data/game-core/gm-alloc-gebaeude-type-init.json`](../../data/game-core/gm-alloc-gebaeude-type-init.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Gebaeude (building) record lifecycle](gm-gebaeude-lifecycle.md) / [gm_AllocGebaeude setup sequence](gm-alloc-gebaeude-sequence.md)

Switch on the building prototype index inside gm_AllocGebaeude. It presets the type specific fields at +0x65..+0x71 and for some types allocates extra data. Prototype index 0x26 is patched after the switch.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-alloc-gebaeude-type-init)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 14 | 24 |  |

Reviewed: a second reader compared every transition with the code.

![gm_AllocGebaeude per type init](../../svg/game-core/gm-alloc-gebaeude-type-init.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Before switch" as s0
    state "4..7 timestamp and owner id" as s1
    state "0xb..0xd" as s2
    state "0xe..0x10" as s3
    state "0x14..0x16 object 0x1b5" as s4
    state "0x1e PlantMap" as s5
    state "0x1f, 0x20" as s6
    state "0x35..0x37" as s7
    state "0x47" as s8
    state "0x48..0x4a graveyard" as s9
    state "0x4b..0x4d AHM_INFO" as s10
    state "default" as s11
    state "Prototype 0x26 patch" as s12
    state "After switch" as s13
    [*] --> s0
    s0 --> s1: dispatch [type ≥ 4 && type ≤ 7]
    s0 --> s2: dispatch [type ≥ 0xb && type ≤ 0xd]
    s0 --> s3: dispatch [type ≥ 0xe && type ≤ 0x10]
    s0 --> s4: dispatch [type ≥ 0x14 && type ≤ 0x16]
    s0 --> s5: dispatch [type == 0x1e]
    s0 --> s6: dispatch [type == 0x1f || type == 0x20]
    s0 --> s7: dispatch [type ≥ 0x35 && type ≤ 0x37]
    s0 --> s8: dispatch [type == 0x47]
    s0 --> s9: dispatch [type ≥ 0x48 && type ≤ 0x4a]
    s0 --> s10: dispatch [type ≥ 0x4b && type ≤ 0x4d]
    s0 --> s11: dispatch
    s5 --> s6
    s1 --> s12
    s2 --> s12
    s3 --> s12
    s4 --> s12
    s6 --> s12
    s7 --> s12
    s8 --> s12
    s9 --> s12
    s10 --> s12
    s11 --> s12
    s12 --> s13: [type == 0x26]
    s12 --> s13
    s13 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Before switch |  | initial | The common building fields are set and the kind specific part is about to be chosen. |  |
| 4..7 timestamp and owner id | `4` | normal | The building remembers when it was founded and for whom. +0x69 gets a copy of the 14-byte game clock, +0x65 the owner's entity id or -1. |  |
| 0xb..0xd | `0xb` | normal | Prototypes 0xb to 0xd: field +0x65 is set to -1, meaning nothing is assigned there yet. What is assigned later is not visible in this file. |  |
| 0xe..0x10 | `0xe` | normal | Prototypes 0xe to 0x10: three start values 10, 3 and 5 at +0x65, +0x69 and +0x6d. Their game meaning is not visible in this file. |  |
| 0x14..0x16 object 0x1b5 | `0x14` | normal | Creates object 0x1b5 and sets its bytes +0x1c and +0x1d to -1, dword +0x1e to -1 and byte +0x22 to 0. |  |
| 0x1e PlantMap | `0x1e` | normal | The building gets 64 empty planting plots, owned by nobody. m_alloc(0x600, 'f3_gm:PlantMap') is stored at +0x71: 0x40 entries of 0x18 bytes with byte +0xd = 0xff and dword +0x14 = 0. Falls through to the next case. |  |
| 0x1f, 0x20 | `0x1f` | normal | Prototypes 0x1f and 0x20 (and 0x1e by fall through): field +0x30 starts at 100 and the trade price multiplier at 0.8. |  |
| 0x35..0x37 | `0x35` | normal | Prototypes 0x35 to 0x37: the type data at +0x65 to +0x70 is cleared. Its use is not visible in this file. |  |
| 0x47 | `0x47` | normal | Prototype 0x47: field +0x30 starts at 80000. gm_FindKind47ByOwner treats this prototype as the per town building looked up by owner town. |  |
| 0x48..0x4a graveyard | `0x48` | normal | The graveyard gets its plots, and up to three free graves are filled with invented people at once. +0x65 = gv_AllocGraveyardField(geb). Then gv_SpawnEntities(geb, 3) on the servers, gm_AssignBuildingResidents(geb, 3) on the clients. |  |
| 0x4b..0x4d AHM_INFO | `0x4b` | normal | The alchemist's building gets an empty laboratory record without an alchemist. m_alloc(0x3c, 'AHM_INFO') is stored at +0x65, first dword -1. |  |
| default |  | normal | All other prototypes need no kind specific data. |  |
| Prototype 0x26 patch |  | choice | One last fix after the switch for prototype index 0x26. |  |
| After switch |  | final | Kind specific setup is complete. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Before switch | dispatch | `type >= 4 && type <= 7` | 4..7 timestamp and owner id | Prototypes 4 to 7 remember when they were founded and for whom: the current game time and the owner's entity id. | `f65 = owner_valid ? owner_id : -1` |  | `gm_AllocGebaeude:417` |
| 1 | Before switch | dispatch | `type >= 0xb && type <= 0xd` | 0xb..0xd | Prototypes 0xb to 0xd start with an empty assignment. | `f65 = -1` |  | `gm_AllocGebaeude:475` |
| 2 | Before switch | dispatch | `type >= 0xe && type <= 0x10` | 0xe..0x10 | Prototypes 0xe to 0x10 get their three start values. | `f65 = 0xa`<br>`f69 = 3`<br>`f6d = 5` |  | `gm_AllocGebaeude:480` |
| 3 | Before switch | dispatch | `type >= 0x14 && type <= 0x16` | 0x14..0x16 object 0x1b5 | Prototypes 0x14 to 0x16 get an extra object 0x1b5 with all its selections empty. |  | `gm_AllocObjekt` | `gm_AllocGebaeude:429` |
| 4 | Before switch | dispatch | `type == 0x1e` | 0x1e PlantMap | Prototype 0x1e gets a plant map of 64 plots, each without an owner and with value 0. |  | `m_alloc` | `gm_AllocGebaeude:447` |
| 5 | Before switch | dispatch | `type == 0x1f \|\| type == 0x20` | 0x1f, 0x20 | Prototypes 0x1f and 0x20 start with the lowered price multiplier. | `f30 = 0x64`<br>`f49 = 0x3f4ccccd` |  | `gm_AllocGebaeude:462` |
| 6 | Before switch | dispatch | `type >= 0x35 && type <= 0x37` | 0x35..0x37 | Prototypes 0x35 to 0x37 start with cleared type data; its use is unknown. +0x69 and +0x6b are written as two words. | `f65 = 0`<br>`f69 = 0`<br>`f6d = 0` |  | `gm_AllocGebaeude:467` |
| 7 | Before switch | dispatch | `type == 0x47` | 0x47 | Prototype 0x47 gets its large start value. | `f30 = 0x13880` |  | `gm_AllocGebaeude:444` |
| 8 | Before switch | dispatch | `type >= 0x48 && type <= 0x4a` | 0x48..0x4a graveyard | Graveyard prototypes get their grave field, and up to three free graves are filled with invented dead people at once. gv_SpawnEntities does it on the servers, gm_AssignBuildingResidents on the clients. |  | `gv_AllocGraveyardField` `gv_SpawnEntities` | `gm_AllocGebaeude:487` |
| 9 | Before switch | dispatch | `type >= 0x4b && type <= 0x4d` | 0x4b..0x4d AHM_INFO | Prototypes 0x4b to 0x4d get an AHM_INFO block, the alchemist workshop data, marked as empty. |  | `m_alloc` | `gm_AllocGebaeude:493` |
| 10 | Before switch | dispatch |  | default | Nothing kind specific to do. |  |  | `gm_AllocGebaeude:500` |
| 11 | 0x1e PlantMap | automatic |  | 0x1f, 0x20 | The building with the plant map also gets the start values of prototypes 0x1f and 0x20, because the case falls through. | `f30 = 0x64`<br>`f49 = 0x3f4ccccd` |  | `gm_AllocGebaeude:464` |
| 12 | 4..7 timestamp and owner id | automatic |  | Prototype 0x26 patch | The case is finished and control leaves the switch. |  |  | `gm_AllocGebaeude:428` |
| 13 | 0xb..0xd | automatic |  | Prototype 0x26 patch | The case is finished and control leaves the switch. |  |  | `gm_AllocGebaeude:479` |
| 14 | 0xe..0x10 | automatic |  | Prototype 0x26 patch | The case is finished and control leaves the switch. |  |  | `gm_AllocGebaeude:486` |
| 15 | 0x14..0x16 object 0x1b5 | automatic |  | Prototype 0x26 patch | The case is finished and control leaves the switch. |  |  | `gm_AllocGebaeude:443` |
| 16 | 0x1f, 0x20 | automatic |  | Prototype 0x26 patch | The case is finished and control leaves the switch. |  |  | `gm_AllocGebaeude:466` |
| 17 | 0x35..0x37 | automatic |  | Prototype 0x26 patch | The case is finished and control leaves the switch. |  |  | `gm_AllocGebaeude:474` |
| 18 | 0x47 | automatic |  | Prototype 0x26 patch | The case is finished and control leaves the switch. |  |  | `gm_AllocGebaeude:446` |
| 19 | 0x48..0x4a graveyard | automatic |  | Prototype 0x26 patch | The case is finished and control leaves the switch. |  |  | `gm_AllocGebaeude:492` |
| 20 | 0x4b..0x4d AHM_INFO | automatic |  | Prototype 0x26 patch | The case is finished and control leaves the switch. |  |  | `gm_AllocGebaeude:499` |
| 21 | default | automatic |  | Prototype 0x26 patch | The case is finished and control leaves the switch. |  |  | `gm_AllocGebaeude:500` |
| 22 | Prototype 0x26 patch | automatic | `type == 0x26` | After switch | Prototype 0x26 always uses object 0x10e as its interior object, whatever the component walk found. | `f29 = 0x10e` |  | `gm_AllocGebaeude:501` |
| 23 | Prototype 0x26 patch | automatic |  | After switch | The building is not prototype 0x26, so the interior object found earlier stays. |  |  | `gm_AllocGebaeude:504` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `dispatch` | switch (type) | gm_AllocGebaeude reaches its switch on the building prototype index. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `type` | input | int | 4 | 1..87 | Building prototype index. |
| `owner_valid` | input | bool | 1 |  | Owner argument is not 0xffff. |
| `owner_id` | input | int | 100 |  | Entity id of the owner slot. |
| `f30` | output | int | 0 |  | Field +0x30. |
| `f49` | output | int | 1065353216 |  | Field +0x49, a float bit pattern (1.0f by default). |
| `f65` | output | int | 0 |  | Field +0x65. |
| `f69` | output | int | 0 |  | Field +0x69. |
| `f6d` | output | int | 0 |  | Field +0x6d. |
| `f29` | output | int | 0 |  | Field +0x29, interior object id. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AllocGebaeude` | C source | RELOC | SERVER `0x100174d0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocGebaeude` | native disassembly | RELOC | GOLDTL `0x005043d0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Notes

- Native check on GOLDTL: the switch subtracts 4, tests against 0x49 at 0x005047b5 and uses the byte map at 0x00504954 with the jump table at 0x00504928. The ten case groups and their stores equal the C switch. The 0x26 patch is at 0x005048f8.
- 0x3f4ccccd is 0.8f. The 14-byte clock block is gm_CurrentYear on the servers and gm_GameTime (0x007f4c00) on GOLDTL.
- The cleanup switch in gm-cleanup-gebaeude-type frees the data of cases 0x1e, 0x48..0x4a and 0x4b..0x4d.
