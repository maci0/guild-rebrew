# Game window and display device setup

Generated from [`data/runtime/runtime-display-setup.json`](../../data/runtime/runtime-display-setup.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

main_CreateGameWindowAndDevice brings the game window to its final size, creates the Direct3D device for the configured resolution, starts the 3D engine, hides the cursor, sets up the mouse and opens the 2D interface layer. Each stage that fails ends the function with 0, and a failed device creation also tears down the allocator and the error handler.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-display-setup)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 7 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Game window and display device setup](../../svg/runtime/runtime-display-setup.svg)

```mermaid
stateDiagram-v2
    state "No display yet" as s0
    state "Window sized and centred" as s1
    state "Direct3D device created" as s2
    state "3D engine started" as s3
    state "Mouse set up" as s4
    state "Interface open" as s5
    state "Setup failed" as s6
    [*] --> s0
    s0 --> s1: create
    s1 --> s6: [!device_ok]
    s1 --> s2
    s2 --> s6: [!d3_ok]
    s2 --> s3
    s3 --> s4: [windowed == 0 && !is_nt && screensaver_on]
    s3 --> s4: [windowed == 0]
    s3 --> s4
    s4 --> s6: [!d2_ok]
    s4 --> s5
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No display yet |  | initial | The window exists but nothing can be drawn. |  |
| Window sized and centred |  | choice | The INI settings are loaded, the 3D viewport leaves a 0x6a pixel strip at the right for the interface, and the window is centred on the work area. In full screen it is made topmost. GOLD chooses its resolution here, see the linked machine. | [GOLD resolution fallback](runtime-gold-resolution-fallback.md) |
| Direct3D device created |  | choice | The display adapters were listed and a device was created for the configured width and height with 16 bit colour. |  |
| 3D engine started |  | choice | d3_Init took the device settings and the scene cameras exist. The mouse cursor of Windows is hidden. |  |
| Mouse set up |  | choice | DirectInput owns the mouse. Game settings and the asset folders (textures, animations/, objects, groups/, scripts/, forms) are set. |  |
| Interface open |  | final | The 2D interface layer is open and the mouse limits are set. The game can show its first screen. |  |
| Setup failed |  | final | The function returned 0 and the client cannot start. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No display yet | create |  | Window sized and centred | The player's saved settings are read and the window takes the configured resolution. | `ret = 0`<br>`mouse_mode = 0`<br>`screensaver_disabled = 0`<br>`runtime_torn_down = 0` | `io_LoadIniSettings` `SystemParametersInfoA` `AdjustWindowRectEx` `SetWindowPos` `main_PumpWindowMessages` | `main_CreateGameWindowAndDevice.c:271` |
| 1 | Window sized and centred | automatic | `!device_ok` | Setup failed | No Direct3D 8.1 device can be created, for example on a machine without a suitable graphics card. The failure text is reported and the base services are shut down at once. | `runtime_torn_down = 1` | `d3_EnumerateDisplayAdapters` `d3_CreateGraphicsDevice` `ReportMessage` `d3_ClearDisplayAdapterList` `m_ShutdownAllocator` `ShutdownClientLogAndErrorHandler` | `main_CreateGameWindowAndDevice.c:321` |
| 2 | Window sized and centred | automatic |  | Direct3D device created | A device exists for the wanted mode and the adapter list is no longer needed. |  | `d3_EnumerateDisplayAdapters` `d3_CreateGraphicsDevice` `d3_ClearDisplayAdapterList` | `main_CreateGameWindowAndDevice.c:327` |
| 3 | Direct3D device created | automatic | `!d3_ok` | Setup failed | The 3D engine cannot start on the device. The function returns 0 without tearing anything down. |  | `d3_Init` | `main_CreateGameWindowAndDevice.c:329` |
| 4 | Direct3D device created | automatic |  | 3D engine started | The engine is up. ShowCursor(0) is repeated until the Windows cursor is hidden, because the game draws its own. |  | `d3_Init` `d3_CreateSceneCameras` `ShowCursor` | `main_CreateGameWindowAndDevice.c:331` |
| 5 | 3D engine started | automatic | `windowed == 0 && !is_nt && screensaver_on` | Mouse set up | Full screen on Windows 9x with an active screen saver: the saver is switched off so it cannot interrupt the game, then the mouse is taken. | `mouse_mode = 1`<br>`screensaver_disabled = 1` | `main_IsScreensaverActive` `main_SetScreensaverActive` `io_InitDirectInputMouse` `io_SetMouseSensitivity` | `main_CreateGameWindowAndDevice.c:338` |
| 6 | 3D engine started | automatic | `windowed == 0` | Mouse set up | Full screen: the mouse is opened with mode value 1 and sensitivity 0x50. | `mouse_mode = 1` | `io_InitDirectInputMouse` `io_SetMouseSensitivity` | `main_CreateGameWindowAndDevice.c:341` |
| 7 | 3D engine started | automatic |  | Mouse set up | Windowed: the mouse is opened with mode value 6, so other windows keep working. | `mouse_mode = 6` | `io_InitDirectInputMouse` | `main_CreateGameWindowAndDevice.c:345` |
| 8 | Mouse set up | automatic | `!d2_ok` | Setup failed | The interface graphics cannot be opened. The function returns 0. |  | `gm_ApplyGameSettings` `d3_ApplyGraphicsOptions` `d2_Open` | `main_CreateGameWindowAndDevice.c:357` |
| 9 | Mouse set up | automatic |  | Interface open | The interface is open for the language folder named in the INI file. Mouse limits are the viewport width minus 8 and the screen height. | `ret = 1` | `gm_ApplyGameSettings` `d3_ApplyGraphicsOptions` `d2_Open` `d2_InitOverlayState` `main_PumpWindowMessages` | `main_CreateGameWindowAndDevice.c:359` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | main_CreateGameWindowAndDevice(windowed) | Client start, after the runtime services are up and the window exists. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `windowed` | input | int | 0 | 0 = full screen, 1 = windowed | The only argument. 1 is passed on as the windowed flag of the device; 0 means exclusive full screen use. |
| `device_ok` | input | bool | 1 |  | d3_CreateGraphicsDevice finds a usable adapter and mode. |
| `d3_ok` | input | bool | 1 |  | d3_Init succeeds. |
| `d2_ok` | input | bool | 1 |  | d2_Open loads the interface graphics project for the configured language. |
| `is_nt` | input | bool | 1 |  | main_IsWindowsNT: the game runs on an NT based Windows. |
| `screensaver_on` | input | bool | 0 |  | The Windows screen saver is enabled (only asked on Windows 9x). |
| `mouse_mode` | output | int | 0 | 0 = not set up, 1 = full screen mode value 1, sensitivity 0x50, 6 = windowed mode value 6 | Cooperative mode value given to io_InitDirectInputMouse. |
| `screensaver_disabled` | output | bool | 0 |  | The game switched the screen saver off and remembers to restore it. |
| `runtime_torn_down` | output | bool | 0 |  | Allocator and error handler were shut down by the failure path. |
| `ret` | output | int | 0 |  | 1 when the game can start drawing. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_CreateGameWindowAndDevice` | C source | RELOC | GOLDTL `0x00538850` | [`main_CreateGameWindowAndDevice.c`](../../../../src/Develop/DieGildeAddOn/game/main_CreateGameWindowAndDevice.c) |

## Sub-machines

- [GOLD resolution fallback](runtime-gold-resolution-fallback.md): GOLD edition only. main_CreateGameWindowAndDevice asks DirectDraw which of the three supported 16 bit resolutions exist (800x600, 1024x768, 1152x864) and keeps the configured one when the display has it. Otherwise it falls back to another supported resolution in a fixed order.

## Notes

- The parameter is named topmost in the C source. A nonzero value selects HWND_TOP and 0 selects HWND_TOPMOST (main_CreateGameWindowAndDevice.c:289 to main_CreateGameWindowAndDevice.c:293), and `topmost == 1` is the windowed argument of the device calls, so this document calls it windowed.
- Device settings filled before creation: 16 bit format value 0x10, texture format DXT1 (0x31545844), texture divider from the INI file, LOD mode 2 (main_CreateGameWindowAndDevice.c:296 to main_CreateGameWindowAndDevice.c:318).
- The device failure path shuts down the allocator and the error handler but not the VFS or the timer (main_CreateGameWindowAndDevice.c:322 to main_CreateGameWindowAndDevice.c:324).
- GOLD uses DirectDraw and main_CreateGameWindowAndDevice (0x00531cb0) for this step. Its resolution choice is the machine runtime-gold-resolution-fallback.
- The file sits under Units/m_alloc by address. It is client start code.
