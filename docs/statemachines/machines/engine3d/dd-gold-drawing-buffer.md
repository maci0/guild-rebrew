# Drawing buffer lock (GOLD)

Generated from [`data/engine3d/dd-gold-drawing-buffer.json`](../../data/engine3d/dd-gold-drawing-buffer.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

The GOLD drawing buffer is a DirectDraw surface, a memory buffer or a GDI DIB, chosen by the display mode at 0x014635ac. dd_StartDrawing and dd_StartDrawingNoSysLock publish the pixel pointer, pitch and row step for the 2D and 3D drawing code; dd_StopDrawing releases a locked surface.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/dd-gold-drawing-buffer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 8 | `0x01463590 (pixel pointer)` |

Not yet reviewed by a second reader.

![Drawing buffer lock (GOLD)](../../svg/engine3d/dd-gold-drawing-buffer.svg)

```mermaid
stateDiagram-v2
    state "Buffer not locked" as s0
    state "Locking the DirectDraw surface" as s1
    state "Buffer locked" as s2
    [*] --> s0
    s0 --> s2: lock [mode == 2 || mode == 4]
    s0 --> s2: lock [mode == 0]
    s0 --> s1: lock [mode == 1 || mode == 3]
    s0 --> s0: lock
    s1 --> s2: surface-result [lock_ok]
    s1 --> s0: surface-result
    s2 --> s0: unlock
    s0 --> s0: unlock
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Buffer not locked |  | initial | Drawing code must not write pixels; in the surface modes DirectDraw owns the surface. |  |
| Locking the DirectDraw surface |  | normal | Modes 1 and 3 draw straight onto the surface at 0x00631208, which has to be locked first. | [Surface lock with lost surface recovery (GOLD)](dd-gold-surface-lock-retry.md) |
| Buffer locked |  | normal | The pixel pointer at 0x01463590, the pitch and the row step are valid and sprites, text and polygons can be drawn. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Buffer not locked | lock | `mode == 2 \|\| mode == 4` | Buffer locked | Memory buffer modes need no lock: the pointer is the engine's own frame buffer. | `ret = 1` |  | `dd_StartDrawing:8` |
| 1 | Buffer not locked | lock | `mode == 0` | Buffer locked | GDI mode: when a DIB section exists its pointer is used with negative pitch and row step, because Windows DIBs are stored bottom row first; otherwise the memory buffer is used. | `ret = 1` |  | `dd_StartDrawing:13` |
| 2 | Buffer not locked | lock | `mode == 1 \|\| mode == 3` | Locking the DirectDraw surface | Surface modes: dd_StartDrawing calls dd_LockSurface, the WithWait variant calls dd_LockSurfaceFlags with flags 0. |  | `dd_LockSurface` `dd_LockSurfaceFlags` | `dd_StartDrawing:27` |
| 3 | Buffer not locked | lock |  | Buffer not locked | An unknown display mode cannot be locked. | `ret = 0` |  | `dd_StartDrawing:31` |
| 4 | Locking the DirectDraw surface | surface-result | `lock_ok` | Buffer locked | The surface memory is mapped and its pointer stored. | `ret = 1` |  | `dd_StartDrawing:29` |
| 5 | Locking the DirectDraw surface | surface-result |  | Buffer not locked | The lock failed, so the caller must skip drawing this frame. The stored pointer is 0. | `ret = 0` |  | `dd_StartDrawing:29` |
| 6 | Buffer locked | unlock |  | Buffer not locked | In modes 1 and 3 the surface is unlocked (vtable slot 32); in modes 0 to 4 the pixel pointer is then set to 0. For a mode above 4 nothing happens and the pointer stays. |  |  | `dd_StopDrawing:10` |
| 7 | Buffer not locked | unlock |  | Buffer not locked | With a null pixel pointer the unlock call does nothing. |  |  | `dd_StopDrawing:5` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `lock` | dd_StartDrawing() or dd_StartDrawingNoSysLock() | Drawing code is about to write pixels and asks for the frame buffer. |
| `surface-result` | surface lock returns | DirectDraw answered the surface lock request. |
| `unlock` | dd_StopDrawing() | Drawing code finished writing pixels. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 3 | 0 = GDI DIB section, 1 = DirectDraw, draw on surface (windowed), 2 = DirectDraw, memory buffer then Blt, 3 = DirectDraw, draw on surface then Flip, 4 = DirectDraw, memory buffer then Flip | Display mode at 0x014635ac. |
| `lock_ok` | input | bool | 1 |  | The surface lock returned a pixel pointer. |
| `ret` | output | bool | 0 |  | Return value of the lock call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `dd_StartDrawing` | C source | RELOC | GOLD `0x0041dec0` | [`Dd_vesa.c`](../../../../src/Develop/Units/dd_vesa/Dd_vesa.c) |
| `dd_StartDrawingNoSysLock` | C source | RELOC | GOLD `0x0041df80` | [`Dd_vesa.c`](../../../../src/Develop/Units/dd_vesa/Dd_vesa.c) |
| `dd_StopDrawing` | C source | RELOC | GOLD `0x0041e050` | [`Dd_vesa.c`](../../../../src/Develop/Units/dd_vesa/Dd_vesa.c) |
| `dd_LockSurfaceFlags` | C source | RELOC | GOLD `0x0041de30` | [`Dd_vesa.c`](../../../../src/Develop/Units/dd_vesa/Dd_vesa.c) |
| `dd_Line` | C source | EXACT | GOLD `0x0041e8f0` | [`d8_vesa.c`](../../../../src/Develop/Units/d8_vesa/d8_vesa.c) |

## Sub-machines

- [Surface lock with lost surface recovery (GOLD)](dd-gold-surface-lock-retry.md): dd_LockSurfaceFlags locks a DirectDraw surface and, when DirectDraw reports the surface memory as lost (for example after Alt+Tab), restores the surface and tries again.

## Notes

- dd_StopDrawing clears the pixel pointer for modes 0 to 4 (dd_StopDrawing:14, reached by fall-through from the surface unlock), so 0 means 'unlocked' in every valid mode.
- A second lock call while locked is not guarded by these functions.
- Gold DirectDraw dd_Line draws immediately with dd_Line_NoLock after dd_StartDrawing succeeds. The T&L line batch uses the same name for queuing vertices.
