# Mission dialog

Generated from [`data/ui/ui-d2-show-mission-dialog.json`](../../data/ui/ui-d2-show-mission-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Shows text 0x1b97 for the active mission entity and stays open until gm_ActiveMissionEntityId becomes -1. It has no buttons of its own.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-show-mission-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Mission dialog](../../svg/ui/ui-d2-show-mission-dialog.svg)

```mermaid
stateDiagram-v2
    state "Form special_mission open" as s0
    state "Form destroyed" as s1
    state "main_ExitToGameLoop(arg) called" as s2
    [*] --> s0
    s0 --> s2: mission-cleared [exitFlag]
    s0 --> s1: mission-cleared
    s1 --> [*]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Form special_mission open |  | initial | Loop flags are the argument or 0x80. |  |
| Form destroyed |  | final | The mission text has been taken off screen and play continues. |  |
| main_ExitToGameLoop(arg) called |  | final | The mission ended the session; the game leaves the current game loop. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Form special_mission open | mission-cleared | `exitFlag` | main_ExitToGameLoop(arg) called | The mission is over and the game was told to quit the running game loop, so the dialog hands control back to the menu level. | `mode = 2` | `d2_DestroyForm` `main_ExitToGameLoop` | `mis_ShowSlaveNoncooperative:21` |
| 1 | Form special_mission open | mission-cleared |  | Form destroyed | The mission is over and the briefing text disappears. | `mode = 1` | `d2_DestroyForm` | `mis_ShowSlaveNoncooperative:15` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `mission-cleared` | gm_ActiveMissionEntityId becomes -1 | The mission script clears the active mission entity. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `exitFlag` | input | bool | 0 |  | main_ExitGameLoopFlag at the moment the mission id turns -1. |
| `mode` | output | int | 0 |  | Local mode: 1 normal end, 2 leave to the game loop. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `mis_ShowSlaveNoncooperative` | C source | EXACT | GOLDTL `0x004b6210` | [`gm_mission.c`](../../../../src/Develop/DieGildeAddOn/ai/gm_mission.c) |
