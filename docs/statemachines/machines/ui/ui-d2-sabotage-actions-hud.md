# Sabotage actions menu loop

Generated from [`data/ui/ui-d2-sabotage-actions-hud.json`](../../data/ui/ui-d2-sabotage-actions-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu for the covert actions of a character. Each frame it registers four status texts and routes a click to the city map picker for sabotage, the person picker for a beating, the Talente (talents) dialog or the bribe payment picker.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-sabotage-actions-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Sabotage actions menu loop](../../svg/ui/ui-d2-sabotage-actions-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-sabotage
    s1 --> s1: click-verpruegeln
    s1 --> s1: click-nacht-und-nebel
    s1 --> s1: click-bestechung
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The covert action menu is not shown. |  |
| Menu loop |  | normal | The player sees four clickable action texts: Sabotage, Verpruegeln (beat up), Bei Nacht und Nebel (under cover of night) and Bestechung (bribery). Frame mask 0x67fff. The first main_RunFrameLoop call happens before any text is registered. |  |
| Closed |  | final | The action menu is gone, because the player left it or the frame loop was told to end. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | Old status texts are cleared so the four action texts can be registered. | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunSabotageActionsHud.c:49` |
| 1 | Menu loop | click-sabotage |  | Menu loop | The player is sent to the city map to pick a building to sabotage. The pick continues in the sabotage order dialog. Building request: a = 1, size = -1, kind = 6, c = 0xe07c43b4, d = 3, id = 0x727, prompt text 0x16ff. | `opened = 1` | `io_FormatTextBuffer` `d2_RunCityScrollMapDialog` | `d2_RunSabotageActionsHud.c:57` |
| 2 | Menu loop | click-verpruegeln |  | Menu loop | The player is asked to pick a person to have beaten up. The pick continues in the beat up dialog. Person request: size = 0x400, kind = 6, mask from gm_TargetPersonTypeMask and gm_TargetPersonFilter, id = 0x727, prompt text 0x1707. | `opened = 2` | `io_FormatTextBuffer` `d2_OpenTargetPicker` `d3_EndCameraAndUiMode` | `d2_RunSabotageActionsHud.c:112` |
| 3 | Menu loop | click-nacht-und-nebel |  | Menu loop | The talents dialog opens on page 2, which this menu uses for the night actions. | `opened = 3` | `d2_RunTalenteDialog` | `d2_RunSabotageActionsHud.c:126` |
| 4 | Menu loop | click-bestechung |  | Menu loop | The player is asked to pick who should receive a bribe. | `opened = 4` | `d2_OpenPaymentTargetPicker` | `d2_RunSabotageActionsHud.c:129` |
| 5 | Menu loop | loop-end |  | Closed | The menu ends and the caller continues. |  |  | `d2_RunSabotageActionsHud.c:133` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSabotageActionsHud(entity, mode) | The player opened the covert actions of a character. |
| `click-sabotage` | Click contact_SABOTAGE | The player clicks the Sabotage entry. |
| `click-verpruegeln` | Click contact_VERPRUEGELN | The player clicks the Verpruegeln (beat up) entry. |
| `click-nacht-und-nebel` | Click contact_BEI_NACHT_UND_NEBEL | The player clicks the Bei Nacht und Nebel entry. |
| `click-bestechung` | Click contact_BESTECHUNG | The player clicks the Bestechung (bribery) entry. |
| `loop-end` | main_RunFrameLoop returns 0 | The frame loop reports that the menu should end, for example after a right click or a scene change. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `opened` | output | int | 0 | 0 = none, 1 = d2_RunCityScrollMapDialog with callback d2_RunSabotageDialog, 2 = d2_OpenTargetPicker with callback d2_RunBeatupDialog, 3 = d2_RunTalenteDialog(entity, mode, 2), 4 = d2_OpenPaymentTargetPicker | Last picker or dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSabotageActionsHud` | C source | RELOC | GOLDTL `0x0059f6c0` | [`d2_RunSabotageActionsHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunSabotageActionsHud.c) |

## Notes

- The status text names were read from the GOLDTL strings at 0x6aa714, 0x6aa700, 0x6aa6e4 and 0x6aa6d0.
- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL.
