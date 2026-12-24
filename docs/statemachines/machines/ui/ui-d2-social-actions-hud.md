# Social actions HUD loop

Generated from [`data/ui/ui-d2-social-actions-hud.json`](../../data/ui/ui-d2-social-actions-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu for the social actions of a person. Each frame it registers contact_FESTGEBEN, contact_KAMPF and contact_ANSCHWAERZEN and routes a click to the Fest (feast) invitation, the Talente dialog in mode 3 or the Anschwaerzen (denounce) dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-social-actions-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Social actions HUD loop](../../svg/ui/ui-d2-social-actions-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-festgeben
    s1 --> s1: click-kampf
    s1 --> s1: click-anschwaerzen
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen; the game runs normally. |  |
| Menu loop |  | normal | The three social action hotspots are offered and the game waits for a click. Frame mask 0x67fff. The third RegisterStatusText arguments are 0x16, 0xc and 0xc. |  |
| Closed |  | final | The social actions are gone and control returns to the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The old status texts are cleared and the three hotspots appear. | `opened = 0`<br>`ui_mode_ended = 0` | `d2_ClearStatusTextSlots` | `d2_RunSocialActionsHud.c:18` |
| 1 | Menu loop | click-festgeben |  | Menu loop | The player invites this person to a feast; the invitation screen opens. | `opened = 1` | `d2_ShowFestInvitation` | `d2_RunSocialActionsHud.c:25` |
| 2 | Menu loop | click-kampf |  | Menu loop | The Talente (talents) dialog opens on its page 3 for this person, which this menu uses for the Kampf (fight) talents. The click itself starts no fight. | `opened = 2` | `d2_RunTalenteDialog` | `d2_RunSocialActionsHud.c:28` |
| 3 | Menu loop | click-anschwaerzen |  | Menu loop | The player denounces this person; the Anschwaerzen dialog opens and the camera and UI mode ends afterwards. | `opened = 3`<br>`ui_mode_ended = 1` | `d2_ShowAnschwaerzenDialog` `d3_EndCameraAndUiMode` | `d2_RunSocialActionsHud.c:31` |
| 4 | Menu loop | loop-end |  | Closed | The player leaves the social actions. |  |  | `d2_RunSocialActionsHud.c:19` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSocialActionsHud(entity, mode) | The player opens the social actions of a person. |
| `click-festgeben` | Click contact_FESTGEBEN | The player clicks the Fest geben (give a feast) hotspot. |
| `click-kampf` | Click contact_KAMPF | The player clicks the Kampf (fight) hotspot. |
| `click-anschwaerzen` | Click contact_ANSCHWAERZEN | The player clicks the Anschwaerzen (denounce) hotspot. |
| `loop-end` | main_RunFrameLoop returns 0 | The frame loop ends because the player left the spot or the scene changed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `opened` | output | int | 0 | 0 = none, 1 = d2_ShowFestInvitation, 2 = d2_RunTalenteDialog(entity, mode, 3), 3 = d2_ShowAnschwaerzenDialog | Last sub dialog started. |
| `ui_mode_ended` | output | bool | 0 |  | d3_EndCameraAndUiMode ran after the Anschwaerzen dialog. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSocialActionsHud` | C source | RELOC | GOLDTL `0x0059f9b0` | [`d2_RunSocialActionsHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunSocialActionsHud.c) |

## Notes

- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL.
