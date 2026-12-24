# Kredit (loan) action

Generated from [`data/actions/action-kredit.json`](../../data/actions/action-kredit.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x23, Kredit (a loan from a lender building to a borrower). While action_state is 0 each call collects one interest payment when the loan is flagged active (bit 2 of flags) and counts down the term at +0xbc. When the term runs out the principal is collected and the record is freed. A missing borrower ends the loan through cm_SendSetHE(-1). Kind 0x23 is HE_KREDIT (loan) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-kredit)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 10 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Kredit (loan) action](../../svg/actions/action-kredit.svg)

```mermaid
stateDiagram-v2
    state "0 Running" as s0
    state "-1 / -2 Ending" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s0: tick [!cmd_done]
    s1 --> s1: tick [!cmd_done]
    s0 --> s2: tick [cmd_done && active && !lender_found]
    s0 --> s1: tick [cmd_done && active && lender_found && !borrower…]
    s0 --> s0: tick [cmd_done && active && lender_found && borrower_…]
    s0 --> s2: tick [cmd_done && active && lender_found && borrower_…]
    s0 --> s0: tick [cmd_done && !active && term_left - 1 ≥ 0]
    s0 --> s2: tick [cmd_done && !active && term_left - 1 ＜ 0]
    s1 --> s2: tick [cmd_done]
    s0 --> s1: cancel
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Running | `0` | initial | The loan is running and the borrower owes interest each period. he_AllocKredit stored the end time at +0xc4 and copied the term to +0xbc. For an active loan with a player as lender it also showed text 0x18d7 and recorded crime type 0xe with the interest rate. |  |
| -1 / -2 Ending | `-1` | normal | Reached through cm_SendSetHE(-1) from this function or set from outside. |  |
| Freed |  | final | The loan is paid back or was ended. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Running | tick | `!cmd_done` | 0 Running | A state change sent earlier has not been confirmed yet, so no interest is collected in this call. |  | `cm_GetCommandStatus` | `he_RunKredit.c:38` |
| 1 | -1 / -2 Ending | tick | `!cmd_done` | -1 / -2 Ending | The end of the loan has not been confirmed yet; wait before freeing the record. |  | `cm_GetCommandStatus` | `he_RunKredit.c:38` |
| 2 | 0 Running | tick | `cmd_done && active && !lender_found` | Freed | Formats "he_RunKredit: Could not find GebaeudeId" into a local buffer and frees. |  | `gm_StartFilteredEntitySearch` `sprintf` `he_FreeAction` | `he_RunKredit.c:87` |
| 3 | 0 Running | tick | `cmd_done && active && lender_found && !borrower_found` | -1 / -2 Ending | Borrower gone: text 0x18e7 with the principal to the lender slot (message 0x5ff), cm_SendSetHE(-1). |  | `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` | `he_RunKredit.c:57` |
| 4 | 0 Running | tick | `cmd_done && active && lender_found && borrower_found && term_left - 1 >= 0` | 0 Running | Interest = principal * rate * 0.01. If the borrower has less, gm_CollectPaymentOrLiquidate takes it and, when the lender building's owner is a human player (state 6 or 7), the borrower (+0xb0) receives text 0x18e8 as message 0x5ff; otherwise cm_RequestTransferCurrencyNoKill moves it. | `interest_paid += principal * rate / 100`<br>`forced += borrower_cash < principal * rate / 100`<br>`term_left--` | `gm_AccumulateTyped2` `gm_CollectPaymentOrLiquidate` `cm_RequestTransferCurrencyNoKill` `he_PostEntityMessage` | `he_RunKredit.c:94` |
| 5 | 0 Running | tick | `cmd_done && active && lender_found && borrower_found && term_left - 1 < 0` | Freed | Last interest payment, then the principal: text 0x18ea (sound str_NACHRICHTEN_HS_69) when the borrower has less than the principal, else 0x18e9; a player lender also gets text 0x18d8. Free. | `interest_paid += principal * rate / 100`<br>`forced += (borrower_cash < principal * rate / 100) + (borrower_cash < principal)`<br>`term_left--`<br>`repaid = 1` | `gm_CollectPaymentOrLiquidate` `io_FormatTextBuffer` `he_PostEntityMessage` `he_FreeAction` | `he_RunKredit.c:151` |
| 6 | 0 Running | tick | `cmd_done && !active && term_left - 1 >= 0` | 0 Running | Inactive loan: only the term counts down. | `term_left--` |  | `he_RunKredit.c:94` |
| 7 | 0 Running | tick | `cmd_done && !active && term_left - 1 < 0` | Freed | Term over on an inactive loan: free without collecting. | `term_left--` | `gm_StartFilteredEntitySearch` `he_FreeAction` | `he_RunKredit.c:151` |
| 8 | -1 / -2 Ending | tick | `cmd_done` | Freed | If the lender exists and the borrower does not, post text 0x18e7 to the lender slot again. Free. |  | `gm_StartFilteredEntitySearch` `gm_LookupEntityRecordById` `io_FormatTextBuffer` `he_PostEntityMessage` `he_FreeAction` | `he_RunKredit.c:151` |
| 9 | 0 Running | cancel |  | -1 / -2 Ending | The loan is ended from outside before its term is up, so the rest is not collected. he_CancelEntityActions0x23 sends -1 when the borrower's actions are cleaned up; the scheduler writes -2 when the acting house is gone. |  |  | `he_RunKredit.c:140` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunKredit(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled or aborted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd_done` | input | bool | 1 |  | pending_command_id is -1 or its command has completed. |
| `active` | input | bool | 1 |  | Bit 2 (value 2) of action->flags (+0x78). |
| `lender_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xac) finds the lender building. |
| `borrower_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xb0) finds the borrower. |
| `borrower_cash` | input | int | 1000 | 0.. | gm_AccumulateTyped2(borrower). |
| `principal` | input | int | 500 | 0.. | +0xb4: loan amount. |
| `rate` | input | int | 10 | 0..100 | +0xc0: interest in percent per period. |
| `term_left` | internal | int | 3 |  | +0xbc: remaining periods. he_AllocKredit copies it from +0xb8; 3 is a simulator default. |
| `interest_paid` | output | int | 0 |  | Sum of interest transferred or collected (also added to building loan_interest_income). |
| `forced` | output | int | 0 |  | Number of payments taken through gm_CollectPaymentOrLiquidate because the borrower could not pay. |
| `repaid` | output | bool | 0 |  | The principal was collected at the end of the term. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunKredit` | C source | RELOC | GOLDTL `0x00564b90` | [`he_RunKredit.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunKredit.c) |
| `he_AllocKredit` | C source | RELOC | GOLDTL `0x005649d0` | [`he_AllocKredit.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocKredit.c) |

## Notes

- he_RunKredit does not reschedule +0x52 and does not need to: both creators, d2_ChooseNewLoan.c:242 and ai_RunKreditNehmen.c:51, set the request flags to 0x12, which he_CreateEventFromRequest.c:105 copies to +0x78. Bit 0x10 keeps the record out of he_RunDueActions (flags & 0x18) and makes he_DispatchFlaggedEvents call it once per round from gm_RunRoundUpdate.c:121 (main_RunGameLoop.c:710); bit 8 is clear, so he_RunQueuedActions never sees it. The term at +0xbc therefore counts rounds.
- At the end of the term the lender building is searched again (he_RunKredit.c:96). If it is missing the record is freed without collecting; the machine folds this into lender_found being checked once per call.
- The interest is computed in float and truncated; the simulator uses integer division.
- Readers of the same records outside this slice file set: he_GetActiveKrediteByBorrower and he_GetActiveKrediteByLender (he_handlung_a.c) and the d2 Kredit dialogs list active loans; they were not modeled.
- action_state values below -2 or above 0 return after clearing pending_command_id (lines 43 to 48).
- GOLD 0x0055c950 and GOLDDETL 0x0054ad40 are the same function, status RELOC.
