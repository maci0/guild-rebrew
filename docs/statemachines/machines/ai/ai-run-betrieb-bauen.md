# Run: Betrieb bauen (acquire a business)

Generated from [`data/ai/ai-run-betrieb-bauen.json`](../../data/ai/ai-run-betrieb-bauen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x13. Depending on the orders the character buys a business that is for sale, upgrades one it owns, or builds a new one.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-betrieb-bauen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Betrieb bauen (acquire a business)](../../svg/ai/ai-run-betrieb-bauen.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Business bought" as s1
    state "Rejected" as s2
    state "Business upgraded" as s3
    state "Business built" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind == 4 && o2_kind == 8 && sale_open]
    any_state --> s2: run [o1_kind == 4 && o2_kind == 8]
    any_state --> s3: run [o2_kind == 4]
    any_state --> s4: run [built]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Business bought |  | normal | The character now owns the business that was for sale. gm_BuyBuilding transferred the building to it. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |
| Business upgraded |  | normal | Upgrade action 0x1e sent, 30 percent of the type value paid by the character. |  |
| Business built |  | normal | A new building was placed and bit 0x1000000 of f_1c8 set on the character. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind == 4 && o2_kind == 8 && sale_open` | Business bought | The character takes over a business offered for sale. | `ret = 0x13`<br>`msg = 0`<br>returns `0x13` | `he_StartHandlungSearch` `gm_BuyBuilding` | `ai_RunBetriebBauen.c:28` |
| 1 | any state | run | `o1_kind == 4 && o2_kind == 8` | Rejected | The sale was withdrawn or completed by someone else. | `ret = 0`<br>returns `0` | `he_StartHandlungSearch` | `ai_RunBetriebBauen.c:30` |
| 2 | any state | run | `o2_kind == 4` | Business upgraded | The character extends an existing business. | `ret = 0x13`<br>`msg = 0x1e`<br>returns `0x13` | `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `ai_RunBetriebBauen.c:42` |
| 3 | any state | run | `built` | Business built | The character builds a new business on the chosen site. | `ret = 0x13`<br>`msg = 0`<br>returns `0x13` | `amt_ExecGebaeudeBauen` `cm_RequestChangeBits` | `ai_RunBetriebBauen.c:64` |
| 4 | any state | run |  | Rejected | The character gets no new business, because the chosen site cannot be used. The routine returns 0. | `ret = 0`<br>returns `0` | `amt_ExecGebaeudeBauen` | `ai_RunBetriebBauen.c:69` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunBetriebBauen() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 4 | 0..32 | Kind of the first order: 4 is the building type or building. |
| `o2_kind` | input | int | 8 | 0..32 | Kind of the second order: 8 a pending sale action, 4 an existing building, else a site. |
| `sale_open` | input | bool | 1 |  | The sale action still exists. |
| `built` | input | bool | 1 |  | amt_ExecGebaeudeBauen placed the building. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunBetriebBauen` | C source | RELOC | GOLDTL `0x00498c90` | [`ai_RunBetriebBauen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBetriebBauen.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- f_1c8 bit 0x1000000 is also set by ai_RunChangeProfession; it appears to mark a character who has built this round. gm_RunRoundUpdate clears it at every round change (see round-entity-flag-reset).
