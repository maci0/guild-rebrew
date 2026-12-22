# Loading screen form

Generated from [`data/ui/ui-d2-loading-screen.json`](../../data/ui/ui-d2-loading-screen.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md)

The loading screen shown while a game session is set up: a random backdrop, the Loading form (network or single player variant) with a 0x246 wide progress bar, and a status line for network loads. d2_LoadingScreenFormId holds the form; progress updates skip only the value -1, and the fade to black at the end destroys the form without resetting the handle.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-loading-screen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 4 | 13 | `d2_LoadingScreenFormId` |

Reviewed: a second reader compared every transition with the code.

![Loading screen form](../../svg/ui/ui-d2-loading-screen.svg)

```mermaid
stateDiagram-v2
    state "Never shown" as s0
    state "Loading screen shown" as s1
    state "Load failed" as s2
    state "Form destroyed, handle kept" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: show [load_ok]
    s0 --> s2: show [!load_ok]
    s3 --> s1: show [load_ok]
    s3 --> s2: show [!load_ok]
    s1 --> s1: progress
    s0 --> s0: progress
    s2 --> s2: progress
    s3 --> s3: progress
    s1 --> s1: status
    any_state --> any_state: status
    s1 --> s3: fade-out
    s2 --> s2: fade-out
    s3 --> s3: fade-out
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Never shown |  | initial | No loading form has been loaded yet; the handle is still its start value 0, so a progress report would pass the -1 test and address form 0. |  |
| Loading screen shown |  | normal | The backdrop and the loading form with its bar are on screen, the overlay is suppressed and the loading timer callback runs. |  |
| Load failed | `-1` | normal | d2_LoadForm returned -1; progress reports are ignored. The backdrop, the suppressed overlay and the loading timer are still set up. |  |
| Form destroyed, handle kept |  | normal | The fade to black destroyed the form and dropped the backdrop, but d2_LoadingScreenFormId still holds the old handle, so later progress reports still pass the -1 test. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Never shown | show | `load_ok` | Loading screen shown | The screen is cleared, one of two loading pictures (0x78e or 0x791, chosen at random) becomes the backdrop, the network or single player loading form is placed near the bottom with an empty bar, and the loading timer starts. | `form_id = 1`<br>`bar = 0` | `d2_ClearScreen` `d2_SetBackdropResource` `d3_SetViewport` `d2_LoadForm` `d2_AddWindowValueGauge` `d2_RenderAndPresentFrame` `tb_OpenFunction` | `d2_ShowLoadingScreen.c:119` |
| 1 | Never shown | show | `!load_ok` | Load failed | The loading form could not be loaded; the handle becomes -1 and later progress reports do nothing. The rest of the setup still runs with handle -1: the gauge is added, a frame is presented and the loading timer starts. | `form_id = -1` | `d2_ClearScreen` `d2_SetBackdropResource` `d3_SetViewport` `d2_LoadForm` `d2_SetForm` `d2_AddWindowValueGauge` `d2_RenderAndPresentFrame` `tb_OpenFunction` | `d2_ShowLoadingScreen.c:119` |
| 2 | Form destroyed, handle kept | show | `load_ok` | Loading screen shown | The next session load builds a fresh loading screen and overwrites the stale handle. | `form_id = 1`<br>`bar = 0` | `d2_ClearScreen` `d2_SetBackdropResource` `d3_SetViewport` `d2_LoadForm` `d2_AddWindowValueGauge` `d2_RenderAndPresentFrame` `tb_OpenFunction` | `d2_ShowLoadingScreen.c:119` |
| 3 | Form destroyed, handle kept | show | `!load_ok` | Load failed | The loading form could not be loaded; the handle becomes -1 and later progress reports do nothing. The rest of the setup still runs with handle -1: the gauge is added, a frame is presented and the loading timer starts. | `form_id = -1` | `d2_ClearScreen` `d2_SetBackdropResource` `d3_SetViewport` `d2_LoadForm` `d2_SetForm` `d2_AddWindowValueGauge` `d2_RenderAndPresentFrame` `tb_OpenFunction` | `d2_ShowLoadingScreen.c:119` |
| 4 | Loading screen shown | progress |  | Loading screen shown | The bar is set to the reported percentage and a frame is presented so the player sees it move during the blocking load. | `bar = pct * 582 / 100` | `d2_SetElementValue` `d2_RenderAndPresentFrame` | `d2_SetProgressPercent.c:15` |
| 5 | Never shown | progress |  | Never shown | Before any loading screen the handle is 0, which passes the -1 test, so the update goes to form 0. | `bar = pct * 582 / 100` | `d2_SetElementValue` `d2_RenderAndPresentFrame` | `d2_SetProgressPercent.c:15` |
| 6 | Load failed | progress |  | Load failed | With the -1 handle of a failed load the report is dropped. |  |  | `d2_SetProgressPercent.c:15` |
| 7 | Form destroyed, handle kept | progress |  | Form destroyed, handle kept | The stale handle passes the -1 test, so the update is applied to whatever the handle now refers to. |  | `d2_SetElementValue` `d2_RenderAndPresentFrame` | `d2_SetProgressPercent.c:15` |
| 8 | Loading screen shown | status |  | Loading screen shown | The status window is cleared and the network load message is written into it. |  | `d2_SetForm` `io_AppendText` `d2_RenderAndPresentFrame` | `d2_ShowNetworkLoadStatus.c:13` |
| 9 | any state | status |  | same state | d2_ShowNetworkLoadStatus does not test the handle, so outside a shown loading screen the text goes to window 2 of whatever form the stored handle names (form 0, -1 or a destroyed form). |  | `d2_SetForm` `io_AppendText` `d2_RenderAndPresentFrame` | `d2_ShowNetworkLoadStatus.c:13` |
| 10 | Loading screen shown | fade-out |  | Form destroyed, handle kept | The loading timer stops, the screen fades to black, then the form and the backdrop are removed and the overlay is allowed again. | `form_id = 2` | `tb_CloseFunction` `d2_StartScreenFade` `d2_DestroyForm` `d2_ClearBackdropResource` `d2_ClearSurface` | `main_FadeOutToBlack.c:67` |
| 11 | Load failed | fade-out |  | Load failed | After a failed load the fade still runs and d2_DestroyForm is called with handle -1; the handle stays -1. |  | `tb_CloseFunction` `d2_StartScreenFade` `d2_DestroyForm` `d2_ClearBackdropResource` `d2_ClearSurface` | `main_FadeOutToBlack.c:67` |
| 12 | Form destroyed, handle kept | fade-out |  | Form destroyed, handle kept | A second fade without a new loading screen destroys the stale handle again; nothing resets it. |  | `tb_CloseFunction` `d2_StartScreenFade` `d2_DestroyForm` `d2_ClearBackdropResource` `d2_ClearSurface` | `main_FadeOutToBlack.c:67` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `show` | d2_ShowLoadingScreen() | A game session starts loading (from main_RunGameLoop and the network start and load paths). |
| `progress` | d2_SetProgressPercent(a, pct) | A loading step reports how far it is. |
| `status` | d2_ShowNetworkLoadStatus(text) | A network load step writes its status text into window 2 of the form. |
| `fade-out` | main_FadeOutToBlack() | Loading is finished and the screen fades to black before the world appears. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `form_id` | internal | int | 0 |  | d2_LoadingScreenFormId: form handle of the loading screen. It lies in the zero filled part of .data, so it starts at 0, and only d2_ShowLoadingScreen stores to it (GOLDTL 0x0053f577 is the only store). The model uses 1 for a loaded form, -1 for a failed load and 2 for a destroyed form whose stale handle is still stored. |
| `load_ok` | input | bool | 1 |  | 1 when d2_LoadForm returns a form handle, 0 when it returns -1. |
| `network` | input | bool | 0 |  | Mask 4 of gm_ClientModeFlags: 1 for a network session (form Misc Loading_net), 0 for a single player session (Loading_game). |
| `pct` | input | int | 0 | 0..100 | Progress percentage passed to d2_SetProgressPercent. |
| `bar` | output | int | 0 |  | Value of the progress bar, 0 to 0x246 (582) pixels: pct * 0x246 / 100. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowLoadingScreen` | C source | RELOC | GOLDTL `0x0053f4c0` | [`d2_ShowLoadingScreen.c`](../../../../src/Develop/Units/d2.v1/d2_ShowLoadingScreen.c) |
| `d2_SetProgressPercent` | C source | RELOC | GOLDTL `0x0053f630` | [`d2_SetProgressPercent.c`](../../../../src/Develop/Units/d2.v1/d2_SetProgressPercent.c) |
| `d2_ShowNetworkLoadStatus` | C source | RELOC | GOLDTL `0x00514570` | [`d2_ShowNetworkLoadStatus.c`](../../../../src/Develop/Units/d2.v1/d2_ShowNetworkLoadStatus.c) |
| `main_FadeOutToBlack` | C source | RELOC | GOLDTL `0x0053f720` | [`main_FadeOutToBlack.c`](../../../../src/Develop/DieGildeAddOn/game/main_FadeOutToBlack.c) |

## Notes

- d2_LoadingScreenFormId (GOLDTL 0x007e1d40) lies past the raw data of .data, so it starts at 0; the -1 test in d2_SetProgressPercent therefore only skips a failed d2_LoadForm.
- d2_ShowNetworkLoadStatus does not test the handle at all.
- GOLD maps the same flow to d2_GoldLoadingScreenFormId (0x75df00) and replaces the timer callback with a no-op.
