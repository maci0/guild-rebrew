# Schreibstube menu loop

Generated from [`data/ui/ui-d2-schreibstube-menu.json`](../../data/ui/ui-d2-schreibstube-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu in the Schreibstube (scriptorium). With d2_SelectedEntityUiFlags bit 0x200 it offers writing production, storage, transport, Personalbuch and Meisterbrief. d2_OpenContactEinkaufPanel runs every frame.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-schreibstube-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Schreibstube menu loop](../../svg/ui/ui-d2-schreibstube-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-personalbuch [ui_flag_200]
    s1 --> s1: click-lager [ui_flag_200]
    s1 --> s1: click-produktion [ui_flag_200]
    s1 --> s1: click-transport [ui_flag_200]
    s1 --> s1: click-meisterbrief [ui_flag_200]
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Menu loop |  | normal | The player stands in the room and the clickable hot spots are offered. Each frame the entries are registered again, so they follow the current selection. Frame mask 0x67fff. |  |
| Closed |  | final | The scriptorium menu is over. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The scriptorium menu starts with an empty hot spot list. | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunSchreibstubeMenu.c:33` |
| 1 | Menu loop | click-personalbuch | `ui_flag_200` | Menu loop | Opens the Personalbuch to manage the workers. | `opened = 1` | `d2_ShowPersonalbuch` | `d2_RunSchreibstubeMenu.c:45` |
| 2 | Menu loop | click-lager | `ui_flag_200` | Menu loop | Opens the storage options of the workshop. | `opened = 2` | `d2_ShowLagerOptions` | `d2_RunSchreibstubeMenu.c:48` |
| 3 | Menu loop | click-produktion | `ui_flag_200` | Menu loop | Opens the production dialog to plan what the scriptorium writes. | `opened = 3` | `d2_RunProduktionDialog` | `d2_RunSchreibstubeMenu.c:51` |
| 4 | Menu loop | click-transport | `ui_flag_200` | Menu loop | Opens the transport panel to send goods by cart. | `opened = 4` | `d2_OpenTransportPanel` | `d2_RunSchreibstubeMenu.c:54` |
| 5 | Menu loop | click-meisterbrief | `ui_flag_200` | Menu loop | Opens the Meisterbrief dialog. | `opened = 5` | `d2_OpenMeisterbriefDialog` | `d2_RunSchreibstubeMenu.c:57` |
| 6 | Menu loop | loop-end |  | Closed | The player leaves the scriptorium menu. |  |  | `d2_RunSchreibstubeMenu.c:34` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSchreibstubeMenu(e) | The player enters the Schreibstube (scriptorium) menu. |
| `click-personalbuch` | Click ob_PERSONALBUCH | The player clicks the Personalbuch (staff book). |
| `click-lager` | Click contact_LAGER | The player clicks the Lager (storage) hot spot. |
| `click-produktion` | Click contact_PRODUKTION_SCHREIBEN | The player clicks the writing production hot spot. |
| `click-transport` | Click contact_TRANSPORT | The player clicks the transport hot spot. |
| `click-meisterbrief` | Click ob_MEISTERBRIEF | The player clicks the Meisterbrief (master craftsman certificate). |
| `loop-end` | main_RunFrameLoop returns 0 | The shared frame loop returns 0, which ends the menu. What ends it is decided inside main_RunFrameLoop and is not visible in this function. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flag_200` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x200. Gates both registration and click dispatch. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_ShowPersonalbuch, 2 = d2_ShowLagerOptions, 3 = d2_RunProduktionDialog, 4 = d2_OpenTransportPanel, 5 = d2_OpenMeisterbriefDialog | Last sub dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSchreibstubeMenu` | C source | RELOC | GOLDTL `0x005acb30` | [`d2_RunSchreibstubeMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunSchreibstubeMenu.c) |
