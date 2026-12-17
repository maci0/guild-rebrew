# Scaled shape draw from a shape bank

Generated from [`data/ui/ui-shp-scaled-shape-draw.json`](../../data/ui/ui-shp-scaled-shape-draw.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

Draws one shape of a shape bank scaled down by an integer factor. The call checks the bank and the index, then, unless drawing is suppressed, routes by the shape's type byte and by the sign of the scale argument. It also records the scaled size of the last shape.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-shp-scaled-shape-draw)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 11 | `entry->type (shape +0x0c), shp_SuppressDraw` |

Reviewed: a second reader compared every transition with the code.

![Scaled shape draw from a shape bank](../../svg/ui/ui-shp-scaled-shape-draw.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "switch (shape type)" as s1
    state "Record scaled size" as s2
    [*] --> s0
    s0 --> s0: show [!hasBank]
    s0 --> s0: show [!indexValid]
    s0 --> s2: show [suppress]
    s0 --> s1: show
    s1 --> s0: [shapeType == 0]
    s1 --> s0: [shapeType == 1 && scale ＜ 0 && alt]
    s1 --> s0: [shapeType == 1 && scale ＜ 0]
    s1 --> s0: [shapeType == 1]
    s1 --> s0: [shapeType == 2]
    s1 --> s2
    s2 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No draw call is in progress. |  |
| switch (shape type) |  | choice | Switch on the shape type byte at +0x0c. |  |
| Record scaled size |  | choice | Tail that writes the scaled size globals. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | show | `!hasBank` | Idle | There is no shape bank, so nothing is drawn. Returns 0. | `ret = 0`<br>`drawn = 0`<br>`sizeRecorded = 0` |  | `shp_ShowScaledShapeFromBank.c:22` |
| 1 | Idle | show | `!indexValid` | Idle | Index above the bank count: an error text with the bank name (+0x0a) is formatted into a local buffer and dropped. | `ret = 0`<br>`drawn = 0`<br>`sizeRecorded = 0` | `sprintf` | `shp_ShowScaledShapeFromBank.c:25` |
| 2 | Idle | show | `suppress` | Record scaled size | Drawing suppressed: only the size is recorded. | `drawn = 0`<br>`ret = 1` |  | `shp_ShowScaledShapeFromBank.c:30` |
| 3 | Idle | show |  | switch (shape type) | d2_RenderSurfaceWidth is saved and replaced by the surface width (+0x10). | `drawn = 0`<br>`ret = 1`<br>`widthSwapped = 1` |  | `shp_ShowScaledShapeFromBank.c:31` |
| 4 | switch (shape type) | automatic | `shapeType == 0` | Idle | A shape of type 0 is not drawn. Returns 0. | `ret = 0`<br>`sizeRecorded = 0` |  | `shp_ShowScaledShapeFromBank.c:35` |
| 5 | switch (shape type) | automatic | `shapeType == 1 && scale < 0 && alt` | Idle | The return value is the blitter's result. | `drawn = 2`<br>`sizeRecorded = 0` | `d2_DrawAlternateScaledSpriteNoop` | `shp_ShowScaledShapeFromBank.c:39` |
| 6 | switch (shape type) | automatic | `shapeType == 1 && scale < 0` | Idle | Type 1 RLE shape drawn at 1/abs(scale). The return value is the blitter's result. | `drawn = 1`<br>`sizeRecorded = 0` | `d2_DrawScaledRleSprite` | `shp_ShowScaledShapeFromBank.c:42` |
| 7 | switch (shape type) | automatic | `shapeType == 1` | Idle | A type 1 shape can only be drawn with a negative scale, so with scale >= 0 nothing appears. Returns 1. | `sizeRecorded = 0` |  | `shp_ShowScaledShapeFromBank.c:45` |
| 8 | switch (shape type) | automatic | `shapeType == 2` | Idle | Type 2: nothing is drawn, return 1. | `sizeRecorded = 0` |  | `shp_ShowScaledShapeFromBank.c:47` |
| 9 | switch (shape type) | automatic |  | Record scaled size | Any other type: d2_RenderSurfaceWidth is restored. | `widthSwapped = 0` |  | `shp_ShowScaledShapeFromBank.c:49` |
| 10 | Record scaled size | automatic |  | Idle | Width and height divided by abs(scale). A scale of 0 would divide by zero here. | `sizeRecorded = 1` |  | `shp_ShowScaledShapeFromBank.c:51` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `show` | shp_ShowScaledShapeFromBank(x, y, surface, bank, index, scale, alt) | The game draws a sprite at a reduced size. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hasBank` | input | bool | 1 |  | The bank pointer is not null. |
| `indexValid` | input | bool | 1 |  | shapeIndex <= bank shape count (word at bank +0x2a). |
| `suppress` | input | bool | 0 |  | shp_SuppressDraw, set by shp_InitRenderState. |
| `shapeType` | input | int | 1 | 0..255 | Byte at shape +0x0c. |
| `scale` | input | int | -2 | -128..127 | Signed char scale argument. Only negative values draw. The divisor is abs(scale). |
| `alt` | input | bool | 0 |  | Last argument. Selects the alternate blitter, which is a no-op in this build. |
| `drawn` | output | int | 0 | 0 = nothing, 1 = d2_DrawScaledRleSprite, 2 = d2_DrawAlternateScaledSpriteNoop | Blitter called. |
| `sizeRecorded` | output | bool | 0 |  | d2_LastDrawnShapeWidth and d2_LastDrawnShapeHeight were written with shape width (+0x06) and height (+0x0a) divided by abs(scale). |
| `widthSwapped` | output | bool | 0 |  | d2_RenderSurfaceWidth still holds the target surface width (+0x10) after the call because the early returns skip the restore. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `shp_ShowScaledShapeFromBank` | C source | RELOC | GOLDTL `0x00479c30` | [`shp_ShowScaledShapeFromBank.c`](../../../../src/Develop/Units/d2.v1/shp_ShowScaledShapeFromBank.c) |

## Notes

- For shape types 0, 1 and 2 the function returns from inside the switch, so d2_RenderSurfaceWidth is not restored and the last drawn size is not updated. The size is recorded only when drawing is suppressed or the type is above 2.
- The function has a GOLDTL address only (0x00479c30, RELOC).
