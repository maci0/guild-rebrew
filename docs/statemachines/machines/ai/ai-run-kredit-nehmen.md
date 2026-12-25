# Run: Kredit nehmen (take a loan)

Generated from [`data/ai/ai-run-kredit-nehmen.json`](../../data/ai/ai-run-kredit-nehmen.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x33: the character takes a loan from a lender building. The credit action (message kind 0x23) carries principal, term and interest; the principal is paid out at once. The routine always returns 0, so the AI never books the loan as an executed method.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-kredit-nehmen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Kredit nehmen (take a loan)](../../svg/ai/ai-run-kredit-nehmen.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Loan paid out" as s1
    state "Rejected" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind == 4 && o2_kind == 0x14 && lender_ok &&…]
    any_state --> s1: run [o1_kind == 4 && o2_kind == 0x14 && lender_ok]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Loan paid out |  | normal | The lender's owner was sent the credit action and the money moved. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind == 4 && o2_kind == 0x14 && lender_ok && booked_building` | Loan paid out | The character borrows money (log tag AI_Kredit) and the principal is added to the purchase budget of the building named in the order. Because 0 is returned, its drives are not relieved and the next turn may plan again. | `ret = 0`<br>`msg = 0x23`<br>`paid_out = 1`<br>returns `0` | `gm_ResolveEntityById` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `cm_SendTraceEnd` | `ai_RunKreditNehmen.c:59` |
| 1 | any state | run | `o1_kind == 4 && o2_kind == 0x14 && lender_ok` | Loan paid out | The character borrows money (log tag AI_Kredit), but the building to be funded no longer resolves, so no budget is raised. The loan is still paid out and 0 is returned. | `ret = 0`<br>`msg = 0x23`<br>`paid_out = 1`<br>returns `0` | `gm_ResolveEntityById` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `ai_RunKreditNehmen.c:66` |
| 2 | any state | run |  | Rejected | Not a loan order or the lender is gone. | `ret = 0`<br>`msg = 0`<br>`paid_out = 0`<br>returns `0` |  | `ai_RunKreditNehmen.c:74` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunKreditNehmen() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 4 | 0..32 | Kind of the first order: must be 4, the lender building. |
| `o2_kind` | input | int | 20 | 0..32 | Kind of the second order: must be 0x14, the credit terms. |
| `lender_ok` | input | bool | 1 |  | The lender building resolves. |
| `booked_building` | input | bool | 1 |  | A second building is named whose purchase budget (+0x39, ai_budget_allowance) is raised by the principal. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `paid_out` | output | bool | 0 |  | The principal was transferred to the character. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunKreditNehmen` | C source | RELOC | GOLDTL `0x0049edb0` | [`ai_RunKreditNehmen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunKreditNehmen.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Returning 0 on success is in the matched code (RELOC in all three editions; GOLD 0x0049f370, GOLDDETL 0x0048d7e0).
- Field +0x39 of the second building is BUILDING_RECORD.ai_budget_allowance (building_record.h:35); the principal is added to it (ai_RunKreditNehmen.c:68, the attribute packet adds its value, command.c:11091). gm_BeginPlayerTurn.c:574..613 sets this budget each turn from the owner's money by building class, and the Meister routines pass it to ai_PlanMeisterSupplies as the spending limit for supplies (ai_CalcMeisterDiebe.c:115, ai_CalcMeisterWache.c:116, ai_CalcMeisterRaeuber.c:97). The loan therefore raises the building's purchase budget until gm_BeginPlayerTurn sets it again.
