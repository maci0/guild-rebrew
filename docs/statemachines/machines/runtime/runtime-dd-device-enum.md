# GOLD Direct3D device list callback

Generated from [`data/runtime/runtime-dd-device-enum.json`](../../data/runtime/runtime-dd-device-enum.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

GOLD edition only. dd_EnumDevicesCallback is called once per Direct3D device. It keeps a device when it can render at the wanted colour depth, is not a mono (ramp) device and has triangle capabilities, copies its GUID, description, name and capability block into the next free entry of dd_Devices, and stops the enumeration after eight entries.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-dd-device-enum)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 2 (Feature) | 2 | 8 | `dd_DeviceCount` |

Reviewed: a second reader compared every transition with the code.

![GOLD Direct3D device list callback](../../svg/runtime/runtime-dd-device-enum.svg)

```mermaid
stateDiagram-v2
    state "Collecting devices" as s0
    state "Table full" as s1
    [*] --> s0
    s0 --> s0: device [hardware && !depth_ok]
    s0 --> s0: device [hardware && mono]
    s0 --> s0: device [hardware && !tricaps]
    s0 --> s0: device [!hardware && !depth_ok]
    s0 --> s0: device [!hardware && mono]
    s0 --> s0: device [!hardware && !tricaps]
    s0 --> s1: device [count == 7]
    s0 --> s0: device
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Collecting devices | `dd_DeviceCount < 8` | initial | The device table has room. Each suitable device is added. |  |
| Table full | `dd_DeviceCount == 8` | final | Eight devices are stored. The callback has told Direct3D to stop. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Collecting devices | device | `hardware && !depth_ok` | Collecting devices | A hardware device that cannot render at the wanted colour depth is skipped. | `ret = 1` |  | `0x0041c486` |
| 1 | Collecting devices | device | `hardware && mono` | Collecting devices | A hardware device with the mono colour model is skipped. | `ret = 1` |  | `0x0041c497` |
| 2 | Collecting devices | device | `hardware && !tricaps` | Collecting devices | A hardware device without triangle capabilities is skipped. | `ret = 1` |  | `0x0041c4a6` |
| 3 | Collecting devices | device | `!hardware && !depth_ok` | Collecting devices | A software device that cannot render at the wanted colour depth is skipped. | `ret = 1` |  | `0x0041c59d` |
| 4 | Collecting devices | device | `!hardware && mono` | Collecting devices | The software ramp device (mono colour model) is skipped. | `ret = 1` |  | `0x0041c5ab` |
| 5 | Collecting devices | device | `!hardware && !tricaps` | Collecting devices | A software device without triangle capabilities is skipped. | `ret = 1` |  | `0x0041c5bd` |
| 6 | Collecting devices | device | `count == 7` | Table full | The eighth suitable device fills the table and the callback asks Direct3D to stop. | `count++`<br>`kept_software = !hardware`<br>`ret = 0` | `dd_GetBitDepthFlag` `dd_ExtractDeviceCaps` | `0x0041c6d7` |
| 7 | Collecting devices | device |  | Collecting devices | A suitable device is stored in the next 0x338 byte entry: GUID, description, name and 0xfc bytes of capabilities. The device selection dialog fills its list this way. | `count++`<br>`kept_software = !hardware`<br>`ret = 1` | `dd_GetBitDepthFlag` `dd_ExtractDeviceCaps` | `0x0041c6c9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `device` | dd_EnumDevicesCallback(guid, desc, name, hw, sw, depth) | Direct3D reports one device with its hardware and software descriptions. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hardware` | input | bool | 1 |  | The hardware description has a colour model (field +8 nonzero), so the device is hardware accelerated. |
| `depth_ok` | input | bool | 1 |  | The render bit depth mask at +0x9c of the chosen description contains the wanted depth. |
| `mono` | input | bool | 0 |  | The colour model at +8 of the chosen description is 1. |
| `tricaps` | input | bool | 1 |  | Flag 0x40 at +4 of the chosen description is set. |
| `count` | internal | int | 0 | 0..8 | dd_DeviceCount. |
| `kept_software` | output | bool | 0 |  | The last kept device was marked as software (mask 4 of byte +0x30d in its entry). |
| `ret` | output | int | 1 |  | Callback result: 1 continues the enumeration, 0 ends it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `dd_EnumDevicesCallback` | native disassembly | SIZE_MISMATCH | GOLD `0x0041c460` | [`dd_Dd_vesa.c`](../../../../src/Develop/Units/dd_vesa/dd_Dd_vesa.c) |

## Notes

- The function is STUB in the reconstruction, so the native GOLD code is the evidence: hardware branch rejections at 0x0041c486, 0x0041c494, 0x0041c4a2, software branch from 0x0041c592 with rejections at 0x0041c59d, 0x0041c5ab, 0x0041c5bd, the count increment at 0x0041c6c9 and the compare with 8 at 0x0041c6d7.
- The field meanings (colour model, render bit depth, triangle capability flag 0x40) follow the layout of the Direct3D device description structure and the C draft of the function. They were not confirmed through debug strings.
- The hardware branch copy steps (0x0041c4b4 to 0x0041c592) were read natively: the 16 GUID bytes go to entry+0, the description string to +0x10, the name string to +0x110 and 0xfc bytes of the hardware description to +0x210, then bit 0x04 of +0x30d is cleared (0x0041c58a). The software branch does the same with the software description and sets that bit (0x0041c6a5). Both branches meet at 0x0041c6a8, which stores the flag byte and calls dd_ExtractDeviceCaps before the shared count increment.
- The callers set dd_DeviceCount to 0 before each enumeration (dd_SelectDeviceDialogProc.c:112, dd_SelectDeviceDialogProc.c:190, d3_SelectBaseMorphSlot.c:191). The model covers one enumeration.
