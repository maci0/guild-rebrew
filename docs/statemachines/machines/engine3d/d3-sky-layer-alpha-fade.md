# Sky layer alpha fade

Generated from [`data/engine3d/d3-sky-layer-alpha-fade.json`](../../data/engine3d/d3-sky-layer-alpha-fade.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Terrain, sky and light](map-engine3d-terrain.md) / [Sky dome update and draw](d3-sky-dome-update.md)

Each sky layer blends its alpha from a start value to a target value. d3_SetSkyLayerTransition starts or cancels a fade, the per frame sky update advances it and stops it at progress 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-sky-layer-alpha-fade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Sky layer alpha fade](../../svg/engine3d/d3-sky-layer-alpha-fade.svg)

```mermaid
stateDiagram-v2
    state "Steady" as s0
    state "Fading" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: start
    any_state --> s0: snap
    s1 --> s0: frame [progress + rate ＞ 100]
    s1 --> s1: frame
    s0 --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Steady |  | initial | Rate 0, progress 1. Alpha stays at the target. |  |
| Fading |  | normal | Rate 1 / duration. Alpha = from + (to - from) * progress, capped at 0xff. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | start |  | Fading | A new fade begins from whatever opacity the layer shows right now, so a fade interrupted halfway does not jump. | `from_alpha = alpha`<br>`to_alpha = target`<br>`progress = 0` |  | `d3_SetSkyLayerTransition.c:14` |
| 1 | any state | snap |  | Steady | The target argument is ignored; both ends are set to the current alpha. | `from_alpha = alpha`<br>`to_alpha = alpha`<br>`progress = 100` |  | `d3_SetSkyLayerTransition.c:20` |
| 2 | Fading | frame | `progress + rate > 100` | Steady | The fade time is over: the layer sits at its target opacity, for example full cloud cover once rain has set in. | `progress = 100`<br>`alpha = to_alpha` |  | `d3_UpdateAndRenderSky.c:85` |
| 3 | Fading | frame |  | Fading | The fade is under way: the layer opacity moves a little toward the target, which the player sees as clouds drawing in or clearing. | `progress = progress + rate`<br>`alpha = min(255, from_alpha + (to_alpha - from_alpha) * progress / 100)` |  | `d3_UpdateAndRenderSky.c:90` |
| 4 | Steady | frame |  | Steady | No fade is running: the layer keeps its opacity. | `alpha = to_alpha` |  | `d3_UpdateAndRenderSky.c:94` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | d3_SetSkyLayerTransition(target, duration != 0) | The weather or daylight code asks a sky layer (clouds, night sky) to fade to a new opacity over a given time. |
| `snap` | d3_SetSkyLayerTransition(target, duration 0) | The same call with duration 0, used to stop a running fade at once. |
| `frame` | Sky update | The per frame sky update advances every layer. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `progress` | internal | int | 100 | 0..100 | Alpha progress at +0xc in percent. |
| `rate` | input | int | 10 | 1..100 | Progress gained per frame in percent; stands for elapsed ticks times the rate at +0x10. |
| `from_alpha` | internal | int | 255 | 0..255 | Start alpha at +0x28. |
| `to_alpha` | internal | int | 255 | 0..255 | Target alpha at +0x29. |
| `target` | input | int | 0 | 0..255 | Target alpha passed to d3_SetSkyLayerTransition. |
| `alpha` | output | int | 255 | 0..255 | Current alpha at +0x2a. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateAndRenderSky` | C source | RELOC | GOLDTL `0x00459530` | [`d3_UpdateAndRenderSky.c`](../../../../src/Develop/Units/d3/d3_UpdateAndRenderSky.c) |
| `d3_RenderSky` | C source | RELOC | GOLD `0x0045d4f0` | [`d3_RenderSky.c`](../../../../src/Develop/Units/d3/d3_RenderSky.c) |
| `d3_SetSkyLayerTransition` | C source | RELOC | GOLDTL `0x00459980` | [`d3_SetSkyLayerTransition.c`](../../../../src/Develop/Units/d3/d3_SetSkyLayerTransition.c) |

## Notes

- The same frame step also scrolls the layer: U offset at +4 advances by the scroll rate at +8 times elapsed ticks, modulo 1.
- GOLD stores the same fields three or four bytes lower (start 0x24, target 0x25, alpha 0x26, flags 0x22); see the struct in d3_RenderSky.c.
- d3_UpdateDaylightPhase reads the current alpha of d3_CloudSkyLayer as the cloud cover factor.
