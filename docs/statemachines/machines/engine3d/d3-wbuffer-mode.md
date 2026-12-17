# W-buffer depth mode switch

Generated from [`data/engine3d/d3-wbuffer-mode.json`](../../data/engine3d/d3-wbuffer-mode.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md)

Remembers whether render state 7 (depth buffering) is set to W-buffer (2) or plain Z-buffer (1). The setter only talks to the device when one exists, the rasteriser reports W-buffer support and the requested value differs from the remembered one. In TL the setter is d3_SetFogEnabled (a misleading name; it writes render state 7) and the flag is d3_WBufferEnabled; in Gold it is d3_SetZEnable with the flag byte at 0x0063342d.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-wbuffer-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `d3_WBufferEnabled (TL), *(unsigned char*) 0x0063342d (Gold)` |

Reviewed: a second reader compared every transition with the code.

![W-buffer depth mode switch](../../svg/engine3d/d3-wbuffer-mode.svg)

```mermaid
stateDiagram-v2
    state "0 Z-buffer" as s0
    state "1 W-buffer" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: set [device_ok && on]
    s1 --> s0: set [device_ok && !on]
    any_state --> any_state: set
    s1 --> s0: device-reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Z-buffer | `0` | initial | Depth is tested with the normal Z-buffer, or the flag was cleared with a new device. |  |
| 1 W-buffer | `1` | normal | Depth is tested with the W-buffer, which keeps precision far from the camera. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Z-buffer | set | `device_ok && on` | 1 W-buffer | W-buffering is switched on at the device and remembered. | `wbuffer = 1` | `IDirect3DDevice::SetRenderState(7, 2)` | `d3_viewport_fog.c:97` |
| 1 | 1 W-buffer | set | `device_ok && !on` | 0 Z-buffer | W-buffering is switched off at the device and the plain Z-buffer is used. | `wbuffer = 0` | `IDirect3DDevice::SetRenderState(7, 1)` | `d3_viewport_fog.c:98` |
| 2 | any state | set |  | same state | Without a capable device, or when the request equals the remembered mode, nothing is sent and the flag stays. |  |  | `d3_viewport_fog.c:95` |
| 3 | 1 W-buffer | device-reset |  | 0 Z-buffer | Gold: creating or releasing the render device clears the remembered mode, so the next request reaches the new device. | `wbuffer = 0` |  | `d3_SetZEnable.c:67` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | d3_SetFogEnabled(on) / d3_SetZEnable(on) | d3_Init asks for W-buffer, the journal book turns it off while open and back on when closed, and the debug camera hotkey toggles it. |
| `device-reset` | d3d_CreateRenderDevice / d3d_ReleaseRenderDevice | Gold: the device is created or released. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `on` | input | bool | 0 |  | Requested mode: 1 W-buffer, 0 Z-buffer. |
| `device_ok` | input | bool | 0 |  | A Direct3D device exists and its raster caps report W-buffer support (TL: d3_Direct3DDevice8 and d3d_CapsRasterCaps bit 0x40000; Gold: d3d_Device, the object at 0x00633420 and bit 0x10 of the caps byte 0x00fe798d). |
| `wbuffer` | output | bool | 0 |  | Remembered mode. Read by the scene pass, the shadow patch builder and the sky renderer to restore the depth mode, and saved by the journal book. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SetFogEnabled` | C source | RELOC | GOLDTL `0x00436f70` | [`d3_viewport_fog.c`](../../../../src/Develop/Units/d3/d3_viewport_fog.c) |
| `d3_SetZEnable` | C source | RELOC | GOLD `0x00437060` | [`d3_SetZEnable.c`](../../../../src/Develop/Units/d3/d3_SetZEnable.c) |
| `d3d_ReleaseRenderDevice` | C source | RELOC | GOLD `0x004370e0` | [`d3_SetZEnable.c`](../../../../src/Develop/Units/d3/d3_SetZEnable.c) |
| `d3d_CreateRenderDevice` | native disassembly | SIZE_MISMATCH | GOLD `0x00436160` | [`d3d_CreateRenderDevice.c`](../../../../src/Develop/Units/d3/d3d_CreateRenderDevice.c) |

## Notes

- Gold d3_SetZEnable also stores the render state value at 0x00fe79a0 (d3_SetZEnable.c:13) and logs a device error at line 0x2bb of d3d.c when the call fails.
- Gold d3d_CreateRenderDevice clears 0x0063342d at its start (d3d_CreateRenderDevice.c:21; SIZE_MISMATCH body, the store was checked in native at 0x00436174).
- TL d2_OpenJournalBook (d2_OpenJournalBook.c:113) and Gold d2_OpenBook (d2_OpenBook.c:77) save the flag in book byte +0x272, switch W-buffering off while the book is open and turn it on again on close when it was on.
- The TL setter is named d3_SetFogEnabled in source, but it writes render state 7 (D3DRS_ZENABLE) and the flag it compares is d3_WBufferEnabled.
