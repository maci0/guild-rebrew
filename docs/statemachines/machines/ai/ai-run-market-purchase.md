# Run: Objekt kaufen (market) and Raum kaufen

Generated from [`data/ai/ai-run-market-purchase.json`](../../data/ai/ai-run-market-purchase.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes methods 0x0c (buy goods on the market for the character) and 0x0e (buy a room extension for a building). Both send one purchase at the current season price.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-market-purchase)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Objekt kaufen (market) and Raum kaufen](../../svg/ai/ai-run-market-purchase.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Goods bought" as s1
    state "Room bought" as s2
    state "Rejected" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run-objekt [o1_kind == 2]
    any_state --> s3: run-objekt
    any_state --> s2: run-raum [building_ok && o1_kind == 2]
    any_state --> s3: run-raum
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Goods bought |  | normal | The character bought the goods from the market named in the second order. |  |
| Room bought |  | normal | The building received the room item. |  |
| Rejected |  | normal | Not a goods order, or the building is gone. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run-objekt | `o1_kind == 2` | Goods bought | The character pays the season price for the goods. | `ret = 0x0c`<br>returns `0x0c` | `gm_GetSeasonPrice` `cm_SendSellObjekt` | `ai_RunObjektKaufen.c:18` |
| 1 | any state | run-objekt |  | Rejected | The order is not a goods order. | `ret = 0`<br>returns `0` |  | `ai_RunObjektKaufen.c:15` |
| 2 | any state | run-raum | `building_ok && o1_kind == 2` | Room bought | The owner buys a room extension for the building. | `ret = 0x0e`<br>returns `0x0e` | `gm_SearchTable67` `gm_GetSeasonPrice` `cm_SendSellObjekt` | `ai_RunRaumKaufen.c:43` |
| 3 | any state | run-raum |  | Rejected | The building is gone or the order is not a goods order. | `ret = 0`<br>returns `0` |  | `ai_RunRaumKaufen.c:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run-objekt` | ai_RunObjektKaufen() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-raum` | ai_RunRaumKaufen() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 2 | 0..32 | Kind of the first order: must be 2, goods type and amount. |
| `building_ok` | input | bool | 1 |  | Raum kaufen only: the building named in the second order exists. |
| `ret` | output | int | 0 |  | Executed method id or 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunObjektKaufen` | C source | RELOC | GOLDTL `0x0049c2b0` | [`ai_RunObjektKaufen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunObjektKaufen.c) |
| `ai_RunRaumKaufen` | C source | RELOC | GOLDTL `0x00497670` | [`ai_RunRaumKaufen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunRaumKaufen.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
