# Interface repair list per screen page (GOLD)

Generated from [`data/ui/ui-d2-gold-dirty-rect-pages.json`](../../data/ui/ui-d2-gold-dirty-rect-pages.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

GOLD draws sliders, gauges and similar parts over the finished interface. Each such rectangle is noted, and before the next frame the clean picture is copied back over it. With page flipping there are two screens, so there are two lists.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-gold-dirty-rect-pages)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 9 | `int at 0x0063120c (page) and int[2] at 0x006ed9a4 (counts)` |

Reviewed: a second reader compared every transition with the code.

![Interface repair list per screen page (GOLD)](../../svg/ui/ui-d2-gold-dirty-rect-pages.svg)

```mermaid
stateDiagram-v2
    state "Drawing page 0" as s0
    state "Drawing page 1" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: note [count_a ≥ 768 || empty_rect || inside_view]
    s0 --> s0: note
    s1 --> s1: note [count_b ≥ 768 || empty_rect || inside_view]
    s1 --> s1: note
    s0 --> s0: repair
    s1 --> s1: repair
    s0 --> s1: present [flips]
    s1 --> s0: present [flips]
    any_state --> any_state: present
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Drawing page 0 | `0` | initial | New rectangles go to the first list. |  |
| Drawing page 1 | `1` | normal | New rectangles go to the second list. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Drawing page 0 | note | `count_a >= 768 \|\| empty_rect \|\| inside_view` | Drawing page 0 | The list is full, the part is empty, or it lies in the area that is redrawn anyway. Nothing is noted. |  |  | `d2_AddSlotDirtyRect.c:17` |
| 1 | Drawing page 0 | note |  | Drawing page 0 | The rectangle is cut to the screen, its left edge is moved to an even pixel and it is stored for later repair. | `count_a++` |  | `d2_AddSlotDirtyRect.c:69` |
| 2 | Drawing page 1 | note | `count_b >= 768 \|\| empty_rect \|\| inside_view` | Drawing page 1 | The list is full, the part is empty, or it lies in the area that is redrawn anyway. Nothing is noted. |  |  | `d2_AddSlotDirtyRect.c:17` |
| 3 | Drawing page 1 | note |  | Drawing page 1 | The rectangle is stored for the second page. | `count_b++` |  | `d2_AddSlotDirtyRect.c:69` |
| 4 | Drawing page 0 | repair |  | Drawing page 0 | Every noted rectangle is copied from the clean interface picture to the screen and the list starts empty. | `repaired = count_a`<br>`count_a = 0` | `d2_BlitSurfaceToSurface` | `d2_FlushDirtyRects.c:29` |
| 5 | Drawing page 1 | repair |  | Drawing page 1 | The second page is repaired from the same clean picture and its list starts empty. | `repaired = count_b`<br>`count_b = 0` | `d2_BlitSurfaceToSurface` | `d2_FlushDirtyRects.c:29` |
| 6 | Drawing page 0 | present | `flips` | Drawing page 1 | The page just drawn becomes visible and the game goes on with the other one. Its list still holds what was painted there two frames ago. |  |  | `0x0041e558` |
| 7 | Drawing page 1 | present | `flips` | Drawing page 0 | The second page becomes visible and drawing returns to the first. |  |  | `0x0041e558` |
| 8 | any state | present |  | same state | Window modes and copied fullscreen frames use one page only. |  |  | `0x0041e390` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `note` | d2_AddSlotDirtyRect(x, y, w, h) | An interface part was painted over the clean picture. |
| `repair` | d2_FlushDirtyRects() | A new frame starts and the traces of the old one must go. |
| `present` | dd_PresentDrawingBuffer() | The finished frame is shown to the player. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `empty_rect` | input | bool | 0 |  | The rectangle has no width or height left after it was cut to the screen. |
| `inside_view` | input | bool | 0 |  | The rectangle lies fully inside the area at 0x00fb9060 to 0x00fb906c. This looks like the 3D view, which is drawn new in every frame. |
| `flips` | input | bool | 1 |  | The frame was shown by a successful page flip, which toggles 0x0063120c. That is display mode 3 (0x0041e529), and also mode 2 when locking the primary surface fails (0x0041e470 jumps to the same flip). A flip that fails, or a lost surface that cannot be restored, returns without the toggle. Mode 4 also flips (0x0041e436) but never toggles. |
| `count_a` | internal | int | 0 | 0..768 | Rectangles noted for page 0, at most 768. |
| `count_b` | internal | int | 0 | 0..768 | Rectangles noted for page 1, at most 768. |
| `repaired` | output | int | 0 |  | Rectangles copied back by the last repair. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_AddSlotDirtyRect` | C source | UNKNOWN | GOLD `0x00468ea0` | [`d2_AddSlotDirtyRect.c`](../../../../src/Develop/Units/d2.v1/d2_AddSlotDirtyRect.c) |
| `d2_FlushDirtyRects` | C source | RELOC | GOLD `0x00468e20` | [`d2_FlushDirtyRects.c`](../../../../src/Develop/Units/d2.v1/d2_FlushDirtyRects.c) |
| `dd_PresentDrawingBuffer` | native disassembly | SIZE_MISMATCH | GOLD `0x0041e390` | [`dd_Dd_vesa.c`](../../../../src/Develop/Units/dd_vesa/dd_Dd_vesa.c) |

## Notes

- GOLDTL keeps the two page lists but never uses them. d2_Open allocates d2_RedrawInfo0 and d2_RedrawInfo1 (0x4000 bytes each, pointers 0x0077257c and 0x00772580, stores at 0x00470107 and 0x0047011b) and vfs_ShutdownResources frees them. d2_AddClippedDirtyRect (GOLDTL 0x004660f0, RELOC) appends one rectangle to both lists (counts 0x0077258c and 0x00772590, no capacity test, left edge made even and the rectangle cut to d2_ClipTop and d2_ClipBottom), but no instruction in GOLDTL calls or references that function, and no other code reads the lists or the counts. The list GOLDTL does use is the single owner list of d2_AddDirtyRect (pointer 0x00772588, d2:RedrawInfoVirtual), which matches GOLD d2_QueueDirtyRect (0x00468fa0) with the list at 0x006ed9a0.
- GOLD has 32 direct calls to 0x00468ea0, among them d2_DestroyGuiElement (0x0046e899) for controls whose window is not active. src/Develop/Unassigned/GOLD.d2_AddDirtyRect.c is a second C body for the same address; it agrees with d2_AddSlotDirtyRect.c and the native code.
- d2_Open allocates 0x3000 bytes for each page list (text d2:d2_RedrawInfo2 for the second). That is 768 entries of 16 bytes.
- The meaning of the skipped area is inferred from its use. Only d2_Open, cut_ExecuteCutscene, d2_InitScreenControls and d2_ShowAmountDialog were seen to touch it.
