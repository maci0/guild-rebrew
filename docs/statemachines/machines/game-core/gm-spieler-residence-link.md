# Character home building link

Generated from [`data/game-core/gm-spieler-residence-link.json`](../../data/game-core/gm-spieler-residence-link.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Spieler (character) slot lifecycle](gm-spieler-slot-lifecycle.md)

Slot field +0x170 points at the building a character lives in. For citizens it is a house (prototype category 1) whose byte +0x65 counts residents. For a dynasty it is its best residence (category 2), kept by gm_AssignBuildingOwner.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-spieler-residence-link)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 14 | `*(char**) (slot + 0x170)` |

Reviewed: a second reader compared every transition with the code.

![Character home building link](../../svg/game-core/gm-spieler-residence-link.svg)

```mermaid
stateDiagram-v2
    state "No home" as s0
    state "Has a home" as s1
    [*] --> s0
    s0 --> s1: move-in [has_room]
    s0 --> s0: move-in
    s1 --> s1: move-in [has_room]
    s1 --> s1: move-in
    s0 --> s1: spawn-at
    s0 --> s0: set-wohnsitz [is_house && !has_room]
    s1 --> s1: set-wohnsitz [is_house && !has_room]
    s0 --> s1: set-wohnsitz
    s1 --> s1: set-wohnsitz
    s0 --> s1: own-residence
    s1 --> s1: own-residence [better]
    s1 --> s1: own-residence
    s1 --> s0: lose-building
    s1 --> s0: die
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No home | `0` | initial | The character has no home building. Such characters are sent to public buildings by the fallback cursor. |  |
| Has a home |  | normal | The character lives in the building at +0x170. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No home | move-in | `has_room` | Has a home | The citizen moves into a house with a free place. | `residents++` |  | `sim_PriorityUpdate:14` |
| 1 | No home | move-in |  | No home | The house is full, nothing changes. |  |  | `sim_PriorityUpdate:7` |
| 2 | Has a home | move-in | `has_room` | Has a home | The citizen moves house. The old house loses a resident and the new one gains one. |  |  | `sim_PriorityUpdate:8` |
| 3 | Has a home | move-in |  | Has a home | The new house is full, the citizen stays. |  |  | `sim_PriorityUpdate:7` |
| 4 | No home | spawn-at |  | Has a home | A person created in a category 1 building lives there from the start. The resident counter is not raised on this path. |  |  | `gm_AllocSpieler:228` |
| 5 | No home | set-wohnsitz | `is_house && !has_room` | No home | The house is full, so the command is refused with the log line "Residence is full" and nothing changes. |  |  | `cm_ExSetWohnsitz:34` |
| 6 | Has a home | set-wohnsitz | `is_house && !has_room` | Has a home | The new house is full, so the command is refused and the character keeps his home. |  |  | `cm_ExSetWohnsitz:34` |
| 7 | No home | set-wohnsitz |  | Has a home | The character gets the building as home. A house counts one more resident; any other building is linked without a count. | `residents = residents + (is_house ? 1 : 0)` |  | `cm_ExSetWohnsitz:52` |
| 8 | Has a home | set-wohnsitz |  | Has a home | The character moves. The new house gains a resident and the old one, if it is a house with residents, loses one. |  |  | `cm_ExSetWohnsitz:52` |
| 9 | No home | own-residence |  | Has a home | The first residence becomes the dynasty's home. |  |  | `gm_AssignBuildingOwner:34` |
| 10 | Has a home | own-residence | `better` | Has a home | A residence of equal or higher prototype index replaces the current home. |  |  | `gm_AssignBuildingOwner:33` |
| 11 | Has a home | own-residence |  | Has a home | A lesser residence is owned but the home stays. |  |  | `gm_AssignBuildingOwner:32` |
| 12 | Has a home | lose-building |  | No home | The home pointer is cleared when it points at the building that changes owner or is removed. |  |  | `gm_AssignBuildingOwner:26` |
| 13 | Has a home | die |  | No home | A dead resident frees a place in the house. Only category 1 houses with a count above 0 are decremented. | `residents = max(residents - 1, 0)` |  | `gm_KillSpieler:68` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `move-in` | sim_PriorityUpdate(character, house) | A citizen is assigned a house, for example when hired. |
| `spawn-at` | gm_AllocSpieler(..., location) | A person is created inside a given house. |
| `set-wohnsitz` | cm_ExSetWohnsitz(building, resident) | The server executes the set residence command: a character is given a new home building. |
| `own-residence` | gm_AssignBuildingOwner(residence) | The character's dynasty receives a residence. |
| `lose-building` | building reassigned or removed | The building is given to someone else or torn down. |
| `die` | gm_KillSpieler (client) | The character dies. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_room` | input | bool | 1 |  | The house's resident count is below the limit from gm_GetBuildingSlotLimits. |
| `better` | input | bool | 1 |  | The residence offered has a prototype index at least as high as the current one. |
| `is_house` | input | bool | 1 |  | The building named by the set residence command is a category 1 house. Only houses have a resident limit and counter; any other building is accepted without a check. |
| `residents` | output | int | 0 |  | Resident count of the current house, as far as this character changed it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sim_PriorityUpdate` | C source | RELOC | GOLDTL `0x005001e0` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `gm_AllocSpieler` | C source | EXACT | SERVER `0x10018850` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_AssignBuildingOwner` | C source | RELOC | GOLDTL `0x005059b0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_KillSpieler` | C source | RELOC | GOLDTL `0x00506ab0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_FreeGebaeude` | C source | RELOC | SERVER `0x10017240` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `cm_ExSetWohnsitz` | C source | EXACT | SERVER `0x1000f480` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- When gm_AssignBuildingOwner (GoldTL 0x005059b0) moves a residence to another slot, it clears the old owner's home pointer if it names that building (0x00505a54-0x00505a5d) and does not search the old owner's remaining residences. A dynasty that owns a second residence, for example after the head changes identity and a house changes hands, stays without a home pointer until it is assigned another residence.
- gm_ChangePlayerIdentityImpl copies the old head's +0x170 into the heir's record (gm_ChangePlayerIdentityImpl:64).
- ahm_ExAllocAlchemist sets +0x170 and +0x16c of a new alchemist to its building (ahm_ExAllocAlchemist:115), gm_AllocSpieler clears both when a slot is taken (gm_AllocSpieler:93), and loading a game clears the field (InitNewDynastyEntity:41, ls_LoadEntities:165, ls_ID2Ptr:48).
- gm_FreeGebaeude clears the pointer through g_entity_records (SERVER.gm_FreeGebaeude:36). In the server binary that loop reads [0x10035a0c + 4 + n * 0x21c] (SERVER 0x100172ae to 0x100172cb), which is slot +0x170 because g_slot_table starts at 0x100358a0, so it is the home pointer modelled here.
