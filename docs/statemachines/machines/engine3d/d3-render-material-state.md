# Render material state cache

Generated from [`data/engine3d/d3-render-material-state.json`](../../data/engine3d/d3-render-material-state.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Scene frame render pass order](d3-render-scene-frame.md)

Caches the Direct3D blend, alpha test, cull and sphere map state so d3_SetRenderMaterialState only issues device calls when a draw node needs a different state. The blend mode is opaque, alpha blended or additive.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-render-material-state)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 3 (Component) | 3 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Render material state cache](../../svg/engine3d/d3-render-material-state.svg)

```mermaid
stateDiagram-v2
    state "Opaque" as s0
    state "Alpha blended" as s1
    state "Additive" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s2: set [in_add]
    s0 --> s1: set [in_alpha ＜ 255]
    s0 --> s0: set
    s1 --> s2: set [in_add]
    s1 --> s0: set [in_alpha ≥ 255]
    s1 --> s1: set
    s2 --> s1: set [!in_add && in_alpha ＜ 255]
    s2 --> s0: set [!in_add]
    s2 --> s2: set
    any_state --> s0: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Opaque | `0/0` | initial | d3_RenderAmbientOnly = 0, d3_AdditiveBlendActive = 0. Blending off, lighting on. |  |
| Alpha blended | `1/0` | normal | d3_RenderAmbientOnly = 1. Source blend 5, destination blend 6, fog on when the pass uses fog. |  |
| Additive | `1/1` | normal | d3_AdditiveBlendActive = 1. Both blend factors 2, fog off. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Opaque | set | `in_add` | Additive | The next surface is a glow or fire texture: switch from solid drawing to additive blending so it brightens what is behind it. | `alpha_test = in_test`<br>`cull_disabled = in_cull`<br>`env_map = in_envmap` |  | `d3_SetRenderMaterialState:22` |
| 1 | Opaque | set | `in_alpha < 255` | Alpha blended | The next surface is partly transparent (glass, fading object): switch on alpha blending. | `alpha_test = in_test`<br>`cull_disabled = in_cull`<br>`env_map = in_envmap` |  | `d3_SetRenderMaterialState:30` |
| 2 | Opaque | set |  | Opaque | Another solid surface: the blend mode is already right, only test, cull and environment map flags are refreshed. | `alpha_test = in_test`<br>`cull_disabled = in_cull`<br>`env_map = in_envmap` |  | `d3_SetRenderMaterialState:50` |
| 3 | Alpha blended | set | `in_add` | Additive | From see-through drawing to a glow surface: change the blend factors to additive and turn fog off. | `alpha_test = in_test`<br>`cull_disabled = in_cull`<br>`env_map = in_envmap` |  | `d3_SetRenderMaterialState:22` |
| 4 | Alpha blended | set | `in_alpha >= 255` | Opaque | A fully opaque surface follows a transparent one: blending is switched off again and lighting is restored. | `alpha_test = in_test`<br>`cull_disabled = in_cull`<br>`env_map = in_envmap` |  | `d3_SetRenderMaterialState:39` |
| 5 | Alpha blended | set |  | Alpha blended | Another transparent surface: blending stays on, but the source and destination blend factors 5 and 6 (and fog on, when the pass uses fog) are written to the device again on every such call; only the additive state is cached. | `alpha_test = in_test`<br>`cull_disabled = in_cull`<br>`env_map = in_envmap` |  | `d3_SetRenderMaterialState:30` |
| 6 | Additive | set | `!in_add && in_alpha < 255` | Alpha blended | A glow surface is followed by an ordinary transparent one: back to normal alpha blending with fog. | `alpha_test = in_test`<br>`cull_disabled = in_cull`<br>`env_map = in_envmap` |  | `d3_SetRenderMaterialState:30` |
| 7 | Additive | set | `!in_add` | Opaque | A glow surface is followed by a solid one: blending off. | `alpha_test = in_test`<br>`cull_disabled = in_cull`<br>`env_map = in_envmap` |  | `d3_SetRenderMaterialState:39` |
| 8 | Additive | set |  | Additive | Another glow surface: the additive state is kept. | `alpha_test = in_test`<br>`cull_disabled = in_cull`<br>`env_map = in_envmap` |  | `d3_SetRenderMaterialState:22` |
| 9 | any state | reset |  | Opaque | A reset drops the cache to the solid default so the next draw call sets what it needs. | `alpha_test = 0`<br>`env_map = 0` |  | `d3_ResetRenderStates:48` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | d3_SetRenderMaterialState() | One call per draw node or particle batch. |
| `reset` | d3_ResetRenderStates() | The device state is put back to defaults, for example after a device reset or before a 2D pass. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_alpha` | input | int | 255 | 0..255 | Argument alpha. |
| `in_add` | input | bool | 0 |  | flags bit 0: additive blending. |
| `in_envmap` | input | bool | 0 |  | flags bit 1: sphere environment map. |
| `in_test` | input | bool | 0 |  | Argument test: alpha test. |
| `in_cull` | input | bool | 0 |  | Argument cull: 1 disables culling. |
| `alpha_test` | output | bool | 0 |  | d3_AlphaTestActive. |
| `cull_disabled` | output | bool | 0 |  | d3_CullDisabled. |
| `env_map` | output | bool | 0 |  | d3_SphereEnvMapActive. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SetRenderMaterialState` | C source | RELOC | GOLDTL `0x004372d0` | [`d3_SetRenderMaterialState.c`](../../../../src/Develop/Units/d3/d3_SetRenderMaterialState.c) |
| `d3_ResetRenderStates` | C source | RELOC | GOLDTL `0x00436aa0` | [`d3_ResetRenderStates.c`](../../../../src/Develop/Units/d3/d3_ResetRenderStates.c) |

## Notes

- The material colour and alpha are cached too (d3_CachedMaterialAlpha, d3_CachedMaterialColor) and d3_SetScaledMaterial runs only when either changes (d3_SetRenderMaterialState:50).
- With alpha test on, the alpha reference is 0 while blending and 0xbf while opaque (d3_SetRenderMaterialState:63).
- With culling enabled the cull mode is 2 during the reflection pass and 3 otherwise (d3_SetRenderMaterialState:67).
- d3_ResetRenderStates does not write d3_CullDisabled; d3_RenderScene re-applies the cull mode after the alpha list.
- Addresses: GOLDTL 0x004372d0 and GOLDDETL 0x004307d0. GOLD and GOLDDE have no row for this function.
