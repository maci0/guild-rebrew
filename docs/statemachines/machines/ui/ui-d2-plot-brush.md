# Paintbox plot brush

Generated from [`data/ui/ui-d2-plot-brush.json`](../../data/ui/ui-d2-plot-brush.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

Draws one point into a paintbox window, a window with its own pixel surface used for charts. The global d2_PlotRadius selects the brush: a single pixel, a plus of 5 pixels or a diamond of 13 pixels.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-plot-brush)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Paintbox plot brush](../../svg/ui/ui-d2-plot-brush.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting for a point" as s0
    state "May the point be drawn?" as s1
    state "Pick the brush" as s2
    state "Point drawn" as s3
    state "Nothing drawn" as s4
    [*] --> s0
    s0 --> s1: plot
    s1 --> s4: [!window_active]
    s1 --> s4: [!has_surface]
    s1 --> s4: [!in_bounds]
    s1 --> s2
    s2 --> s3: [radius == 0]
    s2 --> s3: [radius == 1]
    s2 --> s3: [radius == 2]
    s2 --> s3
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for a point |  | initial | Nothing is being drawn. |  |
| May the point be drawn? |  | choice | The window must be an active paintbox and the whole brush must fit inside it. |  |
| Pick the brush |  | choice | The surface is locked for writing. The brush size decides the pixel pattern. |  |
| Point drawn |  | final | The surface is unlocked again. The point shows on the next redraw of the window. |  |
| Nothing drawn |  | final | The call returned without touching any pixel. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for a point | plot |  | May the point be drawn? | Drawing code asks for a point in the current window. |  |  | `d2_Plot.c:81` |
| 1 | May the point be drawn? | automatic | `!window_active` | Nothing drawn | The current window is not in use, so the point is dropped. |  |  | `d2_Plot.c:83` |
| 2 | May the point be drawn? | automatic | `!has_surface` | Nothing drawn | The window has no pixel surface. The message 'd2_Plot:Window is not a paintbox!' is reported. |  | `ReportClientMessage` | `d2_Plot.c:86` |
| 3 | May the point be drawn? | automatic | `!in_bounds` | Nothing drawn | The brush would cross the window edge, so the point is dropped to avoid writing outside the surface. |  |  | `d2_Plot.c:91` |
| 4 | May the point be drawn? | automatic |  | Pick the brush | The point is valid. The window surface is locked for writing. |  | `d2_LockSurface` | `d2_Plot.c:93` |
| 5 | Pick the brush | automatic | `radius == 0` | Point drawn | Thin brush: exactly the one pixel is colored. | `pixels = 1` | `d2_WriteSurfacePixel` `d2_UnlockSurface` | `d2_Plot.c:96` |
| 6 | Pick the brush | automatic | `radius == 1` | Point drawn | Medium brush: the pixel and its four direct neighbors are colored. | `pixels = 5` | `d2_WriteSurfacePixel` `d2_UnlockSurface` | `d2_Plot.c:99` |
| 7 | Pick the brush | automatic | `radius == 2` | Point drawn | Thick brush: a diamond two pixels wide around the point is colored. | `pixels = 13` | `d2_WriteSurfacePixel` `d2_UnlockSurface` | `d2_Plot.c:106` |
| 8 | Pick the brush | automatic |  | Point drawn | Any other radius draws nothing. The surface is only locked and unlocked. |  | `d2_UnlockSurface` | `d2_Plot.c:121` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `plot` | d2_Plot(x, y, r, g, b) | A chart or graph draws one data point in the given color. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `window_active` | input | bool | 1 |  | The current window's active field is nonzero. |
| `has_surface` | input | bool | 1 |  | The current window has its own surface (it is a paintbox). |
| `in_bounds` | input | bool | 1 |  | radius <= x <= width - radius and radius <= y <= height - radius. The upper test allows x = width - radius, so a brush of radius 1 or 2 can write one pixel at x = width or y = height. |
| `radius` | input | int | 0 | 0 = single pixel, 1 = plus, 5 pixels, 2 = diamond, 13 pixels | d2_PlotRadius as an unsigned byte. |
| `pixels` | output | int | 0 |  | Number of pixels written. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_Plot` | C source | RELOC | GOLDTL `0x00472960` | [`d2_Plot.c`](../../../../src/Develop/Units/d2.v1/d2_Plot.c) |

## Notes

- Line numbers are for the GOLDTL body (lines 76-121).
- d2_PlotRadius is set by other code. This function only reads it. d2_DrawCityHistoryCharts sets its low byte to 1 or 0 while drawing the city history charts and restores it afterwards (d2_DrawCityHistoryCharts.c:73-158).
- The result of d2_LockSurface is not checked; the pixels are written even when the lock fails.
