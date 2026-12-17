# Full screen fade overlay

Generated from [`data/ui/ui-d2-screen-fade-overlay.json`](../../data/ui/ui-d2-screen-fade-overlay.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

A textured rectangle that fades in or out over the picture, normally a black screen wipe between views. Up to 32 can exist. The flag word on each overlay says which way it fades, whether it has finished and whether it removes itself.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-screen-fade-overlay)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 11 | `overlay->fade_flags` |

Reviewed: a second reader compared every transition with the code.

![Full screen fade overlay](../../svg/ui/ui-d2-screen-fade-overlay.svg)

```mermaid
stateDiagram-v2
    state "No overlay" as s0
    state "Fading" as s1
    state "Fade finished" as s2
    [*] --> s0
    s0 --> s0: start [!slot_free]
    s0 --> s1: start
    s1 --> s2: draw [time_up && (flags & 3)]
    s1 --> s1: draw
    s2 --> s0: draw [flags & 8]
    s2 --> s2: draw
    s1 --> s0: sweep [flags & 8]
    s2 --> s0: sweep [flags & 8]
    s1 --> s2: sweep
    s1 --> s0: release
    s2 --> s0: release
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No overlay |  | initial | The slot is free and the picture is not covered by this overlay. |  |
| Fading |  | normal | The overlay's opacity runs toward covered or clear. |  |
| Fade finished |  | normal | The final opacity is reached. A covering overlay keeps the screen dark until somebody removes it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No overlay | start | `!slot_free` | No overlay | All 32 slots are taken, so the screen changes without a fade and the caller gets a null pointer. | returns `0` |  | `d2_StartScreenFade.c:41` |
| 1 | No overlay | start |  | Fading | The overlay is created with its texture (often BLACK) and starts to fade. | `finished = 0` | `m_alloc` `d3_LoadTextureWithDefaultTint` | `d2_StartScreenFade.c:44` |
| 2 | Fading | draw | `time_up && (flags & 3)` | Fade finished | The overlay reached its end value. Waiting screens now see that they may continue. | `finished = 1` | `d2_DrawTexturedQuad` | `d2_screen_fades.c:56` |
| 3 | Fading | draw |  | Fading | The next step of the fade is drawn. A long frame advances the fade by at most 3 ticks so it never jumps. |  | `d2_DrawTexturedQuad` | `d2_screen_fades.c:43` |
| 4 | Fade finished | draw | `flags & 8` | No overlay | A self removing fade is drawn once more and then freed. | `finished = 0` | `d2_DrawTexturedQuad` `d2_ReleaseOverlaySprite` | `d2_screen_fades.c:52` |
| 5 | Fade finished | draw |  | Fade finished | The overlay stays at its final opacity, for example as a black cover while the next screen loads. |  | `d2_DrawTexturedQuad` | `d2_screen_fades.c:47` |
| 6 | Fading | sweep | `flags & 8` | No overlay | Nothing is drawn now, so a self removing fade is dropped without playing to its end. | `finished = 0` | `d2_ReleaseOverlaySprite` | `d2_SweepFadeOverlays.c:17` |
| 7 | Fade finished | sweep | `flags & 8` | No overlay | Nothing is drawn now, so a self removing fade that just ended is removed. | `finished = 0` | `d2_ReleaseOverlaySprite` | `d2_SweepFadeOverlays.c:17` |
| 8 | Fading | sweep |  | Fade finished | Nothing is drawn now, so the fade counts as finished at once and no waiting screen hangs. | `finished = 1` |  | `d2_SweepFadeOverlays.c:22` |
| 9 | Fading | release |  | No overlay | The owner removes the overlay before it finished and the picture behind it is visible. |  | `d3_SafeReleaseSceneResource` `m_FreeTracked` | `d2_ReleaseOverlaySprite.c:13` |
| 10 | Fade finished | release |  | No overlay | The owner has swapped the view and removes the cover, so the new picture is visible. | `finished = 0` | `d3_SafeReleaseSceneResource` `m_FreeTracked` | `d2_ReleaseOverlaySprite.c:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | d2_StartScreenFade(...) | A screen change begins and asks for a fade. |
| `draw` | d2_UpdateScreenFade(overlay) | One rendered frame while the overlay exists. |
| `sweep` | d2_SweepFadeOverlays() | A frame passes without 2D rendering while a building transition is active, so the fade cannot be drawn. |
| `release` | d2_ReleaseOverlaySprite(overlay) | The screen that started the fade removes it. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_free` | input | bool | 1 |  | One of the 32 overlay slots is unused. |
| `flags` | input | int | 2 | 1 = fade to covered, 2 = fade to clear, 9 = fade to covered, then remove, 10 = fade to clear, then remove | Fade flags given by the caller. |
| `time_up` | input | bool | 0 |  | The fade's duration in timer ticks has passed, so the overlay reached full or zero opacity. |
| `finished` | output | bool | 0 |  | Flag mask 4. Screens wait for it before they swap the view behind the overlay. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_StartScreenFade` | C source | RELOC | GOLDTL `0x004730c0` | [`d2_StartScreenFade.c`](../../../../src/Develop/Units/m_alloc/d2_StartScreenFade.c) |
| `d2_UpdateScreenFade` | C source | RELOC | GOLDTL `0x00473190` | [`d2_screen_fades.c`](../../../../src/Develop/Units/d2.v1/d2_screen_fades.c) |
| `d2_SweepFadeOverlays` | C source | RELOC | GOLDTL `0x00473320` | [`d2_SweepFadeOverlays.c`](../../../../src/Develop/Units/d2.v1/d2_SweepFadeOverlays.c) |
| `d2_ReleaseOverlaySprite` | C source | RELOC | GOLDTL `0x00473150` | [`d2_ReleaseOverlaySprite.c`](../../../../src/Develop/Units/m_alloc/d2_ReleaseOverlaySprite.c) |
| `d2_TickFadeOverlays` | C source | RELOC | GOLD `0x00472a50` | [`d2_TickFadeOverlays.c`](../../../../src/Develop/Units/d2.v1/d2_TickFadeOverlays.c) |
| `d2_CreateOverlaySprite` | C source | RELOC | GOLD `0x004767c0` | [`d2_CreateOverlaySprite.c`](../../../../src/Develop/Units/d2.v1/d2_CreateOverlaySprite.c) |

## Notes

- d2_TickFadeOverlays and d2_CreateOverlaySprite are the GOLD builds of d2_SweepFadeOverlays and d2_StartScreenFade. GOLD passes 1 instead of 0 as the second texture load argument.
- With neither flag 1 nor 2 set the opacity is never assigned in d2_UpdateScreenFade; no such caller was looked for.
- main_RunFrameLoop.c:472 calls the sweep only when the render branch was skipped and d2_InsideBuildingActive is set.
