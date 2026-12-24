# Schmiede interior menu loop

Generated from [`data/ui/ui-d2-schmiede-interior-hud.json`](../../data/ui/ui-d2-schmiede-interior-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu inside the Schmiede (smithy). With d2_SelectedEntityUiFlags bit 0x200 it registers production, transport, storage, Gelage (feast) and the two training objects, and routes clicks to their dialogs. Tutorial inputs 0x1b and 0x1c mark entry and exit.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-schmiede-interior-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Schmiede interior menu loop](../../svg/ui/ui-d2-schmiede-interior-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-transport [ui_flag_200]
    s1 --> s1: click-lager [ui_flag_200]
    s1 --> s1: click-produktion [ui_flag_200]
    s1 --> s1: click-gelage [ui_flag_200]
    s1 --> s1: click-strohpuppe [ui_flag_200 && has_strohpuppe]
    s1 --> s1: click-zielscheibe [ui_flag_200 && has_zielscheibe]
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Menu loop |  | normal | The player stands in the room and the clickable hot spots are offered. Each frame the entries are registered again, so they follow the current selection. Frame mask 0x67fff. d3_UpdateBuildingInteriorState runs every frame. |  |
| Closed |  | final | The player has left the smithy menu. The tutorial is told about it with code 0x1c. d2_DispatchTutorialInput(0x1c). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The smithy menu starts. The tutorial is told with code 0x1b that the player entered a smithy. | `opened = 0` | `d2_DispatchTutorialInput` `d2_ClearStatusTextSlots` | `d2_RunSchmiedeInteriorHud.c:38` |
| 1 | Menu loop | click-transport | `ui_flag_200` | Menu loop | Opens the transport panel to send goods by cart. | `opened = 1` | `d2_OpenTransportPanel` | `d2_RunSchmiedeInteriorHud.c:56` |
| 2 | Menu loop | click-lager | `ui_flag_200` | Menu loop | Opens the storage options of the workshop. | `opened = 2` | `d2_ShowLagerOptions` | `d2_RunSchmiedeInteriorHud.c:59` |
| 3 | Menu loop | click-produktion | `ui_flag_200` | Menu loop | Opens the metal production dialog to plan what the smithy makes. | `opened = 3` | `d2_RunMetalProduktionDialog` | `d2_RunSchmiedeInteriorHud.c:62` |
| 4 | Menu loop | click-gelage | `ui_flag_200` | Menu loop | Opens the Gelage (feast) dialog. | `opened = 4` | `d2_RunGelageDialog` | `d2_RunSchmiedeInteriorHud.c:65` |
| 5 | Menu loop | click-strohpuppe | `ui_flag_200 && has_strohpuppe` | Menu loop | Opens worker training. The straw dummy is only offered when the building has that object (type 0x35). | `opened = 5` | `d2_RunWorkerTrainingDialog` | `d2_RunSchmiedeInteriorHud.c:68` |
| 6 | Menu loop | click-zielscheibe | `ui_flag_200 && has_zielscheibe` | Menu loop | Opens worker training. The target is only offered when the building has that object (type 0x34). | `opened = 5` | `d2_RunWorkerTrainingDialog` | `d2_RunSchmiedeInteriorHud.c:68` |
| 7 | Menu loop | loop-end |  | Closed | The player leaves the smithy menu. |  | `d2_DispatchTutorialInput` | `d2_RunSchmiedeInteriorHud.c:72` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSchmiedeInteriorHud(e) | The player enters the interior view of a Schmiede (smithy). |
| `click-transport` | Click contact_TRANSPORT | The player clicks the transport hot spot. |
| `click-lager` | Click contact_LAGER | The player clicks the Lager (storage) hot spot. |
| `click-produktion` | Click contact_PRODUKTION_METALL | The player clicks the metal production hot spot. |
| `click-gelage` | Click contact_GELAGE | The player clicks the Gelage (feast) hot spot. |
| `click-strohpuppe` | Click ob_STROHPUPPE | The player clicks the Strohpuppe (straw dummy), a training object. |
| `click-zielscheibe` | Click ob_ZIELSCHEIBE | The player clicks the Zielscheibe (target), a training object. |
| `loop-end` | main_RunFrameLoop returns 0 | The shared frame loop returns 0, which ends the menu. What ends it is decided inside main_RunFrameLoop and is not visible in this function. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flag_200` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x200. |
| `has_strohpuppe` | input | bool | 0 |  | gm_QueryEntities(e+0x5d, 2, 6, 0, 0x35) is nonzero. |
| `has_zielscheibe` | input | bool | 0 |  | gm_QueryEntities(e+0x5d, 2, 6, 0, 0x34) is nonzero. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_OpenTransportPanel, 2 = d2_ShowLagerOptions, 3 = d2_RunMetalProduktionDialog, 4 = d2_RunGelageDialog, 5 = d2_RunWorkerTrainingDialog | Last sub dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSchmiedeInteriorHud` | C source | RELOC | GOLDTL `0x0059c800` | [`d2_RunSchmiedeInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunSchmiedeInteriorHud.c) |

## Notes

- The click dispatch itself does not test bit 0x200. Handles keep their last registered value when the bit clears, so the guards model the registered case.
