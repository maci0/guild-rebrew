# Rhetoric actions menu loop

Generated from [`data/ui/ui-d2-rhetoric-actions-hud.json`](../../data/ui/ui-d2-rhetoric-actions-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu for the rhetoric actions of a character. Each frame it registers contact_DROHBRIEF, contact_PAMPHLET and contact_RHETORIK and routes a click to a target picker or the Talente (talents) dialog. Two debug keys work while gm_AllEntitiesControllable is set.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-rhetoric-actions-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Rhetoric actions menu loop](../../svg/ui/ui-d2-rhetoric-actions-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-drohbrief
    s1 --> s1: click-pamphlet
    s1 --> s1: click-rhetorik
    s1 --> s1: key-19 [cheat]
    s1 --> s1: key-20 [cheat]
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The rhetoric action menu is not shown. |  |
| Menu loop |  | normal | The player sees three clickable action texts: Drohbrief (threat letter), Pamphlet and Rhetorik, and can click one. Frame mask 0x67fff. Status texts use slot 0xc. |  |
| Closed |  | final | The action menu is gone, because the player left it or the frame loop was told to end. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | Old status texts are cleared so the three action texts can be registered. | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunRhetoricActionsHud.c:29` |
| 1 | Menu loop | click-drohbrief |  | Menu loop | The player wants to send a threat letter and is taken to the picker that the code names accuse picker. The camera and UI mode are ended afterwards. | `opened = 1` | `d2_OpenStraftatAccusePicker` `d3_EndCameraAndUiMode` | `d2_RunRhetoricActionsHud.c:43` |
| 2 | Menu loop | click-pamphlet |  | Menu loop | The player wants to publish a pamphlet and is taken to the picker that the code names duel target picker. | `opened = 2` | `d2_OpenDuelTargetPicker` | `d2_RunRhetoricActionsHud.c:47` |
| 3 | Menu loop | click-rhetorik |  | Menu loop | The talents dialog opens on page 4, which this menu uses for rhetoric. | `opened = 3` | `d2_RunTalenteDialog` | `d2_RunRhetoricActionsHud.c:50` |
| 4 | Menu loop | key-19 | `cheat` | Menu loop | With the debug switch that makes all entities controllable, the key opens the same picker as the Pamphlet entry. | `opened = 2` | `d2_OpenDuelTargetPicker` | `d2_RunRhetoricActionsHud.c:35` |
| 5 | Menu loop | key-20 | `cheat` | Menu loop | With the debug switch that makes all entities controllable, the key opens the same picker as the Drohbrief entry. | `opened = 1` | `d2_OpenStraftatAccusePicker` | `d2_RunRhetoricActionsHud.c:38` |
| 6 | Menu loop | loop-end |  | Closed | The menu ends and the caller continues. |  |  | `d2_RunRhetoricActionsHud.c:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRhetoricActionsHud(entity, mode) | The player opened the rhetoric actions of a character. |
| `click-drohbrief` | Click contact_DROHBRIEF | The player clicks the Drohbrief (threat letter) entry. |
| `click-pamphlet` | Click contact_PAMPHLET | The player clicks the Pamphlet entry. |
| `click-rhetorik` | Click contact_RHETORIK | The player clicks the Rhetorik entry to see the rhetoric talents. |
| `key-19` | Key scancode 0x19 | A debug shortcut key (scancode 0x19, the P key) is pressed. |
| `key-20` | Key scancode 0x20 | A debug shortcut key (scancode 0x20, the D key) is pressed. |
| `loop-end` | main_RunFrameLoop returns 0 | The frame loop reports that the menu should end, for example after a right click or a scene change. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cheat` | input | bool | 0 |  | gm_AllEntitiesControllable is nonzero. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_OpenStraftatAccusePicker, 2 = d2_OpenDuelTargetPicker, 3 = d2_RunTalenteDialog(entity, mode, 4) | Last sub dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRhetoricActionsHud` | C source | RELOC | GOLDTL `0x0059f8b0` | [`d2_RunRhetoricActionsHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunRhetoricActionsHud.c) |

## Notes

- The callee names come from the reconstruction: DROHBRIEF (threat letter) calls d2_OpenStraftatAccusePicker and PAMPHLET calls d2_OpenDuelTargetPicker. The pairing is as written in the matched code.
- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL.
