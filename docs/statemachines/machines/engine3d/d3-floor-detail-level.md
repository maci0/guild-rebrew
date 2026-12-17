# Terrain mesh detail step

Generated from [`data/engine3d/d3-floor-detail-level.json`](../../data/engine3d/d3-floor-detail-level.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md)

Chooses how coarse the terrain mesh is drawn. Bits 2 to 4 of the floor's render flags hold one of three modes, and d3_FloorDetailStep holds the matching grid step 1, 2 or 4. The main view follows the terrain detail option, except that small 64 cell floors and wide city maps always use the finest mesh. Secondary render contexts never use step 4.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-floor-detail-level)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 11 | `floor->renderFlags bits 2..4, d3_FloorDetailStep` |

Reviewed: a second reader compared every transition with the code.

![Terrain mesh detail step](../../svg/engine3d/d3-floor-detail-level.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Pick step" as s0
    state "Apply if changed" as s1
    state "Step 1, full mesh" as s2
    state "Step 2, half mesh" as s3
    state "Step 4, quarter mesh" as s4
    state "any state" as any_state
    [*] --> s2
    any_state --> s0: update [has_floor]
    s0 --> s1: [main_ctx && (small_floor || wide_map)]
    s0 --> s1: [main_ctx && setting == 0]
    s0 --> s1: [main_ctx && setting == 1]
    s0 --> s1: [main_ctx && setting == 2]
    s0 --> s1: [main_ctx]
    s0 --> s1: [setting == 2]
    s0 --> s1
    s1 --> s2: [mode == 1]
    s1 --> s3: [mode == 2]
    s1 --> s4
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Pick step |  | choice | The context, the floor size and the option decide the mesh step. |  |
| Apply if changed |  | choice | The floor mesh is only rebuilt when the mode really changed or the caller forces it. |  |
| Step 1, full mesh | `mode bits = 1` | initial | Every terrain cell is drawn. The ground looks smoothest. |  |
| Step 2, half mesh | `mode bits = 2` | normal | Every second cell is drawn. |  |
| Step 4, quarter mesh | `mode bits = 4` | normal | Every fourth cell is drawn. The coarsest and cheapest terrain. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `has_floor` | Pick step | The current mode is remembered and a new one is chosen. | `old = mode` |  | `d3_UpdateSceneDetailLevel.c:100` |
| 1 | Pick step | automatic | `main_ctx && (small_floor \|\| wide_map)` | Apply if changed | Small floors and wide city maps always get the full mesh, whatever the option says. | `mode = 1`<br>`step = 1` |  | `d3_UpdateSceneDetailLevel.c:103` |
| 2 | Pick step | automatic | `main_ctx && setting == 0` | Apply if changed | Option value 0 selects the coarsest mesh. | `mode = 4`<br>`step = 4` |  | `d3_UpdateSceneDetailLevel.c:115` |
| 3 | Pick step | automatic | `main_ctx && setting == 1` | Apply if changed | Option value 1 selects the half mesh. | `mode = 2`<br>`step = 2` |  | `d3_UpdateSceneDetailLevel.c:121` |
| 4 | Pick step | automatic | `main_ctx && setting == 2` | Apply if changed | Option value 2 selects the full mesh. | `mode = 1`<br>`step = 1` |  | `d3_UpdateSceneDetailLevel.c:127` |
| 5 | Pick step | automatic | `main_ctx` | Apply if changed | Any other option value leaves the mode and d3_FloorDetailStep as they were. The local step stays 0, so a forced call rebuilds the floor with d3_SetFloorDetailLevel(floor, 0, 1), the full mesh level, whatever the stored mode says. |  |  | `d3_UpdateSceneDetailLevel.c:102` |
| 6 | Pick step | automatic | `setting == 2` | Apply if changed | A secondary view uses the full mesh only at option value 2. d3_FloorDetailStep is not written on this path. | `mode = 1`<br>`step = 1` |  | `d3_UpdateSceneDetailLevel.c:135` |
| 7 | Pick step | automatic |  | Apply if changed | A secondary view otherwise uses the half mesh and never the quarter mesh. | `mode = 2`<br>`step = 2` |  | `d3_UpdateSceneDetailLevel.c:140` |
| 8 | Apply if changed | automatic | `mode == 1` | Step 1, full mesh | The floor is in full mesh mode. d3_SetFloorDetailLevel(floor, step >> 1, 1) runs only if the mode changed or force is set. |  | `d3_SetFloorDetailLevel` | `d3_UpdateSceneDetailLevel.c:146` |
| 9 | Apply if changed | automatic | `mode == 2` | Step 2, half mesh | The floor is in half mesh mode. The rebuild call runs only if the mode changed or force is set. |  | `d3_SetFloorDetailLevel` | `d3_UpdateSceneDetailLevel.c:146` |
| 10 | Apply if changed | automatic |  | Step 4, quarter mesh | The floor is in quarter mesh mode. The rebuild call runs only if the mode changed or force is set. |  | `d3_SetFloorDetailLevel` | `d3_UpdateSceneDetailLevel.c:146` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateSceneDetailLevel(floor, force) | Called when the view or the detail option may have changed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_floor` | input | bool | 1 |  | The floor pointer passed in is not null. |
| `main_ctx` | input | bool | 1 |  | d3_CurrentContextIndex is 0: the main 3D view. |
| `small_floor` | input | bool | 0 |  | The first int of the floor is 0x40 (a 64 cell floor). |
| `wide_map` | input | bool | 0 |  | d2_CityMapWidth is at least 0x780 (1920). |
| `setting` | input | int | 0 | 0 = option that selects step 4, 1 = option that selects step 2, 2 = option that selects step 1 | d3_TerrainDetailSetting, the terrain detail option. |
| `force` | input | bool | 0 |  | Second argument: rebuild even if the mode did not change. |
| `step` | output | int | 1 | 1 = every cell, 2 = every second cell, 4 = every fourth cell | Grid step handed to the floor (unit). |
| `mode` | internal | int | 1 | 1 = step 1, 2 = step 2, 4 = step 4 | Bits 2 to 4 of floor renderFlags. |
| `old` | internal | int | 1 |  | Mode before the call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateSceneDetailLevel` | C source | RELOC | GOLDTL `0x00516de0` | [`d3_UpdateSceneDetailLevel.c`](../../../../src/Develop/Units/d3/d3_UpdateSceneDetailLevel.c) |

## Notes

- Which option label (low, medium, high) the player sees for setting 0, 1, 2 is not in this file. The code makes 0 the coarsest and 2 the finest mesh.
- Gold 0x005135c0 has the same decisions and also sets the floor tile texture resolution: 0x80 at step 4, else 0x40 (d3_SetFloorTextureResolution), and calls d3_SetFloorRenderMode instead.
- The initial state step-1 is a placeholder. The real initial mode comes from the loaded floor.
