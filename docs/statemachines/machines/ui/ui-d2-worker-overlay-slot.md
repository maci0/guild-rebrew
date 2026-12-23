# Personalbuch worker location link

Generated from [`data/ui/ui-d2-worker-overlay-slot.json`](../../data/ui/ui-d2-worker-overlay-slot.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Lifetime of the location link next to one of up to three entries in the Personalbuch (staff book). The label names where the worker or cart is. When that place is not the building the book was opened for, a clickable overlay is created; a click enters that building.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-worker-overlay-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 5 | `d2_WorkerOverlayCartCount block: overlays[i]` |

Reviewed: a second reader compared every transition with the code.

![Personalbuch worker location link](../../svg/ui/ui-d2-worker-overlay-slot.svg)

```mermaid
stateDiagram-v2
    state "-1 No overlay" as s0
    state "Overlay element exists" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: init [elsewhere]
    any_state --> s0: init
    s0 --> s1: refresh [has_label && elsewhere]
    s1 --> s1: refresh [has_label]
    s1 --> s1: click [page2]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 No overlay | `-1` | initial | overlays[i] is -1: the entry has only its text label. |  |
| Overlay element exists |  | normal | Element 5 at (0, 0x5a + i * 0x78), font 0x56, control field +0x5c = 1, flags +0x1d0 = 3, associated object = the place. Its text is set from g_14abc14 every refresh. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | init | `elsewhere` | Overlay element exists | The book opens and this cart is somewhere other than the building: its label and the clickable overlay for that place are created. |  | `gm_CollectEntityCarts` `gm_FindHeadIconIndex` `d2_AddElementToWindow` `gm_StartFilteredEntitySearch` `gm_EntityAccumulate` `io_FormatTextBuffer` `d2_ShowTxt` `d2_SetElementFont` `d2_SetControlText` | `d2_InitWorkerOverlaySlots.c:212` |
| 1 | any state | init |  | -1 No overlay | The book opens: the slot's ids are reset to -1. A cart in the building itself gets only its label; slots past the cart count stay empty. |  | `gm_CollectEntityCarts` `gm_FindHeadIconIndex` `d2_AddElementToWindow` `gm_StartFilteredEntitySearch` `gm_EntityAccumulate` `io_FormatTextBuffer` `d2_ShowTxt` `d2_SetElementFont` | `d2_InitWorkerOverlaySlots.c:158` |
| 2 | -1 No overlay | refresh | `has_label && elsewhere` | Overlay element exists | The worker is somewhere else: create the clickable overlay for that place. |  | `gm_StartFilteredEntitySearch` `gm_EntityAccumulate` `io_FormatTextBuffer` `d2_SetLabelText` `d2_AddElementToWindow` `d2_SetElementFont` `d2_SetControlText` | `d2_UpdateWorkerOverlaySlots.c:149` |
| 3 | Overlay element exists | refresh | `has_label` | Overlay element exists | Refresh the label and the overlay text. |  | `gm_StartFilteredEntitySearch` `gm_EntityAccumulate` `io_FormatTextBuffer` `d2_SetLabelText` `d2_SetControlText` | `d2_UpdateWorkerOverlaySlots.c:160` |
| 4 | Overlay element exists | click | `page2` | Overlay element exists | The player clicks the place name and goes to the building where the worker or cart is. d2_EnterBuildingObjekt is called with the overlay's associated object, -1 and an empty string. | `entered++` | `d2_EnterBuildingObjekt` | `d2_UpdateWorkerOverlaySlots.c:173` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | d2_InitWorkerOverlaySlots(window, building) | The Personalbuch opens (d2_RunPersonalbuchDialog, d2_ShowPersonalbuch): all overlay and label ids are set to -1, up to three carts of the building are collected and each gets its row, label and, when it is elsewhere, its overlay. |
| `refresh` | d2_UpdateWorkerOverlaySlots(book_window, current_building) | Called each frame by d2_RunPersonalbuchDialog and d2_ShowPersonalbuch. |
| `click` | Click on the overlay | d2_DialogButtonAction == 5 and d2_CurrentElementId is the overlay element. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_label` | input | bool | 1 |  | labels[i] != -1. d2_InitWorkerOverlaySlots sets a label for every collected cart (at most three). |
| `elsewhere` | input | bool | 0 |  | The resolved place differs from the current building argument. |
| `page2` | input | bool | 1 |  | Byte +0x270 of the book window equals 2. |
| `entered` | output | int | 0 |  | Number of d2_EnterBuildingObjekt calls. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateWorkerOverlaySlots` | C source | RELOC | GOLDTL `0x005b6130` | [`d2_UpdateWorkerOverlaySlots.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateWorkerOverlaySlots.c) |
| `d2_InitWorkerOverlaySlots` | C source | RELOC | GOLDTL `0x005b5eb0` | [`d2_InitWorkerOverlaySlots.c`](../../../../src/Develop/Units/d2.v1/d2_InitWorkerOverlaySlots.c) |

## Notes

- The overlay is never destroyed here, also not when the worker returns to the current building. d2_InitWorkerOverlaySlots resets the ids on every book open without destroying old elements; it formats both label kinds with text 0x1a3e, while the refresh uses 0x1a3f for the unassigned kind.
- Place resolution (lines 62 to 77): a worker with an assignment (+0x24) uses gm_StartFilteredEntitySearch(1, 1, assignment+0xb4) and text id 0x1a3e; otherwise gm_EntityAccumulate(worker) with text id 0x1a3f, replaced by gm_MarketEntity when its first byte is 0x44.
- When the assignment search returns nothing the label buffer is not formatted but still written to the label (line 81).
- GOLDTL is RELOC. The GOLDDETL twin (0x00598930) is NEAR_MATCHING and uses the addresses 0x720264, 0x720270 and 0x72027c for the three arrays.
- When the assignment search returns nothing, the place pointer is 0, which differs from the building, so an overlay is created with associated object 0 (lines 82 to 88; same in d2_InitWorkerOverlaySlots).
