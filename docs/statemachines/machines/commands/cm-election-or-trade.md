# Object 0x12c slot commands (command 0x53)

Generated from [`data/commands/cm-election-or-trade.json`](../../data/commands/cm-election-or-trade.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x53 works on a building's object of prototype 0x12c, which has three id slots and a year. Code 'cler' empties the slots when more than one year has passed. Code 'buy ' empties the one slot that holds a given id.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-election-or-trade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 9 |  |

![Object 0x12c slot commands (command 0x53)](../../svg/commands/cm-election-or-trade.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "'cler'∶ three slots set to -1" as s1
    state "'buy '∶ matching slot set to -1" as s2
    state "Other code∶ nothing changed, status 1" as s3
    state "Rejected, returns 1, status 2" as s4
    [*] --> s0
    s0 --> s1: exec [code == 0 && found && years ＞ 1]
    s0 --> s4: exec [code == 0]
    s0 --> s2: exec [code == 1 && buyer_ok && found && slot_match]
    s0 --> s4: exec [code == 1]
    s0 --> s3: exec
    s1 --> s0: return
    s2 --> s0: return
    s3 --> s0: return
    s4 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No command 0x53 is being handled. |  |
| 'cler': three slots set to -1 |  | normal | All three entries of the object are emptied and its year is reset. What the entries stand for is unknown. The year is set to gm_CurrentYear - 1. |  |
| 'buy ': matching slot set to -1 |  | normal | The entry that held the given id is emptied, as if it had been bought out. The game meaning is unknown. |  |
| Other code: nothing changed, status 1 |  | normal | An unknown code is accepted without effect. |  |
| Rejected, returns 1, status 2 |  | normal | The preconditions do not hold. Nothing changes. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec | `code == 0 && found && years > 1` | 'cler': three slots set to -1 | A clear is requested and more than one game year has passed since the last one. | `ret = 0` |  | `command.c:7189` |
| 1 | Idle | exec | `code == 0` | Rejected, returns 1, status 2 | A clear is requested too early, or the object is missing. | `ret = 1` |  | `command.c:7195` |
| 2 | Idle | exec | `code == 1 && buyer_ok && found && slot_match` | 'buy ': matching slot set to -1 | A buy is requested for an id that is listed. | `ret = 0` |  | `command.c:7221` |
| 3 | Idle | exec | `code == 1` | Rejected, returns 1, status 2 | A buy is requested but the buyer, the object or the entry is missing. | `ret = 1` |  | `command.c:7219` |
| 4 | Idle | exec |  | Other code: nothing changed, status 1 | The code is neither clear nor buy. | `ret = 0` |  | `command.c:7224` |
| 5 | 'cler': three slots set to -1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `command.c:7227` |
| 6 | 'buy ': matching slot set to -1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `command.c:7227` |
| 7 | Other code: nothing changed, status 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `command.c:7227` |
| 8 | Rejected, returns 1, status 2 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `command.c:7195` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | handler called | The command reaches the front of the execute queue and its handler is called. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `code` | input | int | 0 | 0 = 'cler' 0x636c6572, 1 = 'buy ' 0x62757920, 2 = other | Action code at +0x10. |
| `found` | input | bool | 1 |  | Building at +0x18 and its object 0x12c exist. |
| `buyer_ok` | input | bool | 1 |  | 'buy ' only: entity at +0x14 exists. |
| `years` | input | int | 2 | 0..50 | gm_CurrentYear minus the object's year at +0x28. |
| `slot_match` | input | bool | 1 |  | 'buy ' only: one of the three slots equals the id at +0x1c. |
| `ret` | output | int | 0 |  | Handler return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExElectionOrTrade` | C source | EXACT | SERVER `0x1000fc10` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ChkElectionOrTrade` | C source | EXACT | SERVER `0x1000d060` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- The group check cm_ChkElectionOrTrade (command.c:2823) rejects 'cler' when years <= 1, rejects 'buy ' when no slot matches, and rejects every other code. It reads the object's year at a different offset expression than the handler (command.c:2833 against command.c:7188); both are quoted as written.
- The check queries prototype 300 and the handler 0x12c, the same number.
- The names 'election' and 'trade' are inherited. What object 0x12c represents in the game was not traced, so states are labelled by their effect.
- Client handler: cm_ClientExElectionOrTrade in cm_election_trade_commands.c (GOLDTL 0x004ccf10), not read for this slice.
