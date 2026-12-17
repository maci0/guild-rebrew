# Image cross fade element (GOLD)

Generated from [`data/ui/ui-d2-image-crossfade-gold.json`](../../data/ui/ui-d2-image-crossfade-gold.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

GOLD only. A GUI element of kind 0x44 blends a picture over a saved background in steps of 8, holds the finished picture for a few more frames, then frees itself.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-image-crossfade-gold)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 5 | `FadeOverlay.step` |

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
| 0 | No cross fade | create |  | Blending | The cross fade starts with the old background visible. | `step = 0` |  | `d2_StepFadeOverlay.c:25` |
| 1 | Blending | draw | `step + 8 <= 0xff` | Blending | The picture is drawn a little stronger over the old background. | `step += 8` | `d2_SetBlitParams` | `d2_StepFadeOverlay.c:29` |
| 2 | Blending | draw |  | Finished picture held | The blend is complete, so the picture is copied as it is. | `step += 8` |  | `d2_StepFadeOverlay.c:39` |
| 3 | Finished picture held | draw | `step + 8 > 0x120` | No cross fade | The hold time is over. The element and both pictures are freed and the global that marks a running fade is cleared. | `step = 0` | `m_FreeTracked` `d2_DestroyGuiElement` | `d2_StepFadeOverlay.c:48` |
| 4 | Finished picture held | draw |  | Finished picture held | The finished picture stays on screen. | `step += 8` |  | `d2_StepFadeOverlay.c:40` |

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

- The creator of kind 0x44 elements was not found by searching the recovered C, so the start value 0 is an assumption.
- The address 0xf8abc8 is cleared at the end; its name is unknown and 'running fade marker' is inferred from that use.
