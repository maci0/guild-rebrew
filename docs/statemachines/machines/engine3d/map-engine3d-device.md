# Display device and options

Generated from [`data/engine3d/map-engine3d-device.json`](../../data/engine3d/map-engine3d-device.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md)

Display device and options: the 8 machines of this part of the game and what activates them. The display device or a graphics option changes, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-engine3d-device)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 9 | 16 |  |

![Display device and options](../../svg/engine3d/map-engine3d-device.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between frames" as s0
    state "3D engine initialized flag" as s1
    state "Apply graphics options to the engine" as s2
    state "Direct3D device creation with fallbacks" as s3
    state "Display device selection dialog" as s4
    state "Display mode filter per adapter" as s5
    state "Display mode setup" as s6
    state "Display mode teardown" as s7
    state "Lobby scene table updates" as s8
    [*] --> s0
    s0 --> s1: to-d3-engine-init
    s1 --> s0: done
    s0 --> s2: to-d3-graphics-options-apply
    s2 --> s0: done
    s0 --> s3: to-d3-graphics-device-create
    s3 --> s0: done
    s0 --> s4: to-dd-select-device-dialog
    s4 --> s0: done
    s0 --> s5: to-d3-display-adapter-enumeration
    s5 --> s0: done
    s0 --> s6: to-dd-gold-display-mode-setup
    s6 --> s0: done
    s0 --> s7: to-dd-display-mode-release
    s7 --> s0: done
    s0 --> s8: to-d3-lobby-scene-update
    s8 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between frames |  | initial | The engine has nothing to draw or load. |  |
| 3D engine initialized flag |  | normal | d3_Init brings the 3D engine up once the device exists and sets d3_Initialized; d3_Shutdown clears it. Rendering and scene update entry points test the flag before doing any work. | [3D engine initialized flag](d3-engine-init.md) |
| Apply graphics options to the engine |  | normal | d3_ApplyGraphicsOptions pushes the option screen settings into the engine: shadow detail, model LOD mode, texture scale, fog density, character mirror flag, low poly characters, camera limits, floor mipmapping, highlight mode and gamma. | [Apply graphics options to the engine](d3-graphics-options-apply.md) |
| Direct3D device creation with fallbacks |  | normal | d3_CreateGraphicsDevice picks a display adapter and mode (saved settings, or the setup dialog until settings exist) and then tries IDirect3D8::CreateDevice with decreasing demands: behavior flags 0x50, 0x40, then 0x20, each tried a second time when triple buffering was requested. | [Direct3D device creation with fallbacks](d3-graphics-device-create.md) |
| Display device selection dialog |  | normal | Gold only: a Windows dialog in which the player picks the DirectDraw driver (combo 0x66) and the Direct3D device on it (combo 0x67). Changing the driver refills the device list. Closing the dialog stores both choices as GUID strings in the registry key dd_vesa. | [Display device selection dialog (Gold)](dd-select-device-dialog.md) |
| Display mode filter per adapter |  | normal | At start the TL builds list every graphics adapter and its display modes through Direct3D 8. | [Display mode filter per adapter](d3-display-adapter-enumeration.md) |
| Display mode setup |  | normal | GOLD sets up the screen once at 3D engine start: it picks a plain GDI window, a DirectDraw window or exclusive fullscreen, creates the surfaces for that choice and works out the pixel layout. | [Display mode setup (GOLD)](dd-gold-display-mode-setup.md) |
| Display mode teardown |  | normal | Gold only: the display layer keeps a mode number at 0x14635ac. dd_ReleaseDisplayResources first steps an active mode down to its released base mode (4 to 3, 2 to 1) and then frees what that base mode owns: COM objects for the DirectDraw based modes 3 and 1, a GDI object for mode 0. | [Display mode teardown (Gold)](dd-display-mode-release.md) |
| Lobby scene table updates |  | normal | Despite the d3 prefix this is multiplayer lobby state: d3_ApplyLobbySceneUpdate applies one network record to the lobby tables (player id table, 0x5b byte scene entries, chat log) and marks them dirty for redraw. d3_InitSceneState clears the tables. | [Lobby scene table updates](d3-lobby-scene-update.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between frames | to-d3-engine-init |  | 3D engine initialized flag | The display device or a graphics option changes. |  |  |  |
| 1 | 3D engine initialized flag | done |  | Between frames | 3D engine initialized flag has finished its step and control returns to the caller. |  |  |  |
| 2 | Between frames | to-d3-graphics-options-apply |  | Apply graphics options to the engine | The display device or a graphics option changes. |  |  |  |
| 3 | Apply graphics options to the engine | done |  | Between frames | Apply graphics options to the engine has finished its step and control returns to the caller. |  |  |  |
| 4 | Between frames | to-d3-graphics-device-create |  | Direct3D device creation with fallbacks | The display device or a graphics option changes. |  |  |  |
| 5 | Direct3D device creation with fallbacks | done |  | Between frames | Direct3D device creation with fallbacks has finished its step and control returns to the caller. |  |  |  |
| 6 | Between frames | to-dd-select-device-dialog |  | Display device selection dialog | The display device or a graphics option changes. |  |  |  |
| 7 | Display device selection dialog | done |  | Between frames | Display device selection dialog has finished its step and control returns to the caller. |  |  |  |
| 8 | Between frames | to-d3-display-adapter-enumeration |  | Display mode filter per adapter | The display device or a graphics option changes. |  |  |  |
| 9 | Display mode filter per adapter | done |  | Between frames | Display mode filter per adapter has finished its step and control returns to the caller. |  |  |  |
| 10 | Between frames | to-dd-gold-display-mode-setup |  | Display mode setup | The display device or a graphics option changes. |  |  |  |
| 11 | Display mode setup | done |  | Between frames | Display mode setup has finished its step and control returns to the caller. |  |  |  |
| 12 | Between frames | to-dd-display-mode-release |  | Display mode teardown | The display device or a graphics option changes. |  |  |  |
| 13 | Display mode teardown | done |  | Between frames | Display mode teardown has finished its step and control returns to the caller. |  |  |  |
| 14 | Between frames | to-d3-lobby-scene-update |  | Lobby scene table updates | The display device or a graphics option changes. |  |  |  |
| 15 | Lobby scene table updates | done |  | Between frames | Lobby scene table updates has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-d3-engine-init` | 3D engine initialized flag | The display device or a graphics option changes: 3D engine initialized flag. |
| `to-d3-graphics-options-apply` | Apply graphics options to the engine | The display device or a graphics option changes: Apply graphics options to the engine. |
| `to-d3-graphics-device-create` | Direct3D device creation with fallbacks | The display device or a graphics option changes: Direct3D device creation with fallbacks. |
| `to-dd-select-device-dialog` | Display device selection dialog | The display device or a graphics option changes: Display device selection dialog (Gold). |
| `to-d3-display-adapter-enumeration` | Display mode filter per adapter | The display device or a graphics option changes: Display mode filter per adapter. |
| `to-dd-gold-display-mode-setup` | Display mode setup | The display device or a graphics option changes: Display mode setup (GOLD). |
| `to-dd-display-mode-release` | Display mode teardown | The display device or a graphics option changes: Display mode teardown (Gold). |
| `to-d3-lobby-scene-update` | Lobby scene table updates | The display device or a graphics option changes: Lobby scene table updates. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_Init` | C source | RELOC | GOLDTL `0x00439020` | [`d3_Init.c`](../../../../src/Develop/Units/d3/d3_Init.c) |
| `d3_ApplyGraphicsOptions` | C source | RELOC | GOLDTL `0x005e22a0` | [`d3_ApplyGraphicsOptions.c`](../../../../src/Develop/Units/d3/d3_ApplyGraphicsOptions.c) |
| `d3_CreateGraphicsDevice` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0041a970` | [`d3_CreateGraphicsDevice.c`](../../../../src/Develop/Units/d3/d3_CreateGraphicsDevice.c) |
| `dd_SelectDeviceDialogProc` | C source | RELOC | GOLD `0x0041c830` | [`dd_SelectDeviceDialogProc.c`](../../../../src/Develop/Units/d3/dd_SelectDeviceDialogProc.c) |
| `d3_EnumerateDisplayAdapters` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0041a380` | [`d3_EnumerateDisplayAdapters.c`](../../../../src/Develop/Units/m_alloc/d3_EnumerateDisplayAdapters.c) |
| `GOLD 0x0041d2e0 (display mode setup, no source file)` | native disassembly | UNKNOWN | GOLD `0x0041d2e0` |  |
| `dd_ReleaseDisplayResources` | C source | RELOC | GOLD `0x0041be00` | [`dd_RestoreAllSurfacesIfActive.c`](../../../../src/Develop/Units/d3/dd_RestoreAllSurfacesIfActive.c) |
| `d3_ApplyLobbySceneUpdate` | C source | RELOC | GOLDTL `0x004ce430` | [`d3_ApplyLobbySceneUpdate.c`](../../../../src/Develop/Units/d3/d3_ApplyLobbySceneUpdate.c) |

## Sub-machines

- [3D engine initialized flag](d3-engine-init.md): d3_Init brings the 3D engine up once the device exists and sets d3_Initialized; d3_Shutdown clears it. Rendering and scene update entry points test the flag before doing any work.
- [Apply graphics options to the engine](d3-graphics-options-apply.md): d3_ApplyGraphicsOptions pushes the option screen settings into the engine: shadow detail, model LOD mode, texture scale, fog density, character mirror flag, low poly characters, camera limits, floor mipmapping, highlight mode and gamma. Each step event is the next block of the one call.
- [Direct3D device creation with fallbacks](d3-graphics-device-create.md): d3_CreateGraphicsDevice picks a display adapter and mode (saved settings, or the setup dialog until settings exist) and then tries IDirect3D8::CreateDevice with decreasing demands: behavior flags 0x50, 0x40, then 0x20, each tried a second time when triple buffering was requested.
- [Display device selection dialog (Gold)](dd-select-device-dialog.md): Gold only: a Windows dialog in which the player picks the DirectDraw driver (combo 0x66) and the Direct3D device on it (combo 0x67). Changing the driver refills the device list. Closing the dialog stores both choices as GUID strings in the registry key dd_vesa. In a second mode the driver is fixed and only the device can be chosen.
- [Display mode filter per adapter](d3-display-adapter-enumeration.md): At start the TL builds list every graphics adapter and its display modes through Direct3D 8. Each mode runs through a filter: duplicates, modes below the wanted size, modes the hardware device cannot use, and in windowed play modes that differ from the desktop format are dropped. For the rest a depth buffer format is chosen. An adapter that ends with no modes, or cannot render in a window when windowed play is wanted, is removed.
- [Display mode setup (GOLD)](dd-gold-display-mode-setup.md): GOLD sets up the screen once at 3D engine start: it picks a plain GDI window, a DirectDraw window or exclusive fullscreen, creates the surfaces for that choice and works out the pixel layout. Any hard failure releases what was created and the start of the engine fails.
- [Display mode teardown (Gold)](dd-display-mode-release.md): Gold only: the display layer keeps a mode number at 0x14635ac. dd_ReleaseDisplayResources first steps an active mode down to its released base mode (4 to 3, 2 to 1) and then frees what that base mode owns: COM objects for the DirectDraw based modes 3 and 1, a GDI object for mode 0.
- [Lobby scene table updates](d3-lobby-scene-update.md): Despite the d3 prefix this is multiplayer lobby state: d3_ApplyLobbySceneUpdate applies one network record to the lobby tables (player id table, 0x5b byte scene entries, chat log) and marks them dirty for redraw. d3_InitSceneState clears the tables.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
