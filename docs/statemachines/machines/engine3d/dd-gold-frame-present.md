# Frame clear and present cycle (GOLD)

Generated from [`data/engine3d/dd-gold-frame-present.json`](../../data/engine3d/dd-gold-frame-present.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

A per-frame flag at 0x00631222 makes d3_ClearSoftwareViewport clear the 3D viewport at most once per frame. dd_PresentDrawingBuffer shows the finished frame and resets the flag.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/dd-gold-frame-present)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 9 | `0x00631222` |

Reviewed: a second reader compared every transition with the code.

![Frame clear and present cycle (GOLD)](../../svg/engine3d/dd-gold-frame-present.svg)

```mermaid
stateDiagram-v2
    state "Viewport not cleared this frame" as s0
    state "Viewport cleared" as s1
    state "Presenting the frame" as s2
    [*] --> s0
    s1 --> s1: clear
    s0 --> s1: clear [mode ＞ 4]
    s0 --> s0: clear [!has_buffer]
    s0 --> s1: clear [mode == 0]
    s0 --> s1: clear [mode == 1 || mode == 3]
    s0 --> s1: clear
    s0 --> s2: present
    s1 --> s2: present
    s2 --> s0: shown
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Viewport not cleared this frame | `0` | initial | The buffer still holds the last frame's picture. |  |
| Viewport cleared | `1` | normal | The viewport rectangle was cleared (zero bytes in GDI and memory buffer modes, the requested colour in surface modes); more clear calls in this frame are ignored so that already drawn content survives. |  |
| Presenting the frame |  | normal | The finished frame is being copied or flipped to the screen. | [Present by display mode (GOLD)](dd-gold-present-dispatch.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Viewport cleared | clear |  | Viewport cleared | Already cleared this frame: the call returns at once. |  |  | `0x0041e100` |
| 1 | Viewport not cleared this frame | clear | `mode > 4` | Viewport cleared | For an unknown display mode nothing is filled, but the flag is still set. |  |  | `0x0041e11b` |
| 2 | Viewport not cleared this frame | clear | `!has_buffer` | Viewport not cleared this frame | Without a buffer or surface the call returns and leaves the flag clear. |  |  | `0x0041e100` |
| 3 | Viewport not cleared this frame | clear | `mode == 0` | Viewport cleared | GDI mode: the rectangle (or the whole buffer when none is given) is set to zero bytes, walking rows in the direction the DIB is stored; the colour arguments are ignored. |  |  | `0x0041e1f2` |
| 4 | Viewport not cleared this frame | clear | `mode == 1 \|\| mode == 3` | Viewport cleared | Surface modes: DirectDraw fills the rectangle with the colour packed for the surface format. |  | `d3_PackSurfaceRgb` `dd_FillSurfaceRect` | `0x0041e340` |
| 5 | Viewport not cleared this frame | clear |  | Viewport cleared | Memory buffer modes 2 and 4: the rectangle (or the whole buffer when none is given) is set to zero bytes in the engine's frame buffer; the colour arguments are ignored. |  |  | `0x0041e128` |
| 6 | Viewport not cleared this frame | present |  | Presenting the frame | The frame is shown. The cleared flag and the neighbouring flag at 0x00631223 are reset first. |  |  | `0x0041e3b9` |
| 7 | Viewport cleared | present |  | Presenting the frame | The frame is shown and the cleared flag is reset for the next frame. |  |  | `0x0041e3b9` |
| 8 | Presenting the frame | shown |  | Viewport not cleared this frame | Presenting is over, whether or not it succeeded. |  |  | `0x0041e651` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `clear` | d3_ClearSoftwareViewport(rect, r, g, b) | The 3D renderer asks for the viewport to be cleared, with a colour that only the surface modes use. |
| `present` | dd_PresentDrawingBuffer() | The frame is complete and should appear on screen. |
| `shown` | present returns | The present call returned. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 3 | 0..5 | Display mode at 0x014635ac (0 GDI, 1 and 3 surface, 2 and 4 memory buffer). |
| `has_buffer` | input | bool | 1 |  | The buffer or surface used by the mode exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ClearSoftwareViewport` | native disassembly | STUB | GOLD `0x0041e100` | [`d3_ClearSoftwareViewport.c`](../../../../src/Develop/Units/d3/d3_ClearSoftwareViewport.c) |
| `dd_PresentDrawingBuffer` | native disassembly | SIZE_MISMATCH | GOLD `0x0041e390` | [`d3_ClearSoftwareViewport.c`](../../../../src/Develop/Units/d3/d3_ClearSoftwareViewport.c) |

## Sub-machines

- [Present by display mode (GOLD)](dd-gold-present-dispatch.md): dd_PresentDrawingBuffer shows the frame in the way the display mode needs: GDI BitBlt, a windowed Blt, a copy into the back surface followed by Blt or Flip, or a plain Flip. The DirectDraw calls are repeated after a lost surface was restored.

## Notes

- Both functions were read from Europa1400Gold.exe (d3_ClearSoftwareViewport 0x0041e100 is a STUB in C, dd_PresentDrawingBuffer 0x0041e390 is SIZE_MISMATCH). No C text was used.
- There are no per pixel format fill loops: the GDI and memory buffer branches write zero bytes with rep stos, either over the whole buffer (size at 0x0146358c) when no rectangle is given or row by row (row bytes = width times 0x01463568, stride 0x01464fac; the GDI branch walks backwards when 0x014635a0 is set). Only the surface branch uses the colour arguments, through d3_PackSurfaceRgb and dd_FillSurfaceRect (0x0041e355, 0x0041e366). The jump table at 0x0041e37c maps modes 0 to 4 to the GDI, surface, buffer, surface and buffer branches.
- The flag at 0x00631223 is the matching depth buffer flag. d3_ClearViewport (GOLD 0x00435fb0, RELOC) asks Direct3D to clear the depth buffer (flag 2) only while 0x00631223 is 0 and the render target (flag 1) only while 0x00631222 is 0, then sets both. They are reset together by dd_PresentDrawingBuffer (0x0041e3c5), dd_ReleaseDisplayResources, the display setup (0x0041d36c) and d3_SetViewportProjectionParams (0x0043bb1b).
