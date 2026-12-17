# Present by display mode (GOLD)

Generated from [`data/engine3d/dd-gold-present-dispatch.json`](../../data/engine3d/dd-gold-present-dispatch.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Frame clear and present cycle (GOLD)](dd-gold-frame-present.md)

dd_PresentDrawingBuffer shows the frame in the way the display mode needs: GDI BitBlt, a windowed Blt, a copy into the back surface followed by Blt or Flip, or a plain Flip. The DirectDraw calls are repeated after a lost surface was restored.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/dd-gold-present-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 4 (Micro) | 6 | 18 |  |

Reviewed: a second reader compared every transition with the code.

![Present by display mode (GOLD)](../../svg/engine3d/dd-gold-present-dispatch.svg)

```mermaid
stateDiagram-v2
    state "Select path" as s0
    state "Copy memory buffer to back surface" as s1
    state "Blt back surface to screen" as s2
    state "Flip after copy" as s3
    state "Flip drawn surface" as s4
    state "Present finished" as s5
    [*] --> s0
    s0 --> s5: begin [mode == 0]
    s0 --> s5: begin [mode == 1]
    s0 --> s1: begin [mode == 2 || mode == 4]
    s0 --> s4: begin [mode == 3]
    s0 --> s5: begin
    s1 --> s2: copied [mode == 2 && lock_ok]
    s1 --> s4: copied [mode == 2]
    s1 --> s3: copied [lock_ok]
    s1 --> s5: copied
    s2 --> s5: result [hr == 0]
    s2 --> s2: result [hr == 1 && restore_ok]
    s2 --> s5: result
    s3 --> s5: result [hr == 0]
    s3 --> s3: result [hr == 1 && restore_ok]
    s3 --> s5: result
    s4 --> s5: result [hr == 0]
    s4 --> s4: result [hr == 1 && restore_ok]
    s4 --> s5: result
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Select path |  | initial | The jump table at 0x0041e658 picks the code for the display mode. |  |
| Copy memory buffer to back surface |  | normal | Modes 2 and 4 render into system memory; the frame is copied row by row into the locked back surface, which is then unlocked. |  |
| Blt back surface to screen |  | normal | Mode 2 copies the back surface into the window's client rectangle on the primary surface. |  |
| Flip after copy |  | normal | Mode 4 swaps the copied back surface with the visible one. |  |
| Flip drawn surface |  | normal | Mode 3 drew straight on the back surface and swaps it with the visible one. |  |
| Present finished |  | final | The function returns. Failures are not reported to the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Select path | begin | `mode == 0` | Present finished | GDI mode: the DIB is selected into a memory device context and BitBlt copies it to the window. |  |  | `0x0041e5e9` |
| 1 | Select path | begin | `mode == 1` | Present finished | Windowed surface mode: one Blt with flags 0x1000200 into the client rectangle, without a retry. |  |  | `0x0041e56f` |
| 2 | Select path | begin | `mode == 2 \|\| mode == 4` | Copy memory buffer to back surface | Buffered modes lock the back surface first (mode 4 enters at 0x0041e3d7). |  | `dd_LockPrimarySurface` | `0x0041e45c` |
| 3 | Select path | begin | `mode == 3` | Flip drawn surface | The frame was drawn straight into the hidden picture, so it only has to be swapped onto the screen. Mode 3 goes straight to Flip. |  |  | `0x0041e529` |
| 4 | Select path | begin |  | Present finished | A mode above 4 presents nothing. |  |  | `0x0041e3ca` |
| 5 | Copy memory buffer to back surface | copied | `mode == 2 && lock_ok` | Blt back surface to screen | The frame is in the back surface; mode 2 now blits it with flags 0x1000000. |  | `d3_UnlockSurface` | `0x0041e4e9` |
| 6 | Copy memory buffer to back surface | copied | `mode == 2` | Flip drawn surface | In mode 2 a failed lock jumps into the Flip code of mode 3 without copying anything. |  |  | `0x0041e470` |
| 7 | Copy memory buffer to back surface | copied | `lock_ok` | Flip after copy | The frame is in the back surface; mode 4 now flips. |  | `d3_UnlockSurface` | `0x0041e428` |
| 8 | Copy memory buffer to back surface | copied |  | Present finished | In mode 4 a failed lock ends the present; this frame is not shown. |  |  | `0x0041e3ea` |
| 9 | Blt back surface to screen | result | `hr == 0` | Present finished | The frame is visible in the game window. |  |  | `0x0041e508` |
| 10 | Blt back surface to screen | result | `hr == 1 && restore_ok` | Blt back surface to screen | The surface was lost; after all surfaces are restored the Blt is repeated. |  | `dd_RestoreAllSurfacesIfActive` | `0x0041e520` |
| 11 | Blt back surface to screen | result |  | Present finished | Another error, or the surfaces cannot be restored while the game is inactive: give up for this frame. |  |  | `0x0041e513` |
| 12 | Flip after copy | result | `hr == 0` | Present finished | The copied frame is visible. This path does not toggle the page flag. |  |  | `0x0041e43b` |
| 13 | Flip after copy | result | `hr == 1 && restore_ok` | Flip after copy | Lost surface restored; the Flip is repeated. |  | `dd_RestoreAllSurfacesIfActive` | `0x0041e453` |
| 14 | Flip after copy | result |  | Present finished | This frame cannot be shown and is dropped; the game goes on with the next one. |  |  | `0x0041e446` |
| 15 | Flip drawn surface | result | `hr == 0` | Present finished | The drawn surface is visible and the page toggle at 0x0063120c changes, so the next frame is drawn on the other surface. | `page = !page` |  | `0x0041e556` |
| 16 | Flip drawn surface | result | `hr == 1 && restore_ok` | Flip drawn surface | Lost surface restored; the Flip is repeated. |  | `dd_RestoreAllSurfacesIfActive` | `0x0041e54d` |
| 17 | Flip drawn surface | result |  | Present finished | Give up for this frame without toggling the page. |  |  | `0x0041e540` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `begin` | mode jump table | Present starts and branches on the display mode. |
| `copied` | buffer copy finished | The lock and copy of the memory frame into the back surface finished or failed. |
| `result` | Blt or Flip returns | DirectDraw answered a Blt or Flip call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 3 | 0..5 | Display mode at 0x014635ac. |
| `lock_ok` | input | bool | 1 |  | dd_LockPrimarySurface on the back surface returned a pointer. |
| `hr` | input | int | 0 | 0 = ok, 1 = 0x887601c2 surface lost, 2 = other error | Result of Blt or Flip. |
| `restore_ok` | input | bool | 1 |  | dd_RestoreAllSurfacesIfActive returned nonzero. |
| `page` | output | bool | 0 |  | Flip toggle at 0x0063120c. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `dd_PresentDrawingBuffer` | native disassembly | SIZE_MISMATCH | GOLD `0x0041e390` | [`d3_ClearSoftwareViewport.c`](../../../../src/Develop/Units/d3/d3_ClearSoftwareViewport.c) |

## Notes

- Read from Europa1400Gold.exe 0x0041e390 (SIZE_MISMATCH). The Flip flags argument is 1, or 9 when the byte at 0x00631221 is 0. In the DirectDraw headers 1 is DDFLIP_WAIT and 8 is DDFLIP_NOVSYNC; the binary does not name them.
- The GDI branch (0x0041e5e9 to 0x0041e651) calls GetDC on the window at 0x01463574, CreateCompatibleDC, SelectObject of the DIB section at 0x014650e0, BitBlt of width 0x01463598 by height 0x01463594 to 0,0 with SRCCOPY, ReleaseDC, SelectObject of the old object and DeleteDC; it ignores all results. The copies in modes 2 and 4 are not row loops but one rep movs of the whole memory picture (size 0x0146358c) into the locked surface (0x0041e3f0, 0x0041e476). Mode 2 then gets the target rectangle with GetClientRect, ClientToScreen and OffsetRect before the Blt.
