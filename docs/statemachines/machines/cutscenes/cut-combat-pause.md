# Battle pause switch

Generated from [`data/cutscenes/cut-combat-pause.json`](../../data/cutscenes/cut-combat-pause.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md) / [Battle screen loop](cut-combat-tactical-loop.md)

The space bar freezes and releases all fighters on the battle map.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-pause)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 2 | `cut_TacticalCombatPaused` |

Reviewed: a second reader compared every transition with the code.

![Battle pause switch](../../svg/cutscenes/cut-combat-pause.svg)

```mermaid
stateDiagram-v2
    state "Fight runs" as s0
    state "Fight stands still" as s1
    [*] --> s0
    s0 --> s1: space [network == 0]
    s1 --> s0: space [network == 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Fight runs | `0` | initial | Fighters move. Entry: `paused = 0`. |  |
| Fight stands still | `1` | normal | Fighters are frozen and a pause message is shown. Entry: `paused = 1`. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Fight runs | space | `network == 0` | Fight stands still | The player stops the fight. |  | `ch_SetAnimationPaused` `d2_ShowStatusBanner` | `cut_RunTacticalCombat.c:92` |
| 1 | Fight stands still | space | `network == 0` | Fight runs | The player lets the fight go on. |  | `ch_SetAnimationPaused` `d2_ShowStatusBanner` | `cut_RunTacticalCombat.c:92` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `space` | Space bar | The player presses the space bar (scan code 0x39). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `network` | input | bool | 0 |  | Network game. The key does nothing there, because the other players cannot be stopped. |
| `paused` | output | bool | 0 |  | Animations of all fighters on the battle map stand still. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunTacticalCombat` | C source | RELOC | GOLDTL `0x004d9f20` | [`cut_RunTacticalCombat.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunTacticalCombat.c) |
