# Rathaus council room menu loop

Generated from [`data/ui/ui-d2-rathaus-council-menu.json`](../../data/ui/ui-d2-rathaus-council-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu in the Rathaus (town hall) council room. Each frame the tutorial permission bits decide which entries are registered: the three Gesetzbuch (law book) objects, contact_BEWERBEN (apply for office) and contact_BUERGERRECHT (citizenship). A click opens the matching dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-rathaus-council-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Rathaus council room menu loop](../../svg/ui/ui-d2-rathaus-council-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-steuern [tut_1000]
    s1 --> s1: click-strafrecht [tut_1000]
    s1 --> s1: click-verfassung [tut_1000]
    s1 --> s1: click-buergerrecht [slot_flag_4000 && slot_d_is_1 && tut_2000]
    s1 --> s1: click-bewerben [tut_8000]
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not on display. Nothing runs until the game calls the function. |  |
| Menu loop |  | normal | The room is on screen. The player can click its objects and contact points, each of which opens its own dialog. Frame mask 0x67fff. A handle is reset to 0 in every frame in which its condition fails. |  |
| Closed |  | final | The screen is gone and control returns to the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The player enters the council room of the Rathaus (town hall). | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunRathausCouncilMenu.c:40` |
| 1 | Menu loop | click-steuern | `tut_1000` | Menu loop | Opens the law book at the tax laws (page id 0x112). | `opened = 0x112` | `d2_RunGesetzbuchDialog` | `d2_RunRathausCouncilMenu.c:68` |
| 2 | Menu loop | click-strafrecht | `tut_1000` | Menu loop | Opens the law book at the criminal laws (page id 0x111). | `opened = 0x111` | `d2_RunGesetzbuchDialog` | `d2_RunRathausCouncilMenu.c:71` |
| 3 | Menu loop | click-verfassung | `tut_1000` | Menu loop | Opens the law book at the constitution (page id 0x113). | `opened = 0x113` | `d2_RunGesetzbuchDialog` | `d2_RunRathausCouncilMenu.c:74` |
| 4 | Menu loop | click-buergerrecht | `slot_flag_4000 && slot_d_is_1 && tut_2000` | Menu loop | Opens the dialog to buy citizenship. It is offered only to a player whose slot has flag 0x4000 and byte +0xd equal to 1. The game meaning of those two fields is not established here. | `opened = 1` | `d2_RunBuergerrechtDialog` | `d2_RunRathausCouncilMenu.c:77` |
| 5 | Menu loop | click-bewerben | `tut_8000` | Menu loop | Opens the dialog to apply for a town office. | `opened = 2` | `d2_ShowOfficeApplicationDialog` | `d2_RunRathausCouncilMenu.c:80` |
| 6 | Menu loop | loop-end |  | Closed | The player leaves the council room. |  |  | `d2_RunRathausCouncilMenu.c:83` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRathausCouncilMenu(building) | The game opens this screen for the player. The call blocks until the screen is closed. |
| `click-steuern` | Click ob_GESETZBUCH_STEUERN | The player clicks the law book on taxes (Gesetzbuch Steuern). |
| `click-strafrecht` | Click ob_GESETZBUCH_STRAFRECHT | The player clicks the law book on criminal law (Gesetzbuch Strafrecht). |
| `click-verfassung` | Click ob_GESETZBUCH_VERFASSUNG | The player clicks the law book on the constitution (Gesetzbuch Verfassung). |
| `click-buergerrecht` | Click contact_BUERGERRECHT | The player clicks Buergerrecht (citizenship). |
| `click-bewerben` | Click contact_BEWERBEN | The player clicks Bewerben (apply). |
| `loop-end` | main_RunFrameLoop returns 0 | The player leaves the room or the game closes the screen, so the frame loop ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tut_1000` | input | bool | 1 |  | d2_IsTutorialActionAllowed(0x1000) == 1. Enables the three law books. |
| `tut_8000` | input | bool | 1 |  | d2_IsTutorialActionAllowed(0x8000) == 1. Enables contact_BEWERBEN. |
| `tut_2000` | input | bool | 1 |  | d2_IsTutorialActionAllowed(0x2000) == 1. |
| `slot_flag_4000` | input | bool | 1 |  | Field +0x1c8 of the local player's slot has bit 0x4000. |
| `slot_d_is_1` | input | bool | 1 |  | Byte +0xd of the local player's slot equals 1. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_RunBuergerrechtDialog, 2 = d2_ShowOfficeApplicationDialog, 0x112 = d2_RunGesetzbuchDialog(0x112), 0x111 = d2_RunGesetzbuchDialog(0x111), 0x113 = d2_RunGesetzbuchDialog(0x113) | Last dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRathausCouncilMenu` | C source | RELOC | GOLDTL `0x005a9c50` | [`d2_RunRathausCouncilMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunRathausCouncilMenu.c) |

## Notes

- Status text names were read from the GOLDTL string pushes at 0x005a9c8d to 0x005a9d3e.
- d2_IsTutorialActionAllowed returns 1 whenever no tutorial is active, so outside the tutorial only the slot conditions of contact_BUERGERRECHT matter.
