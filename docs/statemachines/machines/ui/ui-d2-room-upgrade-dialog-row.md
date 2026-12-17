# Room upgrade row state

Generated from [`data/ui/ui-d2-room-upgrade-dialog-row.json`](../../data/ui/ui-d2-room-upgrade-dialog-row.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Room upgrade dialog](ui-d2-room-upgrade-dialog.md)

State of one room row in the room upgrade dialog. It is recomputed every frame: a running action 0x1f for the room type turns the row into a progress gauge, an installed room of that type marks it as installed. Both disable the button.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-room-upgrade-dialog-row)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 4 | `d2_Controls[row button].value_05c and the row label` |

Reviewed: a second reader compared every transition with the code.

![Room upgrade row state](../../svg/ui/ui-d2-room-upgrade-dialog-row.svg)

```mermaid
stateDiagram-v2
    state "Available" as s0
    state "In progress" as s1
    state "Installed" as s2
    [*] --> s0
    s0 --> s2: frame [installed]
    s0 --> s1: frame [action_running]
    s1 --> s2: frame [installed]
    s1 --> s1: frame [action_running]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Available |  | initial | The room can be ordered. The player sees its name and price. Button enabled, label shows name and price (text 0x17d3). |  |
| In progress |  | normal | The room is being built. The player sees a progress bar and cannot order it again. Label is the text at 0x14ab264. Control float +0x1f4 = elapsed minutes / duration minutes. |  |
| Installed |  | normal | The building has this room. The player sees that it is installed and cannot order it again. Label is the text at 0x14ab268. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Available | frame | `installed` | Installed | The room now exists in the building, so the row is marked as installed. | `enabled = 0` | `gm_QueryEntities` `d2_SetLabelText` | `0x005c3034` |
| 1 | Available | frame | `action_running` | In progress | A build order for this room is running, so the row turns into a progress display. | `enabled = 0` | `d2_SetLabelText` `gm_GetElapsedMinutes` | `0x005c2f6e` |
| 2 | In progress | frame | `installed` | Installed | Construction finished and the room now exists in the building. |  | `gm_QueryEntities` `d2_SetLabelText` | `0x005c3034` |
| 3 | In progress | frame | `action_running` | In progress | Construction continues and the progress bar grows. The gauge value is updated. |  | `gm_GetElapsedMinutes` | `0x005c2fd2` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | Loop pass | The dialog refreshes its rows once per frame from the game state. The refresh part of one dialog loop pass. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `action_running` | input | bool | 0 |  | An action record of type 0x1f for this building has word +0xb0 equal to the room type. |
| `installed` | input | bool | 0 |  | gm_QueryEntities(building+0x5d, 1, 0, room type) is nonzero. |
| `enabled` | output | bool | 1 |  | Control field +0x5c of the row button. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRoomUpgradeDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x005c2a40` | [`d2_RunRoomUpgradeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunRoomUpgradeDialog.c) |

## Notes

- Nothing in this function sets the button field +0x5c back to 1 or restores the price label, so a row cannot return to Available while the dialog is open.
- When the action record disappears before the room is found by the query, the row keeps the in progress label and its gauge is reset to 0 at 0x005c2f5c on the next pass with any running action.
- Each action record walks the rows from the first one and zeroes the gauge of every row it passes before its match (0x005c2f47 to 0x005c2f78). With two rooms under construction, the gauge of the room listed earlier is zeroed again whenever the record of the later listed room is visited after its own, so that progress bar can show 0 although its room is being built.
