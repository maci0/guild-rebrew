# Frame start render switches (Gold)

Generated from [`data/engine3d/d3d-begin-scene-flags.json`](../../data/engine3d/d3d-begin-scene-flags.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

Gold only: d3d_BeginScene opens a Direct3D frame and sets the per frame switches from its arguments: fog on or off with its colour, and the depth buffer on or off. The two choices are remembered in d3d_AlternateBlend (fog) and d3d_BlendDisablesZWrite (depth) for d3d_SetBlendAndAlphaState.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3d-begin-scene-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 3 (Component) | 4 | 4 | `d3d_AlternateBlend (fog), d3d_BlendDisablesZWrite (depth)` |

Reviewed: a second reader compared every transition with the code.

![Frame start render switches (Gold)](../../svg/engine3d/d3d-begin-scene-flags.svg)

```mermaid
stateDiagram-v2
    state "No fog, no depth" as s0
    state "Depth only" as s1
    state "Fog only" as s2
    state "Fog and depth" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s3: begin [fog_arg && depth_arg]
    any_state --> s2: begin [fog_arg]
    any_state --> s1: begin [depth_arg]
    any_state --> s0: begin
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No fog, no depth |  | initial | A pass without fog or depth: nothing fades with distance and draw order decides what is on top. Callers in the source are d3_CreateSceneResource (0, 0, 0) and the sky dome pass when fog is off. |  |
| Depth only |  | normal | A 3D pass without fog. |  |
| Fog only |  | normal | Fog without depth testing. The sky dome pass uses it when fog is on: d3_UpdateAndRenderSky calls d3d_BeginScene(d3_FogEnabled, colour, 0) (GOLD.d3_UpdateAndRenderSky:44). |  |
| Fog and depth |  | normal | The normal outdoor 3D pass: far objects fade into the fog colour and the depth buffer sorts the scene. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | begin | `fog_arg && depth_arg` | Fog and depth | The fog colour (state 0x22) is set, fog (0x1c) switched on and the depth buffer (state 7) set to the device's depth mode d3d_UsedCard.info.zmode. | `fog = 1`<br>`depth = 1`<br>`zwrite = !no_zwrite` | `BeginScene` `SetTexture` `SetRenderState` `d3d_LogResultError` | `d3d_BeginScene:47` |
| 1 | any state | begin | `fog_arg` | Fog only | Fog is switched on, depth testing and depth writes are switched off. | `fog = 1`<br>`depth = 0`<br>`zwrite = 0` | `BeginScene` `SetTexture` `SetRenderState` `d3d_LogResultError` | `d3d_BeginScene:61` |
| 2 | any state | begin | `depth_arg` | Depth only | Fog is switched off and the fog colour left as it was. The depth buffer is on. | `fog = 0`<br>`depth = 1`<br>`zwrite = !no_zwrite` | `BeginScene` `SetTexture` `SetRenderState` `d3d_LogResultError` | `d3d_BeginScene:72` |
| 3 | any state | begin |  | No fog, no depth | The frame is drawn flat, without fog and without depth: later drawing covers earlier drawing. | `fog = 0`<br>`depth = 0`<br>`zwrite = 0` | `BeginScene` `SetTexture` `SetRenderState` `d3d_LogResultError` | `d3d_BeginScene:95` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `begin` | d3d_BeginScene(fog, colour, depth) | The renderer starts a frame or a render pass. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `fog_arg` | input | bool | 0 |  | First argument: the frame uses distance fog. |
| `depth_arg` | input | bool | 1 |  | Third argument (named light in the C text): the frame uses the depth buffer. |
| `no_zwrite` | input | bool | 0 |  | d3d_balpha: alpha blending is on, so depth writes stay off. |
| `fog` | output | bool | 0 |  | d3d_AlternateBlend, the remembered fog switch. d3d_SetBlendAndAlphaState turns fog off for additive blending and on again for normal blending only when it is set. |
| `depth` | output | bool | 0 |  | d3d_BlendDisablesZWrite, the remembered depth switch. When it is set, d3d_SetBlendAndAlphaState turns depth writes off as blending starts and on again as it ends. |
| `zwrite` | output | bool | 0 |  | Render state 0xe (D3DRENDERSTATE_ZWRITEENABLE) as set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3d_BeginScene` | C source | RELOC | GOLD `0x004385a0` | [`d3_d3d.c`](../../../../src/Develop/Units/d3/d3_d3d.c) |

## Notes

- Every call also clears texture stage 0 and sets the alpha test: reference 0xbf (state 0x18) and function 5, greater (state 0x19). Pixels with alpha of 191 or less are discarded where alpha testing is enabled.
- Render state numbers follow the DirectX 6 enum: 7 ZENABLE, 0xe ZWRITEENABLE, 0x18 ALPHAREF, 0x19 ALPHAFUNC, 0x1c FOGENABLE, 0x22 FOGCOLOR. The vtable slots (9, 38, 22) are read as BeginScene, SetTexture, SetRenderState of IDirect3DDevice3. The interface was not confirmed from a type definition.
- Each failing call is logged through d3d_LogResultError with original line numbers 0x4cb to 0x4d5.
- d3d_SetBlendAndAlphaState, the reader of d3d_AlternateBlend and d3d_BlendDisablesZWrite, is not covered by this machine.
