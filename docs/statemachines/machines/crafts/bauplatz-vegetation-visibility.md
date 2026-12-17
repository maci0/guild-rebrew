# Building site vegetation visibility

Generated from [`data/crafts/bauplatz-vegetation-visibility.json`](../../data/crafts/bauplatz-vegetation-visibility.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md)

lc_UpdateBuildingVegetation decides whether the decorative vegetation of a building site (Bauplatz) is shown. The plants are hidden as soon as a building stands on the site: the function compares the site's anchor object and every bk_ marker object with the positions of all buildings, using a tolerance of 100 units.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/bauplatz-vegetation-visibility)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 2 | `visible flag of the site's vegetation objects` |

Reviewed: a second reader compared every transition with the code.

![Building site vegetation visibility](../../svg/crafts/bauplatz-vegetation-visibility.svg)

```mermaid
stateDiagram-v2
    state "Vegetation shown" as s0
    state "Vegetation hidden" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: update [anchor_built || marker_built]
    any_state --> s0: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Vegetation shown | `1` | initial | The site is empty, so its bushes and trees are drawn (as many as the detail setting allows). |  |
| Vegetation hidden | `0` | normal | A building occupies the site. All vegetation objects of the site are switched off so they do not poke through the building. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `anchor_built \|\| marker_built` | Vegetation hidden | A building was found on the site, so the vegetation is hidden. | `shown = 0` | `d3_TransformPoint` `gm_StartFilteredEntitySearch` `CompareVector3WithinTolerance` `lc_SetVegetationVisible` | `lc_UpdateBuildingVegetation.c:33` |
| 1 | any state | update |  | Vegetation shown | No building is on the site. The vegetation is shown as far as the detail setting allows: detail 2 shows every object, detail 1 only the first, detail 0 none. | `shown = detail == 2 ? 2 : min(detail, 1)` | `lc_SetVegetationVisible` | `lc_UpdateBuildingVegetation.c:58` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | lc_UpdateBuildingVegetation(site) | d3_ReleaseUnusedSceneObjects refreshes a site. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `anchor_built` | input | bool | 0 |  | A building's scene object lies within 100 units of the site's anchor object (+0x1fc). |
| `marker_built` | input | bool | 0 |  | A building lies within 100 units of one of the site's objects named bk_ or !bk_. |
| `detail` | input | int | 2 | 0..2 | Low byte of d3_GfxDetails, the graphics detail option. |
| `shown` | output | int | 1 | 0 = none, 1 = some, 2 = all | Vegetation objects visible: 0 none, 1 only the first object (detail 1), 2 all. Detail 0 shows none even when no building stands on the site. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `lc_UpdateBuildingVegetation` | C source | RELOC | GOLDTL `0x005983d0` | [`lc_UpdateBuildingVegetation.c`](../../../../src/Develop/DieGildeAddOn/game/lc_UpdateBuildingVegetation.c) |
| `lc_SetVegetationVisible` | C source | RELOC | GOLDTL `0x00598330` | [`lc_SetVegetationVisible.c`](../../../../src/Develop/DieGildeAddOn/game/lc_SetVegetationVisible.c) |

## Notes

- The state is recomputed on every call; the persistent part is the visible flag of each vegetation object in the scene.
- lc_SetVegetationVisible shows object i when i is less than the detail byte or the detail byte is 2.
