# Building entry request

Generated from [`data/ui/ui-d2-enter-building-objekt.json`](../../data/ui/ui-d2-enter-building-objekt.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Requests that the view moves into a building or into one of its rooms (Objekt, a room or object record inside a Gebaeude). The request sets d2_InsideBuildingActive and either throws control back to the world HUD loop, which performs the entry, or asks the open dialogs to close first. A second request is ignored while one is pending.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-enter-building-objekt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 3 | 15 | `d2_InsideBuildingActive` |

Reviewed: a second reader compared every transition with the code.

![Building entry request](../../svg/ui/ui-d2-enter-building-objekt.svg)

```mermaid
stateDiagram-v2
    state "0 No entry pending" as s0
    state "Resolve target and route" as s1
    state "1 Entry pending" as s2
    [*] --> s0
    s0 --> s0: request [!no_cutscene_flag]
    s0 --> s0: request [barred]
    s0 --> s1: request
    s2 --> s2: request
    s1 --> s0: [!room_found && same_building && !interior_shown]
    s1 --> s2: [!room_found]
    s1 --> s2: [room_is_current && nested ＞ 0]
    s1 --> s0: [room_is_current]
    s1 --> s2: [same_building && is_plain_type && room_shown]
    s1 --> s2: [same_building && is_plain_type]
    s1 --> s2: [!is_plain_type && !is_warehouse]
    s1 --> s2
    s2 --> s2: hud-consumes [room_found && entry_locked]
    s2 --> s2: hud-consumes [room_found && (is_plain_type || !is_warehouse)]
    s2 --> s0: hud-consumes
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 No entry pending | `0` | initial | The player is not on the way into a building. |  |
| Resolve target and route |  | choice | The building and room are stored in d2_EnteredBuildingEntity and d2_EnteredBuildingObjekt and the flag is set to 1 before the routing below. |  |
| 1 Entry pending | `1` | normal | The entry is announced. The world HUD loop sees the flag, enters the building or room and clears the flag. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 No entry pending | request | `!no_cutscene_flag` | 0 No entry pending | During a cutscene or another no interruption frame mask nobody may enter a building. |  |  | `0x0052693f` |
| 1 | 0 No entry pending | request | `barred` | 0 No entry pending | A jailed or captive player may only enter the kind of building that holds them. |  |  | `0x00526994` |
| 2 | 0 No entry pending | request |  | Resolve target and route | The request is accepted. For a Kontor (type 0x47) the room is always the main room 0xfd. | `close_requested = 0`<br>`thrown_to_hud = 0` | `gm_QueryEntities` | `0x00526a1a` |
| 3 | 1 Entry pending | request |  | 1 Entry pending | An entry is already pending, so further requests are dropped. |  |  | `0x0052692f` |
| 4 | Resolve target and route | automatic | `!room_found && same_building && !interior_shown` | 0 No entry pending | The room does not exist and the player is already visiting this building: nothing to do. |  |  | `0x00526b5f` |
| 5 | Resolve target and route | automatic | `!room_found` | 1 Entry pending | No room record: the building itself is entered. All dialogs are abandoned and the HUD loop takes over. | `thrown_to_hud = 1` | `main_ExitToFrameHandler` | `0x00526b2a` |
| 6 | Resolve target and route | automatic | `room_is_current && nested > 0` | 1 Entry pending | The player is already in that room. Only the dialogs above the room view are closed. | `close_requested = nested` |  | `0x00526b4b` |
| 7 | Resolve target and route | automatic | `room_is_current` | 0 No entry pending | Already in that room with no dialog open: nothing to do. |  |  | `0x00526b5f` |
| 8 | Resolve target and route | automatic | `same_building && is_plain_type && room_shown` | 1 Entry pending | Another room of the building the player is in: the new room id is stored in the building and the dialogs plus the current room loop are closed. | `close_requested = nested + 1` |  | `0x00526a76` |
| 9 | Resolve target and route | automatic | `same_building && is_plain_type` | 1 Entry pending | Same building, no room shown yet: the dialogs are closed and the building loop picks the new room. | `close_requested = nested` |  | `0x00526a8e` |
| 10 | Resolve target and route | automatic | `!is_plain_type && !is_warehouse` | 1 Entry pending | A different building with its own room scenes: the room scene is loaded in advance if needed, then control is thrown to the HUD loop. | `thrown_to_hud = 1` | `init_EnsureObjektSceneContext` `init_LoadObjektScene` `main_ExitToFrameHandler` | `0x00526ae1` |
| 11 | Resolve target and route | automatic |  | 1 Entry pending | A different building without preloading: control is thrown to the HUD loop. | `thrown_to_hud = 1` | `main_ExitToFrameHandler` | `0x00526b2a` |
| 12 | 1 Entry pending | hud-consumes | `room_found && entry_locked` | 1 Entry pending | A room was requested but the building has mask 1 in byte +0x5a. The HUD loop copies the room id into the building and runs the next frame; the flag stays set until other code clears it. |  |  | `d2_RunWorldHudLoop.c:207` |
| 13 | 1 Entry pending | hud-consumes | `room_found && (is_plain_type \|\| !is_warehouse)` | 1 Entry pending | The HUD loop enters the interior (plain building type) or runs the visit (other non-warehouse). Neither callee clears the flag after a successful entry; they clear it only when gm_CanEnterGebaeude refuses (d2_EnterGebaeudeInterior.c:97, gm_RunGebaeudeVisit.c:112). Inside, the interior loops call d3_UpdateBuildingInteriorState, which moves to the requested room and clears the flag once the main room 0xfd is the requested one (d3_UpdateBuildingInteriorState.c:57). |  | `d3_SnapCameraToEntity` `d2_EnterGebaeudeInterior` `gm_RunGebaeudeVisit` | `d2_RunWorldHudLoop.c:211` |
| 14 | 1 Entry pending | hud-consumes |  | 0 No entry pending | A warehouse, or a request without a room, only moves the camera to the building, and the HUD loop clears the flag. |  | `d3_FocusCameraOnEntity` | `d2_RunWorldHudLoop.c:230` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | d2_EnterBuildingObjekt(building, room id, entry name) | The player or game code wants the view to move into a building or one of its rooms, for example after a click on a door or a pick on the city map. |
| `hud-consumes` | World HUD loop handles the pending entry | The world HUD loop notices the pending entry on its next pass and carries it out. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `no_cutscene_flag` | input | bool | 1 |  | main_LoopFlags & 0x10000 is clear. |
| `barred` | input | bool | 0 |  | The local player is blocked (jailed or captive) and the building is not prototype class 6, nor class 4 with the player as subject. |
| `room_found` | input | bool | 1 |  | gm_QueryEntities found the room record and its id is nonzero. |
| `room_is_current` | input | bool | 0 |  | The room record is sv_SelectedBuilding, the room shown now. |
| `same_building` | input | bool | 0 |  | The building is the one already visited or shown. |
| `is_plain_type` | input | bool | 0 |  | gm_CheckEntityType(building) is nonzero. |
| `is_warehouse` | input | bool | 0 |  | gm_IsWarehouse(building) is nonzero. |
| `room_shown` | input | bool | 0 |  | sv_SelectedBuilding is not 0. |
| `interior_shown` | input | bool | 0 |  | d2_InteriorBuilding is not 0. |
| `nested` | input | int | 0 | 0.. | main_FrameLoopDepth - main_BaseFrameLoopDepth, dialogs open above the HUD loop. |
| `entry_locked` | input | bool | 0 |  | Byte +0x5a of the entered building has mask 1 while a room is requested. The world HUD loop then does nothing with the request (d2_RunWorldHudLoop.c:207). |
| `close_requested` | output | int | 0 |  | Value written to d2_DialogCloseRequested. |
| `thrown_to_hud` | output | bool | 0 |  | main_ExitToFrameHandler(d2_RunWorldHudLoop) was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_EnterBuildingObjekt` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00526920` | [`d2_EnterBuildingObjekt.c`](../../../../src/Develop/Units/d2.v1/d2_EnterBuildingObjekt.c) |
| `d2_RunWorldHudLoop` | C source | RELOC | GOLDTL `0x0059a340` | [`d2_RunWorldHudLoop.c`](../../../../src/Develop/Units/d2.v1/d2_RunWorldHudLoop.c) |

## Notes

- The C body is SIZE_MISMATCH in GOLDTL and GOLDDETL (585 bytes). Branch order and the writes to 0x7e2700 (flag), 0x774654 (close counter) and 0x7746cc (selected room) were read from the GOLDTL listing.
- GOLDDETL (0x0050fbe0) has no test of main_LoopFlags & 0x10000: its listing goes from the pending flag test at 0x0050fbef straight to the local player slot load at 0x0050fbf5, where GOLDTL tests the flag at 0x00526935. In GOLDDETL an entry request is therefore also accepted during a cutscene frame mask.
- Other code also clears the flag: gm_RunGebaeudeVisit, gm_IsGebaeudeOpen, sv_HandleObjects, cut_UpdateCutscenes, d3_UpdateBuildingInteriorState, d2_RunKanoneUI and d2_RunRoundSummaryDialog. Those paths belong to other slices.
- d2_HandleEntityChooser is one caller: it picks a building on the city map and requests the entry (machine ui-d2-entity-chooser).
