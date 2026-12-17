# Graphics options screen

Generated from [`data/ui/ui-d2-graphics-options.json`](../../data/ui/ui-d2-graphics-options.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Options page for resolution, detail levels, shadows, fog distance and camera limits. Accept stores the values, saves the ini file and applies them; a changed resolution additionally schedules a display restart. GOLDTL has a third button that opens the advanced graphics dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-graphics-options)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 8 |  |

![Graphics options screen](../../svg/ui/ui-d2-graphics-options.svg)

```mermaid
stateDiagram-v2
    state "Graphics page open" as s0
    state "In d2_RunAdvancedGfxOptionsDialog (page hidden)" as s1
    state "Accepted∶ store settings" as s2
    state "Page closed" as s3
    [*] --> s0
    s0 --> s3: rmb
    s0 --> s3: esc
    s0 --> s3: btn-cancel
    s0 --> s1: btn-advanced
    s1 --> s0: returned
    s0 --> s2: btn-accept
    s2 --> s3: [resChanged]
    s2 --> s3
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Graphics page open |  | initial | The player sees step controls for resolution (hidden when the resolution is locked), scene detail, texture detail, terrain detail, floor mip mapping, level of detail, shadow quality and camera limits, and a fog slider from 50 to 100. Loop flags are main_LoopFlags without bit 0x2000. |  |
| In d2_RunAdvancedGfxOptionsDialog (page hidden) |  | normal | The player edits the advanced graphics settings in a separate dialog. |  |
| Accepted: store settings |  | choice | The page was closed with accept; the eight values are packed into the option words and saved. |  |
| Page closed |  | final | The graphics page is gone and the previous screen continues. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Graphics page open | rmb |  | Page closed | The player right clicks; changes on the page are discarded. |  | `d2_DestroyForm` | `0x005e2fcb` |
| 1 | Graphics page open | esc |  | Page closed | The player presses Escape; changes on the page are discarded. |  | `d2_DestroyForm` | `0x005e2fcb` |
| 2 | Graphics page open | btn-cancel |  | Page closed | The player cancels; changes on the page are discarded. |  | `d2_DestroyForm` | `0x005e2ff2` |
| 3 | Graphics page open | btn-advanced |  | In d2_RunAdvancedGfxOptionsDialog (page hidden) | The player opens the advanced graphics settings; this page is hidden meanwhile. |  | `d2_SetFormVisibility` `d2_RunAdvancedGfxOptionsDialog` | `0x005e3016` |
| 4 | In d2_RunAdvancedGfxOptionsDialog (page hidden) | returned |  | Graphics page open | The page is shown again. The terrain detail control is hidden afterwards, and the resolution control too when the resolution is locked. |  | `d2_SetFormVisibility` `d2_SetSlotVisibility` | `0x005e301e` |
| 5 | Graphics page open | btn-accept |  | Accepted: store settings | The player accepts the graphics settings. | `apply = 1` |  | `0x005e3000` |
| 6 | Accepted: store settings | automatic | `resChanged` | Page closed | The settings are saved and applied, and because the resolution changed the game is told to rebuild its display with the new resolution. | `saved = 1`<br>`restart = 1` | `d2_GetControlValue` `io_SaveIniSettings` `d3_ApplyGraphicsOptions` `io_LoadIniSettings` `d2_DestroyForm` | `0x005e3119` |
| 7 | Accepted: store settings | automatic |  | Page closed | The settings are saved to the ini file and applied to the renderer. | `saved = 1` | `d2_GetControlValue` `io_SaveIniSettings` `d3_ApplyGraphicsOptions` `d2_DestroyForm` | `0x005e30dc` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `rmb` | Right mouse button released | The player releases the right mouse button, the usual way to back out of a dialog. |
| `esc` | Escape key | io_LastKeyScancode == 1. |
| `btn-accept` | Accept button | The player presses the first button. |
| `btn-cancel` | Cancel button | The player presses the second button. |
| `btn-advanced` | Third button | The player presses the third button (text at 0x6ad2cc), which leads to the advanced graphics settings. |
| `returned` | Advanced dialog returns | The advanced graphics dialog has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `resChanged` | input | bool | 0 |  | The resolution control differs from main_ResolutionIndex. |
| `apply` | internal | bool | 0 |  | Local flag set by the accept button. |
| `saved` | output | bool | 0 |  | Settings were written and d3_ApplyGraphicsOptions ran. |
| `restart` | output | bool | 0 |  | The display reload flags (0x774954 and 0x77495c set to 1, 0x774958 cleared) were raised. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowGraphicsOptions` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005e2b60` | [`d2_ShowGraphicsOptions.c`](../../../../src/Develop/Units/d2.v1/d2_ShowGraphicsOptions.c) |

## Findings

Native code differs from the recovered C source here.

- The C body in the repository has no handler for the third button; the native GOLDTL code at 0x005e3011 to 0x005e303e does. GOLD (0x005d6120, 1454 bytes, status RELOC) creates only two buttons according to the C body.

## Notes

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- The fog option is stored as 100 minus the slider value.
