# Run: Ablass kaufen (buy indulgence, confess)

Generated from [`data/ai/ai-run-ablass-kaufen.json`](../../data/ai/ai-run-ablass-kaufen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x26 at a church. With a money order the character buys an indulgence (Ablass): it pays, the church owner receives amount / log10(amount), and the character's recorded crimes (Straftaten) are cleared up to the bought weight. With order kind 0x0f and a priest present it confesses instead, which costs action points rather than money.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-ablass-kaufen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Ablass kaufen (buy indulgence, confess)](../../svg/ai/ai-run-ablass-kaufen.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Rejected" as s1
    state "Indulgence bought" as s2
    state "Confessed" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind != 4 || !church_ok]
    any_state --> s2: run [o2_kind == 0x12]
    any_state --> s3: run [o2_kind == 0x0f && priest]
    any_state --> s1: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |
| Indulgence bought |  | normal | Money moved from the character to the church owner, crimes cleared, and the owner was notified (he_NotifyAblassPurchase). |  |
| Confessed |  | normal | Crimes cleared for action points: the sinner loses the stated points, the church owner gains 1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind != 4 \|\| !church_ok` | Rejected | The character stays burdened with its crimes, because there is no church to go to. The first order does not name a church, or the church has no owner. | `ret = 0`<br>returns `0` |  | `ai_RunAblassKaufen:9` |
| 1 | any state | run | `o2_kind == 0x12` | Indulgence bought | The character pays for absolution: the amount is added to its wealth field and paid out, and the church owner receives amount / log10(amount). The saved drive effects of method 0x26 (am_Methods record, 0x1009b8c to 0x1009b9c) are set to its base effects times the bought weight. | `ret = 0x26`<br>returns `0x26` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `cm_RequestTransferCurrencyNoKill` `gs_ClearTargetStraftaten` `he_NotifyAblassPurchase` | `ai_RunAblassKaufen:21` |
| 2 | any state | run | `o2_kind == 0x0f && priest` | Confessed | The character confesses to the priest instead of paying. | `ret = 0x26`<br>returns `0x26` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `gs_ClearTargetStraftaten` `gm_ModifyHealth` `he_NotifyConfession` | `ai_RunAblassKaufen:50` |
| 3 | any state | run |  | Rejected | Unknown second order, or confession without a priest. | `ret = 0`<br>returns `0` |  | `ai_RunAblassKaufen:57` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunAblassKaufen() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 4 | 0..32 | Kind of the first order: must be 4, the church building. |
| `church_ok` | input | bool | 1 |  | The church exists and has an owner slot. |
| `o2_kind` | input | int | 18 | 0..32 | Kind of the second order: 0x12 pay money, 0x0f confess. |
| `priest` | input | bool | 1 |  | An object of type 0xf2 is present in the church (query result). |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunAblassKaufen` | C source | RELOC | GOLDTL `0x0049c590` | [`ai_RunAblassKaufen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunAblassKaufen.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Before the transfer the paid amount is added to field +0x1ac of the buyer's entity record (ai_RunAblassKaufen:25): cm_ExChangeAttribute (cm_ExChangeAttribute:1) adds every 4 byte packet value to the field (cm_ExChangeAttribute:67). +0x1ac is ENTITY_RECORD.wealth (ENTITY_RECORD_VIEW:64), the value gm_GetWealthRank (gm_GetWealthRank:1) ranks characters by; gm_InitCityOfficialsAndCitizens:19 and amt_InitOfficeHolders:160 seed it the same way.
- Addresses: GOLD 0x0049cb50, GOLDDE 0x0049cb60, GOLDTL 0x0049c590 and GOLDDETL 0x0048afd0.
