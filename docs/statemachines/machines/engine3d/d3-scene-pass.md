# Direct3D scene pass bracket

Generated from [`data/engine3d/d3-scene-pass.json`](../../data/engine3d/d3-scene-pass.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

d3_BeginScenePass opens a Direct3D scene and sets the fog and depth render states for it; d3_EndScenePass switches fog off, unbinds texture and streams and ends the scene. The two globals d3_ScenePassFogActive and d3_LightingEnabled tell draw code which states are live.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-scene-pass)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Direct3D scene pass bracket](../../svg/engine3d/d3-scene-pass.svg)

```mermaid
stateDiagram-v2
    state "No scene open" as s0
    state "Scene open" as s1
    [*] --> s0
    s0 --> s1: begin
    s1 --> s0: end
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No scene open |  | initial | Between passes; draw calls are not allowed on the device. |  |
| Scene open |  | normal | Geometry of one pass (world, overlay, interface models) is being drawn with the fog and depth settings chosen at begin. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No scene open | begin |  | Scene open | The device's BeginScene runs, texture stage 0 is cleared and the material is reset to the scene ambient color. Fog enable (render state 0x1c) follows the argument and the fog color (0x22) is set when fog is on. With depth testing on, depth writes (0xe) are enabled unless only ambient is rendered, and state 0x2f is set to 0x10 in the ambient-only case, 0 otherwise; with depth testing off neither state is written. | `fog_active = fog`<br>`z_mode = depth ? (wbuffer ? 2 : 1) : 0`<br>`z_write = depth ? !ambient_only : -1`<br>`lighting_flag = depth` | `d3_SetScaledMaterial` | `d3_BeginScenePass.c:16` |
| 1 | Scene open | end |  | No scene open | Fog is switched off, texture stage 0 and the vertex and index stream bindings are cleared (vtable slots 0xf4, 0x154, 0x14c) and the device's EndScene runs. | `fog_active = 0` |  | `d3_EndScenePass.c:14` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `begin` | d3_BeginScenePass(fog, color, depth) | The renderer starts drawing one group of geometry and chooses fog and depth testing for it. |
| `end` | d3_EndScenePass() | The renderer finished drawing that group. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `fog` | input | bool | 1 |  | fog argument. |
| `depth` | input | bool | 1 |  | Third argument (named light in the source). It selects the depth test. |
| `wbuffer` | input | bool | 0 |  | d3_WBufferEnabled. |
| `ambient_only` | input | bool | 0 |  | d3_RenderAmbientOnly. |
| `fog_active` | output | bool | 0 |  | d3_ScenePassFogActive. |
| `z_mode` | output | int | 0 | 0 = depth test off, 1 = z-buffer, 2 = w-buffer | Value written to render state 7. |
| `z_write` | output | int | 0 | 0 = depth writes off, 1 = depth writes on, -1 = not set (depth test off) | Value written to render state 0xe; with the depth test off the state is not touched. |
| `lighting_flag` | output | bool | 0 |  | d3_LightingEnabled, a copy of the third argument. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_BeginScenePass` | C source | RELOC | GOLDTL `0x00437160` | [`d3_BeginScenePass.c`](../../../../src/Develop/Units/d3/d3_BeginScenePass.c) |
| `d3_EndScenePass` | C source | RELOC | GOLDTL `0x00437270` | [`d3_EndScenePass.c`](../../../../src/Develop/Units/d3/d3_EndScenePass.c) |

## Notes

- Neither function checks the current state; calling begin twice or end without begin is passed straight to Direct3D.
- In the Direct3D 8 enumeration render state 7 is ZENABLE, 0xe ZWRITEENABLE, 0x1c FOGENABLE, 0x22 FOGCOLOR and 0x2f ZBIAS. Those names are not in the source.
- GOLD and GOLDDE have no row for these two functions; their counterpart d3d_BeginScene (GOLD 0x004385a0 and GOLDDE 0x004385a0) is modelled in d3d-begin-scene-flags.
