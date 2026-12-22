# Surface pixel write by bit depth

Generated from [`data/ui/ui-surface-pixel-write.json`](../../data/ui/ui-surface-pixel-write.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

Writes one RGB pixel into a software surface. The call is rejected outside the surface clip rectangle, then the surface bit depth selects the storage format.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-surface-pixel-write)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 2 | 7 | `s->bpp (surface +0x14)` |

Reviewed: a second reader compared every transition with the code.

![Surface pixel write by bit depth](../../svg/ui/ui-surface-pixel-write.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Ready" as s0
    state "switch (bpp)" as s1
    [*] --> s0
    s0 --> s0: write [!hasSurface || !inClip]
    s0 --> s1: write
    s1 --> s0: [bpp == 8]
    s1 --> s0: [bpp == 15 || bpp == 16]
    s1 --> s0: [bpp == 24]
    s1 --> s0: [bpp == 32]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Ready |  | initial | No write is in progress. |  |
| switch (bpp) |  | choice | Switch on the surface bit depth. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Ready | write | `!hasSurface \|\| !inClip` | Ready | Null surface or outside the clip rectangle. | `ret = 0`<br>`bytesWritten = 0` |  | `d2_WriteSurfacePixel.c:75` |
| 1 | Ready | write |  | switch (bpp) | The 16 bit color is packed before the switch for every depth. | `ret = 1` | `d2_PackColorForPixelFormat` | `d2_WriteSurfacePixel.c:78` |
| 2 | switch (bpp) | automatic | `bpp == 8` | Ready | Gray value (r + g + b) / 3 at bits[pitch * y + x]. | `bytesWritten = 1` |  | `d2_WriteSurfacePixel.c:80` |
| 3 | switch (bpp) | automatic | `bpp == 15 \|\| bpp == 16` | Ready | Packed 16 bit color at word index pitch * y + x. | `bytesWritten = 2` |  | `d2_WriteSurfacePixel.c:83` |
| 4 | switch (bpp) | automatic | `bpp == 24` | Ready | One pixel of a 24 bit picture gets its colour. The bytes r, g, b go to (pitch * y + x) * 3. | `bytesWritten = 3` |  | `d2_WriteSurfacePixel.c:87` |
| 5 | switch (bpp) | automatic | `bpp == 32` | Ready | One pixel of a 32 bit picture gets its colour and is opaque. The bytes b, g, r, 0xff go to (pitch * y + x) * 4. | `bytesWritten = 4` |  | `d2_WriteSurfacePixel.c:93` |
| 6 | switch (bpp) | automatic |  | Ready | Any other depth: nothing is written and the call still returns 1. | `bytesWritten = 0` |  | `d2_WriteSurfacePixel.c:101` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `write` | d2_WriteSurfacePixel(x, y, r, g, b, s) | The game sets one pixel of a picture in memory. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hasSurface` | input | bool | 1 |  | The surface pointer is not null. |
| `inClip` | input | bool | 1 |  | x0 <= x < x1 and y0 <= y < y1 with the clip rectangle at surface +0x2c..+0x38. |
| `bpp` | input | int | 16 | 8 = 8, 15 = 15, 16 = 16, 24 = 24, 32 = 32 | Byte at surface +0x14. |
| `bytesWritten` | output | int | 0 |  | Bytes stored for the pixel. |
| `ret` | output | int | 0 |  | Return value: 0 rejected, 1 accepted. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_WriteSurfacePixel` | C source | RELOC | GOLDTL `0x00476b10` | [`d2_WriteSurfacePixel.c`](../../../../src/Develop/Units/d2.v1/d2_WriteSurfacePixel.c) |

## Notes

- No state persists between calls. The machine documents the format dispatch only.
- GOLD (0x004799d0): the clip rectangle is at +0x24..+0x30, the packer is d2_PackColorForPixelFormat, the 24 bit case uses pitch * y + x * (bpp >> 3) as the byte offset, and the 32 bit case stores the packed color as one dword without forcing alpha to 0xff.
