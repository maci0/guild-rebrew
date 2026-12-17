# Card game dialog: per round state handling

Generated from [`data/ui/ui-d2-card-game-dialog-round.json`](../../data/ui/ui-d2-card-game-dialog-round.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Tavern card game dialog](ui-d2-card-game-dialog.md)

What the card game dialog does in each state of the round sequencer. Display states advance on their own in the next frame; betting and exchange states wait for a button.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-card-game-dialog-round)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 12 | 19 | `gm_CardGameState->state (0x7765a0)` |

Reviewed: a second reader compared every transition with the code.

![Card game dialog: per round state handling](../../svg/ui/ui-d2-card-game-dialog-round.svg)

```mermaid
stateDiagram-v2
    state "1 Ante" as s0
    state "2 Deal three cards" as s1
    state "3 First bet" as s2
    state "4 Fourth card" as s3
    state "5 Second bet" as s4
    state "6 Exchange" as s5
    state "7 Host exchange shown" as s6
    state "8 Fifth card" as s7
    state "9 Final bet" as s8
    state "10 Settle" as s9
    state "11 Round over" as s10
    state "Close requested" as s11
    [*] --> s0
    s0 --> s1: click-bet [!ai_opens]
    s0 --> s1: click-continue [ai_opens]
    s1 --> s2: frame
    s2 --> s3: click-bet
    s2 --> s11: click-quit
    s3 --> s4: frame
    s4 --> s5: click-bet
    s4 --> s11: click-quit
    s5 --> s5: pick-card1
    s5 --> s5: pick-card2
    s5 --> s6: click-swap [picked != 0]
    s5 --> s6: click-continue
    s5 --> s11: click-quit
    s6 --> s7: click-continue
    s7 --> s8: frame
    s8 --> s9: click-bet
    s8 --> s11: click-quit
    s9 --> s10: frame
    s10 --> s11: click-continue
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 1 Ante | `1` | initial | Rows are cleared once. Player opens: prompt text and slider. Host opens: his ante text 0x4251. |  |
| 2 Deal three cards | `2` | normal | Texts 0x4252, a random one of 0x4253 to 0x4255 with 0x4256, then the bet text 0x425a or the prompt. |  |
| 3 First bet | `3` | normal | The player decides on the first bet after seeing three cards. |  |
| 4 Fourth card | `4` | normal | Rows are laid out with 4 cards once. |  |
| 5 Second bet | `5` | normal | The player decides on the second bet after the fourth card. |  |
| 6 Exchange | `6` | normal | The two card toggles become visible. One card may be swapped. | [Card game dialog: exchange toggles](ui-d2-card-game-dialog-swap-select.md) |
| 7 Host exchange shown | `7` | normal | Shows per opponent whether a card was exchanged (fields +0x5c and +0x90 against -1). |  |
| 8 Fifth card | `8` | normal | The fifth card, dealt by the step that left state 7, is shown and the rows are laid out with 5 cards. |  |
| 9 Final bet | `9` | normal | The player decides on the last bet with all five cards. |  |
| 10 Settle | `10` | normal | Steps the round, lays out 5 cards and prints the result text 0x4264 or 0x4265. |  |
| 11 Round over | `11` | normal | Result stays on screen until the continue button or a right click. The flag word still holds 0 from the state 9 step, because the state 10 step result is discarded, so the continue button is drawn disabled. |  |
| Close requested |  | final | The dialog was asked to close; the outer loop ends. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 1 Ante | click-bet | `!ai_opens` | 2 Deal three cards | The player opens the round and sets the ante with the slider. | `bet_from_slider = 1` | `d2_GetControlValue` `gm_ConvertUnitsToAmount` `gm_StepCardGameRound` | `0x005e7095` |
| 1 | 1 Ante | click-continue | `ai_opens` | 2 Deal three cards | The host opened; the player acknowledges his ante. |  | `gm_StepCardGameRound` | `0x005e713a` |
| 2 | 2 Deal three cards | frame |  | 3 First bet | The first three cards are laid out for everyone. | `cards_shown = 3` | `d2_LayoutCardGameRow` `gm_StepCardGameRound` | `0x005e720b` |
| 3 | 3 First bet | click-bet |  | 4 Fourth card | The player places the first bet. | `bet_from_slider = !ai_opens`<br>`cards_shown = 4` | `gm_StepCardGameRound` `d2_LayoutCardGameRow` | `0x005e7259` |
| 4 | 3 First bet | click-quit |  | Close requested | The player gives up during the first bet. |  |  | `0x005e798e` |
| 5 | 4 Fourth card | frame |  | 5 Second bet | The fourth card is laid out. | `cards_shown = 4` | `d2_LayoutCardGameRow` `gm_StepCardGameRound` | `0x005e7331` |
| 6 | 5 Second bet | click-bet |  | 6 Exchange | The player places the second bet. | `bet_from_slider = !ai_opens`<br>`picked = 0` | `gm_StepCardGameRound` `d2_LayoutCardGameRow` | `0x005e75f2` |
| 7 | 5 Second bet | click-quit |  | Close requested | The player gives up during the second bet. |  |  | `0x005e798e` |
| 8 | 6 Exchange | pick-card1 |  | 6 Exchange | The player marks or unmarks the first card for exchange. | `picked = picked == 1 ? 0 : 1` | `d2_SetElementEnabled` | `0x005e74d4` |
| 9 | 6 Exchange | pick-card2 |  | 6 Exchange | The player marks or unmarks the second card for exchange. | `picked = picked == 2 ? 0 : 2` | `d2_SetElementEnabled` | `0x005e751d` |
| 10 | 6 Exchange | click-swap | `picked != 0` | 7 Host exchange shown | Slot 0 for toggle 1, slot 1 for toggle 2. The swap button is enabled only while a toggle is set. |  | `gm_ReplaceActivePlayerCardSlot` `gm_StepCardGameRound` `d2_LayoutCardGameRow` | `0x005e75ea` |
| 11 | 6 Exchange | click-continue |  | 7 Host exchange shown | Continue without exchanging. |  | `d2_SetElementEnabled` `gm_StepCardGameRound` `d2_LayoutCardGameRow` | `0x005e763a` |
| 12 | 6 Exchange | click-quit |  | Close requested | The player gives up during the exchange. |  |  | `0x005e7673` |
| 13 | 7 Host exchange shown | click-continue |  | 8 Fifth card | The player acknowledges what the opponents exchanged. |  | `gm_StepCardGameRound` | `0x005e7847` |
| 14 | 8 Fifth card | frame |  | 9 Final bet | The fifth card is laid out on the table and the final bet follows. | `cards_shown = 5` | `d2_LayoutCardGameRow` `gm_StepCardGameRound` | `0x005e7915` |
| 15 | 9 Final bet | click-bet |  | 10 Settle | The player places the last bet. | `bet_from_slider = !ai_opens` | `gm_StepCardGameRound` `d2_LayoutCardGameRow` | `0x005e7955` |
| 16 | 9 Final bet | click-quit |  | Close requested | The player gives up during the last bet. |  |  | `0x005e798e` |
| 17 | 10 Settle | frame |  | 11 Round over | The round is settled and the winner announced. | `cards_shown = 5` | `gm_StepCardGameRound` `d2_LayoutCardGameRow` `io_FormatTextBuffer` | `0x005e7998` |
| 18 | 11 Round over | click-continue |  | Close requested | The player acknowledges the result and leaves the table. |  |  | `0x005e7a66` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | Next frame | One more pass of the frame loop without player input. |
| `click-bet` | Bet button (control +0x4) | The player clicks this control of the dialog. |
| `click-continue` | Continue button (control +0x10) | The player clicks this control of the dialog. |
| `click-swap` | Swap button (control +0xc) | The player clicks this control of the dialog. |
| `pick-card1` | Card toggle 1 (control +0x20) | The player clicks this control of the dialog. |
| `pick-card2` | Card toggle 2 (control +0x24) | The player clicks this control of the dialog. |
| `click-quit` | Quit button (control +0x8) | The player clicks this control of the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ai_opens` | input | bool | 0 |  | Field +0xb0 of the round data (0x776650). When 0 the player sets the bet with the slider (control +0x18). |
| `picked` | input | int | 0 | 0 = none, 1 = card 1, 2 = card 2 | Card toggle state in round state 6. See card-game-dialog-swap-select. |
| `bet_from_slider` | output | bool | 0 |  | Field +0xac was written from the slider through gm_ConvertUnitsToAmount. |
| `cards_shown` | output | int | 0 |  | Cards per row passed to d2_LayoutCardGameRow. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunCardGameDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005e6e00` | [`d2_RunCardGameDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunCardGameDialog.c) |
| `gm_StepCardGameRound` | C source | RELOC | GOLDTL `0x004a6f50` | [`gm_StepCardGameRound.c`](../../../../src/Develop/DieGildeAddOn/game/gm_StepCardGameRound.c) |

## Sub-machines

- [Card game dialog: exchange toggles](ui-d2-card-game-dialog-swap-select.md): The two card toggle buttons of the exchange step. Clicking one inverts it and clears the other; the swap button is enabled while one is set.

## Notes

- The C body has status SIZE_MISMATCH. The transitions were read from GoldTL 0x005e6e00 and agree with the C body. The switch is the jump table at 0x005e7b40 over state - 1, eleven entries.
- The state value belongs to card-game-round (game-rules). This machine shows which input lets the dialog call gm_StepCardGameRound again.
- The buttons are enabled from the flag word of the last step: mask 0x1 bet, mask 0x8 quit, mask 0x10 continue, masks 0x1 and 0x20 together the bet gauge (0x005e6f19 to 0x005e6f67). The handlers compare control ids and do not test the flag word again.
- In state 6 a swap click with no toggle set still steps the round natively (0x005e75e7 falls through to 0x005e75f2); the button is disabled in that case, so the guard models the reachable path.
- In states 3, 5, 6 and 9 the quit button closes directly, after the confirmation box of the outer loop and whatever its answer was.
- State 10 calls gm_StepCardGameRound without storing the returned 0x10 (0x005e7998, C line 348), so in state 11 the flag word is the 0 returned by the state 9 step and d2_SetElementEnabled disables the bet, quit and continue buttons. Whether the click dispatch ignores a disabled button was not traced; the right click of the outer loop closes the dialog in any case.
