# Loading progress overlay

Generated from [`data/ui/ui-d2-progress-overlay.json`](../../data/ui/ui-d2-progress-overlay.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

The loading bar shown while a scene is built. The first call hides the HUD, clears the screen and creates a 400 unit gauge near the bottom. Phase 0 fills the first half, phase 1 the second. When phase 1 reaches its end the gauge is removed and the screen fades in from black.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-progress-overlay)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 3 | `d2_ProgressOverlayGaugeId` |

Reviewed: a second reader compared every transition with the code.

![Loading progress overlay](../../svg/ui/ui-d2-progress-overlay.svg)

```mermaid
stateDiagram-v2
    state "No overlay" as s0
    state "Loading bar shown" as s1
    [*] --> s0
    s0 --> s1: update
    s1 --> s0: update [phase == 1 && cur ≥ max - 1]
    s1 --> s1: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No overlay |  | initial | d2_ProgressOverlayGaugeId is -1. The HUD is visible. |  |
| Loading bar shown |  | normal | d2_SuppressOverlay is 1, the HUD is hidden and dialog controls are marked. Only the gauge is drawn. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No overlay | update |  | Loading bar shown | Loading starts: HUD hidden, dialog controls marked, screen cleared and the gauge created at 0; the same call then sets the gauge for this phase and, as call 0 of the counter, renders and presents the frame. | `steps = 1`<br>`value = phase == 0 ? cur * 200 / max : cur * 200 / max + 200` | `d2_UpdateHudVisibility` `d2_MarkDialogFormControls` `d2_CreateValueGauge` `d2_SetElementValue` `d2_RenderAllElements` `d3_PresentFrame` | `d2_UpdateProgressOverlay.c:103` |
| 1 | Loading bar shown | update | `phase == 1 && cur >= max - 1` | No overlay | The second phase reached its last step: the gauge is destroyed, a 0x5a tick fade from black starts, the HUD and the dialog controls return and, when a HUD theme resource is loaded, the town view is refreshed. d2_SceneOverlayModalCount is set to 1. | `value = 400`<br>`steps++` | `d2_SetElementValue` `d2_DestroyElement` `d2_StartScreenFade` `d2_UpdateHudVisibility` `d2_MarkDialogFormControls` `d2_RefreshTownView` | `d2_UpdateProgressOverlay.c:123` |
| 2 | Loading bar shown | update |  | Loading bar shown | The gauge moves. Every tenth call the elements are rendered and the frame presented so the bar is seen to advance. | `value = phase == 0 ? cur * 200 / max : cur * 200 / max + 200`<br>`steps++` | `d2_SetElementValue` `d2_RenderAllElements` `d3_PresentFrame` | `d2_UpdateProgressOverlay.c:118` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d2_UpdateProgressOverlay(phase, cur, max) | A loader reports progress. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `phase` | input | int | 0 | 0..1 | Argument phase: 0 first half, 1 second half. |
| `cur` | input | int | 0 | 0..100 | Progress within the phase. |
| `max` | input | int | 100 | 1..100 | End value of the phase. |
| `value` | output | int | 0 |  | Gauge value 0 to 400. |
| `steps` | internal | int | 0 |  | d2_ProgressOverlayStepCounter: calls since the overlay appeared. The screen is presented on every tenth. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateProgressOverlay` | C source | RELOC | GOLDTL `0x00526bf0` | [`d2_UpdateProgressOverlay.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateProgressOverlay.c) |
| `d2_UpdateSceneLoadProgress` | C source | RELOC | GOLDTL `0x0053f6a0` | [`d2_UpdateSceneLoadProgress.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSceneLoadProgress.c) |

## Notes

- GOLD keeps a copy of the screen and blits it back instead of clearing through Direct3D, has no fade, and neither hides nor restores the HUD or the dialog controls (no d2_UpdateHudVisibility or d2_MarkDialogFormControls calls, d2_UpdateProgressOverlay.c:55-101); on finish it redraws the HUD theme resource and the town view. The gauge values are the same.
- d2_UpdateSceneLoadProgress is a second, simpler reporter for d2_SetProgressPercent: mode 0 maps a * 70 / (b * 2) + 10, mode 1 maps the same plus 0x2d and skips the call when the percent did not change (d2_SceneLoadProgressLastPct).
- If the gauge cannot be created the call only counts the step.
- A first call with phase 1 and cur >= max - 1 creates the gauge and removes it again in the same call, so the overlay ends where it began.
