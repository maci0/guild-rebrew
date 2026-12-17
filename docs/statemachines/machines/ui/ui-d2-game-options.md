# Game options screen

Generated from [`data/ui/ui-d2-game-options.json`](../../data/ui/ui-d2-game-options.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Options page for game speed, mouse, scrolling, camera, tooltips, panel layout and help. Values are only written back when the accept button closed the page; a changed panel layout rebuilds the HUD panels.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-game-options)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Game options screen](../../svg/ui/ui-d2-game-options.svg)

```mermaid
stateDiagram-v2
    state "Options page open" as s0
    state "Accepted∶ store settings" as s1
    state "Page closed" as s2
    [*] --> s0
    s0 --> s2: rmb
    s0 --> s2: esc
    s0 --> s2: btn-cancel
    s0 --> s1: btn-accept
    s1 --> s2: [panelChanged && inHud]
    s1 --> s2
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Options page open |  | initial | The player sees sliders for game, mouse, scroll and camera speed and on/off switches for cursor text, building info, hints and panel help, plus the panel layout with five choices. The invert mouse and help events controls exist but are hidden. Loop flags are main_LoopFlags without bit 0x2000. |  |
| Accepted: store settings |  | choice | The page was closed with accept, so the chosen values become the active options. |  |
| Page closed |  | final | The options page is gone and the previous screen continues. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Options page open | rmb |  | Page closed | The player right clicks; all changes on the page are thrown away. |  | `d2_DestroyForm` | `d2_ShowGameOptions.c:165` |
| 1 | Options page open | esc |  | Page closed | The player presses Escape; all changes on the page are thrown away. |  | `d2_DestroyForm` | `d2_ShowGameOptions.c:165` |
| 2 | Options page open | btn-cancel |  | Page closed | The player cancels; all changes on the page are thrown away. |  | `d2_DestroyForm` | `d2_ShowGameOptions.c:174` |
| 3 | Options page open | btn-accept |  | Accepted: store settings | The player accepts the settings. Invert mouse is always stored as off. | `apply = 1` | `d2_GetControlValue` | `d2_ShowGameOptions.c:170` |
| 4 | Accepted: store settings | automatic | `panelChanged && inHud` | Page closed | The panel layout changed while in the town view, so the HUD panels are rebuilt with the new layout and the ground plan is marked for redraw before the options are saved to the ini file. | `saved = 1`<br>`hudRebuilt = 1` | `d2_SetFormVisibility` `d2_DestroyAllHudPanels` `d2_InitHudPanels` `d2_EnterMenuScreen` `io_SaveIniSettings` `gm_ApplyGameSettings` `d2_DestroyForm` | `d2_ShowGameOptions.c:191` |
| 5 | Accepted: store settings | automatic |  | Page closed | The options are written to the ini file and applied to the running game. | `saved = 1` | `io_SaveIniSettings` `gm_ApplyGameSettings` `d2_DestroyForm` | `d2_ShowGameOptions.c:201` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `rmb` | Right mouse button released | The player releases the right mouse button, the usual way to back out of a dialog. |
| `esc` | Escape key | io_LastKeyScancode == 1. |
| `btn-accept` | Accept button | The player presses the first button of the row. |
| `btn-cancel` | Cancel button | The player presses the second button of the row. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `panelChanged` | input | bool | 0 |  | The panel layout control (0 to 4) differs from io_OptPanelMode. |
| `inHud` | input | bool | 1 |  | gm_InWorldHud: the page was opened from the town view. |
| `apply` | internal | bool | 0 |  | Local flag set by the accept button. |
| `saved` | output | bool | 0 |  | io_SaveIniSettings and gm_ApplyGameSettings ran. |
| `hudRebuilt` | output | bool | 0 |  | HUD panels were destroyed and created again. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowGameOptions` | C source | RELOC | GOLDTL `0x005e3520` | [`d2_ShowGameOptions.c`](../../../../src/Develop/Units/d2.v1/d2_ShowGameOptions.c) |

## Notes

- Control ranges: game speed 0 to 0xa0, mouse speed 0 to 500, scroll and camera speed 0 to 100.
- When the panel layout changed outside the town view only the option value is stored; the form is hidden but no panels are rebuilt.
