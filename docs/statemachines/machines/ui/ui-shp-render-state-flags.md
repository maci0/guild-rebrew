# Shape renderer state flags

Generated from [`data/ui/ui-shp-render-state-flags.json`](../../data/ui/ui-shp-render-state-flags.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

shp_InitRenderState stores two switches for the 2D shape renderer: a blend mode and a suppress flag. The suppress flag makes shape draw calls skip the blit and only report the shape size.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-shp-render-state-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 4 | `shp_SuppressDraw, shp_ShapeBlendMode` |

Reviewed: a second reader compared every transition with the code.

![Shape renderer state flags](../../svg/ui/ui-shp-render-state-flags.svg)

```mermaid
stateDiagram-v2
    state "0 Drawing enabled" as s0
    state "1 Drawing suppressed" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: init [suppressArg]
    any_state --> s0: init
    s0 --> s0: draw
    s1 --> s1: draw
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Drawing enabled | `0` | initial | Shape calls put their pictures on the screen. shp_SuppressDraw is 0. |  |
| 1 Drawing suppressed | `1` | normal | Shape calls draw nothing and only report the size of the picture. shp_SuppressDraw is nonzero. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | init | `suppressArg` | 1 Drawing suppressed | Also writes the 16 bit mask 0xbdef to 0x100eb6c (GOLDDETL 0xfb66a0). Returns 1. | `blendMode = blendArg`<br>`initialized = 1` |  | `shp_InitRenderState.c:56` |
| 1 | any state | init |  | 0 Drawing enabled | suppressDraw argument 0: drawing is enabled. | `blendMode = blendArg`<br>`initialized = 1` |  | `shp_InitRenderState.c:56` |
| 2 | 0 Drawing enabled | draw |  | 0 Drawing enabled | The draw call goes on to the type switch. | `blits++` |  | `shp_ShowScaledShapeFromBank.c:29` |
| 3 | 1 Drawing suppressed | draw |  | 1 Drawing suppressed | The blit is skipped. Only d2_LastDrawnShapeWidth and Height are written. |  |  | `shp_ShowScaledShapeFromBank.c:50` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | shp_InitRenderState(suppressDraw, blendMode) | Code chooses how the following sprites are drawn, or that they are only measured. |
| `draw` | shp_ShowScaledShapeFromBank(...) | A sprite is drawn, or measured when drawing is suppressed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `suppressArg` | input | bool | 0 |  | First argument of shp_InitRenderState. |
| `blendArg` | input | int | 0 |  | Second argument of shp_InitRenderState. |
| `blendMode` | output | int | 0 |  | shp_ShapeBlendMode. |
| `initialized` | output | bool | 0 |  | Global at 0x7725f4 (GOLDDETL 0x71b914), set to 1 by every call. |
| `blits` | output | int | 0 |  | Draw calls that reached the blitter stage. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `shp_InitRenderState` | C source | RELOC | GOLDTL `0x00477520` | [`shp_InitRenderState.c`](../../../../src/Develop/Units/d2.v1/shp_InitRenderState.c) |
| `shp_ShowScaledShapeFromBank` | C source | RELOC | GOLDTL `0x00479c30` | [`shp_ShowScaledShapeFromBank.c`](../../../../src/Develop/Units/d2.v1/shp_ShowScaledShapeFromBank.c) |

## Notes

- A scan of the GOLDTL image for the two addresses finds every direct reference. shp_SuppressDraw (0x100ef80) is written only by shp_InitRenderState (0x00477539) and read by d2_BlitShape (0x00478fc1, nonzero skips the draw), d2_DrawGrayscaleShapeFrame (0x00479bc2) and shp_ShowScaledShapeFromBank (0x00479c8a), all RELOC. shp_ShapeBlendMode (0x100f1bc) is written only by shp_InitRenderState (0x00477529) and read only by d2_BlitShape (0x00479087), where a nonzero value makes kind 0 shapes use d2_ClearDrawnSpriteSize instead of d2_ClearDrawnShapeSize.
- shp_SuppressDraw lies in .bss (rebrew-data.toml; beyond the raw data of the section starting 0x675000), so it is 0 before the first shp_InitRenderState call, as the model assumes.
- GOLD (0x00479de0) does more: when suppressDraw is 0 it first calls shp_BuildLightTable(0x30), then builds the half-brightness mask from the screen's channel shifts and widths instead of the constant 0xbdef, stores it as a word and as a doubled dword, and formats a debug string. GOLDTL and GOLDDETL use the fixed mask 0xbdef.
