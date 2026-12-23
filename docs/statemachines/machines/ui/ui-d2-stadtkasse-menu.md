# Stadtkasse menu loop

Generated from [`data/ui/ui-d2-stadtkasse-menu.json`](../../data/ui/ui-d2-stadtkasse-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu at the Stadtkasse (town treasury). It registers ob_STADTKASSE only while the local player holds a public office (byte +0x166 of his entity slot nonzero) and opens the Gildenkasse dialog on a click.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-stadtkasse-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Stadtkasse menu loop](../../svg/ui/ui-d2-stadtkasse-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-stadtkasse [slot_166]
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen; the game runs normally. |  |
| Menu loop |  | normal | The chest is offered as a hotspot only to a player who holds a public office (slot byte +0x166). Frame mask 0x67fff. |  |
| Closed |  | final | The player left the treasury spot. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The old status texts are cleared and the treasury hotspot loop starts. | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunStadtkasseMenu.c:21` |
| 1 | Menu loop | click-stadtkasse | `slot_166` | Menu loop | An entitled player opens the Gildenkasse (treasury) dialog of this building. | `opened = 1` | `RegisterStatusText` `d2_ShowGildenkasseDialog` | `d2_RunStadtkasseMenu.c:30` |
| 2 | Menu loop | loop-end |  | Closed | The player leaves the treasury spot. |  |  | `d2_RunStadtkasseMenu.c:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunStadtkasseMenu(building) | The player stands at the Stadtkasse (town treasury) chest. |
| `click-stadtkasse` | Click ob_STADTKASSE | The player clicks the Stadtkasse chest. |
| `loop-end` | main_RunFrameLoop returns 0 | The frame loop ends because the player left the spot or the scene changed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_166` | input | bool | 1 |  | The local player holds a public office: byte +0x166 of his entity slot (office held, 0 for none) is nonzero. Otherwise the handle is 0 and no click can match. |
| `opened` | output | bool | 0 |  | d2_ShowGildenkasseDialog was started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunStadtkasseMenu` | C source | RELOC | GOLDTL `0x005a9120` | [`d2_RunStadtkasseMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunStadtkasseMenu.c) |

## Notes

- Slot byte +0x166 is the public office held, 0 for none; +0x167 is the highest office so far, +0x168 the office applied for and +0x169 the guild office (0x1E..0x21).
