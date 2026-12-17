# Display mode filter per adapter

Generated from [`data/engine3d/d3-display-adapter-enumeration.json`](../../data/engine3d/d3-display-adapter-enumeration.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md)

At start the TL builds list every graphics adapter and its display modes through Direct3D 8. Each mode runs through a filter: duplicates, modes below the wanted size, modes the hardware device cannot use, and in windowed play modes that differ from the desktop format are dropped. For the rest a depth buffer format is chosen. An adapter that ends with no modes, or cannot render in a window when windowed play is wanted, is removed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-display-adapter-enumeration)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 10 | `mode list membership, mode[2] depth format` |

![Display mode filter per adapter](../../svg/engine3d/d3-display-adapter-enumeration.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Unfiltered" as s0
    state "Usable?" as s1
    state "Depth format" as s2
    state "Kept" as s3
    state "Dropped" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s4: mode [duplicate]
    any_state --> s1: mode
    s1 --> s4: [!big_enough || !type_ok || (windowed && !deskto…]
    s1 --> s3: [!checks]
    s1 --> s2
    s2 --> s3: [d47]
    s2 --> s3: [d4d]
    s2 --> s3: [d50_fmt]
    s2 --> s4: [d50_match]
    s2 --> s3
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Unfiltered |  | initial | The mode was reported by the driver and not judged yet. |  |
| Usable? |  | choice | Size, device support and the windowed rule are tested. |  |
| Depth format |  | choice | The best depth buffer the card offers with this mode is looked for. |  |
| Kept |  | normal | The mode stays in the list the player can choose from. |  |
| Dropped |  | normal | The mode is removed from the list. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | mode | `duplicate` | Dropped | The same resolution and format with another refresh rate is listed only once. |  |  | `d3_EnumerateDisplayAdapters.c:93` |
| 1 | any state | mode |  | Usable? | The graphics card reports another display mode, and the game checks whether it can use it. |  |  | `d3_EnumerateDisplayAdapters.c:100` |
| 2 | Usable? | automatic | `!big_enough \|\| !type_ok \|\| (windowed && !desktop_fmt)` | Dropped | Too small, not usable by the 3D hardware, or in windowed play not the desktop's colour format. |  |  | `d3_EnumerateDisplayAdapters.c:103` |
| 3 | Usable? | automatic | `!checks` | Kept | The adapter is flagged so that depth formats are not tested. The mode is kept without one. | `depth = 0` |  | `d3_EnumerateDisplayAdapters.c:108` |
| 4 | Usable? | automatic |  | Depth format | The depth formats are tried from best to worst. |  |  | `d3_EnumerateDisplayAdapters.c:109` |
| 5 | Depth format | automatic | `d47` | Kept | A 24 bit depth buffer without stencil is available. | `depth = 0x47` |  | `0x0041a677` |
| 6 | Depth format | automatic | `d4d` | Kept | A 24 bit depth buffer with 8 bit stencil is available. | `depth = 0x4d` |  | `0x0041a6e2` |
| 7 | Depth format | automatic | `d50_fmt` | Kept | A 16 bit depth buffer exists for this format. The native code keeps the mode without asking for the match check. | `depth = 0x50` |  | `0x0041a717` |
| 8 | Depth format | automatic | `d50_match` | Dropped | Native code as read: the format check failed and the match check succeeded, and the mode is removed. |  |  | `0x0041a75a` |
| 9 | Depth format | automatic |  | Kept | Native code as read: both checks failed and the mode is still kept with a 16 bit depth buffer. | `depth = 0x50` |  | `0x0041a75a` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `mode` | next display mode | One mode of one adapter enters the filter. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `duplicate` | input | bool | 0 |  | An earlier mode has the same width, height and format. |
| `big_enough` | input | bool | 1 |  | Width and height reach the minimum passed in. |
| `type_ok` | input | bool | 1 |  | CheckDeviceType for the hardware device succeeds with this format. |
| `windowed` | input | bool | 0 |  | Third argument: the game will run in a window. |
| `desktop_fmt` | input | bool | 1 |  | The mode has the format of the current desktop mode. |
| `checks` | input | bool | 1 |  | Caps bit 15 at adapter +0x450 is clear, so depth formats are tested. |
| `d47` | input | bool | 0 |  | Depth format 0x47 passes CheckDeviceFormat and CheckDepthStencilMatch. |
| `d4d` | input | bool | 0 |  | Depth format 0x4d passes both checks. |
| `d50_fmt` | input | bool | 1 |  | Depth format 0x50 passes CheckDeviceFormat. |
| `d50_match` | input | bool | 0 |  | Depth format 0x50 passes CheckDepthStencilMatch. |
| `depth` | output | int | 0 | 0 = none chosen, 71 = 0x47 D3DFMT_D24X8, 77 = 0x4d D3DFMT_D24S8, 80 = 0x50 D3DFMT_D16 | Depth format stored in the mode record. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_EnumerateDisplayAdapters` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0041a380` | [`d3_EnumerateDisplayAdapters.c`](../../../../src/Develop/Units/m_alloc/d3_EnumerateDisplayAdapters.c) |

## Findings

Native code differs from the recovered C source here.

- The 0x50 branch differs from the C text. C lines 121 to 131 remove the mode when the format check fails or the match check succeeds, and keep it otherwise. The native code keeps the mode when the format check succeeds (jge at 0x0041a717 to 0x0041a741), and otherwise removes it when the match check succeeds and keeps it when the match check fails. The last two outcomes look inverted against the intent, so this reading should be checked again before it is relied on.

## Notes

- Read from GoldTL 0x0041a380 (C status SIZE_MISMATCH). The 0x47 and 0x4d branches agree with the C text.
- Format names follow the Direct3D 8 enum: 0x47 D3DFMT_D24X8, 0x4d D3DFMT_D24S8, 0x50 D3DFMT_D16.
- After all modes of an adapter are filtered the list is sorted with d3_CompareDisplayModes.
- Adapter removal (0x0041a895): windowed play wanted and caps bit 0x80000 at +0x438 clear (D3DCAPS2_CANRENDERWINDOWED), or no modes left.
- The function creates the Direct3D 8 object on first use and returns the adapter count, 0 when creation fails.
- GOLDDETL 0x004180c0 has the same C status and was not read. Gold uses DirectDraw, see dd-select-device-dialog.
