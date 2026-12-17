# Surfaces, shapes and start-up

Generated from [`data/ui/map-ui-drawing.json`](../../data/ui/map-ui-drawing.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md)

Surfaces, shapes and start-up: the 15 machines of this part of the game and what activates them. The 2D layer draws or loads a picture, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-ui-drawing)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 16 | 30 |  |

![Surfaces, shapes and start-up](../../svg/ui/map-ui-drawing.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "View shown" as s0
    state "2D UI layer start-up" as s1
    state "BMP pixel loader with RLE8 decoder" as s2
    state "Full screen fade overlay" as s3
    state "Image cross fade element" as s4
    state "Interface repair list per screen page" as s5
    state "Paintbox plot brush" as s6
    state "Scaled shape draw from a shape bank" as s7
    state "Shape draw with forced mode 2" as s8
    state "Shape renderer state flags" as s9
    state "Sprite capture from a surface by pixel" as s10
    state "Surface creation by storage flags and" as s11
    state "Surface pixel write by bit depth" as s12
    state "UI control drawing by kind" as s13
    state "UI surface lock state" as s14
    state "Video window message dispatch" as s15
    [*] --> s0
    s0 --> s1: to-ui-d2-open-init
    s1 --> s0: done
    s0 --> s2: to-ui-bmp-rle8-decode
    s2 --> s0: done
    s0 --> s3: to-ui-d2-screen-fade-overlay
    s3 --> s0: done
    s0 --> s4: to-ui-d2-image-crossfade-gold
    s4 --> s0: done
    s0 --> s5: to-ui-d2-gold-dirty-rect-pages
    s5 --> s0: done
    s0 --> s6: to-ui-d2-plot-brush
    s6 --> s0: done
    s0 --> s7: to-ui-shp-scaled-shape-draw
    s7 --> s0: done
    s0 --> s8: to-ui-shp-mode2-override
    s8 --> s0: done
    s0 --> s9: to-ui-shp-render-state-flags
    s9 --> s0: done
    s0 --> s10: to-ui-shp-create-sprite-from-surface
    s10 --> s0: done
    s0 --> s11: to-ui-gfx-create-surface
    s11 --> s0: done
    s0 --> s12: to-ui-surface-pixel-write
    s12 --> s0: done
    s0 --> s13: to-ui-d2-render-element-kinds
    s13 --> s0: done
    s0 --> s14: to-ui-d2-surface-lock
    s14 --> s0: done
    s0 --> s15: to-ui-video-window-proc
    s15 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View shown |  | initial | The current view is on screen and the player does nothing. |  |
| 2D UI layer start-up |  | normal | One time start of the 2D UI layer: allocates the control tables, reads the resource index file, the optional list of excluded shapes, picks the resolution tier and creates the screen and white helper surfaces. | [2D UI layer start-up (d2_Open)](ui-d2-open-init.md) |
| BMP pixel loader with RLE8 decoder |  | normal | Loads the pixel data of an 8 bit BMP file into a caller buffer. Uncompressed files are read in one block. | [BMP pixel loader with RLE8 decoder](ui-bmp-rle8-decode.md) |
| Full screen fade overlay |  | normal | A textured rectangle that fades in or out over the picture, normally a black screen wipe between views. Up to 32 can exist. The flag word on each overlay says which way it fades, whether it has finished and whether it removes itself. | [Full screen fade overlay](ui-d2-screen-fade-overlay.md) |
| Image cross fade element |  | normal | GOLD only. A GUI element of kind 0x44 blends a picture over a saved background in steps of 8, holds the finished picture for a few more frames, then frees itself. | [Image cross fade element (GOLD)](ui-d2-image-crossfade-gold.md) |
| Interface repair list per screen page |  | normal | GOLD draws sliders, gauges and similar parts over the finished interface. Each such rectangle is noted, and before the next frame the clean picture is copied back over it. With page flipping there are two screens, so there are two lists. | [Interface repair list per screen page (GOLD)](ui-d2-gold-dirty-rect-pages.md) |
| Paintbox plot brush |  | normal | Draws one point into a paintbox window, a window with its own pixel surface used for charts. The global d2_PlotRadius selects the brush: a single pixel, a plus of 5 pixels or a diamond of 13 pixels. | [Paintbox plot brush](ui-d2-plot-brush.md) |
| Scaled shape draw from a shape bank |  | normal | Draws one shape of a shape bank scaled down by an integer factor. The call checks the bank and the index, then, unless drawing is suppressed, routes by the shape's type byte and by the sign of the scale argument. | [Scaled shape draw from a shape bank](ui-shp-scaled-shape-draw.md) |
| Shape draw with forced mode 2 |  | normal | Draws one shape of a bank with its mode byte temporarily forced to 2. The original mode byte is saved before the blit and written back after it. | [Shape draw with forced mode 2](ui-shp-mode2-override.md) |
| Shape renderer state flags |  | normal | shp_InitRenderState stores two switches for the 2D shape renderer: a blend mode and a suppress flag. The suppress flag makes shape draw calls skip the blit and only report the shape size. | [Shape renderer state flags](ui-shp-render-state-flags.md) |
| Sprite capture from a surface by pixel |  | normal | Builds a shape (sprite) from a rectangle of a surface. The alpha argument and the surface bit depth pick one of five grab routines. A successful grab is stamped with a format kind and the mode argument. | [Sprite capture from a surface by pixel format](ui-shp-create-sprite-from-surface.md) |
| Surface creation by storage flags and |  | normal | Allocates a 0x40 byte surface record from a template and gives it pixel storage. | [Surface creation by storage flags and pixel format](ui-gfx-create-surface.md) |
| Surface pixel write by bit depth |  | normal | Writes one RGB pixel into a software surface. The call is rejected outside the surface clip rectangle, then the surface bit depth selects the storage format. | [Surface pixel write by bit depth](ui-surface-pixel-write.md) |
| UI control drawing by kind |  | normal | The frame renderer of the 2D UI draws every control with the routine for its kind: pictures, animations, picture buttons, text buttons, window frames, input fields, labels, gauges and raw bitmaps. | [UI control drawing by kind](ui-d2-render-element-kinds.md) |
| UI surface lock state |  | normal | Every 2D surface must be locked before its pixels are read or written and unlocked afterwards. The ready flag in the surface record remembers the lock, so nested lock calls are harmless and an unlock without a lock is refused. | [UI surface lock state](ui-d2-surface-lock.md) |
| Video window message dispatch |  | normal | Window procedure of the movie playback window. It closes the video when the window is destroyed, when Space or Escape is pressed, or when the playback graph reports completion through message 0x9021. | [Video window message dispatch](ui-video-window-proc.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View shown | to-ui-d2-open-init |  | 2D UI layer start-up | The 2D layer draws or loads a picture. |  |  |  |
| 1 | 2D UI layer start-up | done |  | View shown | 2D UI layer start-up has finished its step and control returns to the caller. |  |  |  |
| 2 | View shown | to-ui-bmp-rle8-decode |  | BMP pixel loader with RLE8 decoder | The 2D layer draws or loads a picture. |  |  |  |
| 3 | BMP pixel loader with RLE8 decoder | done |  | View shown | BMP pixel loader with RLE8 decoder has finished its step and control returns to the caller. |  |  |  |
| 4 | View shown | to-ui-d2-screen-fade-overlay |  | Full screen fade overlay | The 2D layer draws or loads a picture. |  |  |  |
| 5 | Full screen fade overlay | done |  | View shown | Full screen fade overlay has finished its step and control returns to the caller. |  |  |  |
| 6 | View shown | to-ui-d2-image-crossfade-gold |  | Image cross fade element | The 2D layer draws or loads a picture. |  |  |  |
| 7 | Image cross fade element | done |  | View shown | Image cross fade element has finished its step and control returns to the caller. |  |  |  |
| 8 | View shown | to-ui-d2-gold-dirty-rect-pages |  | Interface repair list per screen page | The 2D layer draws or loads a picture. |  |  |  |
| 9 | Interface repair list per screen page | done |  | View shown | Interface repair list per screen page has finished its step and control returns to the caller. |  |  |  |
| 10 | View shown | to-ui-d2-plot-brush |  | Paintbox plot brush | The 2D layer draws or loads a picture. |  |  |  |
| 11 | Paintbox plot brush | done |  | View shown | Paintbox plot brush has finished its step and control returns to the caller. |  |  |  |
| 12 | View shown | to-ui-shp-scaled-shape-draw |  | Scaled shape draw from a shape bank | The 2D layer draws or loads a picture. |  |  |  |
| 13 | Scaled shape draw from a shape bank | done |  | View shown | Scaled shape draw from a shape bank has finished its step and control returns to the caller. |  |  |  |
| 14 | View shown | to-ui-shp-mode2-override |  | Shape draw with forced mode 2 | The 2D layer draws or loads a picture. |  |  |  |
| 15 | Shape draw with forced mode 2 | done |  | View shown | Shape draw with forced mode 2 has finished its step and control returns to the caller. |  |  |  |
| 16 | View shown | to-ui-shp-render-state-flags |  | Shape renderer state flags | The 2D layer draws or loads a picture. |  |  |  |
| 17 | Shape renderer state flags | done |  | View shown | Shape renderer state flags has finished its step and control returns to the caller. |  |  |  |
| 18 | View shown | to-ui-shp-create-sprite-from-surface |  | Sprite capture from a surface by pixel | The 2D layer draws or loads a picture. |  |  |  |
| 19 | Sprite capture from a surface by pixel | done |  | View shown | Sprite capture from a surface by pixel has finished its step and control returns to the caller. |  |  |  |
| 20 | View shown | to-ui-gfx-create-surface |  | Surface creation by storage flags and | The 2D layer draws or loads a picture. |  |  |  |
| 21 | Surface creation by storage flags and | done |  | View shown | Surface creation by storage flags and has finished its step and control returns to the caller. |  |  |  |
| 22 | View shown | to-ui-surface-pixel-write |  | Surface pixel write by bit depth | The 2D layer draws or loads a picture. |  |  |  |
| 23 | Surface pixel write by bit depth | done |  | View shown | Surface pixel write by bit depth has finished its step and control returns to the caller. |  |  |  |
| 24 | View shown | to-ui-d2-render-element-kinds |  | UI control drawing by kind | The 2D layer draws or loads a picture. |  |  |  |
| 25 | UI control drawing by kind | done |  | View shown | UI control drawing by kind has finished its step and control returns to the caller. |  |  |  |
| 26 | View shown | to-ui-d2-surface-lock |  | UI surface lock state | The 2D layer draws or loads a picture. |  |  |  |
| 27 | UI surface lock state | done |  | View shown | UI surface lock state has finished its step and control returns to the caller. |  |  |  |
| 28 | View shown | to-ui-video-window-proc |  | Video window message dispatch | The 2D layer draws or loads a picture. |  |  |  |
| 29 | Video window message dispatch | done |  | View shown | Video window message dispatch has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ui-d2-open-init` | 2D UI layer start-up | The 2D layer draws or loads a picture: 2D UI layer start-up (d2_Open). |
| `to-ui-bmp-rle8-decode` | BMP pixel loader with RLE8 decoder | The 2D layer draws or loads a picture: BMP pixel loader with RLE8 decoder. |
| `to-ui-d2-screen-fade-overlay` | Full screen fade overlay | The 2D layer draws or loads a picture: Full screen fade overlay. |
| `to-ui-d2-image-crossfade-gold` | Image cross fade element | The 2D layer draws or loads a picture: Image cross fade element (GOLD). |
| `to-ui-d2-gold-dirty-rect-pages` | Interface repair list per screen page | The 2D layer draws or loads a picture: Interface repair list per screen page (GOLD). |
| `to-ui-d2-plot-brush` | Paintbox plot brush | The 2D layer draws or loads a picture: Paintbox plot brush. |
| `to-ui-shp-scaled-shape-draw` | Scaled shape draw from a shape bank | The 2D layer draws or loads a picture: Scaled shape draw from a shape bank. |
| `to-ui-shp-mode2-override` | Shape draw with forced mode 2 | The 2D layer draws or loads a picture: Shape draw with forced mode 2. |
| `to-ui-shp-render-state-flags` | Shape renderer state flags | The 2D layer draws or loads a picture: Shape renderer state flags. |
| `to-ui-shp-create-sprite-from-surface` | Sprite capture from a surface by pixel | The 2D layer draws or loads a picture: Sprite capture from a surface by pixel format. |
| `to-ui-gfx-create-surface` | Surface creation by storage flags and | The 2D layer draws or loads a picture: Surface creation by storage flags and pixel format. |
| `to-ui-surface-pixel-write` | Surface pixel write by bit depth | The 2D layer draws or loads a picture: Surface pixel write by bit depth. |
| `to-ui-d2-render-element-kinds` | UI control drawing by kind | The 2D layer draws or loads a picture: UI control drawing by kind. |
| `to-ui-d2-surface-lock` | UI surface lock state | The 2D layer draws or loads a picture: UI surface lock state. |
| `to-ui-video-window-proc` | Video window message dispatch | The 2D layer draws or loads a picture: Video window message dispatch. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_Open` | C source | RELOC | GOLDTL `0x004700a0` | [`d2_Open.c`](../../../../src/Develop/Units/d2.v1/d2_Open.c) |
| `d2_GetBMPData` | C source | RELOC | GOLDTL `0x004754b0` | [`d2_GetBMPData.c`](../../../../src/Develop/Units/m_alloc/d2_GetBMPData.c) |
| `d2_StartScreenFade` | C source | RELOC | GOLDTL `0x004730c0` | [`d2_StartScreenFade.c`](../../../../src/Develop/Units/m_alloc/d2_StartScreenFade.c) |
| `d2_StepFadeOverlay` | C source | RELOC | GOLD `0x00476100` | [`d2_StepFadeOverlay.c`](../../../../src/Develop/Units/d2.v1/d2_StepFadeOverlay.c) |
| `d2_AddSlotDirtyRect` | native disassembly | UNKNOWN | GOLD `0x00468ea0` | [`d2_AddSlotDirtyRect.c`](../../../../src/Develop/Units/d2.v1/d2_AddSlotDirtyRect.c) |
| `d2_Plot` | C source | RELOC | GOLDTL `0x00472960` | [`d2_Plot.c`](../../../../src/Develop/Units/d2.v1/d2_Plot.c) |
| `shp_ShowScaledShapeFromBank` | C source | RELOC | GOLDTL `0x00479c30` | [`shp_ShowScaledShapeFromBank.c`](../../../../src/Develop/Units/d2.v1/shp_ShowScaledShapeFromBank.c) |
| `shp_ShowShapeFromBankMode2` | C source | RELOC | GOLDTL `0x00479d70` | [`shp_ShowShapeFromBankMode2.c`](../../../../src/Develop/Units/d2.v1/shp_ShowShapeFromBankMode2.c) |
| `shp_InitRenderState` | C source | RELOC | GOLDTL `0x00477520` | [`shp_InitRenderState.c`](../../../../src/Develop/Units/d2.v1/shp_InitRenderState.c) |
| `shp_CreateSpriteFromSurface` | C source | RELOC | GOLDTL `0x004788b0` | [`shp_CreateSpriteFromSurface.c`](../../../../src/Develop/Units/m_alloc/shp_CreateSpriteFromSurface.c) |
| `gfx_CreateSurface` | native disassembly | STUB | GOLD `0x00478cb0` | [`gfx_CreateSurface.c`](../../../../src/Develop/Units/d2.v1/gfx_CreateSurface.c) |
| `d2_WriteSurfacePixel` | C source | RELOC | GOLDTL `0x00476b10` | [`d2_WriteSurfacePixel.c`](../../../../src/Develop/Units/d2.v1/d2_WriteSurfacePixel.c) |
| `d2_RenderAllElements` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0046a110` | [`d2_RenderAllElements.c`](../../../../src/Develop/Units/d2.v1/d2_RenderAllElements.c) |
| `d2_LockSurface` | C source | EXACT | GOLDTL `0x00475fd0` | [`d2_LockSurface.c`](../../../../src/Develop/Units/d2.v1/d2_LockSurface.c) |
| `VideoWindowProc` | C source | RELOC | GOLDTL `0x0041e530` | [`VideoWindowProc.c`](../../../../src/Develop/Units/d2.v1/VideoWindowProc.c) |

## Sub-machines

- [2D UI layer start-up (d2_Open)](ui-d2-open-init.md): One time start of the 2D UI layer: allocates the control tables, reads the resource index file, the optional list of excluded shapes, picks the resolution tier and creates the screen and white helper surfaces. Any failed step returns 0 and the game cannot show UI.
- [BMP pixel loader with RLE8 decoder](ui-bmp-rle8-decode.md): Loads the pixel data of an 8 bit BMP file into a caller buffer. Uncompressed files are read in one block. RLE8 files are decoded pair by pair: a nonzero first byte is a run, a zero first byte is an escape whose second byte selects end of line, end of bitmap, a position delta or a literal run. The rows can be flipped afterwards.
- [Full screen fade overlay](ui-d2-screen-fade-overlay.md): A textured rectangle that fades in or out over the picture, normally a black screen wipe between views. Up to 32 can exist. The flag word on each overlay says which way it fades, whether it has finished and whether it removes itself.
- [Image cross fade element (GOLD)](ui-d2-image-crossfade-gold.md): GOLD only. A GUI element of kind 0x44 blends a picture over a saved background in steps of 8, holds the finished picture for a few more frames, then frees itself.
- [Interface repair list per screen page (GOLD)](ui-d2-gold-dirty-rect-pages.md): GOLD draws sliders, gauges and similar parts over the finished interface. Each such rectangle is noted, and before the next frame the clean picture is copied back over it. With page flipping there are two screens, so there are two lists.
- [Paintbox plot brush](ui-d2-plot-brush.md): Draws one point into a paintbox window, a window with its own pixel surface used for charts. The global d2_PlotRadius selects the brush: a single pixel, a plus of 5 pixels or a diamond of 13 pixels.
- [Scaled shape draw from a shape bank](ui-shp-scaled-shape-draw.md): Draws one shape of a shape bank scaled down by an integer factor. The call checks the bank and the index, then, unless drawing is suppressed, routes by the shape's type byte and by the sign of the scale argument. It also records the scaled size of the last shape.
- [Shape draw with forced mode 2](ui-shp-mode2-override.md): Draws one shape of a bank with its mode byte temporarily forced to 2. The original mode byte is saved before the blit and written back after it.
- [Shape renderer state flags](ui-shp-render-state-flags.md): shp_InitRenderState stores two switches for the 2D shape renderer: a blend mode and a suppress flag. The suppress flag makes shape draw calls skip the blit and only report the shape size.
- [Sprite capture from a surface by pixel format](ui-shp-create-sprite-from-surface.md): Builds a shape (sprite) from a rectangle of a surface. The alpha argument and the surface bit depth pick one of five grab routines. A successful grab is stamped with a format kind and the mode argument.
- [Surface creation by storage flags and pixel format](ui-gfx-create-surface.md): Allocates a 0x40 byte surface record from a template and gives it pixel storage. The flags argument routes the call: plain heap memory, an existing DirectDraw surface that the template already carries, or a new DirectDraw offscreen surface whose pixel format comes from the screen or from the requested bit depth.
- [Surface pixel write by bit depth](ui-surface-pixel-write.md): Writes one RGB pixel into a software surface. The call is rejected outside the surface clip rectangle, then the surface bit depth selects the storage format.
- [UI control drawing by kind](ui-d2-render-element-kinds.md): The frame renderer of the 2D UI draws every control with the routine for its kind: pictures, animations, picture buttons, text buttons, window frames, input fields, labels, gauges and raw bitmaps. After all controls it draws the tooltip, the slider popup and the mouse cursor.
- [UI surface lock state](ui-d2-surface-lock.md): Every 2D surface must be locked before its pixels are read or written and unlocked afterwards. The ready flag in the surface record remembers the lock, so nested lock calls are harmless and an unlock without a lock is refused.
- [Video window message dispatch](ui-video-window-proc.md): Window procedure of the movie playback window. It closes the video when the window is destroyed, when Space or Escape is pressed, or when the playback graph reports completion through message 0x9021.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
