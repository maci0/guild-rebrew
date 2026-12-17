# Unterschlagung (embezzlement) dialog

Generated from [`data/ui/ui-d2-unterschlagung-dialog.json`](../../data/ui/ui-d2-unterschlagung-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Privilege action that embezzles a random share of the office income. An AI actor pays 4 action points and gets the money directly. A player actor (type byte 6) gets a confirmation form and, after accepting, waits for the command and sees the amount.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-unterschlagung-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Unterschlagung (embezzlement) dialog](../../svg/ui/ui-d2-unterschlagung-dialog.svg)

```mermaid
stateDiagram-v2
    state "Entry" as s0
    state "Returned 0x60∶ bad request" as s1
    state "Returned 0x20∶ AI lacks action points" as s2
    state "AI path done" as s3
    state "Form privillegien\unterschlagung open" as s4
    state "Waiting for command status" as s5
    state "Message 0x1dc3 with the amount" as s6
    state "Form destroyed" as s7
    [*] --> s0
    s0 --> s1: call [(kind != 3 && kind != 4) || (kind == 4 && !have…]
    s0 --> s2: call [!human && points ＜ 4]
    s0 --> s3: call [!human]
    s0 --> s4: call
    s4 --> s5: btn2 [blockerOk]
    s5 --> s5: step [!acked]
    s5 --> s6: step [acked]
    s6 --> s7: ok
    s4 --> s7: btn1
    s4 --> s7: rmb
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Entry |  | initial | An office holder uses the privilege to embezzle from the office income. |  |
| Returned 0x60: bad request |  | final | The request does not describe a usable office action. Code 0x60 tells the privilege system the call was invalid. |  |
| Returned 0x20: AI lacks action points |  | final | A computer controlled character tried this privilege without enough action points. Code 0x20 tells the privilege system the action failed for that reason. |  |
| AI path done |  | final | Returns the local result, which is still 0. |  |
| Form privillegien\unterschlagung open |  | normal | Text 0x1dc2. Loop flags 0x657c7. |  |
| Waiting for command status |  | normal | The request went to the server and the game blocks here until the server reports a status for it. |  |
| Message 0x1dc3 with the amount |  | normal | The player is told how much money was embezzled. |  |
| Form destroyed |  | final | The Unterschlagung (embezzlement) dialog is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Entry | call | `(kind != 3 && kind != 4) \|\| (kind == 4 && !haveOther)` | Returned 0x60: bad request | The privilege request names neither the actor's own office nor a valid other office holder, so it is refused. | `result = 0x60` |  | `0x005d6e8f` |
| 1 | Entry | call | `!human && points < 4` | Returned 0x20: AI lacks action points | A computer controlled office holder lacks the action points this privilege costs, so nothing happens. | `result = 0x20` | `amt_ProcessPrivilegeIncome` `gm_RandomMod` | `0x005d6cf1` |
| 2 | Entry | call | `!human` | AI path done | A computer controlled office holder takes the money at once and pays 4 action points. | `taken = 1`<br>`result = 0` | `amt_ProcessPrivilegeIncome` `gm_RandomMod` `cm_RequestTransferCurrencyNoKill` `cm_RequestModifyHealth` `cm_RequestChangeBits` | `0x005d6d12` |
| 3 | Entry | call |  | Form privillegien\unterschlagung open | The player is asked whether to embezzle. |  | `amt_ProcessPrivilegeIncome` `gm_RandomMod` `d2_LoadForm` | `0x005d6d54` |
| 4 | Form privillegien\unterschlagung open | btn2 | `blockerOk` | Waiting for command status | The player agrees and has the 4 action points; the money moves and the privilege is marked as used. | `taken = 1` | `d2_CheckActionBlocker` `cm_RequestTransferCurrencyNoKill` `cm_RequestModifyHealth` `cm_RequestChangeBits` | `0x005d6dad` |
| 5 | Waiting for command status | step | `!acked` | Waiting for command status | The server has not confirmed the command yet, so the dialog keeps waiting. |  | `cm_StepCommandQueue` | `0x005d6dfc` |
| 6 | Waiting for command status | step | `acked` | Message 0x1dc3 with the amount | The server confirmed and the player sees the amount. | `result = 0x90` | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x005d6e25` |
| 7 | Message 0x1dc3 with the amount | ok |  | Form destroyed | The player closes the message; code 0x90 reports the privilege as carried out. |  | `d2_DestroyForm` | `0x005d6e40` |
| 8 | Form privillegien\unterschlagung open | btn1 |  | Form destroyed | The player declines. The dialog closes without doing anything. |  | `d2_DestroyForm` | `0x005d6e3b` |
| 9 | Form privillegien\unterschlagung open | rmb |  | Form destroyed | The player right clicks to back out. The dialog closes and nothing is sent or changed. |  | `d2_DestroyForm` | `0x005d6e53` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `btn2` | Button action 2 (accept) | The player presses the confirm button (dialog button action 2 in GOLDTL at 0x005d6da1; action 0 in GOLD at 0x005cab01). |
| `btn1` | Button action 1 (cancel) | The player presses the cancel button (dialog button action 1). |
| `step` | cm_StepCommandQueue pass | One pass of the client command queue while the dialog waits for the server. |
| `ok` | Message box dismissed | The player acknowledges the message box. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 3 | 3 = office of the actor, 4 = office of another person | First int of the request record. |
| `haveOther` | input | bool | 1 |  | Request field +0x21c is not null (kind 4 only). |
| `human` | input | bool | 1 |  | Actor type byte +2 equals 6. |
| `points` | input | int | 4 | 0..30 | Actor action points (+0x194). |
| `blockerOk` | input | bool | 1 |  | d2_CheckActionBlocker(actor, 4) != 0. |
| `acked` | input | bool | 1 |  | cm_GetCommandStatus(handle) != 0. |
| `taken` | output | bool | 0 |  | Money transfer to the actor (source -1) and mask 0x400000 in field 0x1c8 were requested. The mask goes to the office holder the request names: the actor for kind 3, the person at request +0x21c for kind 4 (0x005d6d22, 0x005d6dd6). |
| `result` | output | int | 0 |  | Value returned to the caller. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunUnterschlagungDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x005d6c50` | [`d2_RunUnterschlagungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunUnterschlagungDialog.c) |

## Notes

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- The amount is (gm_RandomMod(0xb0) + 0x19) * the float at 0x664138 * the income value filled by amt_ProcessPrivilegeIncome.
- When the action blocker refuses, the accept button does nothing and the form stays open.
- GOLD (0x005ca9b0, 589 bytes) was compared with GOLDTL instruction by instruction after masking addresses: both have 183 instructions and the same calls. The only difference is the accept test: GOLDTL compares the button action with 2 (cmp eax, 2 at 0x005d6da1), GOLD tests it for 0 (test eax, eax at 0x005cab01), which is the missing byte. Cancel is action 1 in both.
