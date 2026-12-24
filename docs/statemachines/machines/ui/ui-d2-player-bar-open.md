# Player bar open

Generated from [`data/ui/ui-d2-player-bar-open.json`](../../data/ui/ui-d2-player-bar-open.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Opens the player bar, the side panel that lists the player's workers so they can be selected for an order. It only opens when no player bar exists, hides the info panel, empties the 32 worker slots and clears old selection marks.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-player-bar-open)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 3 | `d2_PlayerBarFormId` |

Reviewed: a second reader compared every transition with the code.

![Player bar open](../../svg/ui/ui-d2-player-bar-open.svg)

```mermaid
stateDiagram-v2
    state "No player bar" as s0
    state "Player bar shown" as s1
    [*] --> s0
    s0 --> s1: open [load_ok]
    s0 --> s0: open
    s1 --> s1: open
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No player bar | `-1` | initial | d2_PlayerBarFormId is -1. The side of the screen shows the normal info panel. |  |
| Player bar shown |  | normal | The bar with its two scroll buttons and the worker list is on screen. The filter argument decides which workers are listed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No player bar | open | `load_ok` | Player bar shown | The bar is loaded in the size for the screen resolution. The info panel is hidden, all 32 worker slots are emptied and selection marks of grouped entities are cleared. | `info_panel_hidden = info_panel_open` | `d2_LoadForm` `d2_GetWindowListItem` `d2_SetFormVisibility` `d2_AddWindowImage` | `d2_InitPlayerBar.c:52` |
| 1 | No player bar | open |  | No player bar | The form could not be loaded. The filter is stored and control fields are written through the invalid id before the test, but the info panel stays and no slot is touched. |  |  | `d2_InitPlayerBar.c:69` |
| 2 | Player bar shown | open |  | Player bar shown | The bar is already on screen, so the call does nothing. The filter is not changed. |  |  | `d2_InitPlayerBar.c:49` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_InitPlayerBar(filter) | A dialog that needs workers asks for the player bar. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `low_res` | input | bool | 0 |  | main_ResolutionIndex is 0 (800x600). Picks the smaller form. |
| `info_panel_open` | input | bool | 0 |  | d2_InfoPanelFormId is not -1: the info panel occupies the place of the bar. |
| `load_ok` | input | bool | 1 |  | d2_LoadForm returned an id other than -1. |
| `info_panel_hidden` | output | bool | 0 |  | The info panel was hidden to make room. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_InitPlayerBar` | C source | RELOC | GOLD `0x00525260` | [`d2_InitPlayerBar.c`](../../../../src/Develop/Units/d2.v1/d2_InitPlayerBar.c) |

## Notes

- d2_InitPlayerBar.c holds one body for all four clients: GOLD 0x00525260, GOLDDE 0x00525220, GOLDTL 0x0052a0c0 and GOLDDETL 0x005132d0. ui-d2-player-bar-form models it together with d2_RestoreHudAfterDialog.
- Closing the bar is done by d2_RestoreHudAfterDialog, which is not part of this file.
