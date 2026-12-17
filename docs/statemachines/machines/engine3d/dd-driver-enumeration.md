# DirectDraw driver enumeration limit (Gold)

Generated from [`data/engine3d/dd-driver-enumeration.json`](../../data/engine3d/dd-driver-enumeration.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md) / [Display device selection dialog (Gold)](dd-select-device-dialog.md)

Gold only: the callback that DirectDraw calls once per display driver. It copies description, name and GUID into the table dd_Drivers and counts the entries. The table holds 8 drivers, so the callback asks DirectDraw to stop after the eighth.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/dd-driver-enumeration)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 2 | `dd_DriverCount` |

![DirectDraw driver enumeration limit (Gold)](../../svg/engine3d/dd-driver-enumeration.svg)

```mermaid
stateDiagram-v2
    state "Collecting" as s0
    state "Table full" as s1
    [*] --> s0
    s0 --> s1: driver [count == 7]
    s0 --> s0: driver
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Collecting |  | initial | The table has room. More drivers are accepted. |  |
| Table full |  | normal | Eight drivers are stored. The enumeration is stopped. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Collecting | driver | `count == 7` | Table full | The eighth driver is stored and the callback returns 0, which ends the enumeration. | `count++`<br>`cont = 0` | `strcpy` `memcpy` | `0x0041c063` |
| 1 | Collecting | driver |  | Collecting | The driver is stored. A null GUID (the primary display) is kept as a null pointer with 16 zero bytes. | `count++`<br>`cont = 1` | `strcpy` `memcpy` | `0x0041c063` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `driver` | dd_EnumDriversCallback(guid, description, name) | DirectDraw reports one driver. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | internal | int | 0 | 0..8 | dd_DriverCount: drivers stored so far. |
| `cont` | output | bool | 1 |  | Return value: 1 asks DirectDraw for the next driver. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `dd_EnumDriversCallback` | native disassembly | SIZE_MISMATCH | GOLD `0x0041bf80` | [`dd_RestoreAllSurfacesIfActive.c`](../../../../src/Develop/Units/d3/dd_RestoreAllSurfacesIfActive.c) |

## Notes

- Read from Europa1400Gold.exe 0x0041bf80 (C status SIZE_MISMATCH). The increment and the return value count != 8 at 0x0041c063 agree with the C text line 139.
- Each record is 0x214 bytes: GUID pointer, 16 GUID bytes, 256 bytes description, 256 bytes name.
- Where dd_DriverCount is reset before an enumeration was not looked up.
- dd_ExtractDeviceCaps in the same file (Gold 0x0041c080, SIZE_MISMATCH) copies capability bits into a device record. It is a pure mapping, was not read natively and is not modeled.
