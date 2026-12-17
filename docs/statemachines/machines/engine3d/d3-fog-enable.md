# Scene fog and far plane cutoff

Generated from [`data/engine3d/d3-fog-enable.json`](../../data/engine3d/d3-fog-enable.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

d3_FogEnabled says whether distance fog is on. A fog range with start below end turns it on: when fog was off the current far plane is saved in d3_FogCutoffZ, and a fog end nearer than the cutoff pulls the far plane in to the fog end. An empty range turns fog off and puts the far plane back to the saved cutoff. Each call also stores the fog colour.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-fog-enable)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `d3_FogEnabled` |

Reviewed: a second reader compared every transition with the code.

![Scene fog and far plane cutoff](../../svg/engine3d/d3-fog-enable.svg)

```mermaid
stateDiagram-v2
    state "Fog off" as s0
    state "Fog on" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: set-fog [gold_hw && start_lt_end]
    s1 --> s1: set-fog [gold_hw && start_lt_end]
    s1 --> s0: set-fog [gold_hw && !start_lt_end]
    s0 --> s0: set-fog [gold_hw && !start_lt_end]
    any_state --> any_state: set-fog [!gold_hw]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Fog off | `0` | initial | No distance fog; the far plane is the viewport's own far plane. |  |
| Fog on | `1` | normal | Distance fog fades objects between d3_FogStart and d3_FogEnd, and nothing is drawn beyond the fog end when it is nearer than the saved cutoff. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Fog off | set-fog | `gold_hw && start_lt_end` | Fog on | Fog is switched on. The current far plane is saved as the cutoff, the far plane is moved to the fog end when that is nearer, the scene cache is dropped and (TL) render states 0x24 and 0x25 get the fog start and end. | `fog = 1` | `d3_SetFogRange` `d3_SetViewport` `d3_InvalidateSceneRenderCache` | `d3_fog.c:113` |
| 1 | Fog on | set-fog | `gold_hw && start_lt_end` | Fog on | A new fog range while fog is on: when it changed, the far plane is compared with the saved cutoff (not the current far plane) and moved to the new fog end when that is nearer. |  | `d3_SetFogRange` `d3_SetViewport` `d3_InvalidateSceneRenderCache` | `d3_fog.c:43` |
| 2 | Fog on | set-fog | `gold_hw && !start_lt_end` | Fog off | Fog is switched off and the far plane is restored to the saved cutoff. | `fog = 0` | `d3_SetViewport` | `d3_fog.c:125` |
| 3 | Fog off | set-fog | `gold_hw && !start_lt_end` | Fog off | An empty range while fog is off only records the scene fog values and colour. |  |  | `d3_fog.c:138` |
| 4 | any state | set-fog | `!gold_hw` | same state | Gold without hardware rendering or fog caps ignores the request. |  |  | `d3_fog.c:75` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set-fog` | d3_SetFog(start, end, colour) | Scene setup or a script sets the fog range and colour (Gold: d3_SetFogParameters). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `start_lt_end` | input | bool | 0 |  | The requested fog start is below the fog end, so the range is not empty. |
| `range_changed` | input | bool | 1 |  | The requested start or end differs from d3_FogStart or d3_FogEnd. d3_SetFogRange returns at once when both are equal. |
| `end_before_cutoff` | input | bool | 0 |  | The fog end is nearer than the far plane limit (d3_FogCutoffZ while fog is on, the current far plane while it is off). |
| `gold_hw` | input | bool | 1 |  | Gold only: hardware rendering is on (byte 0x00633450) and the device caps byte 0x00fe798d has bit 0x20. d3_SetFogParameters does nothing otherwise. Always 1 in TL. |
| `fog` | output | bool | 0 |  | d3_FogEnabled. Read by the scene frame renderer to fog the floor and objects. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SetFog` | C source | RELOC | GOLDTL `0x00438920` | [`d3_fog.c`](../../../../src/Develop/Units/d3/d3_fog.c) |
| `d3_SetFogRange` | C source | RELOC | GOLDTL `0x00438840` | [`d3_fog.c`](../../../../src/Develop/Units/d3/d3_fog.c) |
| `d3_SetFogParameters` | C source | RELOC | GOLD `0x0043a6f0` | [`d3_fog.c`](../../../../src/Develop/Units/d3/d3_fog.c) |

## Notes

- The far plane change in d3_SetFogRange (d3_fog.c:50) and the scene cache invalidation (line 63) are skipped when the range equals the stored one (line 36).
- The Gold d3_SetFogParameters does not set render states 0x24 and 0x25; the TL d3_SetFog does (d3_fog.c:118 to 121).
- d3_SceneFogStart and d3_SceneFogEnd are stored in both branches; d3_FogColor is stored on every accepted call.
