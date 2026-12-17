# GOLD floor texture mode switch

Generated from [`data/engine3d/d3-floor-texture-mode.json`](../../data/engine3d/d3-floor-texture-mode.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md) / [Floor chunk LOD step with hysteresis](d3-floor-chunk-lod.md)

A global byte (GOLD 0x0063373c) holds the floor texture mode, set from the floor mipmapping option. A change reloads the floor texture slot and refreshes the textures of the current floor and of every other scene context floor.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-floor-texture-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![GOLD floor texture mode switch](../../svg/engine3d/d3-floor-texture-mode.svg)

```mermaid
stateDiagram-v2
    state "Textures match mode" as s0
    state "Refreshing floors" as s1
    [*] --> s0
    s0 --> s1: set [c != mode]
    s0 --> s0: set
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Textures match mode |  | initial | All terrain textures were loaded with the stored mipmapping mode. |  |
| Refreshing floors |  | normal | Walks the context slots from 0x00fd7c4c in steps of 0x3e0 and skips the current floor, which was refreshed first. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Textures match mode | set | `c != mode` | Refreshing floors | The option changed: terrain textures are reloaded for the town map in view and for every other loaded scene context. | `mode = c`<br>`refreshes++` | `d3_ReloadFloorTextureSlot` `d3_RefreshFloorTexturesIfPresent` | `d3_SetFloorTextureMode.c:18` |
| 1 | Textures match mode | set |  | Textures match mode | The option is unchanged: nothing is reloaded. |  |  | `d3_SetFloorTextureMode.c:14` |
| 2 | Refreshing floors | automatic |  | Textures match mode | All floors have their textures in the new mode. |  |  | `d3_SetFloorTextureMode.c:27` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | d3_SetFloorTextureMode(c) | The floor mipmapping option was applied from the options menu or at startup. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `c` | input | int | 1 | 0..255 | Requested mode byte. |
| `mode` | internal | int | 0 | 0..255 | Stored mode byte. |
| `refreshes` | output | int | 0 |  | Refresh passes run. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SetFloorTextureMode` | C source | RELOC | GOLD `0x0043f930` | [`d3_SetFloorTextureMode.c`](../../../../src/Develop/Units/d3/d3_SetFloorTextureMode.c) |

## Notes

- Callers: d3_SetTextureQuality and d2_RunIntroCutsceneGate (d3_OptFloorMipmapping). Only a GOLD address is listed.
