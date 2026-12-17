# Display device selection dialog (Gold)

Generated from [`data/engine3d/dd-select-device-dialog.json`](../../data/engine3d/dd-select-device-dialog.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md)

Gold only: a Windows dialog in which the player picks the DirectDraw driver (combo 0x66) and the Direct3D device on it (combo 0x67). Changing the driver refills the device list. Closing the dialog stores both choices as GUID strings in the registry key dd_vesa. In a second mode the driver is fixed and only the device can be chosen.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/dd-select-device-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 4 | 8 | `dd_LastDriver, dialog lifetime` |

Reviewed: a second reader compared every transition with the code.

![Display device selection dialog (Gold)](../../svg/engine3d/dd-select-device-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not set up" as s0
    state "Choosing driver and device" as s1
    state "Choosing device only" as s2
    state "Closed" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s2: init [device_only]
    s0 --> s1: init
    s1 --> s1: driver-changed [sel != last]
    s1 --> s1: ok
    s2 --> s2: ok
    s1 --> s3: close [key_ok]
    s2 --> s3: close [key_ok]
    any_state --> s3: close
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not set up |  | initial | The dialog window exists but its lists are empty. |  |
| Choosing driver and device |  | normal | The player sees both lists. The device list shows the devices of the selected driver. |  |
| Choosing device only |  | normal | The driver list is greyed out, the title bar is removed and the mouse cursor is forced visible. Only the device can be chosen. |  |
| Closed |  | final | The dialog ended with result 0 and the mouse cursor is hidden again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not set up | init | `device_only` | Choosing device only | The devices of the existing Direct3D object are listed. The last device with mask 4 of its flag byte clear is preselected. |  | `GetDlgItem` `SetWindowTextA` `EnableWindow` `ShowCursor` `EnumDevices` `SendMessageA` `BringWindowToTop` | `dd_SelectDeviceDialogProc.c:181` |
| 1 | Not set up | init |  | Choosing driver and device | All enumerated drivers are listed as description (name), the first is selected, and a driver change for index 0 is sent to the dialog itself to fill the device list (the driver-changed transition). dd_LastDriver starts at -1 in the image and nothing resets it, so on a later opening whose previous choice was driver 0 that message returns at once and the device list stays empty until the player picks another driver. |  | `GetDlgItem` `SetWindowTextA` `SendMessageA` `BringWindowToTop` | `dd_SelectDeviceDialogProc.c:217` |
| 2 | Choosing driver and device | driver-changed | `sel != last` | Choosing driver and device | Another graphics card was picked. A temporary DirectDraw object is created for it, its Direct3D devices are enumerated into the device list, and the object is released. | `last = sel` | `DirectDrawCreate` `QueryInterface` `EnumDevices` `Release` `SendMessageA` | `dd_SelectDeviceDialogProc.c:109` |
| 3 | Choosing driver and device | ok |  | Choosing driver and device | OK only posts a close request to the dialog. |  | `PostMessageA` | `dd_SelectDeviceDialogProc.c:169` |
| 4 | Choosing device only | ok |  | Choosing device only | OK only posts a close request to the dialog. |  | `PostMessageA` | `dd_SelectDeviceDialogProc.c:169` |
| 5 | Choosing driver and device | close | `key_ok` | Closed | The driver GUID is stored as dd_Guid and the device GUID as d3d_Guid. A driver or device without a GUID is stored as all zeros. | `saved = 1` | `io_OpenRegistryKey` `d3_FormatGuid` `io_WriteRegistryString` `io_CloseRegistryKey` `ShowCursor` `EndDialog` | `dd_SelectDeviceDialogProc.c:239` |
| 6 | Choosing device only | close | `key_ok` | Closed | Only the device GUID is stored as d3d_Guid. The driver entry is left alone. | `saved = 1` | `io_OpenRegistryKey` `d3_FormatGuid` `io_WriteRegistryString` `io_CloseRegistryKey` `ShowCursor` `EndDialog` | `dd_SelectDeviceDialogProc.c:253` |
| 7 | any state | close |  | Closed | Key handle 0: the dialog closes without writing. io_OpenRegistryKey never returns 0 (failure is -1), so this path is not reached in practice. |  | `ShowCursor` `EndDialog` | `dd_SelectDeviceDialogProc.c:269` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | WM_INITDIALOG | Windows creates the dialog. |
| `driver-changed` | WM_COMMAND 0x66 | The driver combo reports a change, or the dialog sends this message to itself during setup. |
| `ok` | WM_COMMAND 1 (OK) | The player presses the default button. |
| `close` | WM_CLOSE | The dialog is asked to close, by the player or by its own OK handling. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `device_only` | input | bool | 0 |  | DialogArgument4 is nonzero: a DirectDraw object already exists and only the device is chosen. |
| `sel` | input | int | 0 | 0..7 | Selected index of the driver combo. |
| `last` | internal | int | -1 | -1..7 | dd_LastDriver: driver index whose devices are listed. |
| `key_ok` | input | bool | 1 |  | The key handle from io_OpenRegistryKey(dd_vesa, 2) is not 0. io_OpenRegistryKey returns -1 on failure, never 0, so this test always passes: on failure the writes go to handle -1 and fail. |
| `saved` | output | bool | 0 |  | The choices were written to the registry. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `dd_SelectDeviceDialogProc` | C source | RELOC | GOLD `0x0041c830` | [`dd_SelectDeviceDialogProc.c`](../../../../src/Develop/Units/d3/dd_SelectDeviceDialogProc.c) |

## Sub-machines

- [DirectDraw driver enumeration limit (Gold)](dd-driver-enumeration.md): Gold only: the callback that DirectDraw calls once per display driver. It copies description, name and GUID into the table dd_Drivers and counts the entries. The table holds 8 drivers, so the callback asks DirectDraw to stop after the eighth.

## Notes

- The device preselection picks the last listed device whose flag byte (+0x30d) has bit 0x04 clear (line 161). dd_EnumDevicesCallback sets that bit for devices taken from the software description and clears it for hardware devices (GOLD 0x0041c6a5 and 0x0041c58a); dd_ExtractDeviceCaps keeps it. So the dialog preselects the last hardware accelerated device.
- A driver change to the already listed driver returns at once (line 106).
- Error strings name the original file D:\develop\Units\dd_vesa\Dd_vesa.c, lines 889 to 947.
- The TL builds use Direct3D 8 and have no such dialog. See d3-display-adapter-enumeration.
- The driver list comes from dd-driver-enumeration.
