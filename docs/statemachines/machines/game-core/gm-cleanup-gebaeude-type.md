# gm_FreeGebaeude type dispatcher

Generated from [`data/game-core/gm-cleanup-gebaeude-type.json`](../../data/game-core/gm-cleanup-gebaeude-type.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Gebaeude (building) record lifecycle](gm-gebaeude-lifecycle.md)

Releases the type specific heap data of a building, then removes every reference to the building from the character slots, frees its object list and marks the record free.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-cleanup-gebaeude-type)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 8 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![gm_FreeGebaeude type dispatcher](../../svg/game-core/gm-cleanup-gebaeude-type.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Entry" as s0
    state "0x1e free PlantMap" as s1
    state "0x48..0x4a free graveyard data" as s2
    state "0x4b..0x4d free AHM_INFO" as s3
    state "Clear +0x65" as s4
    state "Unlink from slots and free objects" as s5
    state "Record free" as s6
    state "Rejected" as s7
    [*] --> s0
    s0 --> s7: dispatch [is_null]
    s0 --> s7: dispatch [type == 0]
    s0 --> s1: dispatch [type == 0x1e]
    s0 --> s2: dispatch [type ≥ 0x48 && type ≤ 0x4a]
    s0 --> s3: dispatch [type ≥ 0x4b && type ≤ 0x4d]
    s0 --> s5: dispatch
    s1 --> s5
    s2 --> s4
    s3 --> s4
    s4 --> s5
    s5 --> s6
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Entry |  | initial | The game is asked to release a building record. |  |
| 0x1e free PlantMap | `0x1e` | normal | The planting plots disappear with the building. m_FreeTracked(+0x71) when non-null, then +0x71 = 0. |  |
| 0x48..0x4a free graveyard data | `0x48` | normal | The graves disappear with the graveyard. Calls d3sm_Destroy(+0x65). |  |
| 0x4b..0x4d free AHM_INFO | `0x4b` | normal | The laboratory record disappears with the alchemist's building. Calls m_FreeTracked(+0x65). |  |
| Clear +0x65 |  | normal | The pointer to the freed kind specific data is zeroed so nothing uses it again. |  |
| Unlink from slots and free objects |  | normal | For each of the 0x300 character slots: the two building pointers at g_entity_records[0] and [1] are zeroed when they point at this building. Then gm_FreeObjectListRecursive(+0x5d) when the list is non-empty. |  |
| Record free |  | final | The record is free again and can hold a new building. |  |
| Rejected |  | final | Nothing was released: no building was given or the record was already free. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Entry | dispatch | `is_null` | Rejected | No building was named, so there is nothing to remove. | `ret = -1` |  | `SERVER.gm_FreeGebaeude:5` |
| 1 | Entry | dispatch | `type == 0` | Rejected | The building was already removed; its record is free. | `ret = -2` |  | `SERVER.gm_FreeGebaeude:8` |
| 2 | Entry | dispatch | `type == 0x1e` | 0x1e free PlantMap | A prototype 0x1e building gives back its plant map. |  | `m_FreeTracked` | `SERVER.gm_FreeGebaeude:12` |
| 3 | Entry | dispatch | `type >= 0x48 && type <= 0x4a` | 0x48..0x4a free graveyard data | A graveyard gives back its grave field data. |  | `d3sm_Destroy` | `SERVER.gm_FreeGebaeude:19` |
| 4 | Entry | dispatch | `type >= 0x4b && type <= 0x4d` | 0x4b..0x4d free AHM_INFO | A prototype 0x4b to 0x4d building gives back its alchemist data block. |  | `m_FreeTracked` | `SERVER.gm_FreeGebaeude:24` |
| 5 | Entry | dispatch |  | Unlink from slots and free objects | Other buildings own no extra heap data. |  |  | `SERVER.gm_FreeGebaeude:29` |
| 6 | 0x1e free PlantMap | automatic |  | Unlink from slots and free objects | The plant map is gone, continue with the common part. |  |  | `SERVER.gm_FreeGebaeude:18` |
| 7 | 0x48..0x4a free graveyard data | automatic |  | Clear +0x65 | The graves of the removed graveyard are released. |  |  | `SERVER.gm_FreeGebaeude:23` |
| 8 | 0x4b..0x4d free AHM_INFO | automatic |  | Clear +0x65 | The laboratory record of the removed building is released. |  |  | `SERVER.gm_FreeGebaeude:28` |
| 9 | Clear +0x65 | automatic |  | Unlink from slots and free objects | Continue with the common part. |  |  | `SERVER.gm_FreeGebaeude:32` |
| 10 | Unlink from slots and free objects | automatic |  | Record free | No character lives or works here any more, everything stored in the building is discarded and the record is marked free. | `ret = 0` | `gm_FreeObjectListRecursive` | `SERVER.gm_FreeGebaeude:34` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `dispatch` | gm_FreeGebaeude(building) | A building is torn down or the world is reset. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_null` | input | bool | 0 |  | The building pointer is null. |
| `type` | input | int | 1 | 0..87 | Building prototype index (byte 0). |
| `ret` | output | int | 1 |  | Return value: 0, -1 or -2. 1 means not returned yet. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_FreeGebaeude` | C source | RELOC | SERVER `0x10017240` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Notes

- The two slot fields compared in the unlink loop are the workplace pointer (+0x16c) and the home pointer (+0x170) of each character slot. The server loop starts at 0x10035a0c and steps 0x21c up to 0x1009ae0c (SERVER 0x100172ae to 0x100172cb); g_slot_table is at 0x100358a0, so the base is slot +0x16c and [eax+4] is +0x170 (rebrew-data.toml entry SERVER.0x10035a0c).
- Object records unlinked here keep their type word, see the orphaned state of gm-objekt-lifecycle.
