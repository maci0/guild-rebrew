# Office swap between two holders

Generated from [`data/offices/amt-office-swap.json`](../../data/offices/amt-office-swap.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

A third character makes two office holders of the same group and level exchange their seats. The request costs the initiator 6 of his action points. For the local player the caller waits for the command result.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-swap)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 2 (Feature) | 6 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Office swap between two holders](../../svg/offices/amt-office-swap.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Client pre-check" as s1
    state "Swap command sent" as s2
    state "Execution check" as s3
    state "Seats exchanged" as s4
    state "Refused" as s5
    [*] --> s0
    s0 --> s1: request
    s1 --> s5: [!args_ok || !both_hold_office]
    s1 --> s5: [!same_group_level]
    s1 --> s2: [initiator_is_local_player]
    s1 --> s2
    s2 --> s3: execute
    s3 --> s5: [points ＜ 6]
    s3 --> s5: [!holders_alive]
    s3 --> s4
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No swap is requested. |  |
| Client pre-check |  | choice | The two holders must sit in the same office group at the same level. |  |
| Swap command sent |  | normal | Request: initiator id, the two slot ids and the cost 6. The local player waits here while the command queue is stepped. |  |
| Execution check |  | choice | The initiator must still afford the cost and both holders must still exist. |  |
| Seats exchanged |  | final | Each holder now holds the other's seat and the initiator paid 6 action points. |  |
| Refused |  | final | No seats change and no action points are spent. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | request |  | Client pre-check | The initiator asks for two holders to trade places. |  |  | `amt_SendSameOfficeCommand:9` |
| 1 | Client pre-check | automatic | `!args_ok \|\| !both_hold_office` | Refused | A character is missing or one of the two holds no office. | `ret = 0`<br>returns `0` |  | `amt_SendSameOfficeCommand:10` |
| 2 | Client pre-check | automatic | `!same_group_level` | Refused | Only seats of the same group and level may be exchanged. | `ret = 0`<br>returns `0` |  | `amt_SendSameOfficeCommand:18` |
| 3 | Client pre-check | automatic | `initiator_is_local_player` | Swap command sent | The command is sent and the player's dialog waits for its result. |  | `cm_SendSwapOfficeOccupants` `cm_GetCommandStatus` `cm_StepCommandQueue` | `amt_SendSameOfficeCommand:25` |
| 4 | Client pre-check | automatic |  | Swap command sent | For an AI initiator the command is sent and the caller reports success without waiting. | `ret = 1` | `cm_SendSwapOfficeOccupants` | `amt_SendSameOfficeCommand:25` |
| 5 | Swap command sent | execute |  | Execution check | The command runs on all machines. |  |  | `amt_SwapOfficeOccupants:11` |
| 6 | Execution check | automatic | `points < 6` | Refused | The initiator cannot pay the 6 action points. | `ret = initiator_is_local_player ? 0 : ret`<br>returns `0` |  | `amt_SwapOfficeOccupants:15` |
| 7 | Execution check | automatic | `!holders_alive` | Refused | A seat or its holder vanished since the request. | `ret = initiator_is_local_player ? 0 : ret`<br>returns `0` |  | `amt_SwapOfficeOccupants:25` |
| 8 | Execution check | automatic |  | Seats exchanged | The two holders exchange office bytes and slots. The first holder of type 6, if any, gets text 0x1dcc naming the initiator and the other holder. If neither holder is of type 6 and the initiator is not either, only the local player gets text 0x1dcd naming all three (class 0x5fe). An initiator of type 6 gets no text. | `ret = 1`<br>returns `1` | `amt_NotifyOfficeSwap` | `amt_SwapOfficeOccupants:46` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | amt_SendAndWaitOfficeCommand(initiator, a, b) | Called from d2_RunGegenspionageDialog for the player and for AI characters. |
| `execute` | amt_SwapOfficeOccupants(request) | The swap command executes through cm_ExSimCommand. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `args_ok` | input | bool | 1 |  | Initiator and both holders are given. |
| `both_hold_office` | input | bool | 1 |  | srv_GetEntityOfficeSlot finds an office slot for each of the two. |
| `same_group_level` | input | bool | 1 |  | The role templates of the two offices have the same group (+4) and level (+8). |
| `points` | input | int | 10 | 0..20 | Action points of the initiator, dword at +0x194. |
| `holders_alive` | input | bool | 1 |  | At execution both slots are found among slots 0 to 29 and their holders exist. |
| `initiator_is_local_player` | input | bool | 1 |  | Initiator type byte is 6. |
| `ret` | output | int | 0 |  | Result of amt_SendAndWaitOfficeCommand: 1 sent or succeeded, 0 refused. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_SendSameOfficeCommand` | C source | RELOC | GOLDTL `0x004e8760` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_SwapOfficeOccupants` | C source | RELOC | GOLDTL `0x004e8810` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_SendAndWaitOfficeCommand` | C source | RELOC | GOLDTL `0x005d75d0` | [`amt_SendAndWaitOfficeCommand.c`](../../../../src/Develop/DieGildeAddOn/game/amt_SendAndWaitOfficeCommand.c) |
| `amt_NotifyOfficeSwap` | C source | RELOC | GOLDTL `0x005b2900` | [`amt_NotifyOfficeSwap.c`](../../../../src/Develop/DieGildeAddOn/game/amt_NotifyOfficeSwap.c) |
| `amt_SwapOfficeHolders` | C source | EXACT | SERVER `0x1000b880` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `cm_ExSimCommand` | C source | RELOC | GOLDTL `0x004cd750` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- amt_SendAndWaitOfficeCommand returns cm_GetCommandStatus(handle) != 2 for the local player, so a command status of 2 means the swap was refused.
- The swap changes only +0x166 of both holders and the two slot holder ids. Status, applicant count and the highest office byte +0x167 are not touched.
- The server body amt_SwapOfficeHolders (amt_SwapOfficeHolders:1) does the same without the notification.
- The calling dialog d2_RunGegenspionageDialog (GOLDTL 0x005d7640) is the privilege "change seats": it loads the form privillegien\sessel_vertauschen (0x005d7778), so the source name is misleading (see ui-d2-gegenspionage-dialog).
