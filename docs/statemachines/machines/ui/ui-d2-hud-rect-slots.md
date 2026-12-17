# HUD click rectangle slots

Generated from [`data/ui/ui-d2-hud-rect-slots.json`](../../data/ui/ui-d2-hud-rect-slots.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Counter-based allocator for d2_HudRectSlots, screen rectangles that d2_ProcessMouseInput hit-tests each frame to report a hovered or pressed HUD area. The only allocation in the reconstruction is the 48x48 clock rectangle created with the HUD panels and freed when they are destroyed. Allocation always uses the slot numbered count + 1; freeing clears the given slot and decrements the count without checking that it was the last one.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-hud-rect-slots)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 9 | `d2_HudRectSlotCount` |

Reviewed: a second reader compared every transition with the code.

![HUD click rectangle slots](../../svg/ui/ui-d2-hud-rect-slots.svg)

```mermaid
stateDiagram-v2
    state "Empty" as s0
    state "In use" as s1
    state "Over capacity" as s2
    [*] --> s0
    s0 --> s1: alloc
    s1 --> s2: alloc [count + 1 ＞ 0x40]
    s1 --> s1: alloc
    s2 --> s2: alloc
    s1 --> s0: free [index ≥ 0 && count == 1]
    s1 --> s1: free [index ≥ 0]
    s2 --> s1: free [index ≥ 0 && count - 1 ≤ 0x40]
    s2 --> s2: free [index ≥ 0]
    s0 --> s0: free
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Empty | `0` | initial | No HUD rectangle is registered. |  |
| In use |  | normal | Between 1 and 0x40 rectangles are registered and the mouse hit test can report them. |  |
| Over capacity |  | normal | The count passed 0x40. Further allocations still raise the count but write no slot and return 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Empty | alloc |  | In use | The rectangle goes into slot 1 with its used flag set, and the slot number is returned. The count is also copied into sv_ActiveSceneDialogId. | `count++`<br>`ret = count` |  | `d2_hud_rect_slots.c:41` |
| 1 | In use | alloc | `count + 1 > 0x40` | Over capacity | The table is full. The count still grows and is copied into sv_ActiveSceneDialogId, but no rectangle is stored. | `count++`<br>`ret = 0` |  | `d2_hud_rect_slots.c:44` |
| 2 | In use | alloc |  | In use | The rectangle goes into the next numbered slot, which may still hold a live rectangle if an earlier slot was freed out of order. | `count++`<br>`ret = count` |  | `d2_hud_rect_slots.c:47` |
| 3 | Over capacity | alloc |  | Over capacity | Still full; only the count grows. | `count++`<br>`ret = 0` |  | `d2_hud_rect_slots.c:44` |
| 4 | In use | free | `index >= 0 && count == 1` | Empty | The last rectangle is cleared, which happens when the HUD panels are destroyed. | `count--` |  | `d2_hud_rect_slots.c:63` |
| 5 | In use | free | `index >= 0` | In use | The given slot is zeroed and the count drops by one. | `count--` |  | `d2_hud_rect_slots.c:63` |
| 6 | Over capacity | free | `index >= 0 && count - 1 <= 0x40` | In use | Freeing brings the count back within the table. | `count--` |  | `d2_hud_rect_slots.c:63` |
| 7 | Over capacity | free | `index >= 0` | Over capacity | The given slot is zeroed; the count stays above the table size. | `count--` |  | `d2_hud_rect_slots.c:63` |
| 8 | Empty | free |  | Empty | Nothing is registered, so the call does nothing. |  |  | `d2_hud_rect_slots.c:62` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `alloc` | d2_AllocHudRectSlot(x, y, w, h, flag) | Registers a clickable HUD rectangle, called from d2_InitHudPanels (GOLD: d2_InitScreenControls) for the clock. |
| `free` | d2_FreeHudRectSlot(index) | Removes a rectangle, called from d2_DestroyAllHudPanels when the clock slot is not -1. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | internal | int | 0 | 0.. | d2_HudRectSlotCount, the number of allocations not yet freed. It is also the index of the most recently allocated slot. |
| `index` | input | int | 1 |  | Slot index passed to d2_FreeHudRectSlot. |
| `ret` | output | int | 0 |  | Slot index returned by d2_AllocHudRectSlot, 0 when the table is full. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_AllocHudRectSlot` | C source | RELOC | GOLDTL `0x00475290` | [`d2_hud_rect_slots.c`](../../../../src/Develop/Units/d2.v1/d2_hud_rect_slots.c) |
| `d2_FreeHudRectSlot` | C source | RELOC | GOLDTL `0x004752e0` | [`d2_hud_rect_slots.c`](../../../../src/Develop/Units/d2.v1/d2_hud_rect_slots.c) |

## Notes

- Slot 0 is never handed out: the first allocation returns 1.
- d2_ProcessMouseInput.c:245 hit-tests only slots 0..31, so slots 32..0x40 accepted by the allocator are never reported as hovered or pressed.
- The allocator writes the new count into sv_ActiveSceneDialogId (d2_hud_rect_slots.c:43). What that global means at this point is not established.
