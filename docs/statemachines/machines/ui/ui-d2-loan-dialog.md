# Geldleihe (money lender) loan dialog

Generated from [`data/ui/ui-d2-loan-dialog.json`](../../data/ui/ui-d2-loan-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Lists the active credits the local player has with this lender, up to three as radio rows, and offers a new loan while fewer than 3 exist. The list is rebuilt after each nested dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-loan-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Geldleihe (money lender) loan dialog](../../svg/ui/ui-d2-loan-dialog.svg)

```mermaid
stateDiagram-v2
    state "Form geldleihe_kreditaufnehmen open" as s0
    state "In d2_ChooseNewLoan (form hidden)" as s1
    state "In d2_AcceptLoanOffer (form hidden)" as s2
    state "Form destroyed" as s3
    [*] --> s0
    s0 --> s0: frame [refresh && count ≥ 9]
    s0 --> s0: frame [refresh && count ≥ 3]
    s0 --> s0: frame [refresh && count == 0]
    s0 --> s0: frame [refresh]
    s0 --> s1: btn-new [canNew]
    s1 --> s0: returned
    s0 --> s2: btn-row [count ＞ 0 && radioSel]
    s2 --> s0: returned
    s0 --> s3: rmb
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Form geldleihe_kreditaufnehmen open |  | initial | Loop flags 0x677c7. The second button is enabled only while count > 0 and a radio row is selected. |  |
| In d2_ChooseNewLoan (form hidden) |  | normal | The player is choosing the terms of a new loan in a separate dialog while this list is hidden. |  |
| In d2_AcceptLoanOffer (form hidden) |  | normal | The player is asked whether to pay back the selected credit in full. d2_AcceptLoanOffer is called with the lender and the credit record of the selected row; the credit list is hidden meanwhile. |  |
| Form destroyed |  | final | The radio group is cleared and d3_EndCameraAndUiMode runs. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Form geldleihe_kreditaufnehmen open | frame | `refresh && count >= 9` | Form geldleihe_kreditaufnehmen open | The player holds 9 or more credits with this lender; the text says no more are possible and only the second button is offered. | `refresh = 0`<br>`canNew = 0`<br>`textId = 0x18cb` | `d2_CloseWindow` `d2_DestroyElement` `he_GetActiveKrediteByBorrower` `io_AppendText` `d2_CreateButtonRow` `d2_AddElementToWindow` `d2_CreateChildWindow` `d2_ClearRadioGroup` `d2_CreateRadioGroup` | `0x005a4613` |
| 1 | Form geldleihe_kreditaufnehmen open | frame | `refresh && count >= 3` | Form geldleihe_kreditaufnehmen open | The player already has three or more credits here, the limit for new loans, so only the second button is offered. | `refresh = 0`<br>`canNew = 0`<br>`textId = 0x18cc` | `d2_CloseWindow` `d2_DestroyElement` `he_GetActiveKrediteByBorrower` `io_AppendText` `d2_CreateButtonRow` `d2_AddElementToWindow` `d2_CreateChildWindow` `d2_ClearRadioGroup` `d2_CreateRadioGroup` | `0x005a462c` |
| 2 | Form geldleihe_kreditaufnehmen open | frame | `refresh && count == 0` | Form geldleihe_kreditaufnehmen open | The player owes this lender nothing; the lender greets the player and offers a new loan. | `refresh = 0`<br>`canNew = 1`<br>`textId = 0x18cd` | `d2_CloseWindow` `d2_DestroyElement` `he_GetActiveKrediteByBorrower` `io_AppendText` `d2_CreateButtonRow` | `0x005a464c` |
| 3 | Form geldleihe_kreditaufnehmen open | frame | `refresh` | Form geldleihe_kreditaufnehmen open | The player has one or two credits here; they are listed and a further loan is still on offer. | `refresh = 0`<br>`canNew = 1`<br>`textId = 0x18ca` | `d2_CloseWindow` `d2_DestroyElement` `he_GetActiveKrediteByBorrower` `io_AppendText` `d2_CreateButtonRow` `d2_AddElementToWindow` `d2_CreateChildWindow` `d2_ClearRadioGroup` `d2_CreateRadioGroup` | `0x005a4665` |
| 4 | Form geldleihe_kreditaufnehmen open | btn-new | `canNew` | In d2_ChooseNewLoan (form hidden) | The player asks for a new loan. |  | `d2_SetFormVisibility` `d2_ChooseNewLoan` | `0x005a48ba` |
| 5 | In d2_ChooseNewLoan (form hidden) | returned |  | Form geldleihe_kreditaufnehmen open | The new loan dialog is done; the credit list is rebuilt to show the result. | `refresh = 1` | `d2_SetFormVisibility` | `0x005a48c2` |
| 6 | Form geldleihe_kreditaufnehmen open | btn-row | `count > 0 && radioSel` | In d2_AcceptLoanOffer (form hidden) | The player acts on the credit selected in the list. |  | `d2_SetFormVisibility` `d2_AcceptLoanOffer` | `0x005a4905` |
| 7 | In d2_AcceptLoanOffer (form hidden) | returned |  | Form geldleihe_kreditaufnehmen open | That step is done; the credit list is rebuilt. | `refresh = 1` | `d2_SetFormVisibility` | `0x005a4911` |
| 8 | Form geldleihe_kreditaufnehmen open | rmb |  | Form destroyed | The player right clicks to leave the money lender's desk. |  | `d2_DestroyForm` `d2_ClearRadioGroup` `d3_EndCameraAndUiMode` | `0x005a4845` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | Frame | One pass of the dialog frame loop. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `btn-new` | First button (txt_TextEntries[0x18ce]): new loan | The player presses the first button, which starts a new loan. |
| `btn-row` | Second button (txt_TextEntries[0x18cf]): act on the selected credit | The player presses the second button with a credit selected. |
| `returned` | Nested dialog returns | The nested loan dialog has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | input | int | 0 | 0..9 | he_GetActiveKrediteByBorrower(local player, lender): credits with this lender. |
| `radioSel` | input | bool | 0 |  | A radio row is selected. |
| `refresh` | internal | bool | 1 |  | List rebuild pending. |
| `canNew` | output | bool | 0 |  | The new loan button exists. |
| `textId` | output | int | 0 |  | Status text id in window 4. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowLoanDialog` | native disassembly | RELOC | GOLDTL `0x005a4490` | [`d2_ShowLoanDialog.c`](../../../../src/Develop/Units/d2.v1/d2_ShowLoanDialog.c) |

## Notes

- Transitions were read from the GOLDTL native code; the C body in the repository agrees with the native control flow where it was compared.
- A radio group is created only for 1, 2 or 3 rows. With 3 or more credits only the second button is created.
- Each row shows text 0x18d6 with the credit fields +0xb4, +0xc0 and the string at +0xc4.
- Despite its name d2_AcceptLoanOffer repays the selected credit: after a yes or no question (text 0x18d5) the amount at +0xb4 moves from the borrower to the lender and the credit record is freed. The button text is the global txt_TextEntries[0x18cf].
- Both buttons react only to button action 2.
- Addresses: GOLD 0x0059b2b0, GOLDDE 0x0059b160, GOLDTL 0x005a4490 and GOLDDETL 0x005891a0.
- With more than 3 credits no radio group is created and the radio handle is -1, yet the second button's enable test still reads the radio selection at index -1 (0x005a4868) and a press indexes the rows with that value (0x005a48ee). Whether a player can reach 4 or more credits with one lender is not shown here, since this dialog stops offering loans at 3.
