# Graveyard sub command dispatch (command 0x60)

Generated from [`data/commands/cm-graveyard-command-dispatch.json`](../../data/commands/cm-graveyard-command-dispatch.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x60 carries a sub command number at +0x10 that selects one of seven graveyard operations. The client reports status 1 when the callee returns 0. The server stamps a fresh object id and a random seed into the packet before it dispatches.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-graveyard-command-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 9 | 24 |  |

Reviewed: a second reader compared every transition with the code.

![Graveyard sub command dispatch (command 0x60)](../../svg/commands/cm-graveyard-command-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "0 gv_BuryInGrave" as s1
    state "1 gv_RentGravePlot" as s2
    state "2 gv_ExtendProductionTime" as s3
    state "3 gv_SetGraveHolder" as s4
    state "4 gv_ActivateSection" as s5
    state "5 gv_UpdateGraveCondition" as s6
    state "6 gv_ValidateEntityAction" as s7
    state "Unknown sub command, returns -1" as s8
    [*] --> s0
    s0 --> s1: exec-client [sub == 0]
    s0 --> s1: exec-server [sub == 0]
    s1 --> s0: return
    s0 --> s2: exec-client [sub == 1]
    s0 --> s2: exec-server [sub == 1]
    s2 --> s0: return
    s0 --> s3: exec-client [sub == 2]
    s0 --> s3: exec-server [sub == 2]
    s3 --> s0: return
    s0 --> s4: exec-client [sub == 3]
    s0 --> s4: exec-server [sub == 3]
    s4 --> s0: return
    s0 --> s5: exec-client [sub == 4]
    s0 --> s5: exec-server [sub == 4]
    s5 --> s0: return
    s0 --> s6: exec-client [sub == 5]
    s0 --> s6: exec-server [sub == 5]
    s6 --> s0: return
    s0 --> s7: exec-client [sub == 6]
    s0 --> s7: exec-server [sub == 6]
    s7 --> s0: return
    s0 --> s8: exec-client [sub ＞ 6]
    s0 --> s8: exec-server [sub ＞ 6]
    s8 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No graveyard command is being handled. |  |
| 0 gv_BuryInGrave | `0` | normal | Client callee gv_BuryInGrave. Server callee AssignProductionSlot. |  |
| 1 gv_RentGravePlot | `1` | normal | Client callee gv_RentGravePlot. Server callee gv_HireProductionWorker. |  |
| 2 gv_ExtendProductionTime | `2` | normal | Client callee gv_ExtendProductionTime. Server callee gv_ExtendProductionTime. |  |
| 3 gv_SetGraveHolder | `3` | normal | Client callee gv_SetGraveHolder. Server callee gv_SetGraveHolder. |  |
| 4 gv_ActivateSection | `4` | normal | Client callee gv_ActivateSection. Server callee gv_ActivateSection. |  |
| 5 gv_UpdateGraveCondition | `5` | normal | Client callee gv_UpdateGraveCondition. Server callee gv_UpdateGraveCondition. |  |
| 6 gv_ValidateEntityAction | `6` | normal | Client callee gv_ValidateEntityAction. Server callee gv_ValidateEntityAction. |  |
| Unknown sub command, returns -1 |  | normal | The sub command number is not one of the seven known ones. The command fails. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec-client | `sub == 0` | 0 gv_BuryInGrave | Client: A dead character is buried in a grave. Meaning taken from the callee name. |  | `gv_BuryInGrave` | `cm_DispatchGraveyardCommand:19` |
| 1 | Idle | exec-server | `sub == 0` | 0 gv_BuryInGrave | Server: the same slot of the server's switch. A dead character is buried in a grave. The server's callee names differ for slots 0 and 1. |  | `AssignProductionSlot` | `cm_DispatchProduction:14` |
| 2 | 0 gv_BuryInGrave | return |  | Idle | The callee's result decides success: 0 means done, anything else means refused. | `status = r == 0 ? 1 : 2` |  | `cm_DispatchGraveyardCommand:43` |
| 3 | Idle | exec-client | `sub == 1` | 1 gv_RentGravePlot | Client: A grave plot is rented. Meaning taken from the callee name. |  | `gv_RentGravePlot` | `cm_DispatchGraveyardCommand:22` |
| 4 | Idle | exec-server | `sub == 1` | 1 gv_RentGravePlot | Server: the same slot of the server's switch. A grave plot is rented. The server's callee names differ for slots 0 and 1. |  | `gv_HireProductionWorker` | `cm_DispatchProduction:17` |
| 5 | 1 gv_RentGravePlot | return |  | Idle | The callee's result decides success: 0 means done, anything else means refused. | `status = r == 0 ? 1 : 2` |  | `cm_DispatchGraveyardCommand:43` |
| 6 | Idle | exec-client | `sub == 2` | 2 gv_ExtendProductionTime | Client: A rental or production period is extended. The exact object is not established. Meaning taken from the callee name. |  | `gv_ExtendProductionTime` | `cm_DispatchGraveyardCommand:25` |
| 7 | Idle | exec-server | `sub == 2` | 2 gv_ExtendProductionTime | Server: the same slot of the server's switch. A rental or production period is extended. The exact object is not established. The server's callee names differ for slots 0 and 1. |  | `gv_ExtendProductionTime` | `cm_DispatchProduction:20` |
| 8 | 2 gv_ExtendProductionTime | return |  | Idle | The callee's result decides success: 0 means done, anything else means refused. | `status = r == 0 ? 1 : 2` |  | `cm_DispatchGraveyardCommand:43` |
| 9 | Idle | exec-client | `sub == 3` | 3 gv_SetGraveHolder | Client: The holder of a grave is set. Meaning taken from the callee name. |  | `gv_SetGraveHolder` | `cm_DispatchGraveyardCommand:28` |
| 10 | Idle | exec-server | `sub == 3` | 3 gv_SetGraveHolder | Server: the same slot of the server's switch. The holder of a grave is set. The server's callee names differ for slots 0 and 1. |  | `gv_SetGraveHolder` | `cm_DispatchProduction:23` |
| 11 | 3 gv_SetGraveHolder | return |  | Idle | The callee's result decides success: 0 means done, anything else means refused. | `status = r == 0 ? 1 : 2` |  | `cm_DispatchGraveyardCommand:43` |
| 12 | Idle | exec-client | `sub == 4` | 4 gv_ActivateSection | Client: A section of the graveyard is opened for use. Meaning taken from the callee name. |  | `gv_ActivateSection` | `cm_DispatchGraveyardCommand:31` |
| 13 | Idle | exec-server | `sub == 4` | 4 gv_ActivateSection | Server: the same slot of the server's switch. A section of the graveyard is opened for use. The server's callee names differ for slots 0 and 1. |  | `gv_ActivateSection` | `cm_DispatchProduction:26` |
| 14 | 4 gv_ActivateSection | return |  | Idle | The callee's result decides success: 0 means done, anything else means refused. | `status = r == 0 ? 1 : 2` |  | `cm_DispatchGraveyardCommand:43` |
| 15 | Idle | exec-client | `sub == 5` | 5 gv_UpdateGraveCondition | Client: The condition of a grave is updated (upkeep or decay). Meaning taken from the callee name. |  | `gv_UpdateGraveCondition` | `cm_DispatchGraveyardCommand:34` |
| 16 | Idle | exec-server | `sub == 5` | 5 gv_UpdateGraveCondition | Server: the same slot of the server's switch. The condition of a grave is updated (upkeep or decay). The server's callee names differ for slots 0 and 1. |  | `gv_UpdateGraveCondition` | `cm_DispatchProduction:29` |
| 17 | 5 gv_UpdateGraveCondition | return |  | Idle | The callee's result decides success: 0 means done, anything else means refused. | `status = r == 0 ? 1 : 2` |  | `cm_DispatchGraveyardCommand:43` |
| 18 | Idle | exec-client | `sub == 6` | 6 gv_ValidateEntityAction | Client: An action on a graveyard entity is validated. Its purpose beyond the name is unknown. Meaning taken from the callee name. |  | `gv_ValidateEntityAction` | `cm_DispatchGraveyardCommand:37` |
| 19 | Idle | exec-server | `sub == 6` | 6 gv_ValidateEntityAction | Server: the same slot of the server's switch. An action on a graveyard entity is validated. Its purpose beyond the name is unknown. The server's callee names differ for slots 0 and 1. |  | `gv_ValidateEntityAction` | `cm_DispatchProduction:32` |
| 20 | 6 gv_ValidateEntityAction | return |  | Idle | The callee's result decides success: 0 means done, anything else means refused. | `status = r == 0 ? 1 : 2` |  | `cm_DispatchGraveyardCommand:43` |
| 21 | Idle | exec-client | `sub > 6` | Unknown sub command, returns -1 | The client does not know this sub command. | `status = 2` |  | `cm_DispatchGraveyardCommand:41` |
| 22 | Idle | exec-server | `sub > 6` | Unknown sub command, returns -1 | The server does not know this sub command. |  |  | `cm_DispatchProduction:36` |
| 23 | Unknown sub command, returns -1 | return |  | Idle | No callee runs. The handler returns -1 and the client status stays at the preset 2. |  |  | `cm_DispatchGraveyardCommand:41` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec-client` | client handler | A client's queue walker (cm_ExecCommand) runs the command after the server relayed it, or at once in single player. |
| `exec-server` | server handler | The server's queue walker (cm_ProcessCommandQueue) runs the command when a player sent it. |
| `return` | callee returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sub` | input | int | 0 | 0..255 | Dword at +0x10. |
| `r` | input | int | 0 |  | Return value of the callee. |
| `status` | output | int | 2 |  | Client status byte. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_DispatchGraveyardCommand` | C source | RELOC | GOLDTL `0x004cd990` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_DispatchProduction` | C source | EXACT | SERVER `0x10010260` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- The server names for sub commands 0 and 1 (AssignProductionSlot, gv_HireProductionWorker) and the function name cm_DispatchProduction are inherited labels for the same slots.
- Client: online it copies the id at +0x27 into gm_NextEntityId, offline it writes rand() to +0x2b (cm_DispatchGraveyardCommand:11-16). Server: writes gm_NextEntityId to +0x27 and rand() to +0x2b (cm_DispatchProduction:9-11).
- All four clients have cm_DispatchGraveyardCommand in slot 0x60 with the same code and the same seven callees (cm_DispatchGraveyardCommand:1): GOLD and GOLDDE 0x004cce10, GOLDTL 0x004cd990, GOLDDETL 0x004bb170.
- The graveyard callees themselves belong to another slice.
