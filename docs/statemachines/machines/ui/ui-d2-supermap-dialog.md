# Supermap debug view

Generated from [`data/ui/ui-d2-supermap-dialog.json`](../../data/ui/ui-d2-supermap-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Developer view that plots the terrain grid of a map as a grey image with coloured cell types and two white marker points. The game clock and character updates are frozen while it is open.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-supermap-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 2 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Supermap debug view](../../svg/ui/ui-d2-supermap-dialog.svg)

```mermaid
stateDiagram-v2
    state "View closed" as s0
    state "Map shown" as s1
    [*] --> s0
    s0 --> s1: open
    s1 --> s1: frame [has_map && !drawn]
    s1 --> s1: frame
    s1 --> s0: right-click
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View closed |  | initial | The game runs normally. |  |
| Map shown |  | normal | The form misc\ShowSupermap is centred on screen. tb_TimerPaused is 1 and ch_UpdateCharactersEnabled is 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View closed | open |  | Map shown | The form is loaded and the game clock and character updates are stopped. | `drawn = 0` | `d2_LoadForm` `d2_CenterForm` | `0x005b52a0` |
| 1 | Map shown | frame | `has_map && !drawn` | Map shown | First frame: every grid cell is plotted. Types 0, 10 and 13 are red tones (13 with blue), 11 and 12 green tones, others grey. The two points are plotted white. | `drawn = 1` | `d2_SetForm` `d2_Plot` | `0x005b530e` |
| 2 | Map shown | frame |  | Map shown | Later frames plot nothing, because the frame counter only advances inside the plot branch. |  | `d2_SetForm` | `0x005b5465` |
| 3 | Map shown | right-click |  | View closed | The form is destroyed and clock and character updates resume. |  | `d2_DestroyForm` | `0x005b5470` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_ShowSupermap(map, x0, y0, x1, y1) | Debug code opens the view for a map and two points. |
| `frame` | frame | One frame of the dialog loop. |
| `right-click` | right mouse button released | The player dismisses the view. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `drawn` | internal | bool | 0 |  | The local frame counter. The image is plotted only while it is 0. |
| `has_map` | input | bool | 1 |  | A map pointer was passed in. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowSupermap` | native disassembly | RELOC | GOLDTL `0x005b5290` | [`d2_ShowSupermap.c`](../../../../src/Develop/Units/d2.v1/d2_ShowSupermap.c) |

## Notes

- GOLDTL 0x005b5290 is NEAR_MATCHING. The loop flags 0x277c7, the modulo 8 test at 0x005b5302, the cell type compares and the counter increment at 0x005b5460 were read from the native code and agree with the C.
- The meaning of the cell types is not named in the code.
- d2_ShowSupermap (0x005b5290) is referenced only from inside itself (its own address passed to main_RunFrameLoop at 0x005b52c4 and 0x005b547c); no other call, jump or data reference exists in GoldTL, so the dialog is probably unused in the shipped game.
