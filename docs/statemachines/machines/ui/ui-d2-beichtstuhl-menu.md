# Beichtstuhl (confessional) hotspot menu

Generated from [`data/ui/ui-d2-beichtstuhl-menu.json`](../../data/ui/ui-d2-beichtstuhl-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Interior loop of the confessional. While UI flag 0x200 is clear it registers the contact_BEICHTE hotspot, and a click on it opens the confession dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-beichtstuhl-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Beichtstuhl (confessional) hotspot menu](../../svg/ui/ui-d2-beichtstuhl-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Hotspot loop" as s1
    state "Confession dialog" as s2
    state "Left" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: click-beichte [!ui_flag_200]
    s2 --> s1: dialog-closed
    s1 --> s3: frame [!frame_loop_alive]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Hotspot loop |  | normal | The player stands at the Beichtstuhl (confessional) and can click it to confess. |  |
| Confession dialog |  | normal | The confession dialog is on screen and the room loop waits for it. | [Beichte (confession) dialog](ui-d2-beichte-dialog.md) |
| Left |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Hotspot loop | The player enters the confessional view. The status texts are cleared. |  | `d2_ClearStatusTextSlots` | `d2_RunBeichtstuhlMenu.c:19` |
| 1 | Hotspot loop | click-beichte | `!ui_flag_200` | Confession dialog | The player clicks the confessional as a visitor. The confession dialog opens. |  | `d2_OpenBeichteDialog` | `d2_RunBeichtstuhlMenu.c:24` |
| 2 | Confession dialog | dialog-closed |  | Hotspot loop | The confession dialog closed. The room becomes clickable again. |  |  | `d2_RunBeichtstuhlMenu.c:25` |
| 3 | Hotspot loop | frame | `!frame_loop_alive` | Left | The frame loop ended, for example because the player left the room. The confessional view closes. |  |  | `d2_RunBeichtstuhlMenu.c:20` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunBeichtstuhlMenu(building) | Another part of the game calls this function, which starts the dialog or menu. |
| `click-beichte` | contact_BEICHTE clicked | The player clicks the 3D hotspot of that name inside the room. |
| `dialog-closed` | d2_OpenBeichteDialog returns | The nested dialog ended and control is back in this loop. |
| `frame` | Frame loop poll | One pass of the frame loop while the dialog or menu is on screen. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flag_200` | input | bool | 0 |  | d2_SelectedEntityUiFlags & 0x200. |
| `frame_loop_alive` | input | bool | 1 |  | main_RunFrameLoop(d2_RunBeichtstuhlMenu, 0x67fff) returns nonzero. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBeichtstuhlMenu` | C source | RELOC | GOLDTL `0x005ac250` | [`d2_RunBeichtstuhlMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunBeichtstuhlMenu.c) |

## Sub-machines

- [Beichte (confession) dialog](ui-d2-beichte-dialog.md): Modal confession dialog in the church. With open Straftaten (crimes) the player picks a penance amount and confirms, which costs action points, clears crimes and closes. Without crimes only a text is shown until right click.
