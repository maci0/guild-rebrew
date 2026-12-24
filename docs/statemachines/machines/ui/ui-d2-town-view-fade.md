# Options menu fade transition

Generated from [`data/ui/ui-d2-town-view-fade.json`](../../data/ui/ui-d2-town-view-fade.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Screen transition between the 3D world HUD and the in-game options menu (the only callers are d2_RunPauseOptionsMenu and d2_ShowGameOptions). Each direction creates a full screen BLACK overlay sprite, runs frames until the sprite reports that its fade is done (flag 4), swaps the screen content, then starts the opposite fade.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-town-view-fade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Options menu fade transition](../../svg/ui/ui-d2-town-view-fade.svg)

```mermaid
stateDiagram-v2
    state "World HUD shown" as s0
    state "Fading to black (to town view)" as s1
    state "Options menu backdrop shown" as s2
    state "Fading to black (to world HUD)" as s3
    state "Game is exiting" as s4
    [*] --> s0
    s0 --> s1: to-town
    s1 --> s2: fade-done
    s2 --> s3: to-hud
    s3 --> s4: fade-done [exit_game]
    s3 --> s0: fade-done
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| World HUD shown |  | initial | The player is in the 3D town with the normal HUD. |  |
| Fading to black (to town view) |  | normal | Overlay (BLACK, 0x1e, 1). Frames run with (main_LoopFlags & ~0x2000) \| 0x100000 and handler 0. |  |
| Options menu backdrop shown |  | normal | Backdrop sprite 0x794, HUD hidden, dialog form controls marked; the options menu runs over it. A second overlay (BLACK, 0x32, 10) fades the picture in. |  |
| Fading to black (to world HUD) |  | normal | Overlay (BLACK, 0x1e, 1). Frames run with mask 0x24087 and handler 0. |  |
| Game is exiting |  | final | Display surface reset, overlay freed, d2_SceneOverlayModalCount = 6. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | World HUD shown | to-town |  | Fading to black (to town view) | The game starts leaving the 3D view. The screen fades to black while frames keep running without hotkeys. |  | `d2_StartScreenFade` `main_RunFrameLoop` | `d2_EnterMenuScreen.c:24` |
| 1 | Fading to black (to town view) | fade-done |  | Options menu backdrop shown | The dirty rectangle is set to the whole screen. | `loop_flags = 0x24087`<br>`hud_visible = 0` | `d2_MarkDialogFormControls` `d2_ClearScreen` `d2_SetBackdropResource` `d2_ReleaseOverlaySprite` `d2_UpdateHudVisibility` `d2_StartScreenFade` | `d2_EnterMenuScreen.c:28` |
| 2 | Options menu backdrop shown | to-hud |  | Fading to black (to world HUD) | The options menu loop has ended. The screen fades to black again. |  | `d2_StartScreenFade` `main_RunFrameLoop` | `d2_RestoreHudAfterPause.c:29` |
| 3 | Fading to black (to world HUD) | fade-done | `exit_game` | Game is exiting | The game is shutting down during the fade, so the HUD is not restored and rendering is skipped for six frames. | `modal_count = 6` | `d2_ClearScreen` `d2_ReleaseOverlaySprite` | `d2_RestoreHudAfterPause.c:33` |
| 4 | Fading to black (to world HUD) | fade-done |  | World HUD shown | The dirty rectangle is set to the 3D viewport. | `hud_visible = 1` | `d2_ClearScreen` `d2_UpdateHudVisibility` `d2_RestoreHudPanels` `d2_MarkDialogFormControls` `d2_ReleaseOverlaySprite` `d2_StartScreenFade` | `d2_RestoreHudAfterPause.c:39` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-town` | d2_EnterMenuScreen() | The in-game options menu opens: GOLD 0x005d78c0, which loads form menu\options, calls it first at 0x005d78e5. d2_ShowGameOptions also calls it at 0x005d7060 after rebuilding the HUD controls when byte 0x6f25ac is set. |
| `to-hud` | d2_RestoreHudAfterPause() | The options menu loop in 0x005d78c0 has ended (call at 0x005d7c72, after main_RunFrameLoop at 0x005d7c62). |
| `fade-done` | Overlay sprite flag 4 set | The black overlay has finished fading, so the screen content can be swapped or released. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `exit_game` | input | bool | 0 |  | main_ExitGameLoopFlag when the return fade ends. |
| `hud_visible` | output | bool | 1 |  | Argument of the last d2_UpdateHudVisibility call. |
| `loop_flags` | output | int | 0 |  | main_LoopFlags written by the transition. 0 means unchanged. |
| `modal_count` | output | int | 0 |  | d2_SceneOverlayModalCount written on abort. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_EnterMenuScreen` | C source | RELOC | GOLD `0x005d70f0` | [`d2_EnterMenuScreen.c`](../../../../src/Develop/Units/d2.v1/d2_EnterMenuScreen.c) |
| `d2_RestoreHudAfterPause` | C source | RELOC | GOLD `0x005d71d0` | [`d2_RestoreHudAfterPause.c`](../../../../src/Develop/Units/d2.v1/d2_RestoreHudAfterPause.c) |

## Notes

- d2_EnterMenuScreen: GOLD 0x005d70f0, GOLDDE 0x005d6fa0, GOLDTL 0x005e3b70 and GOLDDETL 0x005c50c0. d2_RestoreHudAfterPause: GOLD 0x005d71d0, GOLDDE 0x005d7080, GOLDTL 0x005e3c40 and GOLDDETL 0x005c5190. The instruction addresses on this page are those of GOLD.
- The function names come from the reconstruction. The only callers in GOLD are the in-game options menu function 0x005d78c0 (fade in at 0x005d78e5, return at 0x005d7c72, so it pairs the two halves) and d2_ShowGameOptions (fade in only, at 0x005d7060). The screen between the fades is therefore the options menu over backdrop sprite 0x794, not a separate town overview.
- d2_StartScreenFade (GOLD 0x004767c0, RELOC) stores the sixth argument as the duration in timer ticks (+0x54) and the seventh as the flags word (+0). The GOLD per frame update at 0x00476890 computes v = elapsed / duration for flag 1 (fade to black over 0x1e = 30 ticks) and 1 - elapsed / duration for flag 2, sets flag 4 when v reaches 1.0 or 0.0, and frees the sprite once flags 4 and 8 are both set (0x004769b2..0x00476a4d). So (0x32, 10) fades the black overlay out over 50 ticks and frees itself.
