# Image cross fade element (GOLD)

Generated from [`data/ui/ui-d2-image-crossfade-gold.json`](../../data/ui/ui-d2-image-crossfade-gold.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

GOLD only. A GUI element of kind 0x44 blends a picture over a saved background in steps of 8, holds the finished picture for a few more frames, then frees itself. No resource in the shipped GFX archive has kind 0x44, so the element is never created.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-image-crossfade-gold)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 5 | `FadeOverlay.step` |

Reviewed: a second reader compared every transition with the code.

![Image cross fade element (GOLD)](../../svg/ui/ui-d2-image-crossfade-gold.svg)

```mermaid
stateDiagram-v2
    state "No cross fade" as s0
    state "Blending" as s1
    state "Finished picture held" as s2
    [*] --> s0
    s0 --> s1: create
    s1 --> s1: draw [step + 8 ≤ 0xff]
    s1 --> s2: draw
    s2 --> s0: draw [step + 8 ＞ 0x120]
    s2 --> s2: draw
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No cross fade |  | initial | No fade element exists. |  |
| Blending |  | normal | The new picture becomes more visible with each frame. |  |
| Finished picture held |  | normal | The new picture is fully visible and copied without blending. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No cross fade | create |  | Blending | The cross fade starts with the old background visible. | `step = 0` |  | `d2_StepFadeOverlay.c:26` |
| 1 | Blending | draw | `step + 8 <= 0xff` | Blending | The picture is drawn a little stronger over the old background. | `step += 8` | `d2_SetBlitParams` | `d2_StepFadeOverlay.c:30` |
| 2 | Blending | draw |  | Finished picture held | The blend is complete, so the picture is copied as it is. | `step += 8` |  | `d2_StepFadeOverlay.c:40` |
| 3 | Finished picture held | draw | `step + 8 > 0x120` | No cross fade | The hold time is over. The element and both pictures are freed and the dword at 0xf8abc8 is cleared. | `step = 0` | `m_FreeTracked` `d2_DestroyGuiElement` | `d2_StepFadeOverlay.c:49` |
| 4 | Finished picture held | draw |  | Finished picture held | The finished picture stays on screen. | `step += 8` |  | `d2_StepFadeOverlay.c:41` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | fade element created | Other code adds a kind 0x44 element with a saved background and a target picture. |
| `draw` | d2_StepFadeOverlay(element) | d2_RenderAllElements draws the element in one frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `step` | internal | int | 0 |  | Blend strength, 0 to 0xff while blending. It keeps counting to 0x120 to time the hold. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_StepFadeOverlay` | C source | RELOC | GOLD `0x00476100` | [`d2_StepFadeOverlay.c`](../../../../src/Develop/Units/d2.v1/d2_StepFadeOverlay.c) |

## Notes

- No creator of kind 0x44 elements exists in the code or the shipped resource table, so the start value 0 of step is an assumption. Examined in GOLD: d2_StepFadeOverlay has one caller, d2_RenderAllElements (0x0046dee9, case 0x44); d2_CreateGuiElement takes the kind from the resource table (d2_FileObjTable + id * 0x54 + 0x3c); the other callers of d2_AllocGuiElement set other kinds (for example 0x47 at 0x0046c2ab); no instruction in .text stores the immediate 0x44 to a control's kind field at +0x18 or to a resource record's kind at +0x3c, and no d2 function writes +0x3c of a resource record at all (the records are read whole from the GFX file). The GUI resource table holds no kind 0x44 entry either: GOLD opens it with the format '%sgfx\%s' (0x5fea48) and d2_Open reads a dword count and count records of 0x54 bytes (d2_Open.c:375-390). The installed gfx\GILDE_ADD_ON_ENGLISH.GFX has 2015 records whose kind dword at +0x3c is only 1, 4, 5, 7 or 8. So no shipped resource and no code creates a kind 0x44 element, and this machine does not run with the shipped data.
- The dword 0xf8abc8 cleared at the end (0x004761f9) has no other direct reader or writer in GOLD: its other seven occurrences in .text (0x00476b9c to 0x00476e85) are loop end compares for d2_DisplayCounters (0xf8ab80, 6 entries of 0x0c bytes), whose end is 0xf8abc8. Its purpose is unknown.
