# Object 0x12c slot commands (command 0x53)

Generated from [`data/commands/cm-election-or-trade.json`](../../data/commands/cm-election-or-trade.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x53 keeps the evidence offer of a Dunkle Ecke (dark corner, building type 0x16): object 0x12c under the building's object 0x120 holds the ids of three offered pieces of evidence and a year. Code 'cler' (he_ClearDunkleEcke) empties the offer when more than one year has passed. Code 'buy ' (the player in d2_ShowDunkleEcke, the AI in ai_RequestBuyGood) removes one bought piece from the offer.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-election-or-trade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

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
| 'cler': three slots set to -1 |  | normal | The three offered pieces of evidence are withdrawn so the dark corner can offer new ones. The year is set to gm_CurrentYear - 1. |  |
| 'buy ': matching slot set to -1 |  | normal | The bought piece of evidence leaves the offer. The sender links it to the buyer (cm_RequestLinkEvidence) and pays the owner of the dark corner in the same batch. |  |
| Other code: nothing changed, status 1 |  | normal | An unknown code is accepted without effect. |  |
| Rejected, returns 1, status 2 |  | normal | The preconditions do not hold. Nothing changes. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec | `code == 0 && found && years > 1` | 'cler': three slots set to -1 | A clear is requested and more than one game year has passed since the last one. | `ret = 0` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` | `cm_ExElectionOrTrade:23` |
| 1 | Idle | exec | `code == 0` | Rejected, returns 1, status 2 | A clear is requested too early, or the object is missing. | `ret = 1` |  | `cm_ExElectionOrTrade:29` |
| 2 | Idle | exec | `code == 1 && buyer_ok && found && slot_match` | 'buy ': matching slot set to -1 | A buy is requested for an id that is listed. | `ret = 0` | `gm_LookupEntityRecordById` `gm_StartFilteredEntitySearch` `gm_QueryEntities` | `cm_ExElectionOrTrade:55` |
| 3 | Idle | exec | `code == 1` | Rejected, returns 1, status 2 | A buy is requested but the buyer, the object or the entry is missing. | `ret = 1` |  | `cm_ExElectionOrTrade:53` |
| 4 | Idle | exec |  | Other code: nothing changed, status 1 | The code is neither clear nor buy. | `ret = 0` |  | `cm_ExElectionOrTrade:58` |
| 5 | 'cler': three slots set to -1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExElectionOrTrade:61` |
| 6 | 'buy ': matching slot set to -1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExElectionOrTrade:61` |
| 7 | Other code: nothing changed, status 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExElectionOrTrade:61` |
| 8 | Rejected, returns 1, status 2 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExElectionOrTrade:29` |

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

- The group check cm_ChkElectionOrTrade (cm_ChkElectionOrTrade:1) rejects 'cler' when years <= 1, rejects 'buy ' when no slot matches, and rejects every other code. It reads the year as ushort pointer + 0x14 (cm_ChkElectionOrTrade:11) and the handler as byte offset 0x28 (cm_ExElectionOrTrade:22); both are the same field.
- The check queries prototype 300 and the handler 0x12c, the same number.
- The names 'election' and 'trade' are inherited and do not fit. Object 0x12c is the evidence offer of a Dunkle Ecke: he_ClearDunkleEcke (GOLDTL 0x005475c0, RELOC) walks the buildings of type 0x16, finds object 0x120 and its child 0x12c and sends 'cler' (log text clear dunkle ecke); d2_ShowDunkleEcke (0x005a2970, RELOC, log text buy dunkle ecke) and ai_RequestBuyGood (0x004ab3e0, RELOC) send 'buy ' together with cm_RequestLinkEvidence and the payment to the owner.
- Client handler cm_ClientExElectionOrTrade (cm_ClientExElectionOrTrade:1, GOLDTL 0x004ccf10, RELOC) has the same tests and writes, with two differences: it measures the year with the first word of gm_GameTime instead of gm_CurrentYear, and after a 'buy ' on the machine of the dark corner's owner it posts message 0x20bc (buyer, building, price) through he_NotifyPlotSlotPurchase.
