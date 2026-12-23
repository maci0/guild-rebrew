# Display mode setup (GOLD)

Generated from [`data/engine3d/dd-gold-display-mode-setup.json`](../../data/engine3d/dd-gold-display-mode-setup.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md)

GOLD sets up the screen once at 3D engine start: it picks a plain GDI window, a DirectDraw window or exclusive fullscreen, creates the surfaces for that choice and works out the pixel layout. Any hard failure releases what was created and the start of the engine fails.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/dd-gold-display-mode-setup)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 8 | 22 | `int at 0x014635ac (display mode)` |

Reviewed: a second reader compared every transition with the code.

![Display mode setup (GOLD)](../../svg/engine3d/dd-gold-display-mode-setup.svg)

```mermaid
stateDiagram-v2
    state "No screen" as s0
    state "Check the machine" as s1
    state "GDI window" as s2
    state "DirectDraw window" as s3
    state "Exclusive fullscreen" as s4
    state "Fullscreen surfaces" as s5
    state "Pixel layout" as s6
    state "Screen ready" as s7
    [*] --> s0
    s0 --> s0: setup [!has_directdraw]
    s0 --> s1: setup
    s7 --> s0: setup [!has_directdraw]
    s7 --> s1: setup
    s1 --> s0: [!has_mmx]
    s1 --> s4: [mode == 4]
    s1 --> s3: [mode == 2]
    s1 --> s4: [mode == 3]
    s1 --> s3: [mode == 1]
    s1 --> s2: [mode == 0]
    s1 --> s6
    s2 --> s0: [!step_ok]
    s2 --> s7
    s3 --> s0: [!step_ok]
    s3 --> s6
    s4 --> s0: [!step_ok]
    s4 --> s5
    s5 --> s0: [!step_ok]
    s5 --> s6: [want_triple && triple_ok]
    s5 --> s6
    s6 --> s7: [bpp ＞ 8]
    s6 --> s7
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No screen |  | initial | No display mode is active. This is the state before the first setup and after a failed one. |  |
| Check the machine |  | choice | The size and mode are stored and the surface fields cleared. The processor is checked and the letter lookup table of the glyph renderer is built. |  |
| GDI window | `0` | choice | Mode 0: the picture is a DIB section in memory that Windows copies to the window. |  |
| DirectDraw window | `1, 2` | choice | Modes 1 and 2: the game shares the desktop and draws to a hidden surface of the window size. |  |
| Exclusive fullscreen | `3, 4` | choice | Modes 3 and 4: the game owns the screen and changes the monitor resolution. |  |
| Fullscreen surfaces |  | choice | The screen resolution is set. The visible surface and its back surfaces are created as one chain. |  |
| Pixel layout |  | choice | The surfaces exist. The colour masks are turned into shift counts so software drawing can pack colours. |  |
| Screen ready |  | normal | The picture is cleared, the clip rectangle covers the full size and the game can draw. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No screen | setup | `!has_directdraw` | No screen | DirectDraw was never created, so there is nothing to set up. | `ret = 0`<br>returns `0` |  | `0x0041d2f5` |
| 1 | No screen | setup |  | Check the machine | The engine start asks for a screen. All values of an earlier mode are cleared first. | `ret = 0`<br>`triple = 0`<br>`mem_picture = 0` |  | `0x0041d300` |
| 2 | Screen ready | setup | `!has_directdraw` | No screen | DirectDraw is gone when the engine asks again, so the call fails. | `ret = 0`<br>returns `0` |  | `0x0041d2f5` |
| 3 | Screen ready | setup |  | Check the machine | The engine asks for another screen setup. The stored surface pointers are not released here. | `ret = 0`<br>`triple = 0`<br>`mem_picture = 0` |  | `0x0041d300` |
| 4 | Check the machine | automatic | `!has_mmx` | No screen | The processor has no MMX, which the software renderer needs. The engine start fails. | returns `0` |  | `0x0041d3ca` |
| 5 | Check the machine | automatic | `mode == 4` | Exclusive fullscreen | Fullscreen with a software picture: a system memory buffer for one full frame is allocated and zeroed first. | `mem_picture = 1` | `dd_BuildGlyphIndexTable` `m_alloc` | `0x0041d3f7` |
| 6 | Check the machine | automatic | `mode == 2` | DirectDraw window | Window with a software picture: a system memory buffer for one full frame is allocated and zeroed first. | `mem_picture = 1` | `dd_BuildGlyphIndexTable` `m_alloc` | `0x0041d3f7` |
| 7 | Check the machine | automatic | `mode == 3` | Exclusive fullscreen | The player uses fullscreen with hardware drawing. |  | `dd_BuildGlyphIndexTable` | `0x0041d44a` |
| 8 | Check the machine | automatic | `mode == 1` | DirectDraw window | The player uses a window with hardware drawing. |  | `dd_BuildGlyphIndexTable` | `0x0041d44a` |
| 9 | Check the machine | automatic | `mode == 0` | GDI window | The player uses the plain Windows path. |  | `dd_BuildGlyphIndexTable` | `0x0041d44a` |
| 10 | Check the machine | automatic |  | Pixel layout | An unknown mode creates no surface and goes on to the pixel layout. |  | `dd_BuildGlyphIndexTable` | `0x0041d444` |
| 11 | GDI window | automatic | `!step_ok` | No screen | Windows could not create the DIB section. The function returns without releasing the window device context. | returns `0` | `GetDC` `CreateDIBSection` | `0x0041dc50` |
| 12 | GDI window | automatic |  | Screen ready | The DIB is cleared. Fixed colour layouts are stored: 5 bits per colour for 16 bit, 8 bits for 24 and 32 bit. | `mem_picture = 1`<br>`ret = 1`<br>returns `1` | `GetDC` `CreateDIBSection` `ReleaseDC` `d3_ClearSoftwareViewport` `dd_SetSoftwareClipRect` | `0x0041dc5b` |
| 13 | DirectDraw window | automatic | `!step_ok` | No screen | Window mode, the visible surface, the clipper or the hidden surface failed. Everything created so far is released. | returns `0` | `dd_ReleaseDisplayResources` | `0x0041d9ad` |
| 14 | DirectDraw window | automatic |  | Pixel layout | The window has a visible surface with a clipper, so drawing stays inside it, and a hidden surface for the frame. |  | `dd_EnumVideoModesCallback` `dd_SetSurfaceStringTag` `dd_RestoreAllSurfacesIfActive` | `0x0041d939` |
| 15 | Exclusive fullscreen | automatic | `!step_ok` | No screen | Windows refused exclusive use or the monitor refused the resolution. | returns `0` | `dd_ReleaseDisplayResources` | `0x0041d4c8` |
| 16 | Exclusive fullscreen | automatic |  | Fullscreen surfaces | The game owns the screen and the resolution is active. |  | `dd_EnumVideoModesCallback` | `0x0041d4d6` |
| 17 | Fullscreen surfaces | automatic | `!step_ok` | No screen | No surface chain could be created, the back surface is missing or the surfaces cannot be restored. | returns `0` | `dd_ReleaseDisplayResources` | `0x0041d5ee` |
| 18 | Fullscreen surfaces | automatic | `want_triple && triple_ok` | Pixel layout | Two back surfaces fit into video memory. The game can prepare the next frame while the last one waits. | `triple = 1` | `dd_SetSurfaceStringTag` `dd_RestoreAllSurfacesIfActive` | `0x0041d5fc` |
| 19 | Fullscreen surfaces | automatic |  | Pixel layout | One back surface is used, either by choice or because two did not fit. |  | `dd_SetSurfaceStringTag` `dd_RestoreAllSurfacesIfActive` | `0x0041d5a2` |
| 20 | Pixel layout | automatic | `bpp > 8` | Screen ready | More than 8 bits per pixel: the colour masks come from the back surface and become shift counts and bit widths. | `ret = 1`<br>returns `1` | `d3_ClearSoftwareViewport` `dd_SetSoftwareClipRect` | `0x0041d709` |
| 21 | Pixel layout | automatic |  | Screen ready | 8 bit mode: no mask is read. | `ret = 1`<br>returns `1` | `d3_ClearSoftwareViewport` `dd_SetSoftwareClipRect` | `0x0041d86a` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `setup` | display setup(width, height, bpp, mode, window, unused, triple) | The 3D engine starts and wants a screen in the configured size and mode. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 3 | 0 = GDI window, software picture, 1 = DirectDraw window, 2 = DirectDraw window with a system memory picture, 3 = exclusive fullscreen, 4 = exclusive fullscreen with a system memory picture | Display mode the player settings ask for, argument 4, stored at 0x014635ac. |
| `bpp` | input | int | 16 | 8..32 | Colour depth in bits per pixel, argument 3. 8 bit modes skip the pixel layout step. |
| `has_directdraw` | input | bool | 1 |  | A DirectDraw object was created before, pointer at 0x00631204. |
| `has_mmx` | input | bool | 1 |  | CPUID reports bit 23, the MMX instructions. The game refuses to start without them. |
| `want_triple` | input | bool | 1 |  | Argument 7: ask for two back surfaces in fullscreen. |
| `step_ok` | input | bool | 1 |  | The required DirectDraw or GDI calls of the current step succeeded. |
| `triple_ok` | input | bool | 1 |  | DirectDraw accepted a primary surface with two back surfaces. |
| `mem_picture` | output | bool | 0 |  | A system memory picture exists at 0x01463584 (tag dd:membuff, or the pixels of the DIB in mode 0). |
| `triple` | output | bool | 0 |  | Byte 0x00631221: two back surfaces are in use. Frame display reads it to choose the Flip flags. |
| `ret` | output | int | 0 |  | Return value: 1 when the screen is ready, 0 when the setup failed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `dd_InitDisplayMode` | C source | SIZE_MISMATCH | GOLD `0x0041d2e0` | [`dd_InitDisplayMode.c`](../../../../src/Develop/Units/dd_vesa/dd_InitDisplayMode.c) |

## Notes

- This function stores its fourth argument as the display mode at 0x0041d30c; together with the step down in dd_ReleaseDisplayResources it is the only writer of 0x014635ac (see dd-display-mode-release).
- The caller is GOLD 0x0043bc20 at 0x0043bd60. It forces software drawing for modes 0, 2 and 4 by clearing the word at 0x00fe73f0.
- Failures of EnumDisplayModes, SetHWnd, SetClipper and GetPixelFormat are only logged. step_ok does not cover them.
- The flag names come from the failing call texts stored in the program (Dd_vesa.c lines 0x503 to 0x5b7). Surface caps: 0x2218 fullscreen chain, 0x200 window screen, 0x2040 hidden surface.
- In mode 0 with a depth other than 16, 24 or 32 no colour layout is stored.
- The argument at position 6 is not read in this function.
