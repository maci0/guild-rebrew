# Round summary scroll

Generated from [`data/ui/ui-d2-round-summary-dialog.json`](../../data/ui/ui-d2-round-summary-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

End of round balance sheet for the local player. With pending cutscenes ready it fades to black, builds the scroll with income, costs, loans, office income and taxes, and waits for the accept button or the Enter key. It always folds the round counters into the totals afterwards and starts the debt cutscene when gm_CheckAndCollectEntityDebt reports one.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-round-summary-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Round summary scroll](../../svg/ui/ui-d2-round-summary-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Start" as s1
    state "Fade to black" as s2
    state "Camera and income" as s3
    state "Scroll open" as s4
    state "Fold counters" as s5
    state "Debt cutscene" as s6
    state "Done" as s7
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [cutscenes_ready]
    s1 --> s3
    s2 --> s3: frame [fade_done]
    s2 --> s2: frame
    s3 --> s5: [!cutscenes_ready]
    s3 --> s4
    s4 --> s4: accept
    s4 --> s5: frame [close_requested]
    s4 --> s4: frame
    s5 --> s6: [debt_due]
    s5 --> s7
    s6 --> s7: [pending_flag]
    s6 --> s7
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The round is ending and the summary has not started. |  |
| Start |  | choice | The summary begins and decides whether it will be shown at all. Clears d2_InsideBuildingActive (0x7e2700). |  |
| Fade to black |  | normal | The screen fades to black before the summary scroll appears. d2_StartScreenFade(0, 0, width, height, BLACK, 0x1e, 1), then frames until the sprite reports bit 4. |  |
| Camera and income |  | choice | The camera jumps back to the player's saved view and the round's income is booked. Adds slot fields +0x1a0 and +0x1a4 to entry field +0x3c and moves the active camera to the stored position and rotation of the player's table entry. |  |
| Scroll open |  | normal | The player reads the balance scroll of the past round: income, costs, loan interest, office income, taxes and the resulting money. A narrator voice plays. Scroll perga form with scroll buttons, backdrop 0x79d, voice RollenKurz_s_01. d2_UpdateScrollPerga runs every frame. |  |
| Fold counters |  | choice | The round is closed in the books: this round's income and cost counters are added to the running totals and reset. Entry +0x2c += +0x14 + +0x18, +0x30 += +0x1c, +0x34 += +0x20, +0x38 += +0x24, then fields +0x14 to +0x28 and +0x40 to +0x54 are cleared. A leftover fade sprite is released. |  |
| Debt cutscene |  | choice | The player could not pay what was due. A cutscene about the debt plays. Cutscene request: byte +8 = 9, byte +0x26 = 0x60, dword +0x14 = -1, byte +0x30 = 1, +0xc and +0x34 local player entity id. |  |
| Done |  | final | The summary is over and the next round can begin. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Start | The summary starts with nothing shown yet. | `shown = 0`<br>`debt_cutscene = 0`<br>`dynasty_reset = 0`<br>`close_requested = 0` |  | `0x00541620` |
| 1 | Start | automatic | `cutscenes_ready` | Fade to black | The end of round presentation is active, so the screen starts fading to black. |  | `d2_StartScreenFade` | `0x0054164c` |
| 2 | Start | automatic |  | Camera and income | The end of round presentation is not active, so there is no fade. |  |  | `0x0054164c` |
| 3 | Fade to black | frame | `fade_done` | Camera and income | The screen is black and the summary can be built. |  |  | `0x00541690` |
| 4 | Fade to black | frame |  | Fade to black | The screen is still getting darker, so the summary waits. |  | `main_RunFrameLoop` | `0x00541681` |
| 5 | Camera and income | automatic | `!cutscenes_ready` | Fold counters | Without the presentation the scroll is skipped. Only the bookkeeping happens. |  | `gm_GetEntityTableEntry` `d3_SetNodePosition` `d3_SetObjectRotation` | `0x00541714` |
| 6 | Camera and income | automatic |  | Scroll open | The balance scroll is filled line by line and shown to the player. Releases the first fade sprite, starts the fade with mode 10 and builds all report lines before the loop. | `shown = 1` | `gm_GetEntityTableEntry` `d3_SetNodePosition` `d3_SetObjectRotation` `d2_SetOverlayAnimation` `d2_DestroyHudOverlay` `d2_UpdateViewportCenter` `d2_CreateScrollPerga` `d2_CenterDialogWindows` `d2_ReleaseOverlaySprite` `d2_StartScreenFade` `d2_SetForm` `io_AppendText` `gm_PackGameTime` `gm_StartFilteredEntitySearch` `gm_GetBuildingTypeCategory` `gm_CalcBuildingRoundBalance` `gm_FindNextFilteredEntity` `he_GetActiveKrediteByLender` `amt_ProcessPrivilegeIncome` `gm_CalcEntityTaxSlots` `he_GetActiveKrediteByBorrower` `gm_AccumulateTyped2` `d2_ToggleActionPopupBar` `d2_ClearSurface` `d2_SetBackdropResource` `d2_AddWindowScrollButtons` `sb_PlayVoice` | `0x00541e57` |
| 7 | Scroll open | accept |  | Scroll open | The player has read the summary and confirms it. | `close_requested = 1` |  | `0x00541e7b` |
| 8 | Scroll open | frame | `close_requested` | Fold counters | The scroll is rolled up and destroyed. |  | `d2_DestroyScrollPerga` | `0x00541e95` |
| 9 | Scroll open | frame |  | Scroll open | The player is still reading. The scroll animation is advanced. |  | `d2_UpdateScrollPerga` | `0x00541e95` |
| 10 | Fold counters | automatic | `debt_due` | Debt cutscene | The costs of the round could not be covered, so the debt cutscene is started. | `debt_cutscene = 1` | `gm_CheckAndCollectEntityDebt` `d2_ReleaseOverlaySprite` `cut_ExecuteCutscene` | `0x00541f3f` |
| 11 | Fold counters | automatic |  | Done | The costs of the round were covered. Nothing else happens. |  | `gm_CheckAndCollectEntityDebt` | `0x00541f3f` |
| 12 | Debt cutscene | automatic | `pending_flag` | Done | The cutscene flagged the dynasty for a reset, so the player's dynasty slot is reset. The code does not say more about what the flag stands for. d2_RoundSummaryPendingFlag is cleared afterwards. | `dynasty_reset = 1` | `gm_ResetDynastySlot` | `0x00541fc4` |
| 13 | Debt cutscene | automatic |  | Done | The cutscene ended without the reset flag. |  |  | `0x00541fdb` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRoundSummaryDialog() | The round change calls the summary for the local player. |
| `accept` | Accept button or Enter | The player confirms the scroll with its button or the Enter key. d2_DialogButtonAction equals 2 or io_LastKeyScancode equals 0x1c. |
| `frame` | main_RunFrameLoop returns | One frame of the game ran (input, rendering, network) and control came back to the dialog. Frame mask main_LoopFlags during the fade, 0x24087 in the scroll loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cutscenes_ready` | input | bool | 1 |  | cut_PendingCutscenesReady (0x6a3420) is nonzero. Without it the scroll is skipped. |
| `fade_done` | input | bool | 0 |  | Bit 4 of the first byte of the fade sprite returned by d2_StartScreenFade. |
| `debt_due` | input | bool | 0 |  | gm_CheckAndCollectEntityDebt(local slot, -(building costs + taxes + loan interest)) is nonzero. |
| `pending_flag` | input | bool | 0 |  | d2_RoundSummaryPendingFlag (0x774968) is nonzero after the cutscene. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `shown` | output | bool | 0 |  | gm_RoundSummaryShown was set to 1. |
| `debt_cutscene` | output | bool | 0 |  | cut_ExecuteCutscene ran with the debt request. |
| `dynasty_reset` | output | bool | 0 |  | gm_ResetDynastySlot(local slot) ran. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRoundSummaryDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00541620` | [`d2_RunRoundSummaryDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunRoundSummaryDialog.c) |

## Notes

- GOLD, GOLDDETL and GOLDTL are SIZE_MISMATCH. Control flow was read from the GOLDTL listing of 0x00541620: entry and fade loop (0x00541620 to 0x00541720), scroll loop and everything after it (0x00541e48 to 0x00541fee).
- Unverified remainder: the report building block 0x005417a4 to 0x00541db4 (line items, loan and tax sums) was compared with the C body by call order only, not instruction by instruction. It contains no loop exit and no input handling, but the sums passed to gm_CheckAndCollectEntityDebt come from it.
- The fade loop tests the sprite once before the first frame (0x00541677). The model needs one frame event for a fade that is already done.
- If the first main_RunFrameLoop call of the scroll loop returns 0 the scroll is destroyed without an input check.
- Editions: GOLDDETL 0x00527eb0 has the same instruction sequence as GOLDTL apart from absolute addresses. GOLD 0x00539ad0 has the same calls and branches in the same order. It ends the scroll loop when d2_DialogButtonAction (0xf8a668) is 0 (0x0053a324 to 0x0053a335) where GOLDTL tests for 2 (0x00541e6a), uses window stride 0x3c4 (0x0053a2d4 to 0x0053a2f7) against 0x3cc, and formats the tax line with the string at 0x6253b8 (0x0053a109).
