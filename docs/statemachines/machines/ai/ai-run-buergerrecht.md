# Run: Buergerrecht (buy citizenship)

Generated from [`data/ai/ai-run-buergerrecht.json`](../../data/ai/ai-run-buergerrecht.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x19: the character buys citizenship. It pays 16000 (0x3e80) to the town treasury in the town hall, its rank attribute 0x0d becomes 2 (citizen), bit 0x4000 of f_1c8 is cleared, and if the buyer is a computer dynasty (kind 5) every human player gets a notice dated a few days ahead.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-buergerrecht)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Buergerrecht (buy citizenship)](../../svg/ai/ai-run-buergerrecht.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Rejected" as s1
    state "Citizenship bought" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [!townhall || !treasury]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |
| Citizenship bought |  | normal | The fee is paid and the character is a citizen. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `!townhall \|\| !treasury` | Rejected | Without a town hall and treasury nobody can sell citizenship. | `ret = 0`<br>returns `0` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` | `ai_RunBuergerrecht.c:63` |
| 1 | any state | run |  | Citizenship bought | The character becomes a citizen. Rival dynasties' new citizens are announced to the players. | `ret = 0x19`<br>`notices = kind == 5 ? players : 0`<br>returns `0x19` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `cm_RequestTransferCurrencyNoKill` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `cm_RequestChangeBits` `gm_RandomMod` `gm_AddTime` `cm_SendCopyEntityData` | `ai_RunBuergerrecht.c:70` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunBuergerrecht() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `townhall` | input | bool | 1 |  | A building of type 0x0f (Rathaus) exists. |
| `treasury` | input | bool | 1 |  | The town hall holds the treasury object 0x115. |
| `kind` | input | int | 5 | 0..10 | Kind of the buyer. |
| `players` | input | int | 1 | 0..8 | Number of human players. |
| `notices` | output | int | 0 |  | Notices (message kind 0x69) sent to human players. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunBuergerrecht` | C source | RELOC | GOLDTL `0x00499ad0` | [`ai_RunBuergerrecht.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBuergerrecht.c) |

## Notes

- Addresses: GOLD 0x0049a090, GOLDDE 0x0049a0a0, GOLDTL 0x00499ad0 and GOLDDETL 0x00488510.
- f_1c8 bit 0x4000 marks that the town council offers citizenship. gm_AdvanceTitle.c:77 (GOLDTL 0x004f6d60, RELOC) sets it when the character has rank byte +0x0d equal to 1, its wealth (gm_CalcPersonWealth) exceeds gm_TitleWealthThresholds[2] and a town hall with object 0x110 exists; human players then get text 0x161d ("Civic Rights ... the opportunity to obtain civic rights"). PrepareBuergerrecht.c:25 lets method 0x19 run only with the bit set, and this routine clears it after the purchase.
