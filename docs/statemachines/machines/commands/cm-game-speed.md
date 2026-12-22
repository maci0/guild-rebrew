# Game speed index

Generated from [`data/commands/cm-game-speed.json`](../../data/commands/cm-game-speed.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md) / [System message dispatch (command 0x20)](cm-ex-sysmessage.md)

The game speed is an index from 0 to 4 that selects the simulation tick interval. Clients never change it locally: they send system message 0x12 and every side applies the clamped index when the message executes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-game-speed)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 5 | 13 | `cm_GameSpeedIndex` |

Reviewed: a second reader compared every transition with the code.

![Game speed index](../../svg/commands/cm-game-speed.svg)

```mermaid
stateDiagram-v2
    state "Speed index 0" as s0
    state "Speed index 1" as s1
    state "Speed index 2" as s2
    state "Speed index 3" as s3
    state "Speed index 4" as s4
    state "any state" as any_state
    [*] --> s2
    s0 --> s1: increase
    any_state --> s0: set [min(target, 4) == 0]
    s1 --> s2: increase
    s1 --> s0: decrease
    any_state --> s1: set [min(target, 4) == 1]
    s2 --> s3: increase
    s2 --> s1: decrease
    any_state --> s2: set [min(target, 4) == 2]
    s3 --> s4: increase
    s3 --> s2: decrease
    any_state --> s3: set [min(target, 4) == 3]
    s4 --> s3: decrease
    any_state --> s4: set [min(target, 4) == 4]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Speed index 0 | `0` | normal | Slowest game speed, 1155 ms per simulation tick. |  |
| Speed index 1 | `1` | normal | Slow game speed, 937 ms per simulation tick. |  |
| Speed index 2 | `2` | initial | Normal game speed, the value at program start (770 ms per simulation tick). |  |
| Speed index 3 | `3` | normal | Fast game speed, 577 ms per simulation tick. |  |
| Speed index 4 | `4` | normal | Fastest game speed, 385 ms per simulation tick. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Speed index 0 | increase |  | Speed index 1 | The player presses 'faster'. The request goes to the server and every machine speeds up together. |  | `cm_RequestSysMessage` `d2_ShowStatusBanner` `gm_ApplyGameSettings` | `cm_RequestIncreaseGameSpeed.c:13` |
| 1 | any state | set | `min(target, 4) == 0` | Speed index 0 | A speed is requested directly (ls_StartNetworkGame resets it to 2 at network game start). Values above 4 count as 4. |  |  | `command.c:5615` |
| 2 | Speed index 1 | increase |  | Speed index 2 | The player presses 'faster'. The request goes to the server and every machine speeds up together. |  | `cm_RequestSysMessage` `d2_ShowStatusBanner` `gm_ApplyGameSettings` | `cm_RequestIncreaseGameSpeed.c:13` |
| 3 | Speed index 1 | decrease |  | Speed index 0 | The player presses 'slower'. Every machine slows down together. |  | `cm_RequestSysMessage` `d2_ShowStatusBanner` `gm_ApplyGameSettings` | `cm_SendDecreaseGameSpeed.c:13` |
| 4 | any state | set | `min(target, 4) == 1` | Speed index 1 | A speed is requested directly (ls_StartNetworkGame resets it to 2 at network game start). Values above 4 count as 4. |  |  | `command.c:5615` |
| 5 | Speed index 2 | increase |  | Speed index 3 | The player presses 'faster'. The request goes to the server and every machine speeds up together. |  | `cm_RequestSysMessage` `d2_ShowStatusBanner` `gm_ApplyGameSettings` | `cm_RequestIncreaseGameSpeed.c:13` |
| 6 | Speed index 2 | decrease |  | Speed index 1 | The player presses 'slower'. Every machine slows down together. |  | `cm_RequestSysMessage` `d2_ShowStatusBanner` `gm_ApplyGameSettings` | `cm_SendDecreaseGameSpeed.c:13` |
| 7 | any state | set | `min(target, 4) == 2` | Speed index 2 | A speed is requested directly (ls_StartNetworkGame resets it to 2 at network game start). Values above 4 count as 4. |  |  | `command.c:5615` |
| 8 | Speed index 3 | increase |  | Speed index 4 | The player presses 'faster'. The request goes to the server and every machine speeds up together. |  | `cm_RequestSysMessage` `d2_ShowStatusBanner` `gm_ApplyGameSettings` | `cm_RequestIncreaseGameSpeed.c:13` |
| 9 | Speed index 3 | decrease |  | Speed index 2 | The player presses 'slower'. Every machine slows down together. |  | `cm_RequestSysMessage` `d2_ShowStatusBanner` `gm_ApplyGameSettings` | `cm_SendDecreaseGameSpeed.c:13` |
| 10 | any state | set | `min(target, 4) == 3` | Speed index 3 | A speed is requested directly (ls_StartNetworkGame resets it to 2 at network game start). Values above 4 count as 4. |  |  | `command.c:5615` |
| 11 | Speed index 4 | decrease |  | Speed index 3 | The player presses 'slower'. Every machine slows down together. |  | `cm_RequestSysMessage` `d2_ShowStatusBanner` `gm_ApplyGameSettings` | `cm_SendDecreaseGameSpeed.c:13` |
| 12 | any state | set | `min(target, 4) == 4` | Speed index 4 | A speed is requested directly (ls_StartNetworkGame resets it to 2 at network game start). Values above 4 count as 4. |  |  | `command.c:5615` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `increase` | cm_RequestIncreaseGameSpeed() | The player asks for a faster game. |
| `decrease` | cm_SendDecreaseGameSpeed() | The player asks for a slower game. |
| `set` | cm_SetGameSpeedSetting(target) | A specific speed is requested. The only caller in the source is ls_StartNetworkGame, which requests index 2 when a network game starts. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target` | input | int | 2 | 0..255 | Index requested through cm_SetGameSpeedSetting. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExSysMessage` | C source | SIZE_MISMATCH | SERVER `0x1000efb0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_RequestIncreaseGameSpeed` | C source | RELOC | GOLDTL `0x004c4890` | [`cm_RequestIncreaseGameSpeed.c`](../../../../src/Develop/DieGildeAddOn/command/cm_RequestIncreaseGameSpeed.c) |
| `cm_SendDecreaseGameSpeed` | C source | RELOC | GOLDTL `0x004c48c0` | [`cm_SendDecreaseGameSpeed.c`](../../../../src/Develop/DieGildeAddOn/command/cm_SendDecreaseGameSpeed.c) |
| `cm_SetGameSpeedSetting` | C source | RELOC | GOLDTL `0x004c4860` | [`cm_client_request_packets.c`](../../../../src/Develop/DieGildeAddOn/command/cm_client_request_packets.c) |

## Notes

- Initial values: cm_GameSpeedIndex = 2 and cm_SimulationTickIntervalMs = 770 (command.c:1812-1814).
- The interval comes from cm_GameSpeedTickMs[index] = {1155, 937, 770, 577, 385} ms, read from the binaries (GOLDTL 0x664ea8, used at 0x004c98a7; SERVER 0x10025718) and equal to game_float_constants.c:31.
- cm_SetGameSpeedSetting clamps to 4 and sends nothing when the index is unchanged (cm_client_request_packets.c:80-86). The index only changes when message 0x12 executes (command.c:5614-5620 on the server, GOLDTL 0x004c989a on the client).
- The transitions show the request and its effect as one step.
