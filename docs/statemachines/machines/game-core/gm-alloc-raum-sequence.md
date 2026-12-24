# gm_AllocRaum room setup

Generated from [`data/game-core/gm-alloc-raum-sequence.json`](../../data/game-core/gm-alloc-raum-sequence.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Gebaeude (building) record lifecycle](gm-gebaeude-lifecycle.md) / [gm_AllocGebaeude setup sequence](gm-alloc-gebaeude-sequence.md)

Creates one room object (Raum) in a building and fills it: the components that follow the room in the prototype list, the storage slot limits, and for market stalls the product objects.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-alloc-raum-sequence)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 7 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![gm_AllocRaum room setup](../../svg/game-core/gm-alloc-raum-sequence.svg)

```mermaid
stateDiagram-v2
    state "Check tables and space" as s0
    state "Create room object" as s1
    state "Create following components" as s2
    state "Set storage limits" as s3
    state "Fill market stall" as s4
    state "Room returned" as s5
    state "Null returned" as s6
    [*] --> s0
    s0 --> s6: step [!has_tables || !has_space]
    s0 --> s1: step
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step [is_stall]
    s3 --> s5: step [!is_stall]
    s4 --> s5: step
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Check tables and space |  | initial | A room is about to be added to a building. The game checks that the tables are loaded and that at least 64 object records are still free. |  |
| Create room object |  | normal | The room itself is created as an object inside the building. |  |
| Create following components |  | normal | Finds the room's own id in the prototype component list. Each later word with bit 0x8000 becomes an object inside the room. The walk stops at a 0 word or at the next kind 2 or 6 component. |  |
| Set storage limits |  | normal | Object 0x2a in the room: +6 = building id, amount 2, limit bytes +0x1c and +0x1d from prototype bytes +0x23d and +0x23e with a minimum of 2, or +0x1c = prototype +0x23f when the first two are 0. Kind 6 object 0x116: +6 = room id, amount 2, same sources with a minimum of 6. |  |
| Fill market stall |  | normal | Object 0x116 gets limits 0xc and 0 and amount 3. A missing 0x116 reports 'ob_LAGERFLAECHE_ALLGEMEIN is missing in ob_MARKTSTAND!'. A 0xff container is created and, for every market slot of the active town whose stall id (+0x3c) is this room type and whose available flag (+4) is set, the product of the matching gm_ProducerInitDataTable row is created in it. At most 0x10 products, beyond that the servers log 'Too many objects in Marktstand'. |  |
| Room returned |  | final | The room exists with its furnishings and storage limits. |  |
| Null returned |  | final | No room was created because tables are missing or the object table is nearly full. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Check tables and space | step | `!has_tables \|\| !has_space` | Null returned | Not enough room in the object table, or no tables: the room is not created. | `ret = 0` |  | `gm_AllocRaum:14` |
| 1 | Check tables and space | step |  | Create room object | The tables are loaded and enough object records are free, so the room can be built. |  |  | `gm_AllocRaum:14` |
| 2 | Create room object | step |  | Create following components | The room object now hangs in the building. |  | `gm_AllocObjekt` | `gm_AllocRaum:21` |
| 3 | Create following components | step |  | Set storage limits | Everything the prototype lists after this room, up to the next room, has been placed inside it. |  | `gm_AllocObjekt` | `gm_AllocRaum:42` |
| 4 | Set storage limits | step | `is_stall` | Fill market stall | The room is a market stall (Marktstand), which needs goods to sell. |  | `gm_QueryEntities` | `gm_AllocRaum:88` |
| 5 | Set storage limits | step | `!is_stall` | Room returned | An ordinary room is complete once its production store and general storage have their slot limits. | `ret = 1` | `gm_QueryEntities` | `gm_AllocRaum:88` |
| 6 | Fill market stall | step |  | Room returned | The stall offers every product of its kind that is currently available in the town. | `ret = 1` | `gm_QueryEntities` `gm_AllocObjekt` `ReportMessage` | `gm_AllocRaum:108` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | next step | One step of the routine. The code runs all steps in one call, the event only lets the simulator walk them. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_tables` | input | bool | 1 |  | Both prototype tables are loaded. |
| `has_space` | input | bool | 1 |  | gm_ActiveObjectCount + 0x40 < 0x5008. |
| `is_stall` | input | bool | 0 |  | Room type is 0x92..0x97 or 0x2db (market stall). |
| `ret` | output | bool | 0 |  | 1 when the room object is returned. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AllocRaum` | C source | RELOC | GOLDTL `0x00506000` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Notes

- The result of the first gm_AllocObjekt is used without a null test (gm_AllocRaum:54).
