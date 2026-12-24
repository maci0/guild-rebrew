# Building interior room switch

Generated from [`data/engine3d/d3-building-interior-room-switch.json`](../../data/engine3d/d3-building-interior-room-switch.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [World and building view setup](d3-scene-view-context.md)

While the player is inside a building, d3_UpdateBuildingInteriorState checks three requests to change the room: a clicked enterable object, a pending entry recorded earlier, and a selected interior item. Each one enters the object's interior, rebuilds the building view and sets up the interior scene.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-building-interior-room-switch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 2 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Building interior room switch](../../svg/engine3d/d3-building-interior-room-switch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Showing current room" as s0
    state "Any room request?" as s1
    [*] --> s0
    s0 --> s1: update
    s1 --> s0: [clicked_room]
    s1 --> s0: [pending && !pending_is_current]
    s1 --> s0: [pending]
    s1 --> s0: [item_selected]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Showing current room |  | initial | The player sees one room of the building. Shop type buildings also get their Einkauf (purchase) contact panel opened at the end of each call. |  |
| Any room request? |  | choice | The three request sources are checked in a fixed order. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Showing current room | update |  | Any room request? | A new frame of the interior UI looks for room change requests. |  |  | `d3_UpdateBuildingInteriorState:7` |
| 1 | Any room request? | automatic | `clicked_room` | Showing current room | The player clicked a door or room object that may be entered: the view moves into that room and the frame loop depth is recorded as the new base. | `switches++` | `gm_QueryEntities` `d2_EnterObjektInterior` `d3_UpdateBuildingView` `d3_SetupInteriorScene` `d2_OpenContactEinkaufPanel` | `d3_UpdateBuildingInteriorState:12` |
| 2 | Any room request? | automatic | `pending && !pending_is_current` | Showing current room | An entry was requested earlier, for example by a script or by entering from the map, and the room is not the current one yet: switch to it. | `switches++` | `gm_QueryEntities` `d2_EnterObjektInterior` `d3_UpdateBuildingView` `d3_SetupInteriorScene` `d2_OpenContactEinkaufPanel` | `d3_UpdateBuildingInteriorState:22` |
| 3 | Any room request? | automatic | `pending` | Showing current room | The requested room is already on screen, so the pending entry is cleared. |  |  | `d3_UpdateBuildingInteriorState:27` |
| 4 | Any room request? | automatic | `item_selected` | Showing current room | An interior item was selected without a person: the view goes to the room that holds it. | `switches++` | `gm_QueryEntities` `d2_EnterObjektInterior` `d3_UpdateBuildingView` `d3_SetupInteriorScene` `d2_OpenContactEinkaufPanel` | `d3_UpdateBuildingInteriorState:34` |
| 5 | Any room request? | automatic |  | Showing current room | The player asked for no other room, so the same room stays on screen. |  | `d2_OpenContactEinkaufPanel` | `d3_UpdateBuildingInteriorState:38` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateBuildingInteriorState() | Per frame while the interior UI is open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `clicked_room` | input | bool | 0 |  | sv_SelectedObjekt is an object of kind 6 or 2 and the player's UI flags for it contain 0x4000 (may enter). |
| `pending` | input | bool | 0 |  | d2_InsideBuildingActive and d2_EnteredBuilding.objekt are set for this building. |
| `pending_is_current` | input | bool | 0 |  | The pending object is the room already shown. |
| `item_selected` | input | bool | 0 |  | sv_SelectedInteriorItem is set and no person is selected. |
| `switches` | output | int | 0 |  | Room changes carried out. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateBuildingInteriorState` | C source | RELOC | GOLDTL `0x0059a0e0` | [`d3_UpdateBuildingInteriorState.c`](../../../../src/Develop/Units/d3/d3_UpdateBuildingInteriorState.c) |

## Notes

- The three checks are separate if statements, so more than one can run in the same call; the simulator takes the first.
- d2_OpenContactEinkaufPanel runs for building types 0x1e, 0x1f, 0x20 and categories 0x1d and 0x1f (d3_UpdateBuildingInteriorState:40).
- GOLD 0x005913a0 and GOLDDETL 0x0057f400 are RELOC twins.
