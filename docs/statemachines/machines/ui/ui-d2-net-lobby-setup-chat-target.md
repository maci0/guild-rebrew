# Lobby chat target selection

Generated from [`data/ui/ui-d2-net-lobby-setup-chat-target.json`](../../data/ui/ui-d2-net-lobby-setup-chat-target.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Network lobby setup screen](ui-d2-net-lobby-setup.md)

Selection of the player who receives private chat lines (d2_NetLobbySelectedPlayerId). Clicking a player row toggles its control. A set control selects that player, a cleared control selects nobody. All other row controls are cleared.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-net-lobby-setup-chat-target)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 3 | `d2_NetLobbySelectedPlayerId (0x779c40)` |

Reviewed: a second reader compared every transition with the code.

![Lobby chat target selection](../../svg/ui/ui-d2-net-lobby-setup-chat-target.svg)

```mermaid
stateDiagram-v2
    state "-1 Everyone" as s0
    state "Player selected" as s1
    [*] --> s0
    s0 --> s1: click-row
    s1 --> s0: click-row [row == selected_row]
    s1 --> s1: click-row
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 Everyone | `-1` | initial | Chat lines go to every player in the lobby. |  |
| Player selected |  | normal | Chat lines go only to the highlighted player. Holds lb_LobbyPlayerList[row + 1]. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -1 Everyone | click-row |  | Player selected | The player highlights another player; chat lines now go only to that player. | `selected_row = row`<br>`target_set = 1` |  | `0x00592eb0` |
| 1 | Player selected | click-row | `row == selected_row` | -1 Everyone | The player clicks the highlighted player again; chat lines go to everyone again. | `selected_row = -1`<br>`target_set = 0` |  | `0x00592eb8` |
| 2 | Player selected | click-row |  | Player selected | The player highlights a different player; that player becomes the only chat recipient. | `selected_row = row`<br>`target_set = 1` |  | `0x00592eb0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `click-row` | Click on a player row | The player clicks another player's entry in the lobby list. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `row` | input | int | 1 | 0..7 | Index of the clicked row in the table at 0x779cc0. The local player's own row (0x779ce0) is skipped by the search. |
| `selected_row` | internal | int | -1 |  | Row whose control field +0x38 is set, or -1. |
| `target_set` | output | bool | 0 |  | d2_NetLobbySelectedPlayerId is not -1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunNetLobbySetup` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005926f0` | [`d2_RunNetLobbySetup.c`](../../../../src/Develop/Units/d2.v1/d2_RunNetLobbySetup.c) |

## Notes

- The loop that clears the other rows runs from 0x00592ece to 0x00592ef7.
- The selection is reset to -1 on entry to d2_RunNetLobbySetup (0x0059273e). A list refresh after a scene change does not reset it in this function.
