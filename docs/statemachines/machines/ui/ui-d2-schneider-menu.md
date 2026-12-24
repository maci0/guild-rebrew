# Schneider menu loop

Generated from [`data/ui/ui-d2-schneider-menu.json`](../../data/ui/ui-d2-schneider-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu in the Schneider (tailor) workshop. Bit 0x200 of d2_SelectedEntityUiFlags enables production, raw material search and Plausch (chat), bit 0x400 enables storage, transport, Personalbuch and Meisterbrief. d2_OpenContactEinkaufPanel runs every frame.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-schneider-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Schneider menu loop](../../svg/ui/ui-d2-schneider-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-lager [ui_flag_400]
    s1 --> s1: click-produktion [ui_flag_200]
    s1 --> s1: click-transport [ui_flag_400]
    s1 --> s1: click-personalbuch [ui_flag_400]
    s1 --> s1: click-meisterbrief [ui_flag_400]
    s1 --> s1: click-rohstoffe [ui_flag_200]
    s1 --> s1: click-plausch [ui_flag_200]
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Menu loop |  | normal | The player stands in the room and the clickable hot spots are offered. Each frame the entries are registered again, so they follow the current selection. Frame mask 0x67fff. |  |
| Closed |  | final | The tailor menu is over and its hot spots are cleared. d2_ClearStatusTextSlots. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The tailor menu starts with an empty hot spot list. | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunSchneiderMenu.c:37` |
| 1 | Menu loop | click-lager | `ui_flag_400` | Menu loop | Opens the storage options of the workshop. | `opened = 1` | `d2_ShowLagerOptions` | `d2_RunSchneiderMenu.c:52` |
| 2 | Menu loop | click-produktion | `ui_flag_200` | Menu loop | Opens the production dialog to plan what the tailor makes. | `opened = 2` | `d2_RunProduktionDialog` | `d2_RunSchneiderMenu.c:55` |
| 3 | Menu loop | click-transport | `ui_flag_400` | Menu loop | Opens the transport panel to send goods by cart. | `opened = 3` | `d2_OpenTransportPanel` | `d2_RunSchneiderMenu.c:58` |
| 4 | Menu loop | click-personalbuch | `ui_flag_400` | Menu loop | Opens the Personalbuch to manage the workers. | `opened = 4` | `d2_ShowPersonalbuch` | `d2_RunSchneiderMenu.c:61` |
| 5 | Menu loop | click-meisterbrief | `ui_flag_400` | Menu loop | Opens the Meisterbrief dialog. | `opened = 5` | `d2_OpenMeisterbriefDialog` | `d2_RunSchneiderMenu.c:64` |
| 6 | Menu loop | click-rohstoffe | `ui_flag_200` | Menu loop | Opens the trade search for raw materials. | `opened = 6` | `d2_ShowHandelSearch` | `d2_RunSchneiderMenu.c:67` |
| 7 | Menu loop | click-plausch | `ui_flag_200` | Menu loop | Lets the player pick someone to chat with. | `opened = 7` | `d2_SelectPlauschTarget` | `d2_RunSchneiderMenu.c:70` |
| 8 | Menu loop | loop-end |  | Closed | The player leaves the tailor menu. |  | `d2_ClearStatusTextSlots` | `d2_RunSchneiderMenu.c:75` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSchneiderMenu(obj, arg) | The player enters the Schneider (tailor) workshop menu. |
| `click-lager` | Click contact_LAGER | The player clicks the Lager (storage) hot spot. |
| `click-produktion` | Click contact_PRODUKTION_SCHNEIDER | The player clicks the tailor production hot spot. |
| `click-transport` | Click contact_TRANSPORT | The player clicks the transport hot spot. |
| `click-personalbuch` | Click ob_PERSONALBUCH | The player clicks the Personalbuch (staff book). |
| `click-meisterbrief` | Click ob_MEISTERBRIEF | The player clicks the Meisterbrief (master craftsman certificate). |
| `click-rohstoffe` | Click contact_ROHSTOFFE_SUCHEN_SCHNEIDER | The player clicks the hot spot for searching raw materials. |
| `click-plausch` | Click contact_PLAUSCH | The player clicks the Plausch (chat) hot spot. |
| `loop-end` | main_RunFrameLoop returns 0 | The shared frame loop returns 0, which ends the menu. What ends it is decided inside main_RunFrameLoop and is not visible in this function. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flag_200` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x200. |
| `ui_flag_400` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x400. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_ShowLagerOptions, 2 = d2_RunProduktionDialog, 3 = d2_OpenTransportPanel, 4 = d2_ShowPersonalbuch, 5 = d2_OpenMeisterbriefDialog, 6 = d2_ShowHandelSearch, 7 = d2_SelectPlauschTarget | Last sub dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSchneiderMenu` | C source | RELOC | GOLDTL `0x005e51f0` | [`d2_RunSchneiderMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunSchneiderMenu.c) |

## Notes

- The local handle names in the C file (stats, family, title, diary, info, trade, build) do not match their strings. The strings were read from the GOLDTL listing at 0x005e51f0: contact_LAGER, contact_TRANSPORT, ob_PERSONALBUCH, ob_MEISTERBRIEF, contact_PRODUKTION_SCHNEIDER, contact_ROHSTOFFE_SUCHEN_SCHNEIDER, contact_PLAUSCH.
- The click dispatch does not test the flag bits. The guards model the case where the entry is currently registered.
