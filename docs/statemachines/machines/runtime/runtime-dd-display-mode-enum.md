# GOLD DirectDraw display mode probe

Generated from [`data/runtime/runtime-dd-display-mode-enum.json`](../../data/runtime/runtime-dd-display-mode-enum.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Game window and display device setup](runtime-display-setup.md) / [GOLD resolution fallback](runtime-gold-resolution-fallback.md)

GOLD edition only. dd_EnumerateDisplayModes clears three flags, makes sure a DirectDraw object exists, and lets DirectDraw call dd_EnumVideoModesCallback once per display mode. The callback sets a flag for each of the sizes 800x600, 1024x768 and 1152x864 that exists as an RGB mode with the requested colour depth.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-dd-display-mode-enum)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 4 (Micro) | 3 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![GOLD DirectDraw display mode probe](../../svg/runtime/runtime-dd-display-mode-enum.svg)

```mermaid
stateDiagram-v2
    state "Not probing" as s0
    state "DirectDraw object needed" as s1
    state "Receiving modes" as s2
    [*] --> s0
    s0 --> s1: enumerate
    s1 --> s2: [dd_present || driver_ok]
    s1 --> s0
    s2 --> s2: mode [rgb && depth_match && width == 800 && height ==…]
    s2 --> s2: mode [rgb && depth_match && width == 1024 && height =…]
    s2 --> s2: mode [rgb && depth_match && width == 1152 && height =…]
    s2 --> s2: mode
    s2 --> s0: end [created_here]
    s2 --> s0: end
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not probing |  | initial | The three flags hold the result of the last probe. |  |
| DirectDraw object needed |  | choice | The probe needs a DirectDraw object. When the game has none yet, dd_SelectDirectDrawDriver lists the display drivers and takes the only one, the one saved in the registry, or the one the player picks in a dialog. |  |
| Receiving modes |  | normal | DirectDraw calls back for each mode the display supports. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not probing | enumerate |  | DirectDraw object needed | A new probe forgets the old result first. | `has800 = 0`<br>`has1024 = 0`<br>`has1152 = 0`<br>`created_here = !dd_present`<br>`ret = 0` |  | `dd_Dd_vesa.c:228` |
| 1 | DirectDraw object needed | automatic | `dd_present \|\| driver_ok` | Receiving modes | A DirectDraw object is at hand and EnumDisplayModes is called with the wanted colour depth. |  | `dd_SelectDirectDrawDriver` | `dd_Dd_vesa.c:237` |
| 2 | DirectDraw object needed | automatic |  | Not probing | DirectDraw cannot be started. The probe reports failure and all three flags stay clear. | `created_here = 0` |  | `dd_Dd_vesa.c:250` |
| 3 | Receiving modes | mode | `rgb && depth_match && width == 800 && height == 600` | Receiving modes | The player's display can show the game in 800x600. | `has800 = 1` |  | `dd_EnumVideoModesCallback.c:7` |
| 4 | Receiving modes | mode | `rgb && depth_match && width == 1024 && height == 768` | Receiving modes | The display can do 1024x768. | `has1024 = 1` |  | `dd_EnumVideoModesCallback.c:10` |
| 5 | Receiving modes | mode | `rgb && depth_match && width == 1152 && height == 864` | Receiving modes | The display can do 1152x864. | `has1152 = 1` |  | `dd_EnumVideoModesCallback.c:13` |
| 6 | Receiving modes | mode |  | Receiving modes | Any other size, colour depth or palette mode is of no interest. The callback returns 1 so the listing continues. |  |  | `dd_EnumVideoModesCallback.c:17` |
| 7 | Receiving modes | end | `created_here` | Not probing | The object made only for this probe is released again. An error result of the listing is logged with source line 0x4b9 but does not change the return value. | `ret = 1`<br>`created_here = 0` | `d3d_LogResultError` | `dd_Dd_vesa.c:245` |
| 8 | Receiving modes | end |  | Not probing | The game's own DirectDraw object is kept. | `ret = 1` | `d3d_LogResultError` | `dd_Dd_vesa.c:248` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enumerate` | dd_EnumerateDisplayModes(mode, bpp, owner, option) | The GOLD start wants to know which resolutions it may offer. |
| `mode` | dd_EnumVideoModesCallback(desc, bpp) | DirectDraw reports one display mode. |
| `end` | EnumDisplayModes returns | DirectDraw has reported every mode. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `dd_present` | input | bool | 0 |  | dd_DD is already set when the function is entered. |
| `driver_ok` | input | bool | 1 |  | dd_SelectDirectDrawDriver manages to create the DirectDraw object. |
| `rgb` | input | bool | 1 |  | The reported mode has pixel format flag 0x40 (RGB). |
| `depth_match` | input | bool | 1 |  | The reported mode has the requested bits per pixel. The GOLD start asks for 16. |
| `width` | input | int | 800 |  | Width of the reported mode. |
| `height` | input | int | 600 |  | Height of the reported mode. |
| `created_here` | internal | bool | 0 |  | The function created the DirectDraw object itself and must release it. |
| `has800` | output | bool | 0 |  | dd_HasMode800x600 at 0x00631225. |
| `has1024` | output | bool | 0 |  | dd_HasMode1024x768 at 0x00631226. |
| `has1152` | output | bool | 0 |  | dd_HasMode1152x864 at 0x00631227. |
| `ret` | output | int | 0 |  | 1 when the enumeration ran. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `dd_EnumerateDisplayModes` | C source | RELOC | GOLD `0x0041d230` | [`dd_Dd_vesa.c`](../../../../src/Develop/Units/dd_vesa/dd_Dd_vesa.c) |
| `dd_EnumVideoModesCallback` | C source | EXACT | GOLD `0x0041d1c0` | [`dd_EnumVideoModesCallback.c`](../../../../src/Develop/Units/d3/dd_EnumVideoModesCallback.c) |

## Notes

- The callback reads width at +0xc, height at +8, pixel format flags at +0x4c and bit count at +0x54 of the surface description (dd_EnumVideoModesCallback.c:4 to dd_EnumVideoModesCallback.c:12).
- These functions exist only in the GOLD target. GOLDTL and GOLDDETL use Direct3D 8 (d3_EnumerateDisplayAdapters) and have no such flags.
- dd_SelectDirectDrawDriver (GOLD 0x0041cfb0, dd_ShowDeviceSelectionDialog.c:55) is summarized in the driver state and belongs to another slice.
- dd_Dd_vesa.c also holds dd_BuildGlyphIndexTable (GOLD 0x00418ce0, SIZE_MISMATCH), a fixed character to glyph index table without state.
