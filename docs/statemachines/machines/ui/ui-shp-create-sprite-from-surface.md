# Sprite capture from a surface by pixel format

Generated from [`data/ui/ui-shp-create-sprite-from-surface.json`](../../data/ui/ui-shp-create-sprite-from-surface.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

Builds a shape (sprite) from a rectangle of a surface. The alpha argument and the surface bit depth pick one of five grab routines. A successful grab is stamped with a format kind and the mode argument.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-shp-create-sprite-from-surface)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 9 | `surface->bpp (+0x14), alpha argument` |

Reviewed: a second reader compared every transition with the code.

![Sprite capture from a surface by pixel format](../../svg/ui/ui-shp-create-sprite-from-surface.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Pick grabber" as s1
    state "Stamp result" as s2
    [*] --> s0
    s0 --> s1: create
    s1 --> s2: [alpha && bpp == 0x18]
    s1 --> s2: [alpha && bpp == 0x10]
    s1 --> s2: [alpha && bpp == 8]
    s1 --> s2: [!alpha && bpp == 0x18]
    s1 --> s2: [!alpha && bpp == 0x10]
    s1 --> s0
    s2 --> s0: [grabOk]
    s2 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No capture call is in progress. |  |
| Pick grabber |  | choice | Switch on alpha and the surface bit depth. |  |
| Stamp result |  | choice | Result test of the grab routine. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | create |  | Pick grabber | A part of a picture is to be cut out as a sprite. The result starts as null. | `grabber = 0`<br>`kind = -1`<br>`shapeMode = -1`<br>`ret = 0` |  | `shp_CreateSpriteFromSurface.c:30` |
| 1 | Pick grabber | automatic | `alpha && bpp == 0x18` | Stamp result | Alpha, 24 bit: shp_GrabBit24, kind 2. | `grabber = 1`<br>`kind = 2` | `shp_GrabBit24` | `shp_CreateSpriteFromSurface.c:33` |
| 2 | Pick grabber | automatic | `alpha && bpp == 0x10` | Stamp result | Alpha, 16 bit: shp_EncodeSpriteBlock, kind 1. | `grabber = 2`<br>`kind = 1` | `shp_EncodeSpriteBlock` | `shp_CreateSpriteFromSurface.c:38` |
| 3 | Pick grabber | automatic | `alpha && bpp == 8` | Stamp result | Alpha, 8 bit: d2_GrabBit8, kind 0. | `grabber = 3`<br>`kind = 0` | `d2_GrabBit8` | `shp_CreateSpriteFromSurface.c:50` |
| 4 | Pick grabber | automatic | `!alpha && bpp == 0x18` | Stamp result | No alpha, 24 bit: shp_GrabBit24NoRS, kind 2. | `grabber = 4`<br>`kind = 2` | `shp_GrabBit24NoRS` | `shp_CreateSpriteFromSurface.c:61` |
| 5 | Pick grabber | automatic | `!alpha && bpp == 0x10` | Stamp result | No alpha, 16 bit: shp_GrabBit16, kind 1. | `grabber = 5`<br>`kind = 1` | `shp_GrabBit16` | `shp_CreateSpriteFromSurface.c:66` |
| 6 | Pick grabber | automatic |  | Idle | Unsupported depth (15 and 32 always, 8 without alpha): returns null. | `kind = -1`<br>`ret = 0` |  | `shp_CreateSpriteFromSurface.c:71` |
| 7 | Stamp result | automatic | `grabOk` | Idle | Shape +0x0c = kind, shape +0x0d = mode. | `shapeMode = mode`<br>`ret = 1` |  | `shp_CreateSpriteFromSurface.c:75` |
| 8 | Stamp result | automatic |  | Idle | The grabber failed: null is returned and nothing is stamped. | `kind = -1`<br>`ret = 0` |  | `shp_CreateSpriteFromSurface.c:79` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | shp_CreateSpriteFromSurface(x, y, w, h, surface, mode, alpha) | The game turns a part of a picture into a sprite. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `alpha` | input | bool | 1 |  | Last argument. Nonzero selects the grabbers with transparency handling. |
| `bpp` | input | int | 16 | 8 = 8, 16 = 0x10, 24 = 0x18 | Bit depth byte at surface +0x14. |
| `grabOk` | input | bool | 1 |  | The grab routine returned a shape. |
| `mode` | input | int | 0 | 0..255 | Mode argument, passed to the grabber and stored in the shape. |
| `grabber` | output | int | 0 | 0 = none, 1 = shp_GrabBit24, 2 = shp_EncodeSpriteBlock, 3 = d2_GrabBit8, 4 = shp_GrabBit24NoRS, 5 = shp_GrabBit16 | Routine called. |
| `kind` | output | int | -1 | 0 = 0 (8 bit), 1 = 1 (16 bit), 2 = 2 (24 bit), -1 = not set | Byte written to shape +0x0c. |
| `shapeMode` | output | int | -1 |  | Byte written to shape +0x0d. |
| `ret` | output | bool | 0 |  | 1 when a shape is returned, 0 for null. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `shp_CreateSpriteFromSurface` | C source | RELOC | GOLDTL `0x004788b0` | [`shp_CreateSpriteFromSurface.c`](../../../../src/Develop/Units/d2.v1/shp_CreateSpriteFromSurface.c) |
| `shp_CreateShapeFromSurface` | C source | RELOC | GOLD `0x0047b210` | [`shp_CreateShapeFromSurface.c`](../../../../src/Develop/Units/d2.v1/shp_CreateShapeFromSurface.c) |

## Notes

- All grabbers receive the origin, the size, the surface pixel pointer (+0x1c), the mode and the row stride.
- GOLD twin shp_CreateShapeFromSurface (0x0047b210, file src/Develop/Units/d2.v1/shp_CreateShapeFromSurface.c): same switch and the same five grabbers. The row stride is read as a 16 bit value at surface +0x04 and passed as short. GOLDTL reads a 32 bit value at +0x04.
- The kind byte matches the shape type byte tested by shp_ShowScaledShapeFromBank at shape +0x0c. That link is by offset only.
