# Construction site stage meshes

Generated from [`data/engine3d/d3-build-stage-meshes.json`](../../data/engine3d/d3-build-stage-meshes.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

A building under construction is a scene object named he_<id> on the town map whose child meshes carry stage numbers in their names. d3_UpdateBuildStageMeshes shows the children that belong to the current build stage of the construction action, hides the site before work starts, and destroys it and reveals the finished building once the stage counter passes the total.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-build-stage-meshes)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 4 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Construction site stage meshes](../../svg/engine3d/d3-build-stage-meshes.svg)

```mermaid
stateDiagram-v2
    state "Not started" as s0
    state "Under construction" as s1
    state "All stages shown" as s2
    state "Site removed" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: update [stage == -1 && has_site]
    any_state --> s3: update [stage ＞ total]
    any_state --> s2: update [stage == total]
    any_state --> any_state: update [!has_site]
    any_state --> s1: update
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not started | `-1` | initial | The site object exists but everything is hidden: the plot looks empty. |  |
| Under construction | `0..total-1` | normal | Scaffolding and wall parts appear stage by stage as the craftsmen work. |  |
| All stages shown | `= total` | normal | The stage counter equals the total. The site is left as it is for one step. |  |
| Site removed | `> total` | final | The construction model is gone and the real building model stands in its place. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `stage == -1 && has_site` | Not started | Construction has not begun. All parts are switched to scene kind 5, taken out of the cell tree and hidden. |  | `d3_VisitSceneObjects` `d3_RemoveSubTreeFromCellTree` `d3_SetSubtreeVisible` | `d3_UpdateBuildStageMeshes:43` |
| 1 | any state | update | `stage > total` | Site removed | The building is finished: the finished model is made visible and the construction site object is destroyed. |  | `gm_SearchTable67` `d3_SetSubtreeVisible` `d3_DestroyObject` | `d3_UpdateBuildStageMeshes:128` |
| 2 | any state | update | `stage == total` | All stages shown | The last stage is reached but the hand-over has not happened yet; nothing changes on screen. |  |  | `d3_UpdateBuildStageMeshes:50` |
| 3 | any state | update | `!has_site` | same state | No construction site object exists for this action, so there is nothing to show. |  |  | `d3_UpdateBuildStageMeshes:50` |
| 4 | any state | update |  | Under construction | Each part is shown or hidden by the numbers at the end of its name: one number means visible from that stage on, two numbers mean visible only between them. | `updates++` | `d3_VisitSceneObjects` `d3_SetSubtreeVisible` | `d3_UpdateBuildStageMeshes:101` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateBuildStageMeshes(action) | Called when the construction action advances. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `stage` | input | int | -1 | -1..20 | Current build stage at +0xc8 of the action record. |
| `total` | input | int | 5 | 0..19 | Number of stages at +0xc4. |
| `has_site` | input | bool | 1 |  | The scene object he_<id> exists. |
| `updates` | output | int | 0 |  | Stage visibility passes. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateBuildStageMeshes` | C source | RELOC | GOLDTL `0x00573e10` | [`d3_UpdateBuildStageMeshes.c`](../../../../src/Develop/Units/d3/d3_UpdateBuildStageMeshes.c) |

## Notes

- Name rule (d3_UpdateBuildStageMeshes:83-114): up to two trailing _NN groups are parsed. With one number N the part is visible when stage >= N. With two numbers the part is visible when the last number >= stage >= the one before it.
- The function switches to scene context 0 (town map) and restores the previous context at the end (d3_UpdateBuildStageMeshes:17,131). Parts also get their pick mask cleared so the site cannot be clicked part by part (d3_UpdateBuildStageMeshes:72).
- GOLD 0x0056ba20 and GOLDDETL 0x00559d90 are RELOC twins; the flag byte and mask differ per edition (BUILD_MESH_FLAG_OFFSET).
