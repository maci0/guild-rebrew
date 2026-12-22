# Run: Objekt kaufen (buy an item for someone)

Generated from [`data/ai/ai-run-buy-object.json`](../../data/ai/ai-run-buy-object.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x0b, the generic prerequisite 'get me this item'. The second order says for whom (an inventory record, a building or a person), the first which goods type and how many. When the purchase was requested by the guild upgrade method (field d == 0x39) the price is paid from the buyer's home treasury and the routine answers as method 0x39.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-buy-object)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Objekt kaufen (buy an item for someone)](../../svg/ai/ai-run-buy-object.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Rejected" as s1
    state "Bought with guild money" as s2
    state "Bought at season price" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [!(o2_kind == 1 || o2_kind == 4 || o2_kind == 7)…]
    any_state --> s1: run [requester == 0x39 && !home_ok]
    any_state --> s2: run [requester == 0x39]
    any_state --> s3: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |
| Bought with guild money |  | normal | The season price is taken from the home treasury and the goods are delivered free to the recipient. |  |
| Bought at season price |  | normal | A normal purchase at the current price was sent. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `!(o2_kind == 1 \|\| o2_kind == 4 \|\| o2_kind == 7) \|\| !recipient_ok \|\| o1_kind != 2` | Rejected | No recipient or not a goods order. | `ret = 0`<br>returns `0` | `gm_FindRecordById` `gm_SearchTable67` `gm_LookupEntityRecordById` | `ai_RunBuyObject.c:58` |
| 1 | any state | run | `requester == 0x39 && !home_ok` | Rejected | The guild purchase has nobody to pay for it. | `ret = 0`<br>returns `0` | `gm_GetSeasonPrice` `gm_ResolveEntityById` | `ai_RunBuyObject.c:67` |
| 2 | any state | run | `requester == 0x39` | Bought with guild money | The purchase is part of a guild house upgrade. | `ret = 0x39`<br>returns `0x39` | `gm_GetSeasonPrice` `gm_ResolveEntityById` `cm_RequestMoveCredits` `cm_SendSellObjekt` | `ai_RunBuyObject.c:64` |
| 3 | any state | run |  | Bought at season price | The character buys the item it needs. | `ret = 0x0b`<br>returns `0x0b` | `gm_GetSeasonPrice` `cm_SendSellObjekt` | `ai_RunBuyObject.c:74` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunBuyObject() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o2_kind` | input | int | 7 | 0..32 | Kind of the second order: 1 record, 4 building, 7 person. |
| `recipient_ok` | input | bool | 1 |  | The recipient named in the second order exists. |
| `o1_kind` | input | int | 2 | 0..32 | Kind of the first order: must be 2, goods type and amount. |
| `requester` | input | int | 0 | 0..72 | Field d of the first order: 0x39 when the guild upgrade asked for it. |
| `home_ok` | input | bool | 1 |  | The paying home object resolves. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunBuyObject` | C source | RELOC | GOLDTL `0x004973a0` | [`ai_RunBuyObject.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBuyObject.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Present in all three clients: GOLD 0x004979c0, GOLDTL 0x004973a0, GOLDDETL 0x00485e40 (functions.tsv); the source header lists only the TL addresses.
