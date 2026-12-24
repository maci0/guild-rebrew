# World and building view setup

Generated from [`data/engine3d/d3-scene-view-context.json`](../../data/engine3d/d3-scene-view-context.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md)

The 3D view is prepared either for the town map or for a building. d3_ResetWorldSceneState sets up the town: player camera pose, all free characters visible, season textures, exterior lighting, floor fog clamp on. d3_UpdateBuildingView sets up a building or one of its rooms: lighting defaults, season, fog clamp off, furniture slot visibility, and only the characters that belong to the building are shown.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-scene-view-context)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![World and building view setup](../../svg/engine3d/d3-scene-view-context.svg)

```mermaid
stateDiagram-v2
    state "Town map" as s0
    state "Building view" as s1
    state "Room view" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: reset-world [town_context]
    any_state --> any_state: reset-world
    any_state --> s2: view-building [context_matches && is_room]
    any_state --> s1: view-building [context_matches]
    any_state --> any_state: view-building [is_room]
    any_state --> any_state: view-building
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Town map |  | initial | The player sees the town from above. Free characters are visible, terrain fog is active and daylight drives the lighting. |  |
| Building view |  | normal | The player looks at a building scene with exterior lighting defaults. Furniture and item slots show what the building owns and only its people are visible. | [Building furniture slot visibility](d3-building-slot-visibility.md) |
| Room view |  | normal | The player is inside a room object of the building, lit with interior defaults. | [Building interior room switch](d3-building-interior-room-switch.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | reset-world | `town_context` | Town map | The town view is restored. The camera goes back to the pose saved for the player (or a default height of one third), the season is applied to plants and terrain, and fog density follows the options. | `fog_clamp = 1`<br>`interior_light = 0` | `d3_SetCameraHeightFraction` `ch_EnsureCharacterMeshes` `ch_SetVisible` `d3_UpdateEntityTextureVariant` `d3_TraverseSceneObjects` `d3_SetExteriorLightingDefaults` `d3_UpdateTerrainSeasonTextures` `d3_UpdateSceneDetailLevel` `d3_UpdateDaylightPhase` `d3_PrecacheAllSceneTextures` | `d3_ResetWorldSceneState:58` |
| 1 | any state | reset-world |  | same state | Another scene context is current, so the town setup must not run. |  |  | `d3_ResetWorldSceneState:9` |
| 2 | any state | view-building | `context_matches && is_room` | Room view | A room of the building is shown: interior light, no terrain fog, furniture according to what is installed, and only the people who are in this building. | `fog_clamp = 0`<br>`interior_light = 1` | `d3_SetInteriorLightingDefaults` `d3_FindSceneObject` `d3_SetSubtreeVisible` `d3_TraverseSceneObjects` `ch_CollectContextCharacters` `d3_UpdateBuildingSlotVisibility` `gm_UpdateResidenceOwnerDecor` `ch_SetVisible` `ch_PlaceOnGround` | `d3_UpdateBuildingView:59` |
| 3 | any state | view-building | `context_matches` | Building view | The building's own scene is shown with exterior light. Up to 4 (category 1) or 8 employees are made visible; other characters of the scene are hidden. | `fog_clamp = 0`<br>`interior_light = 0` | `d3_SetExteriorLightingDefaults` `d3_FindSceneObject` `d3_SetSubtreeVisible` `d3_TraverseSceneObjects` `ch_CollectContextCharacters` `d3_UpdateBuildingSlotVisibility` `gm_UpdateResidenceOwnerDecor` `ch_SetVisible` `ch_PlaceOnGround` | `d3_UpdateBuildingView:59` |
| 4 | any state | view-building | `is_room` | same state | The building is not the one on screen. Only the lighting defaults were switched before the early return; nothing visible is rearranged. | `interior_light = 1` | `d3_SetInteriorLightingDefaults` | `d3_UpdateBuildingView:29` |
| 5 | any state | view-building |  | same state | Same early return for a main building record: exterior defaults are set and the call ends. | `interior_light = 0` | `d3_SetExteriorLightingDefaults` | `d3_UpdateBuildingView:29` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `reset-world` | d3_ResetWorldSceneState() | The game returns to, or first shows, the town map. |
| `view-building` | d3_UpdateBuildingView(building, queryId) | The player enters or looks into a Gebaeude (building), or its contents changed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `town_context` | input | bool | 1 |  | d3_CurrentContextIndex is 0, the town map scene. |
| `is_room` | input | bool | 0 |  | The queried entity of the building exists and is not the building's main record (type is not 0xfd): the view is a room object with its own scene context. |
| `context_matches` | input | bool | 1 |  | The current scene context is the one of the building or room, and no other building is being visited or entered. |
| `fog_clamp` | output | bool | 1 |  | d3_FloorFogClampEnabled: distance fog follows the visible terrain. |
| `interior_light` | output | bool | 0 |  | Interior lighting defaults were applied last. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ResetWorldSceneState` | C source | RELOC | GOLDTL `0x00516f60` | [`d3_ResetWorldSceneState.c`](../../../../src/Develop/Units/d3/d3_ResetWorldSceneState.c) |
| `d3_UpdateBuildingView` | C source | RELOC | GOLDTL `0x005167c0` | [`d3_UpdateBuildingView.c`](../../../../src/Develop/Units/d3/d3_UpdateBuildingView.c) |

## Sub-machines

- [Building furniture slot visibility](d3-building-slot-visibility.md): Callback run for every node of a building scene. Nodes tagged with an Objekt (item) prototype id are furniture or equipment slots: they are shown when the building owns the matching item or room, hidden otherwise, and made clickable when the player may enter them. Nodes named no_... are placeholders shown only while the item is missing, and pfl_ / vg_ nodes (plants, vegetation) get the texture set of the season.
- [Building interior room switch](d3-building-interior-room-switch.md): While the player is inside a building, d3_UpdateBuildingInteriorState checks three requests to change the room: a clicked enterable object, a pending entry recorded earlier, and a selected interior item. Each one enters the object's interior, rebuilds the building view and sets up the interior scene.
- [Character work animation scripts in buildings](d3-building-scene-scripts.md): Inside a building every visible character can run one location script that animates what the character is doing: a job named after its current action, or meister (master at work), pause (break), faulenzen (idling), besucher (visitor) or bewohner (resident). d3_UpdateBuildingSceneScripts starts a free numbered variant of the script per character and asks it to exit when the character stops working there.
- [Rubber band character selection mark](d3-character-box-selection.md): While the player drags a selection box, d3_UpdateCharacterBoxSelection follows the cursor with the box corner and marks every selectable character whose projected reference point lies inside the box. The mark is the byte at +0x188 of the character.

## Notes

- d3_UpdateBuildingView also sets ch_RenderSceneId and evt_ActiveContextId to the building (d3_UpdateBuildingView:40-46), limits lighting updates to 0x800 vertices (d3_UpdateBuildingView:61), shows the Pflanzen (plant) map entries for building type 0x1e (d3_UpdateBuildingView:67) and updates the owner decoration of residences (d3_UpdateBuildingView:73).
- The scene node named ordner_DETAILS (German for details folder; string s_6a1fdc at 0x006a1fdc) is found with d3_FindSceneObject and its whole subtree is shown or hidden by the d3_GfxDetails option (d3_UpdateBuildingView:31).
- d3_ResetWorldSceneState notifies the scene hook with code 4 (d3_ResetWorldSceneState:54) and precaches textures in mode 0 after a context switch, otherwise mode 1 (d3_ResetWorldSceneState:62).
- GOLD (0x00513770, 0x00513080) and GOLDDETL (0x005019d0, 0x00501230) are RELOC twins. GOLD does not call d3_SetExteriorLightingDefaults in the world reset (d3_ResetWorldSceneState:48).
