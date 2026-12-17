# Tavern card game dialog

Generated from [`data/ui/ui-d2-card-game-dialog.json`](../../data/ui/ui-d2-card-game-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Entry point of the tavern card game. A random roll, the time of day and the player's wealth decide whether the host plays. If so, the poker form runs one round driven by gm_StepCardGameRound; otherwise a refusal box is shown.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-card-game-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 10 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![Tavern card game dialog](../../svg/ui/ui-d2-card-game-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Player entry?" as s1
    state "Host willing?" as s2
    state "Form and game set up?" as s3
    state "Refusal box" as s4
    state "Round in progress" as s5
    state "Hand ranking shown" as s6
    state "Really quit?" as s7
    state "Returned 1" as s8
    state "Returned 0" as s9
    [*] --> s0
    s0 --> s1: open
    s1 --> s9: [!entry_ok]
    s1 --> s2
    s2 --> s3: [roll_ok && hour ＞ 11 && money ≥ 10000]
    s2 --> s4
    s3 --> s9: [!form_ok]
    s3 --> s5
    s4 --> s9: right-click
    s4 --> s9: key-esc
    s5 --> s7: click-quit
    s7 --> s8: [confirm_quit]
    s7 --> s5
    s5 --> s6: click-hands
    s6 --> s5: hands-closed
    s5 --> s8: round-ended
    s5 --> s8: right-click
    s8 --> [*]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Player entry? |  | choice | Looks up the local player's table entry. |  |
| Host willing? |  | choice | Decides whether a game takes place: a random roll against the chance stored in the local player's table entry (f_60), the hour and the player's wealth. |  |
| Form and game set up? |  | choice | The card table is being set up. |  |
| Refusal box |  | normal | Form Misc\Messagebox with texts 0x4239 and 0x4238. |  |
| Round in progress |  | normal | Each frame enables the bet, quit and continue buttons from the flag word that gm_StepCardGameRound returned, then handles the current round state. See card-game-dialog-round and, for the rules side, card-game-round in game-rules. | [Card game dialog: per round state handling](ui-d2-card-game-dialog-round.md) |
| Hand ranking shown |  | normal | The poker form is hidden while d2_ShowPokerHandsDialog runs. |  |
| Really quit? |  | choice | The player asked to leave the table and is asked to confirm. |  |
| Returned 1 |  | final | d2_DestroyCardGameForm. |  |
| Returned 0 |  | final | No game took place. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Player entry? | The player asks the tavern host for a game of cards. | `ret = 0` | `gm_GetEntityTableEntry` | `0x005e6e2a` |
| 1 | Player entry? | automatic | `!entry_ok` | Returned 0 | The player has no table entry, so nothing happens. |  |  | `0x005e6e38` |
| 2 | Player entry? | automatic |  | Host willing? | The player's wealth is converted to units and the chance roll is made. |  | `gm_CalcPersonWealth` `gm_AmountToUnits` `gm_RandomFloat01` | `0x005e6e4c` |
| 3 | Host willing? | automatic | `roll_ok && hour > 11 && money >= 10000` | Form and game set up? | All three checks pass and a game starts. Before the table opens, the chance entry->f_60 is multiplied by the float at 0x664178 and reduced by 0.1, and the key byte 0x14cf71e is cleared. |  | `d2_OpenPokerDialog` `gm_InitCardGame` | `0x005e6e8f` |
| 4 | Host willing? | automatic |  | Refusal box | No game: the roll failed, the hour is 11 or earlier, or the player is worth less than 10000 units. If d2_LoadForm fails here the function returns 0 without a box (0x005e7ab7). |  | `d2_LoadForm` `d2_CenterDialogWindows` | `0x005e7aa4` |
| 5 | Form and game set up? | automatic | `!form_ok` | Returned 0 | d2_DestroyCardGameForm runs only when gm_InitCardGame failed after the form was opened. |  | `d2_DestroyCardGameForm` | `0x005e6eab` |
| 6 | Form and game set up? | automatic |  | Round in progress | The first step moves the round state from 0 to 1. d2_DialogButtonAction is reset to -1. |  | `gm_StepCardGameRound` | `0x005e6eed` |
| 7 | Refusal box | right-click |  | Returned 0 | The player right clicks, which dismisses the dialog. |  | `d2_DestroyForm` | `0x005e7af9` |
| 8 | Refusal box | key-esc |  | Returned 0 | Tests the key state byte 0x14cf701, not the last scancode. |  | `d2_DestroyForm` | `0x005e7b01` |
| 9 | Round in progress | click-quit |  | Really quit? | The player presses the quit button during the round. |  | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x005e6f82` |
| 10 | Really quit? | automatic | `confirm_quit` | Returned 1 | The player confirms leaving; the table is cleared. | `ret = 1` | `d2_DestroyCardGameForm` | `0x005e6fc1` |
| 11 | Really quit? | automatic |  | Round in progress | In round states 3, 5, 6 and 9 the state handler closes on the same click anyway. See card-game-dialog-round. |  |  | `0x005e6fbf` |
| 12 | Round in progress | click-hands |  | Hand ranking shown | The player opens the hand ranking help. |  | `d2_SetFormVisibility` `d2_ShowPokerHandsDialog` | `0x005e6fc7` |
| 13 | Hand ranking shown | hands-closed |  | Round in progress | The help is closed and the table returns. |  | `d2_SetFormVisibility` | `0x005e6fe9` |
| 14 | Round in progress | round-ended |  | Returned 1 | The round view asked to close, for example after the result was acknowledged. | `ret = 1` | `d2_DestroyCardGameForm` | `0x005e7a8f` |
| 15 | Round in progress | right-click |  | Returned 1 | The player right clicks, which dismisses the dialog. | `ret = 1` | `d2_DestroyCardGameForm` | `0x005e6f0b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunCardGameDialog() | The game calls this function. |
| `click-quit` | Quit button (control +0x8) | The player clicks this control of the dialog. |
| `click-hands` | Hand ranking button (control +0x14) | The player clicks this control of the dialog. |
| `hands-closed` | d2_ShowPokerHandsDialog returns | The nested dialog ends with this result and control comes back to this dialog. |
| `round-ended` | Round view requests close | The per state handling asked for the dialog to close, see card-game-dialog-round. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `key-esc` | Esc held (refusal box only) | The player presses Esc. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `entry_ok` | input | bool | 1 |  | gm_GetEntityTableEntry(local player) is not null. |
| `roll_ok` | input | bool | 1 |  | gm_RandomFloat01() < entry->f_60. |
| `hour` | input | int | 20 | 0..23 | Word at gm_GameTime + 4 (0x7f4c04). Must be above 11. |
| `money` | input | int | 20000 |  | gm_AmountToUnits(gm_CalcPersonWealth(player), town). Must be at least 10000. |
| `form_ok` | input | bool | 1 |  | d2_OpenPokerDialog and gm_InitCardGame both succeed. |
| `confirm_quit` | input | bool | 1 |  | Answer to the quit box (text 0x4263, style 0x101). |
| `ret` | output | int | 0 |  | Return value: 1 when a round was played. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunCardGameDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005e6e00` | [`d2_RunCardGameDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunCardGameDialog.c) |

## Sub-machines

- [Card game bet gauge](ui-d2-card-game-bet-gauge.md): The slider with which the player sets a bet in the tavern card game. It is created the first time it is asked for and only made visible afterwards.
- [Card game dialog: per round state handling](ui-d2-card-game-dialog-round.md): What the card game dialog does in each state of the round sequencer. Display states advance on their own in the next frame; betting and exchange states wait for a button.

## Notes

- The C body has status SIZE_MISMATCH. The transitions were read from GoldTL 0x005e6e00 and agree with the C body.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Both loops pass 0x777c7 as loop flags to main_RunFrameLoop.
- The return value is 1 for every exit from the round loop, including a quit before the round is settled.
