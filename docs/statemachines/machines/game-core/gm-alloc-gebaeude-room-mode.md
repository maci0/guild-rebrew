# Component walk room flag

Generated from [`data/game-core/gm-alloc-gebaeude-room-mode.json`](../../data/game-core/gm-alloc-gebaeude-room-mode.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Gebaeude (building) record lifecycle](gm-gebaeude-lifecycle.md) / [gm_AllocGebaeude setup sequence](gm-alloc-gebaeude-sequence.md)

While gm_AllocGebaeude walks the up to 0x40 component words of the building prototype, one local flag records that a room component (object kind 2 or 6) has been seen. Before that, components marked 0x8000 are created directly in the building. After that only rooms are created here, and gm_AllocRaum creates the components that follow each room inside it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-alloc-gebaeude-room-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 3 | 7 | `s.flag (server), room_mode (client)` |

Reviewed: a second reader compared every transition with the code.

![Component walk room flag](../../svg/game-core/gm-alloc-gebaeude-room-mode.svg)

```mermaid
stateDiagram-v2
    state "No room seen" as s0
    state "Room seen" as s1
    state "Walk ended" as s2
    [*] --> s0
    s0 --> s2: component [comp_end || i ≥ 0x40]
    s0 --> s0: component [comp_skip]
    s0 --> s1: component [is_room]
    s0 --> s0: component
    s1 --> s2: component [comp_end || i ≥ 0x40]
    s1 --> s1: component [comp_skip]
    s1 --> s1: component
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No room seen | `0` | initial | No room has been met yet, so the building is still a flat container: listed furnishings go straight into the building. |  |
| Room seen | `1` | normal | A room component has been listed (created or not). From here on furnishings belong to rooms: gm_AllocRaum creates them for each flagged room, this walk never does. |  |
| Walk ended |  | final | The component list is used up. The building now has its rooms and loose objects. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No room seen | component | `comp_end \|\| i >= 0x40` | Walk ended | A zero entry or the 64th entry ends the prototype's component list. |  |  | `spiel.c:3219` |
| 1 | No room seen | component | `comp_skip` | No room seen | A 0xffff entry is an unused slot in the prototype and is skipped. | `i++` |  | `spiel.c:3222` |
| 2 | No room seen | component | `is_room` | Room seen | The first room of the building. If it is flagged for automatic creation it is built now, and all later furnishings fall under rooms. | `i++`<br>`rooms += auto_create` | `gm_AllocRaum` | `spiel.c:3230` |
| 3 | No room seen | component |  | No room seen | A plain furnishing or good in a building without rooms so far. If flagged, it is created directly in the building. | `i++`<br>`objects += auto_create` | `gm_AllocObjekt` | `spiel.c:3240` |
| 4 | Room seen | component | `comp_end \|\| i >= 0x40` | Walk ended | A zero entry or the 64th entry ends the prototype's component list. |  |  | `spiel.c:3219` |
| 5 | Room seen | component | `comp_skip` | Room seen | A 0xffff entry is an unused slot in the prototype and is skipped. | `i++` |  | `spiel.c:3222` |
| 6 | Room seen | component |  | Room seen | A further room is built when flagged. Plain components are passed over here: gm_AllocRaum creates the flagged ones that follow a flagged room, and those after an unflagged room are not created at all. | `i++`<br>`rooms += is_room && auto_create` | `gm_AllocRaum` | `spiel.c:3234` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `component` | next component word | The next entry of the building prototype's component list is examined. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `comp_end` | input | bool | 0 |  | The component word is 0. |
| `comp_skip` | input | bool | 0 |  | The component word is 0xffff. |
| `is_room` | input | bool | 0 |  | Object kind of the component is 2 or 6. |
| `auto_create` | input | bool | 1 |  | Bit 0x8000 of the component word. |
| `i` | internal | int | 0 | 0..64 | Position in the 64-entry component list. |
| `rooms` | output | int | 0 |  | gm_AllocRaum calls. |
| `objects` | output | int | 0 |  | Direct gm_AllocObjekt calls. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_AllocGebaeude` | C source | SIZE_MISMATCH | SERVER `0x100174d0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AllocGebaeude` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005043d0` | [`gm_AllocGebaeude.c`](../../../../src/Develop/DieGildeAddOn/game/spiel_c/gm_AllocGebaeude.c) |

## Notes

- Client lines: spiel_c/gm_AllocGebaeude.c:209..229 (room_mode). Native GOLDTL: the loop is at 0x005046db..0x00504735.
