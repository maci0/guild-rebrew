# Payment to a person dialog

Generated from [`data/ui/ui-d2-payment-target-dialog.json`](../../data/ui/ui-d2-payment-target-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog on the parchment form misc\perga_rolle that lets the local player pay money to another person. The amount control starts at a share of both fortunes. Accept checks the player's stock, moves the credits, sends an entity data command and waits for it, optionally posts a message, records crime type 0x10 and closes with result 1. Cancel or a right click close with result 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-payment-target-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Payment to a person dialog](../../svg/ui/ui-d2-payment-target-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Argument check" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "Rejected" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!entity_valid]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s2: accept [can_afford]
    s2 --> s2: accept
    s2 --> s2: cancel
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | No payment parchment is on screen. |  |
| Argument check |  | choice | Makes sure there is a recipient before anything is shown. |  |
| Dialog loop |  | normal | The parchment (text 0x174d naming the recipient) is on screen with an amount control. The suggested amount is a small share of both parties' combined wealth, limited by what the player can spend. Side windows show the recipient's status. Frame mask 0x677c7. |  |
| Closed |  | final | The parchment is gone; the caller learns through the result whether money changed hands. |  |
| Rejected |  | final | No recipient was given, so nothing was shown and the result is 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Argument check | A payment to a person is requested. | `result = 0`<br>`close_requested = 0`<br>`message_posted = 0` |  | `0x005c02a0` |
| 1 | Argument check | automatic | `!entity_valid` | Rejected | Without a recipient the function returns at once. |  |  | `0x005c02b8` |
| 2 | Argument check | automatic |  | Dialog loop | The parchment opens with the recipient's name and a pre-filled amount derived from both fortunes. |  | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetOverlayAnimation` `io_AppendText` `gm_CalcPersonWealth` `gm_AccumulateTyped2` `d2_ClampAmountToRange` `d2_SetElementValue` `d2_DrawLawCandidateStatus` | `0x005c02d0` |
| 3 | Dialog loop | right-click |  | Dialog loop | The player dismisses the parchment with the right mouse button; nothing is paid. | `close_requested = 1` |  | `0x005c0432` |
| 4 | Dialog loop | accept | `can_afford` | Dialog loop | The player pays the bribe. The amount is added to field +0x28 of the player's gm_GetEntityTableEntry record (meaning of the field not established), the money moves from the player to the recipient, a second command raises the relationship matrix entry payer to recipient by a value that grows with the amount relative to both fortunes, recipients of kind 6 or 7 get a message, and the act is recorded as crime type 0x10 by the player against the recipient. | `message_posted = target_kind == 6 \|\| target_kind == 7`<br>`result = 1`<br>`close_requested = 1` | `d2_GetControlValue` `gm_ConvertUnitsToAmount` `gm_CheckEntityStock` `gm_GetEntityTableEntry` `cm_RequestMoveCredits` `cm_RequestCopyEntityData` `cm_GetCommandStatus` `cm_StepCommandQueue` `he_PostEntityMessage` `gm_TryRecordCrime` | `0x005c049e` |
| 5 | Dialog loop | accept |  | Dialog loop | The player cannot afford the amount: nothing happens and the parchment stays open so the amount can be lowered. |  | `gm_CheckEntityStock` | `0x005c049e` |
| 6 | Dialog loop | cancel |  | Dialog loop | The player cancels; nothing is paid. | `close_requested = 1` |  | `0x005c062d` |
| 7 | Dialog loop | frame | `close_requested` | Closed | The parchment is removed and the result is returned to the caller. |  | `d2_DestroyForm` | `0x005c064b` |
| 8 | Dialog loop | frame |  | Dialog loop | An idle frame: the parchment stays open and the amount can be adjusted. |  |  | `0x005c0641` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunPaymentTargetDialog(entity) | The player starts a payment to another person. The crime record written on success suggests this is a bribe; that reading is not verified. |
| `right-click` | Right mouse button released | The player dismisses the parchment without paying. |
| `accept` | Accept button | The player confirms the amount shown in the amount control. |
| `cancel` | Cancel button | The player clicks the cancel line (text 0x174e). |
| `frame` | main_RunFrameLoop returns | One rendered frame has passed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `entity_valid` | input | bool | 1 |  | A recipient was passed in (the entity argument is not null). |
| `can_afford` | input | bool | 1 |  | The local player has the chosen amount (gm_CheckEntityStock). |
| `target_kind` | input | int | 0 | 0..20 | Kind byte of the recipient (entity+2). Kinds 6 and 7 additionally receive a written message; what those kinds are (probably player dynasties) is not verified. |
| `close_requested` | internal | bool | 0 |  | The dialog was asked to close (d2_DialogCloseRequested, 0x774654). |
| `message_posted` | output | bool | 0 |  | The recipient was sent message text 0x1751 naming the payer and the amount. |
| `result` | output | int | 0 |  | Return value: 1 if money was paid, 0 if the player backed out. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunPaymentTargetDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x005c02a0` | [`d2_RunPaymentTargetDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunPaymentTargetDialog.c) |

## Notes

- GOLDTL and GOLDDETL are NEAR_MATCHING. The GOLDTL listing of 0x005c02a0 was read in full and has the same control flow as the C body.
- The payment is a bribe (Bestechung): ai_RunBestechung, the AI method am_METHOD_BESTECHUNG, does the same steps with the same factors, cm_RequestMoveCredits to the recipient, cm_RequestCopyEntityData(payer, recipient, value, 1) with the factor flt_6 or flt_4 by payer flag 0x800 in +0x1cc, and message 0x1751 / type 0x5fb to recipients of kind 6 or 7. On the server, cm_ExCopyEntityData (SERVER 0x1000ec00, EXACT) mode 1 adds the value to g_relationship_matrix_primary[payer slot * 0x300 + recipient slot] (clamped to -127..127) and half of the result to the same entry of g_relationship_matrix_secondary, so the payment raises that relation entry. Crime type 0x10 is therefore the bribe offence recorded by gm_TryRecordCrime. The evidence dialogs name crime kind n with g_14aa314[n].name (stride 0x14, d2_ShowBeweiseDetails.c:88), which is text 0x13fd + n * 5, the same table as the town laws; kind 0x10 is text 0x144d 'Bribery' (key _STADTGESETZE_BESTECHUNG_NAME in the game's text data).
