# Personalbuch worker location link

Generated from [`data/ui/ui-d2-worker-overlay-slot.json`](../../data/ui/ui-d2-worker-overlay-slot.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Lifetime of the location link next to one of up to three entries in the Personalbuch (staff book). The label names where the worker or cart is. When that place is not the building the book was opened for, a clickable overlay is created; a click enters that building.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-worker-overlay-slot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 3 | `d2_WorkerOverlayCartCount block: overlays[i]` |

Not yet reviewed by a second reader.

![Personalbuch worker location link](../../svg/ui/ui-d2-worker-overlay-slot.svg)

```mermaid
stateDiagram-v2
    state "-1 No overlay" as s0
    state "Overlay element exists" as s1
    [*] --> s0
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
| 0 | -1 No overlay | refresh | `has_label && elsewhere` | Overlay element exists | The worker is somewhere else: create the clickable overlay for that place. |  | `d2_SetLabelText` `d2_AddElementToWindow` `d2_SetElementFont` `d2_SetControlText` | `d2_UpdateWorkerOverlaySlots.c:84` |
| 1 | Overlay element exists | refresh | `has_label` | Overlay element exists | Refresh the label and the overlay text. |  | `d2_SetLabelText` `d2_SetControlText` | `d2_UpdateWorkerOverlaySlots.c:95` |
| 2 | Overlay element exists | click | `page2` | Overlay element exists | The player clicks the place name and goes to the building where the worker or cart is. d2_EnterBuildingObjekt is called with the overlay's associated object, -1 and an empty string. | `entered++` | `d2_EnterBuildingObjekt` | `d2_UpdateWorkerOverlaySlots.c:108` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | d2_UpdateWorkerOverlaySlots() | Called each frame by d2_RunPersonalbuchDialog and d2_ShowPersonalbuch. |
| `click` | Click on the overlay | d2_DialogButtonAction == 5 and d2_CurrentElementId is the overlay element. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_label` | input | bool | 1 |  | labels[i] != -1. |
| `elsewhere` | input | bool | 0 |  | The resolved place differs from the current building argument. |
| `page2` | input | bool | 1 |  | Byte +0x270 of the book window equals 2. |
| `entered` | output | int | 0 |  | Number of d2_EnterBuildingObjekt calls. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateWorkerOverlaySlots` | C source | RELOC | GOLDTL `0x005b6130` | [`d2_UpdateWorkerOverlaySlots.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateWorkerOverlaySlots.c) |

## Notes

- The overlay is never destroyed here, also not when the worker returns to the current building. The slots are set up by d2_InitWorkerOverlaySlots, which was not modelled.
- Place resolution (lines 62 to 77): a worker with an assignment (+0x24) uses gm_StartFilteredEntitySearch(1, 1, assignment+0xb4) and text id 0x1a3e; otherwise gm_EntityAccumulate(worker) with text id 0x1a3f, replaced by gm_MarketEntity when its first byte is 0x44.
- When the assignment search returns nothing the label buffer is not formatted but still written to the label (line 81).
- GOLDTL is RELOC. The GOLDDETL twin (0x00598930) is NEAR_MATCHING and uses the addresses 0x720264, 0x720270 and 0x72027c for the three arrays.
