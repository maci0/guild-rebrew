# Direct3D device creation with fallbacks

Generated from [`data/engine3d/d3-graphics-device-create.json`](../../data/engine3d/d3-graphics-device-create.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md)

d3_CreateGraphicsDevice picks a display adapter and mode (saved settings, or the setup dialog until settings exist) and then tries IDirect3D8::CreateDevice with decreasing demands: behavior flags 0x50, 0x40, then 0x20, each tried a second time when triple buffering was requested.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-graphics-device-create)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 12 | 24 | `d3_Direct3DDevice8` |

Reviewed: a second reader compared every transition with the code.

![Direct3D device creation with fallbacks](../../svg/engine3d/d3-graphics-device-create.svg)

```mermaid
stateDiagram-v2
    state "No device yet" as s0
    state "Read saved display settings" as s1
    state "Display setup dialog" as s2
    state "Choose the display mode" as s3
    state "Attempt 0x50" as s4
    state "Attempt 0x50 again" as s5
    state "Attempt 0x40" as s6
    state "Attempt 0x40 again" as s7
    state "Attempt 0x20" as s8
    state "Attempt 0x20 again" as s9
    state "Device created" as s10
    state "No device" as s11
    [*] --> s0
    s0 --> s11: create [!d3d_ready]
    s0 --> s1: create
    s1 --> s3: step [saved_ok]
    s1 --> s2: step
    s2 --> s1: step [dialog_ok]
    s2 --> s3: step
    s3 --> s11: step [windowed_cb && !cb_index_ok]
    s3 --> s4: step [caps_ok]
    s3 --> s8: step
    s4 --> s10: attempt [dev_ok]
    s4 --> s5: attempt [triple]
    s4 --> s6: attempt
    s5 --> s10: attempt [dev_ok]
    s5 --> s6: attempt
    s6 --> s10: attempt [dev_ok]
    s6 --> s7: attempt [triple]
    s6 --> s8: attempt
    s7 --> s10: attempt [dev_ok]
    s7 --> s8: attempt
    s8 --> s10: attempt [dev_ok]
    s8 --> s9: attempt [triple]
    s8 --> s11: attempt
    s9 --> s10: attempt [dev_ok]
    s9 --> s11: attempt
    s10 --> [*]
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No device yet |  | initial | The game window exists but Direct3D has no device. |  |
| Read saved display settings |  | normal | The adapter GUID and mode saved under the 'd8_vesa' registry key are looked up among the enumerated adapters. |  |
| Display setup dialog |  | normal | The player picks the graphics card and screen mode in a small Windows dialog because no usable saved settings exist. | [Display setup dialog procedure](d3-display-setup-dialog.md) |
| Choose the display mode |  | normal | Full screen picks the adapter mode closest to the saved width, height and format; a windowed start asks the callback for the mode index. |  |
| Attempt 0x50 |  | normal | First choice: hardware transform and lighting on a pure device, the fastest path on capable cards. |  |
| Attempt 0x50 again |  | normal | Same request repeated for triple buffering; Direct3D may have lowered the back buffer count in the present parameters after the first failure. |  |
| Attempt 0x40 |  | normal | Second choice: hardware vertex processing without the pure device restriction. |  |
| Attempt 0x40 again |  | normal | Repeat of the hardware vertex processing request for triple buffering. |  |
| Attempt 0x20 |  | normal | Last choice: software vertex processing, which works on cards without hardware transform and lighting. |  |
| Attempt 0x20 again |  | normal | Final repeat of the software vertex processing request. |  |
| Device created |  | final | The game can render. Device caps and the chosen mode are copied to globals, the light limit is raised to at least 8 and device resources are created. |  |
| No device |  | final | The game cannot start its 3D engine; the caller gets 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No device yet | create | `!d3d_ready` | No device | Direct3D 8 is missing or reported no adapter, so nothing can be created. | `ret = 0` |  | `0x0041a989` |
| 1 | No device yet | create |  | Read saved display settings | The windowed mode flag is set when a mode callback was passed, then the saved settings are read. |  | `d3_LoadSavedDisplayConfig` | `0x0041a9b8` |
| 2 | Read saved display settings | step | `saved_ok` | Choose the display mode | Saved settings are valid, so the player is not asked. |  |  | `0x0041a9c2` |
| 3 | Read saved display settings | step |  | Display setup dialog | No valid saved settings: the setup dialog is shown. |  | `d3_ShowDisplaySetupDialog` | `0x0041a9c7` |
| 4 | Display setup dialog | step | `dialog_ok` | Read saved display settings | The dialog wrote new settings; they are read back and the dialog is shown again if they still do not resolve. |  | `d3_LoadSavedDisplayConfig` | `0x0041a9db` |
| 5 | Display setup dialog | step |  | Choose the display mode | The dialog could not be shown or was refused. Adapter 0 with its first mode is used when no adapter was found. |  |  | `0x0041a9d1` |
| 6 | Choose the display mode | step | `windowed_cb && !cb_index_ok` | No device | The windowed mode callback returned a negative index or one past the adapter's mode list, so creation is given up with result 0. | `ret = 0` |  | `0x0041aa5f` |
| 7 | Choose the display mode | step | `caps_ok` | Attempt 0x50 | The card reports hardware lighting with at least 8 lights, so the fastest device type is tried first. Present parameters are filled: back buffers = triple + 1, swap effect 1, depth format from the mode. | `behavior = 0x50` |  | `0x0041abbe` |
| 8 | Choose the display mode | step |  | Attempt 0x20 | The card lacks the hardware lighting caps, so only software vertex processing is tried. | `behavior = 0x20` |  | `0x0041ac86` |
| 9 | Attempt 0x50 | attempt | `dev_ok` | Device created | The pure hardware device exists. | `ret = 1` | `d3_RestoreDeviceResources` | `0x0041abc8` |
| 10 | Attempt 0x50 | attempt | `triple` | Attempt 0x50 again | With triple buffering requested the same call is repeated once. |  |  | `0x0041abf0` |
| 11 | Attempt 0x50 | attempt |  | Attempt 0x40 | The pure device was refused; the back buffer count is reset and plain hardware vertex processing is tried. | `behavior = 0x40` |  | `0x0041ac24` |
| 12 | Attempt 0x50 again | attempt | `dev_ok` | Device created | The repeated pure device request succeeded. | `ret = 1` | `d3_RestoreDeviceResources` | `0x0041abfa` |
| 13 | Attempt 0x50 again | attempt |  | Attempt 0x40 | Still refused; fall back to plain hardware vertex processing. | `behavior = 0x40` |  | `0x0041ac24` |
| 14 | Attempt 0x40 | attempt | `dev_ok` | Device created | The hardware vertex processing device exists. | `ret = 1` | `d3_RestoreDeviceResources` | `0x0041ac2e` |
| 15 | Attempt 0x40 | attempt | `triple` | Attempt 0x40 again | Repeat once for triple buffering. |  |  | `0x0041ac56` |
| 16 | Attempt 0x40 | attempt |  | Attempt 0x20 | Hardware vertex processing was refused; software vertex processing is tried with the back buffer count reset. | `behavior = 0x20` |  | `0x0041ac86` |
| 17 | Attempt 0x40 again | attempt | `dev_ok` | Device created | The repeated hardware request succeeded. | `ret = 1` | `d3_RestoreDeviceResources` | `0x0041ac60` |
| 18 | Attempt 0x40 again | attempt |  | Attempt 0x20 | Fall back to software vertex processing. | `behavior = 0x20` |  | `0x0041ac86` |
| 19 | Attempt 0x20 | attempt | `dev_ok` | Device created | The software vertex processing device exists. | `ret = 1` | `d3_RestoreDeviceResources` | `0x0041ac90` |
| 20 | Attempt 0x20 | attempt | `triple` | Attempt 0x20 again | Repeat once for triple buffering. |  |  | `0x0041acb8` |
| 21 | Attempt 0x20 | attempt |  | No device | Every device type was refused. | `ret = 0` |  | `0x0041ac97` |
| 22 | Attempt 0x20 again | attempt | `dev_ok` | Device created | The graphics card accepted the last and least demanding request, so the game can draw. | `ret = 1` | `d3_RestoreDeviceResources` | `0x0041acc8` |
| 23 | Attempt 0x20 again | attempt |  | No device | Every device type was refused, also on the repeat. | `ret = 0` |  | `0x0041acc2` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | d3_CreateGraphicsDevice(hwnd, cb, windowed, triple) | At program start the game window exists and the 3D device is requested. |
| `step` | next phase | The same call continues with its next block; no outside stimulus is involved. |
| `attempt` | CreateDevice returns | Direct3D answered one CreateDevice request with a device or an error. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `d3d_ready` | input | bool | 1 |  | The Direct3D interface exists and at least one adapter was enumerated. |
| `saved_ok` | input | bool | 0 |  | d3_LoadSavedDisplayConfig found the saved adapter GUID and mode in the registry. |
| `dialog_ok` | input | bool | 1 |  | d3_ShowDisplaySetupDialog returned nonzero. |
| `windowed_cb` | input | bool | 0 |  | A mode index callback was passed (windowed start). |
| `cb_index_ok` | input | bool | 1 |  | The callback returned an index that is not negative and below the adapter's mode count (+0x500). |
| `caps_ok` | input | bool | 1 |  | Adapter record field +0x4cc is at least 8 and field +0x4c8 has both mask 0x8 and mask 0x10 set (0x0041ab75-0x0041ab91). |
| `triple` | input | bool | 0 |  | triple_buffer argument. |
| `dev_ok` | input | bool | 1 |  | The current CreateDevice attempt produced a device. |
| `behavior` | output | int | 0 | 32 = 0x20 software vertex processing, 64 = 0x40 hardware vertex processing, 80 = 0x50 hardware vertex processing, pure device | Behavior flags of the last attempt. |
| `ret` | output | bool | 0 |  | Return value: a device exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_CreateGraphicsDevice` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0041a970` | [`d3_CreateGraphicsDevice.c`](../../../../src/Develop/Units/d3/d3_CreateGraphicsDevice.c) |
| `d3_LoadSavedDisplayConfig` | C source | RELOC | GOLDTL `0x0041b290` | [`d3_LoadSavedDisplayConfig.c`](../../../../src/Develop/Units/d3/d3_LoadSavedDisplayConfig.c) |
| `d3_ShowDisplaySetupDialog` | C source | RELOC | GOLDTL `0x0041ad80` | [`d3_ShowDisplaySetupDialog.c`](../../../../src/Develop/Units/d3/d3_ShowDisplaySetupDialog.c) |

## Sub-machines

- [Display setup dialog procedure](d3-display-setup-dialog.md): Dialog procedure of the display setup dialog. It fills the adapter list on WM_INITDIALOG, refills the mode list when the adapter selection changes and saves both selections to the registry on WM_CLOSE.

## Notes

- Read from GOLDTL 0x0041a970 (SIZE_MISMATCH in GOLDTL and GOLDDETL). CreateDevice is vtable slot 0x3c, device type 1 (HAL). The flag names (0x10 pure device, 0x40 hardware and 0x20 software vertex processing) are the Direct3D 8 D3DCREATE values.
- The return value is 'device pointer != 0', so the early exits return 1 if a device already existed. The windowed callback failure returns 0 directly.
- The mode distance is |format difference| + 4 * (|height difference| + |width difference|); an exact match stops the search.
- The retry calls pass the same arguments; nothing in this function changes the present parameters between the first call and its repeat.
- No GOLD address is recorded for this function.
